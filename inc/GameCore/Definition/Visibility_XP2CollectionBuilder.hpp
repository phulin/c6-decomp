#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Visibility_XP2; }

namespace GameCore::Definition {

class Visibility_XP2CollectionBuilder {
public:
    // XP2 declaration 0x221f130
    static GameCore::Definition::Visibility_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221f1f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221f200
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
