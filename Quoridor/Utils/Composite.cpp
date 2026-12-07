#include "Utils/Composite.h"

Composite::Composite(Composite* newParent)
{
    SetParent(newParent);
}

Composite::~Composite()
{
    for (std::size_t i = 0 ; i < m_children.size(); ++i)
    {
        delete m_children[0];
    }
    m_children.clear();
}

const Composite* Composite::GetParent() const noexcept
{
    return m_parent;
}

void Composite::Execute(const std::function<void(Composite*)>& function)
{
    function(this);
    for (auto& child : m_children)
    {
        child->Execute(function);
    }
}

const std::vector<Composite*> Composite::GetChildren() const noexcept
{
    return m_children;
}

void Composite::DeleteSelf() noexcept
{
    Composite::DeleteSelf();

    for (auto& child : m_children)
    {
        child->DeleteSelf();
    }
}

void Composite::AddNode(Composite* node)
{
    m_children.push_back(node);
}

void Composite::RemoveNode(Composite* comp)
{
    m_children.erase(std::remove_if(m_children.begin(), m_children.end(), [&comp](Composite* t) {return t == comp; }));
}

void Composite::SetParent(Composite* newParent) noexcept
{
    if (newParent == nullptr)
    {
        DeleteSelf();
        return;
    }

    m_parent = newParent;
}
