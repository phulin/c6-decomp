#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class AppealHousingChange; }

namespace GameCore::Definition {

class AppealHousingChangeCollectionBuilder {
public:
    // XP2 declaration 0x21e9310
    static GameCore::Definition::AppealHousingChange * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e93f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e9400
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
