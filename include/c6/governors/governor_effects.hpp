#pragma once

#include "xp2/types.hpp"

#include "c6/governors/governors.hpp"
#include "c6/modifiers/events/effect_owners.hpp"

namespace c6::governors {

struct GovernorInterface : modifiers::events::ObjectInterface {
    virtual Instance* EditGovernor() = 0;
    virtual const Instance* GetGovernor() const = 0;
    virtual CityID GetGovernorComponentId() const = 0;
    virtual Int GetGovernorType() const = 0;
};

// The governor manager exposes assigned cities as sites.
struct AssignedCityInterface : modifiers::events::ObjectInterface {
    virtual Site* EditCity() = 0;
    virtual const Site* GetCity() const = 0;
    virtual CityID GetCityComponentId() const = 0;
};

// Governor and city IDs each have a fixed component type at this boundary.
class GovernorObject final : public modifiers::ModifierObject, public GovernorInterface,
        public AssignedCityInterface, public modifiers::events::GameInterface,
        public modifiers::events::PlayerInterface, public modifiers::events::TeamInterface,
        public modifiers::events::PlotInterface {
public:
    GovernorObject(Governors& manager, const Instance* governor, Int subtype, Int subvalue);
    modifiers::events::ObjectInterface* QueryInterface(const modifiers::ObjectTypeId&, bool report);
    modifiers::ObjectTypeId GetTypeId() const override;
    bool Less(const modifiers::ModifierObject& other) const override;
    bool Equal(const modifiers::ModifierObject& other) const override;
    const Instance* GetGovernor() const override;
    Instance* EditGovernor() override;
    const Site* GetCity() const override;
    Site* EditCity() override;
    Int GetGovernorType() const override;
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
    CityID GetGovernorComponentId() const override;
    CityID GetCityComponentId() const override;
    bool IsTemporary() const;
    bool IsFixedLocation() const;
    const Map::Plot* GetPlot() const override;
    Int GetPlotIndex() const override;

    Governors& manager;
private:
    CityID component_;
    Int subtype_, subvalue_;

public:
    // XP2 declaration 0x23ebc00
    void Destruct();
    // XP2 declaration 0x23ebc40
    // DWARF: virtual std::__1::string GetTypeName() const;
    ::xp2::Type<"std::__1::string"> GetTypeName() const;
    // XP2 declaration 0x23ebc80
    // DWARF: virtual std::__1::string GetName() const;
    ::xp2::Type<"std::__1::string"> GetName() const;
    // XP2 declaration 0x23ebeb0
    // DWARF: virtual std::__1::string ToString() const;
    ::xp2::Type<"std::__1::string"> ToString() const;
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
    std::function<void(const modifiers::ModifierObject&, modifiers::ObjectTypeId)> unsupported_interface{};
private:
    Governors& manager_;
    std::shared_ptr<GovernorObject> MakeOwner(const Instance& governor);
    std::vector<std::string> names_;
    std::map<CityID, std::shared_ptr<GovernorObject>, CityOrder> objects_;
    Int next_object_ = 1;
};

} // namespace c6::governors
