#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class WarCollectionBuilder {
public:
    static GameCore::Definition::War * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
