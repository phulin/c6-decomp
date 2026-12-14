#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class VotingBlockerCollectionBuilder {
public:
    static GameCore::Definition::VotingBlocker * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
