#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class DiplomaticAction_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_GrievanceCost{};

    // Linux XP2 RVA 0x222c600
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22bebc0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x222c610
    void SetFavorCost(std::int32_t favorCost) { m_FavorCost = favorCost; }
    // Linux XP2 RVA 0x222c620
    void SetGrievanceCost(std::int32_t grievanceCost) { m_GrievanceCost = grievanceCost; }
    // Linux XP2 RVA 0x222c630
    void SetGrievancesForRefusal(std::int32_t grievancesForRefusal) { m_GrievancesForRefusal = grievancesForRefusal; }
    // Linux XP2 RVA 0x222c640
    void SetGrievancesPerIncursion(std::int32_t grievancesPerIncursion) { m_GrievancesPerIncursion = grievancesPerIncursion; }

    std::optional<std::string> m_RequiredPromise{};

    // Linux XP2 RVA 0x2ab70a0
    [[nodiscard]] const char* GetRequiredPromise() const { return m_RequiredPromise ? m_RequiredPromise->c_str() : nullptr; }

    std::uint32_t m_DiplomaticActionTypeHash{};
    std::uint32_t m_PromiseTypeHash{};
    std::uint32_t m_RequiredPromiseHash{};
    std::int32_t m_FavorCost{};
    std::int32_t m_GrievancesForRefusal{};
    std::int32_t m_GrievancesPerIncursion{};

    // Linux XP2 RVA 0x291cb00
    [[nodiscard]] std::int32_t GetFavorCost() const { return m_FavorCost; }
    // Linux XP2 RVA 0x2ab7f00
    [[nodiscard]] std::int32_t GetGrievancesForRefusal() const { return m_GrievancesForRefusal; }
    // Linux XP2 RVA 0x2ab88d0
    [[nodiscard]] std::int32_t GetGrievancesPerIncursion() const { return m_GrievancesPerIncursion; }
    // Linux XP2 RVA 0x291caf0
    [[nodiscard]] std::uint32_t GetPromiseTypeHash() const { return m_PromiseTypeHash; }
    // Linux XP2 RVA 0x2ab70d0
    [[nodiscard]] std::uint32_t GetRequiredPromiseHash() const { return m_RequiredPromiseHash; }
    // Linux XP2 RVA 0x22bf0f0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_DiplomaticActionTypeHash; }

    // XP2 declaration 0x21f2fe0
    void SetDiplomaticActionType(const char * diplomaticActionType);
    // XP2 declaration 0x21f3020
    void SetPromiseType(const char * promiseType);
    // XP2 declaration 0x21f30a0
    void SetRequiredPromise(const char * requiredPromise);
    // XP2 declaration 0x222c580
    static void Construct();
    // XP2 declaration 0x227a780
    // XP2 declaration 0x227a7c0
    void Destruct();
    // XP2 declaration 0x231b860
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b890
    const char * GetTypeName() const;
};
}
