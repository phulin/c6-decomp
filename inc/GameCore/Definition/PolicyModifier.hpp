#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~PolicyModifier();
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
