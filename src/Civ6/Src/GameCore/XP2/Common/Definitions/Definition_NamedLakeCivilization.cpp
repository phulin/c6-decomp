#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedLakeCivilization.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedLake.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class NamedLakeCivilizationNamedLakeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedLakeCivilizationNamedLakeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a060
    static const char * GetPropertySql();
    // XP2 declaration 0x229a0f0
    static void AssignProperty(GameCore::Definition::NamedLakeCivilization * namedLakeCivilization, const GameCore::Definition::NamedLake * namedLakeReference);
};

inline const char * NamedLakeCivilizationNamedLakeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from NamedLakes as T1 "
           "inner join NamedLakeCivilizations as T2 on T2.NamedLakeType = T1.NamedLakeType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void NamedLakeCivilizationNamedLakeReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedLakeCivilization * row, const GameCore::Definition::NamedLake * value) {
    row->SetNamedLakeReference(value);
}

// Linux XP2 RVA 0x2203b10
GameCore::Definition::NamedLakeCivilization * NamedLakeCivilizationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223fea0
    auto* row = new NamedLakeCivilization();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetNamedLakeType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2203bd0
void ResolveReferences_NamedLakeCivilizationNamedLakeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedLakeCivilizationCollection & rows, const GameCore::Definition::NamedLakeCollection & targets) {
    NamedLakeCivilizationNamedLakeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203ad0
void NamedLakeCivilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}

// Linux XP2 RVA 0x2203af0
void NamedLakeCivilization::SetNamedLakeType(const char * namedLakeType) {
    if (namedLakeType) {
        m_NamedLakeType = namedLakeType;
    } else {
        m_NamedLakeType.Empty();
    }
}

// Linux XP2 RVA 0x2203bb0
const char * NamedLakeCivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedLakeCivilizations";
}

// Linux XP2 RVA 0x2203bc0
const char * NamedLakeCivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, NamedLakeType FROM NamedLakeCivilizations ORDER BY rowid";
}

} // namespace GameCore::Definition
