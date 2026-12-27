#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ObsoletePolicy; }

namespace GameCore::Definition {

class ObsoletePolicyCollectionBuilder {
public:
    // XP2 declaration 0x2204f60
    static GameCore::Definition::ObsoletePolicy * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2205060
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2205070
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
