#include "FixedPointT.inl"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "GameEffects/Effects/GrantImprovementAdjacentYields.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/GetYieldDefinitions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Improvement/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

#include <cstdint>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ae1f0
const char * GrantImprovementAdjacentYields::GetTypeName() { return "EFFECT_GRANT_IMPROVEMENT_ADJACENT_YIELDS"; }

// Linux XP2 RVA 0x23ae200
void GrantImprovementAdjacentYields::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ae210
bool GrantImprovementAdjacentYields::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iScalingFactor = args.GetNumericValue("ScalingFactor", 100).AsInt();
    return true;
}

// Linux XP2 RVA 0x23ae2a0
bool GrantImprovementAdjacentYields::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto * plotInterface = object->QueryInterface<GameEffects::IPlotInterface>();
    auto * map = GameCore::Context::Globals::EditMap();
    bool result = false;
    if (plotInterface && map && plotInterface->GetPlotLocation().IsValid()) {
        auto improvement = map->EditPlot(plotInterface->GetPlotLocation())->EditImprovement();
        if (improvement.IsValid()) {
            Data::TypedVariant changes;
            auto * changeMap = static_cast<Data::TypedVariantKeyedContainer *>(
                improvement.EditProperties().GetManager()->CreateVariantMap(changes));
            if (changeMap) {
                for (int direction = 0; direction < 6; ++direction) {
                    const auto * neighbor = map->GetAdjacentPlot(
                        plotInterface->GetPlotLocation(), static_cast<GameCore::DirectionTypes>(direction));
                    if (!neighbor) continue;
                    for (const auto * yield : GameCore::Definitions::GetYieldDefinitions()) {
                        const auto currentHash = yield->GetYieldTypeHash();
                        const auto current = static_cast<int>(changeMap->GetVariant(currentHash));
                        const auto updatedHash = yield->GetYieldTypeHash();
                        const auto value = neighbor->GetYield(
                            static_cast<GameCore::YieldTypes>(yield->GetCollectionIndex()));
                        const auto scaled = static_cast<int>(std::int64_t{value} * m_iScalingFactor / 100);
                        changeMap->SetVariant(updatedHash, static_cast<int>(std::int64_t{current} + scaled));
                    }
                }
                improvement.EditProperties().SetVariant(0x877b95f0u, std::move(changes));
                result = true;
            }
        }
    }
    return result;
}

// Linux XP2 RVA 0x23ae500
bool GrantImprovementAdjacentYields::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto * plotInterface = object->QueryInterface<GameEffects::IPlotInterface>();
    auto * map = GameCore::Context::Globals::EditMap();
    if (plotInterface && map && plotInterface->GetPlotLocation().IsValid()) {
        auto improvement = map->EditPlot(plotInterface->GetPlotLocation())->EditImprovement();
        if (improvement.IsValid()) {
            auto & properties = improvement.EditProperties();
            if (auto * changes = properties.FindVariant(0x877b95f0u)) changes->Clear();
            return true;
        }
    }
    return false;
}

} // namespace GameEffects::Effects
