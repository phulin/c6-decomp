#pragma once

#include <cstdint>

class AutoVariableString;
namespace GameCore { enum class PlayerTypes : int; }

namespace GameCore::Player {

struct ComponentID {
    std::int16_t owner = -1;
    std::int16_t type = -1;
    std::uint32_t id = UINT32_MAX;
    [[nodiscard]] std::int32_t GetPlayer() const noexcept;
    [[nodiscard]] std::int32_t GetOwner() const noexcept;
    [[nodiscard]] std::uint32_t GetID() const noexcept;
    void SetOwner(std::int32_t player) noexcept;
    void SetPlayer(std::int32_t player) noexcept;
    void SetID(std::uint32_t value) noexcept;
    void SetType(std::int32_t kind) noexcept;
    void Set(std::int32_t player, std::uint32_t value) noexcept;
    void Set(std::int32_t player, std::uint32_t value, std::int32_t kind) noexcept;
    void Reset() noexcept;
    [[nodiscard]] bool IsInvalid() const noexcept;
    [[nodiscard]] bool IsValid() const;
    bool operator==(const ComponentID& rhs) const;
    bool operator!=(const ComponentID& rhs) const;
    [[nodiscard]] std::int32_t GetType() const noexcept;
    [[nodiscard]] std::uint64_t GetBits() const noexcept;

public:
    // XP2 declaration 0x1fcd6d0
    GameCore::Player::ComponentID & Assign(const GameCore::Player::ComponentID & rhs);
    // XP2 declaration 0x1fd0e20
    static void Construct(uint64_t newBits);
    // XP2 declaration 0x1fe21f0
    static void Construct();
    // XP2 declaration 0x1fe4710
    // DWARF: ComponentID(GameCore::PlayerTypes playerID, uint objectID, GameCore::Player::ComponentID::Type eType);
    static void Construct(GameCore::PlayerTypes playerID, unsigned int objectID, int eType);
    // XP2 declaration 0x1ff8e80
    static void Construct(const GameCore::Player::ComponentID & rhs);
    // XP2 declaration 0x2697520
    static void Construct(const GameCore::Player::ComponentID * prhs);
    // XP2 declaration 0x2d56260
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
