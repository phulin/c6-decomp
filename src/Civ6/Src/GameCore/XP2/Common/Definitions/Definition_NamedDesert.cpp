#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesert.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class NamedDesertDesertCivilizationsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedDesertDesertCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> > {
public:
    // XP2 declaration 0x2299ef0
    static const char * GetPropertySql();
    // XP2 declaration 0x2299f30
    static void AssignProperty(GameCore::Definition::NamedDesert * namedDesert, GameCore::Definition::CivilizationReferenceCollection && desertCivilizations);
};

inline const char * NamedDesertDesertCivilizationsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join NamedDesertCivilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "inner join NamedDeserts as T3 on T3.NamedDesertType = T2.NamedDesertType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void NamedDesertDesertCivilizationsPropertyBuilder::AssignProperty(NamedDesert * namedDesert, CivilizationReferenceCollection && desertCivilizations) {
    namedDesert->SetDesertCivilizations(std::move(desertCivilizations));
}

// Linux XP2 RVA 0x22037a0
GameCore::Definition::NamedDesert * NamedDesertCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223f9d0
    auto* row = new NamedDesert();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetNamedDesertType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2203870
void ResolveReferences_NamedDesertDesertCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedDesertCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedDesertDesertCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203740
void NamedDesert::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x2203760
void NamedDesert::SetNamedDesertType(const char * namedDesertType) {
    if (namedDesertType) {
        m_NamedDesertType = namedDesertType;
        m_NamedDesertTypeHash = GameCore::Utilities::MakeHash(namedDesertType);
    } else {
        m_NamedDesertType.Empty();
        m_NamedDesertTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2203850
const char * NamedDesertCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedDeserts";
}

// Linux XP2 RVA 0x2203860
const char * NamedDesertCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedDesertType FROM NamedDeserts ORDER BY rowid";
}

} // namespace GameCore::Definition
