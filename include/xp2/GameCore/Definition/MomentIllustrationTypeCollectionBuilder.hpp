#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class MomentIllustrationTypeCollectionBuilder {
public:
    // XP2 declaration 0x2203340
    static GameCore::Definition::MomentIllustrationType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22033c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22033d0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
