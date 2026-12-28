#include "GameEffects/Requirements/PlotPropertyMatches.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "Data/TypedVariant.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/GameEventHandler.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IUnitInterface.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotPropertyMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotPropertyMatches>> autoregPlotPropertyMatches;
}
