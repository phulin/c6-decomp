#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class TurnPhaseCollectionBuilder {
public:
    static TurnPhase* BuildDefinition(Database::IDatabaseQuery1* query);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
