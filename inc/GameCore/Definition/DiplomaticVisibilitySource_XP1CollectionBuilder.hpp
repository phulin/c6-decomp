#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticVisibilitySource_XP1; }

namespace GameCore::Definition {

class DiplomaticVisibilitySource_XP1CollectionBuilder {
public:
    // XP2 declaration 0x21f44c0
    static GameCore::Definition::DiplomaticVisibilitySource_XP1 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f4580
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f4590
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
