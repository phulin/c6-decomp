#include "GameEffects/Effects/AdjustGlobalWMDStockpile.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d0560
const char * AdjustGlobalWMDStockpile::GetTypeName() { return "EFFECT_ADJUST_GLOBAL_WMD_STOCKPILE"; }

} // namespace GameEffects::Effects
