#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Notification; }

namespace GameCore::Definition {

class NotificationCollectionBuilder {
public:
    // XP2 declaration 0x2204bb0
    static GameCore::Definition::Notification * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2204e60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2204e70
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
