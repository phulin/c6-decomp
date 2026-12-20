#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/CongressSupport.hpp"
#include "GameCore/AI/CivicAnalysis.hpp"
#include "GameCore/AI/Espionage.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x209ca10
void CongressSupport::Initialize() {
    const auto add = [this](const char* name, auto selector) {
        m_selectorFunctions[Utilities::MakeHash(name)] =
            [this, selector](const Player::Instance& owner, int option, GameModifierAnalysis& output) {
                return (this->*selector)(owner, option, output);
            };
    };
    add("BorderControlTarget", &CongressSupport::BorderControlTarget);
    add("District", &CongressSupport::District);
    add("FeatureType", &CongressSupport::FeatureType);
    add("Government", &CongressSupport::Government);
    add("GreatPersonClass", &CongressSupport::GreatPersonClass);
    add("GreatPersonPatronage", &CongressSupport::GreatPersonPatronage);
    add("GreatWorkObjects", &CongressSupport::GreatWorkObjectType);
    add("GrievancesType", &CongressSupport::GrievancesType);
    add("MigrationTarget", &CongressSupport::MigrationTarget);
    add("MinorCivBonus", &CongressSupport::MinorCivBonus);
    add("MostCommonLuxury", &CongressSupport::MostCommonLuxury);
    add("PlayerOrDiploLeader", &CongressSupport::PlayerOrDiploLeader);
    add("Policy", &CongressSupport::Policy);
    add("PowerBuilding", &CongressSupport::PowerBuilding);
    add("Project", &CongressSupport::Project);
    add("ReligiousTarget", &CongressSupport::ReligiousTarget);
    add("SpyOperationType", &CongressSupport::SpyOperation);
    add("TradingPartners", &CongressSupport::TradingPartners);
    add("UnitBuildYield", &CongressSupport::UnitBuildYield);
    add("UnitPromotionType", &CongressSupport::UnitPromotionClass);
}

// Linux XP2 RVA 0x209f7d0
bool CongressSupport::SpyOperation(const GameCore::Player::Instance & owner, int, GameCore::AI::GameModifierAnalysis & output) {
    output.UnitOperation = owner.GetEspionageAI().GetMostUsedSpyMission();
    return output.UnitOperation != UnitOperationTypes{-1};
}

// Linux XP2 RVA 0x209fdf0
void CongressSupport::Uninitialize() {
    m_selectorFunctions.clear();
}

// Linux XP2 RVA 0x209fe00
bool CongressSupport::FindTarget(uint hash, const GameCore::Player::Instance & owner, int option, GameCore::AI::GameModifierAnalysis & output) const {
    const auto it = m_selectorFunctions.find(hash);
    return it != m_selectorFunctions.end() && it->second(owner, option, output);
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x209c9e0
CongressSupport::CongressSupport() = default;

} // namespace GameCore::AI
