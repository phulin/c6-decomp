#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2283cb0
    static const char * GetPropertySql();
    // XP2 declaration 0x2283ce0
    static void AssignProperty(GameCore::Definition::BarbarianTribe_MapConditionSet * barbarianTribe_MapConditionSet, const GameCore::Definition::BarbarianTribe * tribeTypeReference);
};

inline const char * BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BarbarianTribes as T1 "
           "inner join BarbarianTribe_MapConditionSets as T2 on T2.TribeType = T1.TribeType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribe_MapConditionSet * row, const GameCore::Definition::BarbarianTribe * value) {
    row->SetTribeTypeReference(value);
}

// Linux XP2 RVA 0x231adb0
const char * BarbarianTribe_MapConditionSet::GetTypeName() const {
    return m_MapConditionSetType.c_str();
}

// Linux XP2 RVA 0x21eabc0
GameCore::Definition::BarbarianTribe_MapConditionSet * BarbarianTribe_MapConditionSetCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2222b50
    auto* row = new BarbarianTribe_MapConditionSet();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetMapConditionSetType(query->GetText(1));
    row->SetPriority(query->GetInt(2));
    row->SetTest(query->GetText(3));
    row->SetTribeType(query->GetText(4));
    return row;
}

// Linux XP2 RVA 0x21eacc0
void ResolveReferences_BarbarianTribe_MapConditionSetTribeTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BarbarianTribe_MapConditionSetCollection & rows, const GameCore::Definition::BarbarianTribeCollection & targets) {
    BarbarianTribe_MapConditionSetTribeTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BarbarianTribe_MapConditionSet.parts/BarbarianTribe_MapConditionSet.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eab00
void BarbarianTribe_MapConditionSet::SetMapConditionSetType(const char * mapConditionSetType) {
    if (mapConditionSetType) {
        m_MapConditionSetType = mapConditionSetType;
        m_MapConditionSetTypeHash = GameCore::Utilities::MakeHash(mapConditionSetType);
    } else {
        m_MapConditionSetType.Empty();
        m_MapConditionSetTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21eab40
void BarbarianTribe_MapConditionSet::SetTest(const char * test) {
    if (test) {
        m_Test = test;
        m_TestHash = GameCore::Utilities::MakeHash(test);
    } else {
        m_Test.Empty();
        m_TestHash = 0;
    }
}

// Linux XP2 RVA 0x21eab80
void BarbarianTribe_MapConditionSet::SetTribeType(const char * tribeType) {
    if (tribeType) {
        m_TribeType = tribeType;
        m_TribeTypeHash = GameCore::Utilities::MakeHash(tribeType);
    } else {
        m_TribeType.Empty();
        m_TribeTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21eaca0
const char * BarbarianTribe_MapConditionSetCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BarbarianTribe_MapConditionSets";
}

// Linux XP2 RVA 0x21eacb0
const char * BarbarianTribe_MapConditionSetCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, MapConditionSetType, Priority, Test, TribeType FROM BarbarianTribe_MapConditionSets "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
