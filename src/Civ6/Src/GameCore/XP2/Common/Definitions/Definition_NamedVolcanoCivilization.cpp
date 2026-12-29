#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcanoCivilization.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcanoCivilization.parts/NamedVolcanoCivilization.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a5b0
    static const char * GetPropertySql();
    // XP2 declaration 0x229a640
    static void AssignProperty(GameCore::Definition::NamedVolcanoCivilization * namedVolcanoCivilization, const GameCore::Definition::NamedVolcano * namedVolcanoReference);
};

inline const char * NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from NamedVolcanoes as T1 "
           "inner join NamedVolcanoCivilizations as T2 on T2.NamedVolcanoType = T1.NamedVolcanoType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder::AssignProperty(GameCore::Definition::NamedVolcanoCivilization * row, const GameCore::Definition::NamedVolcano * value) {
    row->SetNamedVolcanoReference(value);
}

// Linux XP2 RVA 0x22046a0
GameCore::Definition::NamedVolcanoCivilization * NamedVolcanoCivilizationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2240e40
    auto* row = new NamedVolcanoCivilization();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetNamedVolcanoType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2204760
void ResolveReferences_NamedVolcanoCivilizationNamedVolcanoReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedVolcanoCivilizationCollection & rows, const GameCore::Definition::NamedVolcanoCollection & targets) {
    NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2204660
void NamedVolcanoCivilization::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
    } else {
        m_CivilizationType.Empty();
    }
}

// Linux XP2 RVA 0x2204680
void NamedVolcanoCivilization::SetNamedVolcanoType(const char * namedVolcanoType) {
    if (namedVolcanoType) {
        m_NamedVolcanoType = namedVolcanoType;
    } else {
        m_NamedVolcanoType.Empty();
    }
}

// Linux XP2 RVA 0x2204740
const char * NamedVolcanoCivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedVolcanoCivilizations";
}

// Linux XP2 RVA 0x2204750
const char * NamedVolcanoCivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, NamedVolcanoType FROM NamedVolcanoCivilizations ORDER BY rowid";
}

} // namespace GameCore::Definition
