#pragma once
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_CollectionRequirement.h"
namespace GameEffects::Requirements {
inline const CollectionRequirement::ItemList& CollectionRequirement::GetRequirements() const {
    return m_CollectionItemRequirements;
}
}
