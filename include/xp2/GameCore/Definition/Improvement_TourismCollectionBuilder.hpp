#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class Improvement_TourismCollectionBuilder {
public:
    // XP2 declaration 0x22003b0
    static GameCore::Definition::Improvement_Tourism * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22004f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200500
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
