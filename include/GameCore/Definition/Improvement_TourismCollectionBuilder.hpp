#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class Improvement_TourismCollectionBuilder {
public:
    // XP2 declaration 0x22003b0
    static GameCore::Definition::Improvement_Tourism * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
