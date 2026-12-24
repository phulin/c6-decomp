#include "GameCore/WorldBuilder/Mod/LocalizationPair.hpp"
#include "GameCore/WorldBuilder/Configuration/Manager.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"
#include "MSVC2012.inl"
#include "GameCore/WorldBuilder/ValueChangeHandler.hpp"
#include "GameCore/WorldBuilder/ValueChangedEntry.hpp"
#include "GameCore/WorldBuilder/ValueEntry.hpp"

namespace GameCore::WorldBuilder::Configuration {

// Linux XP2 RVA 0x2d5da80
void Manager::Uninitialize() {
    ClearValueHandlers();
    m_kChangedObjects.Clear();
}

// Linux XP2 RVA 0x2d5d9a0
void Manager::ClearValueHandlers() {
    for (auto it = m_kValueHandlers.begin(); it != m_kValueHandlers.end(); ++it)
        delete it->second;
    m_kValueHandlers.clear();
}

} // namespace GameCore::WorldBuilder::Configuration

namespace GameCore::WorldBuilder::Configuration {

// Linux XP2 RVA 0x2d5d870
Manager::Manager() = default;

// Linux XP2 RVA 0x2d5d8a0
Manager::~Manager() = default;

} // namespace GameCore::WorldBuilder::Configuration
