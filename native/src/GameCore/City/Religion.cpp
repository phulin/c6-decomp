#include "Types/LinearAlloc/DefaultInline.inl"
#include "FixedPointT.inl"
#include "GameCore/ParentPtr.inl"
#include "Types/Vector.inl"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/City/CityReligiousPressure.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Project_XP2.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "Localization/Functions.hpp"
#include "GameCore/Message/Signal.inl"

namespace GameCore { extern YieldTypes YIELD_FAITH; }

// Linux XP2 RVA 0x2428620
void GameCore::City::Religion::SetReligionIgnoreCombat(bool bNewValue) {
    this->m_bReligionIgnoreCombat = bNewValue;
}

// Linux XP2 RVA 0x2428640
void GameCore::City::Religion::SetReligionIgnorePressure(bool bNewValue) {
    this->m_bReligionIgnorePressure = bNewValue;
}

// Linux XP2 RVA 0x271fad0
int GameCore::City::Religion::GetTurnsToNextReligion() const {
    return m_iTurnsToNextReligion;
}

// Linux XP2 RVA 0x28c2cb0
void GameCore::City::Religion::Uninitialize() {
}

// Linux XP2 RVA 0x28c2d40
void GameCore::City::Religion::DoFoundCity() {
}

// Linux XP2 RVA 0x2b625c0
bool GameCore::City::Religion::IsReligionIgnorePressure() const {
    return m_bReligionIgnorePressure;
}

// Linux XP2 RVA 0x2b62620
bool GameCore::City::Religion::IsReligionIgnoreCombat() const {
    return m_bReligionIgnoreCombat;
}

namespace GameCore::City {

// Linux XP2 RVA 0x28c4e30
void Religion::SetNextReligionDirty() {
    m_eNextReligion = static_cast<ReligionTypes>(-1);
    m_iTurnsToNextReligion = -1;
}

// Linux XP2 RVA 0x2428660
void Religion::ChangePressureModifier(int iDelta) {
    m_iPressureModifier += iDelta;
}

// Linux XP2 RVA 0x2be22e0
int Religion::GetReligiousCombatBonus() const {
    return m_iReligiousCombatBonus;
}

// Linux XP2 RVA 0x2428680
void Religion::ChangeReligiousCombatBonus(int iDelta) {
    m_iReligiousCombatBonus += iDelta;
}

// Linux XP2 RVA 0x2bf5670
int Religion::GetExtraReligiousHeal() const {
    return m_iExtraReligiousHeal;
}

// Linux XP2 RVA 0x24286a0
void Religion::ChangeExtraReligiousHeal(int iDelta) {
    m_iExtraReligiousHeal += iDelta;
}

// Linux XP2 RVA 0x28bcd40
int Religion::GetNumExtraPromotions() const {
    return m_iNumExtraPromotions;
}

// Linux XP2 RVA 0x2420440
void Religion::ChangeNumExtraPromotions(int iDelta) {
    m_iNumExtraPromotions += iDelta;
}

// Linux XP2 RVA 0x28c2bf0
Religion::Religion() {
    m_eMajorityReligion = ReligionTypes::NO_RELIGION;
    m_ePreviousRealReligion = ReligionTypes::NO_RELIGION;
    m_eNextReligion = ReligionTypes::NO_RELIGION;
    m_iTurnsToNextReligion = 0;
    m_iPressureModifier = 0;
    m_iReligiousCombatBonus = 0;
    m_iExtraReligiousHeal = 0;
    m_bReligionIgnorePressure = false;
    m_bReligionIgnoreCombat = false;
    m_iNumExtraPromotions = 0;
}

// Linux XP2 RVA 0x28c2c50
Religion::~Religion() = default;

// Linux XP2 RVA 0x28c2c70
void Religion::Initialize(GameCore::City::Instance * pCity) {
    m_pCity = pCity;
    m_ReligionStatus.clear();
}

// Linux XP2 RVA 0x28c2cc0
const GameCore::Player::Instance & Religion::GetPlayer() const {
    return Player::Manager::Get().GetPlayer(GetCity().GetOwner());
}

// Linux XP2 RVA 0x28c2d00
GameCore::Player::Instance & Religion::EditPlayer() {
    return Player::Manager::Edit().EditPlayer(GetCity().GetOwner());
}

// Linux XP2 RVA 0x28c4e10
void Religion::SetMajorityReligion(GameCore::ReligionTypes eNewReligion) {
    if (m_eMajorityReligion != ReligionTypes::NO_RELIGION)
        m_ePreviousRealReligion = m_eMajorityReligion;
    m_eMajorityReligion = eNewReligion;
}

// Linux XP2 RVA 0x28c3420
GameCore::BeliefTypes Religion::GetActivePantheon() const {
    return GetPlayer().GetReligion().GetPantheon();
}

// Linux XP2 RVA 0x28c38a0
void Religion::RemoveOtherReligions(GameCore::ReligionTypes eReligion, int iRemovalPercent, GameCore::PlayerTypes eResponsiblePlayer) {
    GetMajorityReligion();
    RemoveOtherReligionsFromList(eReligion, iRemovalPercent, m_ReligionStatus);
}

// Linux XP2 RVA 0x28c4770
void Religion::RemoveOtherReligionsFromList(GameCore::ReligionTypes eReligion, int iRemovalPercent, GameCore::City::ReligionInCityList & cityReligions) {
    GameCore::City::ReligionInCityList oldReligions(cityReligions);
    cityReligions.clear();

    const int iOtherReligionPercent = 100 - iRemovalPercent;
    for (auto it = oldReligions.begin(); it != oldReligions.end(); ++it) {
        int iPercent = iOtherReligionPercent;
        if (it->m_eReligion == eReligion)
            iPercent = 100;
        if (it->m_eReligion == GameCore::ReligionTypes::NO_RELIGION)
            iPercent = 100;

        if (iPercent > 0) {
            it->m_xPressure = it->m_xPressure * GameCore::FixedPoint(iPercent) / GameCore::FixedPoint(100);
            cityReligions.push_back(*it);
        }
    }
}

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x28c3440
bool Religion::HasHolySite() const {
    const auto& districts = Definitions::GetDistrictDefinitions();
    for (auto it = districts.begin(); it != districts.end(); ++it) {
        if ((*it)->IsAllowsHolyCity() &&
            GetCity().GetDistricts().HasDistrict(DistrictTypes((*it)->GetCollectionIndex()), true, false))
            return true;
    }
    const auto& buildings = Definitions::GetBuildingDefinitions();
    for (auto it = buildings.begin(); it != buildings.end(); ++it) {
        if ((*it)->IsAllowsHolyCity() &&
            GetCity().GetBuildings().HasBuilding(BuildingTypes((*it)->GetCollectionIndex())))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x28c2d50
void Religion::DoConquest(GameCore::ReligionTypes eOldReligion, GameCore::PlayerTypes eNewOwner,
                          GameCore::City::Instance * newCity) {
    m_pCity = newCity;
    RecomputeFollowers(FOLLOWER_CHANGE_CONQUEST, eOldReligion, eNewOwner);
}

// Linux XP2 RVA 0x28c2da0
void Religion::RecomputeFollowers(GameCore::City::ReligiousFollowerChangeReason eReason,
                                  GameCore::ReligionTypes eOldMajorityReligion,
                                  GameCore::PlayerTypes eResponsibleParty) {
    const int iOldFollowers = GetNumFollowers(eOldMajorityReligion);
    const int iPopulation = GetCity().GetPopulation();
    if (iPopulation <= 0)
        return;

    FixedPoint xTotalPressure(0);
    for (const GameCore::City::ReligionInCity & it : m_ReligionStatus)
        xTotalPressure = xTotalPressure + it.m_xPressure;

    if (xTotalPressure <= FixedPoint(0)) {
        m_ReligionStatus.clear();
        GameCore::City::ReligionInCity religion;
        religion.m_eReligion = GameCore::ReligionTypes(-1);
        religion.m_iFollowers = 1;
        religion.m_xPressure = FixedPoint(Context::Globals::GetParameters()->RELIGION_SPREAD_ATHEISM_PRESSURE_PER_POP());
        m_ReligionStatus.push_back(religion);
        xTotalPressure = religion.m_xPressure;
    }

    const FixedPoint xPressurePerFollower = xTotalPressure / FixedPoint(iPopulation);
    int iUnassignedFollowers = iPopulation;
    for (GameCore::City::ReligionInCity & it : m_ReligionStatus) {
        const FixedPoint xNumFollowers = it.m_xPressure / xPressurePerFollower;
        it.m_iFollowers = xNumFollowers.AsInt();
        iUnassignedFollowers -= it.m_iFollowers;
        const FixedPoint xPressure = FixedPoint(it.m_iFollowers) * xPressurePerFollower;
        it.m_xRemainder = it.m_xPressure - xPressure;
    }

    for (int iI = 0; iI < iUnassignedFollowers; ++iI) {
        FixedPoint xLargestRemainder(0);
        GameCore::City::ReligionInCity * itLargestRemainder = nullptr;
        for (GameCore::City::ReligionInCity * iter = m_ReligionStatus.begin(); iter != m_ReligionStatus.end(); ++iter) {
            if (iter && iter->m_xRemainder >= xLargestRemainder) {
                xLargestRemainder = iter->m_xRemainder;
                itLargestRemainder = iter;
            }
        }
        if (itLargestRemainder && xLargestRemainder > FixedPoint(0)) {
            ++itLargestRemainder->m_iFollowers;
            itLargestRemainder->m_xRemainder = 0;
        }
    }

    const GameCore::ReligionTypes eMajority = ComputeReligiousMajority(nullptr);
    SetMajorityReligion(eMajority);
    const int iFollowers = GetNumFollowers(eMajority);
    if (eMajority == eOldMajorityReligion && iFollowers == iOldFollowers)
        return;

    GameCore::Player::Instance & kCityOwner = EditPlayer();
    if (!HasBeenInitiated(eMajority)) {
        if (kCityOwner.GetLevel() == GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) {
            const GameCore::Game::ReligionData * pReligion = GameCore::Game::Religion::Get().GetReligion(eMajority);
            if (pReligion && pReligion->IsAwardsEnvoy())
                Context::Globals::EditPlayer(pReligion->m_eFounder).EditInfluence().GiveFreeTokenToPlayer(kCityOwner.GetID());
        }
        Context::Globals::GetGame()->GetSignals().OnCityChangesReligion.Dispatch(m_pCity.edit(), eOldMajorityReligion, eMajority);
        SetInitiated(eMajority, true);
    } else {
        Context::Globals::GetGame()->GetSignals().OnCityChangesReligion.Dispatch(m_pCity.edit(), eOldMajorityReligion, eMajority);
    }

    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x51c84cba), GetCity().GetComponentID(),
                                     static_cast<int>(eMajority));
    GameCore::Player::Instance & pPlayer2 = Context::Globals::GetPlayer(GetCity().GetOwner());
    Context::Globals::GetGame()->GetSignals().OnCityReligionChanged.Dispatch(eResponsibleParty, pPlayer2, eMajority);
    if (eResponsibleParty != GameCore::PlayerTypes(-1) && eResponsibleParty != GetCity().GetOwner() &&
        kCityOwner.GetReligion().HasCreatedReligion() && kCityOwner.GetReligion().GetReligionTypeCreated() != eMajority)
        kCityOwner.EditDiplomacy().SetHasCityConvertedBy(eResponsibleParty, true, *m_pCity.get());
    GameCore::Game::Religion::Edit().MarkNearbyCitiesDirty(GetCity().GetLocation());
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x99e85ec6), GetCity().GetComponentID());
}

// Linux XP2 RVA 0x28c32f0
GameCore::ReligionTypes Religion::ComputeReligiousMajority(GameCore::City::ReligionInCityList * pkCityReligions) {
    GameCore::City::ReligionInCityList * pkListToUse = pkCityReligions ? pkCityReligions : &m_ReligionStatus;
    FixedPoint xMostFollowerPressure(0);
    const GameCore::Player::Instance & kPlayer = GetPlayer();
    if (kPlayer.GetReligion().AdoptsAllyFoundedReligions()) {
        const GameCore::PlayerTypes allyPlayerType = kPlayer.GetInfluence().GetSuzerain();
        if (allyPlayerType != GameCore::PlayerTypes(-1)) {
            const GameCore::Player::Instance & kAllyPlayer = Context::Globals::GetPlayer(allyPlayerType);
            const GameCore::Player::Religion & allyPlayerReligion = kAllyPlayer.GetReligion();
            if (allyPlayerReligion.HasCreatedReligion())
                return allyPlayerReligion.GetReligionTypeCreated();
        }
    }

    int iTotalFollowers = 0;
    int iMostFollowers = -1;
    GameCore::ReligionTypes eMostFollowers = GameCore::ReligionTypes(-1);
    for (GameCore::City::ReligionInCity * religionIt = pkListToUse->begin(); religionIt != pkListToUse->end(); ++religionIt) {
        if (religionIt->m_iFollowers >= iMostFollowers && religionIt->m_xPressure >= xMostFollowerPressure) {
            iMostFollowers = religionIt->m_iFollowers;
            xMostFollowerPressure = religionIt->m_xPressure;
            eMostFollowers = religionIt->m_eReligion;
        }
        iTotalFollowers += religionIt->m_iFollowers;
    }
    return iMostFollowers + iMostFollowers < iTotalFollowers ? GameCore::ReligionTypes(-1) : eMostFollowers;
}

// Linux XP2 RVA 0x28c3530
int Religion::GetNumFollowers(GameCore::ReligionTypes eReligion) const {
    const GameCore::City::ReligionInCity * religionIt = m_ReligionStatus.begin();
    while (religionIt != m_ReligionStatus.end()) {
        if (religionIt->m_eReligion == eReligion)
            return religionIt->m_iFollowers;
        ++religionIt;
    }
    return 0;
}

// Linux XP2 RVA 0x28c3590
void Religion::DoPopulationChange(int iChange) {
    const GameCore::ReligionTypes eMajorityReligion = GetMajorityReligion();
    if (iChange > 0) {
        const int iPressure = iChange * Context::Globals::GetParameters()->RELIGION_SPREAD_ATHEISM_PRESSURE_PER_POP();
        FixedPoint xPressure(iPressure);
        AddReligiousPressure(FOLLOWER_CHANGE_POP_CHANGE, eMajorityReligion, xPressure, GameCore::PlayerTypes(-1));
    } else if (iChange < 0) {
        RecomputeFollowers(FOLLOWER_CHANGE_POP_CHANGE, eMajorityReligion, GameCore::PlayerTypes(-1));
    }
}

// Linux XP2 RVA 0x28c3620
void Religion::AddReligiousPressure(GameCore::City::ReligiousFollowerChangeReason eReason,
                                    GameCore::ReligionTypes eReligion, GameCore::FixedPoint xPressure,
                                    GameCore::PlayerTypes eResponsiblePlayer) {
    if (eReason == FOLLOWER_CHANGE_SCRIPT && xPressure > FixedPoint(0)) {
        bool bResponsibleHuman = false;
        if (eResponsiblePlayer != GameCore::PlayerTypes(-1))
            bResponsibleHuman = Context::Globals::GetPlayer(eResponsiblePlayer).IsHuman();
        const bool bVisible = Context::Globals::GetLocalPlayerVisibility().IsVisible(GetCity().GetLocation());
        if (bResponsibleHuman || bVisible) {
            const GameCore::Game::ReligionData * pReligion = GameCore::Game::Religion::Get().GetReligion(eReligion);
            if (pReligion) {
                Localization::String szString = Localization::Lookup("LOC_KILL_FAITH_PLUS");
                szString << xPressure.AsInt();
                szString << pReligion->GetName().c_str();
                GameCore::Reporting::Event::Send(
                    GameCore::Reporting::Event::Type(0x45b517d6, static_cast<uint>(GameCore::YIELD_FAITH)), GetCity().GetComponentID(),
                    GetCity().GetLocation(), szString);
            }
        }
    }
    const GameCore::ReligionTypes eOldMajorityReligion = GetMajorityReligion();
    AddReligiousPressureToList(eReligion, xPressure, m_ReligionStatus);
    RecomputeFollowers(eReason, eOldMajorityReligion, eResponsiblePlayer);
}

// Linux XP2 RVA 0x28c37f0
void Religion::DoReligionFounded(GameCore::ReligionTypes eReligion) {
    RemoveOtherReligions(eReligion, 100, GameCore::PlayerTypes(-1));
    FixedPoint xPressure(Context::Globals::GetParameters()->RELIGION_SPREAD_HOLY_CITY_PRESSURE_PER_POP() * GetCity().GetPopulation());
    const FixedPoint xPressureNeeded = PressureNeededForMajority(eReligion);
    xPressure = xPressure > xPressureNeeded ? xPressure : xPressureNeeded;
    AddReligiousPressure(FOLLOWER_CHANGE_RELIGION_FOUNDED, eReligion, xPressure, GameCore::PlayerTypes(-1));
}

// Linux XP2 RVA 0x28c38d0
GameCore::FixedPoint Religion::PressureNeededForMajority(GameCore::ReligionTypes eReligion) const {
    if (m_pCity->GetPopulation() <= 0)
        return FixedPoint(0);
    FixedPoint xTotalPressure(0);
    FixedPoint xPressure(0);
    for (const GameCore::City::ReligionInCity & it : m_ReligionStatus) {
        xTotalPressure += it.m_xPressure;
        if (it.m_eReligion == eReligion) {
            xPressure = it.m_xPressure;
        }
    }
    const int iMajorityCitizens = ((m_pCity->GetPopulation() + 1) & ~1);
    return xTotalPressure * FixedPoint(iMajorityCitizens) / FixedPoint(m_pCity->GetPopulation()) + FixedPoint(1) - xPressure;
}

// Linux XP2 RVA 0x28c3a40
GameCore::FixedPoint Religion::GetPressureFromCity() const {
    const GameCore::ReligionTypes eReligion = m_pCity->GetReligion().GetMajorityReligion();
    if (eReligion == GameCore::ReligionTypes(-1))
        return FixedPoint(0);
    const GameCore::Game::ReligionData * pReligion = GameCore::Game::Religion::Get().GetReligion(eReligion);
    if (!pReligion)
        return FixedPoint(0);

    FixedPoint xPressure;
    xPressure = Context::Globals::GetParameters()->RELIGION_SPREAD_ADJACENT_PER_TURN_PRESSURE();
    const GameCore::Player::Instance & rPlayer = Context::Globals::GetPlayer(m_pCity->GetOwner());
    bool bHolyCity = m_pCity->GetLocation() == pReligion->m_kHolyCityCoord;
    if (!bHolyCity) {
        if (rPlayer.GetInfluence().HasSuzerain() && rPlayer.GetReligion().TreatAllyCapitalAsHolyCity()) {
            const GameCore::PlayerTypes allyPlayerType = rPlayer.GetInfluence().GetSuzerain();
            const GameCore::Player::Instance & rAllyPlayer = Context::Globals::GetPlayer(allyPlayerType);
            if (rAllyPlayer.GetReligion().GetReligionTypeCreated() == eReligion)
                bHolyCity = true;
        }
        if (rPlayer.GetReligion().TreatHolySitesAsHolyCities()) {
            if (m_pCity->GetReligion().HasHolySite())
                bHolyCity = true;
        }
    }
    if (bHolyCity)
        xPressure = xPressure * FixedPoint(Context::Globals::GetParameters()->RELIGION_SPREAD_HOLY_CITY_PRESSURE_MULTIPLIER());
    else if (m_pCity->GetReligion().HasHolySite())
        xPressure = xPressure * FixedPoint(Context::Globals::GetParameters()->RELIGION_SPREAD_HOLY_SITE_PRESSURE_MULTIPLIER());

    int iModifier = rPlayer.GetReligion().GetSpreadModifier() + m_iPressureModifier;
    const GameCore::ProjectTypes eProductionProject = m_pCity->GetBuildQueue().GetCurrentProductionProject();
    if (eProductionProject != GameCore::ProjectTypes(-1)) {
        const GameCore::Definition::Project * pkProjectInfo =
            Definitions::GetProjectDefinitions().Find(static_cast<unsigned int>(eProductionProject));
        if (pkProjectInfo) {
            const GameCore::Definition::Project_XP2 * pkProjectInfoXP2 =
                Definitions::GetProject_XP2Definitions().Find(pkProjectInfo->GetProjectTypeHash());
            if (pkProjectInfoXP2 && pkProjectInfoXP2->GetReligiousPressureModifier())
                iModifier += pkProjectInfoXP2->GetReligiousPressureModifier();
        }
    }
    iModifier += 100;
    xPressure = xPressure * FixedPoint(iModifier) / FixedPoint(100);
    return Rules::Economic::Get().AdjustForGameSpeedInverted(xPressure);
}

// Linux XP2 RVA 0x28c3d20
GameCore::FixedPoint Religion::GetTotalPressureOnCity(GameCore::ReligionTypes eReligion) const {
    const GameCore::Player::CityID kCityID = GetCity().GetComponentID();
    GameCore::City::Instance * pkCity = CManager::EditCity(kCityID);
    FixedPoint xTotalPressure(0);
    const GameCore::Player::List & players = GameCore::Player::Manager::GetInstance().GetWasEverAlive();
    auto playerIt = players.begin();
    const auto playersEnd = players.end();
    for (; playerIt != playersEnd; ++playerIt) {
        GameCore::Player::Instance * pkLoopPlayer = *playerIt;
        const GameCore::Player::Cities & cities = pkLoopPlayer->GetCities();
        for (auto city = cities.Begin(); city != cities.End(); ++city) {
            const GameCore::City::Instance * pkSourceCity = city.operator->();
            const GameCore::PlotCoord & sourceLocation = pkSourceCity->GetLocation();
            const GameCore::PlotCoord & destinationLocation = pkCity->GetLocation();
            if (sourceLocation.x != destinationLocation.x || sourceLocation.y != destinationLocation.y) {
                const FixedPoint xPressure =
                    pkLoopPlayer->GetReligion().GetAdjacentCityReligiousPressure(eReligion, &*city, pkCity);
                if (xPressure > FixedPoint(0))
                    xTotalPressure = xTotalPressure + xPressure;
            }
        }
    }
    return xTotalPressure;
}

// Linux XP2 RVA 0x28c3ef0
GameCore::FixedPoint Religion::GetAdjacentCityReligiousPressure(GameCore::ReligionTypes eReligion,
                                                                 const GameCore::Player::ComponentID & kSourceCityID) const {
    const GameCore::PlayerTypes eSourceOwner = kSourceCityID.GetOwner();
    const GameCore::Player::Instance & rPlayer = Player::Manager::GetInstance().GetPlayer(eSourceOwner);
    const GameCore::City::Instance * pSourceCity = CManager::GetCity(kSourceCityID);
    const GameCore::Player::CityID kDestCityID = GetCity().GetComponentID();
    const GameCore::City::Instance * pDestCity = CManager::GetCity(kDestCityID);
    const FixedPoint xPressure = rPlayer.GetReligion().GetAdjacentCityReligiousPressure(eReligion, pSourceCity, pDestCity);
    FixedPoint xOne(1);
    const FixedPoint xPressureIncrease =
        rPlayer.GetDiplomacy().GetReligiousPressureIncreaseFromAlliances(pDestCity->GetReligion());
    return xPressure * (xOne + xPressureIncrease);
}

// Linux XP2 RVA 0x28c3fe0
void Religion::GetReligiousPressureBreakdown(GameCore::City::CityReligiousPressureList & vBreakdown) const {
    vBreakdown.clear();
    const GameCore::Map::Instance * pkMap = Context::Globals::GetMap();
    const GameCore::PlotCoord kCityLocation = GetCity().GetLocation();
    const GameCore::Player::List & players = Player::Manager::GetInstance().GetWasEverAlive();
    auto playerIt = players.begin();
    const auto playerEnd = players.end();
    for (; playerIt != playerEnd; ++playerIt) {
        GameCore::Player::Instance * pkLoopPlayer = *playerIt;
        const GameCore::Player::Cities & cities = pkLoopPlayer->GetCities();
        for (auto city = cities.Begin(); city != cities.End(); ++city) {
            const GameCore::City::Instance * pkOtherCity = city.operator->();
            const GameCore::PlotCoord & otherLocation = pkOtherCity->GetLocation();
            if (otherLocation.x != kCityLocation.x || otherLocation.y != kCityLocation.y) {
                const GameCore::ReligionTypes eReligion = city.operator->()->GetReligion().GetMajorityReligion();
                const FixedPoint xReligiousPressure =
                    GetAdjacentCityReligiousPressure(eReligion, city.operator->()->GetComponentID());
                if (xReligiousPressure != FixedPoint(0)) {
                    GameCore::City::CityReligiousPressure kPlotCityReligiousPressure;
                    kPlotCityReligiousPressure.kCityID = city.operator->()->GetComponentID();
                    kPlotCityReligiousPressure.eReligionType = city.operator->()->GetReligion().GetMajorityReligion();
                    kPlotCityReligiousPressure.xReligiousPressureFromCity = xReligiousPressure;
                    kPlotCityReligiousPressure.xReligiousPressureFromTrade = FixedPoint(0.0f);
                    vBreakdown.push_back(kPlotCityReligiousPressure);
                }
            }
        }
    }
}

// Linux XP2 RVA 0x28c4200
bool Religion::HasBeenInitiated(GameCore::ReligionTypes eReligion) const {
    auto it = eastl::find_if(m_ReligionStatus.begin(), m_ReligionStatus.end(), [&eReligion](const GameCore::City::ReligionInCity & religion) {
        return religion.m_eReligion == eReligion;
    });
    return it != m_ReligionStatus.end() && it->m_bInitiationBonusPaid;
}

// Linux XP2 RVA 0x28c42b0
void Religion::SetInitiated(GameCore::ReligionTypes eReligion, bool bNewValue) {
    auto it = eastl::find_if(m_ReligionStatus.begin(), m_ReligionStatus.end(), [&eReligion](const GameCore::City::ReligionInCity & religion) {
        return religion.m_eReligion == eReligion;
    });
    if (it != m_ReligionStatus.end())
        it->m_bInitiationBonusPaid = bNewValue;
}

// Linux XP2 RVA 0x28c4360
bool Religion::CanConvert() const {
    GameCore::Player::Manager & manager = Player::Manager::GetInstance();
    const GameCore::Player::Instance & kPlayer = manager.GetPlayer(m_pCity->GetOwner());
    if (kPlayer.GetReligion().AdoptsAllyFoundedReligions()) {
        const GameCore::PlayerTypes allyPlayerType = kPlayer.GetInfluence().GetSuzerain();
        if (allyPlayerType != GameCore::PlayerTypes(-1)) {
            const GameCore::Player::Instance & kAllyPlayer = Context::Globals::GetPlayer(allyPlayerType);
            if (kAllyPlayer.GetReligion().HasCreatedReligion())
                return false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x28c43e0
void Religion::AddOneFollower(GameCore::ReligionTypes eReligion) {
    const GameCore::ReligionTypes eOldMajorityReligion = GetMajorityReligion();
    const int iPopulation = GetCity().GetPopulation();
    if (iPopulation <= 0)
        return;

    FixedPoint xTotalPressure(0);
    FixedPoint xPressureOtherReligions(0);
    for (const GameCore::City::ReligionInCity & religionIt : m_ReligionStatus) {
        xTotalPressure += religionIt.m_xPressure;
        if (religionIt.m_eReligion != eReligion)
            xPressureOtherReligions += religionIt.m_xPressure;
    }
    if (xPressureOtherReligions <= FixedPoint(0))
        return;
    if (xTotalPressure == FixedPoint(0)) {
        FixedPoint xPressure(Context::Globals::GetParameters()->RELIGION_SPREAD_ATHEISM_PRESSURE_PER_POP());
        AddReligiousPressure(FOLLOWER_CHANGE_SCRIPT, eOldMajorityReligion,
                             xPressure, GameCore::PlayerTypes(-1));
        return;
    }

    const FixedPoint xPressurePerFollower = xTotalPressure / FixedPoint(iPopulation);
    for (GameCore::City::ReligionInCity & religionIt : m_ReligionStatus) {
        if (religionIt.m_eReligion == eReligion) {
            religionIt.m_xPressure = religionIt.m_xPressure + xPressurePerFollower;
        } else {
            const FixedPoint xPressureReduction =
                (religionIt.m_xPressure / xPressurePerFollower) * (xTotalPressure / xPressureOtherReligions);
            religionIt.m_xPressure = religionIt.m_xPressure - xPressureReduction;
        }
    }
    RecomputeFollowers(FOLLOWER_CHANGE_SCRIPT, eOldMajorityReligion, GameCore::PlayerTypes(-1));
}

// Linux XP2 RVA 0x28c4620
void Religion::SetAllCityToReligion(GameCore::ReligionTypes eReligion) {
    const GameCore::ReligionTypes eOldMajorityReligion = GetMajorityReligion();
    m_ReligionStatus.clear();
    const FixedPoint xPressure(Context::Globals::GetParameters()->RELIGION_SPREAD_ATHEISM_PRESSURE_PER_POP() * GetCity().GetPopulation());
    GameCore::City::ReligionInCity newReligion(eReligion, 0, xPressure, false);
    m_ReligionStatus.push_back(newReligion);
    RecomputeFollowers(FOLLOWER_CHANGE_SCRIPT, eOldMajorityReligion, GameCore::PlayerTypes(-1));
}

// Linux XP2 RVA 0x28c46d0
void Religion::AddReligiousPressureToList(GameCore::ReligionTypes eReligion, GameCore::FixedPoint xPressureAdded,
                                           GameCore::City::ReligionInCityList & cityReligions) {
    for (GameCore::City::ReligionInCity & it : cityReligions) {
        if (it.m_eReligion == eReligion) {
            it.m_xPressure += xPressureAdded;
            return;
        }
    }
    GameCore::City::ReligionInCity newReligion(eReligion, 0, xPressureAdded, false);
    cityReligions.push_back(newReligion);
}

// Linux XP2 RVA 0x28c48a0
void Religion::RemovePressureOneReligion(GameCore::ReligionTypes eReligion, GameCore::FixedPoint xPressureRemoved,
                                          GameCore::PlayerTypes eResponsiblePlayer) {
    const GameCore::ReligionTypes eOldMajorityReligion = GetMajorityReligion();
    GameCore::City::ReligionInCityList tempReligionStatus;
    for (const GameCore::City::ReligionInCity & religion : m_ReligionStatus)
        tempReligionStatus.push_back(religion);
    m_ReligionStatus.clear();
    for (GameCore::City::ReligionInCity * it = tempReligionStatus.begin(); it != tempReligionStatus.end(); ++it) {
        GameCore::FixedPoint xPressure = it->m_xPressure;
        if (it->m_eReligion == eReligion)
            xPressure = xPressure - xPressureRemoved;
        if (xPressure > FixedPoint(0)) {
            it->m_xPressure = xPressure;
            m_ReligionStatus.push_back(*it);
        }
    }
    RecomputeFollowers(FOLLOWER_CHANGE_RELIGIOUS_COMBAT, eOldMajorityReligion, eResponsiblePlayer);
}

// Linux XP2 RVA 0x28c4a20
void Religion::SimulateSpreadReligion(GameCore::ReligionTypes eReligion, int iRemovalPercent,
                                      GameCore::FixedPoint xPressureAdded, GameCore::ReligionTypes & eMajorityResult,
                                      int & iNumFollowers) {
    GameCore::City::ReligionInCityList tempReligionStatus(m_ReligionStatus);
    RemoveOtherReligionsFromList(eReligion, iRemovalPercent, tempReligionStatus);
    AddReligiousPressureToList(eReligion, xPressureAdded, tempReligionStatus);
    RecomputeFollowersForList(eReligion, tempReligionStatus, eMajorityResult, iNumFollowers);
    eMajorityResult = ComputeReligiousMajority(&tempReligionStatus);
    for (GameCore::City::ReligionInCity * it = tempReligionStatus.begin(); it != tempReligionStatus.end(); ++it) {
        if (it->m_eReligion == eReligion) {
            iNumFollowers = it->m_iFollowers;
            break;
        }
    }
}

// Linux XP2 RVA 0x28c4b20
void Religion::RecomputeFollowersForList(GameCore::ReligionTypes eReligion,
                                         GameCore::City::ReligionInCityList & cityReligions,
                                         GameCore::ReligionTypes & eMajorityResult, int & iNumFollowers) {
    const int iPopulation = GetCity().GetPopulation();
    if (iPopulation <= 0)
        return;

    FixedPoint xTotalPressure(0);
    for (const GameCore::City::ReligionInCity & it : cityReligions)
        xTotalPressure = xTotalPressure + it.m_xPressure;
    if (xTotalPressure <= FixedPoint(0))
        return;

    const FixedPoint xPressurePerFollower = xTotalPressure / FixedPoint(iPopulation);
    int iUnassignedFollowers = iPopulation;
    for (GameCore::City::ReligionInCity & it : cityReligions) {
        const FixedPoint xNumFollowers = it.m_xPressure / xPressurePerFollower;
        it.m_iFollowers = xNumFollowers.AsInt();
        iUnassignedFollowers -= it.m_iFollowers;
        const FixedPoint xPressure = FixedPoint(it.m_iFollowers) * xPressurePerFollower;
        it.m_xRemainder = it.m_xPressure - xPressure;
    }
    for (int iI = 0; iI < iUnassignedFollowers; ++iI) {
        FixedPoint xLargestRemainder(0);
        GameCore::City::ReligionInCity * itLargestRemainder = nullptr;
        for (GameCore::City::ReligionInCity * iter = cityReligions.begin(); iter != cityReligions.end(); ++iter) {
            if (iter && iter->m_xRemainder >= xLargestRemainder) {
                xLargestRemainder = iter->m_xRemainder;
                itLargestRemainder = iter;
            }
        }
        if (itLargestRemainder && xLargestRemainder > FixedPoint(0)) {
            ++itLargestRemainder->m_iFollowers;
            itLargestRemainder->m_xRemainder = 0;
        }
    }
}

// Linux XP2 RVA 0x28c4d70
void Religion::OnPlayerGaveInfluenceToken(GameCore::PlayerTypes eFromPlayer, int iTokensReceived) {
    GameCore::Player::Instance & kPlayer = EditPlayer();
    if (!kPlayer.IsMajor() && kPlayer.GetReligion().AdoptsAllyFoundedReligions())
        RecomputeFollowers(FOLLOWER_CHANGE_NEW_CITY_STATE_ALLY, m_eMajorityReligion, GameCore::PlayerTypes(-1));
}

// Linux XP2 RVA 0x28c4e40
void Religion::RecomputeNextReligion() {
    if (m_eNextReligion != GameCore::ReligionTypes(-1) || m_iTurnsToNextReligion != -1)
        return;
    m_eNextReligion = GameCore::ReligionTypes(-1);
    m_iTurnsToNextReligion = 0;

    eastl::vector<FixedPoint, eastl::allocator> aLifetimePressureByReligion;
    FixedPoint xHighestPressure(0);
    const GameCore::Game::ReligionList & religionList = GameCore::Game::Religion::Get().GetReligions();
    if (religionList.size() == 0)
        return;

    for (unsigned int iI = 0; iI <= Definitions::GetReligionDefinitions().GetCount(); ++iI) {
        FixedPoint xPressure(0);
        aLifetimePressureByReligion.push_back(static_cast<FixedPoint &&>(xPressure));
    }

    FixedPoint xTotalPressureThisTurn(0);
    FixedPoint xTotalLifetimePressure(0);
    GameCore::ReligionTypes eReligionHighestPressure = GameCore::ReligionTypes(-1);
    for (const GameCore::Game::ReligionData kReligion : religionList) {
        const FixedPoint xTotalPressure = GetTotalPressureOnCity(kReligion.m_eReligion);
        if (xTotalPressure > xHighestPressure) {
            xHighestPressure = xTotalPressure;
            eReligionHighestPressure = kReligion.m_eReligion;
        }
        xTotalPressureThisTurn += xTotalPressure;
    }
    if (eReligionHighestPressure == GameCore::ReligionTypes(-1) || eReligionHighestPressure == m_eMajorityReligion)
        return;

    const FixedPoint xDiff = xHighestPressure - xTotalPressureThisTurn / FixedPoint(2);
    if (xDiff > FixedPoint(0)) {
        GameCore::City::ReligionInCity * it = m_ReligionStatus.begin();
        const GameCore::City::ReligionInCity * end = m_ReligionStatus.end();
        for (; it != end; ++it) {
            aLifetimePressureByReligion[static_cast<unsigned int>(it->m_eReligion) + 1] = it->m_xPressure;
            xTotalLifetimePressure += it->m_xPressure;
        }
        const FixedPoint xLifetimePressureNeeded =
            xTotalLifetimePressure / FixedPoint(2) -
            aLifetimePressureByReligion[static_cast<unsigned int>(eReligionHighestPressure) + 1];
        m_eNextReligion = eReligionHighestPressure;
        m_iTurnsToNextReligion = (xLifetimePressureNeeded / xDiff).AsInt() + 1;
    }
}

} // namespace GameCore::City
