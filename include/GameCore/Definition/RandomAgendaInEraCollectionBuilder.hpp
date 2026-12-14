#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class RandomAgendaInEraCollectionBuilder {
public:
    // XP2 declaration 0x2208290
    static GameCore::Definition::RandomAgendaInEra * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2208360
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2208370
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
