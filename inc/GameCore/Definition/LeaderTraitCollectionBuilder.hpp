#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class LeaderTrait; }

namespace GameCore::Definition {

class LeaderTraitCollectionBuilder {
public:
    // XP2 declaration 0x22016f0
    static GameCore::Definition::LeaderTrait * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201790
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22017a0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
