#pragma once

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
namespace GameCore::Diplomacy::Deal::Item {
}
namespace GameCore::Diplomacy::Deal::Item {
inline uint GreatWork::GetType() const { return ms_uiTypeHash; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline void GreatWork::DoTurn(uint dealId) {}
}
namespace GameCore::Diplomacy::Deal::Item {
inline uint GreatWork::TranslateValueType(uint uiForSubType, uint eValueType) { return eValueType; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline GreatWorkListIndex GreatWork::GetGreatWorkIndex() const { return static_cast<GreatWorkListIndex>(static_cast<int>(GetValueType())); }
}
