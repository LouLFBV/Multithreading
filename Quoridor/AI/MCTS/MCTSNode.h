#ifndef MCTSNODE_H
#define MCTSNODE_H
#pragma once
#include <cstdint>
#include <vector>
#include <utility>
		

struct Vec2
{
	uint8_t x, y;
};

struct Node
{
	uint16_t n_{};
	int16_t w_{};

	Node* parent_ = nullptr;
	std::vector<Node*> childrens_{};
	std::vector<std::pair<char, Vec2>> possibleMoves_;
	std::pair<char, Vec2> currentMove_{};

	//root Node
	Node(std::vector<std::pair<char, Vec2>> possibleMoves)
		: possibleMoves_(std::move(possibleMoves))
	{ }

	//Children Node
	Node(std::pair<char, Vec2> possibleMove, Node* parent)
		: parent_(parent)
		, currentMove_(possibleMove)
	{ }
	
};
#endif