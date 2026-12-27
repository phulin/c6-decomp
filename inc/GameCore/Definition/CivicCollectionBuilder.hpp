#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }

namespace GameCore::Definition {

class CivicCollectionBuilder {
public:
    // XP2 declaration 0x21ef2e0
    static GameCore::Definition::Civic * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ef520
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ef530
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
