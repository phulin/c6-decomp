#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class RandomAgendaEraTagCollectionBuilder {
public:
    // XP2 declaration 0x2207ff0
    static GameCore::Definition::RandomAgendaEraTag * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2208090
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22080a0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
