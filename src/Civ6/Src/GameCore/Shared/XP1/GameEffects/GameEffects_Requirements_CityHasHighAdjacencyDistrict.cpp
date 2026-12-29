#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CityHasHighAdjacencyDistrict.h"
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
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "au/GameEffects/Requirements/CityHasHighAdjacencyDistrict.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b1b60
const char * CityHasHighAdjacencyDistrict::GetTypeName() { return "REQUIREMENT_CITY_HAS_HIGH_ADJACENCY_DISTRICT"; }

// Linux XP2 RVA 0x23b1b70
void CityHasHighAdjacencyDistrict::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b1b80
bool CityHasHighAdjacencyDistrict::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_Yield = static_cast<GameCore::YieldTypes>(args.GetDefinitionIndex(
        "YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_Amount = args.GetNumericValue("Amount", FixedPointT<8>(0)).AsInt();
    m_District = static_cast<GameCore::DistrictTypes>(args.GetDefinitionIndex(
        "DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));

    auto& signals = parameters.GameEffects.GetSignals();
    m_OnDistrictConstructedHandle = signals.OnDistrictConstructed.Subscribe(
        // Linux XP2 RVA 0x240fe70
        [this](const GameCore::District::Instance * district, bool) {
            OnDistrictConstructed(district);
        });
    m_OnDistrictDestroyedHandle = signals.OnDistrictDestroyed.Subscribe(
        // Linux XP2 RVA 0x240ff50
        [this](const GameCore::District::Instance * district) {
            OnDistrictDestroyed(district);
        });
    return true;
}

// Linux XP2 RVA 0x23b1db0
// Linux XP2 RVA 0x23b1e30
CityHasHighAdjacencyDistrict::~CityHasHighAdjacencyDistrict() {
    m_OnDistrictConstructedHandle.Unsubscribe();
    m_OnDistrictDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b1e50
RequirementState CityHasHighAdjacencyDistrict::Test() {
    auto* view = GetSubject()->QueryInterface<ICityInterface>();
    if (!view) view = GetContext()->QueryInterface<ICityInterface>();
    RequirementState result;
    if (view) {
        const auto* city = view->GetCity();
        if (city) {
            const auto* district = city->GetDistricts().GetDistrict(m_District, true);
            if (district) {
                result = RequirementState::Met;
                if (district->GetAdjacencyYield(m_Yield, false) >= m_Amount) goto done;
            }
        }
    }
    result = RequirementState::NotMet;
done:
    return result;
}

// Linux XP2 RVA 0x23b1ee0
void CityHasHighAdjacencyDistrict::OnDistrictConstructed(const GameCore::District::Instance * district) {
    if (!district) return;
    const auto * view = GetSubject()->QueryInterface<ICityInterface>();
    if (!view) return;
    const auto * city = view->GetCity();
    if (!city) return;
    if (city->GetID() == district->GetCityID()) Invalidate();
}

// Linux XP2 RVA 0x23b1f40
void CityHasHighAdjacencyDistrict::OnDistrictDestroyed(const GameCore::District::Instance * district) {
    if (!district) return;
    const auto * view = GetSubject()->QueryInterface<ICityInterface>();
    if (!view) return;
    const auto * city = view->GetCity();
    if (!city) return;
    if (city->GetID() == district->GetCityID()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasHighAdjacencyDistrict>> autoregCityHasHighAdjacencyDistrict;
}
