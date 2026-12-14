#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Building_CitizenYieldChange : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x2284700
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2226f90
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22b14d0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2226fa0
    void SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }
    // Linux XP2 RVA 0x22875c0
    void SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x2bf69a0
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }
    // Linux XP2 RVA 0x2bf6990
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

    // XP2 declaration 0x21edb80
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x21edbc0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2226f30
    static void Construct();
    // XP2 declaration 0x22794f0
    // XP2 declaration 0x2279520
    void Destruct();
    // XP2 declaration 0x231b000
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
