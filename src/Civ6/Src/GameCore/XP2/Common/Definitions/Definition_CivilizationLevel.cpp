#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.parts/CivilizationLevel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStartState.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class CivilizationLevelDiplomaticStartCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationLevelDiplomaticStartCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState> > {
public:
    // XP2 declaration 0x228afb0
    static const char * GetPropertySql();
    // XP2 declaration 0x228b070
    static void AssignProperty(GameCore::Definition::CivilizationLevel * civilizationLevel, GameCore::Definition::DiplomaticStartStateReferenceCollection && diplomaticStartCollection);
};

inline const char * CivilizationLevelDiplomaticStartCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticStartStates as T1 "
           "inner join CivilizationLevels as T2 on T2.CivilizationLevelType = T1.PlayerCivLevel "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void CivilizationLevelDiplomaticStartCollectionPropertyBuilder::AssignProperty(CivilizationLevel * civilizationLevel, DiplomaticStartStateReferenceCollection && diplomaticStartCollection) {
    civilizationLevel->SetDiplomaticStartCollection(std::move(diplomaticStartCollection));
}

// Linux XP2 RVA 0x21eff50
GameCore::Definition::CivilizationLevel * CivilizationLevelCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222a540
    auto* row = new CivilizationLevel();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsCanAnnexTilesWithCulture(query->GetBool(1));
    row->SetIsCanAnnexTilesWithGold(query->GetBool(2));
    row->SetIsCanAnnexTilesWithReceivedInfluence(query->GetBool(3));
    row->SetIsCanBuildWonders(query->GetBool(4));
    row->SetIsCanEarnGreatPeople(query->GetBool(5));
    row->SetIsCanFoundCities(query->GetBool(6));
    row->SetIsCanGiveInfluence(query->GetBool(7));
    row->SetIsCanReceiveInfluence(query->GetBool(8));
    row->SetCivilizationLevelType(query->GetText(9));
    row->SetIsIgnoresUnitStrategicResourceRequirements(query->GetBool(10));
    row->SetStartingTilesForCity(query->GetInt(11));
    return row;
}

// Linux XP2 RVA 0x21f0120
void ResolveReferences_CivilizationLevelDiplomaticStartCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivilizationLevelCollection & rows, const GameCore::Definition::DiplomaticStartStateCollection & targets) {
    CivilizationLevelDiplomaticStartCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21eff10
void CivilizationLevel::SetCivilizationLevelType(const char * civilizationLevelType) {
    if (civilizationLevelType) {
        m_CivilizationLevelType = civilizationLevelType;
        m_CivilizationLevelTypeHash = GameCore::Utilities::MakeHash(civilizationLevelType);
    } else {
        m_CivilizationLevelType.Empty();
        m_CivilizationLevelTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f0100
const char * CivilizationLevelCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CivilizationLevels";
}

// Linux XP2 RVA 0x21f0110
const char * CivilizationLevelCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CanAnnexTilesWithCulture, CanAnnexTilesWithGold, CanAnnexTilesWithReceivedInfluence, "
           "CanBuildWonders, CanEarnGreatPeople, CanFoundCities, CanGiveInfluence, CanReceiveInfluence, "
           "CivilizationLevelType, IgnoresUnitStrategicResourceRequirements, StartingTilesForCity FROM "
           "CivilizationLevels ORDER BY rowid";
}

} // namespace GameCore::Definition
