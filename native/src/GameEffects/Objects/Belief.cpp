#include "GameEffects/Objects/Belief.hpp"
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
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlayerHasImprovement.hpp"

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e8bc0
GameCore::Game::Instance * Belief::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23e8be0
const GameCore::Game::Instance * Belief::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23e8a30
bool GameEffects::Objects::Belief::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e8b80
const GameEffects::BeliefReference Belief::GetBelief() const {
    return m_Belief;
}

// Linux XP2 RVA 0x23e8ba0
const GameEffects::ReligionReference Belief::GetReligion() const {
    return std::get<1>(m_Belief);
}

} // namespace GameEffects::Objects
