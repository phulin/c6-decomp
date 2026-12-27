#include "GameCore/Diplomacy/Deal/PlayerWorkingDeals.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "au/GameCore/Diplomacy/Deal/PlayerWorkingDeals.cpp.h"

namespace GameCore::Diplomacy::Deal {

// Linux XP2 RVA 0x2c763d0
PlayerWorkingDeals::PlayerWorkingDeals()
    : m_ePlayer(PlayerTypes::NO_PLAYER) {}

} // namespace GameCore::Diplomacy::Deal
