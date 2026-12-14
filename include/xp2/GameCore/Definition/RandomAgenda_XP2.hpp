#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class RandomAgenda_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22083b0
    void SetAgendaTag(const char * agendaTag);
    // XP2 declaration 0x22083d0
    void SetAgendaType(const char * agendaType);
    // XP2 declaration 0x2244e40
    RandomAgenda_XP2();
    // XP2 declaration 0x2244eb0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2244ec0
    void SetIsRequiresReligion(bool requiresReligion);
    // XP2 declaration 0x227f310
    // XP2 declaration 0x227f350
    virtual ~RandomAgenda_XP2();
    // XP2 declaration 0x229c760
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229c780
    void SetAgendaReference(const GameCore::Definition::Agenda * agendaReference);
    // XP2 declaration 0x229c7b0
    void SetRandomAgendaCollection(GameCore::Definition::RandomAgendaReferenceCollection && randomAgendaCollection);
    // XP2 declaration 0x22f69a0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d8c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d8f0
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_AgendaTypeHash;  // 0x18
    String::Basic m_AgendaTag;  // 0x20
    String::Basic m_AgendaType;  // 0x28
    bool m_RequiresReligion;  // 0x30
    const GameCore::Definition::Agenda * m_AgendaReference;  // 0x38
    GameCore::Definition::RandomAgendaReferenceCollection m_RandomAgendaCollection;  // 0x40
};

} // namespace xp2::GameCore::Definition
