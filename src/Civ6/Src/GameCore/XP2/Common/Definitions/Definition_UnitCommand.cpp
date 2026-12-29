#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/UnitCommand.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c8f0
void UnitCommand::SetCategoryInUI(const char * categoryInUI) {
    if (categoryInUI) m_CategoryInUI = categoryInUI;
    else m_CategoryInUI.Clear();
}

// Linux XP2 RVA 0x221c9b0
void UnitCommand::SetDisabledHelp(const char * disabledHelp) {
    if (disabledHelp) m_DisabledHelp = disabledHelp;
    else m_DisabledHelp.Clear();
}

// Linux XP2 RVA 0x221ca10
void UnitCommand::SetHelp(const char * help) {
    if (help) m_Help = help;
    else m_Help.Clear();
}

// Linux XP2 RVA 0x221ca70
void UnitCommand::SetHotkeyId(const char * hotkeyId) {
    if (hotkeyId) m_HotkeyId = hotkeyId;
    else m_HotkeyId.Clear();
}

// Linux XP2 RVA 0x221caf0
void UnitCommand::SetInterfaceMode(const char * interfaceMode) {
    if (interfaceMode) m_InterfaceMode = interfaceMode;
    else m_InterfaceMode.Clear();
}

// Linux XP2 RVA 0x221cb50
void UnitCommand::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x221cbc0
void UnitCommand::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x221cc30
void UnitCommand::SetSound(const char * sound) {
    if (sound) m_Sound = sound;
    else m_Sound.Clear();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/UnitCommandCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221cca0
GameCore::Definition::UnitCommand * UnitCommandCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22757f0
    auto* row = new UnitCommand();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCategoryInUI(nullptr);
    } else {
        row->SetCategoryInUI(query->GetText(1));
    }
    row->SetCommandType(query->GetText(2));
    row->SetDescription(query->GetText(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDisabledHelp(nullptr);
    } else {
        row->SetDisabledHelp(query->GetText(4));
    }
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetHelp(nullptr);
    } else {
        row->SetHelp(query->GetText(5));
    }
    row->SetIsHoldCycling(query->GetBool(6));
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetHotkeyId(nullptr);
    } else {
        row->SetHotkeyId(query->GetText(7));
    }
    row->SetIcon(query->GetText(8));
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetInterfaceMode(nullptr);
    } else {
        row->SetInterfaceMode(query->GetText(9));
    }
    row->SetMaxEra(query->GetInt(10));
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(11));
    }
    if (query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(12));
    }
    if (query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetSound(nullptr);
    } else {
        row->SetSound(query->GetText(13));
    }
    row->SetIsVisibleInUI(query->GetBool(14));
    return row;
}

} // namespace GameCore::Definition
