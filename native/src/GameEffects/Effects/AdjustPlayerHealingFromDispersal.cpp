#include "GameEffects/Effects/AdjustPlayerHealingFromDispersal.hpp"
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

// Linux XP2 RVA 0x23d3c60
const char * AdjustPlayerHealingFromDispersal::GetTypeName() { return "EFFECT_ADJUST_PLAYER_HEALING_FROM_DISPERSAL"; }

// Linux XP2 RVA 0x23d3c70
void AdjustPlayerHealingFromDispersal::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
