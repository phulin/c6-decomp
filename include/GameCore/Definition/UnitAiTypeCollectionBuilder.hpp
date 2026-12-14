#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class UnitAiTypeCollectionBuilder {
public:
    static GameCore::Definition::UnitAiType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
