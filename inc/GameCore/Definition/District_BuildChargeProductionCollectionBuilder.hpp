#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class District_BuildChargeProduction; }

namespace GameCore::Definition {

class District_BuildChargeProductionCollectionBuilder {
public:
    // XP2 declaration 0x21f55b0
    static GameCore::Definition::District_BuildChargeProduction * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f5670
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f5680
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
