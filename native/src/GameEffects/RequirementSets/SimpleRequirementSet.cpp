#include "GameEffects/RequirementSets/SimpleRequirementSet.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSetParameters.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::RequirementSets {

// Linux XP2 RVA 0x2337170
bool SimpleRequirementSet::GetProgress(int &, int &) const { return false; }

// Linux XP2 RVA 0x23374f0
void SimpleRequirementSet::OnStateInvalid() { SetState(Test(), true); }

} // namespace GameEffects::RequirementSets
