#include "GameEffects/Requirements/CityHasXSpecialtyDistricts.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/CityHasAnyWonder.hpp"
#include "GameEffects/Requirements/CityHasResourceTypeImproved.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityHasXSpecialtyDistricts.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasXSpecialtyDistricts>> autoregCityHasXSpecialtyDistricts;
}
