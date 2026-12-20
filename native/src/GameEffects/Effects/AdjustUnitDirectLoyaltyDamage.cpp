#include "GameEffects/Effects/AdjustUnitDirectLoyaltyDamage.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a9350
const char * AdjustUnitDirectLoyaltyDamage::GetTypeName() { return "EFFECT_ADJUST_UNIT_DIRECT_LOYALTY_DAMAGE"; }

// Linux XP2 RVA 0x23a9360
void AdjustUnitDirectLoyaltyDamage::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
