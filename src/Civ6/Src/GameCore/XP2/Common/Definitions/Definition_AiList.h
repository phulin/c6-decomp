#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Difficulty; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class AiList final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_ListType;
    ::String::Basic m_System;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_AgendaType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_LeaderType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_MaxDifficulty;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_MinDifficulty;
    const GameCore::Definition::Difficulty * m_MaxDifficultyReference;
    const GameCore::Definition::Difficulty * m_MinDifficultyReference;
public:
    // XP2 declaration 0x22214d0
    AiList() = default;
    // XP2 declaration 0x2278440
    // XP2 declaration 0x22784a0
    AiList(const GameCore::Definition::AiList &);
    AiList(GameCore::Definition::AiList &&);
    GameCore::Definition::AiList & operator=(const GameCore::Definition::AiList &);
    GameCore::Definition::AiList & operator=(GameCore::Definition::AiList &&);
    // XP2 declaration 0x2282ee0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22215a0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22a8f60
    void SetCollectionIndex(uint32 index);
    const char * GetAgendaType() const;
    // XP2 declaration 0x21e8850
    void SetAgendaType(const char * agendaType);
    const char * GetLeaderType() const;
    // XP2 declaration 0x21e88b0
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x21dd600
    const char * GetListType() const;
    // XP2 declaration 0x21e8910
    void SetListType(const char * listType);
    const char * GetMaxDifficulty() const;
    // XP2 declaration 0x21e8930
    void SetMaxDifficulty(const char * maxDifficulty);
    const char * GetMinDifficulty() const;
    // XP2 declaration 0x21e8990
    void SetMinDifficulty(const char * minDifficulty);
    // XP2 declaration 0x21dd610
    const char * GetSystem() const;
    // XP2 declaration 0x21e89f0
    void SetSystem(const char * system);
    const GameCore::Definition::Difficulty * GetMaxDifficultyReference() const;
    // XP2 declaration 0x2282f60
    void SetMaxDifficultyReference(const GameCore::Definition::Difficulty * maxDifficultyReference);
    const GameCore::Definition::Difficulty * GetMinDifficultyReference() const;
    // XP2 declaration 0x2282f90
    void SetMinDifficultyReference(const GameCore::Definition::Difficulty * minDifficultyReference);
    // XP2 declaration 0x231aac0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class AiList; }

namespace GameCore::Definition {

class AiListCollectionBuilder {
public:
    // XP2 declaration 0x21e8a10
    static GameCore::Definition::AiList * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8bb0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8bc0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::AiList::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::AiList::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::AiList::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const char * AiList::GetListType() const {
    return m_ListType.c_str();
}
}
namespace GameCore::Definition {
inline const char * AiList::GetSystem() const {
    return m_System.c_str();
}
}

namespace GameCore::Definition {
inline void AiList::SetMaxDifficultyReference(const GameCore::Definition::Difficulty * maxDifficultyReference) { m_MaxDifficultyReference = maxDifficultyReference; }
}
namespace GameCore::Definition {
inline void AiList::SetMinDifficultyReference(const GameCore::Definition::Difficulty * minDifficultyReference) { m_MinDifficultyReference = minDifficultyReference; }
}
namespace GameCore::Definition {
inline void AiList::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21e8bd0
void ResolveReferences_AiListMaxDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::AiListCollection & aiList, const GameCore::Definition::DifficultyCollection & difficultyDefinitions);
// XP2 declaration 0x21e8be0
void ResolveReferences_AiListMinDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::AiListCollection & aiList, const GameCore::Definition::DifficultyCollection & difficultyDefinitions);

} // namespace GameCore::Definition
