#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class BoostHandlerCollectionBuilder {
public:
    static GameCore::Definition::BoostHandler * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
