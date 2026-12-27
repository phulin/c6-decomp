#include "GameEffects/Requirements/GameIsMultiplayer.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "au/GameEffects/Requirements/GameIsMultiplayer.cpp.h"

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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/GameIsMultiplayer.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GameIsMultiplayer>> autoregGameIsMultiplayer;
}
