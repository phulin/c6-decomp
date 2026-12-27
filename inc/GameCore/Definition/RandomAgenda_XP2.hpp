#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Agenda; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/RandomAgendaReferenceCollection.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class RandomAgenda_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_AgendaTypeHash;
    ::String::Basic m_AgendaTag;
    ::String::Basic m_AgendaType;
    bool m_RequiresReligion : 1;
    const GameCore::Definition::Agenda * m_AgendaReference;
    GameCore::Definition::RandomAgendaReferenceCollection m_RandomAgendaCollection;
public:
    // XP2 declaration 0x2244e40
    RandomAgenda_XP2() = default;
    // XP2 declaration 0x227f310
    // XP2 declaration 0x227f350
    virtual ~RandomAgenda_XP2();
    RandomAgenda_XP2(const GameCore::Definition::RandomAgenda_XP2 &);
    RandomAgenda_XP2(GameCore::Definition::RandomAgenda_XP2 &&);
    GameCore::Definition::RandomAgenda_XP2 & operator=(const GameCore::Definition::RandomAgenda_XP2 &);
    GameCore::Definition::RandomAgenda_XP2 & operator=(GameCore::Definition::RandomAgenda_XP2 &&);
    // XP2 declaration 0x229c760
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2244eb0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f69a0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22f6ed0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d8f0
    const char * GetTypeName() const;
    const char * GetAgendaTag() const;
    // XP2 declaration 0x22083b0
    void SetAgendaTag(const char * agendaTag);
    const char * GetAgendaType() const;
    uint32 GetAgendaTypeHash() const;
    // XP2 declaration 0x22083d0
    void SetAgendaType(const char * agendaType);
    // XP2 declaration 0x29fbbf0
    bool IsRequiresReligion() const;
    // XP2 declaration 0x2244ec0
    void SetIsRequiresReligion(bool requiresReligion);
    const GameCore::Definition::Agenda * GetAgendaReference() const;
    // XP2 declaration 0x229c780
    void SetAgendaReference(const GameCore::Definition::Agenda * agendaReference);
    const GameCore::Definition::RandomAgendaReferenceCollection & GetRandomAgendaCollection() const;
    // XP2 declaration 0x229c7b0
    void SetRandomAgendaCollection(GameCore::Definition::RandomAgendaReferenceCollection && randomAgendaCollection);
    // XP2 declaration 0x231d8c0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
