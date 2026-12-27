#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class District_CitizenYieldChange; }

namespace GameCore::Definition {

class District_CitizenYieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21f5830
    static GameCore::Definition::District_CitizenYieldChange * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f58f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f5900
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
