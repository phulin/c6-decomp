#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Feature_XP2; }

namespace GameCore::Definition {

class Feature_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21f96d0
    static GameCore::Definition::Feature_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f97e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f97f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
