#include "GameEffects/Effects/AdjustWMDMaintenanceModifier.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a9e70
const char * AdjustWMDMaintenanceModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_WMD_MAINTENANCE_MODIFIER"; }

// Linux XP2 RVA 0x23a9e80
void AdjustWMDMaintenanceModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
