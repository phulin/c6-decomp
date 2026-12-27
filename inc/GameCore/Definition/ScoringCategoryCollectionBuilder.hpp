#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ScoringCategory; }

namespace GameCore::Definition {

class ScoringCategoryCollectionBuilder {
public:
    // XP2 declaration 0x22171c0
    static GameCore::Definition::ScoringCategory * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217280
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217290
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
