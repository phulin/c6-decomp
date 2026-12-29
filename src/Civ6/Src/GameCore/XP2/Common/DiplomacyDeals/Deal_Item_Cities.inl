#pragma once

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
namespace GameCore::Diplomacy::Deal::Item {
}
namespace GameCore::Diplomacy::Deal::Item {
inline Cities::Cities() { SetCityID(~0u); }
}
namespace GameCore::Diplomacy::Deal::Item {
inline uint Cities::GetCityID() const { return static_cast<uint>(GetValueType()); }
}
namespace GameCore::Diplomacy::Deal::Item {
inline uint Cities::GetType() const { return ms_uiTypeHash; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline void Cities::DoTurn(uint dealId) {}
}
namespace GameCore::Diplomacy::Deal::Item {
inline uint Cities::TranslateValueType(uint uiForSubType, uint eValueType) { return eValueType; }
}
