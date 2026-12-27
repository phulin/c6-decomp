#include "GameCore/Game/Capabilities/Instance.hpp"
#include "GameCore/Game/Capabilities/InstanceComparator.hpp"
#include "GameCore/Game/Capabilities/PlayerAllowances.hpp"
#include "au/GameCore/Game/Capabilities/Instance.cpp.h"

namespace GameCore::Game::Capabilities {



// Linux XP2 RVA 0x2965b70
AllowanceTypes Instance::GetAllowance(PlayerTypes player) const {
    return m_pkPlayerAllowances ? m_pkPlayerAllowances->Get(player) : AllowanceTypes::Full;
}







} // namespace GameCore::Game::Capabilities
