#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedOcean.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/NamedOcean.cpp.h"
#include "au/GameCore/Definition/NamedOceanCollectionBuilder.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "au/GameCore/Definition/NamedOceanOceanCivilizationsPropertyBuilder.cpp.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class NamedOceanOceanCivilizationsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedOceanOceanCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> > {
public:
    // XP2 declaration 0x229a220
    static const char * GetPropertySql();
    // XP2 declaration 0x229a260
    static void AssignProperty(GameCore::Definition::NamedOcean * namedOcean, GameCore::Definition::CivilizationReferenceCollection && oceanCivilizations);
};

inline const char * NamedOceanOceanCivilizationsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join NamedOceanCivilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "inner join NamedOceans as T3 on T3.NamedOceanType = T2.NamedOceanType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void NamedOceanOceanCivilizationsPropertyBuilder::AssignProperty(NamedOcean * namedOcean, CivilizationReferenceCollection && oceanCivilizations) {
    namedOcean->SetOceanCivilizations(std::move(oceanCivilizations));
}

// Linux XP2 RVA 0x231d210
const char * NamedOcean::GetTypeName() const {
    return m_NamedOceanType.c_str();
}

// Linux XP2 RVA 0x2203e90
GameCore::Definition::NamedOcean * NamedOceanCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2240330
    auto* row = new NamedOcean();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetNamedOceanType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2203f60
void ResolveReferences_NamedOceanOceanCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedOceanCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedOceanOceanCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
