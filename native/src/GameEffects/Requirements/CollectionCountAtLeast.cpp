#include "GameEffects/Requirements/CollectionCountAtLeast.hpp"
#include "FixedPointT.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2339110
const char * CollectionCountAtLeast::GetTypeName() { return "REQUIREMENT_COLLECTION_COUNT_ATLEAST"; }

// Linux XP2 RVA 0x2339120
void CollectionCountAtLeast::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
