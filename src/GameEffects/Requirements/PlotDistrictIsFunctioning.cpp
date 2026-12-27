#include "GameEffects/Requirements/PlotDistrictIsFunctioning.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Rules/Districts/Functions.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "au/GameEffects/Requirements/PlotDistrictIsFunctioning.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c5ed0
// Linux XP2 RVA 0x23c5fa0
PlotDistrictIsFunctioning::~PlotDistrictIsFunctioning() {
    m_DistrictBuiltEventHandle.Unsubscribe();
    m_DistrictDestroyedEventHandle.Unsubscribe();
    m_DistrictPillagedEventHandle.Unsubscribe();
    m_DistrictRepairedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c5c90
const char* PlotDistrictIsFunctioning::GetTypeName() {
    return "REQUIREMENT_PLOT_DISTRICT_IS_FUNCTIONING";
}

// Linux XP2 RVA 0x23c5ca0
void PlotDistrictIsFunctioning::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Test if a plot contains a functioning district.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
}

// Linux XP2 RVA 0x23c6030
void PlotDistrictIsFunctioning::OnDistrictUpdated(const GameEffects::DistrictReference & district) {
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotLocation() == district->GetLocation()) Invalidate();
}

// Linux XP2 RVA 0x23c5cc0
bool PlotDistrictIsFunctioning::PlotRequirement_OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_DistrictBuiltEventHandle = signals.OnDistrictConstructed.Subscribe(
        // Linux XP2 RVA 0x2417b90
        [this](GameCore::District::Instance* const& district, bool) {
            OnDistrictUpdated(district);
        });
    // Linux XP2 RVA 0x2417c70
    const auto changed = [this](GameCore::District::Instance* const& district) {
        OnDistrictUpdated(district);
    };
    m_DistrictDestroyedEventHandle = signals.OnDistrictDestroyed.Subscribe(changed);
    m_DistrictPillagedEventHandle = signals.OnDistrictPillaged.Subscribe(changed);
    m_DistrictRepairedEventHandle = signals.OnDistrictRepaired.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x23c5fc0
RequirementState PlotDistrictIsFunctioning::TestPlot(const GameCore::Map::Plot::Instance* plot) {
    RequirementState state = RequirementState::NotMet;
    const GameCore::District::Instance * const& pDistrict =
        GameCore::City::CManager::GetDistrictAt(plot->GetLocation());
    if (pDistrict && GameCore::Rules::Districts::Get().IsFunctioning(pDistrict)) {
        const auto& districts = GameCore::Definitions::GetDistrictDefinitions();
        const GameCore::Definition::District * const& district =
            districts.Find(static_cast<unsigned>(pDistrict->GetType()));
        if (district && !district->IsInternalOnly())
            state = RequirementState::Met;
    }
    return state;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotDistrictIsFunctioning.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotDistrictIsFunctioning>> autoregPlotDistrictIsFunctioning;
}
