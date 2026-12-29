#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerIsBarbarian.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsBarbarian>> autoregPlayerIsBarbarian;
}
