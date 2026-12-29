#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedOceanCivilization.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedOcean.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class NamedOceanCivilizationNamedOceanReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedOceanCivilizationNamedOceanReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a280
    static const char * GetPropertySql();
    // XP2 declaration 0x229a310
    static void AssignProperty(GameCore::Definition::NamedOceanCivilization * namedOceanCivilization, const GameCore::Definition::NamedOcean * namedOceanReference);
};

inline const char * NamedOceanCivilizationNamedOceanReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from NamedOceans as T1 "
           "inner join NamedOceanCivilizations as T2 on T2.NamedOceanType = T1.NamedOceanType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void NamedOceanCivilizationNamedOceanReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedOceanCivilization * row, const GameCore::Definition::NamedOcean * value) {
    row->SetNamedOceanReference(value);
}

// Linux XP2 RVA 0x2203fb0
GameCore::Definition::NamedOceanCivilization * NamedOceanCivilizationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22404e0
    auto* row = new NamedOceanCivilization();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetNamedOceanType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2204070
void ResolveReferences_NamedOceanCivilizationNamedOceanReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedOceanCivilizationCollection & rows, const GameCore::Definition::NamedOceanCollection & targets) {
    NamedOceanCivilizationNamedOceanReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203f70
void NamedOceanCivilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}

// Linux XP2 RVA 0x2203f90
void NamedOceanCivilization::SetNamedOceanType(const char * namedOceanType) {
    if (namedOceanType) {
        m_NamedOceanType = namedOceanType;
    } else {
        m_NamedOceanType.Empty();
    }
}

// Linux XP2 RVA 0x2204050
const char * NamedOceanCivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedOceanCivilizations";
}

// Linux XP2 RVA 0x2204060
const char * NamedOceanCivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, NamedOceanType FROM NamedOceanCivilizations ORDER BY rowid";
}

} // namespace GameCore::Definition
