#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Player.hpp"
#include "GameEffects/Requirements/GameClimateLevelAtLeast.hpp"
#include "GameEffects/Requirements/GameTurnAtLeast.hpp"
#include "GameEffects/Requirements/GameEraAtLeast.hpp"

#include <map>

namespace GameEffects { class RequirementSystem; }
namespace GameCore::Map::Improvement { struct Yields; }

namespace Simulation::Requirements {

struct GameArguments {
    std::int32_t era = -1, feature = -1;
    std::string owner_level{}, opponent_level{}, trait{};
};

struct GameConditions {
    PlayerQueries players;
    const GameCore::Game::Eras& eras;
    const GameCore::Map::Improvement::Yields& plots;
    std::map<std::uint32_t, std::int32_t> trait_indices{};
    std::map<std::uint32_t, std::string> leader_sex{};
    Signal<std::int32_t, std::int32_t> era_changed{};
    std::function<GameArguments(const Parameters&)> arguments{};

    Signal<> turn_incremented{}, turn_started{};
    Signal<std::int32_t, std::int32_t, std::int32_t> player_era_changed{};
    std::function<std::int32_t()> climate_level{};

    GameArguments Arguments(const Parameters&) const;
    std::optional<std::int32_t> Chronology(std::int32_t era) const;
    bool HasTrait(std::int32_t player, const std::string& trait, bool stop_on_match) const;
    bool Register(GameEffects::RequirementSystem&, std::uint32_t type, std::string_view name);
};

class GameRequirement : public PlayerRequirement {
public:
    explicit GameRequirement(GameConditions& data) : PlayerRequirement(data.players), data_(data) {}
protected:
    using Int = std::int32_t;
    GameConditions& data_;
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2435020
struct CivilizationLevel final : Simulation::Requirements::GameRequirement {
    using Simulation::Requirements::GameRequirement::GameRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
private:
    std::uint32_t owner_ = UINT32_MAX, opponent_ = UINT32_MAX;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2506140
    static void Construct();
};

// Linux XP2 RVA 0x24350e0
struct MapHasFeature final : ConstRequirement {
    explicit MapHasFeature(Simulation::Requirements::GameConditions& data) : data_(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
private:
    Simulation::Requirements::GameConditions& data_;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2511de0
    static void Construct();
};

// Linux XP2 RVA 0x2380320
struct PlayerHasCivilizationOrLeaderTrait final : Simulation::Requirements::GameRequirement {
    using Simulation::Requirements::GameRequirement::GameRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
private:
    std::string trait_{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25210d0
    static void Construct();
};

// Linux XP2 RVA 0x23b4f30
// Linux XP2 RVA 0x23b4f90
struct GameEraAtLeastExpansion final : Simulation::Requirements::GameRequirement {
    // Linux XP2 RVA 0x25b2530
    explicit GameEraAtLeastExpansion(Simulation::Requirements::GameConditions& data) : Simulation::Requirements::GameRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnGameEraChanged(Int previous, Int next);
private:
    Int target_ = -1;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b51b0
// Linux XP2 RVA 0x23b5210
struct GameEraAtMostExpansion final : Simulation::Requirements::GameRequirement {
    // Linux XP2 RVA 0x25b2d40
    explicit GameEraAtMostExpansion(Simulation::Requirements::GameConditions& data) : Simulation::Requirements::GameRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnGameEraChanged(Int previous, Int next);
private:
    Int target_ = -1;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b5430
// Linux XP2 RVA 0x23b5490
struct GameEraIs final : Simulation::Requirements::GameRequirement {
    // Linux XP2 RVA 0x25b3550
    explicit GameEraIs(Simulation::Requirements::GameConditions& data) : Simulation::Requirements::GameRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnGameEraChanged(Int previous, Int next);
private:
    Int target_ = -1;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b5610
struct GameHasCivilizationOrLeaderTrait final : Simulation::Requirements::GameRequirement {
    using Simulation::Requirements::GameRequirement::GameRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
private:
    std::string trait_{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b5570
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    // XP2 declaration 0x25b3d50
    static void Construct();
};

// Linux XP2 RVA 0x2437170
struct PlayerIsSameSex final : Simulation::Requirements::GameRequirement {
    using Simulation::Requirements::GameRequirement::GameRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25cb650
    static void Construct();
};

} // namespace GameEffects::Requirements
