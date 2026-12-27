#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class RandomAgendaEraTag final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_AgendaTag;
    ::String::Basic m_EraType;
public:
    // XP2 declaration 0x2244650
    RandomAgendaEraTag() = default;
    // XP2 declaration 0x227f1c0
    // XP2 declaration 0x227f1f0
    virtual ~RandomAgendaEraTag();
    RandomAgendaEraTag(const GameCore::Definition::RandomAgendaEraTag &);
    RandomAgendaEraTag(GameCore::Definition::RandomAgendaEraTag &&);
    GameCore::Definition::RandomAgendaEraTag & operator=(const GameCore::Definition::RandomAgendaEraTag &);
    GameCore::Definition::RandomAgendaEraTag & operator=(GameCore::Definition::RandomAgendaEraTag &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22446b0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f74b0
    void SetCollectionIndex(uint32 index);
    const char * GetAgendaTag() const;
    // XP2 declaration 0x2207fb0
    void SetAgendaTag(const char * agendaTag);
    const char * GetEraType() const;
    // XP2 declaration 0x2207fd0
    void SetEraType(const char * eraType);
    // XP2 declaration 0x231d950
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
