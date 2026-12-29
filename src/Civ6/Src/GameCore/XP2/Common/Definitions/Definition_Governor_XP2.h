#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Governor_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GovernorTypeHash;
    ::String::Basic m_GovernorType;
    bool m_AssignToMajor : 1;
public:
    // XP2 declaration 0x2237640
    Governor_XP2() = default;
    // XP2 declaration 0x227cb30
    // XP2 declaration 0x227cb60
    Governor_XP2(const GameCore::Definition::Governor_XP2 &);
    Governor_XP2(GameCore::Definition::Governor_XP2 &&);
    GameCore::Definition::Governor_XP2 & operator=(const GameCore::Definition::Governor_XP2 &);
    GameCore::Definition::Governor_XP2 & operator=(GameCore::Definition::Governor_XP2 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2237680
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d4880
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22d4db0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c530
    const char * GetTypeName() const;
    // XP2 declaration 0x2b0d840
    bool IsAssignToMajor() const;
    // XP2 declaration 0x2237690
    void SetIsAssignToMajor(bool assignToMajor);
    const char * GetGovernorType() const;
    uint32 GetGovernorTypeHash() const;
    // XP2 declaration 0x21fc100
    void SetGovernorType(const char * governorType);
    // XP2 declaration 0x231c500
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Governor_XP2; }

namespace GameCore::Definition {

class Governor_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21fc140
    static GameCore::Definition::Governor_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fc1e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fc1f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Governor_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Governor_XP2::SetIsAssignToMajor(bool assignToMajor) {
    this->m_AssignToMajor = assignToMajor;
}
inline void GameCore::Definition::Governor_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Governor_XP2::GetTypeHash() const {
    return m_GovernorTypeHash;
}
inline bool GameCore::Definition::Governor_XP2::IsAssignToMajor() const {
    return m_AssignToMajor;
}

namespace GameCore::Definition {
inline void Governor_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c530
inline const char * Governor_XP2::GetTypeName() const {
    return m_GovernorType.c_str();
}

} // namespace GameCore::Definition
