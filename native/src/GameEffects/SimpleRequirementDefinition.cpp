#include "GameEffects/SimpleRequirementDefinition.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/ArgumentDefinition.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x233b720
bool SimpleRequirementDefinition::Matches(GameEffects::IRequirementDefinition * other) const {
    return other && GetTypeId() == other->GetTypeId() && GetImpact() == other->GetImpact() &&
           GetLikeliness() == other->GetLikeliness() && GetProgressWeight() == other->GetProgressWeight() &&
           IsInverse() == other->IsInverse() && IsPersistent() == other->IsPersistent() &&
           IsReverse() == other->IsReverse() && IsTriggered() == other->IsTriggered() &&
           GetArguments() == other->GetArguments();
}

} // namespace GameEffects
