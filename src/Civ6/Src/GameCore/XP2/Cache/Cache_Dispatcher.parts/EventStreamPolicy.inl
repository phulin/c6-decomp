#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"

namespace GameCore::Cache {

// Linux XP2 template EventStreamPolicy.FreeNode
template<class Container>
void EventStreamPolicy::FreeNode(Container& instances, uint id) {
    if (!instances.is_element_valid(id)) return;
    instances.Free(id);
    if (!instances.size())
        instances.max_reserve(Dispatcher::GetMaxIdleReserveEntries(instances.entry_size()));
}

} // namespace GameCore::Cache
