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

#if 0 // XP2 scaffold
// GameEffects::ImprovementReference
public:
    // XP2 declaration 0x242fe30
    ImprovementReference(const GameEffects::ImprovementReference &);
    // XP2 declaration 0x23ddf40  stock constructor
    ImprovementReference(const GameCore::Player::CityID owner, const GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementTypes eImprovement);
    // XP2 declaration 0x23de010
    ImprovementReference(const GameCore::Player::CityID owner, const GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementTypes improvement, const GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x242ea20
    static GameEffects::ImprovementReference Create(GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementInitializationParameters & kParams);
    // XP2 declaration 0x23de0a0
    bool operator<(const GameEffects::ImprovementReference & other) const;
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Objects::Player
public:
    // XP2 declaration 0x23ed590
    virtual ~PlayerObject();  // virtual slot 0
    // XP2 declaration 0x23ed690  stock effect-adapter
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);  // virtual slot 3
    // XP2 declaration 0x23ed8c0
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23eda10
    virtual bool IsTemporary() const;  // virtual slot 10
    // XP2 declaration 0x23ed5f0
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23ed630
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23ed780
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
    // XP2 declaration 0x23eda20
    GameEffects::PlayerSubType GetPlayerSubType() const;
    // XP2 declaration 0x23eda30
    int32_t GetPlayerSubValue() const;
    // XP2 declaration 0x23edb30  stock effect-adapter
    virtual GameCore::Game::Instance * EditGame();  // virtual slot 26
    // XP2 declaration 0x23edb50  stock effect-adapter
    virtual const GameCore::Game::Instance * GetGame() const;  // virtual slot 27
    // XP2 declaration 0x23edac0  stock effect-adapter
    virtual const GameCore::TeamTypes GetTeam() const;  // virtual slot 28
    // XP2 declaration 0x23edaf0  stock effect-adapter
    virtual const GameCore::Player::List * GetTeamPlayers() const;  // virtual slot 29
    // XP2 declaration 0x23eda40  stock effect-adapter
    virtual GameCore::Player::Instance * EditPlayer();  // virtual slot 30
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Objects::Unit
public:
    // XP2 declaration 0x23f0cc0
    virtual ~UnitObject();  // virtual slot 0
    // XP2 declaration 0x23f0dd0
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);  // virtual slot 3
    // XP2 declaration 0x23f0f20
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23f12b0
    virtual bool IsTemporary() const;  // virtual slot 10
    // XP2 declaration 0x23f0d30
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23f0d70
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23f1160
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
    // XP2 declaration 0x23f12c0
    GameEffects::UnitSubType GetUnitSubType() const;
    // XP2 declaration 0x23f12d0
    int32_t GetUnitSubValue() const;
    // XP2 declaration 0x23f1530  stock effect-adapter
    virtual GameCore::Game::Instance * EditGame();  // virtual slot 26
    // XP2 declaration 0x23f1550  stock effect-adapter
    virtual const GameCore::Game::Instance * GetGame() const;  // virtual slot 27
    // XP2 declaration 0x23f14c0  stock effect-adapter
    virtual const GameCore::TeamTypes GetTeam() const;  // virtual slot 28
    // XP2 declaration 0x23f14f0  stock effect-adapter
    virtual const GameCore::Player::List * GetTeamPlayers() const;  // virtual slot 29
    // XP2 declaration 0x23f1350  stock effect-adapter
    virtual GameCore::Player::Instance * EditPlayer();  // virtual slot 30
    // XP2 declaration 0x23f1390  stock effect-adapter
    virtual const GameCore::Player::Instance * GetPlayer() const;  // virtual slot 31
    // XP2 declaration 0x23f13f0  stock effect-adapter
    virtual const GameEffects::PlotReference GetPlot() const;  // virtual slot 33
    // XP2 declaration 0x23f1420  stock effect-adapter
    virtual const GameEffects::PlotIndex GetPlotIndex() const;  // virtual slot 34
    // XP2 declaration 0x23f1450  stock effect-adapter
    virtual const GameCore::PlotCoord GetPlotLocation() const;  // virtual slot 35
    // XP2 declaration 0x23f14a0
    virtual bool IsFixedLocation() const;  // virtual slot 36
    // XP2 declaration 0x23f12e0  stock effect-adapter
    virtual GameCore::Unit::Instance * EditUnit();  // virtual slot 37
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Objects::City
public:
    // XP2 declaration 0x23e8ea0
    virtual ~CityObject();  // virtual slot 0
    // XP2 declaration 0x23e8ff0
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);  // virtual slot 3
    // XP2 declaration 0x23e9140
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23e9460
    virtual bool IsTemporary() const;  // virtual slot 10
    // XP2 declaration 0x23e8f50
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23e8f90
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23e9310
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
    // XP2 declaration 0x23e9470
    GameEffects::CitySubType GetCitySubType() const;
    // XP2 declaration 0x23e9480
    int32_t GetCitySubValue() const;
    // XP2 declaration 0x23e9490  stock effect-adapter
    virtual GameCore::City::Instance * EditCity();  // virtual slot 26
    // XP2 declaration 0x23e9720  stock effect-adapter
    virtual GameCore::Game::Instance * EditGame();  // virtual slot 29
    // XP2 declaration 0x23e9740  stock effect-adapter
    virtual const GameCore::Game::Instance * GetGame() const;  // virtual slot 30
    // XP2 declaration 0x23e96b0  stock effect-adapter
    virtual const GameCore::TeamTypes GetTeam() const;  // virtual slot 31
    // XP2 declaration 0x23e96e0  stock effect-adapter
    virtual const GameCore::Player::List * GetTeamPlayers() const;  // virtual slot 32
    // XP2 declaration 0x23e9570  stock effect-adapter
    virtual GameCore::Player::Instance * EditPlayer();  // virtual slot 33
    // XP2 declaration 0x23e94e0  stock effect-adapter
    virtual const GameCore::Player::Instance * GetPlayer() const;  // virtual slot 34
    // XP2 declaration 0x23e95c0  stock effect-adapter
    virtual const GameCore::PlayerTypes GetPlayerId() const;  // virtual slot 35
    // XP2 declaration 0x23e95e0  stock effect-adapter
    virtual const GameEffects::PlotReference GetPlot() const;  // virtual slot 36
    // XP2 declaration 0x23e9610  stock effect-adapter
    virtual const GameEffects::PlotIndex GetPlotIndex() const;  // virtual slot 37
    // XP2 declaration 0x23e9640  stock effect-adapter
    virtual const GameCore::PlotCoord GetPlotLocation() const;  // virtual slot 38
    // XP2 declaration 0x23e9690
    virtual bool IsFixedLocation() const;  // virtual slot 39
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Objects::District
public:
    // XP2 declaration 0x23e9f80
    virtual ~DistrictObject();  // virtual slot 0
    // XP2 declaration 0x23ea0d0  stock effect-adapter
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);  // virtual slot 3
    // XP2 declaration 0x23ea250
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23ea5b0
    virtual bool IsTemporary() const;  // virtual slot 10
    // XP2 declaration 0x23ea030
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23ea070
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23ea460
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
    // XP2 declaration 0x23ea5c0
    GameEffects::DistrictSubType GetDistrictSubType() const;
    // XP2 declaration 0x23ea5d0
    int32_t GetDistrictSubValue() const;
    // XP2 declaration 0x23ea5e0  stock effect-adapter
    virtual GameCore::District::Instance * EditDistrict();  // virtual slot 26
    // XP2 declaration 0x23ea680
    virtual GameCore::Player::ComponentID GetDistrictComponentId() const;  // virtual slot 28
    // XP2 declaration 0x23ea6c0  stock effect-adapter
    virtual GameCore::City::Instance * EditCity();  // virtual slot 29
    // XP2 declaration 0x23ea940  stock effect-adapter
    virtual GameCore::Game::Instance * EditGame();  // virtual slot 32
    // XP2 declaration 0x23ea960  stock effect-adapter
    virtual const GameCore::Game::Instance * GetGame() const;  // virtual slot 33
    // XP2 declaration 0x23ea8d0  stock effect-adapter
    virtual const GameCore::TeamTypes GetTeam() const;  // virtual slot 34
    // XP2 declaration 0x23ea900  stock effect-adapter
    virtual const GameCore::Player::List * GetTeamPlayers() const;  // virtual slot 35
    // XP2 declaration 0x23ea790  stock effect-adapter
    virtual GameCore::Player::Instance * EditPlayer();  // virtual slot 36
    // XP2 declaration 0x23ea630  stock effect-adapter
    virtual const GameCore::Player::Instance * GetPlayer() const;  // virtual slot 37
    // XP2 declaration 0x23ea7e0  stock effect-adapter
    virtual const GameCore::PlayerTypes GetPlayerId() const;  // virtual slot 38
    // XP2 declaration 0x23ea800  stock effect-adapter
    virtual const GameEffects::PlotReference GetPlot() const;  // virtual slot 39
    // XP2 declaration 0x23ea830  stock effect-adapter
    virtual const GameEffects::PlotIndex GetPlotIndex() const;  // virtual slot 40
    // XP2 declaration 0x23ea860  stock effect-adapter
    virtual const GameCore::PlotCoord GetPlotLocation() const;  // virtual slot 41
    // XP2 declaration 0x23ea8b0
    virtual bool IsFixedLocation() const;  // virtual slot 42
#endif // XP2 scaffold
};

struct BeliefObject final : ModifierObject {
    BeliefObject(Id belief, Id player, Id religion)
        : ModifierObject(0), belief(belief), player(player), religion(religion) {}
    ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject&) const override;
    Id belief, player, religion;

#if 0 // XP2 scaffold
// GameEffects::Objects::Belief
public:
    // XP2 declaration 0x23e8620  stock constructor
    BeliefObject(const GameEffects::BeliefReference & belief);
    // XP2 declaration 0x23e86b0
    virtual ~BeliefObject();  // virtual slot 0
    // XP2 declaration 0x23e87b0
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);  // virtual slot 3
    // XP2 declaration 0x23e88a0
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23e8a30
    virtual bool IsTemporary() const;  // virtual slot 10
    // XP2 declaration 0x23e86f0
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23e8730
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23e8a40
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
    // XP2 declaration 0x23e8b80  stock effect-adapter
    virtual const GameEffects::BeliefReference GetBelief() const;  // virtual slot 26
    // XP2 declaration 0x23e8ba0  stock effect-adapter
    virtual const GameEffects::ReligionReference GetReligion() const;  // virtual slot 27
    // XP2 declaration 0x23e8bc0  stock effect-adapter
    virtual GameCore::Game::Instance * EditGame();  // virtual slot 28
    // XP2 declaration 0x23e8be0  stock effect-adapter
    virtual const GameCore::Game::Instance * GetGame() const;  // virtual slot 29
#endif // XP2 scaffold
};

struct ImprovementObject final : ModifierObject {
    explicit ImprovementObject(ImprovementReference reference) : ModifierObject(0), reference(reference) {}
    ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject&) const override;
    Component GetCityComponentId() const;
    ImprovementReference reference;

#if 0 // XP2 scaffold
// GameEffects::Objects::Improvement
public:
    // XP2 declaration 0x23ec890  stock constructor
    ImprovementObject(const GameEffects::ImprovementReference & Improvement);
    // XP2 declaration 0x23ec980
    virtual ~ImprovementObject();  // virtual slot 0
    // XP2 declaration 0x23eca80
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);  // virtual slot 3
    // XP2 declaration 0x23ecc60
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23ecdf0
    virtual bool IsTemporary() const;  // virtual slot 10
    // XP2 declaration 0x23ec9c0
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23eca00
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23ece00
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
    // XP2 declaration 0x23ecf00
    virtual GameCore::ImprovementTypes GetImprovement() const;  // virtual slot 26
    // XP2 declaration 0x23ecf20  stock effect-adapter
    virtual GameCore::City::Instance * EditCity();  // virtual slot 27
    // XP2 declaration 0x23ecc10  stock effect-adapter
    virtual const GameCore::City::Instance * GetCity() const;  // virtual slot 28
    // XP2 declaration 0x23ed1b0  stock effect-adapter
    virtual GameCore::Game::Instance * EditGame();  // virtual slot 30
    // XP2 declaration 0x23ed1d0  stock effect-adapter
    virtual const GameCore::Game::Instance * GetGame() const;  // virtual slot 31
    // XP2 declaration 0x23ed0d0  stock effect-adapter
    virtual GameCore::Player::Instance * EditPlayer();  // virtual slot 32
    // XP2 declaration 0x23ecf90  stock effect-adapter
    virtual const GameCore::Player::Instance * GetPlayer() const;  // virtual slot 33
    // XP2 declaration 0x23ed100  stock effect-adapter
    virtual const GameCore::PlayerTypes GetPlayerId() const;  // virtual slot 34
    // XP2 declaration 0x23ed140  stock effect-adapter
    virtual const GameCore::TeamTypes GetTeam() const;  // virtual slot 35
    // XP2 declaration 0x23ed170  stock effect-adapter
    virtual const GameCore::Player::List * GetTeamPlayers() const;  // virtual slot 36
    // XP2 declaration 0x23ed000  stock effect-adapter
    virtual const GameEffects::PlotReference GetPlot() const;  // virtual slot 37
    // XP2 declaration 0x23ed040  stock effect-adapter
    virtual const GameEffects::PlotIndex GetPlotIndex() const;  // virtual slot 38
    // XP2 declaration 0x23ed060  stock effect-adapter
    virtual const GameCore::PlotCoord GetPlotLocation() const;  // virtual slot 39
    // XP2 declaration 0x23ed0b0
    virtual bool IsFixedLocation() const;  // virtual slot 40
#endif // XP2 scaffold
};

struct TeamObject final : ModifierObject {
    explicit TeamObject(Id team) : ModifierObject(0), team(team) {}
    ObjectTypeId GetTypeId() const override;
    bool Equal(const ModifierObject&) const override;
    bool IsTemporary() const;
    Id GetTeam() const;
    Id team;

#if 0 // XP2 scaffold
// GameEffects::Objects::Team
public:
    // XP2 declaration 0x23ef780  stock constructor
    TeamObject(const GameCore::TeamTypes eTeam);
    // XP2 declaration 0x23ef800
    virtual ~TeamObject();  // virtual slot 0
    // XP2 declaration 0x23ef910
    virtual GameEffects::IModifierObjectInterface * QueryInterface(const GameEffects::ModifierObjectTypeId & type, bool bAssert);  // virtual slot 3
    // XP2 declaration 0x23efaf0
    virtual std::__1::string ToString() const;  // virtual slot 9
    // XP2 declaration 0x23ef840
    virtual std::__1::string GetTypeName() const;  // virtual slot 8
    // XP2 declaration 0x23ef880
    virtual std::__1::string GetName() const;  // virtual slot 7
    // XP2 declaration 0x23efa00
    virtual bool operator<(const GameEffects::IModifierObject & rhs) const;  // virtual slot 23
    // XP2 declaration 0x23efd60  stock effect-adapter
    virtual GameCore::Game::Instance * EditGame();  // virtual slot 26
    // XP2 declaration 0x23efd80  stock effect-adapter
    virtual const GameCore::Game::Instance * GetGame() const;  // virtual slot 27
    // XP2 declaration 0x23efc50  stock effect-adapter
    virtual GameCore::Player::Instance * EditPlayer();  // virtual slot 28
    // XP2 declaration 0x23efc90  stock effect-adapter
    virtual const GameCore::Player::Instance * GetPlayer() const;  // virtual slot 29
    // XP2 declaration 0x23efcd0  stock effect-adapter
    virtual const GameCore::PlayerTypes GetPlayerId() const;  // virtual slot 30
    // XP2 declaration 0x23efdc0  stock effect-adapter
    virtual const GameCore::Player::List * GetTeamPlayers() const;  // virtual slot 32
#endif // XP2 scaffold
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
