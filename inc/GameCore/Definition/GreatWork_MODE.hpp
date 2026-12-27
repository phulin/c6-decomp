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

class GreatWork_MODE final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GreatWorkTypeHash;
    uint32 m_RequiredGovernorHash;
    ::String::Basic m_GreatWorkType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_RequiredGovernor;
public:
    // XP2 declaration 0x2239360
    GreatWork_MODE() = default;
    // XP2 declaration 0x227cff0
    // XP2 declaration 0x227d020
    virtual ~GreatWork_MODE();
    GreatWork_MODE(const GameCore::Definition::GreatWork_MODE &);
    GreatWork_MODE(GameCore::Definition::GreatWork_MODE &&);
    GameCore::Definition::GreatWork_MODE & operator=(const GameCore::Definition::GreatWork_MODE &);
    GameCore::Definition::GreatWork_MODE & operator=(GameCore::Definition::GreatWork_MODE &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22393c0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d98a0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22d9dd0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c830
    const char * GetTypeName() const;
    const char * GetGreatWorkType() const;
    uint32 GetGreatWorkTypeHash() const;
    // XP2 declaration 0x21fdf80
    void SetGreatWorkType(const char * greatWorkType);
    const char * GetRequiredGovernor() const;
    // XP2 declaration 0x297aa40
    uint32 GetRequiredGovernorHash() const;
    // XP2 declaration 0x21fdfc0
    void SetRequiredGovernor(const char * requiredGovernor);
    // XP2 declaration 0x231c800
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
