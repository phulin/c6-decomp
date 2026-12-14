#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class RandomAgenda_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2208410
    static GameCore::Definition::RandomAgenda_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
