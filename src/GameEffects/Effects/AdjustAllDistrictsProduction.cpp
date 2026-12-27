#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustAllDistrictsProduction.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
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
#include "au/GameEffects/Effects/AdjustAllDistrictsProduction.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23449f0
const char * AdjustAllDistrictsProduction::GetTypeName() { return "EFFECT_ADJUST_ALL_DISTRICTS_PRODUCTION"; }

// Linux XP2 RVA 0x2344a00
void AdjustAllDistrictsProduction::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2344a10
bool AdjustAllDistrictsProduction::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_NotSpecialty = args.GetBooleanValue("NotSpecialty", false);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2344ac0
bool AdjustAllDistrictsProduction::Apply(GameEffects::CityReference object) {
    const auto& districts = GameCore::Definitions::GetDistrictDefinitions();
    auto it = districts.begin();
    const auto end = districts.end();
    while (it != end) {
        const auto* district = *it;
        if (district && (!m_NotSpecialty || !district->IsRequiresPopulation())) {
            auto& buildQueue = object->EditBuildQueue();
            const auto districtType = GameCore::DistrictTypes(district->GetCollectionIndex());
            buildQueue.ChangeProductionModifier(districtType, m_Amount);
        }
        ++it;
    }
    return true;
}

// Linux XP2 RVA 0x2344b60
bool AdjustAllDistrictsProduction::Remove(GameEffects::CityReference object) {
    const auto& districts = GameCore::Definitions::GetDistrictDefinitions();
    auto it = districts.begin();
    const auto end = districts.end();
    while (it != end) {
        const auto* district = *it;
        if (district && (!m_NotSpecialty || district->IsRequiresPopulation())) {
            auto& buildQueue = object->EditBuildQueue();
            const auto districtType = GameCore::DistrictTypes(district->GetCollectionIndex());
            buildQueue.ChangeProductionModifier(
                districtType, static_cast<int>(0u - static_cast<unsigned>(m_Amount)));
        }
        ++it;
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustAllDistrictsProduction.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsProduction>> autoregAdjustAllDistrictsProduction;
}
