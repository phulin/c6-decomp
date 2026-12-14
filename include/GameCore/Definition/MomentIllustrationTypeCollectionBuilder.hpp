#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class MomentIllustrationTypeCollectionBuilder {
public:
    // XP2 declaration 0x2203340
    static GameCore::Definition::MomentIllustrationType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
