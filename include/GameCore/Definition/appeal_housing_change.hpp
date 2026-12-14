#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class AppealHousingChange : public IProperties {
public:
    std::int32_t m_AppealChange{};
    std::int32_t m_MinimumValue{};

    // Linux XP2 RVA 0x288c710
    [[nodiscard]] std::int32_t GetAppealChange() const { return m_AppealChange; }
    // Linux XP2 RVA 0x288c700
    [[nodiscard]] std::int32_t GetMinimumValue() const { return m_MinimumValue; }

public:
    // XP2 declaration 0x21e92d0
    void SetDescription(const char * description);
    // XP2 declaration 0x21e92f0
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x2221b30
    static void Construct();
    // XP2 declaration 0x2221b90
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2221ba0
    void SetAppealChange(int32_t appealChange);
    // XP2 declaration 0x2221bb0
    void SetMinimumValue(int32_t minimumValue);
    // XP2 declaration 0x22786a0
    // XP2 declaration 0x22786d0
    void Destruct();
    // XP2 declaration 0x228d990
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22ab5a0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231acb0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
