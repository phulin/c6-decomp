#include "GameCore/Cache/Game/Fallout/Manager.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/Game/Fallout/EventStream/FalloutEntry.hpp"
#include "GameCore/Cache/Game/Fallout/EventStream/ReactorEntry.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"

namespace GameCore::Cache::Game::Fallout {

// Linux XP2 RVA 0x2786ab0
int Manager::GetFalloutDamageOverride() const {
    return m_kValues.m_damageOverride;
}

} // namespace GameCore::Cache::Game::Fallout
