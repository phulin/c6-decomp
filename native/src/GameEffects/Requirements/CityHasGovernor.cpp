#include "GameEffects/Requirements/CityHasGovernor.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b1140
void CityHasGovernor::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
