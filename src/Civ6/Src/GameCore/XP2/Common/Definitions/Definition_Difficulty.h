#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Difficulty final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_DifficultyTypeHash;
    ::String::Basic m_DifficultyType;
    ::String::Basic m_Name;
public:
    // XP2 declaration 0x222b7e0
    Difficulty() = default;
    // XP2 declaration 0x227a5e0
    // XP2 declaration 0x227a610
    Difficulty(const GameCore::Definition::Difficulty &);
    Difficulty(GameCore::Definition::Difficulty &&);
    GameCore::Definition::Difficulty & operator=(const GameCore::Definition::Difficulty &);
    GameCore::Definition::Difficulty & operator=(GameCore::Definition::Difficulty &&);
    // XP2 declaration 0x2282f50
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222b840
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20e9eb0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22bd380
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20e9360
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b7b0
    const char * GetTypeName() const;
    // XP2 declaration 0x26db250
    const char * GetDifficultyType() const;
    uint32 GetDifficultyTypeHash() const;
    // XP2 declaration 0x21f2280
    void SetDifficultyType(const char * difficultyType);
    // XP2 declaration 0x295c0a0
    const char * GetName() const;
    // XP2 declaration 0x21f22c0
    void SetName(const char * name);
    // XP2 declaration 0x231b780
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Difficulty; }

namespace GameCore::Definition {

class DifficultyCollectionBuilder {
public:
    // XP2 declaration 0x21f22e0
    static GameCore::Definition::Difficulty * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f2380
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f2390
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::Difficulty::GetTypeHash() const {
    return m_DifficultyTypeHash;
}
inline uint32 GameCore::Definition::Difficulty::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::Difficulty::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::Difficulty::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Difficulty::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void Difficulty::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Difficulty::GetTypeName() const { return m_DifficultyType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Difficulty::GetDifficultyType() const {
    return m_DifficultyType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Difficulty::GetName() const {
    return m_Name.c_str();
}
}
