#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_InvalidAdjacentFeature; }

namespace GameCore::Definition {

class Improvement_InvalidAdjacentFeatureCollectionBuilder {
public:
    // XP2 declaration 0x2200070
    static GameCore::Definition::Improvement_InvalidAdjacentFeature * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200110
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200120
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
