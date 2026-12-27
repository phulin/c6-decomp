#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BarbarianTribeName; }

namespace GameCore::Definition {

class BarbarianTribeNameCollectionBuilder {
public:
    // XP2 declaration 0x21ea2b0
    static GameCore::Definition::BarbarianTribeName * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ea5f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ea600
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
