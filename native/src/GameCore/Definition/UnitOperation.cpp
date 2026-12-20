#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Unit/Operations/Deploy.hpp"
#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/Unit/Operations/SpyZombify.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Operations/WMDStrike.hpp"
#include "GameCore/Unit/Operations/XP2/Pillage.hpp"
#include "GameCore/Unit/Operations/XP2/Repair.hpp"
#include "GameCore/Unit/Operations/XP3/CauseDisaster.hpp"
#include "GameCore/Unit/Operations/XP3/SacrificeUnit.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/Utilities/Queue.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231f010
void UnitOperation::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x2275be0
UnitOperation::UnitOperation() = default;

// Linux XP2 RVA 0x22816d0
// Linux XP2 RVA 0x2281770
UnitOperation::~UnitOperation() = default;

// Linux XP2 RVA 0x2324e50
int32 UnitOperation::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2275d90
void UnitOperation::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x20b42c0
uint32 UnitOperation::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2313ed0
void UnitOperation::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}

// Linux XP2 RVA 0x20b4900
uint32 UnitOperation::GetTypeHash() const {
    return m_OperationTypeHash;
}

// Linux XP2 RVA 0x20b4050
const char * UnitOperation::GetTypeName() const {
    return m_OperationType.c_str();
}

// Linux XP2 RVA 0x2bea350
int32 UnitOperation::GetBaseProbability() const {
    return m_BaseProbability;
}

// Linux XP2 RVA 0x2275da0
void UnitOperation::SetBaseProbability(int32 baseProbability) {
    m_BaseProbability = baseProbability;
}

// Linux XP2 RVA 0x221cfe0
void UnitOperation::SetCategoryInUI(const char * categoryInUI) {
    if (categoryInUI) m_CategoryInUI = ::String::Basic(categoryInUI);
    else m_CategoryInUI.Clear();
}

// Linux XP2 RVA 0x295c910
const char * UnitOperation::GetDescription() const {
    return m_Description.c_str();
}

// Linux XP2 RVA 0x221d040
void UnitOperation::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}

// Linux XP2 RVA 0x221d060
void UnitOperation::SetDisabledHelp(const char * disabledHelp) {
    if (disabledHelp) m_DisabledHelp = ::String::Basic(disabledHelp);
    else m_DisabledHelp.Clear();
}

// Linux XP2 RVA 0x2bea3b0
int32 UnitOperation::GetEnemyLevelProbChange() const {
    return m_EnemyLevelProbChange;
}

// Linux XP2 RVA 0x2275db0
void UnitOperation::SetEnemyLevelProbChange(int32 enemyLevelProbChange) {
    m_EnemyLevelProbChange = enemyLevelProbChange;
}

// Linux XP2 RVA 0x2bea3a0
int32 UnitOperation::GetEnemyProbChange() const {
    return m_EnemyProbChange;
}

// Linux XP2 RVA 0x2275dc0
void UnitOperation::SetEnemyProbChange(int32 enemyProbChange) {
    m_EnemyProbChange = enemyProbChange;
}

// Linux XP2 RVA 0x221d0c0
void UnitOperation::SetHelp(const char * help) {
    if (help) m_Help = ::String::Basic(help);
    else m_Help.Clear();
}

// Linux XP2 RVA 0x2da3220
bool UnitOperation::IsHoldCycling() const {
    return m_HoldCycling;
}

// Linux XP2 RVA 0x2275dd0
void UnitOperation::SetIsHoldCycling(bool holdCycling) {
    m_HoldCycling = holdCycling;
}

// Linux XP2 RVA 0x221d120
void UnitOperation::SetHotkeyId(const char * hotkeyId) {
    if (hotkeyId) m_HotkeyId = ::String::Basic(hotkeyId);
    else m_HotkeyId.Clear();
}

// Linux XP2 RVA 0x221d180
void UnitOperation::SetIcon(const char * icon) {
    if (icon) m_Icon = icon;
    else m_Icon.Empty();
}

// Linux XP2 RVA 0x221d1a0
void UnitOperation::SetInterfaceMode(const char * interfaceMode) {
    if (interfaceMode) m_InterfaceMode = ::String::Basic(interfaceMode);
    else m_InterfaceMode.Clear();
}

// Linux XP2 RVA 0x2bea360
int32 UnitOperation::GetLevelProbChange() const {
    return m_LevelProbChange;
}

// Linux XP2 RVA 0x2275df0
void UnitOperation::SetLevelProbChange(int32 levelProbChange) {
    m_LevelProbChange = levelProbChange;
}

// Linux XP2 RVA 0x2428e90
bool UnitOperation::IsOffensive() const {
    return m_Offensive;
}

// Linux XP2 RVA 0x2275e00
void UnitOperation::SetIsOffensive(bool offensive) {
    m_Offensive = offensive;
}

// Linux XP2 RVA 0x2704a30
const char * UnitOperation::GetOperationType() const {
    return m_OperationType.c_str();
}

// Linux XP2 RVA 0x2c60f70
uint32 UnitOperation::GetOperationTypeHash() const {
    return m_OperationTypeHash;
}

// Linux XP2 RVA 0x221d210
void UnitOperation::SetOperationType(const char * operationType) {
    if (operationType) m_OperationType = operationType;
    else m_OperationType.Empty();
    m_OperationTypeHash = operationType ? GameCore::Utilities::MakeHash(operationType) : 0;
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

// Linux XP2 RVA 0x20b3e00
int32 UnitOperation::GetTurns() const {
    return m_Turns;
}

// Linux XP2 RVA 0x2275e20
void UnitOperation::SetTurns(int32 turns) {
    m_Turns = turns;
}

// Linux XP2 RVA 0x2275e30
void UnitOperation::SetIsVisibleInUI(bool visibleInUI) {
    m_VisibleInUI = visibleInUI;
}

// Linux XP2 RVA 0x2324e70
void UnitOperation::SetPrereqCivicReference(const Civic * prereqCivicReference) {
    m_PrereqCivicReference = prereqCivicReference;
}

// Linux XP2 RVA 0x2324ea0
void UnitOperation::SetPrereqTechReference(const Technology * prereqTechReference) {
    m_PrereqTechReference = prereqTechReference;
}

// Linux XP2 RVA 0x20b3dd0
const District * UnitOperation::GetTargetDistrictReference() const {
    return m_TargetDistrictReference;
}

// Linux XP2 RVA 0x2324ed0
void UnitOperation::SetTargetDistrictReference(const District * targetDistrictReference) {
    m_TargetDistrictReference = targetDistrictReference;
}

} // namespace GameCore::Definition
