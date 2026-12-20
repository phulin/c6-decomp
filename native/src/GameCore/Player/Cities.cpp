#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/City/InitializationParameters.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"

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
