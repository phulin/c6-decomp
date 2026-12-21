#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/DiplomaticAction_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x222c600
void GameCore::Definition::DiplomaticAction_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x222c610
void GameCore::Definition::DiplomaticAction_XP2::SetFavorCost(int32 favorCost) {
    this->m_FavorCost = favorCost;
}

// Linux XP2 RVA 0x222c620
void GameCore::Definition::DiplomaticAction_XP2::SetGrievanceCost(int32 grievanceCost) {
    this->m_GrievanceCost = grievanceCost;
}

// Linux XP2 RVA 0x222c630
void GameCore::Definition::DiplomaticAction_XP2::SetGrievancesForRefusal(int32 grievancesForRefusal) {
    this->m_GrievancesForRefusal = grievancesForRefusal;
}

// Linux XP2 RVA 0x222c640
void GameCore::Definition::DiplomaticAction_XP2::SetGrievancesPerIncursion(int32 grievancesPerIncursion) {
    this->m_GrievancesPerIncursion = grievancesPerIncursion;
}

// Linux XP2 RVA 0x22bebc0
void GameCore::Definition::DiplomaticAction_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22bf0f0
uint32 GameCore::Definition::DiplomaticAction_XP2::GetTypeHash() const {
    return m_DiplomaticActionTypeHash;
}

// Linux XP2 RVA 0x291caf0
uint32 GameCore::Definition::DiplomaticAction_XP2::GetPromiseTypeHash() const {
    return m_PromiseTypeHash;
}

// Linux XP2 RVA 0x291cb00
int32 GameCore::Definition::DiplomaticAction_XP2::GetFavorCost() const {
    return m_FavorCost;
}

// Linux XP2 RVA 0x2ab70d0
uint32 GameCore::Definition::DiplomaticAction_XP2::GetRequiredPromiseHash() const {
    return m_RequiredPromiseHash;
}

// Linux XP2 RVA 0x2ab7f00
int32 GameCore::Definition::DiplomaticAction_XP2::GetGrievancesForRefusal() const {
    return m_GrievancesForRefusal;
}

// Linux XP2 RVA 0x2ab88d0
int32 GameCore::Definition::DiplomaticAction_XP2::GetGrievancesPerIncursion() const {
    return m_GrievancesPerIncursion;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f2fe0
void DiplomaticAction_XP2::SetDiplomaticActionType(const char * diplomaticActionType) {
    if (diplomaticActionType) {
        m_DiplomaticActionType = diplomaticActionType;
        m_DiplomaticActionTypeHash = GameCore::Utilities::MakeHash(diplomaticActionType);
    } else {
        m_DiplomaticActionType.Empty();
        m_DiplomaticActionTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f3020
void DiplomaticAction_XP2::SetPromiseType(const char * promiseType) {
    if (promiseType) m_PromiseType = promiseType;
    else m_PromiseType.Clear();
    m_PromiseTypeHash = promiseType ? GameCore::Utilities::MakeHash(promiseType) : 0;
}

// Linux XP2 RVA 0x21f30a0
void DiplomaticAction_XP2::SetRequiredPromise(const char * requiredPromise) {
    if (requiredPromise) m_RequiredPromise = requiredPromise;
    else m_RequiredPromise.Clear();
    m_RequiredPromiseHash = requiredPromise ? GameCore::Utilities::MakeHash(requiredPromise) : 0;
}

// Linux XP2 RVA 0x231b860
void DiplomaticAction_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b890
const char * DiplomaticAction_XP2::GetTypeName() const {
    return m_DiplomaticActionType.c_str();
}

// Linux XP2 RVA 0x2ab70a0
const char * DiplomaticAction_XP2::GetRequiredPromise() const { return m_RequiredPromise.IsValid() ? m_RequiredPromise.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x222c580
DiplomaticAction_XP2::DiplomaticAction_XP2() = default;

// Linux XP2 RVA 0x227a780
// Linux XP2 RVA 0x227a7c0
DiplomaticAction_XP2::~DiplomaticAction_XP2() = default;

} // namespace GameCore::Definition
