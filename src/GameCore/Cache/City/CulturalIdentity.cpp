#include "GameCore/Cache/City/CulturalIdentity.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/City/Founding.hpp"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x27121b0
CulturalIdentity::CulturalIdentity(GameCore::Cache::City::Instance * pkParent) : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27121c0
void CulturalIdentity::Initialize(const GameCore::City::CulturalIdentity * pkCulturalIdentity, bool,
    const Simulation::Identity::Context& world) {
    Fill(pkCulturalIdentity, m_kValues, world);
}

// Linux XP2 RVA 0x27121d0
void CulturalIdentity::Fill(const GameCore::City::CulturalIdentity * pkCulturalIdentity, GameCore::Cache::City::CulturalIdentity::Values & kValues,
    const Simulation::Identity::Context& world) {
    using Q8 = FixedPointT<8>;
    const auto& local = *pkCulturalIdentity;
    auto& v = kValues;
    v.m_xLoyalty.raw = local.GetLoyalty();
    v.m_xMaxLoyalty = world.rules.maximum;
    v.m_xLoyaltyPerTurn.raw = local.IsAlwaysFullyLoyal(world) ? 0 : local.CalculateLoyaltyPerTurn(world);
    v.m_aPlayerIdentitiesPresent.clear();
    for (const auto& row : local.accumulated) {
        v.m_aPlayerIdentitiesPresent.push_back({PlayerTypes(row.player), Q8::FromRaw(row.amount_q8),
                                                Q8::FromRaw(local.CalculateIdentityPerTurn(world, row.player))});
    }

    const auto cityID = [](const auto* source) {
        const auto id = source->GetCity().growth.GetCity().GetComponentID();
        return GameCore::Player::CityID(PlayerTypes(id.GetOwner()), id.GetID());
    };
    v.m_aCityIdentityPressures.clear();
    std::vector<GameCore::City::CityIdentityPressure> cities;
    const Simulation::Identity::PressureQuery query{world, local.owner, local.location, local.liberator};
    v.m_xLoyaltyPerTurnFromIdentityPressureRatio.raw = query.GetLoyaltyPerTurnFromIdentityPressureRatio(&cities);
    for (const auto& row : cities) {
        v.m_aCityIdentityPressures.push_back({cityID(row.source), Q8::FromRaw(row.GetIdentityPressureTotal()),
            Q8::FromRaw(row.ownership_q8), Q8::FromRaw(row.population_q8),
            Q8::FromRaw(row.age_q8), Q8::FromRaw(row.modifiers_q8)});
    }
    v.m_aGovernorIdentityPressures.clear();
    Simulation::Identity::Nearby governors;
    local.GetIdentityPerTurnFromNearbyGovernors(world, -1, &governors);
    for (const auto& row : governors)
        v.m_aGovernorIdentityPressures.push_back(
            {cityID(row.source), PlayerTypes(row.player), Q8::FromRaw(row.amount_q8)});
    v.m_aGreatWorkIdentityPressures.clear();
    Simulation::Identity::Nearby works;
    local.GetIdentityPerTurnFromNearbyGreatWorks(world, -1, &works);
    for (const auto& row : works)
        v.m_aGreatWorkIdentityPressures.push_back(
            {cityID(row.source), PlayerTypes(row.player), Q8::FromRaw(row.amount_q8)});

    v.m_xIdentityPerTurnFromOwnership.raw = local.GetIdentityPerTurnFromOwnership(world);
    v.m_xIdentityPerTurnFromMartialLaw.raw = local.GetIdentityPerTurnFromMartialLaw(world);
    v.m_xIdentityPerTurnFromOccupation.raw = local.GetIdentityPerTurnFromOccupation(world);
    v.m_xIdentityPerTurnFromStarvation.raw = local.GetIdentityPerTurnFromStarvation(world);
    v.m_xIdentityPerTurnFromTradeRoutes.raw = local.GetIdentityPerTurnFromTradeRoutes(world);
    v.m_xIdentityPerTurnFromGovernor.raw = local.GetIdentityPerTurnFromGovernor();
    v.m_xIdentityPerTurnFromHappiness.raw = local.GetIdentityPerTurnFromHappiness(world);
    v.m_xIdentityPerTurnFromReligion.raw = local.GetIdentityPerTurnFromReligion(world);
    v.m_xIdentityPerTurnFromInfluenceTokens.raw = local.GetIdentityPerTurnFromInfluenceTokens(world);
    v.m_xIdentityPerTurnFromModifiers.raw = local.GetIdentityPerTurnFromModifiers();
    v.m_xIdentityPerTurnFromOriginalOwnership.raw = local.GetIdentityPerTurnFromOriginalOwnership(world);
    v.m_xIdentityPerTurnFromOwnershipBeforeOccupation.raw = local.GetIdentityPerTurnFromOwnershipBeforeOccupation(world);
    v.m_xIdentityPerTurnFromFreeCities.raw = local.GetIdentityPerTurnFromFreeCities(world);
    v.m_xIdentityPerTurnFromCityStates.raw = local.GetIdentityPerTurnFromCityStates(world);
    v.m_ePotentialTransferPlayer = PlayerTypes(local.GetPotentialTransferPlayer(world));
    v.m_eMartialLawTargetPlayer = PlayerTypes(local.GetMartialLawTarget());
    v.m_eConversionOutcome = local.GetConversionOutcome();
    v.m_iTurnsToConversion = local.GetTurnsToConversion();
    v.m_bAlwaysFullyLoyal = local.IsAlwaysFullyLoyal(world);
    v.m_eLoyaltyLevel = LoyaltyLevels(GameCore::City::Growth::GetLoyaltyLevel(local.GetLoyalty()));
}

// Linux XP2 RVA 0x2712940
void CulturalIdentity::Update(const GameCore::City::CulturalIdentity * pkCulturalIdentity, bool, bool bSyncCheck,
    const Simulation::Identity::Context& world) {
    if (bSyncCheck) Check(pkCulturalIdentity, m_kValues, world);
    Fill(pkCulturalIdentity, m_kValues, world);
}

// Linux XP2 RVA 0x2712970
void CulturalIdentity::Check(const GameCore::City::CulturalIdentity * pkCulturalIdentity, const GameCore::Cache::City::CulturalIdentity::Values &,
    const Simulation::Identity::Context& world) {
    Values scratch;
    Fill(pkCulturalIdentity, scratch, world);
}

// Linux XP2 RVA 0x27129c0
void CulturalIdentity::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    if (kEventData.m_kCulturalIdentity.m_eCommand == EventStream::Command::UPDATE)
        m_kValues = kEventData.m_kCulturalIdentity.m_kValues;
}

// Linux XP2 RVA 0x27129e0
GameCore::Cache::City::Instance * CulturalIdentity::GetCity() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x27129f0
FixedPointT<8> CulturalIdentity::GetIdentityPerTurnFromNearbyOwnedCities() const {
    return {};
}

// Linux XP2 RVA 0x2712a00
FixedPointT<8> CulturalIdentity::GetIdentityPerTurnFromNearbyForeignCities() const {
    return {};
}

// Linux XP2 RVA 0x2712a10
FixedPointT<8> CulturalIdentity::GetIdentityPerTurnFromNearbyOwnedGovernors() const {
    unsigned total = 0;
    for (const auto& row : m_kValues.m_aGovernorIdentityPressures)
        if (row.eGovernorOwner == GetCity()->GetOwner()) total += row.xIdentityPressureFromGovernor.raw;
    return FixedPointT<8>::FromRaw(static_cast<int>(total));
}

// Linux XP2 RVA 0x2712a90
FixedPointT<8> CulturalIdentity::GetIdentityPerTurnFromNearbyForeignGovernors() const {
    unsigned total = 0;
    for (const auto& row : m_kValues.m_aGovernorIdentityPressures)
        if (row.eGovernorOwner != GetCity()->GetOwner()) total += row.xIdentityPressureFromGovernor.raw;
    return FixedPointT<8>::FromRaw(static_cast<int>(total));
}

// Linux XP2 RVA 0x2712b10
FixedPointT<8> CulturalIdentity::GetIdentityPerTurnFromNearbyForeignGreatWorks() const {
    unsigned total = 0;
    for (const auto& row : m_kValues.m_aGreatWorkIdentityPressures)
        if (row.eGreatWorkOwner != GetCity()->GetOwner()) total += row.xIdentityPressureFromGreatWork.raw;
    return FixedPointT<8>::FromRaw(static_cast<int>(total));
}

// Linux XP2 RVA 0x2712b90
FixedPointT<8> CulturalIdentity::GetIdentityPerTurnFromNearbyOwnedGreatWorks() const {
    unsigned total = 0;
    for (const auto& row : m_kValues.m_aGreatWorkIdentityPressures)
        if (row.eGreatWorkOwner == GetCity()->GetOwner()) total += row.xIdentityPressureFromGreatWork.raw;
    return FixedPointT<8>::FromRaw(static_cast<int>(total));
}

// Linux XP2 RVA 0x2712c10
const CulturalIdentity::CityIdentityPressureList & CulturalIdentity::GetCityIdentityPressures() const {
    return m_kValues.m_aCityIdentityPressures;
}

// Linux XP2 RVA 0x2712c20
const CulturalIdentity::GovernorIdentityPressureList & CulturalIdentity::GetGovernorIdentityPressures() const {
    return m_kValues.m_aGovernorIdentityPressures;
}

// Linux XP2 RVA 0x2712c30
const CulturalIdentity::GreatWorkIdentityPressureList & CulturalIdentity::GetGreatWorkIdentityPressures() const {
    return m_kValues.m_aGreatWorkIdentityPressures;
}

// Linux XP2 RVA 0x2712c40
const CulturalIdentity::PlayerIdentityPresenceList & CulturalIdentity::GetPlayerIdentitiesInCity() const {
    return m_kValues.m_aPlayerIdentitiesPresent;
}

// Linux XP2 RVA 0x2779510
const GameCore::IdentityConversionOutcome CulturalIdentity::GetConversionOutcome() const {
    return m_kValues.m_eConversionOutcome;
}

// Linux XP2 RVA 0x2779570
FixedPointT<8> CulturalIdentity::GetLoyaltyPerTurnFromIdentityPressureRatio() const {
    return m_kValues.m_xLoyaltyPerTurnFromIdentityPressureRatio;
}

// Linux XP2 RVA 0x2779590
FixedPointT<8> CulturalIdentity::GetIdentityPerTurnFromGovernor() const {
    return m_kValues.m_xIdentityPerTurnFromGovernor;
}

// Linux XP2 RVA 0x27795b0
FixedPointT<8> CulturalIdentity::GetIdentityPerTurnFromOwnership() const {
    return m_kValues.m_xIdentityPerTurnFromOwnership;
}

// Linux XP2 RVA 0x27795d0
FixedPointT<8> CulturalIdentity::GetIdentityPerTurnFromOccupation() const {
    return m_kValues.m_xIdentityPerTurnFromOccupation;
}

// Linux XP2 RVA 0x27795f0
FixedPointT<8> CulturalIdentity::GetIdentityPerTurnFromMartialLaw() const {
    return m_kValues.m_xIdentityPerTurnFromMartialLaw;
}

// Linux XP2 RVA 0x2779610
FixedPointT<8> CulturalIdentity::GetIdentityPerTurnFromHappiness() const {
    return m_kValues.m_xIdentityPerTurnFromHappiness;
}

// Linux XP2 RVA 0x2779630
FixedPointT<8> CulturalIdentity::GetIdentityPerTurnFromReligion() const {
    return m_kValues.m_xIdentityPerTurnFromReligion;
}

// Linux XP2 RVA 0x2779650
FixedPointT<8> CulturalIdentity::GetIdentityPerTurnFromStarvation() const {
    return m_kValues.m_xIdentityPerTurnFromStarvation;
}

// Linux XP2 RVA 0x2779670
FixedPointT<8> CulturalIdentity::GetIdentityPerTurnFromTradeRoutes() const {
    return m_kValues.m_xIdentityPerTurnFromTradeRoutes;
}

// Linux XP2 RVA 0x2779690
FixedPointT<8> CulturalIdentity::GetIdentityPerTurnFromInfluenceTokens() const {
    return m_kValues.m_xIdentityPerTurnFromInfluenceTokens;
}

// Linux XP2 RVA 0x27796b0
FixedPointT<8> CulturalIdentity::GetIdentityPerTurnFromModifiers() const {
    return m_kValues.m_xIdentityPerTurnFromModifiers;
}

// Linux XP2 RVA 0x27796e0
FixedPointT<8> CulturalIdentity::GetIdentityPerTurnFromOriginalOwnership() const {
    return m_kValues.m_xIdentityPerTurnFromOriginalOwnership;
}

// Linux XP2 RVA 0x2779700
FixedPointT<8> CulturalIdentity::GetIdentityPerTurnFromOwnershipBeforeOccupation() const {
    return m_kValues.m_xIdentityPerTurnFromOwnershipBeforeOccupation;
}

// Linux XP2 RVA 0x2779720
FixedPointT<8> CulturalIdentity::GetIdentityPerTurnFromFreeCities() const {
    return m_kValues.m_xIdentityPerTurnFromFreeCities;
}

// Linux XP2 RVA 0x2779740
FixedPointT<8> CulturalIdentity::GetIdentityPerTurnFromCityStates() const {
    return m_kValues.m_xIdentityPerTurnFromCityStates;
}

// Linux XP2 RVA 0x2779840
bool CulturalIdentity::IsAlwaysFullyLoyal() const {
    return m_kValues.m_bAlwaysFullyLoyal;
}

// Linux XP2 RVA 0x2779850
FixedPointT<8> CulturalIdentity::GetMaxLoyalty() const {
    return m_kValues.m_xMaxLoyalty;
}

// Linux XP2 RVA 0x27798f0
FixedPointT<8> CulturalIdentity::GetLoyalty() const {
    return m_kValues.m_xLoyalty;
}

// Linux XP2 RVA 0x2779930
FixedPointT<8> CulturalIdentity::GetLoyaltyPerTurn() const {
    return m_kValues.m_xLoyaltyPerTurn;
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
