#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Visibility; }

namespace GameCore::Definition {

class VisibilityCollectionBuilder {
public:
    // XP2 declaration 0x221f010
    static GameCore::Definition::Visibility * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221f0d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221f0e0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
