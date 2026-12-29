#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/DiplomaticAction_XP2.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f3020
void DiplomaticAction_XP2::SetPromiseType(const char * promiseType) {
    if (promiseType) {
        m_PromiseType = promiseType;
        m_PromiseTypeHash = GameCore::Utilities::MakeHash(promiseType);
    } else {
        m_PromiseType.Clear();
        m_PromiseTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f30a0
void DiplomaticAction_XP2::SetRequiredPromise(const char * requiredPromise) {
    if (requiredPromise) {
        m_RequiredPromise = requiredPromise;
        m_RequiredPromiseHash = GameCore::Utilities::MakeHash(requiredPromise);
    } else {
        m_RequiredPromise.Clear();
        m_RequiredPromiseHash = 0;
    }
}

// Linux XP2 RVA 0x231b890
const char * DiplomaticAction_XP2::GetTypeName() const {
    return m_DiplomaticActionType.c_str();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/DiplomaticAction_XP2CollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f3120
GameCore::Definition::DiplomaticAction_XP2 * DiplomaticAction_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222c580
    auto* row = new DiplomaticAction_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDiplomaticActionType(query->GetText(1));
    row->SetFavorCost(query->GetInt(2));
    row->SetGrievanceCost(query->GetInt(3));
    row->SetGrievancesForRefusal(query->GetInt(4));
    row->SetGrievancesPerIncursion(query->GetInt(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPromiseType(nullptr);
    } else {
        row->SetPromiseType(query->GetText(6));
    }
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRequiredPromise(nullptr);
    } else {
        row->SetRequiredPromise(query->GetText(7));
    }
    return row;
}

} // namespace GameCore::Definition
