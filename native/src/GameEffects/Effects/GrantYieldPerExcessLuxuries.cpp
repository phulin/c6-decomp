#include "GameEffects/Effects/GrantYieldPerExcessLuxuries.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x236f070
bool GameEffects::Effects::GrantYieldPerExcessLuxuries::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236ef10
const char * GrantYieldPerExcessLuxuries::GetTypeName() { return "EFFECT_GRANT_YIELD_PER_EXCESS_LUXURIES"; }

// Linux XP2 RVA 0x236ef20
void GrantYieldPerExcessLuxuries::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
