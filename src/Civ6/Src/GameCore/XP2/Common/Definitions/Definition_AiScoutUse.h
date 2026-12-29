#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class AiScoutUse; }

namespace GameCore::Definition {

class AiScoutUseCollectionBuilder {
public:
    // XP2 declaration 0x21e8d30
    static GameCore::Definition::AiScoutUse * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8db0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8dc0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::AiScoutUse::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline uint32 GameCore::Definition::AiScoutUse::GetTypeHash() const {
    return m_ScoutUseTypeHash;
}
inline void GameCore::Definition::AiScoutUse::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::AiScoutUse::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void AiScoutUse::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * AiScoutUse::GetTypeName() const {
    return m_ScoutUseType.c_str();
}
}

// Linux XP2 RVA 0x210f9c0
inline int32 GameCore::Definition::AiScoutUse::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
