#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class AgendaTagCollectionBuilder {
public:
    // XP2 declaration 0x21e8360
    static GameCore::Definition::AgendaTag * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
