#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Deploy.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundCity.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundReligion.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RestRepair.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyZombify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_WMDStrike.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_Repair.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/Unit_Operations_CauseDisaster.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/Unit_Operations_SacrificeUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperationEnd.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscape.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscaping.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperation.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location1.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitOperations.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class UnitOperationPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitOperationPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324e40
    static const char * GetPropertySql();
    // XP2 declaration 0x2324e60
    static void AssignProperty(GameCore::Definition::UnitOperation * unitOperation, const GameCore::Definition::Civic * prereqCivicReference);
};

inline const char * UnitOperationPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join UnitOperations as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitOperationPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitOperation * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

class UnitOperationPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitOperationPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324e80
    static const char * GetPropertySql();
    // XP2 declaration 0x2324e90
    static void AssignProperty(GameCore::Definition::UnitOperation * unitOperation, const GameCore::Definition::Technology * prereqTechReference);
};

inline const char * UnitOperationPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join UnitOperations as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitOperationPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitOperation * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}

class UnitOperationTargetDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitOperationTargetDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324eb0
    static const char * GetPropertySql();
    // XP2 declaration 0x2324ec0
    static void AssignProperty(GameCore::Definition::UnitOperation * unitOperation, const GameCore::Definition::District * targetDistrictReference);
};

inline const char * UnitOperationTargetDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join UnitOperations as T2 on T2.TargetDistrict = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitOperationTargetDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitOperation * row, const GameCore::Definition::District * value) {
    row->SetTargetDistrictReference(value);
}

// No XP2 copy: DWARF declares this getter but the library never emits it.
// The C++ World Congress script reads it in place of GameInfo.UnitOperations.
const char * UnitOperation::GetCategoryInUI() const {
    return m_CategoryInUI.IsValid() ? m_CategoryInUI.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x221cfe0
void UnitOperation::SetCategoryInUI(const char * categoryInUI) {
    if (categoryInUI) m_CategoryInUI = ::String::Basic(categoryInUI);
    else m_CategoryInUI.Clear();
}

// Linux XP2 RVA 0x221d060
void UnitOperation::SetDisabledHelp(const char * disabledHelp) {
    if (disabledHelp) m_DisabledHelp = ::String::Basic(disabledHelp);
    else m_DisabledHelp.Clear();
}

// Linux XP2 RVA 0x221d0c0
void UnitOperation::SetHelp(const char * help) {
    if (help) m_Help = ::String::Basic(help);
    else m_Help.Clear();
}

// Linux XP2 RVA 0x221d120
void UnitOperation::SetHotkeyId(const char * hotkeyId) {
    if (hotkeyId) m_HotkeyId = ::String::Basic(hotkeyId);
    else m_HotkeyId.Clear();
}

// Linux XP2 RVA 0x221d1a0
void UnitOperation::SetInterfaceMode(const char * interfaceMode) {
    if (interfaceMode) m_InterfaceMode = ::String::Basic(interfaceMode);
    else m_InterfaceMode.Clear();
}

// Linux XP2 RVA 0x221d250
void UnitOperation::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = ::String::Basic(prereqCivic);
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x221d2c0
void UnitOperation::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = ::String::Basic(prereqTech);
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x221d330
void UnitOperation::SetSound(const char * sound) {
    if (sound) m_Sound = ::String::Basic(sound);
    else m_Sound.Clear();
}

// Linux XP2 RVA 0x221d3a0
void UnitOperation::SetTargetDistrict(const char * targetDistrict) {
    if (targetDistrict) m_TargetDistrict = ::String::Basic(targetDistrict);
    else m_TargetDistrict.Clear();
}

// Linux XP2 RVA 0x221d410
GameCore::Definition::UnitOperation * UnitOperationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2275be0
    auto* row = new UnitOperation();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBaseProbability(query->GetInt(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCategoryInUI(nullptr);
    } else {
        row->SetCategoryInUI(query->GetText(2));
    }
    row->SetDescription(query->GetText(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDisabledHelp(nullptr);
    } else {
        row->SetDisabledHelp(query->GetText(4));
    }
    row->SetEnemyLevelProbChange(query->GetInt(5));
    row->SetEnemyProbChange(query->GetInt(6));
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetHelp(nullptr);
    } else {
        row->SetHelp(query->GetText(7));
    }
    row->SetIsHoldCycling(query->GetBool(8));
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetHotkeyId(nullptr);
    } else {
        row->SetHotkeyId(query->GetText(9));
    }
    row->SetIcon(query->GetText(10));
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetInterfaceMode(nullptr);
    } else {
        row->SetInterfaceMode(query->GetText(11));
    }
    row->SetLevelProbChange(query->GetInt(12));
    row->SetIsOffensive(query->GetBool(13));
    row->SetOperationType(query->GetText(14));
    if (query->ColumnType(15) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(15));
    }
    if (query->ColumnType(16) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(16));
    }
    if (query->ColumnType(17) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetSound(nullptr);
    } else {
        row->SetSound(query->GetText(17));
    }
    if (query->ColumnType(18) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTargetDistrict(nullptr);
    } else {
        row->SetTargetDistrict(query->GetText(18));
    }
    row->SetTurns(query->GetInt(19));
    row->SetIsVisibleInUI(query->GetBool(20));
    return row;
}

// Linux XP2 RVA 0x2212000
void ResolveReferences_UnitOperationPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitOperationCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    UnitOperationPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2212010
void ResolveReferences_UnitOperationPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitOperationCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    UnitOperationPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2212020
void ResolveReferences_UnitOperationTargetDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitOperationCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    UnitOperationTargetDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221d040
void UnitOperation::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}

// Linux XP2 RVA 0x221d180
void UnitOperation::SetIcon(const char * icon) {
    if (icon) m_Icon = icon;
    else m_Icon.Empty();
}

// Linux XP2 RVA 0x221d210
void UnitOperation::SetOperationType(const char * operationType) {
    if (operationType) {
        m_OperationType = operationType;
        m_OperationTypeHash = GameCore::Utilities::MakeHash(operationType);
    } else {
        m_OperationType.Empty();
        m_OperationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221d800
const char * UnitOperationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitOperations";
}

// Linux XP2 RVA 0x221d810
const char * UnitOperationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BaseProbability, CategoryInUI, Description, DisabledHelp, EnemyLevelProbChange, "
           "EnemyProbChange, Help, HoldCycling, HotkeyId, Icon, InterfaceMode, LevelProbChange, Offensive, "
           "OperationType, PrereqCivic, PrereqTech, Sound, TargetDistrict, Turns, VisibleInUI FROM "
           "UnitOperations ORDER BY rowid";
}

} // namespace GameCore::Definition
