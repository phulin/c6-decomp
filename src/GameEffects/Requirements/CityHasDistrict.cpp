#include "GameEffects/Requirements/CityHasDistrict.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Rules/Districts/Functions.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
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
#include "au/GameEffects/Requirements/CityHasDistrict.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b0340
const char * CityHasDistrict::GetTypeName() { return "REQUIREMENT_CITY_HAS_DISTRICT"; }

} // namespace GameEffects::Requirements

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b0350
void CityHasDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Description("Test if a city contains at least 1 instance of the District.");
    info.SubjectInterface<GameEffects::ICityInterface>();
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
        .Description("Require the district to be functioning (not pillaged).")
        .ArgumentType("bool")
        .DefaultValue("true");
}

// Linux XP2 RVA 0x23b0430
bool CityHasDistrict::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_DistrictType = static_cast<GameCore::DistrictTypes>(args.GetDefinitionIndex(
        "DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    m_bExactMatch = args.GetBooleanValue("ExactMatch", false);
    m_bMustBeFunctioning = args.GetBooleanValue("MustBeFunctioning", true);
    if (m_DistrictType == GameCore::DistrictTypes::NO_DISTRICT) return false;

    m_OnDistrictBuiltHandle = parameters.GameEffects.GetSignals().OnDistrictConstructed.Subscribe(
        // Linux XP2 RVA 0x240f410
        [this](const GameCore::District::Instance* district, bool) {
            const auto& subject = GetSubject();
            if (!subject) return;
            const auto* view = subject->QueryInterface<ICityInterface>();
            if (!view) return;
            if (view->GetCityComponentId() == district->GetCity()->GetComponentID()) Invalidate();
        });
    // Linux XP2 RVA 0x240f560
    const auto changed = [this](const GameCore::District::Instance* district) {
        const auto& subject = GetSubject();
        if (!subject) return;
        const auto* view = subject->QueryInterface<ICityInterface>();
        if (!view) return;
        if (view->GetCityComponentId() == district->GetCity()->GetComponentID()) Invalidate();
    };
    m_OnDistrictDestroyedHandle = parameters.GameEffects.GetSignals().OnDistrictDestroyed.Subscribe(changed);
    if (m_bMustBeFunctioning) {
        m_OnDistrictPillagedHandle = parameters.GameEffects.GetSignals().OnDistrictPillaged.Subscribe(changed);
        m_OnDistrictRepairedHandle = parameters.GameEffects.GetSignals().OnDistrictRepaired.Subscribe(changed);
    }
    return true;
}

// Linux XP2 RVA 0x23b0720
// Linux XP2 RVA 0x23b07f0
CityHasDistrict::~CityHasDistrict() {
    m_OnDistrictBuiltHandle.Unsubscribe();
    m_OnDistrictDestroyedHandle.Unsubscribe();
    m_OnDistrictPillagedHandle.Unsubscribe();
    m_OnDistrictRepairedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b0810
RequirementState CityHasDistrict::Test() {
    auto* cityInterface = GetSubject()->QueryInterface<ICityInterface>();
    if (cityInterface) {
        const auto* city = cityInterface->GetCity();
        if (city) {
            const auto& districts = city->GetDistricts();
            const auto count = districts.size();
            for (unsigned i = 0; i < count; ++i) {
                const auto& district = districts.GetDistrictByIndex(i);
                if (!district) continue;
                if (!GameCore::Rules::Districts::Get().IsActive(district)) continue;
                if (!GameCore::Rules::Districts::Get().DistrictsMatch(district, m_DistrictType, m_bExactMatch)) continue;
                if (m_bMustBeFunctioning) {
                    if (!GameCore::Rules::Districts::Get().IsFunctioning(district)) continue;
                }
                return RequirementState::Met;
            }
            if (m_bExactMatch && !GameCore::Context::Globals::GetPlayer(city->GetOwner()).GetDistricts().CanEverZone(m_DistrictType))
                return RequirementState::NeverMet;
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityHasDistrict.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasDistrict>> autoregCityHasDistrict;
}
