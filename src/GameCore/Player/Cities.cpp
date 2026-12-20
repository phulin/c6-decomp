#include "GameCore/Player/Cities.hpp"

#include "GameCore/City/Instance.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x20039a0
const Cities::CityList& Cities::GetList() const { return m_kCities; }

Cities::CityList& Cities::EditList() { return m_kCities; }

// Linux XP2 RVA 0x1fe2870
Cities::CityList::const_iterator Cities::begin() const { return m_kCities.begin(); }

// Linux XP2 RVA 0x1fe2880
Cities::CityList::const_iterator Cities::end() const { return m_kCities.end(); }

// Linux XP2 RVA 0x20a8cc0
Cities::CityList::iterator Cities::begin() { return m_kCities.begin(); }

// Linux XP2 RVA 0x20a8cd0
Cities::CityList::iterator Cities::end() { return m_kCities.end(); }

// Linux XP2 RVA 0x2a589c0
Cities::~Cities() = default;

} // namespace GameCore::Player
