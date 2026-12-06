#include "Utils/IComposite.h"

void Composite::Execute(const std::function<void(IComponent*)>& function) override
{
    function(this);
    for (auto& child : m_children)
    {
        child->Execute(function);
    }
}

void Composite::DeleteSelf() noexcept override
{
    IComponent::DeleteSelf();
    for (auto& child : m_children)
    {
        child->DeleteSelf();
    }
}

void Composite::AddNode(IComponent* node)
{
    m_children.push_back(node);
}

void Composite::RemoveNode(IComponent* node)
{
    for (auto& child : m_children)
    {
        if (child == node)
        {
            node->DeleteSelf();
        }
    }
}