#include "GameCore/WorldBuilder/Mod/LocalizationPair.hpp"
#include "GameCore/WorldBuilder/Map/Manager.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"
#include "MSVC2012.inl"
#include "GameCore/WorldBuilder/ValueChangeHandler.hpp"
#include "GameCore/WorldBuilder/ValueChangedEntry.hpp"
#include "GameCore/WorldBuilder/ValueEntry.hpp"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d600a0
void Manager::Uninitialize() {
    ClearValueHandlers();
}

// Linux XP2 RVA 0x2d5ffc0
void Manager::ClearValueHandlers() {
    for (auto it = m_kValueHandlers.begin(); it != m_kValueHandlers.end(); ++it)
        delete it->second;
    m_kValueHandlers.clear();
}

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5fee0
Manager::Manager() = default;

// Linux XP2 RVA 0x2d5ff10
Manager::~Manager() = default;

} // namespace GameCore::WorldBuilder::Map
