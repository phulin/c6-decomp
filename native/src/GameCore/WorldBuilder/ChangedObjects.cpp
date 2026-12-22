#include "GameCore/WorldBuilder/ChangedObjects.hpp"
#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"

namespace GameCore::WorldBuilder {

// Linux XP2 RVA 0x2d75620
void ChangedObjects::Clear() {
    m_kEntries.clear();
}

} // namespace GameCore::WorldBuilder
