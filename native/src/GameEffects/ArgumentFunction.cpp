#include "GameEffects/ArgumentFunction.hpp"
#include "FixedPointT.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/RequirementParameters.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x2325c30
void ArgumentFunction::Add(GameEffects::ArgumentFunction * fn) { GetFunctions().push_back(fn); }

} // namespace GameEffects
