#include "GameEffects/Requirements/CityIsPowered.hpp"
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
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f2100
const char * CityIsPowered::GetTypeName() { return "REQUIREMENT_CITY_IS_POWERED"; }

// Linux XP2 RVA 0x23f2110
void CityIsPowered::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f21d0
// Linux XP2 RVA 0x23f2230
CityIsPowered::~CityIsPowered() {
    m_OnCityPowerChanged.Unsubscribe();
}

// Linux XP2 RVA 0x23f22a0
void CityIsPowered::OnCityPowerChanged(const GameCore::City::Instance * city, bool) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23f2250
RequirementState CityIsPowered::Test() {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    return subject && subject->GetPower().IsFullyPowered()
        ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
