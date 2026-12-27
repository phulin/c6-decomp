#pragma once
#include "GameEffects/Requirements/CollectionRequirement.hpp"
namespace GameEffects::Requirements {
inline const CollectionRequirement::ItemList& CollectionRequirement::GetRequirements() const {
    return m_CollectionItemRequirements;
}
}
