#include "GameCore/WorldBuilder/Mod/LocalizationPair.hpp"
#include "GameCore/WorldBuilder/City/Manager.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"
#include "MSVC2012.inl"
#include "GameCore/WorldBuilder/ValueChangeHandler.hpp"
#include "GameCore/WorldBuilder/ValueChangedEntry.hpp"
#include "GameCore/WorldBuilder/ValueEntry.hpp"

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d595e0
Manager::~Manager() {
    Uninitialize();
}

// Linux XP2 RVA 0x2d59640
void Manager::Uninitialize() {
    ClearValueHandlers();
    m_kChangedObjects.Clear();
}

// Linux XP2 RVA 0x2d59750
void Manager::ClearValueHandlers() {
    for (auto it = m_kCityValueHandlers.begin(); it != m_kCityValueHandlers.end(); ++it)
        delete it->second;
    for (auto it = m_kDistrictValueHandlers.begin(); it != m_kDistrictValueHandlers.end(); ++it)
        delete it->second;
    m_kCityValueHandlers.clear();
    m_kDistrictValueHandlers.clear();
}

} // namespace GameCore::WorldBuilder::City

namespace GameCore::WorldBuilder::City {

// Linux XP2 RVA 0x2d59590
Manager::Manager() = default;

} // namespace GameCore::WorldBuilder::City
