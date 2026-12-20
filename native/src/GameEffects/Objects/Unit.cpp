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
