#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class CongressAiChangeCollectionBuilder {
public:
    static GameCore::Definition::CongressAiChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
