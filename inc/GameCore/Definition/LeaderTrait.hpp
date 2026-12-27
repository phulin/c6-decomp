#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class LeaderTrait final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_LeaderType;
    ::String::Basic m_TraitType;
public:
    // XP2 declaration 0x223e040
    LeaderTrait() = default;
    // XP2 declaration 0x227dc30
    // XP2 declaration 0x227dc60
    virtual ~LeaderTrait();
    LeaderTrait(const GameCore::Definition::LeaderTrait &);
    LeaderTrait(GameCore::Definition::LeaderTrait &&);
    GameCore::Definition::LeaderTrait & operator=(const GameCore::Definition::LeaderTrait &);
    GameCore::Definition::LeaderTrait & operator=(GameCore::Definition::LeaderTrait &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223e0a0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e32a0
    void SetCollectionIndex(uint32 index);
    const char * GetLeaderType() const;
    // XP2 declaration 0x22016b0
    void SetLeaderType(const char * leaderType);
    const char * GetTraitType() const;
    // XP2 declaration 0x22016d0
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x231cd50
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
