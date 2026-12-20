#include "GameEffects/RequirementSets/TestAll.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::RequirementSets {

// Linux XP2 RVA 0x23376c0
const char * TestAll::GetTypeName() { return "REQUIREMENTSET_TEST_ALL"; }

// Linux XP2 RVA 0x23376d0
void TestAll::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("Test All");
    info.Description("This requirement set is met if *all* of the inner requirements are met.");
}

} // namespace GameEffects::RequirementSets

namespace GameEffects::RequirementSets {

// Linux XP2 RVA 0x2430aa0
TestAll::~TestAll() = default;

} // namespace GameEffects::RequirementSets
