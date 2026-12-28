#include "GameEffects/Requirements/TeamConqueredXCityStates.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Message/Signal.inl"
#include "FixedPointT.inl"
#include "au/GameEffects/Requirements/TeamConqueredXCityStates.cpp.h"

#include <algorithm>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2391a70
void TeamConqueredXCityStates::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2391e50
// Linux XP2 RVA 0x2391f20
TeamConqueredXCityStates::~TeamConqueredXCityStates() {
    m_OnCityConqueredEventHandle.Unsubscribe();
    m_OnCityCededEventHandle.Unsubscribe();
    m_OnCityReturnedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2391a60
const char* TeamConqueredXCityStates::GetTypeName() {
    return "REQUIREMENT_TEAM_CONQUERED_X_CITY_STATES";
}

// Linux XP2 RVA 0x2391bf0
bool TeamConqueredXCityStates::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    const GameEffects::ArgumentProcessor arguments(parameters);
    m_conqueredTriggerCount = arguments.GetNumericValue("CityStatesConquered", GameEffects::ArgumentNumeric(0));
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnCityConqueredEventHandle = signals_.OnCityConquered.Subscribe(
        // Linux XP2 RVA 0x2407f80
        [this](GameCore::PlayerTypes previousOwner, const GameCore::City::Instance* city) {
            OnCityConquered(previousOwner, city);
        });
    }
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnCityCededEventHandle = signals_.OnCityCeded.Subscribe(
        // Linux XP2 RVA 0x2408060
        [this](GameCore::PlayerTypes previousOwner, const GameCore::City::Instance* city) {
            OnCityCeded(previousOwner, city);
        });
    }
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnCityReturnedEventHandle = signals_.OnCityReturned.Subscribe(
        // Linux XP2 RVA 0x2408140
        [this](GameCore::PlayerTypes previousOwner, const GameCore::City::Instance* city) {
            OnCityReturned(previousOwner, city);
        });
    }
    return true;
}

// Linux XP2 RVA 0x2391f40
GameEffects::RequirementState TeamConqueredXCityStates::Test() {
    const auto* context = GetContext()->QueryInterface<GameEffects::IGameInterface>();
    if (context) {
        const auto& subject = GetSubject();
        const auto* team = subject->QueryInterface<GameEffects::ITeamInterface>();
        if (!team) team = subject->QueryInterface<GameEffects::ITeamInterface>();
        if (team) {
            const auto* game = context->GetGame();
            if (game) {
                if (game->GetPlayerManager().GetWasEverAliveMinorsCount() <= 0)
                    return GameEffects::RequirementState::NeverMet;

                const auto* members = team->GetTeamPlayers();
                if (members) {
                    int count = 0;
                    std::for_each(members->begin(), members->end(),
                        // Linux XP2 RVA 0x2408150
                        [&count](const GameCore::Player::Instance* player) {
                            count += player->GetCities().GetNumCapturedCityStates();
                        });
                    if (count >= m_conqueredTriggerCount.AsInt())
                        return GameEffects::RequirementState::Met;
                }
            }
        }
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2392060
void TeamConqueredXCityStates::OnCityConquered(
    GameCore::PlayerTypes previousOwner, const GameCore::City::Instance* city) {
    const auto& subject = GetSubject();
    const auto* team = subject->QueryInterface<GameEffects::ITeamInterface>();
    if (!team) team = subject->QueryInterface<GameEffects::ITeamInterface>();
    if (team) {
        const auto& originalOwner = GameCore::Context::Globals::GetPlayer(city->GetOriginalOwner());
        if (!originalOwner.IsMajor() && !originalOwner.IsBarbarian()) {
            const auto subjectTeam = team->GetTeam();
            const auto& currentOwner = GameCore::Context::Globals::GetPlayer(city->GetOwner());
            const auto& previousPlayer = GameCore::Context::Globals::GetPlayer(previousOwner);
            if (currentOwner.GetTeam() == subjectTeam || previousPlayer.GetTeam() == subjectTeam)
                Invalidate();
        }
    }
}

// Linux XP2 RVA 0x2392120
void TeamConqueredXCityStates::OnCityCeded(
    GameCore::PlayerTypes previousOwner, const GameCore::City::Instance* city) {
    const auto& subject = GetSubject();
    const auto* team = subject->QueryInterface<GameEffects::ITeamInterface>();
    if (!team) team = subject->QueryInterface<GameEffects::ITeamInterface>();
    if (team) {
        const auto& originalOwner = GameCore::Context::Globals::GetPlayer(city->GetOriginalOwner());
        if (!originalOwner.IsMajor() && !originalOwner.IsBarbarian()) {
            const auto subjectTeam = team->GetTeam();
            const auto& currentOwner = GameCore::Context::Globals::GetPlayer(city->GetOwner());
            const auto& previousPlayer = GameCore::Context::Globals::GetPlayer(previousOwner);
            if (currentOwner.GetTeam() == subjectTeam || previousPlayer.GetTeam() == subjectTeam)
                Invalidate();
        }
    }
}

// Linux XP2 RVA 0x23921e0
void TeamConqueredXCityStates::OnCityReturned(
    GameCore::PlayerTypes previousOwner, const GameCore::City::Instance* city) {
    const auto& subject = GetSubject();
    const auto* team = subject->QueryInterface<GameEffects::ITeamInterface>();
    if (!team) team = subject->QueryInterface<GameEffects::ITeamInterface>();
    if (team) {
        const auto& originalOwner = GameCore::Context::Globals::GetPlayer(city->GetOriginalOwner());
        if (!originalOwner.IsMajor() && !originalOwner.IsBarbarian()) {
            const auto subjectTeam = team->GetTeam();
            const auto& currentOwner = GameCore::Context::Globals::GetPlayer(city->GetOwner());
            const auto& previousPlayer = GameCore::Context::Globals::GetPlayer(previousOwner);
            if (currentOwner.GetTeam() == subjectTeam || previousPlayer.GetTeam() == subjectTeam)
                Invalidate();
        }
    }
}


// Linux XP2 RVA 0x2391a80
void TeamConqueredXCityStates::PushTextArguments(LocalizedString& str) const {
    const auto& subject = GetSubject();
    const auto* context = subject->QueryInterface<IGameInterface>();
    if (!context) return;
    const auto* team = subject->QueryInterface<ITeamInterface>();
    if (!team) team = subject->QueryInterface<ITeamInterface>();
    if (!team) return;
    const auto* game = context->GetGame();
    if (!game) return;
    const auto* members = team->GetTeamPlayers();
    if (!members) return;
    int captured = 0;
    std::for_each(members->begin(), members->end(),
        // Linux XP2 RVA 0x2407e90
        [&captured](const GameCore::Player::Instance* player) {
            captured += player->GetCities().GetNumCapturedCityStates();
        });
    str.PushArgument(captured);
    str.NameArgument(str.GetArgumentCount(), "CurrentConquered");
    auto state = SubRequirementState::Failed;
    if (game->GetPlayerManager().GetWasEverAliveMinorsCount() > 0) {
        state = captured >= m_conqueredTriggerCount.AsInt() ? SubRequirementState::Completed : SubRequirementState::InProgress;
    }
    str.PushArgument(SubRequirementStateIcon(state));
    str.NameArgument(str.GetArgumentCount(), "StatusIcon");
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/TeamConqueredXCityStates.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamConqueredXCityStates>> autoregTeamConqueredXCityStates;
}
