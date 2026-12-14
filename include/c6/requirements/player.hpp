#pragma once

#include "c6/requirements/requirements.hpp"

#include <array>
#include <optional>

namespace c6 {
struct PlayerBuildingProduction;
struct ProjectStats;
namespace score { struct Player; }
namespace congress { struct Emergency; }
namespace district_placement { struct World; }
struct WorkerCityID;
namespace initialization { struct Player; struct Configuration; }
namespace eras { struct GameEras; }
namespace research { struct GameTechs; struct PlayerTechs; }
namespace civics { struct GameCulture; struct PlayerCulture; }
namespace policies { struct PlayerPolicies; }
}

namespace c6::requirements {

struct PlayerView {
    const initialization::Player& player;
    const research::PlayerTechs* techs = nullptr;
    const civics::PlayerCulture* culture = nullptr;
    const ProjectStats* projects = nullptr;
    const policies::PlayerPolicies* policies = nullptr;
    const score::Player* stats = nullptr;
    const PlayerBuildingProduction* buildings = nullptr;
    const district_placement::World* districts = nullptr;

    [[nodiscard]] bool IsHuman(const initialization::Configuration&) const;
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
    const research::GameTechs* technologies = nullptr;
    const civics::GameCulture* civics = nullptr;
    const initialization::Configuration* configuration = nullptr;
    std::function<const eras::GameEras*(const Object&)> game{};
};

class PlayerRequirement : public SimpleRequirement {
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

class PlayerFinishedResearch final : public PlayerRequirement {
public:
    // Linux XP2 RVA 0x251c610
    PlayerFinishedResearch(PlayerQueries queries, std::int32_t differential_q8 = 0)
        : PlayerRequirement(std::move(queries)), differential_(differential_q8 >> 8) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnTechnologyResearched(const PlayerView&, std::int32_t);
    void OnCivicCulturevated(const PlayerView&, std::int32_t);
private:
    std::int32_t differential_;

};

class PlayerTargetRequirement : public PlayerRequirement {
public:
    PlayerTargetRequirement(PlayerQueries queries, std::int32_t target)
        : PlayerRequirement(std::move(queries)), target_(target) {}
protected:
    std::int32_t target_, owner_ = -1;
};

class PlayerHasCivic final : public PlayerTargetRequirement {
public:
    // Linux XP2 RVA 0x251fcd0
    PlayerHasCivic(PlayerQueries queries, std::int32_t target)
        : PlayerTargetRequirement(std::move(queries), target) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCivicCompleted(const PlayerView&, std::int32_t);
    bool GetProgress(std::int32_t&, std::int32_t&) const override;

};

class PlayerHasTechnology final : public PlayerTargetRequirement {
public:
    // Linux XP2 RVA 0x252a910
    PlayerHasTechnology(PlayerQueries queries, std::int32_t target)
        : PlayerTargetRequirement(std::move(queries), target) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnTechnologyResearched(const PlayerView&, std::int32_t);
    bool GetProgress(std::int32_t&, std::int32_t&) const override;

};

class PlayerHasCompletedProject final : public PlayerTargetRequirement {
public:
    // Linux XP2 RVA 0x2522d50
    PlayerHasCompletedProject(PlayerQueries queries, std::int32_t project,
                              std::int32_t minimum_q8 = 256)
        : PlayerTargetRequirement(std::move(queries), project), minimum_q8_(minimum_q8) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnProjectAdvanced(std::int32_t, std::int32_t);
private:
    std::int32_t minimum_q8_;

};

class PlayerHandicapAtOrAbove final : public PlayerTargetRequirement {
public:
    using PlayerTargetRequirement::PlayerTargetRequirement;
    bool OnInitialize(const Parameters&) override;
    State Test() override;

};

class PlayerIsHuman final : public PlayerRequirement {
public:
    // Linux XP2 RVA 0x252dd20
    explicit PlayerIsHuman(PlayerQueries queries) : PlayerRequirement(std::move(queries)) {}
    bool IsEphemeral() const override;
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerConnect(std::int32_t);
    void OnPlayerDisconnect(std::int32_t);

};

class PlayerHasSameGovernment final : public PlayerRequirement {
public:
    // Linux XP2 RVA 0x2529ef0
    explicit PlayerHasSameGovernment(PlayerQueries queries) : PlayerRequirement(std::move(queries)) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnGovernmentChanged(const PlayerView&, std::int32_t);

};

class PlayerHasDarkAge final : public PlayerRequirement {
public:
    // Linux XP2 RVA 0x25c2fb0
    explicit PlayerHasDarkAge(PlayerQueries queries) : PlayerRequirement(std::move(queries)) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerDarkAgeChanged(std::int32_t, bool);

};

class PlayerHasGoldenAge final : public PlayerRequirement {
public:
    // Linux XP2 RVA 0x25c51f0
    explicit PlayerHasGoldenAge(PlayerQueries queries) : PlayerRequirement(std::move(queries)) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerGoldenAgeChanged(std::int32_t, bool);

};

class PlayerHasAtLeastNumCities final : public PlayerRequirement {
public:
    // Linux XP2 RVA 0x25c1730
    PlayerHasAtLeastNumCities(PlayerQueries queries, std::int32_t amount_q8 = 0)
        : PlayerRequirement(std::move(queries)), amount_(amount_q8 >> 8) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnCityOccupied(std::int32_t, const WorkerCityID*);
    void OnCityBuilt(const WorkerCityID*);
    void OnCityDestroyed(const WorkerCityID*);
private:
    std::int32_t amount_;

};

class PlayerHasBuilding final : public PlayerTargetRequirement {
public:
    // Linux XP2 RVA 0x25c1f90
    PlayerHasBuilding(PlayerQueries queries, std::int32_t target)
        : PlayerTargetRequirement(std::move(queries), target) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnBuildingCompleted(const WorkerCityID&, std::int32_t, bool);

};

class PlayerHasDistrict final : public PlayerTargetRequirement {
public:
    // Linux XP2 RVA 0x25c39c0
    PlayerHasDistrict(PlayerQueries queries, std::int32_t target)
        : PlayerTargetRequirement(std::move(queries), target) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnDistrictCompleted(std::int32_t owner, bool);

};

class ConstantPlayerRequirement : public ConstRequirement {
public:
    explicit ConstantPlayerRequirement(PlayerQueries queries) : queries_(std::move(queries)) {}
protected:
    using Int = std::int32_t;
    PlayerQueries queries_;
};

class PlayerIsMinor final : public ConstantPlayerRequirement {
public:
    using ConstantPlayerRequirement::ConstantPlayerRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

class PlayerIsTeamMember final : public ConstantPlayerRequirement {
public:
    using Lookup = std::function<std::optional<Int>(const Object&)>;
    PlayerIsTeamMember(PlayerQueries queries, Lookup lookup)
        : ConstantPlayerRequirement(std::move(queries)), team_(std::move(lookup)) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
private:
    Lookup team_;

};

class PlayerOwnsObject final : public ConstantPlayerRequirement {
public:
    using ConstantPlayerRequirement::ConstantPlayerRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

class PlayerIsEmergencyTarget final : public ConstantPlayerRequirement {
public:
    using Lookup = std::function<const congress::Emergency*(const Object&)>;
    PlayerIsEmergencyTarget(PlayerQueries queries, Lookup lookup)
        : ConstantPlayerRequirement(std::move(queries)), emergency_(std::move(lookup)) {}
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;
private:
    Lookup emergency_;

};

} // namespace c6::requirements
