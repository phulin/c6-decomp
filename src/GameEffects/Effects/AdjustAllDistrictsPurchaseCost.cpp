#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustAllDistrictsPurchaseCost.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustAllDistrictsPurchaseCost.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cd130
const char * AdjustAllDistrictsPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_ALL_DISTRICTS_PURCHASE_COST"; }

// Linux XP2 RVA 0x23cd140
void AdjustAllDistrictsPurchaseCost::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cd150
bool AdjustAllDistrictsPurchaseCost::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23cd1d0
bool AdjustAllDistrictsPurchaseCost::Apply(GameEffects::CityReference object) {
    const auto & districts = GameCore::Definitions::GetDistrictDefinitions();
    auto it = districts.begin();
    const auto end = districts.end();
    while (it != end) {
        const int index = (*it)->GetCollectionIndex();
        if (index != -1)
            object->EditGold().ChangeDistrictCostModifier(GameCore::DistrictTypes(index), m_iAmount);
        ++it;
    }
    return true;
}

// Linux XP2 RVA 0x23cd250
bool AdjustAllDistrictsPurchaseCost::Remove(GameEffects::CityReference object) {
    const auto & districts = GameCore::Definitions::GetDistrictDefinitions();
    auto it = districts.begin();
    const auto end = districts.end();
    while (it != end) {
        const int index = (*it)->GetCollectionIndex();
        if (index != -1)
            object->EditGold().ChangeDistrictCostModifier(
                GameCore::DistrictTypes(index), static_cast<int>(0u - m_iAmount));
        ++it;
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustAllDistrictsPurchaseCost.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllDistrictsPurchaseCost>> autoregAdjustAllDistrictsPurchaseCost;
}
