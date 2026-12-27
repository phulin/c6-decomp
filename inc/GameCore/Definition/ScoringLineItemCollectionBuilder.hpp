#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ScoringLineItem; }

namespace GameCore::Definition {

class ScoringLineItemCollectionBuilder {
public:
    // XP2 declaration 0x2217320
    static GameCore::Definition::ScoringLineItem * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217610
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217620
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
