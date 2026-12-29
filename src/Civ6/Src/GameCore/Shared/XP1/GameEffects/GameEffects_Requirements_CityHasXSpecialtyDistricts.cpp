#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CityHasXSpecialtyDistricts.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasAnyWonder.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasResourceTypeImproved.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "au/GameEffects/Requirements/CityHasXSpecialtyDistricts.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b2ac0
const char * CityHasXSpecialtyDistricts::GetTypeName() { return "REQUIREMENT_CITY_HAS_X_SPECIALTY_DISTRICTS"; }

// Linux XP2 RVA 0x23b2ad0
void CityHasXSpecialtyDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Description("Checks the number of functioning (not pillaged) specialty districts a city contains is greater than or equal the provided amount.");
    info.Argument("Amount")
        .Description("The provided amount.")
        .ArgumentType("int")
        .DefaultValue("0");
    info.Argument("MustBeFunctioning")
        .Description("Require the district to be functioning (not pillaged).")
        .ArgumentType("bool")
        .DefaultValue("true");
}

// Linux XP2 RVA 0x23b2b60
bool CityHasXSpecialtyDistricts::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    auto* view = GetSubject()->TryQueryInterface<ICityInterface>();
    if (!view) view = GetContext()->TryQueryInterface<ICityInterface>();
    if (!view) return false;

    const GameEffects::ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", FixedPointT<8>(0)).AsInt();
    m_bMustBeFunctioning = args.GetBooleanValue("MustBeFunctioning", true);

    auto& signals = parameters.GameEffects.GetSignals();
    m_OnDistrictConstructedHandle = signals.OnDistrictConstructed.Subscribe(
        // Linux XP2 RVA 0x24105e0
        [this](const GameCore::District::Instance* district, bool) {
            OnDistrictUpdated(district);
        });
    // Linux XP2 RVA 0x24106c0
    const auto changed = [this](const GameCore::District::Instance* district) {
        OnDistrictUpdated(district);
    };
    m_OnDistrictDestroyedHandle = signals.OnDistrictDestroyed.Subscribe(changed);
    m_OnDistrictPillagedHandle = signals.OnDistrictPillaged.Subscribe(changed);
    m_OnDistrictRepairedHandle = signals.OnDistrictRepaired.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x23b2e60
// Linux XP2 RVA 0x23b2f30
CityHasXSpecialtyDistricts::~CityHasXSpecialtyDistricts() {
    m_OnDistrictConstructedHandle.Unsubscribe();
    m_OnDistrictDestroyedHandle.Unsubscribe();
    m_OnDistrictPillagedHandle.Unsubscribe();
    m_OnDistrictRepairedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b2f50
RequirementState CityHasXSpecialtyDistricts::Test() {
    auto* view = GetSubject()->TryQueryInterface<ICityInterface>();
    if (!view) view = GetContext()->QueryInterface<ICityInterface>();
    RequirementState result;
    if (view) {
        const auto* city = view->GetCity();
        if (city) {
            const auto count = city->GetDistricts().GetNumDistricts(true, true, false, true, m_bMustBeFunctioning);
            if (count >= m_Amount) {
                result = RequirementState::Met;
                goto done;
            }
        }
        result = RequirementState::NotMet;
    } else {
        result = RequirementState::NeverMet;
    }
done:
    return result;
}

// Linux XP2 RVA 0x23b2fe0
void CityHasXSpecialtyDistricts::OnDistrictUpdated(const GameCore::District::Instance * district) {
    if (!district) return;
    auto* view = GetSubject()->TryQueryInterface<ICityInterface>();
    if (!view) view = GetContext()->QueryInterface<ICityInterface>();
    if (!view) return;
    const auto city = view->GetCityComponentId();
    if (city.GetOwner() != district->GetOwner()) return;
    if (city.GetID() != district->GetCityID()) return;
    Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasXSpecialtyDistricts>> autoregCityHasXSpecialtyDistricts;
}
