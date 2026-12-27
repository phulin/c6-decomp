#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Technology_XP2; }

namespace GameCore::Definition {

class Technology_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2219b00
    static GameCore::Definition::Technology_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2219bc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2219bd0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
