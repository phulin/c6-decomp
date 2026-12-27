#include "FixedPointT.inl"
#include "GameCore/City/Gold.hpp"
#include "GameEffects/Effects/AdjustPlotPurchaseCost.hpp"
#include "GameCore/City/Instance.inl"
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
#include "au/GameEffects/Effects/AdjustPlotPurchaseCost.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2352df0
const char * AdjustPlotPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_PLOT_PURCHASE_COST"; }

// Linux XP2 RVA 0x2352e00
void AdjustPlotPurchaseCost::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2352e10
bool AdjustPlotPurchaseCost::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2352e90
bool AdjustPlotPurchaseCost::Apply(GameEffects::CityReference object) {
    object->EditGold().ChangePlotCostModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2352eb0
bool AdjustPlotPurchaseCost::Remove(GameEffects::CityReference object) {
    object->EditGold().ChangePlotCostModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlotPurchaseCost.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotPurchaseCost>> autoregAdjustPlotPurchaseCost;
}
