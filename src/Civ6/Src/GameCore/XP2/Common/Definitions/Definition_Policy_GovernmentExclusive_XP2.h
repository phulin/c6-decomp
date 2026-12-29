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

class Policy_GovernmentExclusive_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_GovernmentType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PolicyType;
public:
    // XP2 declaration 0x2241c20
    Policy_GovernmentExclusive_XP2() = default;
    // XP2 declaration 0x227e990
    // XP2 declaration 0x227e9c0
    Policy_GovernmentExclusive_XP2(const GameCore::Definition::Policy_GovernmentExclusive_XP2 &);
    Policy_GovernmentExclusive_XP2(GameCore::Definition::Policy_GovernmentExclusive_XP2 &&);
    GameCore::Definition::Policy_GovernmentExclusive_XP2 & operator=(const GameCore::Definition::Policy_GovernmentExclusive_XP2 &);
    GameCore::Definition::Policy_GovernmentExclusive_XP2 & operator=(GameCore::Definition::Policy_GovernmentExclusive_XP2 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2241c80
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f0010
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2a80f40
    const char * GetGovernmentType() const;
    // XP2 declaration 0x2205830
    void SetGovernmentType(const char * governmentType);
    // XP2 declaration 0x2a80f10
    const char * GetPolicyType() const;
    // XP2 declaration 0x2205890
    void SetPolicyType(const char * policyType);
    // XP2 declaration 0x231d4b0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Policy_GovernmentExclusive_XP2; }

namespace GameCore::Definition {

class Policy_GovernmentExclusive_XP2CollectionBuilder {
public:
    // XP2 declaration 0x22058f0
    static GameCore::Definition::Policy_GovernmentExclusive_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22059d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22059e0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Policy_GovernmentExclusive_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Policy_GovernmentExclusive_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Policy_GovernmentExclusive_XP2::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * Policy_GovernmentExclusive_XP2::GetPolicyType() const { return m_PolicyType.IsValid() ? m_PolicyType.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Policy_GovernmentExclusive_XP2::GetGovernmentType() const { return m_GovernmentType.IsValid() ? m_GovernmentType.Get().c_str() : nullptr; }
}
