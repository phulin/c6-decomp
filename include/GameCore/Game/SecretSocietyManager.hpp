#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Game/Components.hpp"
#include "GameCore/Map/IInstance.hpp"

#include <optional>

namespace GameCore::Game { struct DiplomaticRelations; }
namespace GameCore::Player { struct Governors; }
namespace Simulation::Governors { struct Rules; }
namespace GameCore::Governor { struct Instance; }
namespace Simulation::Initialization { struct Initializer; }
namespace GameCore::Unit { struct Instance; }
namespace GameCore::Map::Improvement { struct Yields; }

namespace Simulation::SecretSocieties {

using Components::Id;
using Components::Hash;
inline constexpr Hash capability = 0x3d643d2e;

struct Definition {
    Id governor = -1;
    Id city_state = 0, natural_wonder = 0, camp = 0, village = 0;
};

}

namespace GameCore::Game {

struct SecretSociety {
    SecretSociety();
    explicit SecretSociety(Simulation::SecretSocieties::Id);
    Simulation::SecretSocieties::Id type = -1, turn = -1;
    Simulation::PlotCoord location = Simulation::PlotCoord::Default();
    std::vector<Simulation::SecretSocieties::Id> members{}, aware{};

public:
    // XP2 declaration 0x2dcbf10
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2dce850
    void Destruct();
    // XP2 declaration 0x2dcf2c0
    static void Construct(GameCore::Game::SecretSociety &&);
    // XP2 declaration 0x2dcf4b0
    GameCore::Game::SecretSociety & Assign(GameCore::Game::SecretSociety &&);
    // XP2 declaration 0x2dd0610
    static void Construct(const GameCore::Game::SecretSociety &);
    // XP2 declaration 0x2dd0940
    GameCore::Game::SecretSociety & Assign(const GameCore::Game::SecretSociety &);
};

} // namespace GameCore::Game

namespace Simulation::SecretSocieties {

struct Notice {
    Hash type;
    Id recipient, society;
    Id other = -1;
    bool first = false;
    bool operator==(const Notice&) const = default;
};

}

namespace GameCore::Game {

struct SecretSocietyManager final : Simulation::Components::Component {
    SecretSocietyManager();
    ~SecretSocietyManager() override;
    SecretSocietyManager(const SecretSocietyManager&) = delete;
    SecretSocietyManager& operator=(const SecretSocietyManager&) = delete;
    static const SecretSocietyManager* Get(const Simulation::Components::Game&);
    static SecretSocietyManager* Edit(Simulation::Components::Game&);
    static void RegisterComponent(Simulation::Components::Game&, const char*, Simulation::Components::Factory);
    static std::unique_ptr<SecretSocietyManager> CreateComponent();

    std::uint64_t archive_id;
    // Borrow game and the live managers. Collection positions are type indices.
    Simulation::Initialization::Initializer* parent = nullptr;
    const DiplomaticRelations* relations = nullptr;
    const GameCore::Map::Improvement::Yields* plots = nullptr;
    const Simulation::Governors::Rules* rules = nullptr;
    std::array<GameCore::Player::Governors*, 64> governors{};
    std::vector<std::optional<Simulation::SecretSocieties::Definition>> definitions{};
    std::vector<SecretSociety> societies{};
    std::function<void(Simulation::SecretSocieties::Hash event, Simulation::SecretSocieties::Id player, Simulation::SecretSocieties::Id society)> report{};
    std::function<void(Simulation::SecretSocieties::Notice)> notify{};

    void Initialize() override;
    void Reset();
    void SubscribeToSignals();
    void Uninitialize() override;
    void UnsubscribeFromSignals();
    [[nodiscard]] const Simulation::Initialization::Initializer* GetParent() const;
    [[nodiscard]] Simulation::Initialization::Initializer* EditParent();
    [[nodiscard]] bool IsActive() const;
    [[nodiscard]] bool IsAllowedToUse(Simulation::SecretSocieties::Id player) const;
    [[nodiscard]] const SecretSociety* GetSociety(Simulation::SecretSocieties::Id type) const;
    [[nodiscard]] SecretSociety* EditSociety(Simulation::SecretSocieties::Id type);
    void CreateSociety(Simulation::SecretSocieties::Id type, Simulation::PlotCoord);
    [[nodiscard]] bool IsMember(Simulation::SecretSocieties::Id player, Simulation::SecretSocieties::Id type) const;
    [[nodiscard]] Simulation::SecretSocieties::Id GetSocietyMembership(Simulation::SecretSocieties::Id player) const;
    [[nodiscard]] bool IsMemberOfAnySociety(Simulation::SecretSocieties::Id player) const;
    [[nodiscard]] bool IsAware(Simulation::SecretSocieties::Id player, Simulation::SecretSocieties::Id type) const;
    [[nodiscard]] bool IsAwareOfAnySociety(Simulation::SecretSocieties::Id player) const;
    [[nodiscard]] Simulation::SecretSocieties::Id AreMembersOfSameSociety(Simulation::SecretSocieties::Id first, Simulation::SecretSocieties::Id second) const;
    [[nodiscard]] bool IsKnownMemberOfDifferentSociety(Simulation::SecretSocieties::Id first, Simulation::SecretSocieties::Id second) const;
    [[nodiscard]] Simulation::SecretSocieties::Id GetNumPlayersInSociety(Simulation::SecretSocieties::Id type) const;

    void AttemptDiscoverSociety(Simulation::SecretSocieties::Id player, Simulation::SecretSocieties::Id type, Simulation::PlotCoord, Simulation::SecretSocieties::Id base_chance);
    void DiscoverSociety(Simulation::SecretSocieties::Id player, Simulation::SecretSocieties::Id type, Simulation::PlotCoord);
    void JoinSociety(Simulation::SecretSocieties::Id player, Simulation::SecretSocieties::Id type);
    void LeaveSociety(Simulation::SecretSocieties::Id player, Simulation::SecretSocieties::Id type);
    void OnGovernorAppointed(const GameCore::Governor::Instance*);
    void OnGameEraChanged(Simulation::SecretSocieties::Id previous, Simulation::SecretSocieties::Id next);
    void OnFindWonder(Simulation::SecretSocieties::Id player, Simulation::SecretSocieties::Id feature, Simulation::PlotCoord);
    void OnImprovementDestroyedByUnit(Simulation::SecretSocieties::Id improvement, const GameCore::Unit::Instance*);
    void OnPlayerGaveInfluenceToken(Simulation::SecretSocieties::Id sender, Simulation::SecretSocieties::Id recipient, Simulation::SecretSocieties::Id delta, Simulation::SecretSocieties::Id previous, bool levy);
    void OnUnitTriggerGoodyHut(const GameCore::Unit::Instance*, Simulation::SecretSocieties::Id hut);
    void OnDiplomaticVisibilityChanged(const GameCore::Player::Instance*, const GameCore::Player::Instance*);

private:
    std::array<std::function<void()>, 7> handles_{};

public:
    // XP2 declaration 0x2dcc240
    void Destruct();
    // XP2 declaration 0x2dcc690
    void InitializeLogging();
    // XP2 declaration 0x2dccf70
    void LogEvent(GameCore::SecretSocietyTypes eSociety, String::Basic sEvent);
};

} // namespace GameCore::Game
