#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class BeliefCollectionBuilder {
public:
    // XP2 declaration 0x21eb0a0
    static GameCore::Definition::Belief * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eb180
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eb190
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
