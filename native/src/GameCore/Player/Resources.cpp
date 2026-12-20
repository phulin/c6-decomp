#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/CityResource.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/RockBand.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b6c440
Resources::~Resources() { Uninitialize(); }

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2421670
void Resources::SetFullAccessOneStrategic(bool bNewValue) {
    m_bFullAccessOneStrategic = bNewValue;
}

// Linux XP2 RVA 0x242c590
void Resources::ChangePreventHarvestResource(int iChange) {
    m_iPreventHarvestResource = m_iPreventHarvestResource.get() + iChange;
}

// Linux XP2 RVA 0x27e84a0
const GameCore::Player::CityResourceAllocationArray & Resources::GetCityResourceAllocation() const {
    return m_aLuxuryAllocations.get();
}

// Linux XP2 RVA 0x2b6c640
void Resources::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x2b6da40
void Resources::ChangeFreeResources(GameCore::ResourceTypes resource, int amount) {
    ChangeResourceAmount(resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, amount);
}

// Linux XP2 RVA 0x2b74740
const GameCore::Player::Instance & Resources::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2b74b50
GameCore::Player::Instance & Resources::EditPlayer() {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2b74cb0
int Resources::GetExtraAmenitiesPerOwnedLuxuryResource() const {
    return m_iExtraAmenitiesPerOwnedLuxuryResource.get();
}

// Linux XP2 RVA 0x2b74cc0
int Resources::GetExtraAmenitiesPerOwnedBonusResource() const {
    return m_iExtraAmenitiesPerOwnedBonusResource.get();
}

// Linux XP2 RVA 0x2bcd3c0
int Resources::IsFullAccessOneStrategic() const {
    return m_bFullAccessOneStrategic.get();
}

// Linux XP2 RVA 0x20a12c0
GameCore::FixedPoint Resources::GetResourceAccumulationPerTurn(GameCore::ResourceTypes resource) const {
    return m_aAccumulatedResourcePerTurn.get()[static_cast<int>(resource)];
}

// Linux XP2 RVA 0x21c1450
GameCore::FixedPoint Resources::GetPowerResourceDemandPerTurn(GameCore::ResourceTypes resource) const {
    return m_aPowerResourceDemandPerTurn.get()[static_cast<int>(resource)];
}

// Linux XP2 RVA 0x2b6cf50
bool Resources::HasResource(GameCore::ResourceTypes resource, GameCore::ResourceOwnershipTypes ownership) const {
    return GetResourceAmount(resource, ownership, true) > 0;
}

// Linux XP2 RVA 0x2b6eeb0
void Resources::DoTurnResourceMaintenance() {
    m_aPowerResourceDemandPerTurn.edit().Reset();
    PayResourceMaintenanceCosts();
    SupplementCityPowerWithResources();
}

// Linux XP2 RVA 0x2b70450
int Resources::GetExtraAccumulationModifier(GameCore::ResourceTypes eResource) const {
    return eResource == ResourceTypes::NO_RESOURCE ? 0 : m_aiExtraAccumulationModifier.get()[static_cast<uint>(eResource)];
}

} // namespace GameCore::Player
