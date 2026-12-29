#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerTypeMatches.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerTypeMatches>> autoregPlayerTypeMatches;
}
