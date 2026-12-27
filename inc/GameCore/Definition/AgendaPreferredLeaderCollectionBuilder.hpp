#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class AgendaPreferredLeader; }

namespace GameCore::Definition {

class AgendaPreferredLeaderCollectionBuilder {
public:
    // XP2 declaration 0x21e8220
    static GameCore::Definition::AgendaPreferredLeader * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e82e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e82f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
