#include "GameEffects/Requirements/Met.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/Met.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::Met>> autoregMet;
}
