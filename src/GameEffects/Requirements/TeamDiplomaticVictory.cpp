#include "GameEffects/Requirements/TeamDiplomaticVictory.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "TrackedValue.hpp"
#include "GameEffects/Functions.hpp"
#include "Localization/String.hpp"
#include "FixedPointT.inl"
#include "Platform/Math.inl"
#include "au/GameEffects/Requirements/TeamDiplomaticVictory.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f3e40
const char * TeamDiplomaticVictory::GetTypeName() { return "REQUIREMENT_TEAM_DIPLOMATIC_VICTORY"; }

// Linux XP2 RVA 0x23f4070
// Linux XP2 RVA 0x23f40d0
TeamDiplomaticVictory::~TeamDiplomaticVictory() {
    m_OnDiplomaticVPEarnedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23f3e50
void TeamDiplomaticVictory::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("TeamDiplomaticVictory");
    info.Description("Diplomatic victory is determined if any player in the team has obtained 'DIPLOMATIC_VICTORY_POINTS_REQUIRED' points.");
    info.SubjectInterface<GameEffects::ITeamInterface>();
}

// Linux XP2 RVA 0x23f3f80
bool TeamDiplomaticVictory::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    m_Team = GameCore::TeamTypes::NO_TEAM;
    const auto& subjectReference = GetSubject();
    if (subjectReference) {
        const auto* subject = subjectReference->QueryInterface<GameEffects::ITeamInterface>();
        if (subject) m_Team = subject->GetTeam();
    }
    if (m_Team == GameCore::TeamTypes::NO_TEAM) return false;

    auto& signals = parameters.GameEffects.GetSignals();
    m_OnDiplomaticVPEarnedEventHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x241aa60
        [this](GameCore::Player::Instance* player) {
            OnDiplomaticVPEarned(player->GetID());
        });
    return true;
}

// Linux XP2 RVA 0x23f3e80
bool TeamDiplomaticVictory::GetProgress(int& current, int& total) const {
    if (m_Team == GameCore::TeamTypes::NO_TEAM) return false;
    const auto* members = GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(m_Team);
    if (!members) return false;

    current = 0;
    total = GameCore::Context::Globals::GetGame()->GetParameters().DIPLOMATIC_VICTORY_POINTS_REQUIRED();
    for (auto player = members->begin(), end = members->end(); player != end; ++player) {
        if (*player && (*player)->IsAlive()) {
            const int playerPoints = (*player)->GetStats().GetDiplomaticVictoryPoints().Value().AsInt();
            current = Platform::Max(current, playerPoints);
        }
    }
    return true;
}

// Linux XP2 RVA 0x23f41e0
void TeamDiplomaticVictory::OnDiplomaticVPEarned(GameCore::PlayerTypes ePlayer) {
    const auto* player = GameCore::Player::Manager::GetInstance().GetValidPlayer(ePlayer);
    if (player && player->GetTeam() == m_Team) Invalidate();
}

// Linux XP2 RVA 0x23f40f0
RequirementState TeamDiplomaticVictory::Test() {
    if (m_Team == GameCore::TeamTypes::NO_TEAM) return RequirementState::NeverMet;
    const auto* members = GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(m_Team);
    if (!members) return RequirementState::NotMet;
    const int required = GameCore::Context::Globals::GetGame()->GetParameters().DIPLOMATIC_VICTORY_POINTS_REQUIRED();
    auto player = members->begin();
    const auto end = members->end();
    for (; player != end; ++player) {
        if (*player && (*player)->IsAlive() &&
            (*player)->GetStats().GetDiplomaticVictoryPoints().Value().AsInt() >= required)
            return RequirementState::AlwaysMet;
    }
    return RequirementState::NotMet;
}


// Linux XP2 RVA 0x23f4230
void TeamDiplomaticVictory::PushTextArguments(LocalizedString& str) const {
    if (m_Team == GameCore::TeamTypes::NO_TEAM) return;
    const auto* members = GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(m_Team);
    if (!members) return;

    int current = 0;
    const int total = GameCore::Context::Globals::GetGame()->GetParameters().DIPLOMATIC_VICTORY_POINTS_REQUIRED();
    for (auto player = members->begin(), end = members->end(); player != end; ++player) {
        if (*player && (*player)->IsAlive()) {
            const int playerPoints = (*player)->GetStats().GetDiplomaticVictoryPoints().Value().AsInt();
            current = Platform::Max(current, playerPoints);
        }
    }
    str.PushArgument(current);
    str.NameArgument(str.GetArgumentCount(), "NumDiplomaticPoints");
    str.PushArgument(total);
    str.NameArgument(str.GetArgumentCount(), "TotalDiplomaticPoints");
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/TeamDiplomaticVictory.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamDiplomaticVictory>> autoregTeamDiplomaticVictory;
}
