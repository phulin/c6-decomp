#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~RandomAgendaCivicTag();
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
