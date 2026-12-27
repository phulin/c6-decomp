#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustCityTourismLateEras.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityTourismLateEras.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2347f10
const char * AdjustCityTourismLateEras::GetTypeName() { return "EFFECT_ADJUST_CITY_TOURISM_LATE_ERAS"; }

// Linux XP2 RVA 0x2347f20
void AdjustCityTourismLateEras::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2347f30
bool AdjustCityTourismLateEras::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iModifier = args.GetNumericValue("Modifier", 0).AsInt();
    m_eMinEra = GameCore::EraTypes(args.GetDefinitionIndex("MinimumEra", GameCore::Definitions::GetEraDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2347ff0
bool AdjustCityTourismLateEras::Apply(GameEffects::CityReference object) {
    object->EditCulture().SetMinEraEnhancedTourismModifier(m_eMinEra, m_iModifier);
    return true;
}

// Linux XP2 RVA 0x2348010
bool AdjustCityTourismLateEras::Remove(GameEffects::CityReference object) {
    object->EditCulture().SetMinEraEnhancedTourismModifier(GameCore::EraTypes(-1), 0);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityTourismLateEras.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityTourismLateEras>> autoregAdjustCityTourismLateEras;
}
