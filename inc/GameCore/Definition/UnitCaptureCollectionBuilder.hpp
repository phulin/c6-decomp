#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitCapture; }

namespace GameCore::Definition {

class UnitCaptureCollectionBuilder {
public:
    // XP2 declaration 0x221c830
    static GameCore::Definition::UnitCapture * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221c8d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221c8e0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
