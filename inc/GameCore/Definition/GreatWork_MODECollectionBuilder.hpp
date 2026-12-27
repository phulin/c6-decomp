#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatWork_MODE; }

namespace GameCore::Definition {

class GreatWork_MODECollectionBuilder {
public:
    // XP2 declaration 0x21fe040
    static GameCore::Definition::GreatWork_MODE * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fe100
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fe110
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
