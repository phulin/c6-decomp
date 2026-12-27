#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BeliefClass; }

namespace GameCore::Definition {

class BeliefClassCollectionBuilder {
public:
    // XP2 declaration 0x21eb210
    static GameCore::Definition::BeliefClass * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eb2f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eb300
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
