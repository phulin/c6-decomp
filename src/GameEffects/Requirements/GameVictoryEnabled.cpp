#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "GameEffects/Requirements/GameVictoryEnabled.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Victory.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/GameVictoryEnabled.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237a9f0
const char * GameVictoryEnabled::GetTypeName() { return "REQUIREMENT_GAME_VICTORY_ENABLED"; }

// Linux XP2 RVA 0x237aa00
void GameVictoryEnabled::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237aa10
bool GameVictoryEnabled::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    ArgumentProcessor args(parameters);
    const auto hash = args.GetDefinitionHash("VictoryType", GameCore::Definitions::GetVictoryDefinitions(), 0);
    bool enabled = false;
    if (hash) {
        if (auto* game = GameCore::Context::Globals::GetGame()) {
            enabled = game->GetVictoryManager().IsVictoryEnabled(GameCore::VictoryTypes(hash));
        }
    }
    SetState(enabled ? RequirementState::AlwaysMet : RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/GameVictoryEnabled.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameVictoryEnabled>> autoregGameVictoryEnabled;
}
