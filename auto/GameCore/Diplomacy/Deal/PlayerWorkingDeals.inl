#pragma once
#include "GameCore/Diplomacy/Deal/PlayerWorkingDeals.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
namespace GameCore::Diplomacy::Deal {
inline PlayerWorkingDeals::PlayerWorkingDeals()
    : m_ePlayer(PlayerTypes::NO_PLAYER) {}
}
