#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class AppealHousingChange : public IProperties {
public:
    std::int32_t m_AppealChange{};
    std::int32_t m_MinimumValue{};

    // Linux XP2 RVA 0x288c710
    [[nodiscard]] std::int32_t GetAppealChange() const { return m_AppealChange; }
    // Linux XP2 RVA 0x288c700
    [[nodiscard]] std::int32_t GetMinimumValue() const { return m_MinimumValue; }

#if 0 // XP2 scaffold
// GameCore::Definition::AppealHousingChange
    // XP2 declaration 0x2221b30
    AppealHousingChange();
    // XP2 declaration 0x22786a0
    // XP2 declaration 0x22786d0
    virtual ~AppealHousingChange();  // virtual slot 0
    // No separate body
    AppealHousingChange(const GameCore::Definition::AppealHousingChange &);
    // No separate body
    AppealHousingChange(GameCore::Definition::AppealHousingChange &&);
    // No separate body
    GameCore::Definition::AppealHousingChange & operator=(const GameCore::Definition::AppealHousingChange &);
    // No separate body
    GameCore::Definition::AppealHousingChange & operator=(GameCore::Definition::AppealHousingChange &&);
    // XP2 declaration 0x228d990
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2221b90
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ab5a0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2221ba0
    void SetAppealChange(int32 appealChange);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x21e92d0
    void SetDescription(const char * description);
    // No separate body
    const char * GetDistrictType() const;
    // XP2 declaration 0x21e92f0
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x2221bb0
    void SetMinimumValue(int32 minimumValue);
    // XP2 declaration 0x231acb0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_Description;  // offset 0x20
    String::Basic m_DistrictType;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::AppealHousingChangeCollectionBuilder
namespace GameCore::Definition {
class AppealHousingChangeCollectionBuilder {
public:
    // XP2 declaration 0x21e9310
    static GameCore::Definition::AppealHousingChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e93f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e9400
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
