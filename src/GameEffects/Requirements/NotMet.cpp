#include "GameEffects/Requirements/NotMet.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/NotMet.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::NotMet>> autoregNotMet;
}
