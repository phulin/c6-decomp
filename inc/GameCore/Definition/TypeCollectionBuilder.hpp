#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Type; }

namespace GameCore::Definition {

class TypeCollectionBuilder {
public:
    // XP2 declaration 0x221ae60
    static GameCore::Definition::Type * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221af20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221af30
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
