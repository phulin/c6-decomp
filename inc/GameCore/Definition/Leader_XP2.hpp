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

class Leader_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_LeaderTypeHash;
    ::String::Basic m_LeaderType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_MinorCivBonusType;
    bool m_OceanStart : 1;
public:
    // XP2 declaration 0x223e0b0
    Leader_XP2() = default;
    // XP2 declaration 0x227dc80
    // XP2 declaration 0x227dcb0
    virtual ~Leader_XP2();
    Leader_XP2(const GameCore::Definition::Leader_XP2 &);
    Leader_XP2(GameCore::Definition::Leader_XP2 &&);
    GameCore::Definition::Leader_XP2 & operator=(const GameCore::Definition::Leader_XP2 &);
    GameCore::Definition::Leader_XP2 & operator=(GameCore::Definition::Leader_XP2 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223e110
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e2a90
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22e2fc0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231cd20
    const char * GetTypeName() const;
    const char * GetLeaderType() const;
    uint32 GetLeaderTypeHash() const;
    // XP2 declaration 0x22017b0
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x2b35350
    const char * GetMinorCivBonusType() const;
    // XP2 declaration 0x22017f0
    void SetMinorCivBonusType(const char * minorCivBonusType);
    bool IsOceanStart() const;
    // XP2 declaration 0x223e120
    void SetIsOceanStart(bool oceanStart);
    // XP2 declaration 0x231ccf0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
