#include "GameCore/WorldBuilder/Mod/LocalizationStringTable.hpp"
#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"
#include "GameCore/WorldBuilder/Mod/LocalizationLanguageTable.hpp"
#include "GameCore/WorldBuilder/ValueChangedEntry.hpp"

namespace GameCore::WorldBuilder::Mod {

// Linux XP2 RVA 0x2d465b0
const GameCore::WorldBuilder::Mod::LocalizationStringTable::List & LocalizationStringTable::GetLanguages() const {
    return m_kList;
}

} // namespace GameCore::WorldBuilder::Mod
