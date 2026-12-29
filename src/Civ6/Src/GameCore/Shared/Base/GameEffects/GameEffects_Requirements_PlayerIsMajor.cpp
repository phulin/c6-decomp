#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerIsMajor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsMajor>> autoregPlayerIsMajor;
}
