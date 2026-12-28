#include "GameEffects/Requirements/PlotHasAnyDistrict.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Rules/Districts/Functions.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotHasAnyDistrict.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotHasAnyDistrict>> autoregPlotHasAnyDistrict;
}
