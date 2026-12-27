#include "GameEffects/Requirements/AlwaysMet.hpp"
#include "FixedPointT.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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
