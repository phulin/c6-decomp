#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class NamedSeaCollectionBuilder {
public:
    // XP2 declaration 0x2204330
    static GameCore::Definition::NamedSea * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
