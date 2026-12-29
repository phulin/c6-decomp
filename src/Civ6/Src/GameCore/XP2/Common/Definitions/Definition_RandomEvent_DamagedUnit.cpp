#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_DamagedUnit.parts/RandomEvent_DamagedUnit.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/RandomEvent_DamagedUnit.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_DamagedUnit.h"
#include "au/GameCore/Definition/RandomEvent_DamagedUnitCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209030
GameCore::Definition::RandomEvent_DamagedUnit * RandomEvent_DamagedUnitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2245d10
    auto* row = new RandomEvent_DamagedUnit();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetRandomEventType(query->GetText(1));
    row->SetUnitType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
