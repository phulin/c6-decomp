#include "GameEffects/Effects/AdjustPlayerUnitUpgradeDiscountPercent.hpp"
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

// Linux XP2 RVA 0x2351e80
const char * AdjustPlayerUnitUpgradeDiscountPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_UNIT_UPGRADE_DISCOUNT_PERCENT"; }

// Linux XP2 RVA 0x2351e90
void AdjustPlayerUnitUpgradeDiscountPercent::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
