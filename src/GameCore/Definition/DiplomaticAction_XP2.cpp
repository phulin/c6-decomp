#include "GameCore/Definition/DiplomaticAction_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f2fe0
void DiplomaticAction_XP2::SetDiplomaticActionType(const char* diplomaticActionType) {
    m_DiplomaticActionType = diplomaticActionType ? diplomaticActionType : "";
    m_DiplomaticActionTypeHash = diplomaticActionType ? GameCore::Utilities::MakeHash(diplomaticActionType) : 0;
}

// Linux XP2 RVA 0x21f3020
void DiplomaticAction_XP2::SetPromiseType(const char* promiseType) {
    if (promiseType) m_PromiseType = promiseType;
    else m_PromiseType.reset();
    m_PromiseTypeHash = promiseType ? GameCore::Utilities::MakeHash(promiseType) : 0;
}

// Linux XP2 RVA 0x21f30a0
void DiplomaticAction_XP2::SetRequiredPromise(const char* requiredPromise) {
    if (requiredPromise) m_RequiredPromise = requiredPromise;
    else m_RequiredPromise.reset();
    m_RequiredPromiseHash = requiredPromise ? GameCore::Utilities::MakeHash(requiredPromise) : 0;
}

// Linux XP2 RVA 0x222c580
DiplomaticAction_XP2::DiplomaticAction_XP2() = default;

// Linux XP2 RVA 0x227a780
// Linux XP2 RVA 0x227a7c0
DiplomaticAction_XP2::~DiplomaticAction_XP2() = default;

// Linux XP2 RVA 0x231b860
void DiplomaticAction_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b890
const char* DiplomaticAction_XP2::GetTypeName() const {
    return m_DiplomaticActionType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x222c600
    void DiplomaticAction_XP2::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22bebc0
    void DiplomaticAction_XP2::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x222c610
    void DiplomaticAction_XP2::SetFavorCost(std::int32_t favorCost) { m_FavorCost = favorCost; }

    // Linux XP2 RVA 0x222c620
    void DiplomaticAction_XP2::SetGrievanceCost(std::int32_t grievanceCost) { m_GrievanceCost = grievanceCost; }

    // Linux XP2 RVA 0x222c630
    void DiplomaticAction_XP2::SetGrievancesForRefusal(std::int32_t grievancesForRefusal) { m_GrievancesForRefusal = grievancesForRefusal; }

    // Linux XP2 RVA 0x222c640
    void DiplomaticAction_XP2::SetGrievancesPerIncursion(std::int32_t grievancesPerIncursion) { m_GrievancesPerIncursion = grievancesPerIncursion; }

    // Linux XP2 RVA 0x2ab70a0
    [[nodiscard]] const char* DiplomaticAction_XP2::GetRequiredPromise() const { return m_RequiredPromise ? m_RequiredPromise->c_str() : nullptr; }

    // Linux XP2 RVA 0x291cb00
    [[nodiscard]] std::int32_t DiplomaticAction_XP2::GetFavorCost() const { return m_FavorCost; }

    // Linux XP2 RVA 0x2ab7f00
    [[nodiscard]] std::int32_t DiplomaticAction_XP2::GetGrievancesForRefusal() const { return m_GrievancesForRefusal; }

    // Linux XP2 RVA 0x2ab88d0
    [[nodiscard]] std::int32_t DiplomaticAction_XP2::GetGrievancesPerIncursion() const { return m_GrievancesPerIncursion; }

    // Linux XP2 RVA 0x291caf0
    [[nodiscard]] std::uint32_t DiplomaticAction_XP2::GetPromiseTypeHash() const { return m_PromiseTypeHash; }

    // Linux XP2 RVA 0x2ab70d0
    [[nodiscard]] std::uint32_t DiplomaticAction_XP2::GetRequiredPromiseHash() const { return m_RequiredPromiseHash; }

    // Linux XP2 RVA 0x22bf0f0
    [[nodiscard]] std::uint32_t DiplomaticAction_XP2::GetTypeHash() const { return m_DiplomaticActionTypeHash; }

}
