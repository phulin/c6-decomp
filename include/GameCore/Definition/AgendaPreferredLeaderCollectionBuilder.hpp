#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class AgendaPreferredLeaderCollectionBuilder {
public:
    // XP2 declaration 0x21e8220
    static GameCore::Definition::AgendaPreferredLeader * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
