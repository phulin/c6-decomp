#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Agenda : public IProperties {
    std::int32_t m_DatabaseRowId{};

public:
    std::string m_Description{};
    std::string m_Name{};
    std::optional<std::string> m_OperationList{};

    TraitReferenceCollection m_TraitCollection{};

    // Linux XP2 RVA 0x22a6e30
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2282890
    void SetRandomAgendaCollection(RandomAgendaReferenceCollection&& randomAgendaCollection) { m_RandomAgendaCollection = std::move(randomAgendaCollection); }
    // Linux XP2 RVA 0x2282950
    void SetSecondExclusions(AgendaReferenceCollection&& secondExclusions) { m_SecondExclusions = std::move(secondExclusions); }
    // Linux XP2 RVA 0x2915650
    [[nodiscard]] const TraitReferenceCollection& GetTraitCollection() const { return m_TraitCollection; }
    // Linux XP2 RVA 0x2282c40
    void SetTraitCollection(TraitReferenceCollection&& traitCollection) { m_TraitCollection = std::move(traitCollection); }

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
    int32_t GetDatabaseRowId() const;
    const char * GetOperationList() const;
    void SetAgendaType(const char * agendaType);
    void SetDescription(const char * description);
    void SetName(const char * name);
    void SetOperationList(const char * operationList);
    // XP2 declaration 0x2220790
    static void Construct();
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2278180
    // XP2 declaration 0x22781f0
    void Destruct();
    void SetFirstExclusions(GameCore::Definition::AgendaReferenceCollection && firstExclusions);
    // XP2 declaration 0x231a990
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetName() const;
};
}
