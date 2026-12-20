#include "GameEffects/Requirements/CityHasBuilding.hpp"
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

// Linux XP2 RVA 0x23753d0
const char * CityHasBuilding::GetTypeName() { return "REQUIREMENT_CITY_HAS_BUILDING"; }

// Linux XP2 RVA 0x23753e0
void CityHasBuilding::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2375620
// Linux XP2 RVA 0x23756d0
CityHasBuilding::~CityHasBuilding() {
    m_OnBuildingConstructedHandle.Unsubscribe();
    m_OnBuildingDestroyedHandle.Unsubscribe();
    m_OnBuildingPillagedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2375790
void CityHasBuilding::OnBuildingChanged(const GameCore::City::Instance * city, const GameCore::BuildingTypes) {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

} // namespace GameEffects::Requirements
