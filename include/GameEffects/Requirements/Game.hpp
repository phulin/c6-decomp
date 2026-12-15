#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/Player.hpp"
#include "GameEffects/Requirements/GameClimateLevelAtLeast.hpp"
#include "GameEffects/Requirements/GameTurnAtLeast.hpp"
#include "GameEffects/Requirements/GameEraAtLeast.hpp"

namespace GameEffects { class RequirementSystem; }

namespace Simulation::Requirements {

struct GameArguments {
    std::int32_t era = -1;
};

struct GameConditions {
    PlayerQueries players;
    const GameCore::Game::Eras& eras;
    Signal<std::int32_t, std::int32_t> era_changed{};
    std::function<GameArguments(const Parameters&)> arguments{};

    Signal<> turn_incremented{}, turn_started{};
    Signal<std::int32_t, std::int32_t, std::int32_t> player_era_changed{};
    std::function<std::int32_t()> climate_level{};

    GameArguments Arguments(const Parameters&) const;
    std::optional<std::int32_t> Chronology(std::int32_t era) const;
    bool Register(GameEffects::RequirementSystem&, std::uint32_t type, std::string_view name);
};

class GameRequirement : public PlayerRequirement {
public:
    explicit GameRequirement(GameConditions& data);
protected:
    using Int = std::int32_t;
    GameConditions& data_;
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2435020
struct CivilizationLevel final : SimpleRequirement {
    CivilizationLevel();
    static const char* GetTypeName();
    bool OnInitialize(const RequirementParameters&) override;
    GameEffects::RequirementState Test() override;
private:
    int m_OwnerCivLevelHash, m_OpponentCivLevelHash;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x24350e0
struct MapHasFeature final : ConstRequirement {
    MapHasFeature();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    bool OnInitialize(const RequirementParameters&) override;
};

// Linux XP2 RVA 0x2380320
struct PlayerHasCivilizationOrLeaderTrait final : SimpleRequirement {
    PlayerHasCivilizationOrLeaderTrait();
    static const char* GetTypeName();
    bool OnInitialize(const RequirementParameters&) override;
    GameEffects::RequirementState Test() override;
private:
    const char* m_szTrait;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b4f30
// Linux XP2 RVA 0x23b4f90
struct GameEraAtLeastExpansion final : Simulation::Requirements::GameRequirement {
    explicit GameEraAtLeastExpansion(Simulation::Requirements::GameConditions& data);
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
    explicit GameEraAtMostExpansion(Simulation::Requirements::GameConditions& data);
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
    explicit GameEraIs(Simulation::Requirements::GameConditions& data);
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
struct GameHasCivilizationOrLeaderTrait final : SimpleRequirement {
    GameHasCivilizationOrLeaderTrait();
    static const char* GetTypeName();
    bool OnInitialize(const RequirementParameters&) override;
    GameEffects::RequirementState Test() override;
private:
    const char* m_szTrait;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b5570
    void PushTextArguments(GameEffects::LocalizedString & str) const;
};

// Linux XP2 RVA 0x2437170
struct PlayerIsSameSex final : SimpleRequirement {
    PlayerIsSameSex();
    static const char* GetTypeName();
    bool OnInitialize(const RequirementParameters&) override;
    GameEffects::RequirementState Test() override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
