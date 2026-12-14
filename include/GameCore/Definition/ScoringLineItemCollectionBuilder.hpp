#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class ScoringLineItemCollectionBuilder {
public:
    // XP2 declaration 0x2217320
    static GameCore::Definition::ScoringLineItem * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
