#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class DiplomaticVisibilitySource_XP1CollectionBuilder {
public:
    static GameCore::Definition::DiplomaticVisibilitySource_XP1 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
