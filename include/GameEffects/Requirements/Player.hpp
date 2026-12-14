#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/SimpleRequirement.hpp"

#include <array>
#include <optional>

namespace Simulation {
struct PlayerBuildingProduction;
struct ProjectStats;
namespace Score { struct Player; }
}

namespace GameCore::Emergency { struct Instance; }

namespace Simulation {
namespace DistrictConstruction { struct World; }
struct WorkerCityID;
}

namespace GameCore::Player { struct Instance; }
namespace GameCore::Configuration::Game { struct Instance; }

namespace GameCore::Game {

struct Eras;

struct Techs;

} // namespace GameCore::Game

namespace GameCore::Player { struct Techs; }
namespace GameCore::Game { struct Culture; }
namespace GameCore::Player { struct Culture; }
namespace Simulation::Policies { struct PlayerPolicies; }

namespace Simulation::Requirements {

struct PlayerView {
    const GameCore::Player::Instance& player;
    const GameCore::Player::Techs* techs = nullptr;
    const GameCore::Player::Culture* culture = nullptr;
    const ProjectStats* projects = nullptr;
    const Policies::PlayerPolicies* policies = nullptr;
    const Score::Player* stats = nullptr;
    const PlayerBuildingProduction* buildings = nullptr;
    const DistrictConstruction::World* districts = nullptr;

    [[nodiscard]] bool IsHuman(const GameCore::Configuration::Game::Instance&) const;
    [[nodiscard]] std::int32_t GetHandicap() const;
};

struct PlayerSignals {
    Signal<const PlayerView*, std::int32_t> technology, civic, government;
    Signal<const WorkerCityID*, std::int32_t> project;
    Signal<std::int32_t, const WorkerCityID*> occupied, last_occupied;
    Signal<const WorkerCityID*, bool> built;
    Signal<const WorkerCityID*> destroyed;
    Signal<const WorkerCityID*, std::int32_t, std::int32_t, bool> building;
    Signal<std::int32_t, bool> district;
    Signal<std::int32_t> connected, disconnected;
    Signal<std::int32_t, bool> golden, dark;
};

struct PlayerQueries {
    PlayerSignals& signals;
    // The modifier interface can retain an ID after its live player goes away.
    std::function<std::optional<std::int32_t>(const Object&)> interface_id;
    std::function<const PlayerView*(std::int32_t)> player;
    const GameCore::Game::Techs* technologies = nullptr;
    const GameCore::Game::Culture* civics = nullptr;
    const GameCore::Configuration::Game::Instance* configuration = nullptr;
    std::function<const GameCore::Game::Eras*(const Object&)> game{};
};

class PlayerRequirement : public GameEffects::Requirements::SimpleRequirement {
public:
    explicit PlayerRequirement(PlayerQueries queries) : queries_(std::move(queries)) {}
    ~PlayerRequirement() override;
protected:
    const PlayerView* ResolvePlayer(const Object&) const;
    bool Involves(std::int32_t) const;
    void Disconnect();
    PlayerQueries queries_;
    std::array<Unsubscribe, 8> handles_{};
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237ec80
// Linux XP2 RVA 0x237ed00
class PlayerFinishedResearch final : public Simulation::Requirements::PlayerRequirement {
public:
    // Linux XP2 RVA 0x251c610
    PlayerFinishedResearch(Simulation::Requirements::PlayerQueries queries, std::int32_t differential_q8 = 0)
        : Simulation::Requirements::PlayerRequirement(std::move(queries)), differential_(differential_q8 >> 8) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnTechnologyResearched(const Simulation::Requirements::PlayerView&, std::int32_t);
    void OnCivicCulturevated(const Simulation::Requirements::PlayerView&, std::int32_t);
private:
    std::int32_t differential_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

class PlayerTargetRequirement : public PlayerRequirement {
public:
    PlayerTargetRequirement(PlayerQueries queries, std::int32_t target)
        : PlayerRequirement(std::move(queries)), target_(target) {}
protected:
    std::int32_t target_, owner_ = -1;
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2380150
// Linux XP2 RVA 0x23801b0
class PlayerHasCivic final : public Simulation::Requirements::PlayerTargetRequirement {
public:
    // Linux XP2 RVA 0x251fcd0
    PlayerHasCivic(Simulation::Requirements::PlayerQueries queries, std::int32_t target)
        : Simulation::Requirements::PlayerTargetRequirement(std::move(queries), target) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCivicCompleted(const Simulation::Requirements::PlayerView&, std::int32_t);
    bool GetProgress(std::int32_t&, std::int32_t&) const override;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237ff70
    void PushTextArguments(GameEffects::LocalizedString & str) const;
};

// Linux XP2 RVA 0x2385850
// Linux XP2 RVA 0x23858b0
class PlayerHasTechnology final : public Simulation::Requirements::PlayerTargetRequirement {
public:
    // Linux XP2 RVA 0x252a910
    PlayerHasTechnology(Simulation::Requirements::PlayerQueries queries, std::int32_t target)
        : Simulation::Requirements::PlayerTargetRequirement(std::move(queries), target) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnTechnologyResearched(const Simulation::Requirements::PlayerView&, std::int32_t);
    bool GetProgress(std::int32_t&, std::int32_t&) const override;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2385670
    void PushTextArguments(GameEffects::LocalizedString & str) const;
};

// Linux XP2 RVA 0x2381090
// Linux XP2 RVA 0x23810f0
class PlayerHasCompletedProject final : public Simulation::Requirements::PlayerTargetRequirement {
public:
    // Linux XP2 RVA 0x2522d50
    PlayerHasCompletedProject(Simulation::Requirements::PlayerQueries queries, std::int32_t project,
                              std::int32_t minimum_q8 = 256)
        : Simulation::Requirements::PlayerTargetRequirement(std::move(queries), project), minimum_q8_(minimum_q8) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnProjectAdvanced(std::int32_t, std::int32_t);
private:
    std::int32_t minimum_q8_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x2435220
class PlayerHandicapAtOrAbove final : public Simulation::Requirements::PlayerTargetRequirement {
public:
    using Simulation::Requirements::PlayerTargetRequirement::PlayerTargetRequirement;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x251e450
    static void Construct();
};

// Linux XP2 RVA 0x2386280
// Linux XP2 RVA 0x2386300
class PlayerIsHuman final : public Simulation::Requirements::PlayerRequirement {
public:
    // Linux XP2 RVA 0x252dd20
    explicit PlayerIsHuman(Simulation::Requirements::PlayerQueries queries) : Simulation::Requirements::PlayerRequirement(std::move(queries)) {}
    bool IsEphemeral() const override;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerConnect(std::int32_t);
    void OnPlayerDisconnect(std::int32_t);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23851f0
// Linux XP2 RVA 0x2385250
class PlayerHasSameGovernment final : public Simulation::Requirements::PlayerRequirement {
public:
    // Linux XP2 RVA 0x2529ef0
    explicit PlayerHasSameGovernment(Simulation::Requirements::PlayerQueries queries) : Simulation::Requirements::PlayerRequirement(std::move(queries)) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnGovernmentChanged(const Simulation::Requirements::PlayerView&, std::int32_t);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23bcbc0
// Linux XP2 RVA 0x23bcc20
class PlayerHasDarkAge final : public Simulation::Requirements::PlayerRequirement {
public:
    // Linux XP2 RVA 0x25c2fb0
    explicit PlayerHasDarkAge(Simulation::Requirements::PlayerQueries queries) : Simulation::Requirements::PlayerRequirement(std::move(queries)) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerDarkAgeChanged(std::int32_t, bool);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23bd610
// Linux XP2 RVA 0x23bd670
class PlayerHasGoldenAge final : public Simulation::Requirements::PlayerRequirement {
public:
    // Linux XP2 RVA 0x25c51f0
    explicit PlayerHasGoldenAge(Simulation::Requirements::PlayerQueries queries) : Simulation::Requirements::PlayerRequirement(std::move(queries)) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerGoldenAgeChanged(std::int32_t, bool);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23bc2e0
// Linux XP2 RVA 0x23bc3b0
class PlayerHasAtLeastNumCities final : public Simulation::Requirements::PlayerRequirement {
public:
    // Linux XP2 RVA 0x25c1730
    PlayerHasAtLeastNumCities(Simulation::Requirements::PlayerQueries queries, std::int32_t amount_q8 = 0)
        : Simulation::Requirements::PlayerRequirement(std::move(queries)), amount_(amount_q8 >> 8) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnCityOccupied(std::int32_t, const Simulation::WorkerCityID*);
    void OnCityBuilt(const Simulation::WorkerCityID*);
    void OnCityDestroyed(const Simulation::WorkerCityID*);
private:
    std::int32_t amount_;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23bc6c0
// Linux XP2 RVA 0x23bc720
class PlayerHasBuilding final : public Simulation::Requirements::PlayerTargetRequirement {
public:
    // Linux XP2 RVA 0x25c1f90
    PlayerHasBuilding(Simulation::Requirements::PlayerQueries queries, std::int32_t target)
        : Simulation::Requirements::PlayerTargetRequirement(std::move(queries), target) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnBuildingCompleted(const Simulation::WorkerCityID&, std::int32_t, bool);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23bce80
// Linux XP2 RVA 0x23bcee0
class PlayerHasDistrict final : public Simulation::Requirements::PlayerTargetRequirement {
public:
    // Linux XP2 RVA 0x25c39c0
    PlayerHasDistrict(Simulation::Requirements::PlayerQueries queries, std::int32_t target)
        : Simulation::Requirements::PlayerTargetRequirement(std::move(queries), target) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnDistrictCompleted(std::int32_t owner, bool);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

class ConstantPlayerRequirement : public GameEffects::Requirements::ConstRequirement {
public:
    explicit ConstantPlayerRequirement(PlayerQueries queries) : queries_(std::move(queries)) {}
protected:
    using Int = std::int32_t;
    PlayerQueries queries_;
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x24352a0
class PlayerIsMinor final : public Simulation::Requirements::ConstantPlayerRequirement {
public:
    using Simulation::Requirements::ConstantPlayerRequirement::ConstantPlayerRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x252ed20
    static void Construct();
};

// Linux XP2 RVA 0x24352e0
class PlayerIsTeamMember final : public Simulation::Requirements::ConstantPlayerRequirement {
public:
    using Lookup = std::function<std::optional<Int>(const Object&)>;
    PlayerIsTeamMember(Simulation::Requirements::PlayerQueries queries, Lookup lookup)
        : Simulation::Requirements::ConstantPlayerRequirement(std::move(queries)), team_(std::move(lookup)) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
private:
    Lookup team_;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2531750
    static void Construct();
};

// Linux XP2 RVA 0x2435340
class PlayerOwnsObject final : public Simulation::Requirements::ConstantPlayerRequirement {
public:
    using Simulation::Requirements::ConstantPlayerRequirement::ConstantPlayerRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25357a0
    static void Construct();
};

// Linux XP2 RVA 0x2437150
class PlayerIsEmergencyTarget final : public Simulation::Requirements::ConstantPlayerRequirement {
public:
    using Lookup = std::function<const GameCore::Emergency::Instance*(const Object&)>;
    PlayerIsEmergencyTarget(Simulation::Requirements::PlayerQueries queries, Lookup lookup)
        : Simulation::Requirements::ConstantPlayerRequirement(std::move(queries)), emergency_(std::move(lookup)) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
private:
    Lookup emergency_;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25c9e30
    static void Construct();
};

} // namespace GameEffects::Requirements
