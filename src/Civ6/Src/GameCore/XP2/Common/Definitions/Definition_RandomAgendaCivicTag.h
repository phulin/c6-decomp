#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class RandomAgendaCivicTag final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_AgendaTag;
    ::String::Basic m_CivicType;
public:
    // XP2 declaration 0x22445e0
    RandomAgendaCivicTag() = default;
    // XP2 declaration 0x227f170
    // XP2 declaration 0x227f1a0
    RandomAgendaCivicTag(const GameCore::Definition::RandomAgendaCivicTag &);
    RandomAgendaCivicTag(GameCore::Definition::RandomAgendaCivicTag &&);
    GameCore::Definition::RandomAgendaCivicTag & operator=(const GameCore::Definition::RandomAgendaCivicTag &);
    GameCore::Definition::RandomAgendaCivicTag & operator=(GameCore::Definition::RandomAgendaCivicTag &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2244640
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f71b0
    void SetCollectionIndex(uint32 index);
    const char * GetAgendaTag() const;
    // XP2 declaration 0x2207eb0
    void SetAgendaTag(const char * agendaTag);
    const char * GetCivicType() const;
    // XP2 declaration 0x2207ed0
    void SetCivicType(const char * civicType);
    // XP2 declaration 0x231d920
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomAgendaCivicTag; }

namespace GameCore::Definition {

class RandomAgendaCivicTagCollectionBuilder {
public:
    // XP2 declaration 0x2207ef0
    static GameCore::Definition::RandomAgendaCivicTag * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2207f90
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2207fa0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::RandomAgendaCivicTag::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomAgendaCivicTag::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void RandomAgendaCivicTag::SetAgendaTag(const char * agendaTag) {
    if (agendaTag) {
        m_AgendaTag = agendaTag;
    } else {
        m_AgendaTag.Empty();
    }
}
}
namespace GameCore::Definition {
inline void RandomAgendaCivicTag::SetCivicType(const char * civicType) {
    if (civicType) {
        m_CivicType = civicType;
    } else {
        m_CivicType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void RandomAgendaCivicTag::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * RandomAgendaCivicTagCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomAgendaCivicTags";
}
}
namespace GameCore::Definition {
inline const char * RandomAgendaCivicTagCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaTag, CivicType FROM RandomAgendaCivicTags ORDER BY rowid";
}
}
