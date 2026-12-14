#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class RandomAgenda_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2208410
    static GameCore::Definition::RandomAgenda_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22084e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22084f0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
