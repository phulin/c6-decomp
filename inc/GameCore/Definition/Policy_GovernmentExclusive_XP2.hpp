#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~Policy_GovernmentExclusive_XP2();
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
