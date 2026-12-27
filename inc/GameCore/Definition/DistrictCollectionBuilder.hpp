#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class District; }

namespace GameCore::Definition {

class DistrictCollectionBuilder {
public:
    // XP2 declaration 0x21f4bb0
    static GameCore::Definition::District * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f51d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f51e0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
