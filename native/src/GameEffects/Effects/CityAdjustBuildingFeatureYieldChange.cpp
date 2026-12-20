#include "GameEffects/Effects/CityAdjustBuildingFeatureYieldChange.hpp"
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

// Linux XP2 RVA 0x235e940
const char * CityAdjustBuildingFeatureYieldChange::GetTypeName() { return "EFFECT_ADJUST_BUILDING_FEATURE_YIELD_CHANGE"; }

// Linux XP2 RVA 0x235e950
void CityAdjustBuildingFeatureYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
    info.Argument("FeatureType")
        .ArgumentType("database")
        .DatabaseKind("KIND_FEATURE")
        .IsRequired();
    info.Argument("YieldType")
        .ArgumentType("database")
        .DatabaseKind("KIND_YIELD")
        .IsRequired();
}

} // namespace GameEffects::Effects
