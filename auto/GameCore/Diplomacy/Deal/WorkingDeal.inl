#pragma once
#include "GameCore/Diplomacy/Deal/WorkingDeal.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
namespace GameCore::Diplomacy::Deal {
inline WorkingDeal::WorkingDeal()
    : m_eOtherPlayer(PlayerTypes::NO_PLAYER) {}
}
