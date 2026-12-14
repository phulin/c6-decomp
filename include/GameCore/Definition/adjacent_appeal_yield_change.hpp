#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Adjacent_AppealYieldChange : public IProperties {
public:
    std::string m_BuildingType{};
    std::string m_Description{};
    std::string m_DistrictType{};
    std::string m_YieldType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2282240
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2220640
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22a6b10
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2220650
    void SetMaximumValue(std::int32_t maximumValue) { m_MaximumValue = maximumValue; }
    // Linux XP2 RVA 0x2220660
    void SetMinimumValue(std::int32_t minimumValue) { m_MinimumValue = minimumValue; }
    // Linux XP2 RVA 0x2220670
    void SetIsUnimproved(bool unimproved) { m_Unimproved = unimproved; }
    // Linux XP2 RVA 0x2220680
    void SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }
    // Linux XP2 RVA 0x2282260
    void SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    bool m_Unimproved{};
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x2bf6b10
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }
    // Linux XP2 RVA 0x2bf6b20
    [[nodiscard]] bool IsUnimproved() const { return m_Unimproved; }

    std::uint32_t m_BuildingTypeHash{};
    std::int32_t m_MaximumValue{};
    std::int32_t m_MinimumValue{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x2bf6b30
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }
    // Linux XP2 RVA 0x2bf6b50
    [[nodiscard]] std::int32_t GetMaximumValue() const { return m_MaximumValue; }
    // Linux XP2 RVA 0x2bf6b40
    [[nodiscard]] std::int32_t GetMinimumValue() const { return m_MinimumValue; }
    // Linux XP2 RVA 0x2bf6b60
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

    void SetBuildingType(const char * buildingType);
    void SetDescription(const char * description);
    void SetDistrictType(const char * districtType);
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x22205b0
    static void Construct();
    // XP2 declaration 0x22780f0
    // XP2 declaration 0x2278130
    void Destruct();
    // XP2 declaration 0x231a980
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
