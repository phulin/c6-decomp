#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Agenda final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_AgendaTypeHash;
    ::String::Basic m_AgendaType;
    ::String::Basic m_Description;
    ::String::Basic m_Name;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_OperationList;
    GameCore::Definition::AgendaReferenceCollection m_FirstExclusions;
    GameCore::Definition::RandomAgendaReferenceCollection m_RandomAgendaCollection;
    GameCore::Definition::AgendaReferenceCollection m_SecondExclusions;
    GameCore::Definition::TraitReferenceCollection m_TraitCollection;
public:
    // XP2 declaration 0x2220790
    Agenda() = default;
    // XP2 declaration 0x2278180
    // XP2 declaration 0x22781f0
    Agenda(const GameCore::Definition::Agenda &);
    Agenda(GameCore::Definition::Agenda &&);
    GameCore::Definition::Agenda & operator=(const GameCore::Definition::Agenda &);
    GameCore::Definition::Agenda & operator=(GameCore::Definition::Agenda &&);
    // XP2 declaration 0x210b400
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2220850
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x21040b0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22a6e30
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2115210
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231a9c0
    const char * GetTypeName() const;
    // XP2 declaration 0x1fce7f0
    const char * GetAgendaType() const;
    uint32 GetAgendaTypeHash() const;
    // XP2 declaration 0x21e7f80
    void SetAgendaType(const char * agendaType);
    const char * GetDescription() const;
    // XP2 declaration 0x21e7fc0
    void SetDescription(const char * description);
    // XP2 declaration 0x26ae8e0
    const char * GetName() const;
    // XP2 declaration 0x21e7fe0
    void SetName(const char * name);
    // XP2 declaration 0x214f8a0
    const char * GetOperationList() const;
    // XP2 declaration 0x21e8000
    void SetOperationList(const char * operationList);
    // XP2 declaration 0x2b35380
    const GameCore::Definition::AgendaReferenceCollection & GetFirstExclusions() const;
    // XP2 declaration 0x2282510
    void SetFirstExclusions(GameCore::Definition::AgendaReferenceCollection && firstExclusions);
    // XP2 declaration 0x29fbb30
    const GameCore::Definition::RandomAgendaReferenceCollection & GetRandomAgendaCollection() const;
    // XP2 declaration 0x2282890
    void SetRandomAgendaCollection(GameCore::Definition::RandomAgendaReferenceCollection && randomAgendaCollection);
    // XP2 declaration 0x2b35390
    const GameCore::Definition::AgendaReferenceCollection & GetSecondExclusions() const;
    // XP2 declaration 0x2282950
    void SetSecondExclusions(GameCore::Definition::AgendaReferenceCollection && secondExclusions);
    // XP2 declaration 0x2915650
    const GameCore::Definition::TraitReferenceCollection & GetTraitCollection() const;
    // XP2 declaration 0x2282c40
    void SetTraitCollection(GameCore::Definition::TraitReferenceCollection && traitCollection);
    // XP2 declaration 0x231a990
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Agenda; }

namespace GameCore::Definition {

class AgendaCollectionBuilder {
public:
    // XP2 declaration 0x21e8060
    static GameCore::Definition::Agenda * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8180
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8190
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline int32 GameCore::Definition::Agenda::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline uint32 GameCore::Definition::Agenda::GetTypeHash() const {
    return m_AgendaTypeHash;
}
inline void GameCore::Definition::Agenda::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Agenda::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const char * Agenda::GetAgendaType() const { return m_AgendaType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Agenda::GetOperationList() const {
    return m_OperationList.IsValid() ? m_OperationList.Get().c_str() : nullptr;
}
}

namespace GameCore::Definition {
inline void Agenda::SetFirstExclusions(GameCore::Definition::AgendaReferenceCollection && firstExclusions) {
    m_FirstExclusions = std::move(firstExclusions);
}
}
namespace GameCore::Definition {
inline void Agenda::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Agenda::GetTypeName() const {
    return m_AgendaType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Agenda::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline const AgendaReferenceCollection & Agenda::GetFirstExclusions() const {
    return m_FirstExclusions;
}
}
namespace GameCore::Definition {
inline void Agenda::SetRandomAgendaCollection(RandomAgendaReferenceCollection && randomAgendaCollection) {
    m_RandomAgendaCollection = std::move(randomAgendaCollection);
}
}
namespace GameCore::Definition {
inline const AgendaReferenceCollection & Agenda::GetSecondExclusions() const {
    return m_SecondExclusions;
}
}
namespace GameCore::Definition {
inline void Agenda::SetSecondExclusions(AgendaReferenceCollection && secondExclusions) {
    m_SecondExclusions = std::move(secondExclusions);
}
}
namespace GameCore::Definition {
inline void Agenda::SetTraitCollection(TraitReferenceCollection && traitCollection) {
    m_TraitCollection = std::move(traitCollection);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x29fbb30
inline const RandomAgendaReferenceCollection& Agenda::GetRandomAgendaCollection() const {
    return m_RandomAgendaCollection;
}

// Linux XP2 RVA 0x21040b0
inline uint32 Agenda::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2915650
inline const TraitReferenceCollection & Agenda::GetTraitCollection() const {
    return m_TraitCollection;
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21e81a0
void ResolveReferences_AgendaFirstExclusions(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaCollection & agenda, const GameCore::Definition::AgendaCollection & agendaDefinitions);
// XP2 declaration 0x21e81b0
void ResolveReferences_AgendaRandomAgendaCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaCollection & agenda, const GameCore::Definition::RandomAgendaCollection & randomAgendaDefinitions);
// XP2 declaration 0x21e81c0
void ResolveReferences_AgendaSecondExclusions(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaCollection & agenda, const GameCore::Definition::AgendaCollection & agendaDefinitions);
// XP2 declaration 0x21e81d0
void ResolveReferences_AgendaTraitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaCollection & agenda, const GameCore::Definition::TraitCollection & traitDefinitions);

} // namespace GameCore::Definition
