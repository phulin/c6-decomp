#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class DiplomaticAction_XP1CollectionBuilder {
public:
    static GameCore::Definition::DiplomaticAction_XP1 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
