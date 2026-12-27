#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource_Distribution; }

namespace GameCore::Definition {

class Resource_DistributionCollectionBuilder {
public:
    // XP2 declaration 0x2215cb0
    static GameCore::Definition::Resource_Distribution * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215da0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215db0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
