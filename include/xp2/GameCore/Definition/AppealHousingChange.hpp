#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class AppealHousingChange : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21e92d0
    void SetDescription(const char * description);
    // XP2 declaration 0x21e92f0
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x2221b30
    AppealHousingChange();
    // XP2 declaration 0x2221b90
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2221ba0
    void SetAppealChange(int32_t appealChange);
    // XP2 declaration 0x2221bb0
    void SetMinimumValue(int32_t minimumValue);
    // XP2 declaration 0x22786a0
    // XP2 declaration 0x22786d0
    virtual ~AppealHousingChange();
    // XP2 declaration 0x228d990
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22ab5a0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231acb0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_AppealChange;  // 0x18
    int32_t m_MinimumValue;  // 0x1c
    String::Basic m_Description;  // 0x20
    String::Basic m_DistrictType;  // 0x28
};

} // namespace xp2::GameCore::Definition
