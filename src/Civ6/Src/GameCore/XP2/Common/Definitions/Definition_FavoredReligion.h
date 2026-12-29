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

class FavoredReligion final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_ReligionType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_CivilizationType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_LeaderType;
public:
    // XP2 declaration 0x2233670
    FavoredReligion() = default;
    // XP2 declaration 0x227bc40
    // XP2 declaration 0x227bc80
    FavoredReligion(const GameCore::Definition::FavoredReligion &);
    FavoredReligion(GameCore::Definition::FavoredReligion &&);
    GameCore::Definition::FavoredReligion & operator=(const GameCore::Definition::FavoredReligion &);
    GameCore::Definition::FavoredReligion & operator=(GameCore::Definition::FavoredReligion &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22336f0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ca8e0
    void SetCollectionIndex(uint32 index);
    const char * GetCivilizationType() const;
    // XP2 declaration 0x21f8740
    void SetCivilizationType(const char * civilizationType);
    const char * GetLeaderType() const;
    // XP2 declaration 0x21f87a0
    void SetLeaderType(const char * leaderType);
    const char * GetReligionType() const;
    // XP2 declaration 0x21f8800
    void SetReligionType(const char * religionType);
    // XP2 declaration 0x231bef0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class FavoredReligion; }

namespace GameCore::Definition {

class FavoredReligionCollectionBuilder {
public:
    // XP2 declaration 0x21f8820
    static GameCore::Definition::FavoredReligion * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f8920
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f8930
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::FavoredReligion::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::FavoredReligion::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void FavoredReligion::SetReligionType(const char * religionType) {
    if (religionType) {
        m_ReligionType = religionType;
    } else {
        m_ReligionType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void FavoredReligion::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * FavoredReligionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from FavoredReligions";
}
}
namespace GameCore::Definition {
inline const char * FavoredReligionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, LeaderType, ReligionType FROM FavoredReligions ORDER BY rowid";
}
}
