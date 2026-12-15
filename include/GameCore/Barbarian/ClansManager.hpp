#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"

#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Player/Operations/Manager.hpp"

namespace Simulation { struct PlayerUnitProduction; }

namespace Simulation {

struct ClanEntry {
    using Id = std::int32_t;
    using Hash = std::uint32_t;
    const GameCore::Map::IInstance& map;
    std::function<void(TurnUnit&)> entered{};
    std::function<void(Hash, TurnUnit&)> report{};
    std::function<bool(Id)> is_ai{}, observer{};
    std::function<std::span<const PlotCoord>(Id)> cities{};
    // Empty unit command requests carry only a resolved command index.
    std::function<Id(Hash)> command_index{};
    std::function<bool(TurnUnit&, Id)> can_start{};
    std::function<void(TurnUnit&, Id)> execute{};

    [[nodiscard]] Id MakeRaidRequest() const;
    [[nodiscard]] Id MakeDisperseRequest() const;
    void OnUnitEnterBarbarianCamp(TurnUnit*, const GameCore::Map::IInstance::Plot*);
};

namespace Initialization { struct Initializer; }
}

namespace GameCore::Map::Improvement { struct Builder; }

namespace Simulation {

struct ClanNotice {
    std::uint32_t type;
    std::int32_t player, tribe_name;
    PlotCoord location;
    std::int32_t other = -1, turns = 0, unit_type = -1;
    bool operator==(const ClanNotice&) const = default;
};

enum class ClanLog { raid, hire, bribe, ransom, incite, stole_tech, claimed_unit, converted };

struct ClanReports {
    using Id = std::int32_t;
    const Initialization::Initializer& game;
    const GameCore::Game::DiplomaticRelations& relations;
    std::function<void(ClanNotice)> notify{};
    // Tribe index, player or subject type, and (only for incitement) target.
    std::function<void(ClanLog, Id, Id, Id)> log{};

    void OnTribeRaided(const GameCore::Barbarian::Instance*, Id player);
    void OnTribeHired(const GameCore::Barbarian::Instance*, Id player, Id unit_type);
    void OnTribeBribed(const GameCore::Barbarian::Instance*, Id player);
    void OnTribeBribeExpired(const GameCore::Barbarian::Instance*, Id player);
    void OnTribeRansomed(const GameCore::Barbarian::Instance*, const TurnUnit*, Id player);
    void OnTribeIncited(const GameCore::Barbarian::Instance*, Id player, Id target);

private:
    bool valid(Id player) const;
    void notify_witnesses(ClanNotice notice);
};

struct ClanOperations {
    using Id = std::int32_t;
    using Hash = std::uint32_t;
    static constexpr Hash hire = 0x93d53977, bribe = 0x5229c613, incite = 0xd2a827ab, ransom = 0x3bcabf44;
    GameCore::Barbarian::Manager& manager;
    GameCore::Map::Improvement::Builder& world;
    Id bribe_cost_per_city = 0;
    float hire_scalar = 0, ransom_scalar = 0;
    std::function<const PlayerUnitProduction&(Id)> units{};
    // Bribe execution requires the host to move affected units out of the territory.
    std::function<void(GameCore::Barbarian::Instance&, Id)> expel{};
    std::function<void(Hash, PlotCoord, Id tribe, Id player)> report{};
    std::function<void(TurnUnit&)> base_start{};

    [[nodiscard]] Id GetOperationInterval(const GameCore::Barbarian::Instance&, Hash operation) const;
    [[nodiscard]] Id GetOperationConversionPointChange(const GameCore::Barbarian::Instance&, Hash operation) const;
    [[nodiscard]] Id GetRaidClanGoldReward(Id tribe, Id player) const;
    [[nodiscard]] Id GetHireClanGoldCost(Id tribe, Id player, Id type) const;
    [[nodiscard]] Id GetBribeClanGoldCost(Id tribe, Id player) const;
    [[nodiscard]] Id GetRansomClanGoldCost(Id tribe, Id player, const TurnUnit&) const;
    [[nodiscard]] Id GetInciteClanGoldCost(Id tribe, Id player, Id target) const;
    [[nodiscard]] bool CanStartRaid(const TurnUnit&, bool preview = false, std::optional<Id> camp = {}) const;
    bool StartRaid(TurnUnit*);

    [[nodiscard]] bool active() const;
};

}

namespace GameCore::Unit { struct Instance; }

namespace Simulation {
namespace ImprovementEntry { struct Rules; }

struct ClanDispersal {
    using Id = std::int32_t;
    using Unit = GameCore::Unit::Instance;
    ClanOperations& rules;
    ImprovementEntry::Rules& entry;
    // UnitCommands row 0x25eb8706, property 0x8d7ed1ab.
    std::optional<Id> reward{};
    std::function<void(std::uint32_t, PlotCoord, Unit*, Id)> report{};
    std::function<void(Id, Unit*)> destroyed{};
    std::function<void(Unit&)> base_start{};

    static std::vector<Id> GetStolenTechs(const GameCore::Barbarian::Instance&);
    void GrantBoostsFromStolenTechs(const GameCore::Barbarian::Instance*, Id player);
    [[nodiscard]] Id GetDispersalXPReward() const;
    void ClearCamp(PlotCoord at, Id player, Unit*);
    [[nodiscard]] bool CanStart(const Unit&, std::optional<Id> camp = {}) const;
    bool Start(Unit*);
};

}

namespace GameCore::Player::Operations {

struct BribeClan final : BaseHandler {
    static constexpr Simulation::PlayerOperations::Hash plot_key = 0x0d893a64;
    Simulation::ClanOperations& rules;

    explicit BribeClan(Simulation::ClanOperations&);
    bool MakeRequest(Simulation::PlayerOperations::Id, const Simulation::PlayerOperations::Parameters&, Request*) const override;
    bool CanStart(bool preview, Simulation::PlayerOperations::Parameters* results) const override;
    void Start() override;

private:
    Simulation::PlayerOperations::Id plot() const;

public:
    // XP2 declaration 0x26a4c00
    // DWARF: virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    static Simulation::PlayerOperations::Handler Create(Simulation::ClanOperations& rules);
    ~BribeClan() override;
};

} // namespace GameCore::Player::Operations
