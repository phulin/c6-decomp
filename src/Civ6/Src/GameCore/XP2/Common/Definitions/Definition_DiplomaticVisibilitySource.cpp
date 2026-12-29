#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.parts/DiplomaticVisibilitySource.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/DiplomaticVisibilitySource.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f4020
void DiplomaticVisibilitySource::SetGreatPersonIndividualType(const char * greatPersonIndividualType) {
    if (greatPersonIndividualType) m_GreatPersonIndividualType = greatPersonIndividualType;
    else m_GreatPersonIndividualType.Clear();
}

// Linux XP2 RVA 0x21f4080
void DiplomaticVisibilitySource::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x21f40e0
void DiplomaticVisibilitySource::SetTraitType(const char * traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.Clear();
}

// Linux XP2 RVA 0x231b9a0
const char * DiplomaticVisibilitySource::GetTypeName() const { return m_VisibilitySourceType.c_str(); }

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/DiplomaticVisibilitySourceCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f4180
GameCore::Definition::DiplomaticVisibilitySource * DiplomaticVisibilitySourceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222db90
    auto* row = new DiplomaticVisibilitySource();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetActionDescription(query->GetText(1));
    row->SetIsAlly(query->GetBool(2));
    row->SetIsDelegate(query->GetBool(3));
    row->SetDescription(query->GetText(4));
    row->SetIsFromCitizen(query->GetBool(5));
    row->SetGossipString(query->GetText(6));
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGreatPersonIndividualType(nullptr);
    } else {
        row->SetGreatPersonIndividualType(query->GetText(7));
    }
    row->SetLevelRequired(query->GetInt(8));
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(9));
    }
    row->SetIsSpy(query->GetBool(10));
    row->SetIsTrader(query->GetBool(11));
    if (query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTraitType(nullptr);
    } else {
        row->SetTraitType(query->GetText(12));
    }
    row->SetVisibilitySourceType(query->GetText(13));
    return row;
}

} // namespace GameCore::Definition
