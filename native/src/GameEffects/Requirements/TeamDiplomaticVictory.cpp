#include "GameEffects/Requirements/TeamDiplomaticVictory.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Instance.hpp"
#include "TrackedValue.hpp"
#include "FixedPointT.inl"
#include "Platform/Math.inl"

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

// Linux XP2 RVA 0x23f3e80
bool TeamDiplomaticVictory::GetProgress(int& current, int& total) const {
    bool hasTeamPlayers;
    if (m_Team == GameCore::TeamTypes::NO_TEAM) {
        hasTeamPlayers = false;
    } else {
        const auto* members = GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(m_Team);
        if (!members) {
            hasTeamPlayers = false;
        } else {
            current = 0;
            total = GameCore::Context::Globals::GetGame()->GetParameters().DIPLOMATIC_VICTORY_POINTS_REQUIRED();
            hasTeamPlayers = true;
            int playerPoints;
            for (const auto* player : *members) {
                if (player && player->IsAlive()) {
                    playerPoints = player->GetStats().GetDiplomaticVictoryPoints().Value().AsInt();
                    current = Platform::Max(current, playerPoints);
                }
            }
        }
    }
    return hasTeamPlayers;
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

} // namespace GameEffects::Requirements
