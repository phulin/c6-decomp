#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_TeamConqueredXCityStates.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include <algorithm>

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2391a60
const char* TeamConqueredXCityStates::GetTypeName() {
    return "REQUIREMENT_TEAM_CONQUERED_X_CITY_STATES";
}

// Linux XP2 RVA 0x2391a70
void TeamConqueredXCityStates::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2391a80
void TeamConqueredXCityStates::PushTextArguments(LocalizedString& str) const {
    const auto& subject = GetSubject();
    const auto* context = subject->QueryInterface<IGameInterface>();
    if (context) {
        const auto* team = subject->QueryInterface<ITeamInterface>();
        if (!team) team = subject->QueryInterface<ITeamInterface>();
        if (team) {
            const auto* game = context->GetGame();
            if (game) {
                const auto* members = team->GetTeamPlayers();
                if (members) {
                    int captured = 0;
                    std::for_each(members->begin(), members->end(),
                        // Linux XP2 RVA 0x2407e90
                        [&captured](const GameCore::Player::Instance* player) {
                            captured += player->GetCities().GetNumCapturedCityStates();
                        });
                    str.PushArgument(captured);
                    str.NameArgument(str.GetArgumentCount(), "CurrentConquered");
                    auto state = SubRequirementState::InProgress;
                    if (game->GetPlayerManager().GetWasEverAliveMinorsCount() <= 0) state = SubRequirementState::Failed;
                    else if (captured >= m_conqueredTriggerCount.AsInt()) state = SubRequirementState::Completed;
                    str.PushArgument(SubRequirementStateIcon(state));
                    str.NameArgument(str.GetArgumentCount(), "StatusIcon");
                }
            }
        }
    }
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

// Linux XP2 RVA 0x2391e50
// Linux XP2 RVA 0x2391f20
TeamConqueredXCityStates::~TeamConqueredXCityStates() {
    m_OnCityConqueredEventHandle.Unsubscribe();
    m_OnCityCededEventHandle.Unsubscribe();
    m_OnCityReturnedEventHandle.Unsubscribe();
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

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamConqueredXCityStates>> autoregTeamConqueredXCityStates;

} // namespace
