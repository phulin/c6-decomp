#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class NamedRiverCollectionBuilder {
public:
    // XP2 declaration 0x22040e0
    static GameCore::Definition::NamedRiver * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
