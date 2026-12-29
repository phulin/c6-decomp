#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.parts/NamedVolcano.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.parts/NamedVolcano.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class NamedVolcanoVolcanoCivilizationsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedVolcanoVolcanoCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> > {
public:
    // XP2 declaration 0x229a550
    static const char * GetPropertySql();
    // XP2 declaration 0x229a590
    static void AssignProperty(GameCore::Definition::NamedVolcano * namedVolcano, GameCore::Definition::CivilizationReferenceCollection && volcanoCivilizations);
};

inline const char * NamedVolcanoVolcanoCivilizationsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join NamedVolcanoCivilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "inner join NamedVolcanoes as T3 on T3.NamedVolcanoType = T2.NamedVolcanoType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void NamedVolcanoVolcanoCivilizationsPropertyBuilder::AssignProperty(NamedVolcano * namedVolcano, CivilizationReferenceCollection && volcanoCivilizations) {
    namedVolcano->SetVolcanoCivilizations(std::move(volcanoCivilizations));
}

// Linux XP2 RVA 0x2204580
GameCore::Definition::NamedVolcano * NamedVolcanoCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2240c90
    auto* row = new NamedVolcano();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetNamedVolcanoType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2204650
void ResolveReferences_NamedVolcanoVolcanoCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedVolcanoCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedVolcanoVolcanoCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2204520
void NamedVolcano::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x2204540
void NamedVolcano::SetNamedVolcanoType(const char * namedVolcanoType) {
    if (namedVolcanoType) {
        m_NamedVolcanoType = namedVolcanoType;
        m_NamedVolcanoTypeHash = GameCore::Utilities::MakeHash(namedVolcanoType);
    } else {
        m_NamedVolcanoType.Empty();
        m_NamedVolcanoTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2204630
const char * NamedVolcanoCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedVolcanoes";
}

// Linux XP2 RVA 0x2204640
const char * NamedVolcanoCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedVolcanoType FROM NamedVolcanoes ORDER BY rowid";
}

} // namespace GameCore::Definition
