#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_DamagedUnit.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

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

// Linux XP2 RVA 0x2208fb0
void RandomEvent_DamagedUnit::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2208ff0
void RandomEvent_DamagedUnit::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22090d0
const char * RandomEvent_DamagedUnitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_DamagedUnits";
}

// Linux XP2 RVA 0x22090e0
const char * RandomEvent_DamagedUnitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, RandomEventType, UnitType FROM RandomEvent_DamagedUnits ORDER BY rowid";
}

} // namespace GameCore::Definition
