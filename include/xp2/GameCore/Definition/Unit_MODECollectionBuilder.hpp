#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Unit_MODECollectionBuilder {
public:
    // XP2 declaration 0x221e4d0
    static GameCore::Definition::Unit_MODE * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221e570
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221e580
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
