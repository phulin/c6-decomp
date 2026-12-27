#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitReplace; }

namespace GameCore::Definition {

class UnitReplaceCollectionBuilder {
public:
    // XP2 declaration 0x221ded0
    static GameCore::Definition::UnitReplace * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221df70
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221df80
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
