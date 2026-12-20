#include "GameEffects/Effects/CityLevyUnitsInTerritory.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x235f290
bool GameEffects::Effects::CityLevyUnitsInTerritory::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235eec0
const char * CityLevyUnitsInTerritory::GetTypeName() { return "EFFECT_CITY_LEVY_UNITS_IN_TERRITORY"; }

// Linux XP2 RVA 0x235eed0
void CityLevyUnitsInTerritory::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
