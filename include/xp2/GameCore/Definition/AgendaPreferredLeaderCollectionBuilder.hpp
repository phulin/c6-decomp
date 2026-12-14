#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class AgendaPreferredLeaderCollectionBuilder {
public:
    // XP2 declaration 0x21e8220
    static GameCore::Definition::AgendaPreferredLeader * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e82e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e82f0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
