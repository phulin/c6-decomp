#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomAgendaEraTag; }

namespace GameCore::Definition {

class RandomAgendaEraTagCollectionBuilder {
public:
    // XP2 declaration 0x2207ff0
    static GameCore::Definition::RandomAgendaEraTag * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2208090
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22080a0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::RandomAgendaEraTag::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomAgendaEraTag::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void RandomAgendaEraTag::SetAgendaTag(const char * agendaTag) {
    if (agendaTag) {
        m_AgendaTag = agendaTag;
    } else {
        m_AgendaTag.Empty();
    }
}
}
namespace GameCore::Definition {
inline void RandomAgendaEraTag::SetEraType(const char * eraType) {
    if (eraType) {
        m_EraType = eraType;
    } else {
        m_EraType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void RandomAgendaEraTag::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * RandomAgendaEraTagCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomAgendaEraTags";
}
}
namespace GameCore::Definition {
inline const char * RandomAgendaEraTagCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaTag, EraType FROM RandomAgendaEraTags ORDER BY rowid";
}
}
