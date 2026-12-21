#include "GameCore/Player/Manager.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameEffects/Objects/Unit.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlayerHasImprovement.hpp"

// Linux XP2 RVA 0x23f14a0
bool GameEffects::Objects::Unit::IsFixedLocation() const {
    return false;
}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23f1530
GameCore::Game::Instance * Unit::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23f1550
const GameCore::Game::Instance * Unit::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23f12b0
bool GameEffects::Objects::Unit::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23f12c0
GameEffects::UnitSubType GameEffects::Objects::Unit::GetUnitSubType() const { return m_SubType; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23f0d20
const GameCore::Unit::Instance * Unit::GetUnit() const {
    return GameCore::Unit::CManager::GetUnit(m_Unit);
}

// Linux XP2 RVA 0x23f12e0
GameCore::Unit::Instance * Unit::EditUnit() {
    return GameCore::Unit::CManager::EditUnit(m_Unit);
}

// Linux XP2 RVA 0x23f1310
GameCore::Player::ComponentID Unit::GetUnitComponentId() const {
    return m_Unit;
}

// Linux XP2 RVA 0x23f1350
GameCore::Player::Instance * Unit::EditPlayer() {
    return GameCore::Context::Globals::GetPlayerManager().EditValidPlayer(m_Unit.GetOwner());
}

// Linux XP2 RVA 0x23f1390
const GameCore::Player::Instance * Unit::GetPlayer() const {
    return GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(m_Unit.GetOwner());
}

// Linux XP2 RVA 0x23f14f0
const GameCore::Player::List * Unit::GetTeamPlayers() const {
    const auto id = GetTeam();
    return id == GameCore::TeamTypes(-1) ? nullptr : GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(id);
}

} // namespace GameEffects::Objects
