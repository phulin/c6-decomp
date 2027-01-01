#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_TeamHasMostPromotionClass.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include <algorithm>

namespace Platform {

int strcmp(const char * left, const char * right);

} // namespace Platform

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2393b70
const char* TeamHasMostPromotionClass::GetTypeName() {
    return "REQUIREMENT_TEAM_HAS_MOST_PROMOTION_CLASS";
}

// Linux XP2 RVA 0x2393b80
void TeamHasMostPromotionClass::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2393b90
void TeamHasMostPromotionClass::PushTextArguments(LocalizedString& str) const {
    const auto& subject = GetSubject();
    const auto* context = subject->QueryInterface<IGameInterface>();
    if (context) {
        const auto* team = subject->QueryInterface<ITeamInterface>();
        if (!team) team = subject->QueryInterface<ITeamInterface>();
        if (team) {
            const auto* game = context->GetGame();
            if (game) {
                int count;
                Victory::TeamListPtrVec tied;
                const bool hasMost = CheckUnitCount(count, tied);
                auto state = SubRequirementState::InProgress;
                if (hasMost) state = tied.size() > 0 ? SubRequirementState::Tied : SubRequirementState::Completed;
                const char * countStatusStr = SubRequirementStateIcon(state);
                str.PushArgument(countStatusStr);
                str.NameArgument(str.GetArgumentCount(), "PromotionStatusIcon");
                str.PushArgument(count);
                str.NameArgument(str.GetArgumentCount(), "NumPromotionClass");
                bool nukeWar = false;
                for (const auto* player : game->GetPlayerManager().GetAliveMajors()) {
                    if (player->GetStats().GetWMDCityHits() > 0) {
                        nukeWar = true;
                        break;
                    }
                }
                const SubRequirementState nuclearWarStatus = nukeWar ? SubRequirementState::Failed : SubRequirementState::Completed;
                const char * nuclearWarStr = SubRequirementStateIcon(nuclearWarStatus);
                str.PushArgument(nuclearWarStr);
                str.NameArgument(str.GetArgumentCount(), "NoNukeWarStatusIcon");
            }
        }
    }
}

// Linux XP2 RVA 0x2393ec0
bool TeamHasMostPromotionClass::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor arguments(parameters);
    m_team = static_cast<GameCore::TeamTypes>(-1);
    m_promotionClass = arguments.GetStringValue("PromotionClass", "");
    const auto & subject = GetSubject();
    if (subject) {
        const auto * team = subject->QueryInterface<ITeamInterface>();
        if (team) m_team = team->GetTeam();
    }
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnGameTurnIncrementedEventHandle = signals_.OnGameTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2408e50
        [this](const int &) { OnGameTurnStarted(); });
    }
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnUnitCreatedEventHandle = signals_.OnUnitCreated.Subscribe(
        // Linux XP2 RVA 0x2408f30
        [this](GameCore::Unit::Instance * unit, const GameCore::City::Instance *) {
            OnUnitCreatedOrDestroyed(unit);
        });
    }
    {
    auto& signals_ = parameters.GameEffects.GetSignals();
    m_OnUnitDestroyedEventHandle = signals_.OnUnitDestroyed.Subscribe(
        // Linux XP2 RVA 0x2409010
        [this](GameCore::Unit::Instance * unit) { OnUnitCreatedOrDestroyed(unit); });
    }
    return true;
}

// Linux XP2 RVA 0x23941c0
// Linux XP2 RVA 0x2394290
TeamHasMostPromotionClass::~TeamHasMostPromotionClass() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
    m_OnUnitCreatedEventHandle.Unsubscribe();
    m_OnUnitDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23942b0
RequirementState TeamHasMostPromotionClass::Test() {
    const auto* context = GetContext()->QueryInterface<IGameInterface>();
    if (context) {
        const auto& subject = GetSubject();
        const auto* team = subject->QueryInterface<ITeamInterface>();
        if (!team) team = subject->QueryInterface<ITeamInterface>();
        if (team) {
            if (context->GetGame()) {
                int count;
                Victory::TeamListPtrVec tied;
                if (!CheckUnitCount(count, tied)) return RequirementState::NotMet;
                if (tied.size() == 0) return RequirementState::Met;
                const auto* members = team->GetTeamPlayers();
                const int score = static_cast<int>(CountTeamScore(members));
                for (auto it = tied.begin(); it != tied.end();) {
                    const int other = static_cast<int>(CountTeamScore(*it));
                    if (other > score) return RequirementState::NotMet;
                    if (other < score) it = tied.erase(it);
                    else ++it;
                }
                if (tied.size() == 0) return RequirementState::Met;
                const auto lowest = FindLowestPlayerID(members);
                for (auto it = tied.begin(); it != tied.end(); ++it)
                    if (FindLowestPlayerID(*it) < lowest) return RequirementState::NotMet;
                return RequirementState::Met;
            }
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2393d50
bool TeamHasMostPromotionClass::CheckUnitCount(
    int & subjectCount, GameEffects::Requirements::Victory::TeamListPtrVec & tiedTeams) const {
    const auto* gameInterface = GetContext()->QueryInterface<IGameInterface>();
    if (gameInterface) {
        const auto& subject = GetSubject();
        const auto* teamInterface = subject->QueryInterface<ITeamInterface>();
        if (!teamInterface) {
            teamInterface = subject->QueryInterface<ITeamInterface>();
        }

        if (teamInterface) {
            const auto* game = gameInterface->GetGame();
            if (game) {
                const auto* teamPlayers = teamInterface->GetTeamPlayers();
                if (teamPlayers) {
                    subjectCount = CountPromotionClass(teamPlayers);
                    const auto& teamPlayersMap = game->GetPlayerManager().GetTeamPlayersMap();
                    for (auto teamListIter = teamPlayersMap.begin(); teamListIter != teamPlayersMap.end(); ++teamListIter) {
                        int curTeamUnits = CountPromotionClass(&teamListIter->second);
                        if (curTeamUnits > subjectCount) {
                            return false;
                        } else if (curTeamUnits == subjectCount) {
                            tiedTeams.push_back(&teamListIter->second);
                        }
                    }
                    return true;
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2394580
uint TeamHasMostPromotionClass::CountPromotionClass(const GameCore::Player::List * teamMembers) const {
    uint result = 0;
    if (teamMembers) {
        std::for_each(teamMembers->begin(), teamMembers->end(),
            // Linux XP2 RVA 0x2409020
            [&result, this](const GameCore::Player::Instance * player) {
                result += player->GetUnits().GetNumUnitsOfPromotionClass(m_promotionClass.c_str());
            });
    }
    return result;
}

// Linux XP2 RVA 0x2394480
unsigned TeamHasMostPromotionClass::CountTeamScore(const GameCore::Player::List* members) const {
    unsigned result = 0;
    if (members) {
        // Linux XP2 RVA 0x2409070
        std::for_each(members->begin(), members->end(), [&](const GameCore::Player::Instance* player) {
            result += player->GetScore();
        });
    }
    return result;
}

// Linux XP2 RVA 0x2394500
GameCore::PlayerTypes TeamHasMostPromotionClass::FindLowestPlayerID(const GameCore::Player::List* members) const {
    GameCore::PlayerTypes result = static_cast<GameCore::PlayerTypes>(-1);
    if (members) {
        // Linux XP2 RVA 0x2409090
        std::for_each(members->begin(), members->end(), [&](const GameCore::Player::Instance* player) {
            if (result == static_cast<GameCore::PlayerTypes>(-1) || player->GetID() < result)
                result = player->GetID();
        });
    }
    return result;
}

// Linux XP2 RVA 0x2394600
void TeamHasMostPromotionClass::OnGameTurnStarted() { Invalidate(); }

// Linux XP2 RVA 0x2394610
void TeamHasMostPromotionClass::OnUnitCreatedOrDestroyed(GameCore::Unit::Instance * unit) {
    const char * promotionClass = unit->GetDefinition()->GetPromotionClass();
    if (promotionClass && Platform::strcmp(promotionClass, m_promotionClass.c_str()) == 0)
        Invalidate();
}

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamHasMostPromotionClass>> autoregTeamHasMostPromotionClass;

} // namespace
