#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbility.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbilityModifier.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class UnitAbilityUnitAbilityModifierCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitAbilityUnitAbilityModifierCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier> > {
public:
    // XP2 declaration 0x2324990
    static const char * GetPropertySql();
    // XP2 declaration 0x2324a30
    static void AssignProperty(GameCore::Definition::UnitAbility * unitAbility, GameCore::Definition::UnitAbilityModifierReferenceCollection && unitAbilityModifierCollection);
};

inline const char * UnitAbilityUnitAbilityModifierCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitAbilityModifiers as T1 "
           "inner join UnitAbilities as T2 on T2.UnitAbilityType = T1.UnitAbilityType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void UnitAbilityUnitAbilityModifierCollectionPropertyBuilder::AssignProperty(UnitAbility * unitAbility, UnitAbilityModifierReferenceCollection && unitAbilityModifierCollection) {
    unitAbility->SetUnitAbilityModifierCollection(std::move(unitAbilityModifierCollection));
}

// Linux XP2 RVA 0x221c1a0
void UnitAbility::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x221c200
void UnitAbility::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Clear();
}

// Linux XP2 RVA 0x221c2a0
GameCore::Definition::UnitAbility * UnitAbilityCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2275210
    auto* row = new UnitAbility();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(1));
    }
    row->SetIsInactive(query->GetBool(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetName(nullptr);
    } else {
        row->SetName(query->GetText(3));
    }
    row->SetIsPermanent(query->GetBool(4));
    row->SetIsShowFloatTextWhenEarned(query->GetBool(5));
    row->SetUnitAbilityType(query->GetText(6));
    return row;
}

// Linux XP2 RVA 0x2211fb0
void ResolveReferences_UnitAbilityUnitAbilityModifierCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitAbilityCollection & rows, const GameCore::Definition::UnitAbilityModifierCollection & targets) {
    UnitAbilityUnitAbilityModifierCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbility.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c260
void UnitAbility::SetUnitAbilityType(const char * unitAbilityType) {
    if (unitAbilityType) {
        m_UnitAbilityType = unitAbilityType;
        m_UnitAbilityTypeHash = GameCore::Utilities::MakeHash(unitAbilityType);
    } else {
        m_UnitAbilityType.Empty();
        m_UnitAbilityTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221c400
const char * UnitAbilityCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitAbilities";
}

// Linux XP2 RVA 0x221c410
const char * UnitAbilityCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, Inactive, Name, Permanent, ShowFloatTextWhenEarned, UnitAbilityType FROM "
           "UnitAbilities ORDER BY rowid";
}

} // namespace GameCore::Definition
