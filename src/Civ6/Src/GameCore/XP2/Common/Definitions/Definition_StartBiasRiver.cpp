#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasRiver.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/StartBiasRiver.cpp.h"
#include "au/GameCore/Definition/StartBiasRiverCivilizationReferencePropertyBuilder.cpp.h"
#include "au/GameCore/Definition/StartBiasRiverCollectionBuilder.cpp.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class StartBiasRiverCivilizationReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasRiverCivilizationReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321030
    static const char * GetPropertySql();
    // XP2 declaration 0x2321040
    static void AssignProperty(GameCore::Definition::StartBiasRiver * startBiasRiver, const GameCore::Definition::Civilization * civilizationReference);
};

inline const char * StartBiasRiverCivilizationReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join StartBiasRivers as T2 on T2.CivilizationType = T1.CivilizationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void StartBiasRiverCivilizationReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasRiver * row, const GameCore::Definition::Civilization * value) {
    row->SetCivilizationReference(value);
}

// Linux XP2 RVA 0x231e4e0
const char * StartBiasRiver::GetTypeName() const {
    return m_CivilizationType.c_str();
}

// Linux XP2 RVA 0x2217ec0
GameCore::Definition::StartBiasRiver * StartBiasRiverCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226ea10
    auto* row = new StartBiasRiver();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetTier(query->GetInt(2));
    return row;
}

// Linux XP2 RVA 0x2211b00
void ResolveReferences_StartBiasRiverCivilizationReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasRiverCollection & rows, const GameCore::Definition::CivilizationCollection & targets) {
    StartBiasRiverCivilizationReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
