#include "FixedPointT.inl"
#include "GameCore/City/Districts.hpp"
#include "GameEffects/Effects/AdjustCityExtraDistricts.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityExtraDistricts.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23468a0
const char * AdjustCityExtraDistricts::GetTypeName() { return "EFFECT_ADJUST_CITY_EXTRA_DISTRICTS"; }

// Linux XP2 RVA 0x23468b0
void AdjustCityExtraDistricts::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23468c0
bool AdjustCityExtraDistricts::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2346940
bool AdjustCityExtraDistricts::Apply(GameEffects::CityReference object) {
    object->EditDistricts().ChangeExtraDistricts(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2346960
bool AdjustCityExtraDistricts::Remove(GameEffects::CityReference object) {
    object->EditDistricts().ChangeExtraDistricts(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityExtraDistricts.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraDistricts>> autoregAdjustCityExtraDistricts;
}
