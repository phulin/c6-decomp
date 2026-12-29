#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ValidSubType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkSlotType.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ValidSubType.parts/GreatWork_ValidSubType.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class GreatWork_ValidSubTypeObjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWork_ValidSubTypeObjectReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296900
    static const char * GetPropertySql();
    // XP2 declaration 0x2296940
    static void AssignProperty(GameCore::Definition::GreatWork_ValidSubType * greatWork_ValidSubType, const GameCore::Definition::GreatWorkObjectType * objectReference);
};

inline const char * GreatWork_ValidSubTypeObjectReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatWorkObjectTypes as T1 "
           "inner join GreatWork_ValidSubTypes as T2 on T2.GreatWorkObjectType = T1.GreatWorkObjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void GreatWork_ValidSubTypeObjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork_ValidSubType * row, const GameCore::Definition::GreatWorkObjectType * value) {
    row->SetObjectReference(value);
}

class GreatWork_ValidSubTypeSlotReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatWork_ValidSubTypeSlotReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296960
    static const char * GetPropertySql();
    // XP2 declaration 0x22969c0
    static void AssignProperty(GameCore::Definition::GreatWork_ValidSubType * greatWork_ValidSubType, const GameCore::Definition::GreatWorkSlotType * slotReference);
};

inline const char * GreatWork_ValidSubTypeSlotReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatWorkSlotTypes as T1 "
           "inner join GreatWork_ValidSubTypes as T2 on T2.GreatWorkSlotType = T1.GreatWorkSlotType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void GreatWork_ValidSubTypeSlotReferencePropertyBuilder::AssignProperty(GameCore::Definition::GreatWork_ValidSubType * row, const GameCore::Definition::GreatWorkSlotType * value) {
    row->SetSlotReference(value);
}

// Linux XP2 RVA 0x21fe1a0
GameCore::Definition::GreatWork_ValidSubType * GreatWork_ValidSubTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22393d0
    auto* row = new GreatWork_ValidSubType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatWorkObjectType(query->GetText(1));
    row->SetGreatWorkSlotType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21fe260
void ResolveReferences_GreatWork_ValidSubTypeObjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWork_ValidSubTypeCollection & rows, const GameCore::Definition::GreatWorkObjectTypeCollection & targets) {
    GreatWork_ValidSubTypeObjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fe270
void ResolveReferences_GreatWork_ValidSubTypeSlotReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWork_ValidSubTypeCollection & rows, const GameCore::Definition::GreatWorkSlotTypeCollection & targets) {
    GreatWork_ValidSubTypeSlotReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fe120
void GreatWork_ValidSubType::SetGreatWorkObjectType(const char * greatWorkObjectType) {
    if (greatWorkObjectType) {
        m_GreatWorkObjectType = greatWorkObjectType;
        m_GreatWorkObjectTypeHash = GameCore::Utilities::MakeHash(greatWorkObjectType);
    } else {
        m_GreatWorkObjectType.Empty();
        m_GreatWorkObjectTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fe160
void GreatWork_ValidSubType::SetGreatWorkSlotType(const char * greatWorkSlotType) {
    if (greatWorkSlotType) {
        m_GreatWorkSlotType = greatWorkSlotType;
        m_GreatWorkSlotTypeHash = GameCore::Utilities::MakeHash(greatWorkSlotType);
    } else {
        m_GreatWorkSlotType.Empty();
        m_GreatWorkSlotTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fe240
const char * GreatWork_ValidSubTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatWork_ValidSubTypes";
}

// Linux XP2 RVA 0x21fe250
const char * GreatWork_ValidSubTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatWorkObjectType, GreatWorkSlotType FROM GreatWork_ValidSubTypes ORDER BY rowid";
}

} // namespace GameCore::Definition
