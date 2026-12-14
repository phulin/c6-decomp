#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Agenda : public IProperties {
public:
    std::string m_AgendaType{};
    DefinitionReferenceCollection<Agenda> m_FirstExclusions{};
    DefinitionReferenceCollection<RandomAgenda> m_RandomAgendaCollection{};
    DefinitionReferenceCollection<Agenda> m_SecondExclusions{};

    // Linux XP2 RVA 0x1fce7f0
    [[nodiscard]] const char* GetAgendaType() const { return m_AgendaType.c_str(); }
    // Linux XP2 RVA 0x2b35380
    [[nodiscard]] const DefinitionReferenceCollection<Agenda>& GetFirstExclusions() const { return m_FirstExclusions; }
    // Linux XP2 RVA 0x29fbb30
    [[nodiscard]] const DefinitionReferenceCollection<RandomAgenda>& GetRandomAgendaCollection() const { return m_RandomAgendaCollection; }
    // Linux XP2 RVA 0x2b35390
    [[nodiscard]] const DefinitionReferenceCollection<Agenda>& GetSecondExclusions() const { return m_SecondExclusions; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_AgendaTypeHash{};

    // Linux XP2 RVA 0x21040b0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2115210
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_AgendaTypeHash; }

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
    static void Construct();
    // XP2 declaration 0x2220850
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2278180
    // XP2 declaration 0x22781f0
    void Destruct();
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
};
}
