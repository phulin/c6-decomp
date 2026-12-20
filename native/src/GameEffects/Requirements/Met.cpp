#include "GameEffects/Requirements/Met.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x233aa20
const char * Met::GetTypeName() { return "REQUIREMENT_MET"; }

// Linux XP2 RVA 0x233aa30
void Met::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("Met");
    info.Description("This requirement is always going to be marked as 'met'.  It's useful for debugging.");
}

} // namespace GameEffects::Requirements
