#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Requirements_TeamDiplomaticVictory.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "CivTech/Libs/Platform/Windows/Platform_Math.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f3e40
const char * TeamDiplomaticVictory::GetTypeName() { return "REQUIREMENT_TEAM_DIPLOMATIC_VICTORY"; }

// Linux XP2 RVA 0x23f3e50
void TeamDiplomaticVictory::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("TeamDiplomaticVictory");
    info.Description("Diplomatic victory is determined if any player in the team has obtained 'DIPLOMATIC_VICTORY_POINTS_REQUIRED' points.");
    info.SubjectInterface<GameEffects::ITeamInterface>();
}

// Linux XP2 RVA 0x23f3e80
bool TeamDiplomaticVictory::GetProgress(int& current, int& total) const {
    if (m_Team != GameCore::TeamTypes::NO_TEAM) {
        const auto* members = GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(m_Team);
        if (members) {
            current = 0;
            total = GameCore::Context::Globals::GetGame()->GetParameters().DIPLOMATIC_VICTORY_POINTS_REQUIRED();
            for (const auto& player : *members) {
                if (player && player->IsAlive()) {
                    const int playerPoints = player->GetStats().GetDiplomaticVictoryPoints().Value().AsInt();
                    current = Platform::Max(current, playerPoints);
                }
            }
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x23f3f80
bool TeamDiplomaticVictory::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    m_Team = GameCore::TeamTypes::NO_TEAM;
    const auto& subjectReference = GetSubject();
    if (subjectReference) {
        const auto* subject = subjectReference->QueryInterface<GameEffects::ITeamInterface>();
        if (subject) m_Team = subject->GetTeam();
    }
    if (m_Team != GameCore::TeamTypes::NO_TEAM) {
        auto& signals = parameters.GameEffects.GetSignals();
        m_OnDiplomaticVPEarnedEventHandle = signals.OnPlayerTurnStarted.Subscribe(
            // Linux XP2 RVA 0x241aa60
            [this](GameCore::Player::Instance* player) {
                OnDiplomaticVPEarned(player->GetID());
            });
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23f4070
// Linux XP2 RVA 0x23f40d0
TeamDiplomaticVictory::~TeamDiplomaticVictory() {
    m_OnDiplomaticVPEarnedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23f40f0
RequirementState TeamDiplomaticVictory::Test() {
    if (m_Team == GameCore::TeamTypes::NO_TEAM) return RequirementState::NeverMet;
    const auto* members = GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(m_Team);
    if (members) {
        const int required = GameCore::Context::Globals::GetGame()->GetParameters().DIPLOMATIC_VICTORY_POINTS_REQUIRED();
        auto player = members->begin();
        const auto end = members->end();
        for (; player != end; ++player) {
            if (*player && (*player)->IsAlive() &&
                (*player)->GetStats().GetDiplomaticVictoryPoints().Value().AsInt() >= required)
                return RequirementState::AlwaysMet;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23f41e0
void TeamDiplomaticVictory::OnDiplomaticVPEarned(GameCore::PlayerTypes ePlayer) {
    const auto* player = GameCore::Player::Manager::GetInstance().GetValidPlayer(ePlayer);
    if (player && player->GetTeam() == m_Team) Invalidate();
}

// Linux XP2 RVA 0x23f4230
void TeamDiplomaticVictory::PushTextArguments(LocalizedString& str) const {
    if (m_Team != GameCore::TeamTypes::NO_TEAM) {
        const auto* team_players = GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(m_Team);
        if (team_players) {
            int current = 0;
            int total = GameCore::Context::Globals::GetGame()->GetParameters().DIPLOMATIC_VICTORY_POINTS_REQUIRED();
            for (auto* const& player : *team_players) {
                if (player && player->IsAlive()) {
                    int have = player->GetStats().GetDiplomaticVictoryPoints().Value().AsInt();
                    current = Platform::Max(current, have);
                }
            }

            str.PushArgument(current);
            str.NameArgument(str.GetArgumentCount(), "NumDiplomaticPoints");
            str.PushArgument(total);
            str.NameArgument(str.GetArgumentCount(), "TotalDiplomaticPoints");
        }
    }
}

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TeamDiplomaticVictory>> autoregTeamDiplomaticVictory;

} // namespace
