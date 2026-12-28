#include "GameEffects/Requirements/TeamHasMostWMDCityHits.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/InstancePlayers.inl"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "GameEffects/Functions.hpp"
#include "Localization/String.hpp"
#include "au/GameEffects/Requirements/TeamHasMostWMDCityHits.cpp.h"
#include <algorithm>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2395250
const char * TeamHasMostWMDCityHits::GetTypeName() { return "REQUIREMENT_TEAM_HAS_MOST_WMD_CITY_HITS"; }

// Linux XP2 RVA 0x2395260
void TeamHasMostWMDCityHits::GetTypeInfo(GameEffects::TypeInfo &) {}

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

// Linux XP2 RVA 0x23955c0
bool TeamHasMostWMDCityHits::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor arguments(parameters);
    m_minHitsRequired = arguments.GetNumericValue("MinHitsRequired", FixedPointT<8>(0));
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGameTurnIncrementedEventHandle = signals.OnGameTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2409430
        [this](const int &) {
            OnGameTurnStarted();
        });
    m_OnWMDDirectCityHitsChangedEventHandle = signals.OnWMDCityHitsChanged.Subscribe(
        // Linux XP2 RVA 0x2409510
        [this](const GameCore::Player::Instance * player, int) {
            OnWMDDirectCityHitsChanged(player);
        });
    return true;
}

// Linux XP2 RVA 0x2395b70
void TeamHasMostWMDCityHits::OnGameTurnStarted() {
    Invalidate();
}

// Linux XP2 RVA 0x2395b80
void TeamHasMostWMDCityHits::OnWMDDirectCityHitsChanged(const GameCore::Player::Instance *) {
    Invalidate();
}

// Linux XP2 RVA 0x2395780
// Linux XP2 RVA 0x2395800
TeamHasMostWMDCityHits::~TeamHasMostWMDCityHits() {
    m_OnGameTurnIncrementedEventHandle.Unsubscribe();
    m_OnWMDDirectCityHitsChangedEventHandle.Unsubscribe();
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

// Linux XP2 RVA 0x2395820
RequirementState TeamHasMostWMDCityHits::Test() {
    const auto* context = GetContext()->QueryInterface<IGameInterface>();
    if (!context) return RequirementState::NotMet;
    const auto& subject = GetSubject();
    const auto* team = subject->QueryInterface<ITeamInterface>();
    if (!team) team = subject->QueryInterface<ITeamInterface>();
    if (!team || !context->GetGame()) return RequirementState::NotMet;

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


// Linux XP2 RVA 0x2395270
void TeamHasMostWMDCityHits::PushTextArguments(LocalizedString& str) const {
    const auto& subject = GetSubject();
    const auto* context = subject->QueryInterface<IGameInterface>();
    if (!context) return;
    const auto* team = subject->QueryInterface<ITeamInterface>();
    if (!team) team = subject->QueryInterface<ITeamInterface>();
    if (!team) return;
    const auto* game = context->GetGame();
    if (!game) return;
    int hits = 0;
    TeamListPtrVec tied;
    const bool leading = CheckWMDHitCount(hits, tied);
    str.PushArgument(hits);
    str.NameArgument(str.GetArgumentCount(), "NukedCityCenters");
    auto state = SubRequirementState::InProgress;
    if (leading) state = tied.size() == 0 ? SubRequirementState::Completed : SubRequirementState::Tied;
    str.PushArgument(SubRequirementStateIcon(state));
    str.NameArgument(str.GetArgumentCount(), "NukeCountStatusIcon");
    bool nukeWar = false;
    for (const auto* player : game->GetPlayerManager().GetAliveMajors()) {
        if (player->GetStats().GetWMDCityHits() > 0) {
            nukeWar = true;
            break;
        }
    }
    str.PushArgument(SubRequirementStateIcon(nukeWar ? SubRequirementState::Completed : SubRequirementState::InProgress));
    str.NameArgument(str.GetArgumentCount(), "NukeWarStatusIcon");
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/TeamHasMostWMDCityHits.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamHasMostWMDCityHits>> autoregTeamHasMostWMDCityHits;
}
