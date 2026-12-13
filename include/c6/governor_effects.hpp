#pragma once

#include "c6/governors.hpp"
#include "c6/modifiers.hpp"

namespace c6::governors {

// Governor and city IDs each have a fixed component type at this boundary.
class GovernorObject final : public modifiers::ModifierObject {
public:
    GovernorObject(Governors& manager, const Instance* governor, Int subtype, Int subvalue);
    modifiers::ObjectTypeId GetTypeId() const override;
    bool Less(const modifiers::ModifierObject& other) const override;
    bool Equal(const modifiers::ModifierObject& other) const override;
    const Instance* GetGovernor() const;
    Instance* EditGovernor();
    const Site* GetCity() const;
    Site* EditCity();
    Int GetGovernorType() const;
    Int GetGovernorSubType() const;
    Int GetGovernorSubValue() const;
    Int GetPlayerId() const;
    CityID GetGovernorComponentId() const;
    CityID GetCityComponentId() const;
    bool IsTemporary() const;
    bool IsFixedLocation() const;
    const Map::Plot* GetPlot() const;
    Int GetPlotIndex() const;

    Governors& manager;
private:
    CityID component_;
    Int subtype_, subvalue_;

#if 0 // XP2 scaffold
// GameEffects::Objects::Governor
public:
    // XP2 declaration 0x23ebc00
    virtual ~GovernorObject();  // virtual slot 0
    // XP2 declaration 0x23ebd30
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);  // virtual slot 3
    // XP2 declaration 0x23ebeb0
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23ebc40
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23ebc80
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23ec410  stock effect-adapter
    virtual GameCore::Game::Instance * EditGame();  // virtual slot 29
    // XP2 declaration 0x23ec430  stock effect-adapter
    virtual const GameCore::Game::Instance * GetGame() const;  // virtual slot 30
    // XP2 declaration 0x23ec2d0  stock effect-adapter
    virtual GameCore::Player::Instance * EditPlayer();  // virtual slot 35
    // XP2 declaration 0x23ec360  stock effect-adapter
    virtual const GameCore::Player::Instance * GetPlayer() const;  // virtual slot 36
    // XP2 declaration 0x23ec580  stock effect-adapter
    virtual const GameCore::PlotCoord GetPlotLocation() const;  // virtual slot 40
    // XP2 declaration 0x23ec5f0  stock effect-adapter
    virtual const GameCore::TeamTypes GetTeam() const;  // virtual slot 42
    // XP2 declaration 0x23ec620  stock effect-adapter
    virtual const GameCore::Player::List * GetTeamPlayers() const;  // virtual slot 43
#endif // XP2 scaffold
};

bool ApplyGovernorRow(Governors&, Instance&, Site*, std::size_t row, bool remove);

// A per-player adapter over initialized promotion rows. Install before assignment.
// Its lifetime must end before the manager, cities and any effect subscribers.
class GovernorEffects {
public:
    GovernorEffects(Governors& manager, std::vector<modifiers::Definition> definitions,
                    modifiers::Resolve resolve = {});
    ~GovernorEffects();
    GovernorEffects(const GovernorEffects&) = delete;
    GovernorEffects& operator=(const GovernorEffects&) = delete;
    void Attach(Instance& governor, std::span<const std::size_t> rows);
    void Detach(const Instance& governor);
    void Clear();
    std::shared_ptr<GovernorObject> Find(const Instance& governor) const;
    modifiers::ModifierSystem system;
private:
    Governors& manager_;
    std::shared_ptr<GovernorObject> MakeOwner(const Instance& governor);
    std::vector<std::string> names_;
    std::map<CityID, std::shared_ptr<GovernorObject>, CityOrder> objects_;
    Int next_object_ = 1;
};

} // namespace c6::governors
