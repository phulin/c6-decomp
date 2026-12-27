#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Difficulty; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~AiList();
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
