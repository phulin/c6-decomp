#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
inline int GameCore::Trade::Route::GetID() const { return m_iID; }
inline void GameCore::Trade::Route::SetFinalizing() { m_bFinalizing = true; }
namespace GameCore::Trade {
inline Player::UnitID Route::GetTraderUnit() const {
    return m_kTraderUnit;
}
}
namespace GameCore::Trade {
inline Player::CityID Route::GetOriginCity() const {
    return m_Origin;
}
}
namespace GameCore::Trade {
inline Player::CityID Route::GetDestinationCity() const {
    return m_Destination;
}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
