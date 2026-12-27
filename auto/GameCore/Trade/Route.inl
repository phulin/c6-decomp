#pragma once
#include "GameCore/Trade/Route.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/CityID.hpp"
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
