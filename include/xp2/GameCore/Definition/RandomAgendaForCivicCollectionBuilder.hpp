#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class RandomAgendaForCivicCollectionBuilder {
public:
    // XP2 declaration 0x2208110
    static GameCore::Definition::RandomAgendaForCivic * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22081e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22081f0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
