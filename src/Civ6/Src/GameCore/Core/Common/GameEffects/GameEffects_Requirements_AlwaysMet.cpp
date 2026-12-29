#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_AlwaysMet.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Requirements/AlwaysMet.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2338c90
const char * AlwaysMet::GetTypeName() { return "REQUIREMENT_ALWAYS_MET"; }

// Linux XP2 RVA 0x2338ca0
void AlwaysMet::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("Always Met");
    info.Description("This requirement is always going to be marked as 'always met'.  It's useful for debugging.");
}

// Linux XP2 RVA 0x2338cc0
bool AlwaysMet::OnInitialize(const GameEffects::RequirementParameters &) {
    SetState(RequirementState::AlwaysMet);
    return true;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AlwaysMet>> autoregAlwaysMet;
}
