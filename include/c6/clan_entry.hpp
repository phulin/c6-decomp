#pragma once

#include "c6/npc.hpp"
#include "c6/player_operations.hpp"

namespace c6 {

struct ClanEntry {
    using Id = std::int32_t;
    using Hash = std::uint32_t;
    const Map& map;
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
    void OnUnitEnterBarbarianCamp(TurnUnit*, const Map::Plot*);
};

namespace initialization { struct Initializer; }
namespace builder { struct World; }

struct ClanNotice {
    std::uint32_t type;
    std::int32_t player, tribe_name;
    PlotCoord location;
    std::int32_t other = -1, turns = 0, unit_type = -1;
    bool operator==(const ClanNotice&) const = default;
};

enum class ClanLog { raid, hire, bribe, ransom, incite };

struct ClanReports {
    using Id = std::int32_t;
    const initialization::Initializer& game;
    const diplomacy::DiplomaticRelations& relations;
    std::function<void(ClanNotice)> notify{};
    // Tribe index, player and (only for incitement) target.
    std::function<void(ClanLog, Id, Id, Id)> log{};

    void OnTribeRaided(const BarbarianTribe*, Id player);
    void OnTribeHired(const BarbarianTribe*, Id player, Id unit_type);
    void OnTribeBribed(const BarbarianTribe*, Id player);
    void OnTribeBribeExpired(const BarbarianTribe*, Id player);
    void OnTribeRansomed(const BarbarianTribe*, const TurnUnit*, Id player);
    void OnTribeIncited(const BarbarianTribe*, Id player, Id target);

private:
    bool valid(Id player) const;
    void notify_witnesses(ClanNotice notice);
};

struct ClanOperations {
    using Id = std::int32_t;
    using Hash = std::uint32_t;
    static constexpr Hash hire = 0x93d53977, bribe = 0x5229c613, incite = 0xd2a827ab, ransom = 0x3bcabf44;
    BarbarianManager& manager;
    builder::World& world;
    Id bribe_cost_per_city = 0;
    float hire_scalar = 0, ransom_scalar = 0;
    std::function<const PlayerUnitProduction&(Id)> units{};
    // Bribe execution requires the host to move affected units out of the territory.
    std::function<void(BarbarianTribe&, Id)> expel{};
    std::function<void(Hash, PlotCoord, Id tribe, Id player)> report{};
    std::function<void(TurnUnit&)> base_start{};

    [[nodiscard]] Id GetOperationInterval(const BarbarianTribe&, Hash operation) const;
    [[nodiscard]] Id GetOperationConversionPointChange(const BarbarianTribe&, Hash operation) const;
    [[nodiscard]] Id GetRaidClanGoldReward(Id tribe, Id player) const;
    [[nodiscard]] Id GetHireClanGoldCost(Id tribe, Id player, Id type) const;
    [[nodiscard]] Id GetBribeClanGoldCost(Id tribe, Id player) const;
    [[nodiscard]] Id GetRansomClanGoldCost(Id tribe, Id player, const TurnUnit&) const;
    [[nodiscard]] Id GetInciteClanGoldCost(Id tribe, Id player, Id target) const;
    [[nodiscard]] bool CanStartRaid(const TurnUnit&, bool preview = false, std::optional<Id> camp = {}) const;
    bool StartRaid(TurnUnit*);

    [[nodiscard]] bool active() const;
};

namespace initialization { struct StartingUnit; }
namespace improvement_entry { struct Rules; }

struct ClanDispersal {
    using Id = std::int32_t;
    using Unit = initialization::StartingUnit;
    ClanOperations& rules;
    improvement_entry::Rules& entry;
    // UnitCommands row 0x25eb8706, property 0x8d7ed1ab.
    std::optional<Id> reward{};
    std::function<void(std::uint32_t, PlotCoord, Unit*, Id)> report{};
    std::function<void(Id, Unit*)> destroyed{};
    std::function<void(Unit&)> base_start{};

    static std::vector<Id> GetStolenTechs(const BarbarianTribe&);
    void GrantBoostsFromStolenTechs(const BarbarianTribe*, Id player);
    [[nodiscard]] Id GetDispersalXPReward() const;
    void ClearCamp(PlotCoord at, Id player, Unit*);
    [[nodiscard]] bool CanStart(const Unit&, std::optional<Id> camp = {}) const;
    bool Start(Unit*);
};

namespace player_operations {

struct BribeClan final : BaseHandler {
    static constexpr Hash plot_key = 0x0d893a64;
    ClanOperations& rules;

    explicit BribeClan(ClanOperations&);
    bool MakeRequest(Id, const Parameters&, Request*) const override;
    bool CanStart(bool preview, Parameters* results) const override;
    void Start() override;

private:
    Id plot() const;

#if 0 // XP2 scaffold
// GameCore::Player::Operations::BribeClan
public:
    // XP2 declaration 0x26a4d90
    virtual ~BribeClan();  // virtual slot 0
    // XP2 declaration 0x26a4c00
    virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;  // virtual slot 9
    // XP2 declaration 0x26a4cc0
    virtual bool Write(Serialization::OStream & saveTo) const;  // virtual slot 7
    // XP2 declaration 0x26a4cd0
    virtual bool Read(Serialization::IStream & loadFrom);  // virtual slot 8
    // XP2 declaration 0x26a4ce0
    static GameCore::Player::Operations::BaseHandler * Create();
#endif // XP2 scaffold
};

} // namespace player_operations

} // namespace c6

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::Commands::DisperseClan
namespace GameCore::Unit::Commands {
class DisperseClan : public GameCore::Unit::Commands::BaseHandler {
public:
    // XP2 declaration 0x2d80110
    virtual ~DisperseClan();  // virtual slot 0
    // XP2 declaration 0x2d80040
    virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;  // virtual slot 8
private:
    uint m_uiXPReward;  // offset 0x10
    GameCore::ImprovementTypes m_eBarbCampImprovement;  // offset 0x14
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::Commands::RaidClan
namespace GameCore::Unit::Commands {
class RaidClan : public GameCore::Unit::Commands::BaseHandler {
public:
    // XP2 declaration 0x2d90c90
    virtual ~RaidClan();  // virtual slot 0
    // XP2 declaration 0x2d90b00
    virtual Localization::String GetCommandHelpText(GameCore::PlayerTypes ePlayer, const GameCore::Unit::Instance * pkUnit) const;  // virtual slot 8
private:
    GameCore::ImprovementTypes m_eBarbCampImprovement;  // offset 0x10
};
}
#endif // XP2 scaffold
