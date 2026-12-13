#pragma once

#include "c6/game_components.hpp"
#include "c6/geometry.hpp"

#include <optional>

namespace c6::diplomacy { struct DiplomaticRelations; }
namespace c6::governors { struct Governors; struct Rules; struct Instance; }
namespace c6::initialization { struct Initializer; struct StartingUnit; }
namespace c6::plot_yield { struct Rules; }

namespace c6::secret_societies {

using components::Id;
using components::Hash;
inline constexpr Hash capability = 0x3d643d2e;

struct Definition {
    Id governor = -1;
    Id city_state = 0, natural_wonder = 0, camp = 0, village = 0;
};

struct SecretSociety {
    SecretSociety();
    explicit SecretSociety(Id);
    Id type = -1, turn = -1;
    PlotCoord location = PlotCoord::Default();
    std::vector<Id> members{}, aware{};

#if 0 // XP2 scaffold
// GameCore::Game::SecretSociety
public:
    // XP2 declaration 0x2dce850
    ~SecretSociety();
    // XP2 declaration 0x2dcf2c0
    SecretSociety(GameCore::Game::SecretSociety &&);
    // XP2 declaration 0x2dcf4b0
    GameCore::Game::SecretSociety & operator=(GameCore::Game::SecretSociety &&);
    // XP2 declaration 0x2dd0610
    SecretSociety(const GameCore::Game::SecretSociety &);
    // XP2 declaration 0x2dd0940
    GameCore::Game::SecretSociety & operator=(const GameCore::Game::SecretSociety &);
    // XP2 declaration 0x2dcbf10
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct Notice {
    Hash type;
    Id recipient, society;
    Id other = -1;
    bool first = false;
    bool operator==(const Notice&) const = default;
};

struct Manager final : components::Component {
    Manager();
    ~Manager() override;
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;
    static const Manager* Get(const components::Game&);
    static Manager* Edit(components::Game&);
    static void RegisterComponent(components::Game&, const char*, components::Factory);
    static std::unique_ptr<Manager> CreateComponent();

    std::uint64_t archive_id;
    // Borrow game and the live managers. Collection positions are type indices.
    initialization::Initializer* parent = nullptr;
    const diplomacy::DiplomaticRelations* relations = nullptr;
    const plot_yield::Rules* plots = nullptr;
    const governors::Rules* rules = nullptr;
    std::array<governors::Governors*, 64> governors{};
    std::vector<std::optional<Definition>> definitions{};
    std::vector<SecretSociety> societies{};
    std::function<void(Hash event, Id player, Id society)> report{};
    std::function<void(Notice)> notify{};

    void Initialize() override;
    void Reset();
    void SubscribeToSignals();
    void Uninitialize() override;
    void UnsubscribeFromSignals();
    [[nodiscard]] const initialization::Initializer* GetParent() const;
    [[nodiscard]] initialization::Initializer* EditParent();
    [[nodiscard]] bool IsActive() const;
    [[nodiscard]] bool IsAllowedToUse(Id player) const;
    [[nodiscard]] const SecretSociety* GetSociety(Id type) const;
    [[nodiscard]] SecretSociety* EditSociety(Id type);
    void CreateSociety(Id type, PlotCoord);
    [[nodiscard]] bool IsMember(Id player, Id type) const;
    [[nodiscard]] Id GetSocietyMembership(Id player) const;
    [[nodiscard]] bool IsMemberOfAnySociety(Id player) const;
    [[nodiscard]] bool IsAware(Id player, Id type) const;
    [[nodiscard]] bool IsAwareOfAnySociety(Id player) const;
    [[nodiscard]] Id AreMembersOfSameSociety(Id first, Id second) const;
    [[nodiscard]] bool IsKnownMemberOfDifferentSociety(Id first, Id second) const;
    [[nodiscard]] Id GetNumPlayersInSociety(Id type) const;

    void AttemptDiscoverSociety(Id player, Id type, PlotCoord, Id base_chance);
    void DiscoverSociety(Id player, Id type, PlotCoord);
    void JoinSociety(Id player, Id type);
    void LeaveSociety(Id player, Id type);
    void OnGovernorAppointed(const governors::Instance*);
    void OnGameEraChanged(Id previous, Id next);
    void OnFindWonder(Id player, Id feature, PlotCoord);
    void OnImprovementDestroyedByUnit(Id improvement, const initialization::StartingUnit*);
    void OnPlayerGaveInfluenceToken(Id sender, Id recipient, Id delta, Id previous, bool levy);
    void OnUnitTriggerGoodyHut(const initialization::StartingUnit*, Id hut);
    void OnDiplomaticVisibilityChanged(const initialization::Player*, const initialization::Player*);

private:
    std::array<std::function<void()>, 7> handles_{};

#if 0 // XP2 scaffold
// GameCore::Game::SecretSocietyManager
public:
    // XP2 declaration 0x2dcc240
    virtual ~Manager();  // virtual slot 0
    // No separate body
    Manager(const GameCore::Game::SecretSocietyManager &);
    // No separate body
    GameCore::Game::SecretSocietyManager & operator=(const GameCore::Game::SecretSocietyManager &);
private:
    // XP2 declaration 0x2dcc690
    void InitializeLogging();
    // XP2 declaration 0x2dccf70
    void LogEvent(GameCore::SecretSocietyTypes eSociety, String::Basic sEvent);
#endif // XP2 scaffold
};

} // namespace c6::secret_societies
