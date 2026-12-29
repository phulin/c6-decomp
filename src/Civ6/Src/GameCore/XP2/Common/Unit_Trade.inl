#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
namespace GameCore::Unit {
inline Player::CityID Trade::GetLastDestinationTradeCity() const {
    return m_kDestinationTradeCity;
}
}
namespace GameCore::Unit {
inline Player::CityID Trade::GetLastOriginTradeCity() const {
    return m_kOriginTradeCity;
}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
