#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Government_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GovernmentTypeHash;
    int32 m_Favor;
    ::String::Basic m_GovernmentType;
public:
    // XP2 declaration 0x22367f0
    Government_XP2() = default;
    // XP2 declaration 0x227c6f0
    // XP2 declaration 0x227c720
    Government_XP2(const GameCore::Definition::Government_XP2 &);
    Government_XP2(GameCore::Definition::Government_XP2 &&);
    GameCore::Definition::Government_XP2 & operator=(const GameCore::Definition::Government_XP2 &);
    GameCore::Definition::Government_XP2 & operator=(GameCore::Definition::Government_XP2 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2236830
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d1fe0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21d6fc0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c3a0
    const char * GetTypeName() const;
    // XP2 declaration 0x21d5bf0
    int32 GetFavor() const;
    // XP2 declaration 0x2236840
    void SetFavor(int32 favor);
    const char * GetGovernmentType() const;
    uint32 GetGovernmentTypeHash() const;
    // XP2 declaration 0x21fb2e0
    void SetGovernmentType(const char * governmentType);
    // XP2 declaration 0x231c370
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Government_XP2; }

namespace GameCore::Definition {

class Government_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21fb320
    static GameCore::Definition::Government_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fb3c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fb3d0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::Government_XP2::GetTypeHash() const {
    return m_GovernmentTypeHash;
}
inline void GameCore::Definition::Government_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Government_XP2::SetFavor(int32 favor) {
    this->m_Favor = favor;
}
inline void GameCore::Definition::Government_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void Government_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

// Linux XP2 RVA 0x21d5bf0
inline int32 GameCore::Definition::Government_XP2::GetFavor() const {
    return m_Favor;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c3a0
inline const char * Government_XP2::GetTypeName() const {
    return m_GovernmentType.c_str();
}

} // namespace GameCore::Definition
