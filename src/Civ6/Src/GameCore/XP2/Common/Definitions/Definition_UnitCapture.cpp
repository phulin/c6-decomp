#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCapture.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "au/GameCore/Definition/UnitCapture.cpp.h"
#include "au/GameCore/Definition/UnitCaptureBecomeUnitReferencePropertyBuilder.cpp.h"
#include "au/GameCore/Definition/UnitCaptureCollectionBuilder.cpp.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class UnitCaptureBecomeUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitCaptureBecomeUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324db0
    static const char * GetPropertySql();
    // XP2 declaration 0x2324dc0
    static void AssignProperty(GameCore::Definition::UnitCapture * unitCapture, const GameCore::Definition::Unit * becomeUnitReference);
};

inline const char * UnitCaptureBecomeUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join UnitCaptures as T2 on T2.BecomesUnitType = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitCaptureBecomeUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitCapture * row, const GameCore::Definition::Unit * value) {
    row->SetBecomeUnitReference(value);
}

// Linux XP2 RVA 0x221c830
GameCore::Definition::UnitCapture * UnitCaptureCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2275680
    auto* row = new UnitCapture();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBecomesUnitType(query->GetText(1));
    row->SetCapturedUnitType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2211fd0
void ResolveReferences_UnitCaptureBecomeUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCaptureCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    UnitCaptureBecomeUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
