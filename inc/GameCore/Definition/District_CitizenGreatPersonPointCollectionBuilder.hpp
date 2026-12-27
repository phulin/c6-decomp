#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class District_CitizenGreatPersonPoint; }

namespace GameCore::Definition {

class District_CitizenGreatPersonPointCollectionBuilder {
public:
    // XP2 declaration 0x21f56d0
    static GameCore::Definition::District_CitizenGreatPersonPoint * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f5790
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f57a0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
