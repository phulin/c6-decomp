#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/IImprovementInterface.hpp"
#include "GameEffects/EventInterfaces.hpp"
#include "GameEffects/GameEvents.hpp"
#include "GameCore/Player/ComponentID.hpp"

#include <string>

namespace GameCore { struct ImprovementInitializationParameters; }
namespace GameCore::City { struct Placement; }
namespace GameCore::Map::Improvement { struct Yields; }

namespace Simulation::Modifiers::Events {

using Player = GameCore::Player::Instance;
using Unit = GameCore::Unit::Instance;
using City = GameCore::City::Instance;
using District = GameCore::District::Instance;
using Hash = std::uint32_t;
using Component = GameCore::Player::ComponentID;

enum class Source { belief, building, civic, district, government, improvement, policy, project, technology,
                    ability, promotion, great_person_birth };

struct Rule {
    Hash hash;
    std::vector<std::string> modifiers;
};

}

namespace GameEffects {

struct ICityInterface : IModifierObjectInterface {
    ICityInterface();
    static ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameCore::City::Instance* EditCity() = 0;
    virtual const GameCore::City::Instance* GetCity() const = 0;
    virtual GameCore::Player::ComponentID GetCityComponentId() const = 0;
};

struct IPlayerInterface : IModifierObjectInterface {
    IPlayerInterface();
    virtual GameCore::Player::Instance* EditPlayer() = 0;
    virtual const GameCore::Player::Instance* GetPlayer() const = 0;
    virtual GameCore::PlayerTypes GetPlayerId() const = 0;
    static Simulation::Modifiers::ObjectTypeId GetInterfaceTypeId();
};

struct ImprovementReference {
    Simulation::Modifiers::Events::Component city{GameCore::PlayerTypes(-1), UINT32_MAX, GameCore::Player::ComponentID::CITY};
    Simulation::Modifiers::Id plot = -1, type = -1, owner = -1;
    ImprovementReference();
    static ImprovementReference Create(GameCore::Map::Plot::Instance*, const GameCore::ImprovementInitializationParameters&);
    static ImprovementReference Create(const GameCore::City::Placement&, const GameCore::Map::IInstance::Plot*, const GameCore::ImprovementInitializationParameters&);
    ImprovementReference(const GameCore::City::Placement&, const GameCore::Map::IInstance::Plot*, Simulation::Modifiers::Id type);
    ImprovementReference(const GameCore::City::Placement&, const GameCore::Map::IInstance::Plot*, Simulation::Modifiers::Id type, Simulation::Modifiers::Id owner);
    ImprovementReference(const GameCore::City::Placement&, Simulation::Modifiers::Events::Component key, const GameCore::Map::IInstance::Plot*, Simulation::Modifiers::Id type);
    bool operator==(const ImprovementReference&) const;

public:
    ImprovementReference(Simulation::Modifiers::Events::Component city, const GameCore::Map::IInstance::Plot* plot, Simulation::Modifiers::Id type, Simulation::Modifiers::Id owner);
    // XP2 declaration 0x23de0a0
    bool operator<(const GameEffects::ImprovementReference & other) const;
    // XP2 declaration 0x242fe30
    ImprovementReference(const ImprovementReference&);
    ImprovementReference& operator=(const ImprovementReference&) = default;
};

} // namespace GameEffects

namespace Simulation::Modifiers::Events {

using ReligionReference = std::pair<Id, Id>;
using BeliefReference = std::pair<Id, ReligionReference>;

using PlayerInterface = GameEffects::IPlayerInterface;

using UnitInterface = GameEffects::IUnitInterface;

using ImprovementInterface = GameEffects::IImprovementInterface;


}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ed590
struct Player final : ModifierObject, IPlayerInterface, ITeamInterface, IGameInterface,
        Simulation::Modifiers::Events::GameContext {
    bool IsTemporary() const;
    Simulation::Modifiers::Id GetPlayerSubType() const;
    Simulation::Modifiers::Id GetPlayerSubValue() const;
    Player(Simulation::Modifiers::Events::Objects&, const Simulation::Modifiers::Events::Player*, Simulation::Modifiers::Id subtype, Simulation::Modifiers::Events::Hash hash);
    Simulation::Modifiers::ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject&) const override;
    Simulation::Modifiers::Object GetPrimaryObject() override;
    const Simulation::Modifiers::Events::Player* GetPlayer() const override;
    GameCore::PlayerTypes GetPlayerId() const override;
    Simulation::Modifiers::Events::ObjectInterface* QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) override;
    GameCore::Game::Instance* EditGame() override;
    const GameCore::Game::Instance* GetGame() const override;
    Simulation::Initialization::Initializer* GetInitializer() const override;
    GameCore::TeamTypes GetTeam() const override;
    const GameCore::Player::List* GetTeamPlayers() const override;
    Simulation::Modifiers::Events::Player* EditPlayer() override;

    Simulation::Modifiers::Events::Objects& objects;
    Simulation::Modifiers::Id player, subtype;
    Simulation::Modifiers::Events::Hash hash;

public:
    // XP2 declaration 0x23ed5f0
    // DWARF: virtual std::__1::string GetTypeName() const;
    std::string GetTypeName() const override;
    // XP2 declaration 0x23ed630
    // DWARF: virtual std::__1::string GetName() const;
    std::string GetName() const override;
    // XP2 declaration 0x23ed780
    bool operator<(const GameEffects::IModifierObject & rhs) const override;
    // XP2 declaration 0x23ed8c0
    // DWARF: virtual std::__1::string ToString() const;
    std::string ToString() const;
};

// Linux XP2 RVA 0x23f0cc0
struct Unit final : ModifierObject, IUnitInterface, IPlayerInterface, IPlotInterface, ITeamInterface,
        IGameInterface, Simulation::Modifiers::Events::GameContext {
    Simulation::Modifiers::Events::ObjectInterface* QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) override;
    bool IsTemporary() const;
    Simulation::Modifiers::Id GetUnitSubType() const;
    Simulation::Modifiers::Id GetUnitSubValue() const;
    bool IsFixedLocation() const override;
    Unit(Simulation::Modifiers::Events::Objects&, const Simulation::Modifiers::Events::Unit*, Simulation::Modifiers::Id subtype, Simulation::Modifiers::Events::Hash hash);
    Simulation::Modifiers::ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject&) const override;
    Simulation::Modifiers::Object GetPrimaryObject() override;
    const Simulation::Modifiers::Events::Unit* GetUnit() const override;
    Simulation::Modifiers::Events::Component GetUnitComponentId() const override;
    GameCore::PlayerTypes GetPlayerId() const override;
    GameCore::Game::Instance* EditGame() override;
    const GameCore::Game::Instance* GetGame() const override;
    Simulation::Initialization::Initializer* GetInitializer() const override;
    GameCore::TeamTypes GetTeam() const override;
    const GameCore::Player::List* GetTeamPlayers() const override;
    Simulation::Modifiers::Events::Player* EditPlayer() override;
    const Simulation::Modifiers::Events::Player* GetPlayer() const override;
    GameEffects::PlotReference GetPlot() const override;
    const GameCore::Map::IInstance::Plot* GeometryPlot() const;
    Simulation::Modifiers::Id GetPlotIndex() const override;
    Simulation::PlotCoord GetPlotLocation() const override;
    Simulation::Modifiers::Events::Unit* EditUnit() override;

    Simulation::Modifiers::Events::Objects& objects;
    Simulation::Modifiers::Events::Component key;
    Simulation::Modifiers::Id subtype;
    Simulation::Modifiers::Events::Hash hash;

public:
    // XP2 declaration 0x23f0d30
    // DWARF: virtual std::__1::string GetTypeName() const;
    std::string GetTypeName() const override;
    // XP2 declaration 0x23f0d70
    // DWARF: virtual std::__1::string GetName() const;
    std::string GetName() const override;
    // XP2 declaration 0x23f0f20
    // DWARF: virtual std::__1::string ToString() const;
    std::string ToString() const;
    // XP2 declaration 0x23f1160
    bool operator<(const GameEffects::IModifierObject & rhs) const override;
};

} // namespace GameEffects::Objects

namespace Simulation::Modifiers::Events {

using CityInterface = GameEffects::ICityInterface;

}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e8ea0
struct City final : ModifierObject, ICityInterface, IPlayerInterface, IPlotInterface, ITeamInterface,
        IGameInterface, Simulation::Modifiers::Events::GameContext {
    Simulation::Modifiers::Events::ObjectInterface* QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) override;
    bool IsTemporary() const;
    Simulation::Modifiers::Id GetCitySubType() const;
    Simulation::Modifiers::Id GetCitySubValue() const;
    bool IsFixedLocation() const override;
    City(Simulation::Modifiers::Events::Objects&, const Simulation::Modifiers::Events::City*, Simulation::Modifiers::Id subtype, Simulation::Modifiers::Events::Hash hash);
    Simulation::Modifiers::ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject&) const override;
    Simulation::Modifiers::Object GetPrimaryObject() override;
    const Simulation::Modifiers::Events::City* GetCity() const override;
    Simulation::Modifiers::Events::Component GetCityComponentId() const override;
    Simulation::Modifiers::Events::City* EditCity() override;
    GameCore::Game::Instance* EditGame() override;
    const GameCore::Game::Instance* GetGame() const override;
    Simulation::Initialization::Initializer* GetInitializer() const override;
    GameCore::TeamTypes GetTeam() const override;
    const GameCore::Player::List* GetTeamPlayers() const override;
    Simulation::Modifiers::Events::Player* EditPlayer() override;
    const Simulation::Modifiers::Events::Player* GetPlayer() const override;
    GameCore::PlayerTypes GetPlayerId() const override;
    GameEffects::PlotReference GetPlot() const override;
    const GameCore::Map::IInstance::Plot* GeometryPlot() const;
    Simulation::Modifiers::Id GetPlotIndex() const override;
    Simulation::PlotCoord GetPlotLocation() const override;

    Simulation::Modifiers::Events::Objects& objects;
    Simulation::Modifiers::Events::Component key;
    Simulation::Modifiers::Id subtype;
    Simulation::Modifiers::Events::Hash hash;

public:
    // XP2 declaration 0x23e8f50
    // DWARF: virtual std::__1::string GetTypeName() const;
    std::string GetTypeName() const override;
    // XP2 declaration 0x23e8f90
    // DWARF: virtual std::__1::string GetName() const;
    std::string GetName() const override;
    // XP2 declaration 0x23e9140
    // DWARF: virtual std::__1::string ToString() const;
    std::string ToString() const;
    // XP2 declaration 0x23e9310
    bool operator<(const GameEffects::IModifierObject & rhs) const override;
};

struct District final : ModifierObject, IDistrictInterface, ICityInterface, IPlayerInterface,
        IPlotInterface, ITeamInterface, IGameInterface, Simulation::Modifiers::Events::GameContext {
    bool IsTemporary() const;
    Simulation::Modifiers::Id GetDistrictSubType() const;
    Simulation::Modifiers::Id GetDistrictSubValue() const;
    Simulation::Modifiers::Events::Component GetDistrictComponentId() const override;
    bool IsFixedLocation() const override;
    District(Simulation::Modifiers::Events::Objects&, const Simulation::Modifiers::Events::District*, Simulation::Modifiers::Id subtype, Simulation::Modifiers::Events::Hash hash);
    Simulation::Modifiers::ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject&) const override;
    Simulation::Modifiers::Object GetPrimaryObject() override;
    const Simulation::Modifiers::Events::District* GetDistrict() const override;
    const Simulation::Modifiers::Events::City* GetCity() const override;
    Simulation::Modifiers::Events::Component GetCityComponentId() const override;
    Simulation::Modifiers::Events::ObjectInterface* QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) override;
    Simulation::Modifiers::Events::District* EditDistrict() override;
    Simulation::Modifiers::Events::City* EditCity() override;
    GameCore::Game::Instance* EditGame() override;
    const GameCore::Game::Instance* GetGame() const override;
    Simulation::Initialization::Initializer* GetInitializer() const override;
    GameCore::TeamTypes GetTeam() const override;
    const GameCore::Player::List* GetTeamPlayers() const override;
    Simulation::Modifiers::Events::Player* EditPlayer() override;
    const Simulation::Modifiers::Events::Player* GetPlayer() const override;
    GameCore::PlayerTypes GetPlayerId() const override;
    GameEffects::PlotReference GetPlot() const override;
    const GameCore::Map::IInstance::Plot* GeometryPlot() const;
    Simulation::Modifiers::Id GetPlotIndex() const override;
    Simulation::PlotCoord GetPlotLocation() const override;

    Simulation::Modifiers::Events::Objects& objects;
    Simulation::Modifiers::Events::Component key;
    Simulation::Modifiers::Id subtype;
    Simulation::Modifiers::Events::Hash hash;

public:
    ~District() override;
    // XP2 declaration 0x23ea030
    // DWARF: virtual std::__1::string GetTypeName() const;
    std::string GetTypeName() const override;
    // XP2 declaration 0x23ea070
    // DWARF: virtual std::__1::string GetName() const;
    std::string GetName() const override;
    // XP2 declaration 0x23ea250
    // DWARF: virtual std::__1::string ToString() const;
    std::string ToString() const;
    // XP2 declaration 0x23ea460
    bool operator<(const GameEffects::IModifierObject & rhs) const override;
};

// Linux XP2 RVA 0x23e86b0
struct Belief final : ModifierObject, IBeliefInterface, IReligionInterface, IGameInterface,
        Simulation::Modifiers::Events::GameContext {
    Simulation::Modifiers::Events::ObjectInterface* QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) override;
    bool IsTemporary() const;
    Belief(Simulation::Modifiers::Events::Objects& objects, Simulation::Modifiers::Events::BeliefReference value);
    Simulation::Modifiers::ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject&) const override;
    const GameEffects::BeliefReference GetBelief() const override;
    const GameEffects::ReligionReference GetReligion() const override;
    GameCore::Game::Instance* EditGame() override;
    const GameCore::Game::Instance* GetGame() const override;
    Simulation::Initialization::Initializer* GetInitializer() const override;

    Simulation::Modifiers::Id belief, player, religion;
    Simulation::Modifiers::Events::Objects& objects;

public:
    // XP2 declaration 0x23e86f0
    // DWARF: virtual std::__1::string GetTypeName() const;
    std::string GetTypeName() const override;
    // XP2 declaration 0x23e8730
    // DWARF: virtual std::__1::string GetName() const;
    std::string GetName() const override;
    // XP2 declaration 0x23e88a0
    // DWARF: virtual std::__1::string ToString() const;
    std::string ToString() const;
    // XP2 declaration 0x23e8a40
    bool operator<(const GameEffects::IModifierObject & rhs) const override;
};

// Linux XP2 RVA 0x23ec980
struct Improvement final : ModifierObject, ICityInterface,
        Simulation::Modifiers::Events::ImprovementInterface, IPlotInterface, IPlayerInterface,
        ITeamInterface, IGameInterface, Simulation::Modifiers::Events::GameContext {
    Simulation::Modifiers::Events::ObjectInterface* QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) override;
    bool IsTemporary() const;
    GameCore::ImprovementTypes GetImprovement() const override;
    bool IsFixedLocation() const override;
    Improvement(Simulation::Modifiers::Events::Objects& objects, const GameEffects::ImprovementReference& reference);
    Simulation::Modifiers::ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject&) const override;
    Simulation::Modifiers::Events::Component GetCityComponentId() const override;
    Simulation::Modifiers::Events::City* EditCity() override;
    const Simulation::Modifiers::Events::City* GetCity() const override;
    GameCore::Game::Instance* EditGame() override;
    const GameCore::Game::Instance* GetGame() const override;
    Simulation::Initialization::Initializer* GetInitializer() const override;
    Simulation::Modifiers::Events::Player* EditPlayer() override;
    const Simulation::Modifiers::Events::Player* GetPlayer() const override;
    GameCore::PlayerTypes GetPlayerId() const override;
    GameCore::TeamTypes GetTeam() const override;
    const GameCore::Player::List* GetTeamPlayers() const override;
    GameEffects::PlotReference GetPlot() const override;
    const GameCore::Map::IInstance::Plot* GeometryPlot() const;
    Simulation::Modifiers::Id GetPlotIndex() const override;
    Simulation::PlotCoord GetPlotLocation() const override;

    GameEffects::ImprovementReference reference;
    Simulation::Modifiers::Events::Objects& objects;

public:
    // XP2 declaration 0x23ec9c0
    // DWARF: virtual std::__1::string GetTypeName() const;
    std::string GetTypeName() const override;
    // XP2 declaration 0x23eca00
    // DWARF: virtual std::__1::string GetName() const;
    std::string GetName() const override;
    // XP2 declaration 0x23ecc60
    // DWARF: virtual std::__1::string ToString() const;
    std::string ToString() const;
    // XP2 declaration 0x23ece00
    bool operator<(const GameEffects::IModifierObject & rhs) const override;
};

// Linux XP2 RVA 0x23ef800
struct Team final : ModifierObject, IPlayerInterface, ITeamInterface, IGameInterface,
        Simulation::Modifiers::Events::GameContext {
    Simulation::Modifiers::Events::ObjectInterface* QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) override;
    Team(Simulation::Modifiers::Events::Objects& objects, Simulation::Modifiers::Id team);
    Simulation::Modifiers::ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject&) const override;
    bool IsTemporary() const;
    GameCore::TeamTypes GetTeam() const override;
    GameCore::Game::Instance* EditGame() override;
    const GameCore::Game::Instance* GetGame() const override;
    Simulation::Initialization::Initializer* GetInitializer() const override;
    Simulation::Modifiers::Events::Player* EditPlayer() override;
    const Simulation::Modifiers::Events::Player* GetPlayer() const override;
    GameCore::PlayerTypes GetPlayerId() const override;
    const GameCore::Player::List* GetTeamPlayers() const override;

    Simulation::Modifiers::Id team;
    Simulation::Modifiers::Events::Objects& objects;

public:
    // XP2 declaration 0x23ef840
    // DWARF: virtual std::__1::string GetTypeName() const;
    std::string GetTypeName() const override;
    // XP2 declaration 0x23ef880
    // DWARF: virtual std::__1::string GetName() const;
    std::string GetName() const override;
    // XP2 declaration 0x23efa00
    bool operator<(const GameEffects::IModifierObject & rhs) const override;
    // XP2 declaration 0x23efaf0
    // DWARF: virtual std::__1::string ToString() const;
    std::string ToString() const;
};

} // namespace GameEffects::Objects

namespace Simulation::Modifiers::Events {

struct Objects {
    GameCore::City::Placement& world;
    const GameCore::Map::Improvement::Yields& plots;
    std::function<District*(Component)> district;
    std::function<void(const GameEffects::Objects::ModifierObject&, ObjectTypeId)> unsupported_interface{};
    GameEffects::ObjectPool pool{};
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
    const Player* FindPlayer(Id) const;
};

} // namespace Simulation::Modifiers::Events
