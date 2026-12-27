#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GovernorModifiers; }

namespace GameCore::Definition {

class GovernorModifiersCollectionBuilder {
public:
    // XP2 declaration 0x21fb880
    static GameCore::Definition::GovernorModifiers * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fb920
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fb930
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
