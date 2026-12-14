#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class RandomEventCollectionBuilder {
public:
    // XP2 declaration 0x2208840
    static GameCore::Definition::RandomEvent * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2208c20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2208c30
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
