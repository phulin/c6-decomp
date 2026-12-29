#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
namespace GameCore::Definition {
inline void Government::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline int32 Government::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void Government::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline uint32 Government::GetCollectionIndex() const {
    return m_CollectionIndex;
}
}
namespace GameCore::Definition {
inline void Government::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline uint32 Government::GetTypeHash() const {
    return m_GovernmentTypeHash;
}
}
namespace GameCore::Definition {
inline const char * Government::GetTypeName() const {
    return m_GovernmentType.c_str();
}
}
namespace GameCore::Definition {
inline void Government::SetAccumulatedBonusDesc(const char * accumulatedBonusDesc) {
    if (accumulatedBonusDesc) m_AccumulatedBonusDesc = accumulatedBonusDesc;
    else m_AccumulatedBonusDesc.Empty();
}
}
namespace GameCore::Definition {
inline void Government::SetAccumulatedBonusShortDesc(const char * accumulatedBonusShortDesc) {
    if (accumulatedBonusShortDesc) m_AccumulatedBonusShortDesc = accumulatedBonusShortDesc;
    else m_AccumulatedBonusShortDesc.Empty();
}
}
namespace GameCore::Definition {
inline void Government::SetBonusType(const char * bonusType) {
    if (bonusType) m_BonusType = bonusType;
    else m_BonusType.Empty();
}
}
namespace GameCore::Definition {
inline const char * Government::GetGovernmentType() const {
    return m_GovernmentType.c_str();
}
}
namespace GameCore::Definition {
inline uint32 Government::GetGovernmentTypeHash() const {
    return m_GovernmentTypeHash;
}
}
namespace GameCore::Definition {
inline void Government::SetGovernmentType(const char * governmentType) {
    if (governmentType) {
        m_GovernmentType = governmentType;
        m_GovernmentTypeHash = GameCore::Utilities::MakeHash(governmentType);
    } else {
        m_GovernmentType.Empty();
        m_GovernmentTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline int32 Government::GetInfluencePointsPerTurn() const {
    return m_InfluencePointsPerTurn;
}
}
namespace GameCore::Definition {
inline void Government::SetInfluencePointsPerTurn(int32 influencePointsPerTurn) {
    m_InfluencePointsPerTurn = influencePointsPerTurn;
}
}
namespace GameCore::Definition {
inline int32 Government::GetInfluencePointsThreshold() const {
    return m_InfluencePointsThreshold;
}
}
namespace GameCore::Definition {
inline void Government::SetInfluencePointsThreshold(int32 influencePointsThreshold) {
    m_InfluencePointsThreshold = influencePointsThreshold;
}
}
namespace GameCore::Definition {
inline int32 Government::GetInfluenceTokensPerThreshold() const {
    return m_InfluenceTokensPerThreshold;
}
}
namespace GameCore::Definition {
inline void Government::SetInfluenceTokensPerThreshold(int32 influenceTokensPerThreshold) {
    m_InfluenceTokensPerThreshold = influenceTokensPerThreshold;
}
}
namespace GameCore::Definition {
inline void Government::SetInherentBonusDesc(const char * inherentBonusDesc) {
    if (inherentBonusDesc) m_InherentBonusDesc = inherentBonusDesc;
    else m_InherentBonusDesc.Empty();
}
}
namespace GameCore::Definition {
inline const char * Government::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline void Government::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline int32 Government::GetOtherGovernmentIntolerance() const {
    return m_OtherGovernmentIntolerance;
}
}
namespace GameCore::Definition {
inline void Government::SetOtherGovernmentIntolerance(int32 otherGovernmentIntolerance) {
    m_OtherGovernmentIntolerance = otherGovernmentIntolerance;
}
}
namespace GameCore::Definition {
inline const char * Government::GetTier() const {
    return m_Tier.IsValid() ? m_Tier.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const Government_SlotCountReferenceCollection & Government::GetGovernmentSlotsReference() const {
    return m_GovernmentSlotsReference;
}
}
namespace GameCore::Definition {
inline void Government::SetGovernmentSlotsReference(Government_SlotCountReferenceCollection && governmentSlotsReference) {
    m_GovernmentSlotsReference = std::move(governmentSlotsReference);
}
}
namespace GameCore::Definition {
inline const Policy * Government::GetPolicyToUnlockReference() const {
    return m_PolicyToUnlockReference;
}
}
namespace GameCore::Definition {
inline void Government::SetPolicyToUnlockReference(const Policy * policyToUnlockReference) {
    m_PolicyToUnlockReference = policyToUnlockReference;
}
}
namespace GameCore::Definition {
inline const Civic * Government::GetPrereqCivicReference() const {
    return m_PrereqCivicReference;
}
}
namespace GameCore::Definition {
inline void Government::SetPrereqCivicReference(const Civic * prereqCivicReference) {
    m_PrereqCivicReference = prereqCivicReference;
}
}
namespace GameCore::Definition {
inline void Government::SetStartingGovernmentCollection(StartingGovernmentReferenceCollection && startingGovernmentCollection) {
    m_StartingGovernmentCollection = std::move(startingGovernmentCollection);
}
}
