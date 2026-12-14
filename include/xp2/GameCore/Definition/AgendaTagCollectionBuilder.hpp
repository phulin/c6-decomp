#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class AgendaTagCollectionBuilder {
public:
    // XP2 declaration 0x21e8360
    static GameCore::Definition::AgendaTag * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e83e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e83f0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
