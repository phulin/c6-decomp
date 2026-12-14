#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class CommemorationModifiersCollectionBuilder {
public:
    // XP2 declaration 0x21f04d0
    static GameCore::Definition::CommemorationModifiers * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f0570
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f0580
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
