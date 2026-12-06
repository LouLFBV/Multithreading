#ifndef ICOMPOSITE_H
#define ICOMPOSITE_H
#pragma once
#include <iostream>
#include <vector>
#include <functional>

class Composite;

class IComponent
{
public:
    IComponent(Composite* newParent)
    {
        SetParent(newParent);
    }

    virtual ~IComponent()
    {
        DeleteSelf();
    }

    virtual void Execute(const std::function<void(IComponent*)>& function) = 0;

    [[nodiscard]] Composite* GetParent() const noexcept
    {
        return m_parent;
    }


    virtual void DeleteSelf() noexcept
    {
        SetParent(nullptr);
        delete this;
    }

protected:
    Composite* m_parent = nullptr;

private:
    void SetParent(Composite* newParent) noexcept
    {
        if (newParent == nullptr)
        {
            DeleteSelf();
            return;
        }

        m_parent = newParent;
    }
};


class Composite : IComponent
{
public:
    void Execute(const std::function<void(IComponent*)>& function) override;

    void DeleteSelf() noexcept override;

    [[nodiscard]] const std::vector<IComponent*> GetChildren() const noexcept
    {
        return m_children;
    }

protected:
    std::vector<IComponent*> m_children;

private:
    void AddNode(IComponent* node);

    void RemoveNode(IComponent* node);
};


class Leaf : IComponent
{
    void Execute(const std::function<void(IComponent*)>& function) override
    {
        function(this);
    }
};
#endif