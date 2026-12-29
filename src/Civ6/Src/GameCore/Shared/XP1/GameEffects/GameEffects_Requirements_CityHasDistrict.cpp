#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CityHasDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasDistrict>> autoregCityHasDistrict;
}
