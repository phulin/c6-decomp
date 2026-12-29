#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_SlotCount.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Government_SlotCountGovernmentReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Government_SlotCountGovernmentReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2294e20
    static const char * GetPropertySql();
    // XP2 declaration 0x2294e50
    static void AssignProperty(GameCore::Definition::Government_SlotCount * government_SlotCount, const GameCore::Definition::Government * governmentReference);
};

inline const char * Government_SlotCountGovernmentReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Governments as T1 "
           "inner join Government_SlotCounts as T2 on T2.GovernmentType = T1.GovernmentType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Government_SlotCountGovernmentReferencePropertyBuilder::AssignProperty(GameCore::Definition::Government_SlotCount * row, const GameCore::Definition::Government * value) {
    row->SetGovernmentReference(value);
}

class Government_SlotCountSlotReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Government_SlotCountSlotReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2294e70
    static const char * GetPropertySql();
    // XP2 declaration 0x2294ed0
    static void AssignProperty(GameCore::Definition::Government_SlotCount * government_SlotCount, const GameCore::Definition::GovernmentSlot * slotReference);
};

inline const char * Government_SlotCountSlotReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GovernmentSlots as T1 "
           "inner join Government_SlotCounts as T2 on T2.GovernmentSlotType = T1.GovernmentSlotType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Government_SlotCountSlotReferencePropertyBuilder::AssignProperty(GameCore::Definition::Government_SlotCount * row, const GameCore::Definition::GovernmentSlot * value) {
    row->SetSlotReference(value);
}

// Linux XP2 RVA 0x21fb1e0
GameCore::Definition::Government_SlotCount * Government_SlotCountCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2236570
    auto* row = new Government_SlotCount();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGovernmentSlotType(query->GetText(1));
    row->SetGovernmentType(query->GetText(2));
    row->SetNumSlots(query->GetInt(3));
    return row;
}

// Linux XP2 RVA 0x21fb2c0
void ResolveReferences_Government_SlotCountGovernmentReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Government_SlotCountCollection & rows, const GameCore::Definition::GovernmentCollection & targets) {
    Government_SlotCountGovernmentReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fb2d0
void ResolveReferences_Government_SlotCountSlotReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Government_SlotCountCollection & rows, const GameCore::Definition::GovernmentSlotCollection & targets) {
    Government_SlotCountSlotReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government_SlotCount.parts/Government_SlotCount.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fb180
void Government_SlotCount::SetGovernmentSlotType(const char * governmentSlotType) {
    if (governmentSlotType) {
        m_GovernmentSlotType = governmentSlotType;
    } else {
        m_GovernmentSlotType.Empty();
    }
}

// Linux XP2 RVA 0x21fb1a0
void Government_SlotCount::SetGovernmentType(const char * governmentType) {
    if (governmentType) {
        m_GovernmentType = governmentType;
        m_GovernmentTypeHash = GameCore::Utilities::MakeHash(governmentType);
    } else {
        m_GovernmentType.Empty();
        m_GovernmentTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fb2a0
const char * Government_SlotCountCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Government_SlotCounts";
}

// Linux XP2 RVA 0x21fb2b0
const char * Government_SlotCountCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GovernmentSlotType, GovernmentType, NumSlots FROM Government_SlotCounts ORDER BY rowid";
}

} // namespace GameCore::Definition
