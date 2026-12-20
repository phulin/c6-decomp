#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/Objects/District.hpp"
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
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlayerHasImprovement.hpp"

// Linux XP2 RVA 0x23ea8b0
bool GameEffects::Objects::District::IsFixedLocation() const {
    return true;
}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ea940
GameCore::Game::Instance * District::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23ea960
const GameCore::Game::Instance * District::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e9f80
// Linux XP2 RVA 0x23358c0
District::~District() = default;

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23ea5b0
bool GameEffects::Objects::District::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23ea5c0
GameEffects::DistrictSubType GameEffects::Objects::District::GetDistrictSubType() const { return m_SubType; }
