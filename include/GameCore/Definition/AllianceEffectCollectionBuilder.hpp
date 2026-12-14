#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class AllianceEffectCollectionBuilder {
public:
    // XP2 declaration 0x21e9070
    static GameCore::Definition::AllianceEffect * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
