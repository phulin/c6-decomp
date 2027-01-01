#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_TeamHasMostWMDCityHits.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include <algorithm>

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2395250
const char * TeamHasMostWMDCityHits::GetTypeName() { return "REQUIREMENT_TEAM_HAS_MOST_WMD_CITY_HITS"; }

// Linux XP2 RVA 0x2395260
void TeamHasMostWMDCityHits::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2395270
void TeamHasMostWMDCityHits::PushTextArguments(LocalizedString& str) const {
    const auto& subject = GetSubject();
    const auto* context = subject->QueryInterface<IGameInterface>();
    if (context) {
        const auto* team = subject->QueryInterface<ITeamInterface>();
        if (!team) team = subject->QueryInterface<ITeamInterface>();
        if (team) {
            const auto* game = context->GetGame();
            if (game) {
                int hits = 0;
                TeamListPtrVec tied;
                const bool leading = CheckWMDHitCount(hits, tied);
                str.PushArgument(hits);
                str.NameArgument(str.GetArgumentCount(), "NukedCityCenters");
                auto state = SubRequirementState::InProgress;
                if (leading) state = tied.size() > 0 ? SubRequirementState::Tied : SubRequirementState::Completed;
                const char * countStatusStr = SubRequirementStateIcon(state);
                str.PushArgument(countStatusStr);
                str.NameArgument(str.GetArgumentCount(), "NukeCountStatusIcon");
                bool nukeWar = false;
                for (const auto* player : game->GetPlayerManager().GetAliveMajors()) {
                    if (player->GetStats().GetWMDCityHits() > 0) {
                        nukeWar = true;
                        break;
                    }
                }
                const SubRequirementState nuclearWarStatus = nukeWar ? SubRequirementState::Completed : SubRequirementState::InProgress;
                const char * nuclearWarStr = SubRequirementStateIcon(nuclearWarStatus);
                str.PushArgument(nuclearWarStr);
                str.NameArgument(str.GetArgumentCount(), "NukeWarStatusIcon");
            }
        }
    }
}

// Linux XP2 RVA 0x23955c0
bool TeamHasMostWMDCityHits::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor arguments(parameters);
    m_minHitsRequired = arguments.GetNumericValue("MinHitsRequired", FixedPointT<8>(0));
    auto& onGameTurnStarted = parameters.GameEffects.GetSignals().OnGameTurnStarted;
    m_OnGameTurnIncrementedEventHandle = onGameTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2409430
        [this](const int &) {
            OnGameTurnStarted();
        });
    auto& onWMDCityHitsChanged = parameters.GameEffects.GetSignals().OnWMDCityHitsChanged;
    m_OnWMDDirectCityHitsChangedEventHandle = onWMDCityHitsChanged.Subscribe(
        // Linux XP2 RVA 0x2409510
        [this](const GameCore::Player::Instance * player, int) {
            OnWMDDirectCityHitsChanged(player);
        });
    return true;
}

// Linux XP2 RVA 0x2395780
// Linux XP2 RVA 0x2395800
TeamHasMostWMDCityHits::~TeamHasMostWMDCityHits() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
    m_OnWMDDirectCityHitsChangedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2395820
RequirementState TeamHasMostWMDCityHits::Test() {
    const auto* context = GetContext()->QueryInterface<IGameInterface>();
    if (context) {
        const auto& subject = GetSubject();
        const auto* team = subject->QueryInterface<ITeamInterface>();
        if (!team) team = subject->QueryInterface<ITeamInterface>();
        if (team) {
            if (context->GetGame()) {
                int count = 0;
                TeamListPtrVec tied;
                if (!CheckWMDHitCount(count, tied)) return RequirementState::NotMet;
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

// Linux XP2 RVA 0x2395430
bool TeamHasMostWMDCityHits::CheckWMDHitCount(
    int & subjectHits, GameEffects::Requirements::TeamListPtrVec & tiedTeams) const {
    const auto * context = GetContext()->QueryInterface<IGameInterface>();
    if (!context) return false;
    const auto & subject = GetSubject();
    const auto * team = subject->QueryInterface<ITeamInterface>();
    if (!team) team = subject->QueryInterface<ITeamInterface>();
    if (!team) return false;
    const auto * game = context->GetGame();
    if (!game) return false;
    const auto * members = team->GetTeamPlayers();
    if (!members) return false;
    subjectHits = CountTeamWMDHits(members);
    if (subjectHits < m_minHitsRequired.AsInt()) return false;
    bool hasMostHits = true;
    const auto & teams = game->GetPlayerManager().GetTeamPlayersMap();
    for (auto teamIt = teams.begin(); teamIt != teams.end(); ++teamIt) {
        const int hits = CountTeamWMDHits(&teamIt->second);
        if (hits > subjectHits) {
            hasMostHits = false;
            break;
        }
        if (hits == subjectHits) tiedTeams.push_back(&teamIt->second);
    }
    return hasMostHits;
}

// Linux XP2 RVA 0x2395af0
unsigned int TeamHasMostWMDCityHits::CountTeamWMDHits(
    const GameCore::Player::List * teamMembers) const {
    unsigned int total = 0;
    if (teamMembers) {
        std::for_each(teamMembers->begin(), teamMembers->end(),
            // Linux XP2 RVA 0x2409520
            [&total](const GameCore::Player::Instance * player) {
                total += player->GetStats().GetWMDCityHits();
            });
    }
    return total;
}

// Linux XP2 RVA 0x23959f0
unsigned int TeamHasMostWMDCityHits::CountTeamScore(const GameCore::Player::List* teamMembers) const {
    unsigned int total = 0;
    if (teamMembers) {
        std::for_each(teamMembers->begin(), teamMembers->end(),
            // Linux XP2 RVA 0x2409540
            [&total](const GameCore::Player::Instance* player) { total += player->GetScore(); });
    }
    return total;
}

// Linux XP2 RVA 0x2395a70
GameCore::PlayerTypes TeamHasMostWMDCityHits::FindLowestPlayerID(const GameCore::Player::List* teamMembers) const {
    auto lowest = GameCore::PlayerTypes(-1);
    if (teamMembers) {
        std::for_each(teamMembers->begin(), teamMembers->end(),
            // Linux XP2 RVA 0x2409560
            [&lowest](const GameCore::Player::Instance* player) {
                if (lowest == GameCore::PlayerTypes(-1) || static_cast<int>(player->GetID()) < static_cast<int>(lowest))
                    lowest = player->GetID();
            });
    }
    return lowest;
}

// Linux XP2 RVA 0x2395b70
void TeamHasMostWMDCityHits::OnGameTurnStarted() {
    Invalidate();
}

// Linux XP2 RVA 0x2395b80
void TeamHasMostWMDCityHits::OnWMDDirectCityHitsChanged(const GameCore::Player::Instance *) {
    Invalidate();
}

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamHasMostWMDCityHits>> autoregTeamHasMostWMDCityHits;

} // namespace
