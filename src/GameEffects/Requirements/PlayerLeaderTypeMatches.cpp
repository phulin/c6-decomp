#include "GameEffects/Requirements/PlayerLeaderTypeMatches.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerLeaderTypeMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerLeaderTypeMatches>> autoregPlayerLeaderTypeMatches;
}
