#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Improvement_ValidFeatureCollectionBuilder {
public:
    // XP2 declaration 0x22009d0
    static GameCore::Definition::Improvement_ValidFeature * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200af0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200b00
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
