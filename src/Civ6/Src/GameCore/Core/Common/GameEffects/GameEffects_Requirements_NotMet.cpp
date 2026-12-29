#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_NotMet.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Requirements/NotMet.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x233aaa0
const char * NotMet::GetTypeName() { return "REQUIREMENT_NOT_MET"; }

// Linux XP2 RVA 0x233aab0
void NotMet::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("Not Met");
    info.Description("This requirement is always going to be marked as 'not met'.  It's useful for debugging.");
}

// Linux XP2 RVA 0x233aad0
bool NotMet::OnInitialize(const RequirementParameters&) {
    SetState(RequirementState::NotMet);
    return true;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::NotMet>> autoregNotMet;
}
