#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class AppealHousingChange; }

namespace GameCore::Definition {

class AppealHousingChangeCollectionBuilder {
public:
    // XP2 declaration 0x21e9310
    static GameCore::Definition::AppealHousingChange * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e93f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e9400
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::AppealHousingChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::AppealHousingChange::SetAppealChange(int32 appealChange) {
    this->m_AppealChange = appealChange;
}
inline void GameCore::Definition::AppealHousingChange::SetMinimumValue(int32 minimumValue) {
    this->m_MinimumValue = minimumValue;
}
inline int32 GameCore::Definition::AppealHousingChange::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::AppealHousingChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::AppealHousingChange::GetMinimumValue() const {
    return m_MinimumValue;
}
inline int32 GameCore::Definition::AppealHousingChange::GetAppealChange() const {
    return m_AppealChange;
}

namespace GameCore::Definition {
inline void AppealHousingChange::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
