#include "GameEffects/Requirements/CollectionCountEquals.hpp"
#include "FixedPointT.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2339270
const char * CollectionCountEquals::GetTypeName() { return "REQUIREMENT_COLLECTION_COUNT_EQUALS"; }

// Linux XP2 RVA 0x2339280
void CollectionCountEquals::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23393d0
bool CollectionCountEquals::GetProgress(int &, int &) const { return false; }

} // namespace GameEffects::Requirements
