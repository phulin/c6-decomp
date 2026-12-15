#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class AiList : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetMaxDifficultyReference(const Difficulty* maxDifficultyReference);
    void SetMinDifficultyReference(const Difficulty* minDifficultyReference);

    const char * GetListType() const;
    const char * GetSystem() const;
    void SetAgendaType(const char * agendaType);
    void SetLeaderType(const char * leaderType);
    void SetListType(const char * listType);
    void SetMaxDifficulty(const char * maxDifficulty);
    void SetMinDifficulty(const char * minDifficulty);
    void SetSystem(const char * system);
    AiList();
    virtual ~AiList();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

    [[nodiscard]] const Difficulty* max_difficulty_reference() const;
    [[nodiscard]] const Difficulty* min_difficulty_reference() const;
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
