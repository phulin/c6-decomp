#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatWorkObjectType; }

namespace GameCore::Definition {

class GreatWorkObjectTypeCollectionBuilder {
public:
    // XP2 declaration 0x21fdb00
    static GameCore::Definition::GreatWorkObjectType * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fdc00
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fdc10
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
