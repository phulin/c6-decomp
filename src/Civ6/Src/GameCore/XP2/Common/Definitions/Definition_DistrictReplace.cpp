#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/DistrictReplace.cpp.h"
#include "au/GameCore/Definition/DistrictReplaceBaseDistrictReferencePropertyBuilder.cpp.h"
#include "au/GameCore/Definition/DistrictReplaceCollectionBuilder.cpp.h"
#include "au/GameCore/Definition/DistrictReplaceReplacementDistrictReferencePropertyBuilder.cpp.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class DistrictReplaceBaseDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictReplaceBaseDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228f990
    static const char * GetPropertySql();
    // XP2 declaration 0x228f9c0
    static void AssignProperty(GameCore::Definition::DistrictReplace * districtReplace, const GameCore::Definition::District * baseDistrictReference);
};

inline const char * DistrictReplaceBaseDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join DistrictReplaces as T2 on T2.ReplacesDistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DistrictReplaceBaseDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::DistrictReplace * row, const GameCore::Definition::District * value) {
    row->SetBaseDistrictReference(value);
}

class DistrictReplaceReplacementDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DistrictReplaceReplacementDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228f9e0
    static const char * GetPropertySql();
    // XP2 declaration 0x228f9f0
    static void AssignProperty(GameCore::Definition::DistrictReplace * districtReplace, const GameCore::Definition::District * replacementDistrictReference);
};

inline const char * DistrictReplaceReplacementDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join DistrictReplaces as T2 on T2.CivUniqueDistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void DistrictReplaceReplacementDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::DistrictReplace * row, const GameCore::Definition::District * value) {
    row->SetReplacementDistrictReference(value);
}

// Linux XP2 RVA 0x231bb70
const char * DistrictReplace::GetTypeName() const {
    return m_CivUniqueDistrictType.c_str();
}

// Linux XP2 RVA 0x21f5380
GameCore::Definition::DistrictReplace * DistrictReplaceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222ffb0
    auto* row = new DistrictReplace();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivUniqueDistrictType(query->GetText(1));
    row->SetReplacesDistrictType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21f5440
void ResolveReferences_DistrictReplaceBaseDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictReplaceCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    DistrictReplaceBaseDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5450
void ResolveReferences_DistrictReplaceReplacementDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DistrictReplaceCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    DistrictReplaceReplacementDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
