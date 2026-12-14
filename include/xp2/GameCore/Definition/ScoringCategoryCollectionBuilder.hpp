#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class ScoringCategoryCollectionBuilder {
public:
    // XP2 declaration 0x22171c0
    static GameCore::Definition::ScoringCategory * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217280
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217290
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
