#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ComplimentModifiers; }

namespace GameCore::Definition {

class ComplimentModifiersCollectionBuilder {
public:
    // XP2 declaration 0x21f0ad0
    static GameCore::Definition::ComplimentModifiers * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f0b70
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f0b80
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
