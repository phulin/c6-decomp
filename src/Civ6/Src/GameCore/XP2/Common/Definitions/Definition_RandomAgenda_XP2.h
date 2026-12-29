#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Agenda; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomAgenda_XP2; }

namespace GameCore::Definition {

class RandomAgenda_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2208410
    static GameCore::Definition::RandomAgenda_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22084e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22084f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::RandomAgenda_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomAgenda_XP2::SetIsRequiresReligion(bool requiresReligion) {
    this->m_RequiresReligion = requiresReligion;
}
inline int32 GameCore::Definition::RandomAgenda_XP2::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::RandomAgenda_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::RandomAgenda_XP2::GetTypeHash() const {
    return m_AgendaTypeHash;
}

namespace GameCore::Definition {
inline void RandomAgenda_XP2::SetAgendaReference(const GameCore::Definition::Agenda * agendaReference) { m_AgendaReference = agendaReference; }
}
namespace GameCore::Definition {
inline void RandomAgenda_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline void RandomAgenda_XP2::SetRandomAgendaCollection(RandomAgendaReferenceCollection && randomAgendaCollection) {
    m_RandomAgendaCollection = std::move(randomAgendaCollection);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x29fbbf0
inline bool RandomAgenda_XP2::IsRequiresReligion() const {
    return m_RequiresReligion;
}

// Linux XP2 RVA 0x231d8f0
inline const char * RandomAgenda_XP2::GetTypeName() const {
    return m_AgendaType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x2208500
void ResolveReferences_RandomAgenda_XP2AgendaReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgenda_XP2Collection & randomAgenda_XP2, const GameCore::Definition::AgendaCollection & agendaDefinitions);
// XP2 declaration 0x2208510
void ResolveReferences_RandomAgenda_XP2RandomAgendaCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgenda_XP2Collection & randomAgenda_XP2, const GameCore::Definition::RandomAgendaCollection & randomAgendaDefinitions);

} // namespace GameCore::Definition
