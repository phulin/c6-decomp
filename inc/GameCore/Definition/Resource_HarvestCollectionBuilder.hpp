#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource_Harvest; }

namespace GameCore::Definition {

class Resource_HarvestCollectionBuilder {
public:
    // XP2 declaration 0x2215e80
    static GameCore::Definition::Resource_Harvest * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215f80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215f90
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
