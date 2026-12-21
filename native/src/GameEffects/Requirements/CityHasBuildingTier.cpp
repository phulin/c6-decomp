#include "GameEffects/Requirements/CityHasBuildingTier.hpp"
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
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Buildings.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f1d00
const char * CityHasBuildingTier::GetTypeName() { return "REQUIREMENT_CITY_HAS_GOVERNMENT_BUILDING_TIER"; }

// Linux XP2 RVA 0x23f1d10
void CityHasBuildingTier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f1ef0
// Linux XP2 RVA 0x23f1f70
CityHasBuildingTier::~CityHasBuildingTier() {
    m_OnBuildingConstructedHandle.Unsubscribe();
    m_OnBuildingDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23f2000
void CityHasBuildingTier::OnBuildingConstructed(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes) {
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23f2080
void CityHasBuildingTier::OnBuildingDestroyed(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes) {
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetComponentID() == city->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23f1f90
RequirementState CityHasBuildingTier::Test() {
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* city = view ? view->GetCity() : nullptr;
    if (!city) return RequirementState::NotMet;
    GameCore::Context::Globals::GetPlayer(city->GetOwner());
    return city->GetBuildings().HasGovernmentTierBuilding(m_BuildingTier)
        ? RequirementState::Met : RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
