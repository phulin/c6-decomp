#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class DiplomaticStateCollectionBuilder {
public:
    static GameCore::Definition::DiplomaticState * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
