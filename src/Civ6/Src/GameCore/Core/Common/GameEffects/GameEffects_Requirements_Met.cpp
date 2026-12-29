#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_Met.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Requirements/Met.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x233aa20
const char * Met::GetTypeName() { return "REQUIREMENT_MET"; }

// Linux XP2 RVA 0x233aa30
void Met::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("Met");
    info.Description("This requirement is always going to be marked as 'met'.  It's useful for debugging.");
}

// Linux XP2 RVA 0x233aa50
bool Met::OnInitialize(const RequirementParameters&) {
    SetState(RequirementState::Met);
    return true;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Met>> autoregMet;
}
