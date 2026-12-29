#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Era_XP1 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_EraTypeHash;
    int32 m_LiberatedEnvoys;
    GameCore::Optional<int> m_GameEraMaximumTurns;
    GameCore::Optional<int> m_GameEraMinimumTurns;
    ::String::Basic m_EraType;
public:
    // XP2 declaration 0x2232e80
    Era_XP1() = default;
    // XP2 declaration 0x227ba60
    // XP2 declaration 0x227ba90
    Era_XP1(const GameCore::Definition::Era_XP1 &);
    Era_XP1(GameCore::Definition::Era_XP1 &&);
    GameCore::Definition::Era_XP1 & operator=(const GameCore::Definition::Era_XP1 &);
    GameCore::Definition::Era_XP1 & operator=(GameCore::Definition::Era_XP1 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2232ed0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c8ca0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22c91d0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231be20
    const char * GetTypeName() const;
    const char * GetEraType() const;
    uint32 GetEraTypeHash() const;
    // XP2 declaration 0x21f7f40
    void SetEraType(const char * eraType);
    // XP2 declaration 0x299de10
    GameCore::Optional<int> GetGameEraMaximumTurns() const;
    // XP2 declaration 0x2232ee0
    void SetGameEraMaximumTurns(const GameCore::Optional<int> & gameEraMaximumTurns);
    // XP2 declaration 0x299ddf0
    GameCore::Optional<int> GetGameEraMinimumTurns() const;
    // XP2 declaration 0x2232ef0
    void SetGameEraMinimumTurns(const GameCore::Optional<int> & gameEraMinimumTurns);
    // XP2 declaration 0x2b25ae0
    int32 GetLiberatedEnvoys() const;
    // XP2 declaration 0x2232f00
    void SetLiberatedEnvoys(int32 liberatedEnvoys);
    // XP2 declaration 0x231bdf0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Era_XP1; }

namespace GameCore::Definition {

class Era_XP1CollectionBuilder {
public:
    // XP2 declaration 0x21f7f80
    static GameCore::Definition::Era_XP1 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f80f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f8100
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Era_XP1::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Era_XP1::SetLiberatedEnvoys(int32 liberatedEnvoys) {
    this->m_LiberatedEnvoys = liberatedEnvoys;
}
inline void GameCore::Definition::Era_XP1::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Era_XP1::GetTypeHash() const {
    return m_EraTypeHash;
}
inline int32 GameCore::Definition::Era_XP1::GetLiberatedEnvoys() const {
    return m_LiberatedEnvoys;
}

namespace GameCore::Definition {
inline void Era_XP1::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Era_XP1::GetGameEraMaximumTurns() const {
    return m_GameEraMaximumTurns;
}
}
namespace GameCore::Definition {
inline void Era_XP1::SetGameEraMaximumTurns(const GameCore::Optional<int> & gameEraMaximumTurns) {
    m_GameEraMaximumTurns = gameEraMaximumTurns;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Era_XP1::GetGameEraMinimumTurns() const {
    return m_GameEraMinimumTurns;
}
}
namespace GameCore::Definition {
inline void Era_XP1::SetGameEraMinimumTurns(const GameCore::Optional<int> & gameEraMinimumTurns) {
    m_GameEraMinimumTurns = gameEraMinimumTurns;
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231be20
inline const char * Era_XP1::GetTypeName() const {
    return m_EraType.c_str();
}

} // namespace GameCore::Definition
