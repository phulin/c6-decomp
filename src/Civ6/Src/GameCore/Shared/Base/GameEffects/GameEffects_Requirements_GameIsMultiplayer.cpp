#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_GameIsMultiplayer.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237a320
const char * GameIsMultiplayer::GetTypeName() { return "REQUIREMENT_GAME_IS_MULTIPLAYER"; }

// Linux XP2 RVA 0x237a330
void GameIsMultiplayer::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237a340
bool GameIsMultiplayer::OnInitialize(const GameEffects::RequirementParameters &) {
    return true;
}

// Linux XP2 RVA 0x237a370
RequirementState GameIsMultiplayer::Test() {
    const auto* view = GetContext()->QueryInterface<IGameInterface>();
    if (!view || !view->GetGame()) return RequirementState::NotMet;
    return GameCore::Context::Globals::GetConfiguration()->IsAnyMultiplayer()
        ? RequirementState::AlwaysMet : RequirementState::NeverMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameIsMultiplayer>> autoregGameIsMultiplayer;
}

namespace GameEffects::Requirements {

GameIsMultiplayer::~GameIsMultiplayer() {}

} // namespace GameEffects::Requirements
