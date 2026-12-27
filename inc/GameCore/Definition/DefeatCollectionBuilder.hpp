#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Defeat; }

namespace GameCore::Definition {

class DefeatCollectionBuilder {
public:
    // XP2 declaration 0x21f1d70
    static GameCore::Definition::Defeat * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f1f00
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f1f10
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
