#pragma once

#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"

namespace GameCore::WorldBuilder {

// Linux XP2 RVA 0x2d66f70
inline const ValueChangedList& ChangedObjectEntry::GetEntries() const { return m_kValueEdits; }

} // namespace GameCore::WorldBuilder
