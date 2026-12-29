#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
namespace GameCore::Definition {
inline void UnitOperation::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline int32 UnitOperation::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline uint32 UnitOperation::GetTypeHash() const {
    return m_OperationTypeHash;
}
}
namespace GameCore::Definition {
inline const char * UnitOperation::GetTypeName() const {
    return m_OperationType.c_str();
}
}
namespace GameCore::Definition {
inline int32 UnitOperation::GetBaseProbability() const {
    return m_BaseProbability;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetBaseProbability(int32 baseProbability) {
    m_BaseProbability = baseProbability;
}
}
namespace GameCore::Definition {
inline const char * UnitOperation::GetDescription() const {
    return m_Description.c_str();
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}
}
namespace GameCore::Definition {
inline int32 UnitOperation::GetEnemyLevelProbChange() const {
    return m_EnemyLevelProbChange;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetEnemyLevelProbChange(int32 enemyLevelProbChange) {
    m_EnemyLevelProbChange = enemyLevelProbChange;
}
}
namespace GameCore::Definition {
inline int32 UnitOperation::GetEnemyProbChange() const {
    return m_EnemyProbChange;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetEnemyProbChange(int32 enemyProbChange) {
    m_EnemyProbChange = enemyProbChange;
}
}
namespace GameCore::Definition {
inline bool UnitOperation::IsHoldCycling() const {
    return m_HoldCycling;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetIsHoldCycling(bool holdCycling) {
    m_HoldCycling = holdCycling;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetIcon(const char * icon) {
    if (icon) m_Icon = icon;
    else m_Icon.Empty();
}
}
namespace GameCore::Definition {
inline int32 UnitOperation::GetLevelProbChange() const {
    return m_LevelProbChange;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetLevelProbChange(int32 levelProbChange) {
    m_LevelProbChange = levelProbChange;
}
}
namespace GameCore::Definition {
inline bool UnitOperation::IsOffensive() const {
    return m_Offensive;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetIsOffensive(bool offensive) {
    m_Offensive = offensive;
}
}
namespace GameCore::Definition {
inline const char * UnitOperation::GetOperationType() const {
    return m_OperationType.c_str();
}
}
namespace GameCore::Definition {
inline uint32 UnitOperation::GetOperationTypeHash() const {
    return m_OperationTypeHash;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetOperationType(const char * operationType) {
    if (operationType) {
        m_OperationType = operationType;
        m_OperationTypeHash = GameCore::Utilities::MakeHash(operationType);
    } else {
        m_OperationType.Empty();
        m_OperationTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline int32 UnitOperation::GetTurns() const {
    return m_Turns;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetTurns(int32 turns) {
    m_Turns = turns;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetIsVisibleInUI(bool visibleInUI) {
    m_VisibleInUI = visibleInUI;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetPrereqCivicReference(const Civic * prereqCivicReference) {
    m_PrereqCivicReference = prereqCivicReference;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetPrereqTechReference(const Technology * prereqTechReference) {
    m_PrereqTechReference = prereqTechReference;
}
}
namespace GameCore::Definition {
inline void UnitOperation::SetTargetDistrictReference(const District * targetDistrictReference) {
    m_TargetDistrictReference = targetDistrictReference;
}
}
