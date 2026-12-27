#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class AgendaTrait final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_AgendaType;
    ::String::Basic m_TraitType;
public:
    // XP2 declaration 0x2221130
    AgendaTrait() = default;
    // XP2 declaration 0x2278340
    // XP2 declaration 0x2278370
    virtual ~AgendaTrait();
    AgendaTrait(const GameCore::Definition::AgendaTrait &);
    AgendaTrait(GameCore::Definition::AgendaTrait &&);
    GameCore::Definition::AgendaTrait & operator=(const GameCore::Definition::AgendaTrait &);
    GameCore::Definition::AgendaTrait & operator=(GameCore::Definition::AgendaTrait &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2221190
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22a8150
    void SetCollectionIndex(uint32 index);
    const char * GetAgendaType() const;
    // XP2 declaration 0x21e8410
    void SetAgendaType(const char * agendaType);
    const char * GetTraitType() const;
    // XP2 declaration 0x21e8430
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x231aa40
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
