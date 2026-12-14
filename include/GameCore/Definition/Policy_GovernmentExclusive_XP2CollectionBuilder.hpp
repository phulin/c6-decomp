#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Definition {

class Policy_GovernmentExclusive_XP2CollectionBuilder {
public:
    static GameCore::Definition::Policy_GovernmentExclusive_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
