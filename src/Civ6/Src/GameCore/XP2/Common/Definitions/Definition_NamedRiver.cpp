#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.parts/NamedRiver.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.parts/NamedRiver.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class NamedRiverRiverCivilizationsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedRiverRiverCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> > {
public:
    // XP2 declaration 0x229a330
    static const char * GetPropertySql();
    // XP2 declaration 0x229a370
    static void AssignProperty(GameCore::Definition::NamedRiver * namedRiver, GameCore::Definition::CivilizationReferenceCollection && riverCivilizations);
};

inline const char * NamedRiverRiverCivilizationsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join NamedRiverCivilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "inner join NamedRivers as T3 on T3.NamedRiverType = T2.NamedRiverType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void NamedRiverRiverCivilizationsPropertyBuilder::AssignProperty(NamedRiver * namedRiver, CivilizationReferenceCollection && riverCivilizations) {
    namedRiver->SetRiverCivilizations(std::move(riverCivilizations));
}

// Linux XP2 RVA 0x22040e0
GameCore::Definition::NamedRiver * NamedRiverCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2240650
    auto* row = new NamedRiver();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetNamedRiverType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x22041b0
void ResolveReferences_NamedRiverRiverCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedRiverCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedRiverRiverCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2204080
void NamedRiver::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x22040a0
void NamedRiver::SetNamedRiverType(const char * namedRiverType) {
    if (namedRiverType) {
        m_NamedRiverType = namedRiverType;
        m_NamedRiverTypeHash = GameCore::Utilities::MakeHash(namedRiverType);
    } else {
        m_NamedRiverType.Empty();
        m_NamedRiverTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2204190
const char * NamedRiverCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedRivers";
}

// Linux XP2 RVA 0x22041a0
const char * NamedRiverCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedRiverType FROM NamedRivers ORDER BY rowid";
}

} // namespace GameCore::Definition
