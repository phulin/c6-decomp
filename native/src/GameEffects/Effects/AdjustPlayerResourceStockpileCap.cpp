#include "GameEffects/Effects/AdjustPlayerResourceStockpileCap.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d4620
const char * AdjustPlayerResourceStockpileCap::GetTypeName() { return "EFFECT_ADJUST_PLAYER_RESOURCE_STOCKPILE_CAP"; }

// Linux XP2 RVA 0x23d4630
void AdjustPlayerResourceStockpileCap::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
