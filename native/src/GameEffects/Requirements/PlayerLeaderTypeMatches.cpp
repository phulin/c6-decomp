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
    GameEffects::ArgumentProcessor arguments(parameters);
    const auto leaderType = arguments.GetStringValue("LeaderType", "");

    bool matches = false;
    if (!leaderType.empty()) {
        const auto* playerInterface = GetSubject()->QueryInterface<GameEffects::IPlayerInterface>();
        if (playerInterface) {
            const auto* configuration = GameCore::Context::Globals::GetConfiguration();
            const auto playerId = playerInterface->GetPlayerId();
            const auto& playerConfiguration =
                configuration->GetPlayerConfiguration(static_cast<unsigned>(playerId));
            const auto* playerLeaderType = playerConfiguration.GetLeaderTypeName(false);
            matches = playerLeaderType && leaderType == playerLeaderType;
        }
    }
    SetState(matches ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements
