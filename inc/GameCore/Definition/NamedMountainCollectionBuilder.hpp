#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedMountain; }

namespace GameCore::Definition {

class NamedMountainCollectionBuilder {
public:
    // XP2 declaration 0x2203c40
    static GameCore::Definition::NamedMountain * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203cf0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203d00
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
