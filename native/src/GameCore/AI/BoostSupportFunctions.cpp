#include "GameCore/Definition/Building.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/AI/BoostSupportFunctions.hpp"
#include "GameCore/AI/BoostSupport.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Boost.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Utilities/Functions.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fc98e0
void BoostSupportFunctions::SetUpFunctions(::Types::Vector<GameCore::AI::BoostSupport, ::Types::LinearAlloc::Default<1, 0> > & boosts) {
    for (auto& boost : boosts)
        if (boost.TestFunctionHash) boost.BoostTestFunction = m_techBoostFunctions[boost.TestFunctionHash];
}

// Linux XP2 RVA 0x1fca5f0
void BoostSupportFunctions::Initialize() {
    // Linux XP2 RVA 0x1fcb920
    m_techBoostFunctions[Utilities::MakeHash("HasAnyUnit")] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return HasAnyUnit(boost, player);
        };
    // Linux XP2 RVA 0x1fcba20
    m_techBoostFunctions[Utilities::MakeHash("HasUnit")] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return HasUnit(boost, player);
        };
    // Linux XP2 RVA 0x1fcbb20
    m_techBoostFunctions[Utilities::MakeHash("HasScout")] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return HasScout(boost, player);
        };
    // Linux XP2 RVA 0x1fcbc20
    m_techBoostFunctions[Utilities::MakeHash("HasTradeRoute")] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return HasTradeRoute(boost, player);
        };
    // Linux XP2 RVA 0x1fcbd20
    m_techBoostFunctions[Utilities::MakeHash("CannotDeployUnit")] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return CannotDeployUnit(boost, player);
        };
    // Linux XP2 RVA 0x1fcbe20
    m_techBoostFunctions[Utilities::MakeHash("NoCampKnowledge")] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return NoCampKnowledge(boost, player);
        };
    // Linux XP2 RVA 0x1fcbf20
    m_techBoostFunctions[Utilities::MakeHash("NoResourceToImprove")] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return NoResourceToImprove(boost, player);
        };
    // Linux XP2 RVA 0x1fcc020
    m_techBoostFunctions[Utilities::MakeHash("NoSpecificResource")] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return NoSpecificResource(boost, player);
        };
    // Linux XP2 RVA 0x1fcc120
    m_techBoostFunctions[Utilities::MakeHash("NoTechFor")] =
        [this](const Definition::Boost& boost, const Player::Instance& player) {
            return NoTechFor(boost, player);
        };
}

// Linux XP2 RVA 0x1fca9f0
void BoostSupportFunctions::Uninitialize() {
    m_techBoostFunctions.clear();
}

// Linux XP2 RVA 0x1fcafe0
bool BoostSupportFunctions::NoCampKnowledge(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    return !player.GetTargets().GetKnowledgeBase().NumKnownCamps();
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x1fca5c0
BoostSupportFunctions::BoostSupportFunctions() = default;

// Linux XP2 RVA 0x1fcae90
bool BoostSupportFunctions::NoTechFor(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    if (!boost.GetBuildingReference()) return true;
    const auto building = static_cast<BuildingTypes>(boost.GetBuildingReference()->GetCollectionIndex());
    return !player.GetTechs().HasTechFor(building);
}

} // namespace GameCore::AI
