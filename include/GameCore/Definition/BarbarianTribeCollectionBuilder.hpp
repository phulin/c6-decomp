#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class BarbarianTribeCollectionBuilder {
public:
    static GameCore::Definition::BarbarianTribe * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
