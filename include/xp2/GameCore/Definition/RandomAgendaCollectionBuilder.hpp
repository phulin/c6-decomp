#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class RandomAgendaCollectionBuilder {
public:
    // XP2 declaration 0x2207dc0
    static GameCore::Definition::RandomAgenda * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2207e70
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2207e80
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
