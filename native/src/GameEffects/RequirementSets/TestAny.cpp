#include "GameEffects/RequirementSets/TestAny.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::RequirementSets {

// Linux XP2 RVA 0x23379f0
const char * TestAny::GetTypeName() { return "REQUIREMENTSET_TEST_ANY"; }

// Linux XP2 RVA 0x2337a00
void TestAny::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("Test Any");
    info.Description("This requirement set is met if *any* of the inner requirements are met.");
}

} // namespace GameEffects::RequirementSets

namespace GameEffects::RequirementSets {

// Linux XP2 RVA 0x2430ac0
TestAny::~TestAny() = default;

} // namespace GameEffects::RequirementSets
