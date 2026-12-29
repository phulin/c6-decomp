#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyBuff.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/EmergencyBuff.cpp.h"
#include "au/GameCore/Definition/EmergencyBuffEmergencyRefPropertyBuilder.cpp.h"
#include "au/GameCore/Definition/EmergencyBuffCollectionBuilder.cpp.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class EmergencyBuffEmergencyRefPropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::EmergencyBuffEmergencyRefPropertyBuilder> {
public:
    // XP2 declaration 0x2290bf0
    static const char * GetPropertySql();
    // XP2 declaration 0x2290c20
    static void AssignProperty(GameCore::Definition::EmergencyBuff * emergencyBuff, const GameCore::Definition::EmergencyAlliance * emergencyRef);
};

inline const char * EmergencyBuffEmergencyRefPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyAlliances as T1 "
           "inner join EmergencyBuffs as T2 on T2.EmergencyType = T1.EmergencyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void EmergencyBuffEmergencyRefPropertyBuilder::AssignProperty(GameCore::Definition::EmergencyBuff * row, const GameCore::Definition::EmergencyAlliance * value) {
    row->SetEmergencyRef(value);
}

// Linux XP2 RVA 0x21f65b0
void EmergencyBuff::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21f6690
GameCore::Definition::EmergencyBuff * EmergencyBuffCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2231980
    auto* row = new EmergencyBuff();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(1));
    }
    row->SetEmergencyType(query->GetText(2));
    row->SetModifierID(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21f6790
void ResolveReferences_EmergencyBuffEmergencyRef(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyBuffCollection & rows, const GameCore::Definition::EmergencyAllianceCollection & targets) {
    EmergencyBuffEmergencyRefPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
