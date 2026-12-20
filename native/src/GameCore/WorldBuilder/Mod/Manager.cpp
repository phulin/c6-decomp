#include "GameCore/WorldBuilder/Mod/LocalizationPair.hpp"
#include "GameCore/WorldBuilder/Mod/Manager.hpp"
#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"
#include "GameCore/WorldBuilder/ValueChangedEntry.hpp"
#include "GameCore/WorldBuilder/Mod/LocalizationLanguageTable.hpp"

namespace GameCore::WorldBuilder::Mod {

// Linux XP2 RVA 0x2d465a0
const GameCore::WorldBuilder::Mod::LocalizationStringTable & Manager::GetLocalizationStrings() const {
    return m_kLocalizationStrings;
}

// Linux XP2 RVA 0x2d68140
void Manager::Uninitialize() {
    return;
}

// Linux XP2 RVA 0x2d69ff0
const GameCore::WorldBuilder::Mod::MetaData & Manager::GetMetaData() const {
    return m_kMetaData;
}

} // namespace GameCore::WorldBuilder::Mod

namespace GameCore::WorldBuilder::Mod {

// Linux XP2 RVA 0x2d67ca0
Manager::Manager() = default;

// Linux XP2 RVA 0x2d67d00
Manager::~Manager() = default;

} // namespace GameCore::WorldBuilder::Mod
