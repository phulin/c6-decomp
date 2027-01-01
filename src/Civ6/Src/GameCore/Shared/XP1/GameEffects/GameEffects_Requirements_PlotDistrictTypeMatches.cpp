#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotDistrictTypeMatches.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c6680
const char* PlotDistrictTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_DISTRICT_TYPE_MATCHES";
}

// Linux XP2 RVA 0x23c6690
void PlotDistrictTypeMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Test if a plot contains the specified District or a comparable match.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
    info.Argument("DistrictType")
        .Description("The type of the district to check for.")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .DatabaseKind("KIND_DISTRICT")
        .IsRequired();
    info.Argument("ExactMatch")
        .Description("Whether or not the district must be an exact match or if it can be a replacement district.")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("MustBeFunctioning")
        .Description("Require the district be functioning (not pillaged).")
        .ArgumentType("bool")
        .DefaultValue("true");
}

// Linux XP2 RVA 0x23c6770
bool PlotDistrictTypeMatches::PlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_eDistrictType = static_cast<GameCore::DistrictTypes>(arguments.GetDefinitionIndex(
        "DistrictType", GameCore::Definitions::GetDistrictDefinitions(), -1));
    m_bExactMatch = arguments.GetBooleanValue("ExactMatch", false);
    m_bMustBeFunctioning = arguments.GetBooleanValue("MustBeFunctioning", true);

    if (m_eDistrictType != static_cast<GameCore::DistrictTypes>(-1)) {
    auto& signals = parameters.GameEffects.GetSignals();
        m_DistrictBuiltEventHandle = signals.OnDistrictConstructed.Subscribe(
            // Linux XP2 RVA 0x2417f10
            [this](GameCore::District::Instance* const& district, bool) {
                OnDistrictUpdated(district);
            });
        // Linux XP2 RVA 0x2417ff0
        const auto changed = [this](GameCore::District::Instance* const& district) {
            OnDistrictUpdated(district);
        };
        m_DistrictDestroyedEventHandle = signals.OnDistrictDestroyed.Subscribe(changed);
        if (m_bMustBeFunctioning) {
            m_DistrictPillagedEventHandle = signals.OnDistrictPillaged.Subscribe(changed);
            m_DistrictRepairedEventHandle = signals.OnDistrictRepaired.Subscribe(changed);
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23c6a60
// Linux XP2 RVA 0x23c6b30
PlotDistrictTypeMatches::~PlotDistrictTypeMatches() {
    m_DistrictBuiltEventHandle.Unsubscribe();
    m_DistrictDestroyedEventHandle.Unsubscribe();
    m_DistrictPillagedEventHandle.Unsubscribe();
    m_DistrictRepairedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c6b50
GameEffects::RequirementState PlotDistrictTypeMatches::TestPlot(
    const GameCore::Map::Plot::Instance* plot) {
    const auto* district = GameCore::City::CManager::GetDistrictAt(plot->GetLocation());
    if (!district || !GameCore::Rules::Districts::Get().IsActive(district))
        return GameEffects::RequirementState::NotMet;
    if (!GameCore::Rules::Districts::Get().DistrictsMatch(
            district, m_eDistrictType, m_bExactMatch))
        return GameEffects::RequirementState::NotMet;
    if (m_bMustBeFunctioning && !GameCore::Rules::Districts::Get().IsFunctioning(district))
        return GameEffects::RequirementState::NotMet;
    return GameEffects::RequirementState::Met;
}

// Linux XP2 RVA 0x23c6be0
void PlotDistrictTypeMatches::OnDistrictUpdated(const GameEffects::DistrictReference & district) {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    if (view && view->GetPlotLocation() == district->GetLocation()) Invalidate();
}

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotDistrictTypeMatches>> autoregPlotDistrictTypeMatches;

} // namespace
