#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class PolicyModifier final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_ModifierId;
    ::String::Basic m_PolicyType;
public:
    // XP2 declaration 0x2241bb0
    PolicyModifier() = default;
    // XP2 declaration 0x227e940
    // XP2 declaration 0x227e970
    PolicyModifier(const GameCore::Definition::PolicyModifier &);
    PolicyModifier(GameCore::Definition::PolicyModifier &&);
    GameCore::Definition::PolicyModifier & operator=(const GameCore::Definition::PolicyModifier &);
    GameCore::Definition::PolicyModifier & operator=(GameCore::Definition::PolicyModifier &&);
    // XP2 declaration 0x229a7e0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2241c10
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f0b30
    void SetCollectionIndex(uint32 index);
    const char * GetModifierId() const;
    // XP2 declaration 0x2205730
    void SetModifierId(const char * modifierId);
    const char * GetPolicyType() const;
    // XP2 declaration 0x2205750
    void SetPolicyType(const char * policyType);
    // XP2 declaration 0x231d520
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class PolicyModifier; }

namespace GameCore::Definition {

class PolicyModifierCollectionBuilder {
public:
    // XP2 declaration 0x2205770
    static GameCore::Definition::PolicyModifier * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2205810
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2205820
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::PolicyModifier::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::PolicyModifier::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::PolicyModifier::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void PolicyModifier::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
    } else {
        m_ModifierId.Empty();
    }
}
}
namespace GameCore::Definition {
inline void PolicyModifier::SetPolicyType(const char * policyType) {
    if (policyType) {
        m_PolicyType = policyType;
    } else {
        m_PolicyType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void PolicyModifier::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * PolicyModifierCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from PolicyModifiers";
}
}
namespace GameCore::Definition {
inline const char * PolicyModifierCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ModifierId, PolicyType FROM PolicyModifiers ORDER BY rowid";
}
}
