#pragma once

#include "xp2/types.hpp"

namespace GameCore::Definition {

class NamedMountainCollectionBuilder {
public:
    // XP2 declaration 0x2203c40
    static GameCore::Definition::NamedMountain * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    static const char * GetBuilderCountSql();
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
