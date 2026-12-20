#pragma once

#include "Simulation/Economic.hpp"
#include "XP2/Types.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/Player/Component/IInstance.hpp"
#include "GameEffects/Effects/Player.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Player/Stats.hpp"

#include <EASTL/vector.h>
#include <optional>
#include <span>
#include <vector>

namespace Simulation::Policies { struct PlayerPolicies; }
namespace Simulation::FoundCity { struct Player; }

namespace Simulation::PlayerEffects {

struct CitySite {
    Id owner, city;
    PlotCoord location;
};

struct DistrictSite {
    Id owner, city, district;
    PlotCoord location;
};

}

namespace GameCore::Player {

// Factories run before XP2 assigns the owning player. Bind its existing
// gameplay state when the player starts, retaining the loaded definition order.
struct Bonuses final : GameCore::Player::Component::IInstance {
    FAutoArchiveClassContainer<Bonuses> m_syncArchive;
    FAutoVariable<eastl::vector<int>, Bonuses> m_iFlatBonuses{"m_iFlatBonuses", m_syncArchive};
    const Instance* m_pPlayer = nullptr;

    Bonuses();
    explicit Bonuses(Instance& owner);
    explicit Bonuses(std::span<const unsigned int> definitions, Simulation::ArchiveSync* sync = nullptr);
    ~Bonuses() override;
    Bonuses& operator=(const Bonuses&);
    static void Register(Simulation::Components::PlayerManager&, const char*, GameCore::Player::CreateComponentFunc);
    static Bonuses* Create();
    using GameCore::Player::Component::IInstance::Initialize;
    void Initialize(Instance& owner);
    void Initialize(GameCore::Player::IInstance*) override;
    void Reset() override;
    void ResetPlayer() override;
    void Uninitialize() override;

    static const Bonuses* Get(const Simulation::Components::PlayerManager&, Simulation::PlayerEffects::Id);
    static const Bonuses* Get(const Simulation::Components::PlayerManager&, const GameCore::Player::IInstance*);
    static const Bonuses* Get(const Simulation::Components::PlayerManager&, const GameCore::Player::IInstance&);
    static Bonuses* Edit(Simulation::Components::PlayerManager&, Simulation::PlayerEffects::Id);
    static Bonuses* Edit(Simulation::Components::PlayerManager&, GameCore::Player::IInstance*);
    static Bonuses* Edit(Simulation::Components::PlayerManager&, GameCore::Player::IInstance&);

    int GetFlatBonus(GovernmentBonusTypes) const;
    int GetTotalBonus(GovernmentBonusTypes) const;
    void ChangeFlatBonus(GovernmentBonusTypes, int delta);
    int GetTypeIndex(unsigned int type) const;

    // Synthetic scenarios can supply hash order without a global definition catalog.
    void Reset(std::span<const unsigned int> definitions);
    unsigned int GetTypeHash(unsigned int index) const;
    const eastl::vector<int>& FlatBonuses() const;
    eastl::vector<int>& EditFlatBonuses();
    const Simulation::Policies::PlayerPolicies* policies = nullptr;
private:
    std::optional<std::vector<unsigned int>> suppliedDefinitions;
};

} // namespace GameCore::Player

namespace Simulation::PlayerEffects {

// The host owns the city creation, influence and reporting services.
struct PlayerEvents {
    GameCore::Player::Instance& player;
    const FoundCity::Player& cities;
    GameCore::Player::Trade& trade;
    GameCore::Player::Stats& stats;
    const Stats::Training& training;
    Economic speed{100};
    std::function<void(Id target)> give_token{};
    std::function<void(Id city, Id type, PlotCoord location, Id formation, bool)> create_unit{};
    std::function<bool()> world_builder_active{};

    Id GetHomeContinent() const;
    Id GetCapitalContinent() const;
    void CityDestroyed(Id listener, const CitySite*) const;
    void OnCityDestroyed(const CitySite*) const;
    void OnPlayerLevyMilitary(Id sender, Id target) const;
    void OnPlayerGoldenAgeChanged(Id owner, bool started) const;
    void OnCityFoundedNewContinent(const CitySite*, Id continent) const;
    void OnDistrictConstructed(const DistrictSite*, bool constructed) const;
    void OnGreatPersonCreated(const Id* owner) const;
};

}
