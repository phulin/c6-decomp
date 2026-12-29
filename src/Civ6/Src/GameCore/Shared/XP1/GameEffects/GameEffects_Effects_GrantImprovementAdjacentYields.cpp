#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_GrantImprovementAdjacentYields.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Reconstruction/inc/GameCore/Definitions/GetYieldDefinitions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/GrantImprovementAdjacentYields.cpp.h"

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
    if (map && plotInterface && plotInterface->GetPlotLocation().IsValid()) {
        GameCore::Map::Improvement::Instance rImprovement =
            map->EditPlot(plotInterface->GetPlotLocation())->EditImprovement();
        if (rImprovement.IsValid()) {
            Data::TypedVariant kInternalData;
            auto * pInternalData = static_cast<Data::TypedVariantKeyedContainer *>(
                    rImprovement.EditProperties().GetManager()->CreateVariantMap(kInternalData));
            if (pInternalData) {
                for (int dir = 0; dir < 6; ++dir) {
                    const GameCore::Map::Plot::Instance * neighbor = map->GetAdjacentPlot(
                        plotInterface->GetPlotLocation(), static_cast<GameCore::DirectionTypes>(dir));
                    if (neighbor != nullptr) {
                        for (const auto * pYieldDef : GameCore::Definitions::GetYieldDefinitions()) {
                            const int32_t iPreviousValue = static_cast<int>(
                                pInternalData->GetVariant(pYieldDef->GetYieldTypeHash()));
                            pInternalData->SetVariant(pYieldDef->GetYieldTypeHash(),
                                iPreviousValue + static_cast<int>(std::int64_t{neighbor->GetYield(
                                    static_cast<GameCore::YieldTypes>(pYieldDef->GetCollectionIndex()))}
                                    * m_iScalingFactor / 100));
                        }
                    }
                }
                rImprovement.EditProperties().SetVariant(0x877b95f0u, std::move(kInternalData));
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantImprovementAdjacentYields>> autoregGrantImprovementAdjacentYields;
}
