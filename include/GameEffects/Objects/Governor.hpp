#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

#include <string>

namespace GameEffects::Objects {

// Governor and city IDs each have a fixed component type at this boundary.
// Linux XP2 RVA 0x23ebc00
class Governor final : public ModifierObject, public IGovernorInterface, public ICityInterface,
        public IGameInterface, public IPlayerInterface, public IPlotInterface, public ITeamInterface,
        public Simulation::Modifiers::Events::GameContext {
public:
    Governor(GameCore::Player::Governors& manager, const GameCore::Governor::Instance* governor, Simulation::Governors::Int subtype, Simulation::Governors::Int subvalue);
    Simulation::Modifiers::Events::ObjectInterface* QueryInterface(const Simulation::Modifiers::ObjectTypeId&, bool report) override;
    Simulation::Modifiers::ObjectTypeId GetTypeId() const override;
    bool operator<(const GameEffects::IModifierObject& other) const override;
    bool Equal(const ModifierObject& other) const override;
    const GameCore::Governor::Instance* GetGovernor() const override;
    GameCore::Governor::Instance* EditGovernor() override;
    const GameCore::City::Instance* GetCity() const override;
    GameCore::City::Instance* EditCity() override;
    GameCore::GovernorTypes GetGovernorType() const override;
    Simulation::Governors::Int GetGovernorSubType() const;
    Simulation::Governors::Int GetGovernorSubValue() const;
    GameCore::PlayerTypes GetPlayerId() const override;
    GameCore::Game::Instance* EditGame() override;
    const GameCore::Game::Instance* GetGame() const override;
    Simulation::Initialization::Initializer* GetInitializer() const override;
    GameCore::Player::Instance* EditPlayer() override;
    const GameCore::Player::Instance* GetPlayer() const override;
    GameCore::TeamTypes GetTeam() const override;
    const GameCore::Player::List* GetTeamPlayers() const override;
    Simulation::PlotCoord GetPlotLocation() const override;
    GameCore::Player::ComponentID GetGovernorComponentId() const override;
    GameCore::Player::ComponentID GetCityComponentId() const override;
    bool IsTemporary() const;
    bool IsFixedLocation() const override;
    GameEffects::PlotReference GetPlot() const override;
    const GameCore::Map::IInstance::Plot* GeometryPlot() const;
    Simulation::Governors::Int GetPlotIndex() const override;

    GameCore::Player::Governors& manager;
private:
    Simulation::Governors::CityID component_;
    Simulation::Governors::Int subtype_, subvalue_;

public:
    // XP2 declaration 0x23ebc40
    // DWARF: virtual std::__1::string GetTypeName() const;
    std::string GetTypeName() const override;
    // XP2 declaration 0x23ebc80
    // DWARF: virtual std::__1::string GetName() const;
    std::string GetName() const override;
    // XP2 declaration 0x23ebeb0
    // DWARF: virtual std::__1::string ToString() const;
    std::string ToString() const;
};

} // namespace GameEffects::Objects

namespace Simulation::Governors {

bool ApplyGovernorRow(GameCore::Player::Governors&, GameCore::Governor::Instance&, Site*, std::size_t row, bool remove);

// A per-player adapter over initialized promotion rows. Install before assignment.
// Its lifetime must end before the manager, cities and any effect subscribers.
class GovernorEffects {
public:
    GovernorEffects(GameCore::Player::Governors& manager, std::vector<Modifiers::Definition> definitions,
                    Modifiers::Resolve resolve = {});
    ~GovernorEffects();
    GovernorEffects(const GovernorEffects&) = delete;
    GovernorEffects& operator=(const GovernorEffects&) = delete;
    void Attach(GameCore::Governor::Instance& governor, std::span<const std::size_t> rows);
    void Detach(const GameCore::Governor::Instance& governor);
    void Clear();
    std::shared_ptr<GameEffects::Objects::Governor> Find(const GameCore::Governor::Instance& governor) const;
    GameEffects::ModifierSystem system;
    std::function<void(const GameEffects::Objects::ModifierObject&, Modifiers::ObjectTypeId)> unsupported_interface{};
private:
    GameCore::Player::Governors& manager_;
    std::shared_ptr<GameEffects::Objects::Governor> MakeOwner(const GameCore::Governor::Instance& governor);
    std::vector<std::string> names_;
    std::map<CityID, std::shared_ptr<GameEffects::Objects::Governor>, CityOrder> objects_;
    Int next_object_ = 1;
};

} // namespace Simulation::Governors
