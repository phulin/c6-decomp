#pragma once

#include "GameCore/Cache/Dispatcher.hpp"

namespace GameCore::Cache {

class EventStreamPolicy {
public:
    // Linux XP2 template EventStreamPolicy.FreeNode
    template<class Container>
    static void FreeNode(Container& instances, unsigned id) {
        if (!instances.is_element_valid(id)) return;
        instances.Free(id);
        if (!instances.size())
            instances.max_reserve(Dispatcher::GetMaxIdleReserveEntries(instances.entry_size()));
    }
};

} // namespace GameCore::Cache
