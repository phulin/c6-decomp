#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class TraitCollectionBuilder {
public:
    // XP2 declaration 0x221a240
    static GameCore::Definition::Trait * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
