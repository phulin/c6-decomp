#include "GameEffects/Requirements/CityHasHighAdjacencyDistrict.hpp"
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
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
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

    auto & signals = parameters.GameEffects.GetSignals();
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityHasHighAdjacencyDistrict.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityHasHighAdjacencyDistrict>> autoregCityHasHighAdjacencyDistrict;
}
