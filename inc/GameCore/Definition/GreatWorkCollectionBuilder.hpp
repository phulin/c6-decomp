#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatWork; }

namespace GameCore::Definition {

class GreatWorkCollectionBuilder {
public:
    // XP2 declaration 0x21fd6c0
    static GameCore::Definition::GreatWork * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fd8f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fd900
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
