#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatPersonClass; }
namespace GameCore::Definition { class Policy; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class ObsoletePolicy final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_PolicyType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ObsoletePolicy;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_RequiresAvailableGreatPersonClass;
    const GameCore::Definition::Policy * m_ObsoletePolicyReference;
    const GameCore::Definition::Policy * m_PolicyReference;
    const GameCore::Definition::GreatPersonClass * m_RequiresAvailableGreatPersonClassReference;
public:
    // XP2 declaration 0x2241210
    ObsoletePolicy() = default;
    // XP2 declaration 0x227e7c0
    // XP2 declaration 0x227e800
    virtual ~ObsoletePolicy();
    ObsoletePolicy(const GameCore::Definition::ObsoletePolicy &);
    ObsoletePolicy(GameCore::Definition::ObsoletePolicy &&);
    GameCore::Definition::ObsoletePolicy & operator=(const GameCore::Definition::ObsoletePolicy &);
    GameCore::Definition::ObsoletePolicy & operator=(GameCore::Definition::ObsoletePolicy &&);
    // XP2 declaration 0x229a690
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2241290
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22eece0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2a80fd0
    const char * GetObsoletePolicy() const;
    // XP2 declaration 0x2204e80
    void SetObsoletePolicy(const char * obsoletePolicy);
    const char * GetPolicyType() const;
    // XP2 declaration 0x2204ee0
    void SetPolicyType(const char * policyType);
    // XP2 declaration 0x2a81010
    const char * GetRequiresAvailableGreatPersonClass() const;
    // XP2 declaration 0x2204f00
    void SetRequiresAvailableGreatPersonClass(const char * requiresAvailableGreatPersonClass);
    // XP2 declaration 0x2a81000
    const GameCore::Definition::Policy * GetObsoletePolicyReference() const;
    // XP2 declaration 0x229a6b0
    void SetObsoletePolicyReference(const GameCore::Definition::Policy * obsoletePolicyReference);
    // XP2 declaration 0x2a80fc0
    const GameCore::Definition::Policy * GetPolicyReference() const;
    // XP2 declaration 0x229a6e0
    void SetPolicyReference(const GameCore::Definition::Policy * policyReference);
    // XP2 declaration 0x2a81040
    const GameCore::Definition::GreatPersonClass * GetRequiresAvailableGreatPersonClassReference() const;
    // XP2 declaration 0x229a710
    void SetRequiresAvailableGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * requiresAvailableGreatPersonClassReference);
    // XP2 declaration 0x231d3e0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
