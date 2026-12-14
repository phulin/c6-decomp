#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class MomentIllustrationCollectionBuilder {
public:
    // XP2 declaration 0x2203200
    static GameCore::Definition::MomentIllustration * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
