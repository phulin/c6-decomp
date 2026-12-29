#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiverCivilization.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.parts/NamedRiver.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiverCivilization.parts/NamedRiverCivilization.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class NamedRiverCivilizationNamedRiverReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedRiverCivilizationNamedRiverReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a390
    static const char * GetPropertySql();
    // XP2 declaration 0x229a420
    static void AssignProperty(GameCore::Definition::NamedRiverCivilization * namedRiverCivilization, const GameCore::Definition::NamedRiver * namedRiverReference);
};

inline const char * NamedRiverCivilizationNamedRiverReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from NamedRivers as T1 "
           "inner join NamedRiverCivilizations as T2 on T2.NamedRiverType = T1.NamedRiverType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void NamedRiverCivilizationNamedRiverReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedRiverCivilization * row, const GameCore::Definition::NamedRiver * value) {
    row->SetNamedRiverReference(value);
}

// Linux XP2 RVA 0x2204200
GameCore::Definition::NamedRiverCivilization * NamedRiverCivilizationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2240800
    auto* row = new NamedRiverCivilization();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetNamedRiverType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x22042c0
void ResolveReferences_NamedRiverCivilizationNamedRiverReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedRiverCivilizationCollection & rows, const GameCore::Definition::NamedRiverCollection & targets) {
    NamedRiverCivilizationNamedRiverReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22041c0
void NamedRiverCivilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}

// Linux XP2 RVA 0x22041e0
void NamedRiverCivilization::SetNamedRiverType(const char * namedRiverType) {
    if (namedRiverType) {
        m_NamedRiverType = namedRiverType;
    } else {
        m_NamedRiverType.Empty();
    }
}

// Linux XP2 RVA 0x22042a0
const char * NamedRiverCivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedRiverCivilizations";
}

// Linux XP2 RVA 0x22042b0
const char * NamedRiverCivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, NamedRiverType FROM NamedRiverCivilizations ORDER BY rowid";
}

} // namespace GameCore::Definition
