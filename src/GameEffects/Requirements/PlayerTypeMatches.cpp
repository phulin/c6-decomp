#include "GameEffects/Requirements/PlayerTypeMatches.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/PlayerTypeMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2389470
const char * PlayerTypeMatches::GetTypeName() { return "REQUIREMENT_PLAYER_TYPE_MATCHES"; }

// Linux XP2 RVA 0x2389480
void PlayerTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2389490
bool PlayerTypeMatches::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    const auto civilization = static_cast<uint32_t>(arguments.GetDefinitionHash(
        "CivilizationType", GameCore::Definitions::GetCivilizationDefinitions(), 0));
    const auto leader = static_cast<uint32_t>(arguments.GetDefinitionHash(
        "LeaderType", GameCore::Definitions::GetLeaderDefinitions(), 0));

    const auto * playerInterface = GetSubject()->QueryInterface<GameEffects::IPlayerInterface>();
    if (!playerInterface) return false;

    auto state = GameEffects::RequirementState::NeverMet;
    const auto * player = playerInterface->GetPlayer();
    if (player) {
        if (!civilization || civilization == static_cast<uint32_t>(player->GetConfiguration().GetCivilizationTypeID())) {
            if (!leader || leader == static_cast<uint32_t>(player->GetConfiguration().GetLeaderTypeID()))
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
#include "GameEffects/Requirements/PlayerTypeMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerTypeMatches>> autoregPlayerTypeMatches;
}
