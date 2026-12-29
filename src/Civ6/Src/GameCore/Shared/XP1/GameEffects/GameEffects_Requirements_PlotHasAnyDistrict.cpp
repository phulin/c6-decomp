#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotHasAnyDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "au/GameEffects/Requirements/PlotHasAnyDistrict.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c6f10
// Linux XP2 RVA 0x23c6fe0
PlotHasAnyDistrict::~PlotHasAnyDistrict() {
    m_DistrictConstructedEventHandle.Unsubscribe();
    m_DistrictDestroyedEventHandle.Unsubscribe();
    m_DistrictPillagedEventHandle.Unsubscribe();
    m_DistrictRepairedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c6c40
const char* PlotHasAnyDistrict::GetTypeName() {
    return "REQUIREMENT_PLOT_HAS_ANY_DISTRICT";
}

// Linux XP2 RVA 0x23c6c50
void PlotHasAnyDistrict::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Test if a plot has any active district.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
    info.Argument("MustBeFunctioning")
        .Description("Require that the district be functioning (not pillaged).")
        .ArgumentType("bool")
        .DefaultValue("true");
}

// Linux XP2 RVA 0x23c6cb0
bool PlotHasAnyDistrict::PlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_bMustBeFunctioning = arguments.GetBooleanValue("MustBeFunctioning", true);

    m_DistrictConstructedEventHandle = parameters.GameEffects.GetSignals().OnDistrictConstructed.Subscribe(
        // Linux XP2 RVA 0x24180d0
        [this](GameCore::District::Instance* const& district, bool) {
            OnDistrictUpdated(district);
        });

    // Linux XP2 RVA 0x24181b0
    const auto changed = [this](GameCore::District::Instance* const& district) {
        OnDistrictUpdated(district);
    };
    m_DistrictDestroyedEventHandle = parameters.GameEffects.GetSignals().OnDistrictDestroyed.Subscribe(changed);
    if (m_bMustBeFunctioning) {
        m_DistrictPillagedEventHandle = parameters.GameEffects.GetSignals().OnDistrictPillaged.Subscribe(changed);
        m_DistrictRepairedEventHandle = parameters.GameEffects.GetSignals().OnDistrictRepaired.Subscribe(changed);
    }
    return true;
}

// Linux XP2 RVA 0x23c7000
GameEffects::RequirementState PlotHasAnyDistrict::TestPlot(
    const GameCore::Map::Plot::Instance* plot) {
    const auto* district = GameCore::City::CManager::GetDistrictAt(plot->GetLocation());
    if (!district) return GameEffects::RequirementState::NotMet;
    if (!GameCore::Rules::Districts::Get().IsActive(district))
        return GameEffects::RequirementState::NotMet;

    const auto& definitions = GameCore::Definitions::GetDistrictDefinitions();
    const auto* definition = definitions.Find(static_cast<unsigned>(district->GetType()));
    if (!definition) return GameEffects::RequirementState::NotMet;
    if (definition->IsInternalOnly()) return GameEffects::RequirementState::NotMet;
    if (m_bMustBeFunctioning && !GameCore::Rules::Districts::Get().IsFunctioning(district))
        return GameEffects::RequirementState::NotMet;
    return GameEffects::RequirementState::Met;
}

// Linux XP2 RVA 0x23c70a0
void PlotHasAnyDistrict::OnDistrictUpdated(const GameCore::District::Instance* district) {
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotIndex() == district->GetPlot()->GetIndex()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotHasAnyDistrict>> autoregPlotHasAnyDistrict;
}
