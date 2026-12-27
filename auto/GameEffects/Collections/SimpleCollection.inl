#pragma once
#include "GameEffects/Collections/SimpleCollection.hpp"
namespace GameEffects::Collections {
inline const ModifierObjectReference& SimpleCollection::GetOwner() const {
    return m_Owner;
}
}
