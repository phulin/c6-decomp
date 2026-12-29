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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Leader_XP2; }

namespace GameCore::Definition {

class Leader_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2201850
    static GameCore::Definition::Leader_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201930
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201940
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Leader_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Leader_XP2::SetIsOceanStart(bool oceanStart) {
    this->m_OceanStart = oceanStart;
}
inline void GameCore::Definition::Leader_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Leader_XP2::GetTypeHash() const {
    return m_LeaderTypeHash;
}
namespace GameCore::Definition {
inline void Leader_XP2::SetLeaderType(const char * leaderType) {
    if (leaderType) {
        m_LeaderType = leaderType;
        m_LeaderTypeHash = GameCore::Utilities::MakeHash(leaderType);
    } else {
        m_LeaderType.Empty();
        m_LeaderTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Leader_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Leader_XP2::GetMinorCivBonusType() const { return m_MinorCivBonusType.IsValid() ? m_MinorCivBonusType.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
}
