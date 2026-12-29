#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Requirements_PlayerGotFirstPlaceInEmergency.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "au/GameEffects/Requirements/PlayerGotFirstPlaceInEmergency.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f2e50
const char * PlayerGotFirstPlaceInEmergency::GetTypeName() { return "REQUIREMENT_PLAYER_GOT_FIRST_PLACE_IN_EMERGENCY"; }

// Linux XP2 RVA 0x23f2e60
void PlayerGotFirstPlaceInEmergency::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f2e70
bool PlayerGotFirstPlaceInEmergency::OnInitialize(const RequirementParameters&) {
    auto& manager = GameCore::Emergency::Manager::Edit();
    const auto* context = GetContext()->QueryInterface<IEmergencyInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    bool met = false;
    if (context && subject) {
        const auto* event = manager.EditEmergency(context->GetEmergency());
        const auto player = subject->GetPlayerId();
        met = event && event->IsPlayerInFirstPlace(player);
    }
    SetState(met ? RequirementState::AlwaysMet : RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerGotFirstPlaceInEmergency>> autoregPlayerGotFirstPlaceInEmergency;
}
