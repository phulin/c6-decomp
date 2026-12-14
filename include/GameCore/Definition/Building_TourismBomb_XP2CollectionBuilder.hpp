#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Building_TourismBomb_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21ee2a0
    static GameCore::Definition::Building_TourismBomb_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
