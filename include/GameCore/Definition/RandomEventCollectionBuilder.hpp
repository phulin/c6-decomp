#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class RandomEventCollectionBuilder {
public:
    static GameCore::Definition::RandomEvent * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
