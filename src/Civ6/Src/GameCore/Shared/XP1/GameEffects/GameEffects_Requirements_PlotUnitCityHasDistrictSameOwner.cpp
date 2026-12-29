#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotUnitCityHasDistrictSameOwner.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "au/GameEffects/Requirements/PlotUnitCityHasDistrictSameOwner.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c8b50
// Linux XP2 RVA 0x23c8c20
PlotUnitCityHasDistrictSameOwner::~PlotUnitCityHasDistrictSameOwner() {
    m_OnDistrictConstructedHandle.Unsubscribe();
    m_OnDistrictDestroyedHandle.Unsubscribe();
    m_OnDistrictPillagedHandle.Unsubscribe();
    m_OnDistrictRepairedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c8750
const char* PlotUnitCityHasDistrictSameOwner::GetTypeName() {
    return "REQUIREMENT_PLOT_UNIT_CITY_HAS_DISTRICT_SAME_OWNER";
}

// Linux XP2 RVA 0x23c8760
void PlotUnitCityHasDistrictSameOwner::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Test a unit's current plot is owned by a city that contains the provided district (or suitable replacement) with the same owner as the unit.");
    info.SubjectInterface<GameEffects::IPlotInterface>();
    info.SubjectInterface<GameEffects::IUnitInterface>();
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
        .Description("Require that the district be functioning (not pillaged).")
        .ArgumentType("bool")
        .DefaultValue("true");
}

// Linux XP2 RVA 0x23c8850
bool PlotUnitCityHasDistrictSameOwner::PlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_eDistrictType = static_cast<GameCore::DistrictTypes>(arguments.GetDefinitionIndex(
        "DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    m_bExactMatch = arguments.GetBooleanValue("ExactMatch", false);
    m_bMustBeFunctioning = arguments.GetBooleanValue("MustBeFunctioning", true);

    bool initialized = false;
    const auto* plot = GetSubject()->QueryInterface<GameEffects::IPlotInterface>();
    if (plot && m_eDistrictType != static_cast<GameCore::DistrictTypes>(-1)) {
        m_OnDistrictConstructedHandle = parameters.GameEffects.GetSignals().OnDistrictConstructed.Subscribe(
            // Linux XP2 RVA 0x2418e50
            [this](const GameCore::District::Instance* district, bool) {
                OnDistrictUpdated(district);
            });
        // Linux XP2 RVA 0x2418f30
        const auto changed = [this](const GameCore::District::Instance* district) {
            OnDistrictUpdated(district);
        };
        m_OnDistrictDestroyedHandle = parameters.GameEffects.GetSignals().OnDistrictDestroyed.Subscribe(changed);
        if (m_bMustBeFunctioning) {
            m_OnDistrictPillagedHandle = parameters.GameEffects.GetSignals().OnDistrictPillaged.Subscribe(changed);
            m_OnDistrictRepairedHandle = parameters.GameEffects.GetSignals().OnDistrictRepaired.Subscribe(changed);
        }
        initialized = true;
    }
    return initialized;
}

// Linux XP2 RVA 0x23c8c40
GameEffects::RequirementState PlotUnitCityHasDistrictSameOwner::TestPlot(
    const GameCore::Map::Plot::Instance* plot) {
    RequirementState state = RequirementState::NotMet;
    auto* unitInterface = GetSubject()->QueryInterface<GameEffects::IUnitInterface>();
    if (unitInterface) {
        const auto owner = plot->GetOwner();
        if (owner != GameCore::PlayerTypes::NO_PLAYER && owner == unitInterface->GetUnitComponentId().GetOwner()) {
            const auto* pkCity = GameCore::City::CManager::GetCity(plot->GetCityAttributes().GetOwningCity());
            if (pkCity) {
                const auto& districts = pkCity->GetDistricts();
                if (districts.HasDistrict(m_eDistrictType, m_bMustBeFunctioning, !m_bExactMatch))
                    state = RequirementState::Met;
            }
        }
    } else {
        state = RequirementState::NeverMet;
    }
    return state;
}

// Linux XP2 RVA 0x23c8d10
void PlotUnitCityHasDistrictSameOwner::OnDistrictUpdated(
    const GameCore::District::Instance* district) {
    const auto* view = GetSubject()->QueryInterface<GameEffects::IPlotInterface>();
    if (!district || !view) return;
    const auto* plot = view->GetPlot();
    if (!plot) return;
    if (plot->GetCityAttributes().GetOwningCity() == district->GetCity()->GetComponentID())
        Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotUnitCityHasDistrictSameOwner>> autoregPlotUnitCityHasDistrictSameOwner;
}
