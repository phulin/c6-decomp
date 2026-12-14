#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Building_TourismBomb_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21ee2a0
    static GameCore::Definition::Building_TourismBomb_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ee340
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ee350
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
