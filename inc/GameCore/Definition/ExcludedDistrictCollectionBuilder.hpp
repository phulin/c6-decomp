#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ExcludedDistrict; }

namespace GameCore::Definition {

class ExcludedDistrictCollectionBuilder {
public:
    // XP2 declaration 0x21f8440
    static GameCore::Definition::ExcludedDistrict * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f84e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f84f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
