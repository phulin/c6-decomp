#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotDistrictIsFunctioning.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotDistrictIsFunctioning>> autoregPlotDistrictIsFunctioning;
}
