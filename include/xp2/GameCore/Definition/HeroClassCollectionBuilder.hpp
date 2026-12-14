#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class HeroClassCollectionBuilder {
public:
    // XP2 declaration 0x21fea00
    static GameCore::Definition::HeroClass * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21febd0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21febe0
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
