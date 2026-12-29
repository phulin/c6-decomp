#include "GameEffects/Requirements/PlayerIsMajor.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameEffects/Requirements/PlayerIsMajor.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2386400
const char * PlayerIsMajor::GetTypeName() { return "REQUIREMENT_PLAYER_IS_MAJOR"; }

// Linux XP2 RVA 0x2386410
void PlayerIsMajor::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2386420
bool PlayerIsMajor::OnInitialize(const RequirementParameters&) {
    auto state = RequirementState::NeverMet;
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!view) view = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* player = view ? view->GetPlayer() : nullptr;
    if (player && player->IsMajor()) state = RequirementState::AlwaysMet;
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerIsMajor.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsMajor>> autoregPlayerIsMajor;
}
