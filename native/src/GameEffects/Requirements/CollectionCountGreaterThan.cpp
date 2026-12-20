#include "GameEffects/Requirements/CollectionCountGreaterThan.hpp"
#include "FixedPointT.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23393e0
const char * CollectionCountGreaterThan::GetTypeName() { return "REQUIREMENT_COLLECTION_COUNT_GREATERTHAN"; }

// Linux XP2 RVA 0x23393f0
void CollectionCountGreaterThan::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
