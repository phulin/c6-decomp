#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Belief; }

namespace GameCore::Definition {

class BeliefCollectionBuilder {
public:
    // XP2 declaration 0x21eb0a0
    static GameCore::Definition::Belief * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eb180
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eb190
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
