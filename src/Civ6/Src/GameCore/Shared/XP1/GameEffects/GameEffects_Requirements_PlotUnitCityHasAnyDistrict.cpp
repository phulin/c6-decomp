#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotUnitCityHasAnyDistrict.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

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
    const GameEffects::ArgumentProcessor args(parameters);
    m_bMustBeFunctioning = args.GetBooleanValue("MustBeFunctioning", true);

    const auto& subject = GetSubject();
    auto* subjectPlotIFace = subject->QueryInterface<IPlotInterface>();
    if (subjectPlotIFace) {
        auto* subjectUnitInterface = subject->TryQueryInterface<IUnitInterface>();
        if (subjectUnitInterface) {
            // Linux XP2 RVA 0x2418bb0
            auto unit_listener = [this](GameCore::Unit::Instance* pkUnit, const GameCore::PlotCoord& kFrom,
                                        const GameCore::PlotCoord& kTo) {
                OnUnitMoved(pkUnit, kFrom, kTo);
            };
            // Linux XP2 RVA 0x2418c90
            auto district_listener1 = [this](const GameCore::District::Instance* pkDistrict, bool) {
                OnDistrictUpdated(pkDistrict);
            };
            // Linux XP2 RVA 0x2418d70
            auto district_listener2 = [this](const GameCore::District::Instance* pkDistrict) {
                OnDistrictUpdated(pkDistrict);
            };

            auto& gameEvents = parameters.GameEffects.GetSignals();
            m_OnUnitMovedEventHandle = gameEvents.OnUnitMoved.Subscribe(unit_listener);
            m_OnDistrictConstructedHandle = gameEvents.OnDistrictConstructed.Subscribe(district_listener1);
            m_OnDistrictDestroyedHandle = gameEvents.OnDistrictDestroyed.Subscribe(district_listener2);
            if (m_bMustBeFunctioning) {
                gameEvents.OnDistrictPillaged.Subscribe(district_listener2);
                gameEvents.OnDistrictRepaired.Subscribe(district_listener2);
            }
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23c84c0
// Linux XP2 RVA 0x23c85b0
PlotUnitCityHasAnyDistrict::~PlotUnitCityHasAnyDistrict() {
    m_OnUnitMovedEventHandle.Unsubscribe();
    m_OnDistrictConstructedHandle.Unsubscribe();
    m_OnDistrictDestroyedHandle.Unsubscribe();
    m_OnDistrictPillagedHandle.Unsubscribe();
    m_OnDistrictRepairedHandle.Unsubscribe();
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
    if (view && district) {
        const auto location = view->GetPlotLocation();
        if (location == district->GetLocation()) Invalidate();
    }
}

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotUnitCityHasAnyDistrict>> autoregPlotUnitCityHasAnyDistrict;

} // namespace
