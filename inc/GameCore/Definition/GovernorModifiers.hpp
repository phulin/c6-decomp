#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class GovernorModifiers final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_GovernorType;
    ::String::Basic m_ModifierId;
public:
    // XP2 declaration 0x2236c60
    GovernorModifiers() = default;
    // XP2 declaration 0x227c8a0
    // XP2 declaration 0x227c8d0
    virtual ~GovernorModifiers();
    GovernorModifiers(const GameCore::Definition::GovernorModifiers &);
    GovernorModifiers(GameCore::Definition::GovernorModifiers &&);
    GameCore::Definition::GovernorModifiers & operator=(const GameCore::Definition::GovernorModifiers &);
    GameCore::Definition::GovernorModifiers & operator=(GameCore::Definition::GovernorModifiers &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2236cc0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d58b0
    void SetCollectionIndex(uint32 index);
    const char * GetGovernorType() const;
    // XP2 declaration 0x21fb840
    void SetGovernorType(const char * governorType);
    const char * GetModifierId() const;
    // XP2 declaration 0x21fb860
    void SetModifierId(const char * modifierId);
    // XP2 declaration 0x231c5c0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
