#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/ParentPtr.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a5c5b0
const Instance & Cities::GetPlayer() const {
    return *m_pPlayer;
}

Instance & Cities::EditPlayer() {
    return *m_pPlayer;
}

} // namespace GameCore::Player

#include "RecycledIDContainer.inl"
#include "GameCore/City/InitializationParameters.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Context/Globals.hpp"
#include <algorithm>

namespace GameCore::Player {

// Linux XP2 RVA 0x2a589c0
Cities::~Cities() = default;

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x1fe2870
RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator Cities::begin() const {
    return m_kCities.begin();
}

// Linux XP2 RVA 0x1fe2880
RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator Cities::end() const {
    return m_kCities.end();
}

// Linux XP2 RVA 0x20039a0
const GameCore::Player::Cities::CityList & Cities::GetList() const {
    return m_kCities;
}

// Linux XP2 RVA 0x20a8cc0
RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator Cities::begin() {
    return m_kCities.begin();
}

// Linux XP2 RVA 0x20a8cd0
RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator Cities::end() {
    return m_kCities.end();
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2425490
uint GameCore::Player::Cities::GetPeakCities() const { return m_uiPeakCities; }

// Linux XP2 RVA 0x241ff20
void GameCore::Player::Cities::SetCitiesFreshWaterHousingBonus(bool value) { this->m_bCitiesFreshWaterHousingBonus = value; }

// Linux XP2 RVA 0x288c680
bool GameCore::Player::Cities::HasCitiesFreshWaterHousingBonus() const { return m_bCitiesFreshWaterHousingBonus; }

// Linux XP2 RVA 0x2167870
int GameCore::Player::Cities::GetCityUrbanDefenses() const { return m_iCityUrbanDefenses; }

// Linux XP2 RVA 0x287ecd0
int GameCore::Player::Cities::GetExtraStartingPopulationOffHomeContinent() const { return m_iExtraStartingPopulationOffHomeContinent.get(); }

// Linux XP2 RVA 0x212a220
GameCore::ContinentTypes GameCore::Player::Cities::GetHomeContinent() const { return m_eHomeContinent.get(); }

namespace GameCore::Player {

// Linux XP2 RVA 0x1fcd080
uint Cities::GetCount() const {
    return m_kCities.Size();
}

// Linux XP2 RVA 0x242a020
bool Cities::HasEverBuiltACity() const {
    return m_uiPeakCities != 0;
}

// Linux XP2 RVA 0x28bcf90
void Cities::SetHomeContinent(ContinentTypes eNewValue) {
    m_eHomeContinent = eNewValue;
}

// Linux XP2 RVA 0x2a597e0
City::Instance * Cities::Find(IDType id) const {
    return m_kCities.Find(id);
}

// Linux XP2 RVA 0x2a5a1d0
void Cities::ChangeExtraStartingPopulationOffHomeContinent(int iChange) {
    if (iChange) m_iExtraStartingPopulationOffHomeContinent = static_cast<int>(
        static_cast<uint>(m_iExtraStartingPopulationOffHomeContinent.get()) + iChange);
}

// Linux XP2 RVA 0x2a5a200
void Cities::SetPopulationAfterConquest(int iPercent) {
    if (iPercent) m_iPopulationAfterConquest = iPercent;
}

// Linux XP2 RVA 0x2a5a740
void Cities::SetDistrictBuildingBanned(DistrictTypes eDistrict, bool bBan) {
    if (eDistrict == DistrictTypes(-1)) return;
    auto& entries = m_bannedDistrictBuildings.edit();
    if (bBan) {
        entries.push_back(eDistrict);
    } else {
        for (auto it = entries.begin(); it != m_bannedDistrictBuildings.edit().end(); ++it) {
            if (*it == eDistrict) {
                m_bannedDistrictBuildings.edit().erase(it);
                break;
            }
        }
    }
}

// Linux XP2 RVA 0x2a5b280
void Cities::DoTurnDeactivate() {
    CheckUnhandledCityDecisions();
}

// Linux XP2 RVA 0x1fcd090
RecycledIDContainer<City::Instance, 8, 16>::const_iterator Cities::Begin() const {
    return m_kCities.Begin();
}

// Linux XP2 RVA 0x1fcd0b0
RecycledIDContainer<City::Instance, 8, 16>::const_iterator Cities::End() const {
    return m_kCities.End();
}

// Linux XP2 RVA 0x20a8d10
RecycledIDContainer<City::Instance, 8, 16>::iterator Cities::Begin() {
    return m_kCities.Begin();
}

// Linux XP2 RVA 0x20a8d20
RecycledIDContainer<City::Instance, 8, 16>::iterator Cities::End() {
    return m_kCities.End();
}

// Linux XP2 RVA 0x1fccc30
BuildingTypes Cities::GetBuildBuilding(BuildingTypes eBuilding) const {
    const int index = static_cast<int>(eBuilding);
    return index < 0 ? BuildingTypes(-1) : m_buildingBuildMap.get()[index];
}

// Linux XP2 RVA 0x1fe29e0
bool Cities::CanEverConstruct(BuildingTypes eBuilding) const {
    const int index = static_cast<int>(eBuilding);
    return index >= 0 && m_buildingBuildMap.get()[index] == eBuilding;
}

// Linux XP2 RVA 0x2a5a650
bool Cities::IsCityProductionBanned(BuildingTypes eBuilding) const {
    const auto& entries = m_bannedBuildings.get();
    auto it = entries.begin();
    const auto end = entries.end();
    while (it != end) {
        if (*it == eBuilding) return true;
        ++it;
    }
    return false;
}

// Linux XP2 RVA 0x2a5a6a0
bool Cities::IsCityProductionBanned(DistrictTypes eDistrict) const {
    const auto& entries = m_bannedDistricts.get();
    auto it = entries.begin();
    const auto end = entries.end();
    while (it != end) {
        if (*it == eDistrict) return true;
        ++it;
    }
    return false;
}

// Linux XP2 RVA 0x2a5a6f0
bool Cities::IsCityProductionBanned(ProjectTypes eProject) const {
    const auto& entries = m_bannedProjects.get();
    auto it = entries.begin();
    const auto end = entries.end();
    while (it != end) {
        if (*it == eProject) return true;
        ++it;
    }
    return false;
}

// Linux XP2 RVA 0x2a5a7e0
bool Cities::IsDistrictBuildingBanned(DistrictTypes eDistrict) const {
    const auto& entries = m_bannedDistrictBuildings.get();
    auto it = entries.begin();
    const auto end = entries.end();
    while (it != end) {
        if (*it == eDistrict) return true;
        ++it;
    }
    return false;
}

// Linux XP2 RVA 0x2a5af10
bool Cities::HasCityOnContinent(ContinentTypes continent) const {
    const auto& entries = m_aeSettledContinents.get();
    return std::find(entries.begin(), entries.end(), continent) != entries.end();
}

// Linux XP2 RVA 0x2a59a90
const City::Instance * Cities::GetOriginalCapitalCity() const {
    const auto owner = m_pPlayer->GetID();
    for (auto* player : Manager::GetInstance().GetWasEverAlive()) {
        auto& cities = player->GetCities();
        CityList::const_iterator it;
        it = cities.Begin();
        while (it != cities.End()) {
            auto* city = &*it;
            if (city->IsOriginalCapital() && city->GetOriginalOwner() == owner) return city;
            it++;
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a59ba0
City::Instance * Cities::EditOriginalCapitalCity() {
    const auto owner = m_pPlayer->GetID();
    for (auto* player : Manager::GetInstance().GetWasEverAlive()) {
        auto& cities = player->EditCities();
        CityList::iterator it;
        it = cities.Begin();
        while (it != cities.End()) {
            auto* city = &*it;
            if (city->IsOriginalCapital() && city->GetOriginalOwner() == owner) return city;
            it++;
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a59930
City::Instance * Cities::GetCapitalCity() const {
    CityList::const_iterator it;
    it = Begin();
    while (it != End()) {
        auto* city = &*it;
        if (city->IsCapital()) return const_cast<City::Instance*>(city);
        it++;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a599e0
City::Instance * Cities::EditCapitalCity() {
    CityList::iterator it;
    it = Begin();
    while (it != End()) {
        auto* city = &*it;
        if (city->IsCapital()) return city;
        it++;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a5b040
int Cities::GetNumOriginalCities() const {
    int count = 0;
    auto it = m_kCities.begin();
    const auto end = m_kCities.end();
    for (; it != end; ++it) {
        const auto& city = *it;
        count += city.GetOwner() == city.GetOriginalOwner();
    }
    return count;
}

// Linux XP2 RVA 0x2a5b0e0
int Cities::GetNumOriginalCapitalsCaptured() const {
    int count = 0;
    auto it = m_kCities.begin();
    const auto end = m_kCities.end();
    for (; it != end; ++it) {
        const auto& city = *it;
        if (city.GetOwner() != city.GetOriginalOwner() && city.IsOriginalCapital()) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2a5af60
int Cities::GetNumCapturedCityStates() const {
    int count = 0;
    auto it = m_kCities.begin();
    const auto end = m_kCities.end();
    for (; it != end; ++it) {
        const auto& city = *it;
        if (city.GetOwner() != city.GetOriginalOwner() &&
            !Context::Globals::GetPlayer(city.GetOriginalOwner()).IsMajor() &&
            !Context::Globals::GetPlayer(city.GetOriginalOwner()).IsBarbarian()) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2a5b4b0
int Cities::GetNumBuildings(BuildingTypes eBuilding) const {
    int count = 0;
    CityList::const_iterator it;
    it = Begin();
    while (it != End()) {
        count += it->GetBuildings().HasBuilding(eBuilding);
        ++it;
    }
    return count;
}

// Linux XP2 RVA 0x2a5b570
void Cities::RemoveUnassignedProductionOverflow() {
    for (auto it = m_kCities.Begin(); it != m_kCities.End(); ++it) {
        auto* city = Find(it->GetID());
        if (!city->GetBuildQueue().Front()) city->EditBuildQueue().ClearOverflow();
    }
}

// Linux XP2 RVA 0x2a5b640
void Cities::DoSetTurnComplete(Events::TurnRequest::RequestSubTypes eRequestType) {
    using Request = Events::TurnRequest::RequestSubTypes;
    if ((eRequestType == Request::UserForced || eRequestType == Request::TurnTimerExpired) && GetPlayer().IsHuman()) {
        RemoveUnassignedProductionOverflow();
    }
}

// Linux XP2 RVA 0x2a5a830
bool Cities::HasSlotForGreatWork(GreatWorkListIndex iIndex) const {
    CityList::const_iterator it;
    it = Begin();
    while (it != End()) {
        if ((*it).GetBuildings().CanAddGreatWork(iIndex, nullptr)) return true;
        it++;
    }
    return false;
}

// Linux XP2 RVA 0x2a5a8f0
void Cities::AddGreatWork(GreatWorkListIndex iIndex) {
    CityList::iterator it;
    it = Begin();
    while (it != End()) {
        auto& city = *it;
        if (city.GetBuildings().CanAddGreatWork(iIndex, nullptr)) {
            city.EditBuildings().AddGreatWork(iIndex);
            return;
        }
        it++;
    }
}

} // namespace GameCore::Player
