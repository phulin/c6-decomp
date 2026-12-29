#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class CityName final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_SortIndex;
    GameCore::Optional<int> m_ID;
    ::String::Basic m_CityName;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_CivilizationType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ContinentType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_LeaderType;
public:
    // XP2 declaration 0x2228470
    CityName() = default;
    // XP2 declaration 0x2279910
    // XP2 declaration 0x2279950
    CityName(const GameCore::Definition::CityName &);
    CityName(GameCore::Definition::CityName &&);
    GameCore::Definition::CityName & operator=(const GameCore::Definition::CityName &);
    GameCore::Definition::CityName & operator=(GameCore::Definition::CityName &&);
    // XP2 declaration 0x2289b20
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2228510
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b5ba0
    void SetCollectionIndex(uint32 index);
    const char * GetCityName() const;
    // XP2 declaration 0x21eee20
    void SetCityName(const char * cityName);
    const char * GetCivilizationType() const;
    // XP2 declaration 0x21eee40
    void SetCivilizationType(const char * civilizationType);
    const char * GetContinentType() const;
    // XP2 declaration 0x21eeea0
    void SetContinentType(const char * continentType);
    GameCore::Optional<int> GetID() const;
    // XP2 declaration 0x2228520
    void SetID(const GameCore::Optional<int> & iD);
    const char * GetLeaderType() const;
    // XP2 declaration 0x21eef00
    void SetLeaderType(const char * leaderType);
    int32 GetSortIndex() const;
    // XP2 declaration 0x2228530
    void SetSortIndex(int32 sortIndex);
    // XP2 declaration 0x231b260
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CityName; }

namespace GameCore::Definition {

class CityNameCollectionBuilder {
public:
    // XP2 declaration 0x21eef60
    static GameCore::Definition::CityName * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ef120
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ef130
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
inline void GameCore::Definition::CityName::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::CityName::SetSortIndex(int32 sortIndex) {
    this->m_SortIndex = sortIndex;
}
inline int32 GameCore::Definition::CityName::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::CityName::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void CityName::SetCityName(const char * cityName) {
    if (cityName) {
        m_CityName = cityName;
    } else {
        m_CityName.Empty();
    }
}
}
namespace GameCore::Definition {
inline void CityName::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline void CityName::SetID(const GameCore::Optional<int> & iD) {
    m_ID = iD;
}
}

namespace GameCore::Definition {
inline const char * CityNameCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CityNames";
}
}
namespace GameCore::Definition {
inline const char * CityNameCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CityName, CivilizationType, ContinentType, ID, LeaderType, SortIndex FROM CityNames "
           "ORDER BY rowid";
}
}
