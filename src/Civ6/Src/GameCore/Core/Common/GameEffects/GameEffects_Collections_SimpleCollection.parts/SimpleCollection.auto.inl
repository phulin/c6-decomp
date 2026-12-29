#pragma once
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
namespace GameEffects::Collections {
inline const ModifierObjectReference& SimpleCollection::GetOwner() const {
    return m_Owner;
}
}
