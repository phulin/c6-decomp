#include "GameCore/Player/ComponentID.inl"
#include "FixedPointT.inl"
#include "GameCore/Cache/City/CulturalIdentity.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x27121b0
CulturalIdentity::CulturalIdentity(GameCore::Cache::City::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27129c0
void CulturalIdentity::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    if (kEventData.m_kCulturalIdentity.m_eCommand == EventStream::Command::UPDATE)
        m_kValues = kEventData.m_kCulturalIdentity.m_kValues;
}

// Linux XP2 RVA 0x27129e0
GameCore::Cache::City::Instance * CulturalIdentity::GetCity() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x2779510
const GameCore::IdentityConversionOutcome CulturalIdentity::GetConversionOutcome() const {
    return m_kValues.m_eConversionOutcome;
}

// Linux XP2 RVA 0x2779840
bool CulturalIdentity::IsAlwaysFullyLoyal() const {
    return m_kValues.m_bAlwaysFullyLoyal;
}

// Linux XP2 RVA 0x27799a0
GameCore::PlayerTypes CulturalIdentity::GetPotentialTransferPlayer() const {
    return m_kValues.m_ePotentialTransferPlayer;
}

// Linux XP2 RVA 0x2779a60
const int CulturalIdentity::GetTurnsToConversion() const {
    return m_kValues.m_iTurnsToConversion;
}

// Linux XP2 RVA 0x2779b20
GameCore::LoyaltyLevels CulturalIdentity::GetLoyaltyLevel() const {
    return m_kValues.m_eLoyaltyLevel;
}

} // namespace GameCore::Cache::City

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x27121c0
void CulturalIdentity::Initialize(const GameCore::City::CulturalIdentity * pkCulturalIdentity, bool bInitailizeChildObjects) {
    Fill(pkCulturalIdentity, m_kValues);
}

// Linux XP2 RVA 0x2712940
void CulturalIdentity::Update(const GameCore::City::CulturalIdentity * pkCulturalIdentity, bool bUpdateChildObjects, bool bSyncCheck) {
    if (bSyncCheck) Check(pkCulturalIdentity, m_kValues);
    Fill(pkCulturalIdentity, m_kValues);
}

// Linux XP2 RVA 0x27798f0
GameCore::FixedPoint CulturalIdentity::GetLoyalty() const {
    return m_kValues.m_xLoyalty;
}

// Linux XP2 RVA 0x2779850
GameCore::FixedPoint CulturalIdentity::GetMaxLoyalty() const {
    return m_kValues.m_xMaxLoyalty;
}

// Linux XP2 RVA 0x2779930
GameCore::FixedPoint CulturalIdentity::GetLoyaltyPerTurn() const {
    return m_kValues.m_xLoyaltyPerTurn;
}

// Linux XP2 RVA 0x2779570
GameCore::FixedPoint CulturalIdentity::GetLoyaltyPerTurnFromIdentityPressureRatio() const {
    return m_kValues.m_xLoyaltyPerTurnFromIdentityPressureRatio;
}

// Linux XP2 RVA 0x27795b0
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromOwnership() const {
    return m_kValues.m_xIdentityPerTurnFromOwnership;
}

// Linux XP2 RVA 0x27795f0
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromMartialLaw() const {
    return m_kValues.m_xIdentityPerTurnFromMartialLaw;
}

// Linux XP2 RVA 0x27795d0
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromOccupation() const {
    return m_kValues.m_xIdentityPerTurnFromOccupation;
}

// Linux XP2 RVA 0x2779650
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromStarvation() const {
    return m_kValues.m_xIdentityPerTurnFromStarvation;
}

// Linux XP2 RVA 0x2779670
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromTradeRoutes() const {
    return m_kValues.m_xIdentityPerTurnFromTradeRoutes;
}

// Linux XP2 RVA 0x2779590
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromGovernor() const {
    return m_kValues.m_xIdentityPerTurnFromGovernor;
}

// Linux XP2 RVA 0x2779610
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromHappiness() const {
    return m_kValues.m_xIdentityPerTurnFromHappiness;
}

// Linux XP2 RVA 0x2779630
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromReligion() const {
    return m_kValues.m_xIdentityPerTurnFromReligion;
}

// Linux XP2 RVA 0x2779690
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromInfluenceTokens() const {
    return m_kValues.m_xIdentityPerTurnFromInfluenceTokens;
}

// Linux XP2 RVA 0x27796b0
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromModifiers() const {
    return m_kValues.m_xIdentityPerTurnFromModifiers;
}

// Linux XP2 RVA 0x27796e0
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromOriginalOwnership() const {
    return m_kValues.m_xIdentityPerTurnFromOriginalOwnership;
}

// Linux XP2 RVA 0x2779700
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromOwnershipBeforeOccupation() const {
    return m_kValues.m_xIdentityPerTurnFromOwnershipBeforeOccupation;
}

// Linux XP2 RVA 0x2779720
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromFreeCities() const {
    return m_kValues.m_xIdentityPerTurnFromFreeCities;
}

// Linux XP2 RVA 0x2779740
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromCityStates() const {
    return m_kValues.m_xIdentityPerTurnFromCityStates;
}

// Linux XP2 RVA 0x27129f0
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromNearbyOwnedCities() const {
    return GameCore::FixedPoint(0);
}

// Linux XP2 RVA 0x2712a00
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromNearbyForeignCities() const {
    return GameCore::FixedPoint(0);
}

// Linux XP2 RVA 0x2712a10
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromNearbyOwnedGovernors() const {
    GameCore::FixedPoint total(0);
    for (const auto& row : m_kValues.m_aGovernorIdentityPressures)
        if (row.eGovernorOwner == GetCity()->GetOwner()) total += row.xIdentityPressureFromGovernor;
    return total;
}

// Linux XP2 RVA 0x2712b90
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromNearbyOwnedGreatWorks() const {
    GameCore::FixedPoint total(0);
    for (const auto& row : m_kValues.m_aGreatWorkIdentityPressures)
        if (row.eGreatWorkOwner == GetCity()->GetOwner()) total += row.xIdentityPressureFromGreatWork;
    return total;
}

// Linux XP2 RVA 0x2712a90
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromNearbyForeignGovernors() const {
    GameCore::FixedPoint total(0);
    for (const auto& row : m_kValues.m_aGovernorIdentityPressures)
        if (row.eGovernorOwner != GetCity()->GetOwner()) total += row.xIdentityPressureFromGovernor;
    return total;
}

// Linux XP2 RVA 0x2712b10
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromNearbyForeignGreatWorks() const {
    GameCore::FixedPoint total(0);
    for (const auto& row : m_kValues.m_aGreatWorkIdentityPressures)
        if (row.eGreatWorkOwner != GetCity()->GetOwner()) total += row.xIdentityPressureFromGreatWork;
    return total;
}

// Linux XP2 RVA 0x2712c10
const GameCore::Cache::City::CulturalIdentity::CityIdentityPressureList & CulturalIdentity::GetCityIdentityPressures() const {
    return m_kValues.m_aCityIdentityPressures;
}

// Linux XP2 RVA 0x2712c20
const GameCore::Cache::City::CulturalIdentity::GovernorIdentityPressureList & CulturalIdentity::GetGovernorIdentityPressures() const {
    return m_kValues.m_aGovernorIdentityPressures;
}

// Linux XP2 RVA 0x2712c30
const GameCore::Cache::City::CulturalIdentity::GreatWorkIdentityPressureList & CulturalIdentity::GetGreatWorkIdentityPressures() const {
    return m_kValues.m_aGreatWorkIdentityPressures;
}

// Linux XP2 RVA 0x2712c40
const GameCore::Cache::City::CulturalIdentity::PlayerIdentityPresenceList & CulturalIdentity::GetPlayerIdentitiesInCity() const {
    return m_kValues.m_aPlayerIdentitiesPresent;
}

// Linux XP2 RVA 0x2712970
void CulturalIdentity::Check(const GameCore::City::CulturalIdentity * pkCulturalIdentity, const GameCore::Cache::City::CulturalIdentity::Values & kValues) {
    Values scratch;
    Fill(pkCulturalIdentity, scratch);
}

} // namespace GameCore::Cache::City
