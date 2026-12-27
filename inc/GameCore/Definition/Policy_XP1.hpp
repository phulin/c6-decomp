#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Era; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Policy_XP1 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_PolicyTypeHash;
    ::String::Basic m_PolicyType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_MaximumGameEra;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_MinimumGameEra;
    bool m_RequiresDarkAge : 1;
    bool m_RequiresGoldenAge : 1;
    const GameCore::Definition::Era * m_MaximumGameEraReference;
    const GameCore::Definition::Era * m_MinimumGameEraReference;
public:
    // XP2 declaration 0x2241c90
    Policy_XP1() = default;
    // XP2 declaration 0x227e9e0
    // XP2 declaration 0x227ea20
    virtual ~Policy_XP1();
    Policy_XP1(const GameCore::Definition::Policy_XP1 &);
    Policy_XP1(GameCore::Definition::Policy_XP1 &&);
    GameCore::Definition::Policy_XP1 & operator=(const GameCore::Definition::Policy_XP1 &);
    GameCore::Definition::Policy_XP1 & operator=(GameCore::Definition::Policy_XP1 &&);
    // XP2 declaration 0x229ab80
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2241d10
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f0330
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x203ec10
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d4f0
    const char * GetTypeName() const;
    // XP2 declaration 0x2a80eb0
    const char * GetMaximumGameEra() const;
    // XP2 declaration 0x22059f0
    void SetMaximumGameEra(const char * maximumGameEra);
    // XP2 declaration 0x2a80e80
    const char * GetMinimumGameEra() const;
    // XP2 declaration 0x2205a50
    void SetMinimumGameEra(const char * minimumGameEra);
    const char * GetPolicyType() const;
    uint32 GetPolicyTypeHash() const;
    // XP2 declaration 0x2205ab0
    void SetPolicyType(const char * policyType);
    // XP2 declaration 0x20368a0
    bool IsRequiresDarkAge() const;
    // XP2 declaration 0x2241d20
    void SetIsRequiresDarkAge(bool requiresDarkAge);
    // XP2 declaration 0x20368b0
    bool IsRequiresGoldenAge() const;
    // XP2 declaration 0x2241d30
    void SetIsRequiresGoldenAge(bool requiresGoldenAge);
    // XP2 declaration 0x20368e0
    const GameCore::Definition::Era * GetMaximumGameEraReference() const;
    // XP2 declaration 0x229aba0
    void SetMaximumGameEraReference(const GameCore::Definition::Era * maximumGameEraReference);
    // XP2 declaration 0x20368c0
    const GameCore::Definition::Era * GetMinimumGameEraReference() const;
    // XP2 declaration 0x229abd0
    void SetMinimumGameEraReference(const GameCore::Definition::Era * minimumGameEraReference);
    // XP2 declaration 0x231d4c0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
