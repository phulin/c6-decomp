#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class NamedRiverCollectionBuilder {
public:
    // XP2 declaration 0x22040e0
    static GameCore::Definition::NamedRiver * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2204190
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22041a0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
