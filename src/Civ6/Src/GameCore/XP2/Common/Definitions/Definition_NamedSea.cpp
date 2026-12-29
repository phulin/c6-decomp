#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedSea.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/NamedSea.cpp.h"
#include "au/GameCore/Definition/NamedSeaCollectionBuilder.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "au/GameCore/Definition/NamedSeaSeaCivilizationsPropertyBuilder.cpp.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class NamedSeaSeaCivilizationsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedSeaSeaCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> > {
public:
    // XP2 declaration 0x229a440
    static const char * GetPropertySql();
    // XP2 declaration 0x229a480
    static void AssignProperty(GameCore::Definition::NamedSea * namedSea, GameCore::Definition::CivilizationReferenceCollection && seaCivilizations);
};

inline const char * NamedSeaSeaCivilizationsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join NamedSeaCivilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "inner join NamedSeas as T3 on T3.NamedSeaType = T2.NamedSeaType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void NamedSeaSeaCivilizationsPropertyBuilder::AssignProperty(NamedSea * namedSea, CivilizationReferenceCollection && seaCivilizations) {
    namedSea->SetSeaCivilizations(std::move(seaCivilizations));
}

// Linux XP2 RVA 0x231d2b0
const char * NamedSea::GetTypeName() const {
    return m_NamedSeaType.c_str();
}

// Linux XP2 RVA 0x2204330
GameCore::Definition::NamedSea * NamedSeaCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2240970
    auto* row = new NamedSea();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetNamedSeaType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2204400
void ResolveReferences_NamedSeaSeaCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedSeaCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    NamedSeaSeaCivilizationsPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
