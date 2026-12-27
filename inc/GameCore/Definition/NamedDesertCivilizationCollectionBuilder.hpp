#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedDesertCivilization; }

namespace GameCore::Definition {

class NamedDesertCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x22038c0
    static GameCore::Definition::NamedDesertCivilization * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203960
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203970
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
