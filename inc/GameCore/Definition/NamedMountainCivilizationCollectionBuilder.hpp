#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedMountainCivilization; }

namespace GameCore::Definition {

class NamedMountainCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x2203d60
    static GameCore::Definition::NamedMountainCivilization * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203e00
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203e10
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
