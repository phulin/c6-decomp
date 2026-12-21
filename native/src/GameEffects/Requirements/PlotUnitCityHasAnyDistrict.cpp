#include "GameEffects/Requirements/PlotUnitCityHasAnyDistrict.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Rules/Districts/Functions.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c84c0
// Linux XP2 RVA 0x23c85b0
PlotUnitCityHasAnyDistrict::~PlotUnitCityHasAnyDistrict() {
    m_OnUnitMovedEventHandle.Unsubscribe();
    m_OnDistrictConstructedHandle.Unsubscribe();
    m_OnDistrictDestroyedHandle.Unsubscribe();
    m_OnDistrictPillagedHandle.Unsubscribe();
    m_OnDistrictRepairedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c8150
const char* PlotUnitCityHasAnyDistrict::GetTypeName() {
    return "REQUIREMENT_PLOT_UNIT_CITY_HAS_ANY_DISTRICT";
}

// Linux XP2 RVA 0x23c8160
void PlotUnitCityHasAnyDistrict::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Test if a plot has any active district. NOTE: This requirement will eventually be removed as it is a duplicate of REQUIREMENT_PLOT_HAS_ANY_DISTRICT.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
    info.Argument("MustBeFunctioning")
        .Description("Require that the district be functioning (not pillaged).")
        .ArgumentType("bool")
        .DefaultValue("true");
}

// Linux XP2 RVA 0x23c81c0
bool PlotUnitCityHasAnyDistrict::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    const GameEffects::ArgumentProcessor arguments(parameters);
    m_bMustBeFunctioning = arguments.GetBooleanValue("MustBeFunctioning", true);

    const auto& subject = GetSubject();
    const auto* plot = subject->QueryInterface<IPlotInterface>();
    if (!plot) return false;

    const auto* unit = subject->TryQueryInterface<IUnitInterface>();
    if (unit) {
        auto& signals = parameters.GameEffects.GetSignals();
        m_OnUnitMovedEventHandle = signals.OnUnitMoved.Subscribe(
            // Linux XP2 RVA 0x2418bb0
            [this](GameCore::Unit::Instance* unit, const GameCore::PlotCoord& from,
                   const GameCore::PlotCoord& to) {
                OnUnitMoved(unit, from, to);
            });
        m_OnDistrictConstructedHandle = signals.OnDistrictConstructed.Subscribe(
            // Linux XP2 RVA 0x2418c90
            [this](const GameCore::District::Instance* district, bool) {
                OnDistrictUpdated(district);
            });
        // Linux XP2 RVA 0x2418d70
        auto changed = [this](const GameCore::District::Instance* district) {
            OnDistrictUpdated(district);
        };
        m_OnDistrictDestroyedHandle = signals.OnDistrictDestroyed.Subscribe(changed);
        if (m_bMustBeFunctioning) {
            signals.OnDistrictPillaged.Subscribe(changed);
            signals.OnDistrictRepaired.Subscribe(changed);
        }
    }
    return true;
}

// Linux XP2 RVA 0x23c8680
void PlotUnitCityHasAnyDistrict::OnUnitMoved(
    GameCore::Unit::Instance * pUnit,
    const GameCore::PlotCoord &,
    const GameCore::PlotCoord &) {
    const auto* subject = GetSubject()->TryQueryInterface<IUnitInterface>();
    if (subject && subject->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23c86f0
void PlotUnitCityHasAnyDistrict::OnDistrictUpdated(const GameCore::District::Instance* district) {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    if (!district) return;
    if (!view) return;
    if (view->GetPlotLocation() == district->GetLocation()) Invalidate();
}

// Linux XP2 RVA 0x23c85d0
RequirementState PlotUnitCityHasAnyDistrict::Test() {
    const auto* view = GetContext()->QueryInterface<IPlotInterface>();
    if (!view) return RequirementState::NotMet;
    const auto* district = GameCore::City::CManager::GetDistrictAt(view->GetPlotLocation());
    if (!district) return RequirementState::NotMet;
    if (!GameCore::Rules::Districts::Get().IsActive(district)) return RequirementState::NotMet;
    if (m_bMustBeFunctioning && !GameCore::Rules::Districts::Get().IsFunctioning(district))
        return RequirementState::NotMet;
    const auto& definitions = GameCore::Definitions::GetDistrictDefinitions();
    const auto* definition = definitions.Find(static_cast<unsigned>(district->GetType()));
    if (definition) return static_cast<RequirementState>(definition->IsInternalOnly());
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
