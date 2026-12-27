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

class BarbarianTribeForce final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_AttackForceType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_SpecificTribeType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_TribeType;
public:
    // XP2 declaration 0x22224e0
    BarbarianTribeForce() = default;
    // XP2 declaration 0x22788c0
    // XP2 declaration 0x2278900
    virtual ~BarbarianTribeForce();
    BarbarianTribeForce(const GameCore::Definition::BarbarianTribeForce &);
    BarbarianTribeForce(GameCore::Definition::BarbarianTribeForce &&);
    GameCore::Definition::BarbarianTribeForce & operator=(const GameCore::Definition::BarbarianTribeForce &);
    GameCore::Definition::BarbarianTribeForce & operator=(GameCore::Definition::BarbarianTribeForce &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2222560
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ada30
    void SetCollectionIndex(uint32 index);
    const char * GetAttackForceType() const;
    // XP2 declaration 0x21e9f70
    void SetAttackForceType(const char * attackForceType);
    const char * GetSpecificTribeType() const;
    // XP2 declaration 0x21e9f90
    void SetSpecificTribeType(const char * specificTribeType);
    const char * GetTribeType() const;
    // XP2 declaration 0x21e9ff0
    void SetTribeType(const char * tribeType);
    // XP2 declaration 0x231ae10
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
