#pragma once

#include "GameCore/Player/IInstance.hpp"
#include "GameCore/Player/Manager.hpp"

#include <array>
#include <vector>

namespace Simulation::Initialization { struct Initializer; struct PlayerStorage; }

namespace Simulation::Components {

struct PlayerSlot;
struct PlayerManager : GameCore::Player::Manager {
    PlayerManager();
    ~PlayerManager();
    PlayerSlot* slot = nullptr;
    std::shared_ptr<Initialization::PlayerStorage> storage;
    void Bind(Initialization::Initializer&);
    std::array<GameCore::Player::IInstance,65> roster;
    std::vector<GameCore::Player::Manager::PlayerComponentEntry> entries;
    std::vector<GameCore::Player::Manager::AIPlayerComponentEntry> ai_entries;
    Hash bonuses_index = UINT32_MAX, governors_index = UINT32_MAX, congress_index = UINT32_MAX;
    Hash ai_governors_index = 0; // XP2 registers this as the first player AI component.
    Hash allocated = 0; // Ordinary players only.
    Hash RegisterComponent(const char*, GameCore::Player::CreateComponentFunc);
    Hash RegisterAIComponent(const char*, GameCore::Player::CreateAIComponentFunc);
    void CreateComponents();
};

// The original singleton belongs to one game here. Installing a different
// manager releases the old one. Passing the current pointer leaves it alive.
struct PlayerSlot {
    ~PlayerSlot();
    PlayerSlot() = default;
    PlayerSlot(const PlayerSlot&) = delete;
    PlayerSlot& operator=(const PlayerSlot&) = delete;
private:
    friend struct PlayerManager;
    PlayerManager* current = nullptr;
public:
    [[nodiscard]] bool HasInstance() const noexcept;
    void SetInstance(PlayerManager* owned);
    [[nodiscard]] PlayerManager* GetInstance() const;
    [[nodiscard]] const PlayerManager* Get() const;
    [[nodiscard]] PlayerManager* EditInstance();
    [[nodiscard]] PlayerManager* Edit();
};

} // namespace Simulation::Components
