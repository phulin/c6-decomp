#include "GameEffects/Effects/AdjustPlayerCapital.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d3180
const char * AdjustPlayerCapital::GetTypeName() { return "EFFECT_ADJUST_PLAYER_CAPITAL"; }

// Linux XP2 RVA 0x23d3190
void AdjustPlayerCapital::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
