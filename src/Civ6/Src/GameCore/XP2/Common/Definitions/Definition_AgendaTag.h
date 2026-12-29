#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class AgendaTag; }

namespace GameCore::Definition {

class AgendaTagCollectionBuilder {
public:
    // XP2 declaration 0x21e8360
    static GameCore::Definition::AgendaTag * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e83e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e83f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
inline void GameCore::Definition::AgendaTag::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::AgendaTag::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::AgendaTag::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::AgendaTag::GetTypeHash() const {
    return m_AgendaTagTypeHash;
}

namespace GameCore::Definition {
inline void AgendaTag::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline void AgendaTag::SetRandomAgendaCollection(AgendaReferenceCollection && randomAgendaCollection) {
    m_RandomAgendaCollection = std::move(randomAgendaCollection);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x29fbb00
inline const AgendaReferenceCollection& AgendaTag::GetRandomAgendaCollection() const {
    return m_RandomAgendaCollection;
}

// Linux XP2 RVA 0x231aa10
inline const char * AgendaTag::GetTypeName() const {
    return m_AgendaTagType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21e8400
void ResolveReferences_AgendaTagRandomAgendaCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaTagCollection & agendaTag, const GameCore::Definition::AgendaCollection & agendaDefinitions);

} // namespace GameCore::Definition
