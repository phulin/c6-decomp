#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticStateAction; }

namespace GameCore::Definition {

class DiplomaticStateActionCollectionBuilder {
public:
    // XP2 declaration 0x21f3620
    static GameCore::Definition::DiplomaticStateAction * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3770
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f3780
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
