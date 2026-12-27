#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource_ValidFeature; }

namespace GameCore::Definition {

class Resource_ValidFeatureCollectionBuilder {
public:
    // XP2 declaration 0x2216660
    static GameCore::Definition::Resource_ValidFeature * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216700
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216710
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
