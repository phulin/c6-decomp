#include "FixedPointT.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Player/ComponentID.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/Player/Techs.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/PlotCoord.inl"
#include "Types/Vector.inl"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Game/Signals.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b622f0
const GameCore::Player::Instance & Religion::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2b624b0
GameCore::Player::Instance & Religion::EditPlayer() {
    return *m_pPlayer;
}

} // namespace GameCore::Player

#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameAttribute.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CityReligiousPressure.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "AutoVariable/Functions.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "String/BasicT.inl"
#include <utility>
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b5e670
Religion::~Religion() = default;

} // namespace GameCore::Player

namespace GameCore {
extern YieldTypes YIELD_FAITH;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x20deaa0
GameCore::FixedPoint Religion::GetFaithBalance() const {
    return m_xFaithBalance.get();
}

// Linux XP2 RVA 0x2b35630
void Religion::ChangeFaithRateChange(GameCore::FixedPoint xDelta) {
    SetFaithRateChange(GetFaithRateChange() + xDelta);
}

// Linux XP2 RVA 0x2b60d20
void Religion::SetFaithRateChange(GameCore::FixedPoint xNewValue) {
    if (m_xFaithRateChange.get() != xNewValue) {
        m_xFaithRateChange = xNewValue;
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xb3495127u, 0x36053ec2u), static_cast<int>(GetPlayer().GetID()));
    }
}

// Linux XP2 RVA 0x2b60d80
void Religion::SetFaithBalance(GameCore::FixedPoint xNewValue) {
    if (m_xFaithBalance.get() != xNewValue) {
        m_xFaithBalance = xNewValue;
        GameCore::Context::Globals::GetGame()->GetSignals().OnFaithEarned.Dispatch(GetPlayer().GetID(), xNewValue);
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xb3495127u, 0xbc4e7323u), static_cast<int>(GetPlayer().GetID()));
    }
}

// Linux XP2 RVA 0x2b5fad0
void Religion::ChangeFaithBalance(GameCore::FixedPoint iDelta) {
    SetFaithBalance(m_xFaithBalance.get().AddClamped(iDelta, nullptr));
}

// Linux XP2 RVA 0x2b5ee20
GameCore::ReligionTypes Religion::GetReligionTypeCreated() const {
    const GameCore::Game::ReligionData* pReligion = m_pGameReligion->GetReligionCreatedByPlayer(GetPlayer().GetID());
    return pReligion ? pReligion->m_eReligion : GameCore::ReligionTypes(-1);
}

// Linux XP2 RVA 0x2b5fb10
bool Religion::HasCreatedPantheon() const {
    return GetPantheon() != GameCore::BeliefTypes(-1);
}

// Linux XP2 RVA 0x2b60fc0
bool Religion::HasCreatedReligion() const {
    const GameCore::Game::ReligionData* pReligion = m_pGameReligion->GetReligionCreatedByPlayer(GetPlayer().GetID());
    return pReligion && pReligion->m_eReligion > GameCore::ReligionTypes(0);
}

// Linux XP2 RVA 0x2b5fb20

bool Religion::CanCreatePantheon(bool bCheckFaithTotal) const {
    const auto* kCapabilities = GameCore::Context::Globals::GetContext()->GetCapabilities();
    if (!kCapabilities->HasCapability(0xb9fc347cu)) return false;
    if (HasCreatedPantheon()) return false;
    if (HasCreatedReligion()) return false;
    if (!m_pGameReligion->CanFoundPantheonThisTurn(GetPlayer().GetID())) return false;
    if (!bCheckFaithTotal) return true;
    return !(GetFaithBalance() < GameCore::FixedPoint(m_pGameReligion->GetMinimumFaithNextPantheon()));
}

// Linux XP2 RVA 0x2b61020
bool Religion::IsReligionCreatedBy(GameCore::ReligionTypes eReligion, GameCore::PlayerTypes ePlayer) const {
    const GameCore::Game::ReligionData* pReligion = GetReligionCreated();
    return pReligion && pReligion->m_eReligion == eReligion && pReligion->m_eFounder == ePlayer;
}

// Linux XP2 RVA 0x2b61050
bool Religion::HasReligiousFoundingUnit() const {
    const auto& kUnits = GameCore::Definitions::GetUnitDefinitions();
    for (auto it = kUnits.begin(); it != kUnits.end(); ++it) {
        if ((*it)->IsFoundReligion() &&
            GetPlayer().GetUnits().GetNumUnitsOfType(static_cast<GameCore::UnitTypes>((*it)->GetCollectionIndex())) > 0)
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b60e30
bool Religion::CanAffordUnit(uint uiCityID, GameCore::UnitTypes eUnit,
                             GameCore::MilitaryFormationTypes eFormation) const {
    const GameCore::City::Instance* pkCity = GetPlayer().GetCities().Find(uiCityID);
    if (pkCity) {
        const int iFaithCost = pkCity->GetGold().GetUnitPurchaseCost(GameCore::YIELD_FAITH, eUnit, eFormation);
        if (iFaithCost <= GetFaithBalance().AsInt()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b60eb0
bool Religion::CanAffordBuilding(uint uiCityID, GameCore::BuildingTypes eBuilding) const {
    const GameCore::City::Instance* pkCity = GetPlayer().GetCities().Find(uiCityID);
    if (pkCity) {
        const int iFaithCost = pkCity->GetGold().GetBuildingPurchaseCost(GameCore::YIELD_FAITH, eBuilding);
        if (iFaithCost <= GetFaithBalance().AsInt()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b60f30
bool Religion::CanAffordDistrict(uint uiCityID, GameCore::DistrictTypes eDistrict) const {
    const GameCore::City::Instance* pkCity = GetPlayer().GetCities().Find(uiCityID);
    if (pkCity) {
        const int iFaithCost = pkCity->GetGold().GetDistrictPurchaseCost(GameCore::YIELD_FAITH, eDistrict);
        if (iFaithCost <= GetFaithBalance().AsInt()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b5fdb0
bool Religion::GetEnableWallAttackWholeGameSameReligionPromotionClass(
    GameCore::UnitPromotionClassTypes ePromotionClass) const {
    const int iIndex = static_cast<int>(GameCore::Types::GetIndex(ePromotionClass));
    const int iSize = static_cast<int>(m_aiEnableWallAttackWholeGameSameReligionPromotionClass.get().size());
    if (iIndex == -1 || iSize <= iIndex) return false;
    return m_aiEnableWallAttackWholeGameSameReligionPromotionClass.get()[static_cast<uint>(iIndex)] > 0;
}

// Linux XP2 RVA 0x2b616f0
void Religion::SetSpreadModifier(int iSpreadMultiplier, GameCore::TechTypes eSpreadEnhancingTech,
                                 int iTechEnabledSpreadMultiplier) {
    m_iSpreadMultiplier = iSpreadMultiplier;
    m_eSpreadEnhancingTech = eSpreadEnhancingTech;
    m_iTechEnabledSpreadMultiplier = iTechEnabledSpreadMultiplier;
}

// Linux XP2 RVA 0x2b61740
int Religion::GetUnitsReligionStrengthByReligion(GameCore::ReligionTypes eReligion) const {
    if (eReligion == GameCore::ReligionTypes(-1)) return 0;
    const auto* pReligion = GameCore::Definitions::GetReligionDefinitions().Find(static_cast<uint>(eReligion));
    const int iIndex = static_cast<int>(pReligion->GetCollectionIndex());
    return m_aUnitsReligionStrengthByReligion.get()[static_cast<size_t>(iIndex)];
}

// Linux XP2 RVA 0x2b605b0
void Religion::AddBeliefYield(GameCore::BeliefYieldTypes eBeliefYieldType, GameCore::YieldTypes eYield,
                              int iAmount, int iPerXItems, GameCore::DistrictTypes eDistrict) {
    GameCore::Player::BeliefYield kYield;
    kYield.m_eBeliefYield = eBeliefYieldType;
    kYield.m_eYield = eYield;
    kYield.m_iAmount = iAmount;
    kYield.m_iPerXItems = iPerXItems;
    kYield.m_eDistrict = eDistrict;
    m_BeliefYields.edit().push_back(kYield);
}

// Linux XP2 RVA 0x2b60620
int Religion::GetReligiousBuildingYieldMultiplier(GameCore::YieldTypes eYield, bool bIsFounder) const {
    int iReturnValue = 0;
    auto it = m_BuildingYieldModifiers.get().begin();
    const auto kEnd = m_BuildingYieldModifiers.get().end();
    for (; it != kEnd; ++it) {
        if (it->m_eYield == eYield && (bIsFounder || !it->m_bFounderOnly))
            iReturnValue += it->m_iMultiplier;
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b60680
void Religion::AddReligiousBuildingModifier(GameCore::YieldTypes eYield, int iMultiplier, bool bFounderOnly) {
    GameCore::Player::ReligionBuildingYieldModifier kModifier;
    kModifier.m_eYield = eYield;
    kModifier.m_iMultiplier = iMultiplier;
    kModifier.m_bFounderOnly = bFounderOnly;
    m_BuildingYieldModifiers.edit().push_back(kModifier);
}

// Linux XP2 RVA 0x2b606e0
GameCore::BuildingTypes Religion::GetWorshipBuilding() const {
    const GameCore::Game::ReligionData* pReligion = m_pGameReligion->GetReligionCreatedByPlayer(GetPlayer().GetID());
    if (pReligion && pReligion->m_BuildingsEnabled.size() > 0)
        return pReligion->m_BuildingsEnabled[0];
    return GameCore::BuildingTypes(-1);
}

// Linux XP2 RVA 0x2b5ee50

GameCore::ReligionTypes Religion::GetReligionInMajorityOfCities() const {
    const auto& kCollection = GameCore::Definitions::GetReligionDefinitions();
    int iNumReligions = kCollection.GetCount();
    if (iNumReligions <= 0) return GameCore::ReligionTypes(-1);

    eastl::vector<int, eastl::allocator> aTempCounts;
    aTempCounts.resize(static_cast<uint>(iNumReligions), 0);
    int iTotalCities = 0;
    for (auto city = GetPlayer().GetCities().Begin(); city != GetPlayer().GetCities().End();
         ++iTotalCities, ++city) {
        GameCore::ReligionTypes eReligion = city->GetReligion().GetMajorityReligion();
        const uint iReligion = static_cast<uint>(eReligion);
        if (iReligion + 1U >= 2U) ++aTempCounts[iReligion];
    }

    GameCore::ReligionTypes eMostPopular = GameCore::ReligionTypes(-1);
    int iCountMostPopular = 0;
    for (int iI = 1; iI < iNumReligions; ++iI) {
        if (aTempCounts[static_cast<uint>(iI)] > iCountMostPopular) {
            iCountMostPopular = aTempCounts[static_cast<uint>(iI)];
            eMostPopular = static_cast<GameCore::ReligionTypes>(iI);
        }
    }
    return iCountMostPopular > iTotalCities / 2 ? eMostPopular : GameCore::ReligionTypes(-1);
}

// Linux XP2 RVA 0x2b60740

void Religion::SpreadReligionFromOneCity(GameCore::ReligionTypes eReligion,
                                          GameCore::City::Instance* pkCity) {
    if (!pkCity) return;
    const auto& kPlayers = GameCore::Player::Manager::GetInstance().GetWasEverAlive();
    const auto playersEnd = kPlayers.end();
    for (auto player = kPlayers.begin(); player != playersEnd; ++player) {
        auto& kCities = (*player)->EditCities();
        for (auto city = kCities.Begin(); city != kCities.End(); ++city) {
            if (city->GetLocation().x == pkCity->GetLocation().x &&
                city->GetLocation().y == pkCity->GetLocation().y) continue;
            GameCore::FixedPoint xPressure = GetAdjacentCityReligiousPressure(eReligion, pkCity, &*city);
            if (xPressure > GameCore::FixedPoint(0)) {
                city->EditReligion().AddReligiousPressure(
                    GameCore::City::ReligiousFollowerChangeReason(2), eReligion, xPressure,
                    GameCore::PlayerTypes(-1));
                city->EditReligion().SetNextReligionDirty();
            }
        }
    }
}

// Linux XP2 RVA 0x2b60910
GameCore::FixedPoint Religion::GetAdjacentCityReligiousPressure(
    GameCore::ReligionTypes eReligion, const GameCore::City::Instance* pkFromCity,
    const GameCore::City::Instance* pkToCity) const {
    GameCore::FixedPoint xPressure(0);
    const auto& kGameReligion = GameCore::Game::Religion::Get();
    const auto* pFromReligion = kGameReligion.GetReligion(pkFromCity->GetReligion().GetMajorityReligion());
    const auto* pToReligion = kGameReligion.GetReligion(pkToCity->GetReligion().GetMajorityReligion());
    if (pFromReligion && pToReligion && pFromReligion != pToReligion) {
        const GameCore::AllianceTypes allianceType =
            GameCore::Context::Globals::GetPlayer(pFromReligion->m_eFounder)
                .GetDiplomacy().GetAllianceType(pToReligion->m_eFounder);
        const auto* pAlliance = GameCore::Definitions::GetAllianceDefinitions().Find(0xd71225deu);
        if (pAlliance && allianceType ==
            static_cast<GameCore::AllianceTypes>(pAlliance->GetCollectionIndex()))
            return xPressure;
    }

    if (pkToCity->GetReligion().IsReligionIgnorePressure()) {
        const auto* pFounded = GameCore::Context::Globals::GetPlayer(pkToCity->GetOwner())
            .GetReligion().GetReligionCreated();
        if (pFounded && pFounded->m_eReligion != eReligion) return xPressure;
    }

    const int iSpreadDistance = GetSpreadDistance();
    int iDistance = GameCore::Context::Globals::GetMap()->GetPlotDistance(
        pkFromCity->GetLocation(), pkToCity->GetLocation());
    if (iDistance <= iSpreadDistance &&
        pkFromCity->GetReligion().GetMajorityReligion() == eReligion)
        xPressure += pkFromCity->GetReligion().GetPressureFromCity();

    auto& kTrade = GameCore::Trade::Manager::Get();
    if (pkFromCity->GetReligion().GetMajorityReligion() == eReligion) {
        if (kTrade.HasOutgoingRoute(pkFromCity->GetComponentID(), pkToCity->GetComponentID()))
            xPressure += kTrade.CalculateDestinationReligiousPressureFromPotentialRoute(
                pkFromCity->GetComponentID(), pkToCity->GetComponentID(), eReligion);
        if (kTrade.HasOutgoingRoute(pkToCity->GetComponentID(), pkFromCity->GetComponentID()))
            xPressure += kTrade.CalculateOriginReligiousPressureFromPotentialRoute(
                pkToCity->GetComponentID(), pkFromCity->GetComponentID(), eReligion);
    }
    return xPressure;
}

// Linux XP2 RVA 0x2b60c00

void Religion::ApplyReligiousCombatImpact(GameCore::ReligionTypes eWinningReligion,
                                           GameCore::ReligionTypes eLosingReligion,
                                           GameCore::PlotCoord kLocation,
                                           GameCore::PlayerTypes eResponsiblePlayer,
                                           bool bCapture) {
    int iRange = GameCore::Context::Globals::GetParameters()->RELIGION_SPREAD_RANGE_COMBAT_VICTORY();
    int iPressure = GameCore::Context::Globals::GetParameters()->RELIGION_SPREAD_COMBAT_VICTORY();
    if (bCapture) {
        iRange = GameCore::Context::Globals::GetParameters()->RELIGION_SPREAD_RANGE_UNIT_CAPTURE();
        iPressure = GameCore::Context::Globals::GetParameters()->RELIGION_SPREAD_UNIT_CAPTURE();
    }
    GameCore::FixedPoint xPressureRemoved(0);
    if (eLosingReligion != GameCore::ReligionTypes(-1)) {
        const auto* pLosingReligion = GameCore::Game::Religion::Get().GetReligion(eLosingReligion);
        if (pLosingReligion) {
            const int iCombatLoss = GameCore::Context::Globals::GetPlayer(pLosingReligion->m_eFounder)
                .GetReligion().GetCombatLoss();
            xPressureRemoved = ((iCombatLoss + 100) * iPressure) / 100;
        }
    }
    SpreadReligiousPressure(eWinningReligion, eLosingReligion, kLocation, eResponsiblePlayer,
                            iPressure, xPressureRemoved, iRange);
}

// Linux XP2 RVA 0x2b5fbd0
void Religion::SpreadMyReligion() {
    const GameCore::ReligionTypes eReligion = GetReligionTypeCreated();
    if (eReligion == GameCore::ReligionTypes(-1)) return;
    const auto& players = GameCore::Player::Manager::GetInstance().GetWasEverAlive();
    for (auto* pkLoopPlayer : players) {
        auto& kPlayerCities = pkLoopPlayer->EditCities();
        auto city = kPlayerCities.Begin();
        while (city != kPlayerCities.End()) {
            if (city->GetReligion().GetMajorityReligion() == eReligion)
                SpreadReligionFromOneCity(eReligion, &*city);
            ++city;
        }
    }
}

// Linux XP2 RVA 0x2b5fcd0
void Religion::CheckNotifications() {
    const auto* kCapabilities = GameCore::Context::Globals::GetContext()->GetCapabilities();
    if (kCapabilities->HasCapability(0xb9fc347cu))
        GameCore::Reporting::Notification::Send(GetPlayer().GetID(),
            GameCore::Reporting::Notification::Type(0x9456ed4au));
    if (kCapabilities->HasCapability(0xf3113a05u)) {
        GameCore::Reporting::Notification::Send(GetPlayer().GetID(),
            GameCore::Reporting::Notification::Type(0xa6fdd52eu));
        GameCore::Reporting::Notification::Send(GetPlayer().GetID(),
            GameCore::Reporting::Notification::Type(0x276cf66cu));
    }
}

// Linux XP2 RVA 0x2b5f430
void Religion::DoReligion() {
    const GameCore::FixedPoint xFaith = GetFaithYield();
    CheckNewPurchases(xFaith);
    ChangeFaithBalance(xFaith);
    if (!HasCreatedPantheon() && CanCreatePantheon(true) && !GetPlayer().IsHuman())
        EditPlayer().GetReligiousAI().ChoosePantheon();
    SpreadMyReligion();
    GameCore::Game::Religion::Edit().UpdateNextReligionForCities();
    CheckNotifications();
}

// Linux XP2 RVA 0x2b5f500
GameCore::FixedPoint Religion::GetFaithYield() const {
    return CalculateFaithYield(false).Value();
}

// Linux XP2 RVA 0x2b5fe00

GameAttribute Religion::CalculateFaithYield(bool bIncludeSteps) const {
    GameAttribute kYield(bIncludeSteps, GameCore::FixedPoint(0), GameCore::FixedPoint(0));
    if (GetPlayer().GetCulture().IsInAnarchy()) {
        kYield.Base().AddStep("LOC_PLAYER_YIELD_FAITH_FROM_ANARCHY");
        return kYield;
    }

    const auto& kCities = GetPlayer().GetCities();
    if (kCities.GetCount() > 0) {
        TrackedValue xFromCities(bIncludeSteps, GameCore::FixedPoint(0));
        RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator city;
        city = kCities.Begin();
        for (; city != kCities.End(); city++) {
            const auto& cityInstance = *city;
            xFromCities.AddStep(cityInstance.GetYield(GameCore::YIELD_FAITH),
                                "LOC_PLAYER_YIELD_FAITH_FROM_CITY", cityInstance.GetName());
        }
        kYield.Base().AddStep(std::move(xFromCities), "LOC_PLAYER_YIELD_FAITH_FROM_CITIES");
    }

    kYield.Base().AddStep(GetPlayer().GetReligion().GetYieldFromBeliefs(GameCore::YIELD_FAITH),
                          "LOC_PLAYER_YIELD_FAITH_FROM_BELIEFS");
    kYield.Base().AddStep(GetPlayer().GetInfluence().GetYieldFromGivenTokens(GameCore::YIELD_FAITH),
                          "LOC_PLAYER_YIELD_FAITH_FROM_TOKENS");
    kYield.Base().AddStep(GetPlayer().GetInfluence().GetYieldFromTributaries(GameCore::YIELD_FAITH),
                          "LOC_PLAYER_YIELD_FAITH_FROM_TRIBUTARIES");
    kYield.Base().AddStep(GameCore::FixedPoint(
        GetPlayer().GetDiplomacy().CalculateYieldPerDelegation(GameCore::YIELD_FAITH)),
        "LOC_PLAYER_YIELD_DELEGATIONS");
    kYield.Base().AddStep(GameCore::FixedPoint(
        GetPlayer().GetDiplomacy().CalculateYieldPerEmbassy(GameCore::YIELD_FAITH)),
        "LOC_PLAYER_YIELD_EMBASSIES");
    kYield.Base().AddStep(GameCore::FixedPoint(GetFaithFromPeacefulReligionFounders()),
                          "LOC_PLAYER_YIELD_FAITH_FROM_FOUNDERS");
    kYield.Base().AddStep(GetFaithRateChange(), "LOC_PLAYER_YIELD_FAITH_FROM_OTHER");
    kYield.Base().AddStep(GetPlayer().GetDiplomacy().GetFaithBonusFromAlliances(),
                          "LOC_PLAYER_YIELD_FAITH_FROM_ALLIANCES");
    kYield.Base().AddStep(GetPlayer().GetGreatPeoplePoints().GetFaithFromUnusedGreatPeoplePoints(),
                          "LOC_PLAYER_YIELD_FAITH_FROM_UNUSED_GREAT_PEOPLE_POINTS");
    kYield.Modifier().AddStep(
        GetPlayer().GetInfluence().GetYieldModifierFromTributaries(GameCore::YIELD_FAITH),
        "LOC_PLAYER_YIELD_FAITH_MODIFIER_FROM_TRIBUTARIES");
    kYield.Modifier().AddStep(
        GetPlayer().GetGreatPeoplePoints().GetYieldModifierFromEarnedGreatPeople(GameCore::YIELD_FAITH),
        "LOC_PLAYER_YIELD_FAITH_MODIFIER_FROM_EARNED_GREAT_PEOPLE");
    return kYield;
}

// Linux XP2 RVA 0x2b5f550

void Religion::CheckNewPurchases(GameCore::FixedPoint xFaithIncome) {
    auto& kNotifications = GameCore::Reporting::Notification::Manager::Get();
    if (!kNotifications.AcceptsNotifications(GetPlayer().GetID())) return;

    GameCore::FixedPoint xNewBalance = m_xFaithBalance.get().AddClamped(xFaithIncome, nullptr);
    const uint numUnitTypes = GameCore::Definitions::GetUnitDefinitions().GetCount();
    for (uint i = 0; i < numUnitTypes; ++i) {
        const auto* pUnit = GameCore::Definitions::GetUnitDefinitions().At(i);
        bool bFoundIt = pUnit->GetReligiousStrength() > 0;
        if (!bFoundIt)
            bFoundIt = GameCore::Definitions::GetUnitDefinitions().At(i)->IsEnabledByReligion();
        if (!bFoundIt) continue;
        GameCore::UnitTypes eUnit = static_cast<GameCore::UnitTypes>(i);
        for (const GameCore::City::Instance& city : GetPlayer().GetCities()) {
            if (city.GetBuildQueue().CanTrain(
                    eUnit, true, nullptr, GameCore::MilitaryFormationTypes(0), false, false)) {
                const int iCost = city.GetGold().GetUnitPurchaseCost(
                    GameCore::YIELD_FAITH, eUnit, GameCore::MilitaryFormationTypes(0));
                if (iCost <= xNewBalance.AsInt() && iCost > m_xFaithBalance.get().AsInt()) {
                    Localization::String szMessage;
                    Localization::String szSummary;
                    szMessage = static_cast<const Localization::String&>(
                        Localization::Lookup("LOC_NOTIFICATION_CAN_PURCHASE_WITH_FAITH_MESSAGE"));
                    szSummary = static_cast<const Localization::String&>(
                        Localization::Lookup("LOC_NOTIFICATION_CAN_PURCHASE_WITH_FAITH_SUMMARY"));
                    szSummary << GameCore::Types::GetDisplayName(eUnit);
                    GameCore::Reporting::Notification::Send(
                        GetPlayer().GetID(), GameCore::Reporting::Notification::Type(0x0c0377c5u),
                        GameCore::PlotCoord(), szMessage, szSummary);
                }
            }
        }
    }

    const uint numBuildingTypes = GameCore::Definitions::GetBuildingDefinitions().GetCount();
    for (uint i = 0; i < numBuildingTypes; ++i) {
        const auto* pBuilding = GameCore::Definitions::GetBuildingDefinitions().At(i);
        bool bFoundIt = pBuilding->IsEnabledByReligion();
        if (!bFoundIt) continue;
        GameCore::BuildingTypes eBuilding = static_cast<GameCore::BuildingTypes>(i);
        for (const GameCore::City::Instance& city : GetPlayer().GetCities()) {
            GameCore::Requirements::Results kResults;
            if (city.GetBuildQueue().CanConstruct(
                    eBuilding, kResults, false, false, false, false, false)) {
                const int iCost = city.GetGold().GetBuildingPurchaseCost(GameCore::YIELD_FAITH, eBuilding);
                if (iCost <= xNewBalance.AsInt() && iCost > m_xFaithBalance.get().AsInt()) {
                    Localization::String szMessage;
                    Localization::String szSummary;
                    szMessage = static_cast<const Localization::String&>(
                        Localization::Lookup("LOC_NOTIFICATION_CAN_PURCHASE_WITH_FAITH_MESSAGE"));
                    szSummary = static_cast<const Localization::String&>(
                        Localization::Lookup("LOC_NOTIFICATION_CAN_PURCHASE_WITH_FAITH_SUMMARY"));
                    szSummary << GameCore::Types::GetDisplayName(eBuilding);
                    GameCore::Reporting::Notification::Send(
                        GetPlayer().GetID(), GameCore::Reporting::Notification::Type(0x0c0377c5u),
                        GameCore::PlotCoord(), szMessage, szSummary);
                }
            }
        }
    }
    GameCore::Context::Globals::GetGame()->GetSignals().OnCheckNewFaithPurchases.Dispatch(
        GetPlayer().GetID(), xNewBalance, m_xFaithBalance.get());
}

// Linux XP2 RVA 0x2b602c0
GameCore::FixedPoint Religion::GetYieldFromBeliefs(GameCore::YieldTypes eYield) const {
    GameCore::FixedPoint xTotal(0);
    const auto& kBeliefYields = m_BeliefYields.get();
    const auto beliefYieldsEnd = kBeliefYields.end();
    for (auto it = kBeliefYields.begin(); it != beliefYieldsEnd; ++it) {
        if (it->m_eYield != eYield) continue;
        GameCore::FixedPoint xAmount;
        int iCount = 0;
        switch (it->m_eBeliefYield) {
        case GameCore::BeliefYieldTypes::BELIEF_YIELD_PER_CITY:
            iCount = GetPlayer().GetStats().GetNumCitiesFollowingReligion(false);
            break;
        case GameCore::BeliefYieldTypes::BELIEF_YIELD_PER_FOLLOWER:
            iCount = GetPlayer().GetStats().GetNumFollowers(false, true);
            break;
        case GameCore::BeliefYieldTypes::BELIEF_YIELD_PER_FOREIGN_CITY:
            iCount = GetPlayer().GetStats().GetNumForeignCitiesFollowingReligion(false);
            break;
        case GameCore::BeliefYieldTypes::BELIEF_YIELD_PER_FOREIGN_FOLLOWER:
            iCount = GetPlayer().GetStats().GetNumForeignFollowers(false);
            break;
        case GameCore::BeliefYieldTypes::BELIEF_YIELD_PER_DISTRICT:
            iCount = GetPlayer().GetStats().GetNumDistrictsFollowingReligion(it->m_eDistrict, false);
            break;
        case GameCore::BeliefYieldTypes::BELIEF_YIELD_PER_CITY_WITH_WONDER:
            iCount = GetPlayer().GetStats().GetNumCitiesFollowingReligionWithWonder(false);
            break;
        default:
            break;
        }
        xAmount = iCount * it->m_iAmount;
        if (it->m_iPerXItems > 0)
            xTotal = xTotal + xAmount / GameCore::FixedPoint(it->m_iPerXItems);
    }
    return xTotal;
}

// Linux XP2 RVA 0x2b5efd0
void Religion::SpreadReligiousPressure(GameCore::ReligionTypes eWinningReligion,
                                        GameCore::ReligionTypes eLosingReligion,
                                        GameCore::PlotCoord kLocation,
                                        GameCore::PlayerTypes eResponsiblePlayer,
                                        int iPressure,
                                        GameCore::FixedPoint xPressureRemoved,
                                        int iRange) {
    for (auto* pkLoopPlayer : GameCore::Player::Manager::GetInstance().GetWasEverAlive()) {
        const auto ePlayersReligion = pkLoopPlayer->GetReligion().GetReligionTypeCreated();
        auto& kPlayerCities = pkLoopPlayer->EditCities();
        for (auto city = kPlayerCities.Begin(); city != kPlayerCities.End(); ++city) {
            if (Context::Globals::GetMap()->GetPlotDistance(city->GetLocation(), kLocation) <= iRange) {
                FixedPoint xPressureAdded(iPressure);
                if (xPressureRemoved > FixedPoint(0) &&
                    !(city->GetReligion().IsReligionIgnoreCombat() &&
                      ePlayersReligion != ReligionTypes::NO_RELIGION && ePlayersReligion == eLosingReligion)) {
                    city->EditReligion().RemovePressureOneReligion(
                        eLosingReligion, xPressureRemoved, eResponsiblePlayer);
                    if (Context::Globals::GetLocalPlayerVisibility().IsVisible(city->GetLocation())) {
                        if (const auto* pkReligion = Game::Religion::Get().GetReligion(eLosingReligion)) {
                            Localization::String szString = Localization::Lookup("LOC_KILL_FAITH_MINUS");
                            szString << iPressure;
                            szString << pkReligion->GetName().c_str();
                            Reporting::Event::Send(
                                Reporting::Event::Type(0x45b517d6, static_cast<uint>(YIELD_FAITH)),
                                city->GetComponentID(), city->GetLocation(), szString);
                        }
                    }
                }
                if (eWinningReligion != ReligionTypes::NO_RELIGION &&
                    (!city->GetReligion().IsReligionIgnoreCombat() ||
                     ePlayersReligion == ReligionTypes::NO_RELIGION || ePlayersReligion == eWinningReligion)) {
                    city->EditReligion().AddReligiousPressure(
                        City::FOLLOWER_CHANGE_RELIGIOUS_COMBAT, eWinningReligion,
                        xPressureAdded, PlayerTypes::NO_PLAYER);
                    if (Context::Globals::GetLocalPlayerVisibility().IsVisible(city->GetLocation())) {
                        if (const auto* pkReligion = Game::Religion::Get().GetReligion(eWinningReligion)) {
                            Localization::String szString = Localization::Lookup("LOC_KILL_FAITH_PLUS");
                            szString << iPressure;
                            szString << pkReligion->GetName().c_str();
                            Reporting::Event::Send(
                                Reporting::Event::Type(0x45b517d6, static_cast<uint>(YIELD_FAITH)),
                                city->GetComponentID(), city->GetLocation(), szString);
                        }
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2b604b0
int Religion::GetFaithFromPeacefulReligionFounders() const {
    int iReturnValue = m_iFaithPerPeacefulReligionFounder.get();
    if (iReturnValue <= 0) return iReturnValue;

    int iCount = 0;
    const auto& players = GameCore::Context::Globals::GetPlayerManager().GetAliveMajors();
    for (auto* const player : players) {
        if (player->GetID() != GetPlayer().GetID() &&
            !GetPlayer().GetDiplomacy().HasMet(player->GetID()))
            continue;
        if (player->GetReligion().HasCreatedReligion() && !player->GetDiplomacy().IsAtWarWithAnyMajorCiv())
            ++iCount;
    }
    return iReturnValue * iCount;
}

// Linux XP2 RVA 0x2b610d0
void Religion::ChangeNumBeliefsEarned(int iNewValue) {
    m_iNumBeliefsEarned = m_iNumBeliefsEarned.get() + iNewValue;
    const GameCore::Game::ReligionData* pReligion =
        m_pGameReligion->GetReligionCreatedByPlayer(GetPlayer().GetID());
    if (pReligion) {
        const int iReligionBeliefs = pReligion->GetNumBeliefs();
        if (iReligionBeliefs > m_iNumBeliefsEarned.get())
            m_iNumBeliefsEarned = iReligionBeliefs;
        else if (iNewValue > 0)
            for (int i = 0; i < iNewValue; ++i)
                m_pPlayer->GetSignals().OnReligiousBeliefAdded.Dispatch();
    } else if (iNewValue > 0) {
        for (int i = 0; i < iNewValue; ++i)
            m_pPlayer->GetSignals().OnReligiousBeliefAdded.Dispatch();
    }
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0xb3495127u, 0xb0cb22d9u), static_cast<int>(GetPlayer().GetID()));
    CheckNotifications();
}

// Linux XP2 RVA 0x2b61230
void Religion::SetHolyCity(GameCore::City::Instance* pkCity) {
    if (!pkCity) return;
    m_kHolyCityCoord = pkCity->GetLocation();
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x305c2e09u), pkCity->GetComponentID());
}

// Linux XP2 RVA 0x2b612c0
void Religion::CreateRelic(GameCore::PlotCoord kLocation, GameCore::RelicSource eRelicSource) {
    GameCore::BuildingTypes eBuilding = GameCore::BuildingTypes(-1);
    int iSlot = -1;
    GameCore::City::Instance* pkCity = GetNearestRelicSlot(kLocation, eBuilding, iSlot);
    if (!pkCity) return;
    const GameCore::GreatWorkTypes eGreatWork =
        GameCore::Game::Culture::Edit().AddRelic(pkCity, eBuilding, iSlot, eRelicSource);
    if (eGreatWork == GameCore::GreatWorkTypes(-1)) return;
    GameCore::Player::UnitID kPlayerID(m_pPlayer->GetID(), uint(-1));
    const GameCore::GreatWorkListIndex iWork = pkCity->GetBuildings().GetGreatWorkInSlot(eBuilding, iSlot);
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x1a71e9f0u), kPlayerID, pkCity->GetLocation(), static_cast<int>(eBuilding),
        static_cast<int>(iWork));
}

// Linux XP2 RVA 0x2b613c0

GameCore::City::Instance* Religion::GetNearestRelicSlot(
    GameCore::PlotCoord kInputLocation, GameCore::BuildingTypes& eReturnedBuildingType,
    int& iReturnedSlot) const {
    const auto* pRelicType = GameCore::Definitions::GetGreatWorkObjectTypeDefinitions().Find(
        GameCore::Utilities::MakeHash("GREATWORKOBJECT_RELIC"));
    if (!pRelicType) return nullptr;

    GameCore::City::Instance* pNearestCity = nullptr;
    GameCore::BuildingTypes eNearestBuilding = GameCore::BuildingTypes(-1);
    int iNearestSlot = -1;
    int iNearestDistance = 0x7fffffff;
    const auto& kCities = GetPlayer().GetCities();
    const auto& kBuildings = pRelicType->GetBuildingCollection();
    const auto buildingsEnd = kBuildings.end();
    for (auto it = kBuildings.begin(); it != buildingsEnd; ++it) {
        const auto* pBuilding = *it;
        if (!pBuilding) continue;
        GameCore::BuildingTypes eBuilding =
            static_cast<GameCore::BuildingTypes>(pBuilding->GetCollectionIndex());
        auto cityIterator = kCities.begin();
        while (cityIterator != kCities.end()) {
            const GameCore::City::Instance& city = *cityIterator;
            GameCore::City::Instance* pkCity = const_cast<GameCore::City::Instance*>(&city);
            const auto& kCityBuildings = city.GetBuildings();
            if (kCityBuildings.HasBuilding(eBuilding)) {
                const int iSlot = kCityBuildings.GetFreeSlot(eBuilding);
                if (iSlot != -1) {
                    GameCore::PlotCoord kBuildingLocation =
                        GameCore::Context::Globals::GetMap()->GetPlotXY(kCityBuildings.GetBuildingLocation(eBuilding));
                    if (kInputLocation.IsValid()) {
                        int iDistance = GameCore::Context::Globals::GetMap()->GetPlotDistance(
                            kBuildingLocation, kInputLocation);
                        if (iDistance <= iNearestDistance) {
                            iNearestDistance = iDistance;
                            pNearestCity = pkCity;
                            eNearestBuilding = eBuilding;
                            iNearestSlot = iSlot;
                        }
                    }
                }
            }
            ++cityIterator;
        }
    }
    if (pNearestCity) {
        eReturnedBuildingType = eNearestBuilding;
        iReturnedSlot = iNearestSlot;
    }
    return pNearestCity;
}

// Linux XP2 RVA 0x217a440
bool Religion::GainsFounderBeliefOfMajorityReligion() const {
    return m_bFounderBeliefOfMajorityReligion.get();
}

// Linux XP2 RVA 0x217a5a0
int Religion::GetNumBeliefsEarned() const {
    return m_iNumBeliefsEarned.get();
}

// Linux XP2 RVA 0x24210c0
void Religion::ChangeFaithPerPeacefulReligionFounder(int iValue) {
    m_iFaithPerPeacefulReligionFounder = m_iFaithPerPeacefulReligionFounder.get() + iValue;
}

// Linux XP2 RVA 0x2421290
void Religion::SetFounderBeliefOfMajorityReligion(bool bNewValue) {
    m_bFounderBeliefOfMajorityReligion = bNewValue;
}

// Linux XP2 RVA 0x2421610
void Religion::ChangeFaithFromDispersal(int iChange) {
    m_iFaithFromDispersal = m_iFaithFromDispersal.get() + iChange;
}

// Linux XP2 RVA 0x2422220
void Religion::ChangeReligionBuildingDiscount(int iDelta) {
    m_iReligionBuildingDiscount = m_iReligionBuildingDiscount.get() + iDelta;
}

// Linux XP2 RVA 0x2422270
void Religion::ChangeCombatLoss(int iChange) {
    m_iCombatLoss = m_iCombatLoss.get() + iChange;
}

// Linux XP2 RVA 0x24222a0
void Religion::ChangeSpreadDistance(int iChange) {
    m_iSpreadDistance = m_iSpreadDistance.get() + iChange;
}

// Linux XP2 RVA 0x2422760
void Religion::ChangeEnableWallAttackWholeGameSameReligion(int iDelta) {
    m_aiEnableWallAttackWholeGameSameReligion.edit() += iDelta;
}

// Linux XP2 RVA 0x2423ed0
void Religion::ChangeFaithHarvestModifier(int iChange) {
    m_iAddFaithHarvestModifier = m_iAddFaithHarvestModifier.get() + iChange;
}

// Linux XP2 RVA 0x2423f00
void Religion::ChangeFaithChopModifier(int iChange) {
    m_iAddFaithChopModifier = m_iAddFaithChopModifier.get() + iChange;
}

// Linux XP2 RVA 0x2423f50
void Religion::ChangeReligiousPressurePerGreatPersonActivated(int iDelta) {
    m_iReligiousPressurePerGreatPersonActivated.edit() += iDelta;
}

// Linux XP2 RVA 0x24243a0
void Religion::SetNaturalWonderRelic(int iChange) {
    m_iNaturalWonderRelic = m_iNaturalWonderRelic.get() + iChange;
}

// Linux XP2 RVA 0x24289b0
void Religion::SetStartInquisitionCharges(int iNewValue) {
    m_iStartInquisitionCharges = iNewValue;
}

// Linux XP2 RVA 0x242c9f0
void Religion::ChangeSpreadTradeRoutePressureDestinationModifier(int iDelta) {
    m_iSpreadTradeRoutePressureDestinationModifier = m_iSpreadTradeRoutePressureDestinationModifier.get() + iDelta;
}

// Linux XP2 RVA 0x242ca10
void Religion::ChangeSpreadTradeRoutePressureOriginModifier(int iDelta) {
    m_iSpreadTradeRoutePressureOriginModifier = m_iSpreadTradeRoutePressureOriginModifier.get() + iDelta;
}

// Linux XP2 RVA 0x242cfe0
void Religion::ChangeUnitsReligionStrengthByReligion(GameCore::ReligionTypes eReligion, int iDelta) {
    m_aUnitsReligionStrengthByReligion.edit()[static_cast<size_t>(eReligion)] += iDelta;
}

// Linux XP2 RVA 0x263d2e0
int Religion::GetFaithFromDispersal() const {
    return m_iFaithFromDispersal.get();
}

// Linux XP2 RVA 0x2889760
int Religion::GetReligionBuildingDiscount() const {
    return m_iReligionBuildingDiscount.get();
}

// Linux XP2 RVA 0x28c52b0
bool Religion::AdoptsAllyFoundedReligions() const {
    return m_bAdoptsAllyFoundedReligions.get() != 0;
}

// Linux XP2 RVA 0x28c5330
bool Religion::TreatAllyCapitalAsHolyCity() const {
    return m_bTreatAllyCapitalAsHolyCity.get() != 0;
}

// Linux XP2 RVA 0x28c5340
bool Religion::TreatHolySitesAsHolyCities() const {
    return m_bTreatHolySitesAsHolyCity.get() != 0;
}

// Linux XP2 RVA 0x29ecc30
GameCore::GreatPersonIndividualTypes Religion::GetGreatPersonFounder() const {
    return m_eGreatPersonFounder.get();
}

// Linux XP2 RVA 0x2b3d450
GameCore::FixedPoint Religion::GetFaithRateChange() const {
    return m_xFaithRateChange.get();
}

// Linux XP2 RVA 0x2b60fb0
bool Religion::CanAffordPlot(uint uiCityID, GameCore::PlotCoord & location) const {
    return false;
}

// Linux XP2 RVA 0x2b61000
void Religion::SetPantheon(GameCore::BeliefTypes ePantheon) {
    m_ePantheonType = ePantheon;
}

// Linux XP2 RVA 0x2b61200
void Religion::SetGreatPersonFounder(GameCore::GreatPersonIndividualTypes eGreatPersonIndividual) {
    m_eGreatPersonFounder = eGreatPersonIndividual;
}

// Linux XP2 RVA 0x2b61290
bool Religion::HasLaunchedInquisition() const {
    return m_bInquisition.get() != 0;
}

// Linux XP2 RVA 0x2b61600
bool Religion::GainsAllFollowerBeliefs() const {
    return m_bGainsAllFollowerBeliefs.get();
}

// Linux XP2 RVA 0x2b61610
void Religion::SetGainsAllFollowerBeliefs(bool bNewValue) {
    m_bGainsAllFollowerBeliefs = bNewValue;
}

// Linux XP2 RVA 0x2b62490
int Religion::GetReligiousPressurePerGreatPersonActivated() {
    return m_iReligiousPressurePerGreatPersonActivated.get();
}

// Linux XP2 RVA 0x2b625d0
int Religion::GetSpreadDistance() const {
    return m_iSpreadDistance.get();
}

// Linux XP2 RVA 0x2b62610
int Religion::GetCombatLoss() const {
    return m_iCombatLoss.get();
}

// Linux XP2 RVA 0x2bc5850
int Religion::GetNaturalWonderRelic() const {
    return m_iNaturalWonderRelic.get();
}

// Linux XP2 RVA 0x2be2180
bool Religion::GetEnableWallAttackWholeGameSameReligion() const {
    return m_aiEnableWallAttackWholeGameSameReligion.get() > 0;
}

// Linux XP2 RVA 0x2c0d7c0
int Religion::GetSpreadTradeRoutePressureOriginModifier() const {
    return m_iSpreadTradeRoutePressureOriginModifier.get();
}

// Linux XP2 RVA 0x2c0d7e0
int Religion::GetSpreadTradeRoutePressureDestinationModifier() const {
    return m_iSpreadTradeRoutePressureDestinationModifier.get();
}

// Linux XP2 RVA 0x2d9fb70
int Religion::GetFaithHarvestModifier() const {
    return m_iAddFaithHarvestModifier.get();
}

// Linux XP2 RVA 0x2da03f0
int Religion::GetStartInquisitionCharges() const {
    return m_iStartInquisitionCharges.get();
}

// Linux XP2 RVA 0x2b60be0
GameCore::Game::ReligionData * Religion::GetReligionCreated() const {
    return m_pGameReligion->GetReligionCreatedByPlayer(GetPlayer().GetID());
}

// Linux XP2 RVA 0x2b61220
GameCore::City::Instance * Religion::GetHolyCity() const {
    return City::CManager::EditCityAt(m_kHolyCityCoord.get());
}

// Linux XP2 RVA 0x2b612a0
void Religion::SetLaunchedInquisition(bool bNewValue) {
    m_bInquisition = static_cast<int>(bNewValue);
}

// Linux XP2 RVA 0x2b61630
void Religion::SetTreatHolySitesAsHolyCities(bool bValue) {
    m_bTreatHolySitesAsHolyCity = static_cast<int>(bValue);
}

// Linux XP2 RVA 0x2b61650
void Religion::SetAdoptsAllyFoundedReligions(bool bshouldAdopt) {
    m_bAdoptsAllyFoundedReligions = static_cast<int>(bshouldAdopt);
}

// Linux XP2 RVA 0x2b61670
void Religion::SetTreatAllyCapitalAsHolyCity(bool bValue) {
    m_bTreatAllyCapitalAsHolyCity = static_cast<int>(bValue);
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b60ff0
GameCore::BeliefTypes GameCore::Player::Religion::GetPantheon() const { return m_ePantheonType.get(); }

namespace GameCore::Player {

// Linux XP2 RVA 0x2422790
void Religion::ChangeEnableWallAttackWholeGameSameReligionPromotionClass(int iDelta, GameCore::UnitPromotionClassTypes ePromotionClass) {
    m_aiEnableWallAttackWholeGameSameReligionPromotionClass.edit()[uint(ePromotionClass)] += iDelta;
}

// Linux XP2 RVA 0x2b61690
int Religion::GetSpreadModifier() const {
    int modifier = m_iSpreadMultiplier.get();
    if (m_eSpreadEnhancingTech != TechTypes(-1) && GetPlayer().GetTechs().HasTech(m_eSpreadEnhancingTech.get()))
        modifier += m_iTechEnabledSpreadMultiplier.get();
    return modifier;
}

// Linux XP2 RVA 0x2b5edc0
void Religion::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
    m_pPlayer = nullptr;
    m_pGameReligion = nullptr;
    m_kGreatPersonActivatedHandle.Unsubscribe();
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2b5d9b0
Religion::Religion(GameCore::Player::Instance* pPlayer)
    : m_syncArchive(*this, AutoVariableString("PlayerReligion"), AutoVariable::GetSyncManager()),
      m_pPlayer(pPlayer),
      m_xFaithBalance(AutoVariableString("m_xFaithBalance"), m_syncArchive),
      m_xFaithRateChange(AutoVariableString("m_xFaithRateChange"), m_syncArchive),
      m_ePantheonType(AutoVariableString("m_ePantheonType"), m_syncArchive),
      m_iNumBeliefsEarned(AutoVariableString("m_iNumBeliefsEarned"), m_syncArchive),
      m_eGreatPersonFounder(AutoVariableString("m_eGreatPersonFounder"), m_syncArchive),
      m_kHolyCityCoord(AutoVariableString("m_kHolyCityCoord"), m_syncArchive),
      m_BeliefYields(AutoVariableString("m_BeliefYields"), m_syncArchive),
      m_BuildingYieldModifiers(AutoVariableString("m_BuildingYieldModifiers"), m_syncArchive),
      m_iReligionBuildingDiscount(AutoVariableString("m_iReligionBuildingDiscount"), m_syncArchive),
      m_iSpreadDistance(AutoVariableString("m_iSpreadDistance"), m_syncArchive),
      m_iCombatLoss(AutoVariableString("m_iCombatLoss"), m_syncArchive),
      m_bInquisition(AutoVariableString("m_bInquisition"), m_syncArchive),
      m_bGainsAllFollowerBeliefs(AutoVariableString("m_bGainsAllFollowerBeliefs"), m_syncArchive),
      m_bFounderBeliefOfMajorityReligion(AutoVariableString("m_bFounderBeliefOfMajorityReligion"), m_syncArchive),
      m_iFaithPerPeacefulReligionFounder(AutoVariableString("m_iFaithPerPeacefulReligionFounder"), m_syncArchive),
      m_iSpreadMultiplier(AutoVariableString("m_iSpreadMultiplier"), m_syncArchive),
      m_eSpreadEnhancingTech(AutoVariableString("m_eSpreadEnhancingTech"), m_syncArchive),
      m_iTechEnabledSpreadMultiplier(AutoVariableString("m_iTechEnabledSpreadMultiplier"), m_syncArchive),
      m_iNaturalWonderRelic(AutoVariableString("m_iNaturalWonderRelic"), m_syncArchive),
      m_iFaithFromDispersal(AutoVariableString("m_iFaithFromDispersal"), m_syncArchive),
      m_iReligiousPressurePerGreatPersonActivated(AutoVariableString("m_iReligiousPressurePerGreatPersonActivated"), m_syncArchive),
      m_aiEnableWallAttackWholeGameSameReligion(AutoVariableString("m_aiEnableWallAttackWholeGameSameReligion"), m_syncArchive),
      m_iStartInquisitionCharges(AutoVariableString("m_iStartInquisitionCharges"), m_syncArchive),
      m_iSpreadTradeRoutePressureDestinationModifier(AutoVariableString("m_iSpreadTradeRoutePressureDestinationModifier"), m_syncArchive),
      m_iSpreadTradeRoutePressureOriginModifier(AutoVariableString("m_iSpreadTradeRoutePressureOriginModifier"), m_syncArchive),
      m_iAddFaithHarvestModifier(AutoVariableString("m_iAddFaithHarvestModifier"), m_syncArchive),
      m_iAddFaithChopModifier(AutoVariableString("m_iAddFaithChopModifier"), m_syncArchive),
      m_iAddFaithBarbarianPlunderModifier(AutoVariableString("m_iAddFaithBarbarianPlunderModifier"), m_syncArchive),
      m_bAdoptsAllyFoundedReligions(AutoVariableString("m_bAdoptsAllyFoundedReligions"), m_syncArchive),
      m_bTreatAllyCapitalAsHolyCity(AutoVariableString("m_bTreatAllyCapitalAsHolyCity"), m_syncArchive),
      m_bTreatHolySitesAsHolyCity(AutoVariableString("m_bTreatHolySitesAsHolyCity"), m_syncArchive),
      m_aUnitsReligionStrengthByReligion(AutoVariableString("m_aUnitsReligionStrengthByReligion"), m_syncArchive) {}

// Linux XP2 RVA 0x2b5e830
void Religion::Initialize(GameCore::Player::Instance* pPlayer, GameCore::Game::Religion* pGameReligion) {
    m_pPlayer = pPlayer;
    m_pGameReligion = pGameReligion;
    m_syncArchive.SetID(GameCore::Player::ComponentID(GetPlayer().GetID(), 0,
        GameCore::Player::ComponentID::PLAYER_RELIGION).GetBits());

    const uint iReligionCount = GameCore::Definitions::GetReligionDefinitions().GetCount();
    m_aUnitsReligionStrengthByReligion.edit().clear();
    m_aUnitsReligionStrengthByReligion.edit().resize(iReligionCount, 0);

    m_kGreatPersonActivatedHandle = GameCore::Context::Globals::GetGame()->GetSignals().OnGreatPersonActivated.Subscribe(
        GameCore::Message::Slot(this, &Religion::OnGreatPersonActivated));
    Reset();
}

// Linux XP2 RVA 0x2b5eaa0
void Religion::Reset() {
    m_xFaithBalance = GameCore::FixedPoint(0);
    m_xFaithRateChange = GameCore::FixedPoint(0);
    m_ePantheonType = GameCore::BeliefTypes(-1);
    m_iNumBeliefsEarned = 0;
    m_eGreatPersonFounder = GameCore::GreatPersonIndividualTypes(-1);
    m_kHolyCityCoord.edit().x = -9999;
    m_kHolyCityCoord.edit().y = -9999;
    m_BeliefYields.edit().clear();
    m_BuildingYieldModifiers.edit().clear();
    m_iReligionBuildingDiscount = 0;
    m_iSpreadDistance = GameCore::Context::Globals::GetParameters()->RELIGION_SPREAD_ADJACENT_CITY_DISTANCE();
    m_iCombatLoss = 0;
    m_iAddFaithHarvestModifier = 0;
    m_iAddFaithChopModifier = 0;
    m_iAddFaithBarbarianPlunderModifier = 0;
    m_bAdoptsAllyFoundedReligions = 0;
    m_bTreatAllyCapitalAsHolyCity = 0;
    m_bTreatHolySitesAsHolyCity = 0;
    m_bInquisition = 0;
    m_bGainsAllFollowerBeliefs = false;
    m_bFounderBeliefOfMajorityReligion = false;
    m_iFaithPerPeacefulReligionFounder = 0;
    m_iSpreadMultiplier = 0;
    m_eSpreadEnhancingTech = GameCore::TechTypes(-1);
    m_iTechEnabledSpreadMultiplier = 0;
    m_iNaturalWonderRelic = 0;
    m_iFaithFromDispersal = 0;
    m_iReligiousPressurePerGreatPersonActivated = 0;
    m_aiEnableWallAttackWholeGameSameReligion = 0;
    m_aiEnableWallAttackWholeGameSameReligionPromotionClass.edit().clear();
    m_aiEnableWallAttackWholeGameSameReligionPromotionClass.edit().resize(
        GameCore::Definitions::GetUnitPromotionClassDefinitions().GetCount(), 0);
    m_iStartInquisitionCharges = -1;
    m_iSpreadTradeRoutePressureDestinationModifier = 0;
    m_iSpreadTradeRoutePressureOriginModifier = 0;
}

// Linux XP2 RVA 0x2b5e980
void Religion::OnGreatPersonActivated(GameCore::Unit::Instance* unit,
                                      GameCore::GreatPersonIndividualTypes greatPersonType) {
    if (!unit || greatPersonType == GameCore::GreatPersonIndividualTypes(-1)) return;
    if (unit->GetOwner() != m_pPlayer->GetID()) return;
    if (!unit->GetPlot()) return;
    if (GetReligiousPressurePerGreatPersonActivated() <= 0) return;

    GameCore::ReligionTypes eReligion = GetReligionTypeCreated();
    if (eReligion == GameCore::ReligionTypes(-1)) {
        if (GetReligionInMajorityOfCities() == GameCore::ReligionTypes(-1)) return;
        eReligion = GetReligionInMajorityOfCities();
    } else {
        eReligion = GetReligionTypeCreated();
    }
    if (eReligion == GameCore::ReligionTypes(-1)) return;

    const int iRange = GameCore::Context::Globals::GetParameters()->RELIGION_SPREAD_RANGE_COMBAT_VICTORY();
    SpreadReligiousPressure(eReligion, GameCore::ReligionTypes(-1), unit->GetLocation(), unit->GetOwner(),
        GetReligiousPressurePerGreatPersonActivated(), GameCore::FixedPoint(-1), iRange);
}

} // namespace GameCore::Player
