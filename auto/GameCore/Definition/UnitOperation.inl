#pragma once
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definition/UnitOperation.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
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
inline void UnitOperation::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline UnitOperation::~UnitOperation() = default;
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
    if (operationType) m_OperationType = operationType;
    else m_OperationType.Empty();
    m_OperationTypeHash = operationType ? GameCore::Utilities::MakeHash(operationType) : 0;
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
