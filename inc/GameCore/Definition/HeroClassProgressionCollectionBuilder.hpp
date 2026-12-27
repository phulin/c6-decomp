#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class HeroClassProgression; }

namespace GameCore::Definition {

class HeroClassProgressionCollectionBuilder {
public:
    // XP2 declaration 0x21fec90
    static GameCore::Definition::HeroClassProgression * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fee60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fee70
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
