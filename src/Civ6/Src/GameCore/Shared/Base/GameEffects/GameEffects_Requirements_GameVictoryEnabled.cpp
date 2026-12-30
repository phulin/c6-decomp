#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_GameVictoryEnabled.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237a9f0
const char * GameVictoryEnabled::GetTypeName() { return "REQUIREMENT_GAME_VICTORY_ENABLED"; }

// Linux XP2 RVA 0x237aa00
void GameVictoryEnabled::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237aa10
bool GameVictoryEnabled::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    ArgumentProcessor args(parameters);
    const auto hash = args.GetDefinitionHash("VictoryType", GameCore::Definitions::GetVictoryDefinitions(), 0);
    auto state = RequirementState::NeverMet;
    if (hash) {
        if (auto* game = GameCore::Context::Globals::GetGame()) {
            state = game->GetVictoryManager().IsVictoryEnabled(GameCore::VictoryTypes(hash))
                ? RequirementState::AlwaysMet : RequirementState::NeverMet;
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameVictoryEnabled>> autoregGameVictoryEnabled;
}
