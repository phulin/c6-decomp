#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotPropertyMatches.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_GameEventHandler.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "au/GameEffects/Requirements/PlotPropertyMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238ecb0
void PlotPropertyMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238ef40
// Linux XP2 RVA 0x238efc0
PlotPropertyMatches::~PlotPropertyMatches() {
    m_PlotPropertyChangedEventHandle.Unsubscribe();
    m_UnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238eca0
const char* PlotPropertyMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_PROPERTY_MATCHES";
}

// Linux XP2 RVA 0x238ecc0
bool PlotPropertyMatches::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    const auto& subject = GetSubject();
    if (!subject->QueryInterface<IPlotInterface>()) return false;
    const auto* unit = subject->TryQueryInterface<IUnitInterface>();

    GameEffects::ArgumentProcessor arguments(parameters);
    m_propertyKey = GameCore::Utilities::MakeHash(arguments.GetStringValue("PropertyName", "").c_str());
    m_propertyMinimum = arguments.GetNumericValue("PropertyMinimum", FixedPointT<8>(0)).AsInt();

    auto& signals = parameters.GameEffects.GetSignals();
    m_PlotPropertyChangedEventHandle = signals.OnPlotPropertyChanged.Subscribe(
        // Linux XP2 RVA 0x2407140
        [this](GameCore::PlotCoord location, uint key, int changeType) {
            OnPlotPropertyChanged(location, key, changeType);
        });
    if (unit) {
        m_UnitMovedEventHandle = parameters.GameEffects.GetGameEventHandler().WhenUnitMoves(
            unit->GetUnitComponentId(),
            // Linux XP2 RVA 0x2407240
            [this](GameCore::Unit::Instance*, const GameCore::PlotCoord&, const GameCore::PlotCoord&) {
                Invalidate();
            });
    }
    return true;
}

// Linux XP2 RVA 0x238efe0
RequirementState PlotPropertyMatches::Test() {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    if (!view) return RequirementState::NeverMet;
    const auto* plot = view->GetPlot();
    if (!plot) return RequirementState::NotMet;
    const auto* value = plot->GetDynamicProperties().FindVariant(m_propertyKey);
    return value && static_cast<int>(*value) >= m_propertyMinimum ? RequirementState::Met : RequirementState::NotMet;
}

// Linux XP2 RVA 0x238f050
void PlotPropertyMatches::OnPlotPropertyChanged(GameCore::PlotCoord location, uint, int) {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    if (!view) return;
    const auto index = view->GetPlotIndex();
    const auto* plot = GameCore::Context::Globals::GetMap()->GetPlot(location);
    if (plot && index == plot->GetIndex()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotPropertyMatches>> autoregPlotPropertyMatches;
}
