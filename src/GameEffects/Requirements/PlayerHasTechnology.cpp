#include "GameEffects/Requirements/PlayerHasTechnology.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/Requirements/ResearchHashes.inl"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/TechnologyPrereq.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/PlayerDistrictThreshold.hpp"
#include "GameEffects/Requirements/PlayerTypeMatches.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Techs.hpp"
#include "TechTypesHash.hpp"
#include "TechTypesSet.hpp"
#include "GameEffects/Functions.hpp"
#include "Localization/String.hpp"
#include "au/GameEffects/Requirements/PlayerHasTechnology.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2385370
const char * PlayerHasTechnology::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_TECHNOLOGY"; }

// Linux XP2 RVA 0x2385380
void PlayerHasTechnology::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2385390
bool PlayerHasTechnology::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!view) return false;
    if (!view->GetPlayer()) return false;
    m_PlayerId = view->GetPlayer()->GetID();

    const GameEffects::ArgumentProcessor args(parameters);
    m_Technology = GameCore::TechTypes(args.GetDefinitionIndex(
        "TechnologyType", GameCore::Definitions::GetTechnologyDefinitions(), UINT32_MAX));

    if (m_PlayerId != GameCore::PlayerTypes::NO_PLAYER &&
        m_Technology != GameCore::TechTypes::NO_TECH) {
        auto& signals = parameters.GameEffects.GetSignals();
        m_OnTechnologyResearchedEventHandle = signals.OnTechnologyResearched.Subscribe(
            // Linux XP2 RVA 0x2403bf0
            [this](GameCore::Player::Instance* player, GameCore::TechTypes tech) {
                OnTechnologyResearched(player, tech);
            });
    }
    return true;
}

// Linux XP2 RVA 0x2385500
bool PlayerHasTechnology::GetProgress(int & current, int & total) const {
    if (m_PlayerId == GameCore::PlayerTypes::NO_PLAYER ||
        m_Technology == GameCore::TechTypes::NO_TECH) return false;

    total = 0;
    current = 0;
    auto& player = GameCore::Context::Globals::GetPlayerManager().GetPlayer(m_PlayerId);
    const auto& techs = player.GetTechs();
    TechTypesSet visited;
    std::function<void(GameCore::TechTypes)> visitTech =
        // Linux XP2 RVA 0x2403cf0
        [&visited, &total, &techs, &current, &visitTech](GameCore::TechTypes tech) {
            visited.insert(tech);
            total += techs.GetResearchCost(tech);
            current += techs.GetResearchProgress(tech).AsInt();

            const auto* definition = GameCore::Definitions::GetTechnologyDefinitions().At(
                static_cast<uint32_t>(tech));
            if (!definition) return;

            for (const auto* prerequisite : definition->GetPrereqTechCollection()) {
                const auto prerequisiteTech = GameCore::TechTypes(
                    prerequisite->GetPrereqTechReference()->GetCollectionIndex());
                if (visited.find(prerequisiteTech) == visited.end()) visitTech(prerequisiteTech);
            }
        };
    visitTech(m_Technology);
    return true;
}

// Linux XP2 RVA 0x2385850
// Linux XP2 RVA 0x23858b0
PlayerHasTechnology::~PlayerHasTechnology() {
    m_OnTechnologyResearchedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23858d0
RequirementState PlayerHasTechnology::Test() {
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (view) {
        if (const auto* player = view->GetPlayer()) {
            if (m_Technology != GameCore::TechTypes::NO_TECH &&
                player->GetTechs().HasTech(m_Technology))
                return RequirementState::AlwaysMet;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2385930
void PlayerHasTechnology::OnTechnologyResearched(const GameCore::Player::Instance* player, GameCore::TechTypes tech) {
    if (m_Technology == tech && m_PlayerId == player->GetID()) Invalidate();
}


// Linux XP2 RVA 0x2385670
void PlayerHasTechnology::PushTextArguments(LocalizedString& str) const {
    if (m_PlayerId == GameCore::PlayerTypes::NO_PLAYER ||
        m_Technology == GameCore::TechTypes::NO_TECH) return;

    int total = 0;
    int current = 0;
    auto& player = GameCore::Context::Globals::GetPlayerManager().GetPlayer(m_PlayerId);
    const auto& techs = player.GetTechs();
    TechTypesSet visited;
    std::function<void(GameCore::TechTypes)> visitTech =
        // Linux XP2 RVA 0x2403ee0
        [&visited, &total, &techs, &current, &visitTech](GameCore::TechTypes tech) {
            visited.insert(tech);
            ++total;
            if (techs.HasTech(tech)) ++current;

            const auto* definition = GameCore::Definitions::GetTechnologyDefinitions().At(
                static_cast<uint32_t>(tech));
            if (!definition) return;

            for (const auto* prerequisite : definition->GetPrereqTechCollection()) {
                const auto prerequisiteTech = GameCore::TechTypes(
                    prerequisite->GetPrereqTechReference()->GetCollectionIndex());
                if (visited.find(prerequisiteTech) == visited.end()) visitTech(prerequisiteTech);
            }
        };
    visitTech(m_Technology);
    str.PushArgument(techs.EstimateTurnsTo(m_Technology));
    str.NameArgument(str.GetArgumentCount(), "EstimatedTurns");
    str.PushArgument(current);
    str.NameArgument(str.GetArgumentCount(), "NumCompleted");
    str.PushArgument(total);
    str.NameArgument(str.GetArgumentCount(), "NumTotal");
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasTechnology.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasTechnology>> autoregPlayerHasTechnology;
}
