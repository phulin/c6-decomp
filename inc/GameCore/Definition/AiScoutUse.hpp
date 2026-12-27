#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class AiScoutUse final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ScoutUseTypeHash;
    ::String::Basic m_ScoutUseType;
public:
    // XP2 declaration 0x2221810
    AiScoutUse() = default;
    // XP2 declaration 0x2278510
    // XP2 declaration 0x2278540
    virtual ~AiScoutUse();
    AiScoutUse(const GameCore::Definition::AiScoutUse &);
    AiScoutUse(GameCore::Definition::AiScoutUse &&);
    GameCore::Definition::AiScoutUse & operator=(const GameCore::Definition::AiScoutUse &);
    GameCore::Definition::AiScoutUse & operator=(GameCore::Definition::AiScoutUse &&);
    // XP2 declaration 0x210f9c0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2221850
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x210f9b0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22a9a90
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2151410
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ab80
    const char * GetTypeName() const;
    const char * GetScoutUseType() const;
    uint32 GetScoutUseTypeHash() const;
    // XP2 declaration 0x21e8cf0
    void SetScoutUseType(const char * scoutUseType);
    // XP2 declaration 0x231ab50
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
