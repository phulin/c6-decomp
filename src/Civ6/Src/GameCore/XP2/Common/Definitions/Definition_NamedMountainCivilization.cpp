#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountainCivilization.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountain.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class NamedMountainCivilizationNamedMountainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedMountainCivilizationNamedMountainReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a170
    static const char * GetPropertySql();
    // XP2 declaration 0x229a200
    static void AssignProperty(GameCore::Definition::NamedMountainCivilization * namedMountainCivilization, const GameCore::Definition::NamedMountain * namedMountainReference);
};

inline const char * NamedMountainCivilizationNamedMountainReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from NamedMountains as T1 "
           "inner join NamedMountainCivilizations as T2 on T2.NamedMountainType = T1.NamedMountainType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void NamedMountainCivilizationNamedMountainReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedMountainCivilization * row, const GameCore::Definition::NamedMountain * value) {
    row->SetNamedMountainReference(value);
}

// Linux XP2 RVA 0x2203d60
GameCore::Definition::NamedMountainCivilization * NamedMountainCivilizationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22401c0
    auto* row = new NamedMountainCivilization();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetNamedMountainType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2203e20
void ResolveReferences_NamedMountainCivilizationNamedMountainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedMountainCivilizationCollection & rows, const GameCore::Definition::NamedMountainCollection & targets) {
    NamedMountainCivilizationNamedMountainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203d20
void NamedMountainCivilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}

// Linux XP2 RVA 0x2203d40
void NamedMountainCivilization::SetNamedMountainType(const char * namedMountainType) {
    if (namedMountainType) {
        m_NamedMountainType = namedMountainType;
    } else {
        m_NamedMountainType.Empty();
    }
}

// Linux XP2 RVA 0x2203e00
const char * NamedMountainCivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedMountainCivilizations";
}

// Linux XP2 RVA 0x2203e10
const char * NamedMountainCivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, NamedMountainType FROM NamedMountainCivilizations ORDER BY rowid";
}

} // namespace GameCore::Definition
