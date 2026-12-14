#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class AppealHousingChange : public IProperties {
public:
    std::string m_Description{};
    std::string m_DistrictType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x228d990
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2221b90
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22ab5a0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2221ba0
    void SetAppealChange(std::int32_t appealChange) { m_AppealChange = appealChange; }
    // Linux XP2 RVA 0x2221bb0
    void SetMinimumValue(std::int32_t minimumValue) { m_MinimumValue = minimumValue; }

    std::int32_t m_AppealChange{};
    std::int32_t m_MinimumValue{};

    // Linux XP2 RVA 0x288c710
    [[nodiscard]] std::int32_t GetAppealChange() const { return m_AppealChange; }
    // Linux XP2 RVA 0x288c700
    [[nodiscard]] std::int32_t GetMinimumValue() const { return m_MinimumValue; }

    void SetDescription(const char * description);
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x2221b30
    static void Construct();
    // XP2 declaration 0x22786a0
    // XP2 declaration 0x22786d0
    void Destruct();
    // XP2 declaration 0x231acb0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
