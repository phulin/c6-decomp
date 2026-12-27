#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~FavoredReligion();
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
