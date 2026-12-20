#include "GameEffects/Effects/AdjustPlayerYieldChange.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2352520
const char * AdjustPlayerYieldChange::GetTypeName() { return "EFFECT_ADJUST_PLAYER_YIELD_CHANGE"; }

// Linux XP2 RVA 0x2352530
void AdjustPlayerYieldChange::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
