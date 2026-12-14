#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class RandomAgendaCollectionBuilder {
public:
    // XP2 declaration 0x2207dc0
    static GameCore::Definition::RandomAgenda * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
