#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Trait; }

namespace GameCore::Definition {

class TraitCollectionBuilder {
public:
    // XP2 declaration 0x221a240
    static GameCore::Definition::Trait * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221a360
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221a370
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
