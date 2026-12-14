#pragma once
#include <vector>
#include <random>
#include <atomic>
#include <cmath>
#include <algorithm>
#include <cstdlib>
#include "../Quoridor/Core/Game.h"

struct StateEnum {
    enum : uint8_t {
        Free = 0,
        inWork = 1,
        Full = 2
    };
};

struct alignas(64) Node {
    std::atomic<uint8_t> enu{ StateEnum::Free };
    Move moveFromParent;
    Node* parent = nullptr;

    std::atomic<uint32_t> visits{ 0 };
    std::atomic<uint32_t> virtualLoss{ 0 };
    std::atomic<int64_t> totalScore{ 0 };

    int numChildren = 0;
    std::atomic<Node*> firstChild{ nullptr };

    std::vector<Move> untried_moves;
    uint8_t player_id = 0;

    Node(Move move = {}, Node* p = nullptr, const std::vector<Move>& legals = {}, uint8_t pid = 0)
        : moveFromParent(move), parent(p), untried_moves(legals), player_id(pid) {
    }
};

class ThreadArena {
private:
    Node* buffer = nullptr;
    size_t capacity = 0;
    size_t offset = 0;

public:
    ThreadArena(const ThreadArena&) = delete;
    ThreadArena& operator=(const ThreadArena&) = delete;

    ThreadArena(size_t maxNodes) : capacity(maxNodes) {
#ifdef _WIN32
        buffer = static_cast<Node*>(_aligned_malloc(maxNodes * sizeof(Node), 64));
#else
        buffer = static_cast<Node*>(std::aligned_alloc(64, maxNodes * sizeof(Node)));
#endif
        if (!buffer) std::exit(1);
    }

    ~ThreadArena() {
        reset();
#ifdef _WIN32
        _aligned_free(buffer);
#else
        std::free(buffer);
#endif
    }

    Node* allocate(size_t count, const std::vector<Move>& legals = {}, Move m = {}, Node* p = nullptr, uint8_t pid = 0)
    {
        if (offset + count > capacity) return nullptr;
        Node* ptr = &buffer[offset];
        offset += count;
        for (size_t i = 0; i < count; ++i) {
            new (&ptr[i]) Node(m, p, legals, pid);
        }
        return ptr;
    }

    void reset() {
        for (size_t i = 0; i < offset; ++i) {
            buffer[i].~Node();
        }
        offset = 0;
    }
};

class MCTS {
public:
    static constexpr int64_t SCORE_SCALE = 100000;

    static std::mt19937& getRng()
    {
        thread_local std::mt19937 rng(std::random_device{}());
        return rng;
    }

    static void runIteration(Node* root, const Game& rootState, ThreadArena& arena)
    {
        Node* node = root;
        Game state = rootState;

        node = selection(node, state);
        node = expansion(node, state, arena);
        std::uint8_t result = simulation(state);
        backup(node, result, root);
    }

private:
    static Node* selection(Node* root, Game& state)
    {
        Node* current = root;
        while (current->enu.load(std::memory_order_acquire) == StateEnum::Full && current->numChildren > 0) {
            Node* children = current->firstChild.load(std::memory_order_acquire);
            int count = current->numChildren;
            if (!children || count <= 0)
                break;
            Node* bestChild = nullptr;
            double bestUCT = -1e9;
            uint32_t parentVisits = current->visits.load(std::memory_order_relaxed);
            double logParentVisits = std::log(static_cast<double>(std::max(1u, parentVisits)));
            for (int i = 0; i < count; ++i) {
                Node* child = &children[i];
                uint32_t v = child->visits.load(std::memory_order_relaxed);
                uint32_t vl = child->virtualLoss.load(std::memory_order_relaxed);
                uint32_t effectiveVisits = v + vl;
                double uct;
                if (effectiveVisits == 0) {
                    uct = 1e9 + std::uniform_real_distribution<double>(0.0, 1.0)(getRng());
                }
                else {
                    double score = static_cast<double>(child->totalScore.load(std::memory_order_relaxed)) / SCORE_SCALE;
                    double exploitation = (score - vl) / effectiveVisits;
                    double exploration = 1.414 * std::sqrt(logParentVisits / effectiveVisits);
                    uct = exploitation + exploration;
                }

                if (uct > bestUCT) {
                    bestUCT = uct;
                    bestChild = child;
                }
            }

            if (!bestChild) break;
            bestChild->virtualLoss.fetch_add(1, std::memory_order_relaxed);
            current = bestChild;
            state.MakeMove(current->moveFromParent);
        }
        return current;
    }

    static Node* expansion(Node* leaf, Game& state, ThreadArena& arena)
    {
        if (state.IsGameOver())
            return leaf;

        uint8_t expected = StateEnum::Free;
        if (leaf->enu.compare_exchange_strong(expected, StateEnum::inWork, std::memory_order_acquire)) {
            if (leaf->untried_moves.empty()) {
                leaf->untried_moves = state.GetLegalsMoves();
            }

            size_t count = leaf->untried_moves.size();
            if (count > 0) {
                std::shuffle(leaf->untried_moves.begin(), leaf->untried_moves.end(), getRng());
                uint8_t moverId = state.GetCurrentPlayerId();
                Node* childrenBlock = arena.allocate(count, {}, Move{}, leaf, moverId);

                if (childrenBlock) {
                    for (size_t i = 0; i < count; ++i) {
                        childrenBlock[i].moveFromParent = leaf->untried_moves[i];
                        Game childState = state;
                        childState.MakeMove(leaf->untried_moves[i]);
                        if (!childState.IsGameOver()) {
                            childrenBlock[i].untried_moves = childState.GetLegalsMoves();
                        }
                    }

                    leaf->untried_moves.clear();
                    leaf->untried_moves.shrink_to_fit();
                    leaf->numChildren = static_cast<int>(count);
                    leaf->firstChild.store(childrenBlock, std::memory_order_release);
                    leaf->enu.store(StateEnum::Full, std::memory_order_release);

                    Node* chosenChild = &childrenBlock[0];
                    chosenChild->virtualLoss.fetch_add(1, std::memory_order_relaxed);
                    state.MakeMove(chosenChild->moveFromParent);
                    return chosenChild;
                }
            }
            leaf->enu.store(StateEnum::Free, std::memory_order_release);
        }
        return leaf;
    }

    static std::uint8_t simulation(Game state_copy)
    {
        int depth = 0;
        constexpr int max_depth = 150;
        while (!state_copy.IsGameOver() && depth < max_depth) {
            std::vector<Move> moves = state_copy.GetLegalsMoves();
            if (moves.empty())
                break;
            std::uniform_int_distribution<std::size_t> dist(0, moves.size() - 1);
            state_copy.MakeMove(moves[dist(getRng())]);
            ++depth;
        }
        if (state_copy.HasPlayer1Won())
            return 0;
        if (state_copy.HasPlayer2Won())
            return 1;
        return 2;
    }

    static void backup(Node* node, std::uint8_t winner_id, Node* root)
    {
        Node* current = node;
        while (current != nullptr) {
            current->visits.fetch_add(1, std::memory_order_relaxed);

            int64_t fixedScore = 0;
            if (winner_id == 2) {
                fixedScore = static_cast<int64_t>(0.5 * SCORE_SCALE);
            }
            else {
                if (winner_id == current->player_id) {
                    fixedScore = SCORE_SCALE;
                }
                else {
                    fixedScore = 0;
                }
            }
            current->totalScore.fetch_add(fixedScore, std::memory_order_relaxed);
            if (current != root) {
                current->virtualLoss.fetch_sub(1, std::memory_order_relaxed);
            }
            current = current->parent;
        }
    }
};