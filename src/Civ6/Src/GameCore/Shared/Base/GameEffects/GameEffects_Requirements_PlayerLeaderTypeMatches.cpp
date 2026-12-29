#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerLeaderTypeMatches.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "au/GameEffects/Requirements/PlayerLeaderTypeMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2387250
const char * PlayerLeaderTypeMatches::GetTypeName() { return "REQUIREMENT_PLAYER_LEADER_TYPE_MATCHES"; }

// Linux XP2 RVA 0x2387260
void PlayerLeaderTypeMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("LeaderType")
        .DatabaseKind("KIND_LEADER")
        .IsRequired();
    info.SubjectInterface<GameEffects::IPlayerInterface>();
}

// Linux XP2 RVA 0x2387290
bool PlayerLeaderTypeMatches::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    const std::string leaderType = args.GetStringValue("LeaderType", "");

    GameEffects::RequirementState state = GameEffects::RequirementState::NeverMet;
    if (!leaderType.empty()) {
        GameEffects::IPlayerInterface* playerInterface =
            GetSubject()->QueryInterface<GameEffects::IPlayerInterface>();
        if (playerInterface) {
            const char* playerLeaderType =
                GameCore::Context::Globals::GetConfiguration()
                    ->GetPlayerConfiguration(static_cast<unsigned>(playerInterface->GetPlayerId()))
                    .GetLeaderTypeName(false);
            if (playerLeaderType && leaderType == playerLeaderType)
                state = GameEffects::RequirementState::AlwaysMet;
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerLeaderTypeMatches>> autoregPlayerLeaderTypeMatches;
}
