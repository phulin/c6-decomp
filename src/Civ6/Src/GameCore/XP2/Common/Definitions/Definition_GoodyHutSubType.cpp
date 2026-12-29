#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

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

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType.parts/GoodyHutSubType.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa2c0
void GoodyHutSubType::SetGoodyHut(const char * goodyHut) {
    if (goodyHut) {
        m_GoodyHut = goodyHut;
    } else {
        m_GoodyHut.Empty();
    }
}

// Linux XP2 RVA 0x21fa2e0
void GoodyHutSubType::SetModifierID(const char * modifierID) {
    if (modifierID) {
        m_ModifierID = modifierID;
    } else {
        m_ModifierID.Empty();
    }
}

// Linux XP2 RVA 0x21fa300
void GoodyHutSubType::SetSubTypeGoodyHut(const char * subTypeGoodyHut) {
    if (subTypeGoodyHut) {
        m_SubTypeGoodyHut = subTypeGoodyHut;
        m_SubTypeGoodyHutHash = GameCore::Utilities::MakeHash(subTypeGoodyHut);
    } else {
        m_SubTypeGoodyHut.Empty();
        m_SubTypeGoodyHutHash = 0;
    }
}

// Linux XP2 RVA 0x21fa540
const char * GoodyHutSubTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GoodyHutSubTypes";
}

// Linux XP2 RVA 0x21fa550
const char * GoodyHutSubTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, Experience, GoodyHut, Heal, MinOneCity, ModifierID, Relic, RequiresUnit, "
           "SubTypeGoodyHut, Trader, Turn, UpgradeUnit, Weight FROM GoodyHutSubTypes ORDER BY rowid";
}

} // namespace GameCore::Definition
