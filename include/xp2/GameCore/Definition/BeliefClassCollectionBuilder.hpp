#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class BeliefClassCollectionBuilder {
public:
    // XP2 declaration 0x21eb210
    static GameCore::Definition::BeliefClass * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eb2f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eb300
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
