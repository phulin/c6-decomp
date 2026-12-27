#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Feature_AdjacentYield; }

namespace GameCore::Definition {

class Feature_AdjacentYieldCollectionBuilder {
public:
    // XP2 declaration 0x21f9260
    static GameCore::Definition::Feature_AdjacentYield * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9320
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9330
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
