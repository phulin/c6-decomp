#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class UnitAiInfoUnitAiTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitAiInfoUnitAiTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324d20
    static const char * GetPropertySql();
    // XP2 declaration 0x2324d80
    static void AssignProperty(GameCore::Definition::UnitAiInfo * unitAiInfo, const GameCore::Definition::UnitAiType * unitAiTypeReference);
};

inline const char * UnitAiInfoUnitAiTypeReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitAiTypes as T1 "
           "inner join UnitAiInfos as T2 on T2.AiType = T1.AiType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitAiInfoUnitAiTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitAiInfo * row, const GameCore::Definition::UnitAiType * value) {
    row->SetUnitAiTypeReference(value);
}

// Linux XP2 RVA 0x221c580
GameCore::Definition::UnitAiInfo * UnitAiInfoCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2275480
    auto* row = new UnitAiInfo();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAiType(query->GetText(1));
    row->SetUnitType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2211fc0
void ResolveReferences_UnitAiInfoUnitAiTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitAiInfoCollection & rows, const GameCore::Definition::UnitAiTypeCollection & targets) {
    UnitAiInfoUnitAiTypeReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c520
void UnitAiInfo::SetAiType(const char * aiType) {
    if (aiType) {
        m_AiType = aiType;
        m_AiTypeHash = GameCore::Utilities::MakeHash(aiType);
    } else {
        m_AiType.Empty();
        m_AiTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221c560
void UnitAiInfo::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
    } else {
        m_UnitType.Empty();
    }
}

// Linux XP2 RVA 0x221c620
const char * UnitAiInfoCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitAiInfos";
}

// Linux XP2 RVA 0x221c630
const char * UnitAiInfoCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AiType, UnitType FROM UnitAiInfos ORDER BY rowid";
}

} // namespace GameCore::Definition
