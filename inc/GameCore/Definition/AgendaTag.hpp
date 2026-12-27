#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/AgendaReferenceCollection.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class AgendaTag final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_AgendaTagTypeHash;
    ::String::Basic m_AgendaTagType;
    GameCore::Definition::AgendaReferenceCollection m_RandomAgendaCollection;
public:
    // XP2 declaration 0x2220fa0
    AgendaTag() = default;
    // XP2 declaration 0x22782f0
    // XP2 declaration 0x2278320
    virtual ~AgendaTag();
    AgendaTag(const GameCore::Definition::AgendaTag &);
    AgendaTag(GameCore::Definition::AgendaTag &&);
    GameCore::Definition::AgendaTag & operator=(const GameCore::Definition::AgendaTag &);
    GameCore::Definition::AgendaTag & operator=(GameCore::Definition::AgendaTag &&);
    // XP2 declaration 0x2282e00
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2220ff0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22a7940
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22a7e70
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231aa10
    const char * GetTypeName() const;
    const char * GetAgendaTagType() const;
    uint32 GetAgendaTagTypeHash() const;
    // XP2 declaration 0x21e8320
    void SetAgendaTagType(const char * agendaTagType);
    // XP2 declaration 0x29fbb00
    const GameCore::Definition::AgendaReferenceCollection & GetRandomAgendaCollection() const;
    // XP2 declaration 0x2282e20
    void SetRandomAgendaCollection(GameCore::Definition::AgendaReferenceCollection && randomAgendaCollection);
    // XP2 declaration 0x231a9e0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
