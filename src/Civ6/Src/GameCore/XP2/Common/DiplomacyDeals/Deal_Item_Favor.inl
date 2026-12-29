#pragma once

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Favor.h"

namespace GameCore::Diplomacy::Deal::Item {
inline uint Favor::GetType() const { return ms_uiTypeHash; }
}

namespace GameCore::Diplomacy::Deal::Item {
inline uint Favor::TranslateValueType(uint uiForSubType, uint eValueType) { return eValueType; }
}
