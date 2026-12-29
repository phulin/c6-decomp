#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_NeverMet.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x233aa60
const char * NeverMet::GetTypeName() { return "REQUIREMENT_NEVER_MET"; }

// Linux XP2 RVA 0x233aa70
void NeverMet::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("Never Met");
    info.Description("This requirement is always going to be marked as 'never met'.  It's useful for debugging.");
}

// Linux XP2 RVA 0x233aa90
bool NeverMet::OnInitialize(const GameEffects::RequirementParameters &) {
    SetState(RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::NeverMet>> autoregNeverMet;
}
