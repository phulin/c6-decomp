#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesertCivilization.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesert.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class NamedDesertCivilizationNamedDesertReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedDesertCivilizationNamedDesertReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299f50
    static const char * GetPropertySql();
    // XP2 declaration 0x2299fe0
    static void AssignProperty(GameCore::Definition::NamedDesertCivilization * namedDesertCivilization, const GameCore::Definition::NamedDesert * namedDesertReference);
};

inline const char * NamedDesertCivilizationNamedDesertReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from NamedDeserts as T1 "
           "inner join NamedDesertCivilizations as T2 on T2.NamedDesertType = T1.NamedDesertType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void NamedDesertCivilizationNamedDesertReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedDesertCivilization * row, const GameCore::Definition::NamedDesert * value) {
    row->SetNamedDesertReference(value);
}

// Linux XP2 RVA 0x22038c0
GameCore::Definition::NamedDesertCivilization * NamedDesertCivilizationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223fb80
    auto* row = new NamedDesertCivilization();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetNamedDesertType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2203980
void ResolveReferences_NamedDesertCivilizationNamedDesertReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedDesertCivilizationCollection & rows, const GameCore::Definition::NamedDesertCollection & targets) {
    NamedDesertCivilizationNamedDesertReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203880
void NamedDesertCivilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}

// Linux XP2 RVA 0x22038a0
void NamedDesertCivilization::SetNamedDesertType(const char * namedDesertType) {
    if (namedDesertType) {
        m_NamedDesertType = namedDesertType;
    } else {
        m_NamedDesertType.Empty();
    }
}

// Linux XP2 RVA 0x2203960
const char * NamedDesertCivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedDesertCivilizations";
}

// Linux XP2 RVA 0x2203970
const char * NamedDesertCivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, NamedDesertType FROM NamedDesertCivilizations ORDER BY rowid";
}

} // namespace GameCore::Definition
