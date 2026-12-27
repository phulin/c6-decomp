#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ExcludedGreatPersonClass; }

namespace GameCore::Definition {

class ExcludedGreatPersonClassCollectionBuilder {
public:
    // XP2 declaration 0x21f8550
    static GameCore::Definition::ExcludedGreatPersonClass * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f85f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f8600
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
