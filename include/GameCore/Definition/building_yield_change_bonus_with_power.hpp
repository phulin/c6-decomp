#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Building_YieldChangeBonusWithPower : public IProperties {
public:
    std::string m_BuildingType{};
    std::string m_YieldType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2287c50
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2227e80
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22b3420
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2227e90
    void SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }
    // Linux XP2 RVA 0x2287c70
    void SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x289c320
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::uint32_t m_BuildingTypeHash{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x289c310
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }
    // Linux XP2 RVA 0x289c330
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

    void SetBuildingType(const char * buildingType);
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2227e20
    static void Construct();
    // XP2 declaration 0x2279770
    // XP2 declaration 0x22797a0
    void Destruct();
    // XP2 declaration 0x231b0d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
