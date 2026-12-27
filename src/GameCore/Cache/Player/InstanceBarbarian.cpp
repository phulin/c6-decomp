#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "au/GameCore/Cache/Player/InstanceBarbarian.cpp.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27e2f40
bool Instance::IsBarbarian() const {
    if (!GameCore::Player::Manager::GetInstance().IsValid(m_kConstant.m_id)) return false;
    return GameCore::Player::Manager::GetInstance().GetPlayer(m_kConstant.m_id).IsBarbarian();
}

} // namespace GameCore::Cache::Player
