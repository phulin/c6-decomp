#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GoodyHutSubType.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa260
void GoodyHutSubType::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x231c230
const char * GoodyHutSubType::GetTypeName() const {
    return m_SubTypeGoodyHut.c_str();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/GoodyHutSubTypeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa340
GameCore::Definition::GoodyHutSubType * GoodyHutSubTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2235a70
    auto* row = new GoodyHutSubType();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(1));
    }
    row->SetIsExperience(query->GetBool(2));
    row->SetGoodyHut(query->GetText(3));
    row->SetHeal(query->GetInt(4));
    row->SetIsMinOneCity(query->GetBool(5));
    row->SetModifierID(query->GetText(6));
    row->SetIsRelic(query->GetBool(7));
    row->SetIsRequiresUnit(query->GetBool(8));
    row->SetSubTypeGoodyHut(query->GetText(9));
    row->SetIsTrader(query->GetBool(10));
    row->SetTurn(query->GetInt(11));
    row->SetIsUpgradeUnit(query->GetBool(12));
    row->SetWeight(query->GetInt(13));
    return row;
}

} // namespace GameCore::Definition
