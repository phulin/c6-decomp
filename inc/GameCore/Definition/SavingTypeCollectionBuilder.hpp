#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class SavingType; }

namespace GameCore::Definition {

class SavingTypeCollectionBuilder {
public:
    // XP2 declaration 0x2216f00
    static GameCore::Definition::SavingType * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216f80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216f90
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
