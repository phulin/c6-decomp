#include "GameEffects/Effects/AdjustPlayerGoldInterestPercent.hpp"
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

// Linux XP2 RVA 0x234ea80
const char * AdjustPlayerGoldInterestPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_GOLD_INTEREST_PERCENT"; }

// Linux XP2 RVA 0x234ea90
void AdjustPlayerGoldInterestPercent::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
