#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustDistrictProduction.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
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
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustDistrictProduction.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234a880
const char * AdjustDistrictProduction::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_PRODUCTION"; }

// Linux XP2 RVA 0x234a890
void AdjustDistrictProduction::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234a8a0
bool AdjustDistrictProduction::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_ProductionModifier = args.GetNumericValue("Amount", 0).AsInt();
    m_District = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x234a960
bool AdjustDistrictProduction::Apply(GameEffects::CityReference object) {
    auto & buildQueue = object->EditBuildQueue();
    auto & player = GameCore::Context::Globals::GetPlayer(object->GetOwner());
    m_District = player.GetDistricts().GetBuildDistrict(m_District);
    if (m_District != GameCore::DistrictTypes::NO_DISTRICT)
        buildQueue.ChangeProductionModifier(m_District, m_ProductionModifier);
    return true;
}

// Linux XP2 RVA 0x234a9c0
bool AdjustDistrictProduction::Remove(GameEffects::CityReference object) {
    auto & buildQueue = object->EditBuildQueue();
    auto & player = GameCore::Context::Globals::GetPlayer(object->GetOwner());
    m_District = player.GetDistricts().GetBuildDistrict(m_District);
    if (m_District != GameCore::DistrictTypes::NO_DISTRICT)
        buildQueue.ChangeProductionModifier(
            m_District, static_cast<int>(0u - static_cast<unsigned int>(m_ProductionModifier)));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDistrictProduction.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProduction>> autoregAdjustDistrictProduction;
}
