#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.parts/Religion.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x220a110
GameCore::Definition::Religion * ReligionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2246310
    auto* row = new Religion();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetColor(query->GetText(1));
    row->SetIconString(query->GetText(2));
    row->SetName(query->GetText(3));
    row->SetIsPantheon(query->GetBool(4));
    row->SetReligionType(query->GetText(5));
    row->SetIsRequiresCustomName(query->GetBool(6));
    return row;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.parts/Religion.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x220a070
void Religion::SetColor(const char * color) {
    if (color) m_Color = color;
    else m_Color.Empty();
}

// Linux XP2 RVA 0x220a090
void Religion::SetIconString(const char * iconString) {
    if (iconString) m_IconString = iconString;
    else m_IconString.Empty();
}

// Linux XP2 RVA 0x220a0b0
void Religion::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x220a0d0
void Religion::SetReligionType(const char * religionType) {
    if (religionType) {
        m_ReligionType = religionType;
        m_ReligionTypeHash = GameCore::Utilities::MakeHash(religionType);
    } else {
        m_ReligionType.Empty();
        m_ReligionTypeHash = 0;
    }
}

// Linux XP2 RVA 0x220a230
const char * ReligionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Religions";
}

// Linux XP2 RVA 0x220a240
const char * ReligionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Color, IconString, Name, Pantheon, ReligionType, RequiresCustomName FROM Religions "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
