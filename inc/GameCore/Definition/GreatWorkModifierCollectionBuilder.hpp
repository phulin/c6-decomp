#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatWorkModifier; }

namespace GameCore::Definition {

class GreatWorkModifierCollectionBuilder {
public:
    // XP2 declaration 0x21fd9a0
    static GameCore::Definition::GreatWorkModifier * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fda40
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fda50
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
