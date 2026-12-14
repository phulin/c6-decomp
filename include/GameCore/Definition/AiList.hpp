#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class AiList : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2282ee0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22215a0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22a8f60
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2282f60
    void SetMaxDifficultyReference(const Difficulty* maxDifficultyReference) { m_MaxDifficultyReference = maxDifficultyReference; }
    // Linux XP2 RVA 0x2282f90
    void SetMinDifficultyReference(const Difficulty* minDifficultyReference) { m_MinDifficultyReference = minDifficultyReference; }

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
    AiList();
    virtual ~AiList();
    // XP2 declaration 0x231aac0
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_ListType;  // 0x18
    std::string m_System;  // 0x20
    std::optional<std::string> m_AgendaType;  // 0x28
    std::optional<std::string> m_LeaderType;  // 0x38
    std::optional<std::string> m_MaxDifficulty;  // 0x48
    std::optional<std::string> m_MinDifficulty;  // 0x58
    const Difficulty* m_MaxDifficultyReference;  // 0x68
    const Difficulty* m_MinDifficultyReference;  // 0x70
};

} // namespace GameCore::Definition
