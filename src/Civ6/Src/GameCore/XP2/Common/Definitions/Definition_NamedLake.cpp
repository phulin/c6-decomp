#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedLake.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class NamedLakeLakeCivilizationsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedLakeLakeCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> > {
public:
    // XP2 declaration 0x229a000
    static const char * GetPropertySql();
    // XP2 declaration 0x229a040
    static void AssignProperty(GameCore::Definition::NamedLake * namedLake, GameCore::Definition::CivilizationReferenceCollection && lakeCivilizations);
};

inline const char * NamedLakeLakeCivilizationsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join NamedLakeCivilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "inner join NamedLakes as T3 on T3.NamedLakeType = T2.NamedLakeType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void NamedLakeLakeCivilizationsPropertyBuilder::AssignProperty(NamedLake * namedLake, CivilizationReferenceCollection && lakeCivilizations) {
    namedLake->SetLakeCivilizations(std::move(lakeCivilizations));
}

// Linux XP2 RVA 0x231d170
const char * NamedLake::GetTypeName() const {
    return m_NamedLakeType.c_str();
}

// Linux XP2 RVA 0x22039f0
GameCore::Definition::NamedLake * NamedLakeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223fcf0
    auto* row = new NamedLake();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetNamedLakeType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2203ac0
void ResolveReferences_NamedLakeLakeCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedLakeCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedLakeLakeCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203990
void NamedLake::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x22039b0
void NamedLake::SetNamedLakeType(const char * namedLakeType) {
    if (namedLakeType) {
        m_NamedLakeType = namedLakeType;
        m_NamedLakeTypeHash = GameCore::Utilities::MakeHash(namedLakeType);
    } else {
        m_NamedLakeType.Empty();
        m_NamedLakeTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2203aa0
const char * NamedLakeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedLakes";
}

// Linux XP2 RVA 0x2203ab0
const char * NamedLakeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedLakeType FROM NamedLakes ORDER BY rowid";
}

} // namespace GameCore::Definition
