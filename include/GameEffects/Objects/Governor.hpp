#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

#include <string>

namespace Simulation::Governors {

struct GovernorInterface : Modifiers::Events::ObjectInterface {
    virtual GameCore::Governor::Instance* EditGovernor() = 0;
    virtual const GameCore::Governor::Instance* GetGovernor() const = 0;
    virtual CityID GetGovernorComponentId() const = 0;
    virtual Int GetGovernorType() const = 0;
};

// The governor manager exposes assigned cities as sites.
struct AssignedCityInterface : Modifiers::Events::ObjectInterface {
    virtual Site* EditCity() = 0;
    virtual const Site* GetCity() const = 0;
    virtual CityID GetCityComponentId() const = 0;
};

}

namespace GameEffects::Objects {

// Governor and city IDs each have a fixed component type at this boundary.
class Governor final : public ModifierObject, public Simulation::Governors::GovernorInterface,
        public Simulation::Governors::AssignedCityInterface, public Simulation::Modifiers::Events::GameInterface,
        public Simulation::Modifiers::Events::PlayerInterface, public Simulation::Modifiers::Events::TeamInterface,
        public Simulation::Modifiers::Events::PlotInterface {
public:
    Governor(GameCore::Player::Governors& manager, const GameCore::Governor::Instance* governor, Simulation::Governors::Int subtype, Simulation::Governors::Int subvalue);
    Simulation::Modifiers::Events::ObjectInterface* QueryInterface(const Simulation::Modifiers::ObjectTypeId&, bool report);
    Simulation::Modifiers::ObjectTypeId GetTypeId() const override;
    bool Less(const ModifierObject& other) const override;
    bool Equal(const ModifierObject& other) const override;
    const GameCore::Governor::Instance* GetGovernor() const override;
    GameCore::Governor::Instance* EditGovernor() override;
    const Simulation::Governors::Site* GetCity() const override;
    Simulation::Governors::Site* EditCity() override;
    Simulation::Governors::Int GetGovernorType() const override;
    Simulation::Governors::Int GetGovernorSubType() const;
    Simulation::Governors::Int GetGovernorSubValue() const;
    Simulation::Governors::Int GetPlayerId() const override;
    Simulation::Initialization::Initializer* EditGame() override;
    const Simulation::Initialization::Initializer* GetGame() const override;
    GameCore::Player::Instance* EditPlayer() override;
    const GameCore::Player::Instance* GetPlayer() const override;
    Simulation::Governors::Int GetTeam() const override;
    const std::vector<Simulation::Governors::Int>* GetTeamPlayers() const override;
    Simulation::PlotCoord GetPlotLocation() const override;
    Simulation::Governors::CityID GetGovernorComponentId() const override;
    Simulation::Governors::CityID GetCityComponentId() const override;
    bool IsTemporary() const;
    bool IsFixedLocation() const;
    const GameCore::Map::IInstance::Plot* GetPlot() const override;
    Simulation::Governors::Int GetPlotIndex() const override;

    GameCore::Player::Governors& manager;
private:
    Simulation::Governors::CityID component_;
    Simulation::Governors::Int subtype_, subvalue_;

public:
    // XP2 declaration 0x23ebc00
    void Destruct();
    // XP2 declaration 0x23ebc40
    // DWARF: virtual std::__1::string GetTypeName() const;
    std::string GetTypeName() const;
    // XP2 declaration 0x23ebc80
    // DWARF: virtual std::__1::string GetName() const;
    std::string GetName() const;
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
