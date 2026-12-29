#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class UnitCommandPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitCommandPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324de0
    static const char * GetPropertySql();
    // XP2 declaration 0x2324df0
    static void AssignProperty(GameCore::Definition::UnitCommand * unitCommand, const GameCore::Definition::Civic * prereqCivicReference);
};

inline const char * UnitCommandPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join UnitCommands as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitCommandPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitCommand * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

class UnitCommandPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitCommandPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324e10
    static const char * GetPropertySql();
    // XP2 declaration 0x2324e20
    static void AssignProperty(GameCore::Definition::UnitCommand * unitCommand, const GameCore::Definition::Technology * prereqTechReference);
};

inline const char * UnitCommandPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join UnitCommands as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitCommandPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitCommand * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}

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

// Linux XP2 RVA 0x2211fe0
void ResolveReferences_UnitCommandPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCommandCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    UnitCommandPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ff0
void ResolveReferences_UnitCommandPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCommandCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    UnitCommandPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.parts/UnitCommand.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c950
void UnitCommand::SetCommandType(const char * commandType) {
    if (commandType) {
        m_CommandType = commandType;
        m_CommandTypeHash = GameCore::Utilities::MakeHash(commandType);
    } else {
        m_CommandType.Empty();
        m_CommandTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221c990
void UnitCommand::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x221cad0
void UnitCommand::SetIcon(const char * icon) {
    if (icon) {
        m_Icon = icon;
    } else {
        m_Icon.Empty();
    }
}

// Linux XP2 RVA 0x221cfc0
const char * UnitCommandCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitCommands";
}

// Linux XP2 RVA 0x221cfd0
const char * UnitCommandCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CategoryInUI, CommandType, Description, DisabledHelp, Help, HoldCycling, HotkeyId, "
           "Icon, InterfaceMode, MaxEra, PrereqCivic, PrereqTech, Sound, VisibleInUI FROM UnitCommands ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
