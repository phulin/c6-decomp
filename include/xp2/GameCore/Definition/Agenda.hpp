#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Agenda : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x210b400
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x214f8a0
    const char * GetOperationList() const;
    // XP2 declaration 0x21e7f80
    void SetAgendaType(const char * agendaType);
    // XP2 declaration 0x21e7fc0
    void SetDescription(const char * description);
    // XP2 declaration 0x21e7fe0
    void SetName(const char * name);
    // XP2 declaration 0x21e8000
    void SetOperationList(const char * operationList);
    // XP2 declaration 0x2220790
    Agenda();
    // XP2 declaration 0x2220850
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2278180
    // XP2 declaration 0x22781f0
    virtual ~Agenda();
    // XP2 declaration 0x2282510
    void SetFirstExclusions(GameCore::Definition::AgendaReferenceCollection && firstExclusions);
    // XP2 declaration 0x2282890
    void SetRandomAgendaCollection(GameCore::Definition::RandomAgendaReferenceCollection && randomAgendaCollection);
    // XP2 declaration 0x2282950
    void SetSecondExclusions(GameCore::Definition::AgendaReferenceCollection && secondExclusions);
    // XP2 declaration 0x2282c40
    void SetTraitCollection(GameCore::Definition::TraitReferenceCollection && traitCollection);
    // XP2 declaration 0x22a6e30
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231a990
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231a9c0
    const char * GetTypeName() const;
    // XP2 declaration 0x26ae8e0
    const char * GetName() const;
    // XP2 declaration 0x2915650
    const GameCore::Definition::TraitReferenceCollection & GetTraitCollection() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_AgendaTypeHash;  // 0x18
    String::Basic m_AgendaType;  // 0x20
    String::Basic m_Description;  // 0x28
    String::Basic m_Name;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_OperationList;  // 0x38
    GameCore::Definition::AgendaReferenceCollection m_FirstExclusions;  // 0x48
    GameCore::Definition::RandomAgendaReferenceCollection m_RandomAgendaCollection;  // 0x60
    GameCore::Definition::AgendaReferenceCollection m_SecondExclusions;  // 0x78
    GameCore::Definition::TraitReferenceCollection m_TraitCollection;  // 0x90
};

} // namespace xp2::GameCore::Definition
