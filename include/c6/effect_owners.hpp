#pragma once

#include "c6/game_effect_events.hpp"
#include "c6/unit_lifetime.hpp"

namespace c6::modifiers::events {

using Player = initialization::Player;
using Unit = initialization::StartingUnit;
using City = found_city::Record;
using District = DistrictWork;
using Hash = std::uint32_t;
using Component = NotificationTarget;

enum class Source { belief, building, civic, district, government, improvement, policy, project, technology,
                    ability, promotion, great_person_birth };

struct Rule {
    Hash hash;
    std::vector<std::string> modifiers;
};

struct ImprovementReference {
    Component city{-1, 2, UINT32_MAX};
    Id plot = -1, type = -1, owner = -1;
    ImprovementReference();
    ImprovementReference(const found_city::World&, const Map::Plot*, Id type);
    ImprovementReference(const found_city::World&, const Map::Plot*, Id type, Id owner);
    bool operator==(const ImprovementReference&) const;
};

struct Objects;

struct PlayerObject final : ModifierObject {
    PlayerObject(Objects&, const Player*, Id subtype, Hash hash);
    ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject&) const override;
    Object GetPrimaryObject() override;
    const Player* GetPlayer() const;
    Id GetPlayerId() const;
    Objects& objects;
    Id player, subtype;
    Hash hash;
};

struct UnitObject final : ModifierObject {
    UnitObject(Objects&, const Unit*, Id subtype, Hash hash);
    ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject&) const override;
    Object GetPrimaryObject() override;
    const Unit* GetUnit() const;
    Component GetUnitComponentId() const;
    Id GetPlayerId() const;
    Objects& objects;
    Component key;
    Id subtype;
    Hash hash;
};

// Query the live record on each dispatch. The object stores only its component ID.
struct CityInterface {
    virtual City* GetCity() const = 0;
protected:
    ~CityInterface() = default;
};

struct CityObject final : ModifierObject, CityInterface {
    CityObject(Objects&, const City*, Id subtype, Hash hash);
    ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject&) const override;
    Object GetPrimaryObject() override;
    City* GetCity() const override;
    Component GetCityComponentId() const;
    Objects& objects;
    Component key;
    Id subtype;
    Hash hash;
};

struct DistrictObject final : ModifierObject, CityInterface {
    DistrictObject(Objects&, const District*, Id subtype, Hash hash);
    ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject&) const override;
    Object GetPrimaryObject() override;
    const District* GetDistrict() const;
    City* GetCity() const override;
    Component GetCityComponentId() const;
    Objects& objects;
    Component key;
    Id subtype;
    Hash hash;
};

struct BeliefObject final : ModifierObject {
    BeliefObject(Id belief, Id player, Id religion)
        : ModifierObject(0), belief(belief), player(player), religion(religion) {}
    ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject&) const override;
    Id belief, player, religion;
};

struct ImprovementObject final : ModifierObject {
    explicit ImprovementObject(ImprovementReference reference) : ModifierObject(0), reference(reference) {}
    ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject&) const override;
    Component GetCityComponentId() const;
    ImprovementReference reference;
};

struct TeamObject final : ModifierObject {
    explicit TeamObject(Id team) : ModifierObject(0), team(team) {}
    ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject&) const override;
    bool IsTemporary() const;
    Id GetTeam() const;
    Id team;
};

struct Objects {
    found_city::World& world;
    const plot_yield::Rules& plots;
    std::function<const District*(Component)> district;
    ObjectPool pool{};
    std::map<std::pair<Source, Id>, Rule> rules{};

    Object MakeObject(const Player*);
    Object MakeObject(const Player*, Id subtype, Hash hash);
    Object MakeObject(const Unit*);
    Object MakeObject(const Unit*, Id subtype, Hash hash);
    Object MakeObject(const City*);
    Object MakeObject(const City*, Id subtype, Hash hash);
    Object MakeObject(const District*);
    Object MakeObject(const District*, Id subtype, Hash hash);
    Object MakeObject(Id belief, Id player, Id religion);
    Object MakeBuilding(const District*, Id);
    Object MakeCivic(const Player*, Id);
    Object MakeGovernment(const Player*, Id);
    Object MakePolicy(const Player*, Id);
    Object MakeTechnology(const Player*, Id);
    Object MakePromotion(const Unit*, Id);
    Object MakeAbility(const Unit*, Id);
    City* FindCity(Component) const;
};

} // namespace c6::modifiers::events
