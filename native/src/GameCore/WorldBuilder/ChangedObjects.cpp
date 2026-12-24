#include "GameCore/WorldBuilder/ChangedObjects.hpp"
#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"
#include "GameCore/WorldBuilder/ValueChangedEntry.hpp"
#include "MSVC2012.inl"

namespace GameCore::WorldBuilder {

// Linux XP2 RVA 0x2d75620
void ChangedObjects::Clear() {
    m_kEntries.clear();
}

} // namespace GameCore::WorldBuilder
