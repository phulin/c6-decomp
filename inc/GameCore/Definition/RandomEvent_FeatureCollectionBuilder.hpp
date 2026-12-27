#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomEvent_Feature; }

namespace GameCore::Definition {

class RandomEvent_FeatureCollectionBuilder {
public:
    // XP2 declaration 0x2209170
    static GameCore::Definition::RandomEvent_Feature * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2209210
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2209220
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
