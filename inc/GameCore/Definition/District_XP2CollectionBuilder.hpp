#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class District_XP2; }

namespace GameCore::Definition {

class District_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21f5c20
    static GameCore::Definition::District_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f5d30
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f5d40
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
