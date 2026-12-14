#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class RandomAgendaCivicTagCollectionBuilder {
public:
    // XP2 declaration 0x2207ef0
    static GameCore::Definition::RandomAgendaCivicTag * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2207f90
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2207fa0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
