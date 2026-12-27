#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class StartBiasFeature; }

namespace GameCore::Definition {

class StartBiasFeatureCollectionBuilder {
public:
    // XP2 declaration 0x2217c60
    static GameCore::Definition::StartBiasFeature * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217d20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217d30
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
