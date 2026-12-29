#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountain.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class NamedMountainMountainCivilizationsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedMountainMountainCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> > {
public:
    // XP2 declaration 0x229a110
    static const char * GetPropertySql();
    // XP2 declaration 0x229a150
    static void AssignProperty(GameCore::Definition::NamedMountain * namedMountain, GameCore::Definition::CivilizationReferenceCollection && mountainCivilizations);
};

inline const char * NamedMountainMountainCivilizationsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join NamedMountainCivilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "inner join NamedMountains as T3 on T3.NamedMountainType = T2.NamedMountainType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void NamedMountainMountainCivilizationsPropertyBuilder::AssignProperty(NamedMountain * namedMountain, CivilizationReferenceCollection && mountainCivilizations) {
    namedMountain->SetMountainCivilizations(std::move(mountainCivilizations));
}

// Linux XP2 RVA 0x2203c40
GameCore::Definition::NamedMountain * NamedMountainCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2240010
    auto* row = new NamedMountain();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetNamedMountainType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2203d10
void ResolveReferences_NamedMountainMountainCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedMountainCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedMountainMountainCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203be0
void NamedMountain::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x2203c00
void NamedMountain::SetNamedMountainType(const char * namedMountainType) {
    if (namedMountainType) {
        m_NamedMountainType = namedMountainType;
        m_NamedMountainTypeHash = GameCore::Utilities::MakeHash(namedMountainType);
    } else {
        m_NamedMountainType.Empty();
        m_NamedMountainTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2203cf0
const char * NamedMountainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from NamedMountains";
}

// Linux XP2 RVA 0x2203d00
const char * NamedMountainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, NamedMountainType FROM NamedMountains ORDER BY rowid";
}

} // namespace GameCore::Definition
