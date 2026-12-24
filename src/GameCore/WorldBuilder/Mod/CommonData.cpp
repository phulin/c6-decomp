#include "GameCore/WorldBuilder/Mod/CommonData.hpp"
#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"
#include "GameCore/WorldBuilder/ValueChangedEntry.hpp"

namespace GameCore::WorldBuilder::Mod {

// Linux XP2 RVA 0x2d681c0
CommonData::CommonData()
    : m_bDirty(false) {}

} // namespace GameCore::WorldBuilder::Mod
