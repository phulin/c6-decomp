#include "GameEffects/Requirements/CollectionAnyMet.hpp"
#include "FixedPointT.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2338f50
const char * CollectionAnyMet::GetTypeName() { return "REQUIREMENT_COLLECTION_ANY_MET"; }

// Linux XP2 RVA 0x2338f60
void CollectionAnyMet::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
