#include "GameEffects/Effects/AdjustCityPreventMeleeAttackOuterDefenses.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cf250
const char * AdjustCityPreventMeleeAttackOuterDefenses::GetTypeName() { return "EFFECT_ADJUST_CITY_PREVENT_MELEE_ATTACK_OUTER_DEFENSES"; }

// Linux XP2 RVA 0x23cf260
void AdjustCityPreventMeleeAttackOuterDefenses::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cf270
bool AdjustCityPreventMeleeAttackOuterDefenses::Initialize(const GameEffects::EffectParameters &) { return true; }

} // namespace GameEffects::Effects
