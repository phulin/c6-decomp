#pragma once

#include "c6/governors.hpp"
#include "c6/effect_owners.hpp"

namespace c6::governors {

// Governor and city IDs each have a fixed component type at this boundary.
class GovernorObject final : public modifiers::ModifierObject, public modifiers::events::GameInterface,
        public modifiers::events::PlayerInterface, public modifiers::events::TeamInterface,
        public modifiers::events::PlotInterface {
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
    Int GetPlayerId() const override;
    initialization::Initializer* EditGame() override;
    const initialization::Initializer* GetGame() const override;
    initialization::Player* EditPlayer() override;
    const initialization::Player* GetPlayer() const override;
    Int GetTeam() const override;
    const std::vector<Int>* GetTeamPlayers() const override;
    PlotCoord GetPlotLocation() const override;
    CityID GetGovernorComponentId() const;
    CityID GetCityComponentId() const;
    bool IsTemporary() const;
    bool IsFixedLocation() const;
    const Map::Plot* GetPlot() const override;
    Int GetPlotIndex() const override;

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
