#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class AppealHousingChange final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_AppealChange;
    int32 m_MinimumValue;
    ::String::Basic m_Description;
    ::String::Basic m_DistrictType;
public:
    // XP2 declaration 0x2221b30
    AppealHousingChange() = default;
    // XP2 declaration 0x22786a0
    // XP2 declaration 0x22786d0
    virtual ~AppealHousingChange();
    AppealHousingChange(const GameCore::Definition::AppealHousingChange &);
    AppealHousingChange(GameCore::Definition::AppealHousingChange &&);
    GameCore::Definition::AppealHousingChange & operator=(const GameCore::Definition::AppealHousingChange &);
    GameCore::Definition::AppealHousingChange & operator=(GameCore::Definition::AppealHousingChange &&);
    // XP2 declaration 0x228d990
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2221b90
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ab5a0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x288c710
    int32 GetAppealChange() const;
    // XP2 declaration 0x2221ba0
    void SetAppealChange(int32 appealChange);
    const char * GetDescription() const;
    // XP2 declaration 0x21e92d0
    void SetDescription(const char * description);
    const char * GetDistrictType() const;
    // XP2 declaration 0x21e92f0
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x288c700
    int32 GetMinimumValue() const;
    // XP2 declaration 0x2221bb0
    void SetMinimumValue(int32 minimumValue);
    // XP2 declaration 0x231acb0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
