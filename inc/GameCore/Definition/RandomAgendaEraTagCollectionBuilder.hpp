#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomAgendaEraTag; }

namespace GameCore::Definition {

class RandomAgendaEraTagCollectionBuilder {
public:
    // XP2 declaration 0x2207ff0
    static GameCore::Definition::RandomAgendaEraTag * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2208090
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22080a0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
