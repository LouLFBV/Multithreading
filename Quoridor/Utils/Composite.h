#ifndef COMPOSITE_H
#define COMPOSITE_H
#pragma once
#include <iostream>
#include <vector>
#include <functional>


class Composite 
{
public:
    Composite(Composite* newParent);
    ~Composite();

    [[nodiscard]] const Composite* GetParent() const noexcept;
    [[nodiscard]] const std::vector<Composite*> GetChildren() const noexcept;

    void DeleteSelf() noexcept;
    void Execute(const std::function<void(Composite*)>& function);

private:
    std::vector<Composite*> m_children;
    Composite* m_parent = nullptr;

    void AddNode(Composite* node);
    void RemoveNode(Composite* node);
    void SetParent(Composite* newParent) noexcept;
};


#endif