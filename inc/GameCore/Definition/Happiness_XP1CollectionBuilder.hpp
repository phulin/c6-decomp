#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Happiness_XP1; }

namespace GameCore::Definition {

class Happiness_XP1CollectionBuilder {
public:
    // XP2 declaration 0x21fe6c0
    static GameCore::Definition::Happiness_XP1 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fe760
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fe770
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
