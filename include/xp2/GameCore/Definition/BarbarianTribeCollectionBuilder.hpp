#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class BarbarianTribeCollectionBuilder {
public:
    // XP2 declaration 0x21e9c10
    static GameCore::Definition::BarbarianTribe * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e9f20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e9f30
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
