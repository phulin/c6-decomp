#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Building_YieldChange : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_BuildingTypeHash{};
    std::int32_t m_YieldChange{};
    std::string m_BuildingType{};
    std::string m_YieldType{};
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x2286a30
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2227d00
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22b3120
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2227d10
    void SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }
    // Linux XP2 RVA 0x2287c10
    void SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    // Linux XP2 RVA 0x20dd9b0
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    // Linux XP2 RVA 0x20dd9c0
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

    void SetBuildingType(const char * buildingType);
    void SetYieldType(const char * yieldType);
    Building_YieldChange();
    ~Building_YieldChange() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
