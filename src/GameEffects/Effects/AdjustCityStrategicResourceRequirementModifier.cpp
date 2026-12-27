#include "FixedPointT.inl"
#include "GameCore/City/BuildQueue.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/Effects/AdjustCityStrategicResourceRequirementModifier.hpp"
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
#include "au/GameEffects/Effects/AdjustCityStrategicResourceRequirementModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cf3c0
const char * AdjustCityStrategicResourceRequirementModifier::GetTypeName() { return "EFFECT_ADJUST_CITY_STRATEGIC_RESOURCE_REQUIREMENT_MODIFIER"; }

// Linux XP2 RVA 0x23cf3d0
void AdjustCityStrategicResourceRequirementModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("AdjustCityStrategicResourceRequirementModifier");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Description("Game Effect for adjusting the strategic resource cost modifier for units");
    info.Argument("Amount")
        .Description("The integer percent value of discount on strategic resources required for unit production")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

// Linux XP2 RVA 0x23cf430
bool AdjustCityStrategicResourceRequirementModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iDelta = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23cf4b0
bool AdjustCityStrategicResourceRequirementModifier::Apply(GameEffects::CityReference object) {
    object->EditBuildQueue().ChangeStrategicResourceRequirementModifier(m_iDelta);
    return true;
}

// Linux XP2 RVA 0x23cf4d0
bool AdjustCityStrategicResourceRequirementModifier::Remove(GameEffects::CityReference object) {
    object->EditBuildQueue().ChangeStrategicResourceRequirementModifier(static_cast<int>(0u - m_iDelta));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityStrategicResourceRequirementModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityStrategicResourceRequirementModifier>> autoregAdjustCityStrategicResourceRequirementModifier;
}
