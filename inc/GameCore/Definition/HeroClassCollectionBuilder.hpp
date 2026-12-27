#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class HeroClass; }

namespace GameCore::Definition {

class HeroClassCollectionBuilder {
public:
    // XP2 declaration 0x21fea00
    static GameCore::Definition::HeroClass * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21febd0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21febe0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
