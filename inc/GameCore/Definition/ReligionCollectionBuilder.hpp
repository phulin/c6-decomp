#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Religion; }

namespace GameCore::Definition {

class ReligionCollectionBuilder {
public:
    // XP2 declaration 0x220a110
    static GameCore::Definition::Religion * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x220a230
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x220a240
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
