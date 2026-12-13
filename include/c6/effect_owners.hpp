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
    ImprovementReference(const found_city::World&, Component key, const Map::Plot*, Id type);
    bool operator==(const ImprovementReference&) const;

#if 0 // XP2 scaffold
// GameEffects::ImprovementReference
public:
    // XP2 declaration 0x242fe30
    ImprovementReference(const GameEffects::ImprovementReference &);
    // XP2 declaration 0x23de010
    ImprovementReference(const GameCore::Player::CityID owner, const GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementTypes improvement, const GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x242ea20
    static GameEffects::ImprovementReference Create(GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementInitializationParameters & kParams);
    // XP2 declaration 0x23de0a0
    bool operator<(const GameEffects::ImprovementReference & other) const;
#endif // XP2 scaffold
};

struct Objects;
using Game = initialization::Initializer;
using ReligionReference = std::pair<Id, Id>;
using BeliefReference = std::pair<Id, ReligionReference>;

struct ObjectInterface {
protected:
    virtual ~ObjectInterface() = default;
};

struct GameInterface : ObjectInterface {
    virtual Game* EditGame() = 0;
    virtual const Game* GetGame() const = 0;
};

struct TeamInterface : ObjectInterface {
    virtual Id GetTeam() const = 0;
    virtual const std::vector<Id>* GetTeamPlayers() const = 0;
};

struct PlayerInterface : ObjectInterface {
    virtual Player* EditPlayer() = 0;
    virtual const Player* GetPlayer() const = 0;
    virtual Id GetPlayerId() const = 0;
};

struct PlotInterface : ObjectInterface {
    virtual const Map::Plot* GetPlot() const = 0;
    virtual Id GetPlotIndex() const = 0;
    virtual PlotCoord GetPlotLocation() const = 0;
};

struct BeliefInterface : ObjectInterface {
    virtual BeliefReference GetBelief() const = 0;
};

struct ReligionInterface : ObjectInterface {
    virtual ReligionReference GetReligion() const = 0;
};

struct UnitInterface : ObjectInterface {
    virtual Unit* EditUnit() = 0;
    virtual const Unit* GetUnit() const = 0;
    virtual Component GetUnitComponentId() const = 0;
};

struct ImprovementInterface : ObjectInterface {
    virtual Id GetImprovement() const = 0;
};

struct DistrictInterface : ObjectInterface {
    virtual District* EditDistrict() = 0;
    virtual const District* GetDistrict() const = 0;
};

struct PlayerObject final : ModifierObject, GameInterface, TeamInterface, PlayerInterface {
    bool IsTemporary() const;
    Id GetPlayerSubType() const;
    Id GetPlayerSubValue() const;
    PlayerObject(Objects&, const Player*, Id subtype, Hash hash);
    ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject&) const override;
    Object GetPrimaryObject() override;
    const Player* GetPlayer() const override;
    Id GetPlayerId() const override;
    ObjectInterface* QueryInterface(const ObjectTypeId& type, bool report);
    Game* EditGame() override;
    const Game* GetGame() const override;
    Id GetTeam() const override;
    const std::vector<Id>* GetTeamPlayers() const override;
    Player* EditPlayer() override;

    Objects& objects;
    Id player, subtype;
    Hash hash;

#if 0 // XP2 scaffold
// GameEffects::Objects::Player
public:
    // XP2 declaration 0x23ed590
    virtual ~PlayerObject();  // virtual slot 0
    // XP2 declaration 0x23ed8c0
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23ed5f0
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23ed630
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23ed780
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
#endif // XP2 scaffold
};

struct UnitObject final : ModifierObject, UnitInterface, GameInterface, TeamInterface, PlayerInterface, PlotInterface {
    ObjectInterface* QueryInterface(const ObjectTypeId& type, bool report);
    bool IsTemporary() const;
    Id GetUnitSubType() const;
    Id GetUnitSubValue() const;
    bool IsFixedLocation() const;
    UnitObject(Objects&, const Unit*, Id subtype, Hash hash);
    ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject&) const override;
    Object GetPrimaryObject() override;
    const Unit* GetUnit() const override;
    Component GetUnitComponentId() const override;
    Id GetPlayerId() const override;
    Game* EditGame() override;
    const Game* GetGame() const override;
    Id GetTeam() const override;
    const std::vector<Id>* GetTeamPlayers() const override;
    Player* EditPlayer() override;
    const Player* GetPlayer() const override;
    const Map::Plot* GetPlot() const override;
    Id GetPlotIndex() const override;
    PlotCoord GetPlotLocation() const override;
    Unit* EditUnit() override;

    Objects& objects;
    Component key;
    Id subtype;
    Hash hash;

#if 0 // XP2 scaffold
// GameEffects::Objects::Unit
public:
    // XP2 declaration 0x23f0cc0
    virtual ~UnitObject();  // virtual slot 0
    // XP2 declaration 0x23f0f20
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23f0d30
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23f0d70
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23f1160
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
#endif // XP2 scaffold
};

// Query the live record on each dispatch. The object stores only its component ID.
struct CityInterface : ObjectInterface {
    virtual Component GetCityComponentId() const = 0;
    virtual City* EditCity() = 0;
    virtual City* GetCity() const = 0;
protected:
    ~CityInterface() = default;
};

struct CityObject final : ModifierObject, GameInterface, TeamInterface, PlayerInterface,
        PlotInterface, CityInterface {
    ObjectInterface* QueryInterface(const ObjectTypeId& type, bool report);
    bool IsTemporary() const;
    Id GetCitySubType() const;
    Id GetCitySubValue() const;
    bool IsFixedLocation() const;
    CityObject(Objects&, const City*, Id subtype, Hash hash);
    ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject&) const override;
    Object GetPrimaryObject() override;
    City* GetCity() const override;
    Component GetCityComponentId() const override;
    City* EditCity() override;
    Game* EditGame() override;
    const Game* GetGame() const override;
    Id GetTeam() const override;
    const std::vector<Id>* GetTeamPlayers() const override;
    Player* EditPlayer() override;
    const Player* GetPlayer() const override;
    Id GetPlayerId() const override;
    const Map::Plot* GetPlot() const override;
    Id GetPlotIndex() const override;
    PlotCoord GetPlotLocation() const override;

    Objects& objects;
    Component key;
    Id subtype;
    Hash hash;

#if 0 // XP2 scaffold
// GameEffects::Objects::City
public:
    // XP2 declaration 0x23e8ea0
    virtual ~CityObject();  // virtual slot 0
    // XP2 declaration 0x23e9140
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23e8f50
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23e8f90
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23e9310
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
#endif // XP2 scaffold
};

struct DistrictObject final : ModifierObject, GameInterface, TeamInterface, PlayerInterface,
        PlotInterface, DistrictInterface, CityInterface {
    bool IsTemporary() const;
    Id GetDistrictSubType() const;
    Id GetDistrictSubValue() const;
    Component GetDistrictComponentId() const;
    bool IsFixedLocation() const;
    DistrictObject(Objects&, const District*, Id subtype, Hash hash);
    ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject&) const override;
    Object GetPrimaryObject() override;
    const District* GetDistrict() const override;
    City* GetCity() const override;
    Component GetCityComponentId() const override;
    ObjectInterface* QueryInterface(const ObjectTypeId& type, bool report);
    District* EditDistrict() override;
    City* EditCity() override;
    Game* EditGame() override;
    const Game* GetGame() const override;
    Id GetTeam() const override;
    const std::vector<Id>* GetTeamPlayers() const override;
    Player* EditPlayer() override;
    const Player* GetPlayer() const override;
    Id GetPlayerId() const override;
    const Map::Plot* GetPlot() const override;
    Id GetPlotIndex() const override;
    PlotCoord GetPlotLocation() const override;

    Objects& objects;
    Component key;
    Id subtype;
    Hash hash;

#if 0 // XP2 scaffold
// GameEffects::Objects::District
public:
    // XP2 declaration 0x23e9f80
    virtual ~DistrictObject();  // virtual slot 0
    // XP2 declaration 0x23ea250
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23ea030
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23ea070
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23ea460
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
#endif // XP2 scaffold
};

struct BeliefObject final : ModifierObject, BeliefInterface, ReligionInterface, GameInterface {
    ObjectInterface* QueryInterface(const ObjectTypeId& type, bool report);
    bool IsTemporary() const;
    BeliefObject(Objects& objects, BeliefReference value);
    ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject&) const override;
    BeliefReference GetBelief() const override;
    ReligionReference GetReligion() const override;
    Game* EditGame() override;
    const Game* GetGame() const override;

    Id belief, player, religion;
    Objects& objects;

#if 0 // XP2 scaffold
// GameEffects::Objects::Belief
public:
    // XP2 declaration 0x23e86b0
    virtual ~BeliefObject();  // virtual slot 0
    // XP2 declaration 0x23e88a0
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23e86f0
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23e8730
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23e8a40
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
#endif // XP2 scaffold
};

struct ImprovementObject final : ModifierObject, ImprovementInterface, GameInterface, TeamInterface, PlayerInterface,
        PlotInterface, CityInterface {
    ObjectInterface* QueryInterface(const ObjectTypeId& type, bool report);
    bool IsTemporary() const;
    Id GetImprovement() const override;
    bool IsFixedLocation() const;
    ImprovementObject(Objects& objects, const ImprovementReference& reference);
    ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject&) const override;
    Component GetCityComponentId() const override;
    City* EditCity() override;
    City* GetCity() const override;
    Game* EditGame() override;
    const Game* GetGame() const override;
    Player* EditPlayer() override;
    const Player* GetPlayer() const override;
    Id GetPlayerId() const override;
    Id GetTeam() const override;
    const std::vector<Id>* GetTeamPlayers() const override;
    const Map::Plot* GetPlot() const override;
    Id GetPlotIndex() const override;
    PlotCoord GetPlotLocation() const override;

    ImprovementReference reference;
    Objects& objects;

#if 0 // XP2 scaffold
// GameEffects::Objects::Improvement
public:
    // XP2 declaration 0x23ec980
    virtual ~ImprovementObject();  // virtual slot 0
    // XP2 declaration 0x23ecc60
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23ec9c0
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23eca00
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23ece00
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
#endif // XP2 scaffold
};

struct TeamObject final : ModifierObject, GameInterface, TeamInterface, PlayerInterface {
    ObjectInterface* QueryInterface(const ObjectTypeId& type, bool report);
    TeamObject(Objects& objects, Id team);
    ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject&) const override;
    bool IsTemporary() const;
    Id GetTeam() const override;
    Game* EditGame() override;
    const Game* GetGame() const override;
    Player* EditPlayer() override;
    const Player* GetPlayer() const override;
    Id GetPlayerId() const override;
    const std::vector<Id>* GetTeamPlayers() const override;

    Id team;
    Objects& objects;

#if 0 // XP2 scaffold
// GameEffects::Objects::Team
public:
    // XP2 declaration 0x23ef800
    virtual ~TeamObject();  // virtual slot 0
    // XP2 declaration 0x23efaf0
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23ef840
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23ef880
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23efa00
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
#endif // XP2 scaffold
};

struct Objects {
    found_city::World& world;
    const plot_yield::Rules& plots;
    std::function<District*(Component)> district;
    std::function<void(const ModifierObject&, ObjectTypeId)> unsupported_interface{};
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
