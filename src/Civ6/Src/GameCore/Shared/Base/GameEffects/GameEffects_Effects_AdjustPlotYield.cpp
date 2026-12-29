#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlotYield.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_AllPlotYields.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameEffects/Effects/AdjustPlotYield.cpp.h"

#include <algorithm>
#include <iterator>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2352ed0
const char * AdjustPlotYield::GetTypeName() { return "EFFECT_ADJUST_PLOT_YIELD"; }

// Linux XP2 RVA 0x2352ee0
void AdjustPlotYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("AdjustPlotYield");
    info.Description("Adjusts the yield of a given plot by the specified values.");
    info.Argument("YieldType")
        .Description("One or more yield types separated by a comma.")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .DatabaseKind("KIND_YIELD")
        .IsRequired();
    info.Argument("Amount")
        .Description("The amount of yield change.  Must be either a single value or multiple to match each yield type.")
        .ArgumentType("int")
        .IsRequired();
}

// Linux XP2 RVA 0x2352f80
bool AdjustPlotYield::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);

    std::array<unsigned int, 32> yieldIndices;
    std::array<FixedPointT<8>, 32> amounts;
    const auto amountEnd = args.GetNumericValues("Amount", amounts);
    m_Amounts.reserve(static_cast<std::size_t>(amountEnd - amounts.begin()));
    std::transform(amounts.begin(), amountEnd, std::back_inserter(m_Amounts),
        // Linux XP2 RVA 0x23fcaa0
        [](const FixedPointT<8> & amount) { return amount.AsInt(); });

    const auto yieldEnd = args.GetDefinitionIndices(
        "YieldType", GameCore::Definitions::GetYieldDefinitions(), yieldIndices);
    std::transform(yieldIndices.begin(), yieldEnd, std::back_inserter(m_Yields),
        // Linux XP2 RVA 0x23fcab0
        [](const unsigned int & index) { return GameCore::YieldTypes(index); });

    if (m_Yields.size() > 0 && (m_Amounts.size() == 1 || m_Amounts.size() == m_Yields.size())) {
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2353110
bool AdjustPlotYield::Apply(const GameEffects::ModifierObjectReference & object, int) {
    GameEffects::IPlotYieldsInterface * plotYieldInterface =
        object->QueryInterface<GameEffects::IPlotYieldsInterface>();
    if (plotYieldInterface && m_Amounts.size() > 0 && m_Yields.size() > 0) {
        GameEffects::PlotYieldData & plotYields = plotYieldInterface->EditPlotYields();
        for (auto it = m_Yields.begin(); it != m_Yields.end(); ++it) {
            uint32_t distance = static_cast<uint32_t>(std::distance(m_Yields.begin(), it));
            uint32_t index = static_cast<uint32_t>(m_Amounts.size()) > distance ? distance : 0;
            const GameCore::YieldTypes yieldType = *it;
            const int amount = m_Amounts[index];
            plotYields.ChangePlotYield(yieldType, amount);
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2353270
bool AdjustPlotYield::Remove(const GameEffects::ModifierObjectReference & object, int) {
    GameEffects::IPlotYieldsInterface * plotYieldInterface =
        object->QueryInterface<GameEffects::IPlotYieldsInterface>();
    if (!plotYieldInterface || m_Amounts.size() == 0 || m_Yields.size() == 0) return false;

    GameEffects::PlotYieldData & plotYields = plotYieldInterface->EditPlotYields();
    for (auto it = m_Yields.begin(); it != m_Yields.end(); ++it) {
        uint32_t distance = static_cast<uint32_t>(std::distance(m_Yields.begin(), it));
        uint32_t index = static_cast<uint32_t>(m_Amounts.size()) > distance ? distance : 0;
        const GameCore::YieldTypes yieldType = *it;
        const int amount = static_cast<int>(0u - static_cast<unsigned int>(m_Amounts[index]));
        plotYields.ChangePlotYield(yieldType, amount);
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlotYield>> autoregAdjustPlotYield;
}
