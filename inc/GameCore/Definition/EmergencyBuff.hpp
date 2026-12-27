#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class EmergencyAlliance; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class EmergencyBuff final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_EmergencyTypeHash;
    uint32 m_ModifierIDHash;
    ::String::Basic m_EmergencyType;
    ::String::Basic m_ModifierID;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
    const GameCore::Definition::EmergencyAlliance * m_EmergencyRef;
public:
    // XP2 declaration 0x2231980
    EmergencyBuff() = default;
    // XP2 declaration 0x227b530
    // XP2 declaration 0x227b570
    virtual ~EmergencyBuff();
    EmergencyBuff(const GameCore::Definition::EmergencyBuff &);
    EmergencyBuff(GameCore::Definition::EmergencyBuff &&);
    GameCore::Definition::EmergencyBuff & operator=(const GameCore::Definition::EmergencyBuff &);
    GameCore::Definition::EmergencyBuff & operator=(GameCore::Definition::EmergencyBuff &&);
    // XP2 declaration 0x228fd70
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2231a00
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c65e0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x272e920
    const char * GetDescription() const;
    // XP2 declaration 0x21f65b0
    void SetDescription(const char * description);
    const char * GetEmergencyType() const;
    uint32 GetEmergencyTypeHash() const;
    // XP2 declaration 0x21f6610
    void SetEmergencyType(const char * emergencyType);
    // XP2 declaration 0x2939100
    const char * GetModifierID() const;
    // XP2 declaration 0x2939130
    uint32 GetModifierIDHash() const;
    // XP2 declaration 0x21f6650
    void SetModifierID(const char * modifierID);
    const GameCore::Definition::EmergencyAlliance * GetEmergencyRef() const;
    // XP2 declaration 0x2290c30
    void SetEmergencyRef(const GameCore::Definition::EmergencyAlliance * emergencyRef);
    // XP2 declaration 0x231bc20
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
