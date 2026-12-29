#include "GameEffects/Requirements/PlayerIsBarbarian.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameEffects/Requirements/PlayerIsBarbarian.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2385e90
const char * PlayerIsBarbarian::GetTypeName() { return "REQUIREMENT_PLAYER_IS_BARBARIAN"; }

// Linux XP2 RVA 0x2385ea0
void PlayerIsBarbarian::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2385eb0
bool PlayerIsBarbarian::OnInitialize(const RequirementParameters&) {
    auto state = RequirementState::NeverMet;
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!view) view = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* player = view ? view->GetPlayer() : nullptr;
    if (player && player->IsBarbarian()) state = RequirementState::AlwaysMet;
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerIsBarbarian.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsBarbarian>> autoregPlayerIsBarbarian;
}
