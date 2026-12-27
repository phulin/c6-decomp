#include "FixedPointT.inl"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/Effects/AdjustImprovementProperty.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Improvement/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustImprovementProperty.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234d810
const char * AdjustImprovementProperty::GetTypeName() { return "EFFECT_ADJUST_IMPROVEMENT_PROPERTY"; }

// Linux XP2 RVA 0x234d820
void AdjustImprovementProperty::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234d830
bool AdjustImprovementProperty::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Key = GameCore::Utilities::MakeHash(args.GetStringValue("Key", "").c_str());
    return true;
}

// Linux XP2 RVA 0x234d920
bool AdjustImprovementProperty::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto * plotInterface = object->QueryInterface<GameEffects::IPlotInterface>();
    auto * map = GameCore::Context::Globals::EditMap();
    if (plotInterface && map && plotInterface->GetPlotLocation().IsValid()) {
        auto improvement = map->EditPlot(plotInterface->GetPlotLocation())->EditImprovement();
        if (improvement.IsValid()) {
            const auto * value = improvement.GetProperties().FindVariant(m_Key);
            int currentValue = value ? static_cast<int>(*value) : 0;
            improvement.EditProperties().SetVariant(m_Key, currentValue + m_Amount);
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x234da10
bool AdjustImprovementProperty::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto * plotInterface = object->QueryInterface<GameEffects::IPlotInterface>();
    auto * map = GameCore::Context::Globals::EditMap();
    if (plotInterface && map && plotInterface->GetPlotLocation().IsValid()) {
        auto improvement = map->EditPlot(plotInterface->GetPlotLocation())->EditImprovement();
        if (improvement.IsValid()) {
            const auto * value = improvement.GetProperties().FindVariant(m_Key);
            int currentValue = value ? static_cast<int>(*value) : 0;
            improvement.EditProperties().SetVariant(m_Key, currentValue - m_Amount);
            return true;
        }
    }
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustImprovementProperty.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementProperty>> autoregAdjustImprovementProperty;
}
