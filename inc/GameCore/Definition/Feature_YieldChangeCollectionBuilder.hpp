#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Feature_YieldChange; }

namespace GameCore::Definition {

class Feature_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21f9880
    static GameCore::Definition::Feature_YieldChange * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9940
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9950
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
