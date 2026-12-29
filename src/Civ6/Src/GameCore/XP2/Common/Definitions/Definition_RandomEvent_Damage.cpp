#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class RandomEvent_DamageRandomEventReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomEvent_DamageRandomEventReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229d9a0
    static const char * GetPropertySql();
    // XP2 declaration 0x229da20
    static void AssignProperty(GameCore::Definition::RandomEvent_Damage * randomEvent_Damage, const GameCore::Definition::RandomEvent * randomEventReference);
};

inline const char * RandomEvent_DamageRandomEventReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomEvents as T1 "
           "inner join RandomEvent_Damages as T2 on T2.RandomEventType = T1.RandomEventType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void RandomEvent_DamageRandomEventReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent_Damage * row, const GameCore::Definition::RandomEvent * value) {
    row->SetRandomEventReference(value);
}

// Linux XP2 RVA 0x2208d20
RandomEvent_Damage * RandomEvent_DamageCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2245b00
    auto* row = new RandomEvent_Damage();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCoastalLowlandPercentage(nullptr);
    } else {
        row->SetCoastalLowlandPercentage(query->GetInt(1));
    }
    row->SetDamageType(query->GetText(2));
    row->SetExtraRangePercentage(query->GetInt(3));
    row->SetFalloutDuration(query->GetInt(4));
    row->SetMaxHP(query->GetInt(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMaxTurn(nullptr);
    } else {
        row->SetMaxTurn(query->GetInt(6));
    }
    row->SetMinHP(query->GetInt(7));
    if (query->ColumnType(8) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinTurn(nullptr);
    } else {
        row->SetMinTurn(query->GetInt(8));
    }
    row->SetPercentage(query->GetInt(9));
    row->SetRandomEventType(query->GetText(10));
    return row;
}

// Linux XP2 RVA 0x2208fa0
void ResolveReferences_RandomEvent_DamageRandomEventReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEvent_DamageCollection & rows, const GameCore::Definition::RandomEventCollection & targets) {
    RandomEvent_DamageRandomEventReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.parts/RandomEvent_Damage.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208ca0
void RandomEvent_Damage::SetDamageType(const char * damageType) {
    if (damageType) {
        m_DamageType = damageType;
        m_DamageTypeHash = GameCore::Utilities::MakeHash(damageType);
    } else {
        m_DamageType.Empty();
        m_DamageTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2208ce0
void RandomEvent_Damage::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2208f80
const char * RandomEvent_DamageCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Damages";
}

// Linux XP2 RVA 0x2208f90
const char * RandomEvent_DamageCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CoastalLowlandPercentage, DamageType, ExtraRangePercentage, FalloutDuration, MaxHP, "
           "MaxTurn, MinHP, MinTurn, Percentage, RandomEventType FROM RandomEvent_Damages ORDER BY rowid";
}

} // namespace GameCore::Definition
