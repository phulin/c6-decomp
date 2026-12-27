#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticAction; }

namespace GameCore::Definition {

class DiplomaticActionCollectionBuilder {
public:
    // XP2 declaration 0x21f2780
    static GameCore::Definition::DiplomaticAction * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f2cc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f2cd0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
