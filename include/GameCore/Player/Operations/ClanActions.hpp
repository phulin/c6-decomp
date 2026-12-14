#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"

#include "GameCore/Barbarian/ClansManager.hpp"

namespace Simulation::Harvest { struct World; }
namespace GameCore::Unit { struct Manager; }

namespace Simulation::Initialization {
[[nodiscard]] std::int32_t GetUnitCount(const StartingGrants&, const GameCore::Map::IInstance::Plot&);
}

namespace Simulation::PlayerOperations {

// Bind these managers to the same builder world, unit roster and player IDs.
// Signals are synchronous. Keep the actor, tribe and returned unit alive.
struct ClanActions {
    using Unit = GameCore::Unit::Instance;
    ClanOperations& rules;
    const Harvest::World& cities;
    GameCore::Unit::Manager& lifetime;
    const GameCore::Game::DiplomaticRelations& relations;
    std::function<bool(Id)> is_ai{};
    std::function<Hash(const Unit&)> controller{};
    std::function<void(Unit&)> processed{}, unit_signal{};
    std::function<void(Id player, std::span<const Hash>)> ai_unit_captured{};
    // Last argument is the target player for incite and unit type for ransom.
    std::function<void(Hash, PlotCoord, Id tribe, Id player, Id)> report{};

    void Bind(Factories&);
};

}

namespace GameCore::Player::Operations {

struct HireClan final : BaseHandler {
    Simulation::PlayerOperations::ClanActions& actions;
    explicit HireClan(Simulation::PlayerOperations::ClanActions&);
    [[nodiscard]] static Simulation::PlayerOperations::Handler Create(Simulation::PlayerOperations::ClanActions&);
    bool MakeRequest(Simulation::PlayerOperations::Id, const Simulation::PlayerOperations::Parameters&, Request*) const override;
    bool CanStart(bool preview, Simulation::PlayerOperations::Parameters*) const override;
    [[nodiscard]] const GameCore::Map::IInstance::Plot* FindSpawnPlot(const GameCore::Barbarian::Instance&, const GameCore::Unit::Instance*) const;
    void Start() override;

public:
    // XP2 declaration 0x26a5620
    // DWARF: virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    ~HireClan() override;
};

struct InciteClan final : BaseHandler {
    Simulation::PlayerOperations::ClanActions& actions;
    explicit InciteClan(Simulation::PlayerOperations::ClanActions&);
    [[nodiscard]] static Simulation::PlayerOperations::Handler Create(Simulation::PlayerOperations::ClanActions&);
    bool MakeRequest(Simulation::PlayerOperations::Id, const Simulation::PlayerOperations::Parameters&, Request*) const override;
    [[nodiscard]] Simulation::PlayerOperations::Id GetAgainstPlayer(const GameCore::Barbarian::Instance&) const;
    bool CanStart(bool preview, Simulation::PlayerOperations::Parameters*) const override;
    void Start() override;

public:
    // XP2 declaration 0x26a5fc0
    // DWARF: virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe, GameCore::PlayerTypes eAgainstPlayer) const;
    Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe, GameCore::PlayerTypes eAgainstPlayer) const;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    ~InciteClan() override;
};

struct RansomClan final : BaseHandler {
    Simulation::PlayerOperations::ClanActions& actions;
    explicit RansomClan(Simulation::PlayerOperations::ClanActions&);
    [[nodiscard]] static Simulation::PlayerOperations::Handler Create(Simulation::PlayerOperations::ClanActions&);
    bool MakeRequest(Simulation::PlayerOperations::Id, const Simulation::PlayerOperations::Parameters&, Request*) const override;
    bool CanStart(bool preview, Simulation::PlayerOperations::Parameters*) const override;
    void Start() override;

public:
    // XP2 declaration 0x26a6950
    // DWARF: virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    ~RansomClan() override;
};

} // namespace GameCore::Player::Operations
