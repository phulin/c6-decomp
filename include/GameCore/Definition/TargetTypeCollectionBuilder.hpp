#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class TargetTypeCollectionBuilder {
public:
    static GameCore::Definition::TargetType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
