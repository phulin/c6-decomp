#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class QuestCollectionBuilder {
public:
    static GameCore::Definition::Quest * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
