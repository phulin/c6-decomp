#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticStateActionCollectionBuilder {
public:
    // XP2 declaration 0x21f3620
    static GameCore::Definition::DiplomaticStateAction * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3770
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f3780
    static const char * GetBuilderSql();
};

} // namespace xp2::GameCore::Definition
