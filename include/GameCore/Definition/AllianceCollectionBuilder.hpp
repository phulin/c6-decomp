#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class AllianceCollectionBuilder {
public:
    static GameCore::Definition::Alliance * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
