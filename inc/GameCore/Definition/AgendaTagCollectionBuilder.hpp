#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class AgendaTag; }

namespace GameCore::Definition {

class AgendaTagCollectionBuilder {
public:
    // XP2 declaration 0x21e8360
    static GameCore::Definition::AgendaTag * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e83e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e83f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
