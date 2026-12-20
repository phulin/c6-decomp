#include "GameEffects/Effects/AdjustPlayerCityTiles.hpp"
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

// Linux XP2 RVA 0x234e280
const char * AdjustPlayerCityTiles::GetTypeName() { return "EFFECT_ADJUST_PLAYER_CITY_TILES"; }

// Linux XP2 RVA 0x234e290
void AdjustPlayerCityTiles::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
