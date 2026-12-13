#pragma once

#include "c6/player_requirements.hpp"
#include "c6/requirements/game_effects_requirements_game_climate_change_level_at_least.hpp"
#include "c6/requirements/game_effects_requirements_game_turn_at_least.hpp"
#include "c6/requirements/game_effects_requirements_game_era_at_least.hpp"

#include <map>

namespace c6::modifiers { class RequirementSystem; }
namespace c6::plot_yield { struct Rules; }

namespace c6::requirements {

struct GameArguments {
    std::int32_t era = -1, feature = -1;
    std::string owner_level{}, opponent_level{}, trait{};
};

struct GameConditions {
    PlayerQueries players;
    const eras::GameEras& eras;
    const plot_yield::Rules& plots;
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
    bool Register(modifiers::RequirementSystem&, std::uint32_t type, std::string_view name);
};

class GameRequirement : public PlayerRequirement {
public:
    explicit GameRequirement(GameConditions& data) : PlayerRequirement(data.players), data_(data) {}
protected:
    using Int = std::int32_t;
    GameConditions& data_;
};

struct CivilizationLevel final : GameRequirement {
    using GameRequirement::GameRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
private:
    std::uint32_t owner_ = UINT32_MAX, opponent_ = UINT32_MAX;

#if 0 // XP2 scaffold
// GameEffects::Requirements::CivilizationLevel
public:
    // XP2 declaration 0x2435020
    virtual ~CivilizationLevel();  // virtual slot 0
    // XP2 declaration 0x2506140
    CivilizationLevel();
    // XP2 declaration 0x2377b50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct MapHasFeature final : ConstRequirement {
    explicit MapHasFeature(GameConditions& data) : data_(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
private:
    GameConditions& data_;

#if 0 // XP2 scaffold
// GameEffects::Requirements::MapHasFeature
public:
    // XP2 declaration 0x24350e0
    virtual ~MapHasFeature();  // virtual slot 0
    // XP2 declaration 0x2511de0
    MapHasFeature();
    // XP2 declaration 0x237ad30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlayerHasCivilizationOrLeaderTrait final : GameRequirement {
    using GameRequirement::GameRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
private:
    std::string trait_{};

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait
public:
    // XP2 declaration 0x25210d0
    PlayerHasCivilizationOrLeaderTrait();
    // XP2 declaration 0x2380320
    virtual ~PlayerHasCivilizationOrLeaderTrait();  // virtual slot 0
    // XP2 declaration 0x2380280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GameEraAtLeastExpansion final : GameRequirement {
    // Linux XP2 RVA 0x25b2530
    explicit GameEraAtLeastExpansion(GameConditions& data) : GameRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnGameEraChanged(Int previous, Int next);
private:
    Int target_ = -1;

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameEraAtLeastExpansion
public:
    // XP2 declaration 0x23b4f30
    // XP2 declaration 0x23b4f90
    virtual ~GameEraAtLeastExpansion();  // virtual slot 0
    // XP2 declaration 0x23b4de0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GameEraAtMostExpansion final : GameRequirement {
    // Linux XP2 RVA 0x25b2d40
    explicit GameEraAtMostExpansion(GameConditions& data) : GameRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnGameEraChanged(Int previous, Int next);
private:
    Int target_ = -1;

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameEraAtMostExpansion
public:
    // XP2 declaration 0x23b51b0
    // XP2 declaration 0x23b5210
    virtual ~GameEraAtMostExpansion();  // virtual slot 0
    // XP2 declaration 0x23b5060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GameEraIs final : GameRequirement {
    // Linux XP2 RVA 0x25b3550
    explicit GameEraIs(GameConditions& data) : GameRequirement(data) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnGameEraChanged(Int previous, Int next);
private:
    Int target_ = -1;

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameEraIs
public:
    // XP2 declaration 0x23b5430
    // XP2 declaration 0x23b5490
    virtual ~GameEraIs();  // virtual slot 0
    // XP2 declaration 0x23b52e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GameHasCivilizationOrLeaderTrait final : GameRequirement {
    using GameRequirement::GameRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;
private:
    std::string trait_{};

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameHasCivilizationOrLeaderTrait
public:
    // XP2 declaration 0x25b3d50
    GameHasCivilizationOrLeaderTrait();
    // XP2 declaration 0x23b5610
    virtual ~GameHasCivilizationOrLeaderTrait();  // virtual slot 0
    // XP2 declaration 0x23b5560
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b5570
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;  // virtual slot 21
#endif // XP2 scaffold
};

struct PlayerIsSameSex final : GameRequirement {
    using GameRequirement::GameRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
    State Test() override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSameSex
public:
    // XP2 declaration 0x2437170
    virtual ~PlayerIsSameSex();  // virtual slot 0
    // XP2 declaration 0x25cb650
    PlayerIsSameSex();
    // XP2 declaration 0x23bfd10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::requirements
