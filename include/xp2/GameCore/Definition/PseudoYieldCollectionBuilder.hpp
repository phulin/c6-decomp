#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class PseudoYieldCollectionBuilder {
public:
    // XP2 declaration 0x2207900
    static GameCore::Definition::PseudoYield * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22079a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22079b0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
