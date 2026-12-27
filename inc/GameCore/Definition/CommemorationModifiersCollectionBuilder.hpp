#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CommemorationModifiers; }

namespace GameCore::Definition {

class CommemorationModifiersCollectionBuilder {
public:
    // XP2 declaration 0x21f04d0
    static GameCore::Definition::CommemorationModifiers * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f0570
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f0580
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
