#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSeaCivilization.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSea.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class NamedSeaCivilizationNamedSeaReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedSeaCivilizationNamedSeaReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a4a0
    static const char * GetPropertySql();
    // XP2 declaration 0x229a530
    static void AssignProperty(GameCore::Definition::NamedSeaCivilization * namedSeaCivilization, const GameCore::Definition::NamedSea * namedSeaReference);
};

inline const char * NamedSeaCivilizationNamedSeaReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from NamedSeas as T1 "
           "inner join NamedSeaCivilizations as T2 on T2.NamedSeaType = T1.NamedSeaType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void NamedSeaCivilizationNamedSeaReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedSeaCivilization * row, const GameCore::Definition::NamedSea * value) {
    row->SetNamedSeaReference(value);
}

// Linux XP2 RVA 0x2204450
GameCore::Definition::NamedSeaCivilization * NamedSeaCivilizationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2240b20
    auto* row = new NamedSeaCivilization();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetNamedSeaType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2204510
void ResolveReferences_NamedSeaCivilizationNamedSeaReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedSeaCivilizationCollection & rows, const GameCore::Definition::NamedSeaCollection & targets) {
    NamedSeaCivilizationNamedSeaReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2204410
void NamedSeaCivilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}

// Linux XP2 RVA 0x2204430
void NamedSeaCivilization::SetNamedSeaType(const char * namedSeaType) {
    if (namedSeaType) {
        m_NamedSeaType = namedSeaType;
    } else {
        m_NamedSeaType.Empty();
    }
}

// Linux XP2 RVA 0x22044f0
const char * NamedSeaCivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedSeaCivilizations";
}

// Linux XP2 RVA 0x2204500
const char * NamedSeaCivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, NamedSeaType FROM NamedSeaCivilizations ORDER BY rowid";
}

} // namespace GameCore::Definition
