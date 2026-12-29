#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotUnitCityHasAnyDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "au/GameEffects/Requirements/PlotUnitCityHasAnyDistrict.cpp.h"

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
        m_OnUnitMovedEventHandle = parameters.GameEffects.GetSignals().OnUnitMoved.Subscribe(
            // Linux XP2 RVA 0x2418bb0
            [this](GameCore::Unit::Instance* unit, const GameCore::PlotCoord& from,
                   const GameCore::PlotCoord& to) {
                OnUnitMoved(unit, from, to);
            });
        m_OnDistrictConstructedHandle = parameters.GameEffects.GetSignals().OnDistrictConstructed.Subscribe(
            // Linux XP2 RVA 0x2418c90
            [this](const GameCore::District::Instance* district, bool) {
                OnDistrictUpdated(district);
            });
        // Linux XP2 RVA 0x2418d70
        auto changed = [this](const GameCore::District::Instance* district) {
            OnDistrictUpdated(district);
        };
        m_OnDistrictDestroyedHandle = parameters.GameEffects.GetSignals().OnDistrictDestroyed.Subscribe(changed);
        if (m_bMustBeFunctioning) {
            parameters.GameEffects.GetSignals().OnDistrictPillaged.Subscribe(changed);
            parameters.GameEffects.GetSignals().OnDistrictRepaired.Subscribe(changed);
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
    auto state = RequirementState::NotMet;
    auto* plotInterface = GetContext()->QueryInterface<IPlotInterface>();
    if (plotInterface) {
        const auto& pDistrict = GameCore::City::CManager::GetDistrictAt(plotInterface->GetPlotLocation());
        if (pDistrict) {
            if (GameCore::Rules::Districts::Get().IsActive(pDistrict) &&
                (!m_bMustBeFunctioning || GameCore::Rules::Districts::Get().IsFunctioning(pDistrict))) {
                const auto& districts = GameCore::Definitions::GetDistrictDefinitions();
                const auto& district = districts.Find(static_cast<unsigned>(pDistrict->GetType()));
                if (district && !district->IsInternalOnly())
                    state = RequirementState::Met;
            }
        }
    }
    return state;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotUnitCityHasAnyDistrict>> autoregPlotUnitCityHasAnyDistrict;
}
