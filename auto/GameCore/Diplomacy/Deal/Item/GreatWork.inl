#pragma once
#include "GameCore/Diplomacy/Deal/Item/GreatWork.hpp"
#include "GameCore/Definition/GreatWork.hpp"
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
