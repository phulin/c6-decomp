#pragma once

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
namespace GameCore::Diplomacy::Deal::Item {
inline Resources::~Resources() {
    Revoke();
}
}
namespace GameCore::Diplomacy::Deal::Item {
inline Resources::Resources()
    : m_iAmount(0) { SetResource(ResourceTypes::NO_RESOURCE); }
}
namespace GameCore::Diplomacy::Deal::Item {
inline uint Resources::GetType() const { return ms_uiTypeHash; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline ResourceTypes Resources::GetResource() const { return static_cast<ResourceTypes>(static_cast<int>(GetValueType())); }
}
