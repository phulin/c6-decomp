#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class EmergencyAlliance; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class EmergencyBuff; }

namespace GameCore::Definition {

class EmergencyBuffCollectionBuilder {
public:
    // XP2 declaration 0x21f6690
    static GameCore::Definition::EmergencyBuff * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f6770
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f6780
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

// Linux XP2 RVA 0x2939130
inline uint32 GameCore::Definition::EmergencyBuff::GetModifierIDHash() const {
    return m_ModifierIDHash;
}

inline void GameCore::Definition::EmergencyBuff::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::EmergencyBuff::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::EmergencyBuff::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void EmergencyBuff::SetEmergencyRef(const GameCore::Definition::EmergencyAlliance * emergencyRef) { m_EmergencyRef = emergencyRef; }
}
namespace GameCore::Definition {
inline void EmergencyBuff::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * EmergencyBuff::GetDescription() const {
    return m_Description.IsValid() ? m_Description.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * EmergencyBuff::GetModifierID() const { return m_ModifierID.c_str(); }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21f6790
void ResolveReferences_EmergencyBuffEmergencyRef(::Database::IDatabaseConnection1 * db, GameCore::Definition::EmergencyBuffCollection & emergencyBuff, const GameCore::Definition::EmergencyAllianceCollection & emergencyAllianceDefinitions);

} // namespace GameCore::Definition
