#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Alliance; }

namespace GameCore::Definition {

class AllianceCollectionBuilder {
public:
    // XP2 declaration 0x21e8e90
    static GameCore::Definition::Alliance * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8f80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8f90
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
