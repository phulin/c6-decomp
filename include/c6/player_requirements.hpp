#pragma once

#include "c6/requirements.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerFinishedResearch
public:
    // XP2 declaration 0x237ec80
    // XP2 declaration 0x237ed00
    virtual ~PlayerFinishedResearch();  // virtual slot 0
    // XP2 declaration 0x237eaa0
    static const char * GetTypeName();
    // XP2 declaration 0x237eab0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasCivic
public:
    // XP2 declaration 0x2380150
    // XP2 declaration 0x23801b0
    virtual ~PlayerHasCivic();  // virtual slot 0
    // XP2 declaration 0x237fc90
    static const char * GetTypeName();
    // XP2 declaration 0x237fca0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237ff70
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;  // virtual slot 21
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasTechnology
public:
    // XP2 declaration 0x2385850
    // XP2 declaration 0x23858b0
    virtual ~PlayerHasTechnology();  // virtual slot 0
    // XP2 declaration 0x2385370
    static const char * GetTypeName();
    // XP2 declaration 0x2385380
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2385670
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;  // virtual slot 21
#endif // XP2 scaffold
};

class PlayerHasCompletedProject final : public PlayerTargetRequirement {
public:
    PlayerHasCompletedProject(PlayerQueries queries, std::int32_t project,
                              std::int32_t minimum_q8 = 256)
        : PlayerTargetRequirement(std::move(queries), project), minimum_q8_(minimum_q8) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnProjectAdvanced(std::int32_t, std::int32_t);
private:
    std::int32_t minimum_q8_;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasCompletedProject
public:
    // XP2 declaration 0x2522d50
    PlayerHasCompletedProject();
    // XP2 declaration 0x2381090
    // XP2 declaration 0x23810f0
    virtual ~PlayerHasCompletedProject();  // virtual slot 0
    // XP2 declaration 0x2380ec0
    static const char * GetTypeName();
    // XP2 declaration 0x2380ed0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerHandicapAtOrAbove final : public PlayerTargetRequirement {
public:
    using PlayerTargetRequirement::PlayerTargetRequirement;
    bool OnInitialize(const Parameters&) override;
    State Test() override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHandicapAtOrAbove
public:
    // XP2 declaration 0x2435220
    virtual ~PlayerHandicapAtOrAbove();  // virtual slot 0
    // XP2 declaration 0x251e450
    PlayerHandicapAtOrAbove();
    // XP2 declaration 0x237f450
    static const char * GetTypeName();
    // XP2 declaration 0x237f460
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsHuman
public:
    // XP2 declaration 0x2386280
    // XP2 declaration 0x2386300
    virtual ~PlayerIsHuman();  // virtual slot 0
    // XP2 declaration 0x2386120
    static const char * GetTypeName();
    // XP2 declaration 0x2386130
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerHasSameGovernment final : public PlayerRequirement {
public:
    // Linux XP2 RVA 0x2529ef0
    explicit PlayerHasSameGovernment(PlayerQueries queries) : PlayerRequirement(std::move(queries)) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnGovernmentChanged(const PlayerView&, std::int32_t);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasSameGovernment
public:
    // XP2 declaration 0x23851f0
    // XP2 declaration 0x2385250
    virtual ~PlayerHasSameGovernment();  // virtual slot 0
    // XP2 declaration 0x2385120
    static const char * GetTypeName();
    // XP2 declaration 0x2385130
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerHasDarkAge final : public PlayerRequirement {
public:
    // Linux XP2 RVA 0x25c2fb0
    explicit PlayerHasDarkAge(PlayerQueries queries) : PlayerRequirement(std::move(queries)) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerDarkAgeChanged(std::int32_t, bool);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasDarkAge
public:
    // XP2 declaration 0x23bcbc0
    // XP2 declaration 0x23bcc20
    virtual ~PlayerHasDarkAge();  // virtual slot 0
    // XP2 declaration 0x23bcaf0
    static const char * GetTypeName();
    // XP2 declaration 0x23bcb00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerHasGoldenAge final : public PlayerRequirement {
public:
    // Linux XP2 RVA 0x25c51f0
    explicit PlayerHasGoldenAge(PlayerQueries queries) : PlayerRequirement(std::move(queries)) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerGoldenAgeChanged(std::int32_t, bool);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasGoldenAge
public:
    // XP2 declaration 0x23bd610
    // XP2 declaration 0x23bd670
    virtual ~PlayerHasGoldenAge();  // virtual slot 0
    // XP2 declaration 0x23bd540
    static const char * GetTypeName();
    // XP2 declaration 0x23bd550
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasAtLeastNumCities
public:
    // XP2 declaration 0x23bc2e0
    // XP2 declaration 0x23bc3b0
    virtual ~PlayerHasAtLeastNumCities();  // virtual slot 0
    // XP2 declaration 0x23bc000
    static const char * GetTypeName();
    // XP2 declaration 0x23bc010
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerHasBuilding final : public PlayerTargetRequirement {
public:
    // Linux XP2 RVA 0x25c1f90
    PlayerHasBuilding(PlayerQueries queries, std::int32_t target)
        : PlayerTargetRequirement(std::move(queries), target) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnBuildingCompleted(const WorkerCityID&, std::int32_t, bool);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasBuilding
public:
    // XP2 declaration 0x23bc6c0
    // XP2 declaration 0x23bc720
    virtual ~PlayerHasBuilding();  // virtual slot 0
    // XP2 declaration 0x23bc590
    static const char * GetTypeName();
    // XP2 declaration 0x23bc5a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerHasDistrict final : public PlayerTargetRequirement {
public:
    // Linux XP2 RVA 0x25c39c0
    PlayerHasDistrict(PlayerQueries queries, std::int32_t target)
        : PlayerTargetRequirement(std::move(queries), target) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnDistrictCompleted(std::int32_t owner, bool);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasDistrict
public:
    // XP2 declaration 0x23bce80
    // XP2 declaration 0x23bcee0
    virtual ~PlayerHasDistrict();  // virtual slot 0
    // XP2 declaration 0x23bcd50
    static const char * GetTypeName();
    // XP2 declaration 0x23bcd60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsMinor
public:
    // XP2 declaration 0x24352a0
    virtual ~PlayerIsMinor();  // virtual slot 0
    // XP2 declaration 0x252ed20
    PlayerIsMinor();
    // XP2 declaration 0x2386490
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsTeamMember
public:
    // XP2 declaration 0x24352e0
    virtual ~PlayerIsTeamMember();  // virtual slot 0
    // XP2 declaration 0x2531750
    PlayerIsTeamMember();
    // XP2 declaration 0x2386fc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class PlayerOwnsObject final : public ConstantPlayerRequirement {
public:
    using ConstantPlayerRequirement::ConstantPlayerRequirement;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerOwnsObject
public:
    // XP2 declaration 0x2435340
    virtual ~PlayerOwnsObject();  // virtual slot 0
    // XP2 declaration 0x25357a0
    PlayerOwnsObject();
    // XP2 declaration 0x23886c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsEmergencyTarget
public:
    // XP2 declaration 0x2437150
    virtual ~PlayerIsEmergencyTarget();  // virtual slot 0
    // XP2 declaration 0x25c9e30
    PlayerIsEmergencyTarget();
    // XP2 declaration 0x23bf640
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::requirements
