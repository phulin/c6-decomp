#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class AiList : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21dd600
    const char * GetListType() const;
    // XP2 declaration 0x21dd610
    const char * GetSystem() const;
    // XP2 declaration 0x21e8850
    void SetAgendaType(const char * agendaType);
    // XP2 declaration 0x21e88b0
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x21e8910
    void SetListType(const char * listType);
    // XP2 declaration 0x21e8930
    void SetMaxDifficulty(const char * maxDifficulty);
    // XP2 declaration 0x21e8990
    void SetMinDifficulty(const char * minDifficulty);
    // XP2 declaration 0x21e89f0
    void SetSystem(const char * system);
    // XP2 declaration 0x22214d0
    AiList();
    // XP2 declaration 0x22215a0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2278440
    // XP2 declaration 0x22784a0
    virtual ~AiList();
    // XP2 declaration 0x2282ee0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2282f60
    void SetMaxDifficultyReference(const GameCore::Definition::Difficulty * maxDifficultyReference);
    // XP2 declaration 0x2282f90
    void SetMinDifficultyReference(const GameCore::Definition::Difficulty * minDifficultyReference);
    // XP2 declaration 0x22a8f60
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231aac0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_ListType;  // 0x18
    String::Basic m_System;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_AgendaType;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_LeaderType;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_MaxDifficulty;  // 0x48
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_MinDifficulty;  // 0x58
    const GameCore::Definition::Difficulty * m_MaxDifficultyReference;  // 0x68
    const GameCore::Definition::Difficulty * m_MinDifficultyReference;  // 0x70
};

} // namespace xp2::GameCore::Definition
