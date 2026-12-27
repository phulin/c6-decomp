#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_ValidFeature; }

namespace GameCore::Definition {

class Improvement_ValidFeatureCollectionBuilder {
public:
    // XP2 declaration 0x22009d0
    static GameCore::Definition::Improvement_ValidFeature * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200af0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200b00
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
