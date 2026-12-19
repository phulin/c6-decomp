#pragma once

#include "XP2/Types.hpp"

#include <cstdint>
#include <memory>
#include <optional>
#include <string>

namespace GameCore::Definition {

// Linux XP2 RVA 0x2273130 (implicit default constructor)
struct TurnSegment {
    static constexpr std::uint32_t single_player = 0xf980657b;
    std::uint32_t hash = single_player;
    bool strategic = true, tactical = true, unready = true;
    std::int32_t base = 30, per_city = 10, per_unit = 5;
    std::optional<std::string> name{};
    [[nodiscard]] const char* GetName() const;
    std::uint32_t collection_index = 0;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    [[nodiscard]] std::uint32_t GetTurnSegmentTypeHash() const;
    [[nodiscard]] std::int32_t GetTimeLimit_Base() const;
    [[nodiscard]] std::int32_t GetTimeLimit_PerCity() const;
    [[nodiscard]] std::int32_t GetTimeLimit_PerUnit() const;
    [[nodiscard]] bool IsAllowStrategicCommands() const;
    [[nodiscard]] bool IsAllowTacticalCommands() const;
    [[nodiscard]] bool IsAllowTurnUnready() const;
    bool operator==(const TurnSegment&) const = default;

public:
    void SetName(const char* value);
    void SetSound(const char* value);
    void SetTurnSegmentType(const char * turnSegmentType);
    // Linux XP2 RVA 0x2281080
    // Linux XP2 RVA 0x22810c0
    ~TurnSegment() = default;
    void SetDatabaseRowId(std::int32_t value);
    void SetIsAllowStrategicCommands(bool value);
    void SetIsAllowTacticalCommands(bool value);
    void SetIsAllowTurnUnready(bool value);
    void SetTimeLimit_Base(std::int32_t value);
    void SetTimeLimit_PerCity(std::int32_t value);
    void SetTimeLimit_PerUnit(std::int32_t value);
    void SetCollectionIndex(std::uint32_t value);
    std::string m_TurnSegmentType{};
    std::shared_ptr<GameCore::Definition::IProperties> definition_properties{};
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    std::int32_t GetDatabaseRowId() const;
    const char* GetSound() const;

    std::int32_t database_row_id{};
    std::optional<std::string> sound{};
};

// Linux XP2 RVA 0x2272e60 (implicit default constructor)
struct TurnPhase {
    static constexpr std::uint32_t sequential = 0x5681fb60, simultaneous = 0xfd4af2d1,
                                   dynamic = 0xbe9088c4;
    std::uint32_t mode = sequential;
    std::uint32_t segment_type = TurnSegment::single_player;
    std::optional<TurnSegment> segment = TurnSegment{};
    static constexpr std::uint32_t local = 0x2a45183d;
    std::uint32_t type = local;
    std::int32_t order = 0;
    [[nodiscard]] std::uint32_t GetTurnPhaseTypeHash() const;
    [[nodiscard]] std::uint32_t GetTurnModeHash() const;
    [[nodiscard]] std::int32_t GetPhaseOrder() const;
    [[nodiscard]] std::uint32_t GetActiveSegmentTypeHash() const;
    [[nodiscard]] const TurnSegment* GetActiveSegment() const;
    bool operator==(const TurnPhase&) const = default;

public:
    void SetActiveSegmentType(const char* value);
    void SetInactiveSegmentType(const char* value);
    void SetTurnMode(const char* value);
    void SetTurnPhaseType(const char* value);
    // Linux XP2 RVA 0x2281020
    // Linux XP2 RVA 0x2281060
    ~TurnPhase() = default;
    void SetDatabaseRowId(std::int32_t value);
    void SetID(const std::optional<int>& value);
    void SetPhaseOrder(std::int32_t value);
    void SetCollectionIndex(std::uint32_t value);
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    std::int32_t GetDatabaseRowId() const;
    void SetActiveSegment(const GameCore::Definition::TurnSegment * activeSegment);
    const GameCore::Definition::TurnSegment* inactive_segment{};
    void SetInactiveSegment(const GameCore::Definition::TurnSegment * inactiveSegment);

    std::int32_t database_row_id{};
    std::string active_segment_type{};
    std::optional<int> id{};
    std::optional<std::string> inactive_segment_type{};
    std::uint32_t inactive_segment_type_hash{};
    std::string turn_mode{};
    std::string turn_phase_type{};
    std::uint32_t collection_index{};
};

} // namespace GameCore::Definition
