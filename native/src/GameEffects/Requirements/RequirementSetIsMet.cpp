#include "GameEffects/Requirements/RequirementSetIsMet.hpp"
#include "FixedPointT.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23911d0
const char * RequirementSetIsMet::GetTypeName() { return "REQUIREMENT_REQUIREMENTSET_IS_MET"; }

// Linux XP2 RVA 0x23911e0
void RequirementSetIsMet::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
