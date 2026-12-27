#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedOcean; }

namespace GameCore::Definition {

class NamedOceanCollectionBuilder {
public:
    // XP2 declaration 0x2203e90
    static GameCore::Definition::NamedOcean * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203f40
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203f50
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
