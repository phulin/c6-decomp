#include "GameCore/Player/CityID.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlayerHasImprovement.hpp"
#include "GameEffects/EventInterfaces.hpp"

#include <bit>

namespace Simulation::Modifiers::Events {
namespace {
ObjectTypeId guid(std::uint64_t low, std::uint64_t high) {
    return std::bit_cast<ObjectTypeId>(std::array{low, high});
}

const Player* valid_player(const Game& game, Id id) {
    if (static_cast<Hash>(id) > Game::scratch_id || game.GetPlayerToIndex()[id] == -1) return nullptr;
    return game.GetPlayer(id);
}
} // namespace

}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e87b0
Simulation::Modifiers::Events::ObjectInterface* Belief::QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) {
    if (type == GameEffects::IBeliefInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::BeliefInterface*>(this);
    if (type == GameEffects::IReligionInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::ReligionInterface*>(this);
    if (type == GameEffects::IGameInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::GameInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23e8a30
bool Belief::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23e8ff0
Simulation::Modifiers::Events::ObjectInterface* City::QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) {
    if (type == GameEffects::ICityInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::CityInterface*>(this);
    if (type == GameEffects::IPlayerInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::PlayerInterface*>(this);
    if (type == GameEffects::IPlotInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::PlotInterface*>(this);
    if (type == GameEffects::ITeamInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::TeamInterface*>(this);
    if (type == GameEffects::IGameInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::GameInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23e9460
bool City::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23e9470
Simulation::Modifiers::Id City::GetCitySubType() const { return subtype; }

// Linux XP2 RVA 0x23e9480
Simulation::Modifiers::Id City::GetCitySubValue() const { return std::bit_cast<Simulation::Modifiers::Id>(hash); }

// Linux XP2 RVA 0x23e9690
bool City::IsFixedLocation() const { return true; }

// Linux XP2 RVA 0x23ea5b0
bool District::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23ea5c0
Simulation::Modifiers::Id District::GetDistrictSubType() const { return subtype; }

// Linux XP2 RVA 0x23ea5d0
Simulation::Modifiers::Id District::GetDistrictSubValue() const { return std::bit_cast<Simulation::Modifiers::Id>(hash); }

// Linux XP2 RVA 0x23ea680
Simulation::Modifiers::Events::Component District::GetDistrictComponentId() const { return key; }

// Linux XP2 RVA 0x23ea8b0
bool District::IsFixedLocation() const { return true; }

// Linux XP2 RVA 0x23eca80
Simulation::Modifiers::Events::ObjectInterface* Improvement::QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) {
    if (type == Simulation::Modifiers::Events::guid(0x4b5d70aab9ce0f3a, 0xd61d859616313080)) return static_cast<Simulation::Modifiers::Events::ImprovementInterface*>(this);
    if (type == GameEffects::IPlotInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::PlotInterface*>(this);
    if (type == GameEffects::ICityInterface::GetInterfaceTypeId()) return GetCity() ? static_cast<Simulation::Modifiers::Events::CityInterface*>(this) : nullptr;
    if (type == GameEffects::IPlayerInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::PlayerInterface*>(this);
    if (type == GameEffects::ITeamInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::TeamInterface*>(this);
    if (type == GameEffects::IGameInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::GameInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23ecdf0
bool Improvement::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23ecf00
Simulation::Modifiers::Id Improvement::GetImprovement() const { return reference.type; }

// Linux XP2 RVA 0x23ed0b0
bool Improvement::IsFixedLocation() const { return true; }

// Linux XP2 RVA 0x23eda10
bool Player::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23eda20
Simulation::Modifiers::Id Player::GetPlayerSubType() const { return subtype; }

// Linux XP2 RVA 0x23eda30
Simulation::Modifiers::Id Player::GetPlayerSubValue() const { return std::bit_cast<Simulation::Modifiers::Id>(hash); }

// Linux XP2 RVA 0x23ef910
Simulation::Modifiers::Events::ObjectInterface* Team::QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) {
    if (type == GameEffects::ITeamInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::TeamInterface*>(this);
    if (type == GameEffects::IPlayerInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::PlayerInterface*>(this);
    if (type == GameEffects::IGameInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::GameInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23f0dd0
Simulation::Modifiers::Events::ObjectInterface* Unit::QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) {
    if (type == GameEffects::IUnitInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::UnitInterface*>(this);
    if (type == GameEffects::IPlayerInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::PlayerInterface*>(this);
    if (type == GameEffects::IPlotInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::PlotInterface*>(this);
    if (type == GameEffects::ITeamInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::TeamInterface*>(this);
    if (type == GameEffects::IGameInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::GameInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23f12b0
bool Unit::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23f12c0
Simulation::Modifiers::Id Unit::GetUnitSubType() const { return subtype; }

// Linux XP2 RVA 0x23f12d0
Simulation::Modifiers::Id Unit::GetUnitSubValue() const { return std::bit_cast<Simulation::Modifiers::Id>(hash); }

// Linux XP2 RVA 0x23f14a0
bool Unit::IsFixedLocation() const { return false; }

} // namespace GameEffects::Objects

namespace GameEffects {

// Linux XP2 RVA 0x242ea20
ImprovementReference ImprovementReference::Create(const GameCore::City::Placement& game, const GameCore::Map::IInstance::Plot* plot,
                                                  const GameCore::ImprovementInitializationParameters& parameters) {
    return ImprovementReference(game, plot, parameters.type);
}

// Linux XP2 RVA 0x23ddeb0
ImprovementReference::ImprovementReference() = default;

// Linux XP2 RVA 0x23dded0
ImprovementReference::ImprovementReference(const GameCore::City::Placement& game, const GameCore::Map::IInstance::Plot* location, Simulation::Modifiers::Id type)
    : ImprovementReference(game, location, type,
        location ? game.plots.at(location->index).GetImprovementOwner() : -1) {}

// Linux XP2 RVA 0x23ddfa0
ImprovementReference::ImprovementReference(const GameCore::City::Placement& game, const GameCore::Map::IInstance::Plot* location, Simulation::Modifiers::Id type, Simulation::Modifiers::Id owner)
    : type(type), owner(owner) {
    if (!location) return;
    plot = location->index;
    if (const auto key = game.plots.at(plot).purchased) city.Set(key->owner, key->id);
}

// Linux XP2 RVA 0x23de050
bool ImprovementReference::operator==(const ImprovementReference& rhs) const {
    return plot == rhs.plot && city == rhs.city && type == rhs.type && owner == rhs.owner;
}

// Linux XP2 RVA 0x23de010
ImprovementReference::ImprovementReference(Simulation::Modifiers::Events::Component city, const GameCore::Map::IInstance::Plot* location, Simulation::Modifiers::Id type, Simulation::Modifiers::Id owner)
    : city(city), plot(location ? location->index : -1), type(type), owner(owner) {}

} // namespace GameEffects

namespace Simulation::Modifiers::Events {

const Player* Objects::FindPlayer(Id id) const {
    return valid_player(world.grants.game, id);
}

City* Objects::FindCity(Component key) const {
    const auto player = world.players.find(key.owner);
    if (player == world.players.end()) return nullptr;
    auto& cities = player->second.cities;
    const auto it = cities.find(key.id);
    return it == cities.end() ? nullptr : &it->second;
}

}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ed4c0
Player::Player(Simulation::Modifiers::Events::Objects& objects, const Simulation::Modifiers::Events::Player* value, Simulation::Modifiers::Id subtype, Simulation::Modifiers::Events::Hash hash)
    : ModifierObject(0), objects(objects), player(value ? value->GetID() : -1),
      subtype(value ? subtype : 0), hash(value ? hash : 0) {}

// Linux XP2 RVA 0x23ed5d0
Simulation::Modifiers::Object Player::GetPrimaryObject() { return objects.MakeObject(GetPlayer()); }

} // namespace GameEffects::Objects

namespace Simulation::Modifiers::Events {

// Linux XP2 RVA 0x233e900
Object Objects::MakeObject(const Player* value) {
    if (!value) return {};
    if (auto object = value->GetModifierObject()) return object;
    auto object = MakeObject(value, 0, 0);
    value->SetModifierObject(object);
    return object;
}

// Linux XP2 RVA 0x23ddbf0
Object Objects::MakeObject(const Player* value, Id subtype, Hash hash) {
    return pool.Share(std::make_shared<GameEffects::Objects::Player>(*this, value, subtype, hash));
}

}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e8d70
City::City(Simulation::Modifiers::Events::Objects& objects, const Simulation::Modifiers::Events::City* value, Simulation::Modifiers::Id subtype, Simulation::Modifiers::Events::Hash hash)
    : ModifierObject(0), objects(objects), key(value ? value->GetComponentID() : Simulation::Modifiers::Events::Component{-1, 2, UINT32_MAX}),
      subtype(value ? subtype : 0), hash(value ? hash : 0) {}

// Linux XP2 RVA 0x23e8ee0
Simulation::Modifiers::Object City::GetPrimaryObject() { return objects.MakeObject(GetCity()); }

} // namespace GameEffects::Objects

namespace Simulation::Modifiers::Events {

// Linux XP2 RVA 0x233e320
Object Objects::MakeObject(const City* value) {
    if (!value) return {};
    if (auto object = value->GetModifierObject()) return object;
    auto object = MakeObject(value, 0, 0);
    value->SetModifierObject(object);
    return object;
}

// Linux XP2 RVA 0x23ddb10
Object Objects::MakeObject(const City* value, Id subtype, Hash hash) {
    if (subtype == 1) return {};
    return pool.Share(std::make_shared<GameEffects::Objects::City>(*this, value, subtype, hash));
}

}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23f0b90
Unit::Unit(Simulation::Modifiers::Events::Objects& objects, const Simulation::Modifiers::Events::Unit* value, Simulation::Modifiers::Id subtype, Simulation::Modifiers::Events::Hash hash)
    : ModifierObject(0), objects(objects), key(value ? Simulation::UnitLifetime::GetComponentID(*value) : Simulation::Modifiers::Events::Component{-1, 1, UINT32_MAX}),
      subtype(value ? subtype : 0), hash(value ? hash : 0) {}

// Linux XP2 RVA 0x23f0d00
Simulation::Modifiers::Object Unit::GetPrimaryObject() { return objects.MakeObject(GetUnit()); }

} // namespace GameEffects::Objects

namespace Simulation::Modifiers::Events {

// Linux XP2 RVA 0x233f590
Object Objects::MakeObject(const Unit* value) {
    if (!value) return {};
    if (auto object = value->GetModifierObject()) return object;
    auto object = MakeObject(value, 0, 0);
    value->SetModifierObject(object);
    return object;
}

// Linux XP2 RVA 0x23dddb0
Object Objects::MakeObject(const Unit* value, Id subtype, Hash hash) {
    return pool.Share(std::make_shared<GameEffects::Objects::Unit>(*this, value, subtype, hash));
}

}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e9e40
District::District(Simulation::Modifiers::Events::Objects& objects, const Simulation::Modifiers::Events::District* value, Simulation::Modifiers::Id subtype, Simulation::Modifiers::Events::Hash hash)
    : ModifierObject(0), objects(objects), key(value ? value->GetComponentID(objects.plots) : Simulation::Modifiers::Events::Component{-1, 3, UINT32_MAX}),
      subtype(value ? subtype : 0), hash(value ? hash : 0) {}

// Linux XP2 RVA 0x23e9fc0
Simulation::Modifiers::Object District::GetPrimaryObject() { return objects.MakeObject(GetDistrict()); }

} // namespace GameEffects::Objects

namespace Simulation::Modifiers::Events {

// Linux XP2 RVA 0x23990a0
Object Objects::MakeObject(const District* value) {
    return MakeObject(value, 0, 0);
}

// Linux XP2 RVA 0x23ddb70
Object Objects::MakeObject(const District* value, Id subtype, Hash hash) {
    return pool.Share(std::make_shared<GameEffects::Objects::District>(*this, value, subtype, hash));
}

}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ed5b0
Simulation::Modifiers::ObjectTypeId Player::GetTypeId() const {
    return Simulation::Modifiers::Events::guid(0x423a26ae6b60bc36ULL, 0x4d0d7b8c8a2240bcULL);
}

// Linux XP2 RVA 0x23ed840
bool Player::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const Player*>(&other);
    return rhs && player == rhs->player && subtype == rhs->subtype && hash == rhs->hash;
}

// Linux XP2 RVA 0x23e8ec0
Simulation::Modifiers::ObjectTypeId City::GetTypeId() const {
    return Simulation::Modifiers::Events::guid(0x4d5f3ad18f769784ULL, 0x601797ef21c756a5ULL);
}

// Linux XP2 RVA 0x23e93e0
bool City::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const City*>(&other);
    return rhs && key == rhs->key && subtype == rhs->subtype && hash == rhs->hash;
}

// Linux XP2 RVA 0x23e9fa0
Simulation::Modifiers::ObjectTypeId District::GetTypeId() const {
    return Simulation::Modifiers::Events::guid(0x44146d4f8e47cb11ULL, 0xc2d31d316f46c2abULL);
}

// Linux XP2 RVA 0x23ea530
bool District::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const District*>(&other);
    return rhs && key == rhs->key && subtype == rhs->subtype && hash == rhs->hash;
}

// Linux XP2 RVA 0x23f0ce0
Simulation::Modifiers::ObjectTypeId Unit::GetTypeId() const {
    return Simulation::Modifiers::Events::guid(0x4735e437a06020a3ULL, 0x67ad3324b6431193ULL);
}

// Linux XP2 RVA 0x23f1230
bool Unit::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const Unit*>(&other);
    return rhs && key == rhs->key && subtype == rhs->subtype && hash == rhs->hash;
}

// Linux XP2 RVA 0x23e86d0
Simulation::Modifiers::ObjectTypeId Belief::GetTypeId() const {
    return Simulation::Modifiers::Events::guid(0x4345c3b50983574eULL, 0x97665b84749f5abfULL);
}

// Linux XP2 RVA 0x23e8b00
bool Belief::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const Belief*>(&other);
    return rhs && belief == rhs->belief && player == rhs->player && religion == rhs->religion;
}

// Linux XP2 RVA 0x23ec9a0
Simulation::Modifiers::ObjectTypeId Improvement::GetTypeId() const {
    return Simulation::Modifiers::Events::guid(0x451ad7781fac5e3aULL, 0x190e6e0cea11a2a7ULL);
}

// Linux XP2 RVA 0x23ece90
bool Improvement::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const Improvement*>(&other);
    return rhs && reference == rhs->reference;
}

// Linux XP2 RVA 0x23ef820
Simulation::Modifiers::ObjectTypeId Team::GetTypeId() const {
    return Simulation::Modifiers::Events::guid(0x41931abcce553169ULL, 0xea8d5479e1001297ULL);
}

// Linux XP2 RVA 0x23efa90
bool Team::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const Team*>(&other);
    return rhs && team == rhs->team;
}

// Linux XP2 RVA 0x23eda70
const Simulation::Modifiers::Events::Player* Player::GetPlayer() const {
    return Simulation::Modifiers::Events::valid_player(*GetGame(), player);
}

// Linux XP2 RVA 0x23edaa0
GameCore::PlayerTypes Player::GetPlayerId() const { return GameCore::PlayerTypes(player); }

// Linux XP2 RVA 0x23f0d20
const Simulation::Modifiers::Events::Unit* Unit::GetUnit() const {
    if (!key.IsValid() || !GetPlayer()) return nullptr;
    auto& players = objects.world.grants.players;
    const auto it = players.find(key.owner);
    return it == players.end() ? nullptr : it->second.FindByID(key.id);
}

// Linux XP2 RVA 0x23f13d0
GameCore::PlayerTypes Unit::GetPlayerId() const { return GameCore::PlayerTypes(key.GetOwner()); }

// Linux XP2 RVA 0x23e8f00
const Simulation::Modifiers::Events::City* City::GetCity() const {
    if (!GetPlayer()) return nullptr;
    return objects.FindCity(key);
}

// Linux XP2 RVA 0x23e9fe0
const Simulation::Modifiers::Events::District* District::GetDistrict() const {
    if (!GetPlayer()) return nullptr;
    return objects.district ? objects.district(key) : nullptr;
}

// Linux XP2 RVA 0x23ea6f0
const Simulation::Modifiers::Events::City* District::GetCity() const {
    const auto* row = GetDistrict();
    return row ? objects.FindCity({key.owner, 2, row->GetCityID()}) : nullptr;
}

// Linux XP2 RVA 0x23f1310
Simulation::Modifiers::Events::Component Unit::GetUnitComponentId() const { return key; }

// Linux XP2 RVA 0x23e9530
Simulation::Modifiers::Events::Component City::GetCityComponentId() const { return key; }

// Linux XP2 RVA 0x23ecf70
Simulation::Modifiers::Events::Component Improvement::GetCityComponentId() const { return reference.city; }

// Linux XP2 RVA 0x23ea720
Simulation::Modifiers::Events::Component District::GetCityComponentId() const {
    const auto* city = GetCity();
    return city ? city->GetComponentID() : Simulation::Modifiers::Events::Component{-1, 2, UINT32_MAX};
}

// Linux XP2 RVA 0x23efc40
bool Team::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23efda0
Simulation::Modifiers::Id Team::GetTeam() const { return team; }

} // namespace GameEffects::Objects

namespace Simulation::Modifiers::Events {

// Linux XP2 RVA 0x23dde80
Object Objects::MakeObject(Id belief, Id player, Id religion) {
    return pool.Share(std::make_shared<GameEffects::Objects::Belief>(*this, BeliefReference{belief, {player, religion}}));
}

// Linux XP2 RVA 0x23ddba0
Object Objects::MakeBuilding(const District* value, Id type) {
    const auto it = rules.find({Source::building, type});
    return it == rules.end() ? Object{} : MakeObject(value, 1, it->second.hash);
}

// Linux XP2 RVA 0x23ddc20
Object Objects::MakeCivic(const Player* value, Id type) {
    const auto it = rules.find({Source::civic, type});
    return it == rules.end() ? Object{} : MakeObject(value, 1, it->second.hash);
}

// Linux XP2 RVA 0x23ddc70
Object Objects::MakeGovernment(const Player* value, Id type) {
    const auto it = rules.find({Source::government, type});
    return it == rules.end() ? Object{} : MakeObject(value, 2, it->second.hash);
}

// Linux XP2 RVA 0x23ddcc0
Object Objects::MakePolicy(const Player* value, Id type) {
    const auto it = rules.find({Source::policy, type});
    return it == rules.end() ? Object{} : MakeObject(value, 3, it->second.hash);
}

// Linux XP2 RVA 0x23ddd10
Object Objects::MakeTechnology(const Player* value, Id type) {
    const auto it = rules.find({Source::technology, type});
    return it == rules.end() ? Object{} : MakeObject(value, 4, it->second.hash);
}

// Linux XP2 RVA 0x23ddde0
Object Objects::MakePromotion(const Unit* value, Id type) {
    const auto it = rules.find({Source::promotion, type});
    return it == rules.end() ? Object{} : MakeObject(value, 1, it->second.hash);
}

// Linux XP2 RVA 0x23dde30
Object Objects::MakeAbility(const Unit* value, Id type) {
    const auto it = rules.find({Source::ability, type});
    return it == rules.end() ? Object{} : MakeObject(value, 1, it->second.hash);
}

}

namespace GameEffects {

// Linux XP2 RVA 0x23ddf40
ImprovementReference::ImprovementReference(const GameCore::City::Placement& game, Simulation::Modifiers::Events::Component key, const GameCore::Map::IInstance::Plot* location, Simulation::Modifiers::Id type)
    : city(key), plot(location ? location->index : -1), type(type),
      owner(location ? game.plots.at(plot).GetImprovementOwner() : key.GetOwner()) {}

} // namespace GameEffects

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ed690
Simulation::Modifiers::Events::ObjectInterface* Player::QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) {
    if (type == GameEffects::IPlayerInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::PlayerInterface*>(this);
    if (type == GameEffects::ITeamInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::TeamInterface*>(this);
    if (type == GameEffects::IGameInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::GameInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23edb30
Simulation::Modifiers::Events::Game* Player::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23edb50
const Simulation::Modifiers::Events::Game* Player::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23edac0
Simulation::Modifiers::Id Player::GetTeam() const {
    const auto* value = GetPlayer();
    return value ? GetGame()->GetTeam(value->GetID()) : -1;
}

// Linux XP2 RVA 0x23edaf0
const std::vector<Simulation::Modifiers::Id>* Player::GetTeamPlayers() const {
    const auto id = GetTeam();
    return id == -1 ? nullptr : GetGame()->GetTeamPlayers(id);
}

// Linux XP2 RVA 0x23eda40
Simulation::Modifiers::Events::Player* Player::EditPlayer() { return EditGame()->EditValidPlayer(int(GetPlayerId())); }

// Linux XP2 RVA 0x23e9490
Simulation::Modifiers::Events::City* City::EditCity() { return GetPlayer() ? objects.FindCity(key) : nullptr; }

// Linux XP2 RVA 0x23e9720
Simulation::Modifiers::Events::Game* City::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23e9740
const Simulation::Modifiers::Events::Game* City::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23e96b0
Simulation::Modifiers::Id City::GetTeam() const {
    const auto* value = GetPlayer();
    return value ? GetGame()->GetTeam(value->GetID()) : -1;
}

// Linux XP2 RVA 0x23e96e0
const std::vector<Simulation::Modifiers::Id>* City::GetTeamPlayers() const {
    const auto id = GetTeam();
    return id == -1 ? nullptr : GetGame()->GetTeamPlayers(id);
}

// Linux XP2 RVA 0x23e9570
Simulation::Modifiers::Events::Player* City::EditPlayer() { return EditGame()->EditValidPlayer(int(GetPlayerId())); }

// Linux XP2 RVA 0x23e94e0
const Simulation::Modifiers::Events::Player* City::GetPlayer() const { return Simulation::Modifiers::Events::valid_player(*GetGame(), int(GetPlayerId())); }

// Linux XP2 RVA 0x23e95c0
GameCore::PlayerTypes City::GetPlayerId() const { return GameCore::PlayerTypes(key.GetOwner()); }

// Linux XP2 RVA 0x23e95e0
const GameCore::Map::IInstance::Plot* City::GetPlot() const {
    const auto* value = GetCity();
    return value ? value->GetPlot(objects.plots.map) : nullptr;
}

// Linux XP2 RVA 0x23e9610
Simulation::Modifiers::Id City::GetPlotIndex() const {
    const auto* p = GetPlot();
    return p ? p->GetIndex(objects.plots.map) : -1;
}

// Linux XP2 RVA 0x23e9640
Simulation::PlotCoord City::GetPlotLocation() const {
    const auto* p = GetPlot();
    return p ? p->GetLocation() : Simulation::PlotCoord::Default();
}

// Linux XP2 RVA 0x23ea0d0
Simulation::Modifiers::Events::ObjectInterface* District::QueryInterface(const Simulation::Modifiers::ObjectTypeId& type, bool report) {
    if (type == GameEffects::ICityInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::CityInterface*>(this);
    if (type == GameEffects::IDistrictInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::DistrictInterface*>(this);
    if (type == GameEffects::IPlayerInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::PlayerInterface*>(this);
    if (type == GameEffects::IPlotInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::PlotInterface*>(this);
    if (type == GameEffects::ITeamInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::TeamInterface*>(this);
    if (type == GameEffects::IGameInterface::GetInterfaceTypeId()) return static_cast<Simulation::Modifiers::Events::GameInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23ea5e0
Simulation::Modifiers::Events::District* District::EditDistrict() {
    return GetPlayer() && objects.district ? objects.district(key) : nullptr;
}

// Linux XP2 RVA 0x23ea6c0
Simulation::Modifiers::Events::City* District::EditCity() {
    const auto* row = EditDistrict();
    return row ? objects.FindCity({key.owner, 2, row->GetCityID()}) : nullptr;
}

// Linux XP2 RVA 0x23ea940
Simulation::Modifiers::Events::Game* District::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23ea960
const Simulation::Modifiers::Events::Game* District::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23ea8d0
Simulation::Modifiers::Id District::GetTeam() const {
    const auto* value = GetPlayer();
    return value ? GetGame()->GetTeam(value->GetID()) : -1;
}

// Linux XP2 RVA 0x23ea900
const std::vector<Simulation::Modifiers::Id>* District::GetTeamPlayers() const {
    const auto id = GetTeam();
    return id == -1 ? nullptr : GetGame()->GetTeamPlayers(id);
}

// Linux XP2 RVA 0x23ea790
Simulation::Modifiers::Events::Player* District::EditPlayer() { return EditGame()->EditValidPlayer(int(GetPlayerId())); }

// Linux XP2 RVA 0x23ea630
const Simulation::Modifiers::Events::Player* District::GetPlayer() const { return Simulation::Modifiers::Events::valid_player(*GetGame(), int(GetPlayerId())); }

// Linux XP2 RVA 0x23ea7e0
GameCore::PlayerTypes District::GetPlayerId() const { return GameCore::PlayerTypes(key.GetOwner()); }

// Linux XP2 RVA 0x23ea800
const GameCore::Map::IInstance::Plot* District::GetPlot() const {
    const auto* value = GetDistrict();
    return value ? value->GetPlot(objects.plots.map) : nullptr;
}

// Linux XP2 RVA 0x23ea830
Simulation::Modifiers::Id District::GetPlotIndex() const {
    const auto* p = GetPlot();
    return p ? p->GetIndex(objects.plots.map) : -1;
}

// Linux XP2 RVA 0x23ea860
Simulation::PlotCoord District::GetPlotLocation() const {
    const auto* p = GetPlot();
    return p ? p->GetLocation() : Simulation::PlotCoord::Default();
}

// Linux XP2 RVA 0x23f1530
Simulation::Modifiers::Events::Game* Unit::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23f1550
const Simulation::Modifiers::Events::Game* Unit::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23f14c0
Simulation::Modifiers::Id Unit::GetTeam() const {
    const auto* value = GetPlayer();
    return value ? GetGame()->GetTeam(value->GetID()) : -1;
}

// Linux XP2 RVA 0x23f14f0
const std::vector<Simulation::Modifiers::Id>* Unit::GetTeamPlayers() const {
    const auto id = GetTeam();
    return id == -1 ? nullptr : GetGame()->GetTeamPlayers(id);
}

// Linux XP2 RVA 0x23f1350
Simulation::Modifiers::Events::Player* Unit::EditPlayer() { return EditGame()->EditValidPlayer(int(GetPlayerId())); }

// Linux XP2 RVA 0x23f1390
const Simulation::Modifiers::Events::Player* Unit::GetPlayer() const { return Simulation::Modifiers::Events::valid_player(*GetGame(), int(GetPlayerId())); }

// Linux XP2 RVA 0x23f13f0
const GameCore::Map::IInstance::Plot* Unit::GetPlot() const {
    const auto* value = GetUnit();
    return value ? value->GetPlot(objects.plots.map) : nullptr;
}

// Linux XP2 RVA 0x23f1420
Simulation::Modifiers::Id Unit::GetPlotIndex() const {
    const auto* p = GetPlot();
    return p ? p->GetIndex(objects.plots.map) : -1;
}

// Linux XP2 RVA 0x23f1450
Simulation::PlotCoord Unit::GetPlotLocation() const {
    const auto* p = GetPlot();
    return p ? p->GetLocation() : Simulation::PlotCoord::Default();
}

// Linux XP2 RVA 0x23f12e0
Simulation::Modifiers::Events::Unit* Unit::EditUnit() {
    if (!key.IsValid() || !EditPlayer()) return nullptr;
    auto& players = objects.world.grants.players;
    const auto it = players.find(key.owner);
    return it == players.end() ? nullptr : it->second.FindByID(key.id);
}

// Linux XP2 RVA 0x23e8620
Belief::Belief(Simulation::Modifiers::Events::Objects& objects, Simulation::Modifiers::Events::BeliefReference value)
    : ModifierObject(0), belief(value.first), player(value.second.first), religion(value.second.second),
      objects(objects) {}

// Linux XP2 RVA 0x23e8b80
Simulation::Modifiers::Events::BeliefReference Belief::GetBelief() const { return {belief, {player, religion}}; }

// Linux XP2 RVA 0x23e8ba0
Simulation::Modifiers::Events::ReligionReference Belief::GetReligion() const { return {player, religion}; }

// Linux XP2 RVA 0x23e8bc0
Simulation::Modifiers::Events::Game* Belief::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23e8be0
const Simulation::Modifiers::Events::Game* Belief::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23ec890
Improvement::Improvement(Simulation::Modifiers::Events::Objects& objects, const GameEffects::ImprovementReference& reference)
    : ModifierObject(0), reference(reference), objects(objects) {}

// Linux XP2 RVA 0x23ecf20
Simulation::Modifiers::Events::City* Improvement::EditCity() {
    auto key = GetCityComponentId();
    const auto* value = GetPlayer();
    if (!value) return nullptr;
    key.SetOwner(value->GetID());
    return objects.FindCity(key);
}

// Linux XP2 RVA 0x23ecc10
const Simulation::Modifiers::Events::City* Improvement::GetCity() const {
    auto key = GetCityComponentId();
    const auto* value = GetPlayer();
    if (!value) return nullptr;
    key.SetOwner(value->GetID());
    return objects.FindCity(key);
}

// Linux XP2 RVA 0x23ed1b0
Simulation::Modifiers::Events::Game* Improvement::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23ed1d0
const Simulation::Modifiers::Events::Game* Improvement::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23ed0d0
Simulation::Modifiers::Events::Player* Improvement::EditPlayer() { return EditGame()->EditValidPlayer(int(GetPlayerId())); }

// Linux XP2 RVA 0x23ecf90
const Simulation::Modifiers::Events::Player* Improvement::GetPlayer() const { return Simulation::Modifiers::Events::valid_player(*GetGame(), int(GetPlayerId())); }

// Linux XP2 RVA 0x23ed100
GameCore::PlayerTypes Improvement::GetPlayerId() const { return GameCore::PlayerTypes(reference.owner); }

// Linux XP2 RVA 0x23ed140
Simulation::Modifiers::Id Improvement::GetTeam() const {
    const auto* value = GetPlayer();
    return value ? GetGame()->GetTeam(value->GetID()) : -1;
}

// Linux XP2 RVA 0x23ed170
const std::vector<Simulation::Modifiers::Id>* Improvement::GetTeamPlayers() const {
    const auto id = GetTeam();
    return id == -1 ? nullptr : GetGame()->GetTeamPlayers(id);
}

// Linux XP2 RVA 0x23ed000
const GameCore::Map::IInstance::Plot* Improvement::GetPlot() const {
    return reference.plot == -1 ? nullptr : objects.plots.map.GetPlot(reference.plot);
}

// Linux XP2 RVA 0x23ed040
Simulation::Modifiers::Id Improvement::GetPlotIndex() const { return reference.plot; }

// Linux XP2 RVA 0x23ed060
Simulation::PlotCoord Improvement::GetPlotLocation() const {
    const auto* p = GetPlot();
    return p ? p->GetLocation() : Simulation::PlotCoord::Default();
}

// Linux XP2 RVA 0x23ef780
Team::Team(Simulation::Modifiers::Events::Objects& objects, Simulation::Modifiers::Id team)
    : ModifierObject(0), team(team), objects(objects) {}

// Linux XP2 RVA 0x23efd60
Simulation::Modifiers::Events::Game* Team::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23efd80
const Simulation::Modifiers::Events::Game* Team::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23efc50
Simulation::Modifiers::Events::Player* Team::EditPlayer() { return EditGame()->EditValidPlayer(int(GetPlayerId())); }

// Linux XP2 RVA 0x23efc90
const Simulation::Modifiers::Events::Player* Team::GetPlayer() const { return Simulation::Modifiers::Events::valid_player(*GetGame(), int(GetPlayerId())); }

// Linux XP2 RVA 0x23efcd0
GameCore::PlayerTypes Team::GetPlayerId() const {
    const auto& game = *GetGame();
    // The simulator stores IDs in the historical roster, including inactive players.
    for (const auto id : game.GetWasEverAlive()) {
        if (game.GetTeam(id) == team) return GameCore::PlayerTypes(id);
    }
    return GameCore::PlayerTypes(-1);
}

// Linux XP2 RVA 0x23efdc0
const std::vector<Simulation::Modifiers::Id>* Team::GetTeamPlayers() const {
    const auto id = GetTeam();
    return id == -1 ? nullptr : GetGame()->GetTeamPlayers(id);
}

} // namespace GameEffects::Objects

namespace Simulation::Requirements {

void ImprovementConditions::Register(GameEffects::RequirementSystem& system, std::uint32_t type) {
    system.leaf_types[type].create = [this] {
        auto leaf = std::make_shared<GameEffects::Requirements::PlayerHasImprovement>();
        leaf->Bind(*this);
        return leaf;
    };
}

}

namespace GameEffects::Requirements {

void PlayerHasImprovement::Disconnect() {
    for (auto* handle : {&m_ImprovementConstructedEventHandle, &m_ImprovementDestroyedEventHandle,
                         &m_ImprovementPillagedEventHandle, &m_ImprovementRepairedEventHandle})
        if (auto stop = std::exchange(*handle, {})) stop();
}

// Linux XP2 RVA 0x2383420
// Linux XP2 RVA 0x23834f0
PlayerHasImprovement::~PlayerHasImprovement() { Disconnect(); }

// Linux XP2 RVA 0x23831a0
bool PlayerHasImprovement::OnInitialize(const Simulation::Requirements::Parameters& params) {
    if (!data_) throw std::logic_error("unbound improvement requirement");
    GameEffects::ArgumentProcessor args(params, data_->resolve);
    m_eImprovementType = args.GetImprovementIndex("ImprovementType", data_->types, -1);
    auto& signals = data_->build.game.grants.game.GetSignals();
    Disconnect();
    m_ImprovementConstructedEventHandle = signals.improvement_constructed.Subscribe(
        // Linux XP2 RVA 0x2402fd0
        [this](const GameCore::Map::IInstance::Plot* plot, const GameCore::ImprovementInitializationParameters& built) {
            OnImprovementConstructedOrDestroyed(GameEffects::ImprovementReference::Create(
                data_->build.game, plot, GameCore::ImprovementInitializationParameters(built.type)));
        });
    m_ImprovementDestroyedEventHandle = signals.improvement_destroyed.Subscribe(
        // Linux XP2 RVA 0x24030f0
        [this](const GameCore::Map::IInstance::Plot* plot, std::int32_t previous_owner, std::int32_t, bool) {
            // XP2 passes the previous player in edx as the type, ignoring ecx.
            OnImprovementConstructedOrDestroyed(GameEffects::ImprovementReference::Create(
                data_->build.game, plot, GameCore::ImprovementInitializationParameters(previous_owner)));
        });
    // Linux XP2 RVA 0x2403210
    auto changed = [this](const GameCore::Map::IInstance::Plot* plot, std::int32_t type) {
        OnImprovementConstructedOrDestroyed(GameEffects::ImprovementReference::Create(
            data_->build.game, plot, GameCore::ImprovementInitializationParameters(type)));
    };
    m_ImprovementPillagedEventHandle = signals.improvement_pillaged.Subscribe(changed);
    m_ImprovementRepairedEventHandle = signals.improvement_repaired.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x2383510
GameEffects::RequirementState PlayerHasImprovement::Test() {
    const auto context = data_->resolve(GetContext());
    const auto* interface = dynamic_cast<const Simulation::Modifiers::Events::PlayerInterface*>(context.get());
    const auto* player = interface ? interface->GetPlayer() : nullptr;
    return player && data_->build.GetNumImprovementsOfType(player->GetID(), m_eImprovementType) > 0
        ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2383560
void PlayerHasImprovement::OnImprovementConstructedOrDestroyed(const GameEffects::ImprovementReference& improvement) {
    if (improvement.type == m_eImprovementType) SetState(true);
}

} // namespace GameEffects::Requirements

namespace GameEffects {

// XP2 pending 0x23de0a0
bool ImprovementReference::operator<(const GameEffects::ImprovementReference & other) const {
    /* XP2 assembly
    0x23de0a0: push   r15
    0x23de0a2: push   r14
    0x23de0a4: push   rbx
    0x23de0a5: sub    rsp,0x30
    0x23de0a9: mov    r14,rsi
    0x23de0ac: mov    rbx,rdi
    0x23de0af: mov    eax,DWORD PTR [rbx+0x8]
    0x23de0b2: mov    DWORD PTR [rsp+0x18],eax
    0x23de0b6: mov    eax,DWORD PTR [rbx+0xc]
    0x23de0b9: mov    DWORD PTR [rsp+0x1c],eax
    0x23de0bd: lea    rdi,[rsp+0x20]
    0x23de0c2: mov    rsi,rbx
    0x23de0c5: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x23de0ca: mov    eax,DWORD PTR [rbx+0x10]
    0x23de0cd: mov    DWORD PTR [rsp+0x28],eax
    0x23de0d1: mov    eax,DWORD PTR [r14+0x8]
    0x23de0d5: mov    DWORD PTR [rsp],eax
    0x23de0d8: mov    eax,DWORD PTR [r14+0xc]
    0x23de0dc: mov    DWORD PTR [rsp+0x4],eax
    0x23de0e0: lea    rdi,[rsp+0x8]
    0x23de0e5: mov    rsi,r14
    0x23de0e8: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x23de0ed: mov    eax,DWORD PTR [r14+0x10]
    0x23de0f1: mov    DWORD PTR [rsp+0x10],eax
    0x23de0f5: mov    eax,DWORD PTR [rsp+0x18]
    0x23de0f9: mov    ecx,DWORD PTR [rsp]
    0x23de0fc: mov    bl,0x1
    0x23de0fe: cmp    eax,ecx
    0x23de100: jl     23de140
    0x23de102: cmp    ecx,eax
    0x23de104: jl     23de13e
    0x23de106: mov    eax,DWORD PTR [rsp+0x1c]
    0x23de10a: mov    ecx,DWORD PTR [rsp+0x4]
    0x23de10e: cmp    eax,ecx
    0x23de110: jl     23de140
    0x23de112: cmp    ecx,eax
    0x23de114: jl     23de13e
    0x23de116: lea    r14,[rsp+0x20]
    0x23de11b: lea    r15,[rsp+0x8]
    0x23de120: mov    rdi,r14
    0x23de123: mov    rsi,r15
    0x23de126: call   1face20 <GameCore::Player::ComponentID::operator<(GameCore::Player::ComponentID const&) const@plt>
    0x23de12b: test   al,al
    0x23de12d: jne    23de140
    0x23de12f: mov    rdi,r15
    0x23de132: mov    rsi,r14
    0x23de135: call   1face20 <GameCore::Player::ComponentID::operator<(GameCore::Player::ComponentID const&) const@plt>
    0x23de13a: test   al,al
    0x23de13c: je     23de14c
    0x23de13e: xor    ebx,ebx
    0x23de140: mov    eax,ebx
    0x23de142: add    rsp,0x30
    0x23de146: pop    rbx
    0x23de147: pop    r14
    0x23de149: pop    r15
    0x23de14b: ret
    0x23de14c: mov    eax,DWORD PTR [rsp+0x28]
    0x23de150: cmp    eax,DWORD PTR [rsp+0x10]
    0x23de154: setl   bl
    0x23de157: jmp    23de140
    */
    ::xp2::unimplemented(0x23de0a0);
}

// XP2 pending 0x242fe30
void ImprovementReference::Construct(const GameEffects::ImprovementReference &) {
    /* XP2 assembly
    0x242fe30: push   r14
    0x242fe32: push   rbx
    0x242fe33: push   rax
    0x242fe34: mov    rbx,rsi
    0x242fe37: mov    r14,rdi
    0x242fe3a: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x242fe3f: mov    eax,DWORD PTR [rbx+0x10]
    0x242fe42: mov    DWORD PTR [r14+0x10],eax
    0x242fe46: mov    rax,QWORD PTR [rbx+0x8]
    0x242fe4a: mov    QWORD PTR [r14+0x8],rax
    0x242fe4e: add    rsp,0x8
    0x242fe52: pop    rbx
    0x242fe53: pop    r14
    0x242fe55: ret
    */
    ::xp2::unimplemented(0x242fe30);
}

} // namespace GameEffects

namespace GameEffects::Objects {

// XP2 pending 0x23e86b0
void Belief::Destruct() {
    /* XP2 assembly
    0x23e86b0: push   rbx
    0x23e86b1: mov    rbx,rdi
    0x23e86b4: call   1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    0x23e86b9: mov    rdi,rbx
    0x23e86bc: pop    rbx
    0x23e86bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x23e86b0);
}

// XP2 pending 0x23e86f0
std::string Belief::GetTypeName() const {
    /* XP2 assembly
    0x23e86f0: push   r14
    0x23e86f2: push   rbx
    0x23e86f3: push   rax
    0x23e86f4: mov    rbx,rdi
    0x23e86f7: xorps  xmm0,xmm0
    0x23e86fa: movups XMMWORD PTR [rbx],xmm0
    0x23e86fd: mov    QWORD PTR [rbx+0x10],0x0
    0x23e8705: lea    r14,[rip+0xabc89e]        # 2ea4faa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf87a>
    0x23e870c: mov    rdi,r14
    0x23e870f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23e8714: mov    rdi,rbx
    0x23e8717: mov    rsi,r14
    0x23e871a: mov    rdx,rax
    0x23e871d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23e8722: mov    rax,rbx
    0x23e8725: add    rsp,0x8
    0x23e8729: pop    rbx
    0x23e872a: pop    r14
    0x23e872c: ret
    */
    ::xp2::unimplemented(0x23e86f0);
}

// XP2 pending 0x23e8730
std::string Belief::GetName() const {
    /* XP2 assembly
    0x23e8730: push   r14
    0x23e8732: push   rbx
    0x23e8733: push   rax
    0x23e8734: mov    r14,rsi
    0x23e8737: mov    rbx,rdi
    0x23e873a: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x23e873f: mov    esi,DWORD PTR [r14+0x110]
    0x23e8746: mov    rdi,rax
    0x23e8749: call   1e1f5e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::At(unsigned int) const@plt>
    0x23e874e: test   rax,rax
    0x23e8751: je     23e876e
    0x23e8753: mov    rdi,rax
    0x23e8756: call   1fb4ba0 <GameCore::Definition::Belief::GetName() const@plt>
    0x23e875b: mov    r14,rax
    0x23e875e: xorps  xmm0,xmm0
    0x23e8761: movups XMMWORD PTR [rbx],xmm0
    0x23e8764: mov    QWORD PTR [rbx+0x10],0x0
    0x23e876c: jmp    23e8783
    0x23e876e: xorps  xmm0,xmm0
    0x23e8771: movups XMMWORD PTR [rbx],xmm0
    0x23e8774: mov    QWORD PTR [rbx+0x10],0x0
    0x23e877c: lea    r14,[rip+0xabc842]        # 2ea4fc5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf895>
    0x23e8783: mov    rdi,r14
    0x23e8786: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23e878b: mov    rdi,rbx
    0x23e878e: mov    rsi,r14
    0x23e8791: mov    rdx,rax
    0x23e8794: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23e8799: mov    rax,rbx
    0x23e879c: add    rsp,0x8
    0x23e87a0: pop    rbx
    0x23e87a1: pop    r14
    0x23e87a3: ret
    */
    ::xp2::unimplemented(0x23e8730);
}

// XP2 pending 0x23e88a0
std::string Belief::ToString() const {
    /* XP2 assembly
    0x23e88a0: push   rbp
    0x23e88a1: push   r15
    0x23e88a3: push   r14
    0x23e88a5: push   r13
    0x23e88a7: push   r12
    0x23e88a9: push   rbx
    0x23e88aa: sub    rsp,0x118
    0x23e88b1: mov    r12,rsi
    0x23e88b4: mov    r15,rdi
    0x23e88b7: mov    rbx,QWORD PTR [r12+0x114]
    0x23e88bf: lea    rdi,[rsp+0x80]
    0x23e88c7: mov    r13,QWORD PTR [rip+0x17349ea]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23e88ce: lea    rbp,[r13+0x40]
    0x23e88d2: mov    QWORD PTR [rsp+0x10],rbp
    0x23e88d7: lea    r14,[rsp+0x18]
    0x23e88dc: mov    rax,QWORD PTR [rip+0x172f965]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23e88e3: lea    rcx,[rax+0x18]
    0x23e88e7: mov    QWORD PTR [rsp],rcx
    0x23e88eb: add    rax,0x40
    0x23e88ef: mov    QWORD PTR [rsp+0x80],rax
    0x23e88f7: mov    QWORD PTR [rsp+0x8],0x0
    0x23e8900: mov    rsi,r14
    0x23e8903: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23e8908: mov    QWORD PTR [rsp+0x108],0x0
    0x23e8914: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23e8919: mov    DWORD PTR [rsp+0x110],eax
    0x23e8920: lea    rax,[r13+0x18]
    0x23e8924: mov    QWORD PTR [rsp],rax
    0x23e8928: add    r13,0x68
    0x23e892c: mov    QWORD PTR [rsp+0x80],r13
    0x23e8934: mov    QWORD PTR [rsp+0x10],rbp
    0x23e8939: mov    rdi,r14
    0x23e893c: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23e8941: mov    rax,QWORD PTR [rip+0x1724390]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23e8948: add    rax,0x10
    0x23e894c: mov    QWORD PTR [rsp+0x18],rax
    0x23e8951: xorps  xmm0,xmm0
    0x23e8954: movups XMMWORD PTR [rsp+0x68],xmm0
    0x23e8959: movups XMMWORD PTR [rsp+0x58],xmm0
    0x23e895e: mov    DWORD PTR [rsp+0x78],0x18
    0x23e8966: lea    rdi,[rsp+0x10]
    0x23e896b: lea    rsi,[rip+0xabc662]        # 2ea4fd4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8a4>
    0x23e8972: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23e8977: mov    esi,DWORD PTR [r12+0x110]
    0x23e897f: mov    rdi,rax
    0x23e8982: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23e8987: lea    rsi,[rip+0xb6fe47]        # 2f587d5 <Serialization::CurrentVersion+0x879>
    0x23e898e: mov    rdi,rax
    0x23e8991: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23e8996: mov    rdi,rax
    0x23e8999: mov    esi,ebx
    0x23e899b: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23e89a0: lea    rsi,[rip+0xabc636]        # 2ea4fdd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8ad>
    0x23e89a7: mov    rdi,rax
    0x23e89aa: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23e89af: shr    rbx,0x20
    0x23e89b3: mov    rdi,rax
    0x23e89b6: mov    esi,ebx
    0x23e89b8: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23e89bd: mov    rdi,r15
    0x23e89c0: mov    rsi,r14
    0x23e89c3: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23e89c8: mov    rdi,rsp
    0x23e89cb: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23e89d0: mov    rax,r15
    0x23e89d3: add    rsp,0x118
    0x23e89da: pop    rbx
    0x23e89db: pop    r12
    0x23e89dd: pop    r13
    0x23e89df: pop    r14
    0x23e89e1: pop    r15
    0x23e89e3: pop    rbp
    0x23e89e4: ret
    0x23e89e5: mov    rbx,rax
    0x23e89e8: mov    rsi,QWORD PTR [rip+0x1726649]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23e89ef: add    rsi,0x8
    0x23e89f3: mov    rdi,rsp
    0x23e89f6: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23e89fb: jmp    23e8a00
    0x23e89fd: mov    rbx,rax
    0x23e8a00: lea    rdi,[rsp+0x80]
    0x23e8a08: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23e8a0d: mov    rdi,rbx
    0x23e8a10: call   1f76d40 <_Unwind_Resume@plt>
    0x23e8a15: mov    rbx,rax
    0x23e8a18: mov    rdi,rsp
    0x23e8a1b: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23e8a20: mov    rdi,rbx
    0x23e8a23: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23e88a0);
}

// XP2 pending 0x23e8a40
bool Belief::operator<(const GameEffects::IModifierObject & rhs) const {
    /* XP2 assembly
    0x23e8a40: push   r15
    0x23e8a42: push   r14
    0x23e8a44: push   r12
    0x23e8a46: push   rbx
    0x23e8a47: push   rax
    0x23e8a48: mov    rbx,rsi
    0x23e8a4b: mov    r14,rdi
    0x23e8a4e: movabs r15,0x97665b84749f5abf
    0x23e8a58: movabs r12,0x4345c3b50983574e
    0x23e8a62: mov    rax,QWORD PTR [rbx]
    0x23e8a65: mov    rdi,rbx
    0x23e8a68: call   QWORD PTR [rax+0x10]
    0x23e8a6b: mov    rdi,rax
    0x23e8a6e: mov    rsi,rdx
    0x23e8a71: mov    rdx,r12
    0x23e8a74: mov    rcx,r15
    0x23e8a77: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23e8a7c: test   al,al
    0x23e8a7e: je     23e8a9b
    0x23e8a80: mov    ecx,DWORD PTR [r14+0x110]
    0x23e8a87: mov    edx,DWORD PTR [rbx+0x110]
    0x23e8a8d: mov    al,0x1
    0x23e8a8f: cmp    ecx,edx
    0x23e8a91: jl     23e8ae5
    0x23e8a93: cmp    edx,ecx
    0x23e8a95: jge    23e8ac0
    0x23e8a97: xor    eax,eax
    0x23e8a99: jmp    23e8ae5
    0x23e8a9b: mov    rax,QWORD PTR [rbx]
    0x23e8a9e: mov    rdi,rbx
    0x23e8aa1: call   QWORD PTR [rax+0x10]
    0x23e8aa4: mov    rdi,rax
    0x23e8aa7: mov    rsi,rdx
    0x23e8aaa: mov    rdx,r12
    0x23e8aad: mov    rcx,r15
    0x23e8ab0: add    rsp,0x8
    0x23e8ab4: pop    rbx
    0x23e8ab5: pop    r12
    0x23e8ab7: pop    r14
    0x23e8ab9: pop    r15
    0x23e8abb: jmp    1f0cb20 <Types::operator<(Types::guid_t, Types::guid_t)@plt>
    0x23e8ac0: mov    ecx,DWORD PTR [r14+0x114]
    0x23e8ac7: mov    edx,DWORD PTR [rbx+0x114]
    0x23e8acd: cmp    ecx,edx
    0x23e8acf: jl     23e8ae5
    0x23e8ad1: cmp    edx,ecx
    0x23e8ad3: jl     23e8a97
    0x23e8ad5: mov    eax,DWORD PTR [r14+0x118]
    0x23e8adc: cmp    eax,DWORD PTR [rbx+0x118]
    0x23e8ae2: setl   al
    0x23e8ae5: add    rsp,0x8
    0x23e8ae9: pop    rbx
    0x23e8aea: pop    r12
    0x23e8aec: pop    r14
    0x23e8aee: pop    r15
    0x23e8af0: ret
    */
    ::xp2::unimplemented(0x23e8a40);
}

// XP2 pending 0x23e8ea0
void City::Destruct() {
    /* XP2 assembly
    0x23e8ea0: push   rbx
    0x23e8ea1: mov    rbx,rdi
    0x23e8ea4: call   1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    0x23e8ea9: mov    rdi,rbx
    0x23e8eac: pop    rbx
    0x23e8ead: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x23e8ea0);
}

// XP2 pending 0x23e8f50
std::string City::GetTypeName() const {
    /* XP2 assembly
    0x23e8f50: push   r14
    0x23e8f52: push   rbx
    0x23e8f53: push   rax
    0x23e8f54: mov    rbx,rdi
    0x23e8f57: xorps  xmm0,xmm0
    0x23e8f5a: movups XMMWORD PTR [rbx],xmm0
    0x23e8f5d: mov    QWORD PTR [rbx+0x10],0x0
    0x23e8f65: lea    r14,[rip+0xabc07e]        # 2ea4fea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8ba>
    0x23e8f6c: mov    rdi,r14
    0x23e8f6f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23e8f74: mov    rdi,rbx
    0x23e8f77: mov    rsi,r14
    0x23e8f7a: mov    rdx,rax
    0x23e8f7d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23e8f82: mov    rax,rbx
    0x23e8f85: add    rsp,0x8
    0x23e8f89: pop    rbx
    0x23e8f8a: pop    r14
    0x23e8f8c: ret
    */
    ::xp2::unimplemented(0x23e8f50);
}

// XP2 pending 0x23e8f90
std::string City::GetName() const {
    /* XP2 assembly
    0x23e8f90: push   r14
    0x23e8f92: push   rbx
    0x23e8f93: push   rax
    0x23e8f94: mov    rbx,rdi
    0x23e8f97: mov    rdi,rsi
    0x23e8f9a: call   1e16bf0 <GameEffects::Objects::City::GetCity() const@plt>
    0x23e8f9f: test   rax,rax
    0x23e8fa2: je     23e8fb2
    0x23e8fa4: mov    rcx,QWORD PTR [rax]
    0x23e8fa7: mov    rdi,rax
    0x23e8faa: call   QWORD PTR [rcx+0x30]
    0x23e8fad: mov    r14,rax
    0x23e8fb0: jmp    23e8fb9
    0x23e8fb2: lea    r14,[rip+0xabc04a]        # 2ea5003 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8d3>
    0x23e8fb9: xorps  xmm0,xmm0
    0x23e8fbc: movups XMMWORD PTR [rbx],xmm0
    0x23e8fbf: mov    QWORD PTR [rbx+0x10],0x0
    0x23e8fc7: mov    rdi,r14
    0x23e8fca: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23e8fcf: mov    rdi,rbx
    0x23e8fd2: mov    rsi,r14
    0x23e8fd5: mov    rdx,rax
    0x23e8fd8: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23e8fdd: mov    rax,rbx
    0x23e8fe0: add    rsp,0x8
    0x23e8fe4: pop    rbx
    0x23e8fe5: pop    r14
    0x23e8fe7: ret
    */
    ::xp2::unimplemented(0x23e8f90);
}

// XP2 pending 0x23e9140
std::string City::ToString() const {
    /* XP2 assembly
    0x23e9140: push   rbp
    0x23e9141: push   r15
    0x23e9143: push   r14
    0x23e9145: push   r13
    0x23e9147: push   r12
    0x23e9149: push   rbx
    0x23e914a: sub    rsp,0x118
    0x23e9151: mov    r13,rsi
    0x23e9154: mov    r15,rdi
    0x23e9157: lea    r12,[rsp+0x80]
    0x23e915f: mov    rbp,QWORD PTR [rip+0x1734152]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23e9166: lea    rbx,[rbp+0x40]
    0x23e916a: mov    QWORD PTR [rsp+0x10],rbx
    0x23e916f: lea    r14,[rsp+0x18]
    0x23e9174: mov    rax,QWORD PTR [rip+0x172f0cd]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23e917b: lea    rcx,[rax+0x18]
    0x23e917f: mov    QWORD PTR [rsp],rcx
    0x23e9183: add    rax,0x40
    0x23e9187: mov    QWORD PTR [rsp+0x80],rax
    0x23e918f: mov    QWORD PTR [rsp+0x8],0x0
    0x23e9198: mov    rdi,r12
    0x23e919b: mov    rsi,r14
    0x23e919e: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23e91a3: mov    QWORD PTR [rsp+0x108],0x0
    0x23e91af: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23e91b4: mov    DWORD PTR [rsp+0x110],eax
    0x23e91bb: lea    rax,[rbp+0x18]
    0x23e91bf: mov    QWORD PTR [rsp],rax
    0x23e91c3: add    rbp,0x68
    0x23e91c7: mov    QWORD PTR [rsp+0x80],rbp
    0x23e91cf: mov    QWORD PTR [rsp+0x10],rbx
    0x23e91d4: mov    rdi,r14
    0x23e91d7: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23e91dc: mov    rax,QWORD PTR [rip+0x1723af5]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23e91e3: add    rax,0x10
    0x23e91e7: mov    QWORD PTR [rsp+0x18],rax
    0x23e91ec: xorps  xmm0,xmm0
    0x23e91ef: movups XMMWORD PTR [rsp+0x68],xmm0
    0x23e91f4: movups XMMWORD PTR [rsp+0x58],xmm0
    0x23e91f9: mov    DWORD PTR [rsp+0x78],0x18
    0x23e9201: lea    r12,[rsp+0x10]
    0x23e9206: lea    rsi,[rip+0xabbe03]        # 2ea5010 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8e0>
    0x23e920d: mov    rdi,r12
    0x23e9210: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23e9215: mov    rbp,rax
    0x23e9218: lea    rbx,[r13+0x120]
    0x23e921f: mov    rdi,rbx
    0x23e9222: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x23e9227: mov    rdi,rbp
    0x23e922a: mov    esi,eax
    0x23e922c: call   1f89f30 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(unsigned int)@plt>
    0x23e9231: lea    rsi,[rip+0xa49d23]        # 2e32f5b <typeinfo name for GameCore::AI::UnitProduction+0x8db>
    0x23e9238: mov    rdi,rax
    0x23e923b: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23e9240: lea    rsi,[rip+0xabbdd0]        # 2ea5017 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8e7>
    0x23e9247: mov    rdi,rax
    0x23e924a: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23e924f: mov    rbp,rax
    0x23e9252: mov    rdi,rbx
    0x23e9255: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x23e925a: mov    rdi,rbp
    0x23e925d: mov    esi,eax
    0x23e925f: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23e9264: mov    rdi,r13
    0x23e9267: call   1e16bf0 <GameEffects::Objects::City::GetCity() const@plt>
    0x23e926c: mov    rbx,rax
    0x23e926f: test   rbx,rbx
    0x23e9272: je     23e929a
    0x23e9274: lea    rsi,[rip+0xabbda6]        # 2ea5021 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8f1>
    0x23e927b: mov    rdi,r12
    0x23e927e: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23e9283: mov    r12,rax
    0x23e9286: mov    rax,QWORD PTR [rbx]
    0x23e9289: mov    rdi,rbx
    0x23e928c: call   QWORD PTR [rax+0x30]
    0x23e928f: mov    rdi,r12
    0x23e9292: mov    rsi,rax
    0x23e9295: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23e929a: mov    rdi,r15
    0x23e929d: mov    rsi,r14
    0x23e92a0: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23e92a5: mov    rdi,rsp
    0x23e92a8: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23e92ad: mov    rax,r15
    0x23e92b0: add    rsp,0x118
    0x23e92b7: pop    rbx
    0x23e92b8: pop    r12
    0x23e92ba: pop    r13
    0x23e92bc: pop    r14
    0x23e92be: pop    r15
    0x23e92c0: pop    rbp
    0x23e92c1: ret
    0x23e92c2: mov    rbx,rax
    0x23e92c5: mov    rsi,QWORD PTR [rip+0x1725d6c]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23e92cc: add    rsi,0x8
    0x23e92d0: mov    rdi,rsp
    0x23e92d3: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23e92d8: jmp    23e92dd
    0x23e92da: mov    rbx,rax
    0x23e92dd: mov    rdi,r12
    0x23e92e0: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23e92e5: mov    rdi,rbx
    0x23e92e8: call   1f76d40 <_Unwind_Resume@plt>
    0x23e92ed: jmp    23e92ef
    0x23e92ef: mov    rbx,rax
    0x23e92f2: mov    rdi,rsp
    0x23e92f5: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23e92fa: mov    rdi,rbx
    0x23e92fd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23e9140);
}

// XP2 pending 0x23e9310
bool City::operator<(const GameEffects::IModifierObject & rhs) const {
    /* XP2 assembly
    0x23e9310: push   rbp
    0x23e9311: push   r15
    0x23e9313: push   r14
    0x23e9315: push   r12
    0x23e9317: push   rbx
    0x23e9318: mov    rbx,rsi
    0x23e931b: mov    r14,rdi
    0x23e931e: movabs r15,0x601797ef21c756a5
    0x23e9328: movabs rbp,0x4d5f3ad18f769784
    0x23e9332: mov    rax,QWORD PTR [rbx]
    0x23e9335: mov    rdi,rbx
    0x23e9338: call   QWORD PTR [rax+0x10]
    0x23e933b: mov    rdi,rax
    0x23e933e: mov    rsi,rdx
    0x23e9341: mov    rdx,rbp
    0x23e9344: mov    rcx,r15
    0x23e9347: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23e934c: test   al,al
    0x23e934e: je     23e9384
    0x23e9350: lea    r12,[r14+0x120]
    0x23e9357: lea    rbp,[rbx+0x120]
    0x23e935e: mov    rdi,r12
    0x23e9361: mov    rsi,rbp
    0x23e9364: call   1face20 <GameCore::Player::ComponentID::operator<(GameCore::Player::ComponentID const&) const@plt>
    0x23e9369: mov    r15b,0x1
    0x23e936c: test   al,al
    0x23e936e: jne    23e93cc
    0x23e9370: mov    rdi,rbp
    0x23e9373: mov    rsi,r12
    0x23e9376: call   1face20 <GameCore::Player::ComponentID::operator<(GameCore::Player::ComponentID const&) const@plt>
    0x23e937b: test   al,al
    0x23e937d: je     23e93a6
    0x23e937f: xor    r15d,r15d
    0x23e9382: jmp    23e93cc
    0x23e9384: mov    rax,QWORD PTR [rbx]
    0x23e9387: mov    rdi,rbx
    0x23e938a: call   QWORD PTR [rax+0x10]
    0x23e938d: mov    rdi,rax
    0x23e9390: mov    rsi,rdx
    0x23e9393: mov    rdx,rbp
    0x23e9396: mov    rcx,r15
    0x23e9399: pop    rbx
    0x23e939a: pop    r12
    0x23e939c: pop    r14
    0x23e939e: pop    r15
    0x23e93a0: pop    rbp
    0x23e93a1: jmp    1f0cb20 <Types::operator<(Types::guid_t, Types::guid_t)@plt>
    0x23e93a6: mov    eax,DWORD PTR [r14+0x128]
    0x23e93ad: mov    ecx,DWORD PTR [rbx+0x128]
    0x23e93b3: cmp    eax,ecx
    0x23e93b5: jl     23e93cc
    0x23e93b7: cmp    ecx,eax
    0x23e93b9: jl     23e937f
    0x23e93bb: mov    eax,DWORD PTR [r14+0x12c]
    0x23e93c2: cmp    eax,DWORD PTR [rbx+0x12c]
    0x23e93c8: setl   r15b
    0x23e93cc: mov    eax,r15d
    0x23e93cf: pop    rbx
    0x23e93d0: pop    r12
    0x23e93d2: pop    r14
    0x23e93d4: pop    r15
    0x23e93d6: pop    rbp
    0x23e93d7: ret
    */
    ::xp2::unimplemented(0x23e9310);
}

// XP2 pending 0x23e9f80
void District::Destruct() {
    /* XP2 assembly
    0x23e9f80: push   rbx
    0x23e9f81: mov    rbx,rdi
    0x23e9f84: call   1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    0x23e9f89: mov    rdi,rbx
    0x23e9f8c: pop    rbx
    0x23e9f8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x23e9f80);
}

// XP2 pending 0x23ea030
std::string District::GetTypeName() const {
    /* XP2 assembly
    0x23ea030: push   r14
    0x23ea032: push   rbx
    0x23ea033: push   rax
    0x23ea034: mov    rbx,rdi
    0x23ea037: xorps  xmm0,xmm0
    0x23ea03a: movups XMMWORD PTR [rbx],xmm0
    0x23ea03d: mov    QWORD PTR [rbx+0x10],0x0
    0x23ea045: lea    r14,[rip+0xabb00a]        # 2ea5056 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf926>
    0x23ea04c: mov    rdi,r14
    0x23ea04f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23ea054: mov    rdi,rbx
    0x23ea057: mov    rsi,r14
    0x23ea05a: mov    rdx,rax
    0x23ea05d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23ea062: mov    rax,rbx
    0x23ea065: add    rsp,0x8
    0x23ea069: pop    rbx
    0x23ea06a: pop    r14
    0x23ea06c: ret
    */
    ::xp2::unimplemented(0x23ea030);
}

// XP2 pending 0x23ea070
std::string District::GetName() const {
    /* XP2 assembly
    0x23ea070: push   r14
    0x23ea072: push   rbx
    0x23ea073: push   rax
    0x23ea074: mov    rbx,rdi
    0x23ea077: mov    rdi,rsi
    0x23ea07a: call   1f81420 <GameEffects::Objects::District::GetDistrict() const@plt>
    0x23ea07f: test   rax,rax
    0x23ea082: je     23ea091
    0x23ea084: mov    rdi,rax
    0x23ea087: call   1f72f70 <GameCore::District::Instance::GetName() const@plt>
    0x23ea08c: mov    r14,rax
    0x23ea08f: jmp    23ea098
    0x23ea091: lea    r14,[rip+0xabafdb]        # 2ea5073 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf943>
    0x23ea098: xorps  xmm0,xmm0
    0x23ea09b: movups XMMWORD PTR [rbx],xmm0
    0x23ea09e: mov    QWORD PTR [rbx+0x10],0x0
    0x23ea0a6: mov    rdi,r14
    0x23ea0a9: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23ea0ae: mov    rdi,rbx
    0x23ea0b1: mov    rsi,r14
    0x23ea0b4: mov    rdx,rax
    0x23ea0b7: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23ea0bc: mov    rax,rbx
    0x23ea0bf: add    rsp,0x8
    0x23ea0c3: pop    rbx
    0x23ea0c4: pop    r14
    0x23ea0c6: ret
    */
    ::xp2::unimplemented(0x23ea070);
}

// XP2 pending 0x23ea250
std::string District::ToString() const {
    /* XP2 assembly
    0x23ea250: push   rbp
    0x23ea251: push   r15
    0x23ea253: push   r14
    0x23ea255: push   r13
    0x23ea257: push   r12
    0x23ea259: push   rbx
    0x23ea25a: sub    rsp,0x118
    0x23ea261: mov    r13,rsi
    0x23ea264: mov    r12,rdi
    0x23ea267: lea    r15,[rsp+0x80]
    0x23ea26f: mov    rbp,QWORD PTR [rip+0x1733042]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23ea276: lea    rbx,[rbp+0x40]
    0x23ea27a: mov    QWORD PTR [rsp+0x10],rbx
    0x23ea27f: lea    r14,[rsp+0x18]
    0x23ea284: mov    rax,QWORD PTR [rip+0x172dfbd]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23ea28b: lea    rcx,[rax+0x18]
    0x23ea28f: mov    QWORD PTR [rsp],rcx
    0x23ea293: add    rax,0x40
    0x23ea297: mov    QWORD PTR [rsp+0x80],rax
    0x23ea29f: mov    QWORD PTR [rsp+0x8],0x0
    0x23ea2a8: mov    rdi,r15
    0x23ea2ab: mov    rsi,r14
    0x23ea2ae: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23ea2b3: mov    QWORD PTR [rsp+0x108],0x0
    0x23ea2bf: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23ea2c4: mov    DWORD PTR [rsp+0x110],eax
    0x23ea2cb: lea    rax,[rbp+0x18]
    0x23ea2cf: mov    QWORD PTR [rsp],rax
    0x23ea2d3: add    rbp,0x68
    0x23ea2d7: mov    QWORD PTR [rsp+0x80],rbp
    0x23ea2df: mov    QWORD PTR [rsp+0x10],rbx
    0x23ea2e4: mov    rdi,r14
    0x23ea2e7: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23ea2ec: mov    rax,QWORD PTR [rip+0x17229e5]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23ea2f3: add    rax,0x10
    0x23ea2f7: mov    QWORD PTR [rsp+0x18],rax
    0x23ea2fc: xorps  xmm0,xmm0
    0x23ea2ff: movups XMMWORD PTR [rsp+0x68],xmm0
    0x23ea304: movups XMMWORD PTR [rsp+0x58],xmm0
    0x23ea309: mov    DWORD PTR [rsp+0x78],0x18
    0x23ea311: lea    r15,[rsp+0x10]
    0x23ea316: lea    rsi,[rip+0xb1a8fd]        # 2f04c1a <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x6da>
    0x23ea31d: mov    rdi,r15
    0x23ea320: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ea325: mov    rbp,rax
    0x23ea328: lea    rbx,[r13+0x128]
    0x23ea32f: mov    rdi,rbx
    0x23ea332: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x23ea337: mov    rdi,rbp
    0x23ea33a: mov    esi,eax
    0x23ea33c: call   1f89f30 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(unsigned int)@plt>
    0x23ea341: lea    rsi,[rip+0xabaccf]        # 2ea5017 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8e7>
    0x23ea348: mov    rdi,rax
    0x23ea34b: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ea350: mov    rbp,rax
    0x23ea353: mov    rdi,rbx
    0x23ea356: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x23ea35b: mov    rdi,rbp
    0x23ea35e: mov    esi,eax
    0x23ea360: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23ea365: lea    rsi,[rip+0xabad18]        # 2ea5084 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf954>
    0x23ea36c: mov    rdi,rax
    0x23ea36f: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ea374: mov    esi,DWORD PTR [r13+0x130]
    0x23ea37b: mov    rdi,rax
    0x23ea37e: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23ea383: lea    rsi,[rip+0xabad06]        # 2ea5090 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf960>
    0x23ea38a: mov    rdi,rax
    0x23ea38d: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ea392: mov    esi,DWORD PTR [r13+0x134]
    0x23ea399: mov    rdi,rax
    0x23ea39c: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23ea3a1: mov    rdi,r13
    0x23ea3a4: call   1f81420 <GameEffects::Objects::District::GetDistrict() const@plt>
    0x23ea3a9: test   rax,rax
    0x23ea3ac: je     23ea3f0
    0x23ea3ae: mov    rdi,rax
    0x23ea3b1: call   1e8ff30 <GameCore::District::Instance::GetCity() const@plt>
    0x23ea3b6: mov    rbx,rax
    0x23ea3b9: lea    rsi,[rip+0xabacdd]        # 2ea509d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf96d>
    0x23ea3c0: mov    rdi,r15
    0x23ea3c3: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ea3c8: test   rbx,rbx
    0x23ea3cb: je     23ea3e1
    0x23ea3cd: mov    rdi,rbx
    0x23ea3d0: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x23ea3d5: mov    rdi,r15
    0x23ea3d8: mov    esi,eax
    0x23ea3da: call   1f89f30 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(unsigned int)@plt>
    0x23ea3df: jmp    23ea3f0
    0x23ea3e1: lea    rsi,[rip+0xaac376]        # 2e9675e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x102e>
    0x23ea3e8: mov    rdi,r15
    0x23ea3eb: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ea3f0: mov    rdi,r12
    0x23ea3f3: mov    rsi,r14
    0x23ea3f6: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23ea3fb: mov    rdi,rsp
    0x23ea3fe: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23ea403: mov    rax,r12
    0x23ea406: add    rsp,0x118
    0x23ea40d: pop    rbx
    0x23ea40e: pop    r12
    0x23ea410: pop    r13
    0x23ea412: pop    r14
    0x23ea414: pop    r15
    0x23ea416: pop    rbp
    0x23ea417: ret
    0x23ea418: mov    rbx,rax
    0x23ea41b: mov    rsi,QWORD PTR [rip+0x1724c16]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23ea422: add    rsi,0x8
    0x23ea426: mov    rdi,rsp
    0x23ea429: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23ea42e: jmp    23ea433
    0x23ea430: mov    rbx,rax
    0x23ea433: mov    rdi,r15
    0x23ea436: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23ea43b: mov    rdi,rbx
    0x23ea43e: call   1f76d40 <_Unwind_Resume@plt>
    0x23ea443: jmp    23ea447
    0x23ea445: jmp    23ea447
    0x23ea447: mov    rbx,rax
    0x23ea44a: mov    rdi,rsp
    0x23ea44d: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23ea452: mov    rdi,rbx
    0x23ea455: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23ea250);
}

// XP2 pending 0x23ea460
bool District::operator<(const GameEffects::IModifierObject & rhs) const {
    /* XP2 assembly
    0x23ea460: push   rbp
    0x23ea461: push   r15
    0x23ea463: push   r14
    0x23ea465: push   r12
    0x23ea467: push   rbx
    0x23ea468: mov    rbx,rsi
    0x23ea46b: mov    r14,rdi
    0x23ea46e: movabs r15,0xc2d31d316f46c2ab
    0x23ea478: movabs rbp,0x44146d4f8e47cb11
    0x23ea482: mov    rax,QWORD PTR [rbx]
    0x23ea485: mov    rdi,rbx
    0x23ea488: call   QWORD PTR [rax+0x10]
    0x23ea48b: mov    rdi,rax
    0x23ea48e: mov    rsi,rdx
    0x23ea491: mov    rdx,rbp
    0x23ea494: mov    rcx,r15
    0x23ea497: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23ea49c: test   al,al
    0x23ea49e: je     23ea4d4
    0x23ea4a0: lea    r12,[r14+0x128]
    0x23ea4a7: lea    rbp,[rbx+0x128]
    0x23ea4ae: mov    rdi,r12
    0x23ea4b1: mov    rsi,rbp
    0x23ea4b4: call   1face20 <GameCore::Player::ComponentID::operator<(GameCore::Player::ComponentID const&) const@plt>
    0x23ea4b9: mov    r15b,0x1
    0x23ea4bc: test   al,al
    0x23ea4be: jne    23ea51c
    0x23ea4c0: mov    rdi,rbp
    0x23ea4c3: mov    rsi,r12
    0x23ea4c6: call   1face20 <GameCore::Player::ComponentID::operator<(GameCore::Player::ComponentID const&) const@plt>
    0x23ea4cb: test   al,al
    0x23ea4cd: je     23ea4f6
    0x23ea4cf: xor    r15d,r15d
    0x23ea4d2: jmp    23ea51c
    0x23ea4d4: mov    rax,QWORD PTR [rbx]
    0x23ea4d7: mov    rdi,rbx
    0x23ea4da: call   QWORD PTR [rax+0x10]
    0x23ea4dd: mov    rdi,rax
    0x23ea4e0: mov    rsi,rdx
    0x23ea4e3: mov    rdx,rbp
    0x23ea4e6: mov    rcx,r15
    0x23ea4e9: pop    rbx
    0x23ea4ea: pop    r12
    0x23ea4ec: pop    r14
    0x23ea4ee: pop    r15
    0x23ea4f0: pop    rbp
    0x23ea4f1: jmp    1f0cb20 <Types::operator<(Types::guid_t, Types::guid_t)@plt>
    0x23ea4f6: mov    eax,DWORD PTR [r14+0x130]
    0x23ea4fd: mov    ecx,DWORD PTR [rbx+0x130]
    0x23ea503: cmp    eax,ecx
    0x23ea505: jl     23ea51c
    0x23ea507: cmp    ecx,eax
    0x23ea509: jl     23ea4cf
    0x23ea50b: mov    eax,DWORD PTR [r14+0x134]
    0x23ea512: cmp    eax,DWORD PTR [rbx+0x134]
    0x23ea518: setl   r15b
    0x23ea51c: mov    eax,r15d
    0x23ea51f: pop    rbx
    0x23ea520: pop    r12
    0x23ea522: pop    r14
    0x23ea524: pop    r15
    0x23ea526: pop    rbp
    0x23ea527: ret
    */
    ::xp2::unimplemented(0x23ea460);
}

// XP2 pending 0x23ec980
void Improvement::Destruct() {
    /* XP2 assembly
    0x23ec980: push   rbx
    0x23ec981: mov    rbx,rdi
    0x23ec984: call   1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    0x23ec989: mov    rdi,rbx
    0x23ec98c: pop    rbx
    0x23ec98d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x23ec980);
}

// XP2 pending 0x23ec9c0
std::string Improvement::GetTypeName() const {
    /* XP2 assembly
    0x23ec9c0: push   r14
    0x23ec9c2: push   rbx
    0x23ec9c3: push   rax
    0x23ec9c4: mov    rbx,rdi
    0x23ec9c7: xorps  xmm0,xmm0
    0x23ec9ca: movups XMMWORD PTR [rbx],xmm0
    0x23ec9cd: mov    QWORD PTR [rbx+0x10],0x0
    0x23ec9d5: lea    r14,[rip+0xab876b]        # 2ea5147 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfa17>
    0x23ec9dc: mov    rdi,r14
    0x23ec9df: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23ec9e4: mov    rdi,rbx
    0x23ec9e7: mov    rsi,r14
    0x23ec9ea: mov    rdx,rax
    0x23ec9ed: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23ec9f2: mov    rax,rbx
    0x23ec9f5: add    rsp,0x8
    0x23ec9f9: pop    rbx
    0x23ec9fa: pop    r14
    0x23ec9fc: ret
    */
    ::xp2::unimplemented(0x23ec9c0);
}

// XP2 pending 0x23eca00
std::string Improvement::GetName() const {
    /* XP2 assembly
    0x23eca00: push   r14
    0x23eca02: push   rbx
    0x23eca03: push   rax
    0x23eca04: mov    r14,rsi
    0x23eca07: mov    rbx,rdi
    0x23eca0a: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x23eca0f: mov    esi,DWORD PTR [r14+0x134]
    0x23eca16: mov    rdi,rax
    0x23eca19: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x23eca1e: test   rax,rax
    0x23eca21: je     23eca3e
    0x23eca23: mov    rdi,rax
    0x23eca26: call   1e28a90 <GameCore::Definition::Improvement::GetName() const@plt>
    0x23eca2b: mov    r14,rax
    0x23eca2e: xorps  xmm0,xmm0
    0x23eca31: movups XMMWORD PTR [rbx],xmm0
    0x23eca34: mov    QWORD PTR [rbx+0x10],0x0
    0x23eca3c: jmp    23eca53
    0x23eca3e: xorps  xmm0,xmm0
    0x23eca41: movups XMMWORD PTR [rbx],xmm0
    0x23eca44: mov    QWORD PTR [rbx+0x10],0x0
    0x23eca4c: lea    r14,[rip+0xab8714]        # 2ea5167 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfa37>
    0x23eca53: mov    rdi,r14
    0x23eca56: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23eca5b: mov    rdi,rbx
    0x23eca5e: mov    rsi,r14
    0x23eca61: mov    rdx,rax
    0x23eca64: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23eca69: mov    rax,rbx
    0x23eca6c: add    rsp,0x8
    0x23eca70: pop    rbx
    0x23eca71: pop    r14
    0x23eca73: ret
    */
    ::xp2::unimplemented(0x23eca00);
}

// XP2 pending 0x23ecc60
std::string Improvement::ToString() const {
    /* XP2 assembly
    0x23ecc60: push   rbp
    0x23ecc61: push   r15
    0x23ecc63: push   r14
    0x23ecc65: push   r13
    0x23ecc67: push   r12
    0x23ecc69: push   rbx
    0x23ecc6a: sub    rsp,0x118
    0x23ecc71: mov    r13,rsi
    0x23ecc74: mov    r15,rdi
    0x23ecc77: lea    r12,[rsp+0x80]
    0x23ecc7f: mov    rbp,QWORD PTR [rip+0x1730632]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23ecc86: lea    rbx,[rbp+0x40]
    0x23ecc8a: mov    QWORD PTR [rsp+0x10],rbx
    0x23ecc8f: lea    r14,[rsp+0x18]
    0x23ecc94: mov    rax,QWORD PTR [rip+0x172b5ad]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23ecc9b: lea    rcx,[rax+0x18]
    0x23ecc9f: mov    QWORD PTR [rsp],rcx
    0x23ecca3: add    rax,0x40
    0x23ecca7: mov    QWORD PTR [rsp+0x80],rax
    0x23eccaf: mov    QWORD PTR [rsp+0x8],0x0
    0x23eccb8: mov    rdi,r12
    0x23eccbb: mov    rsi,r14
    0x23eccbe: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23eccc3: mov    QWORD PTR [rsp+0x108],0x0
    0x23ecccf: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23eccd4: mov    DWORD PTR [rsp+0x110],eax
    0x23eccdb: lea    rax,[rbp+0x18]
    0x23eccdf: mov    QWORD PTR [rsp],rax
    0x23ecce3: add    rbp,0x68
    0x23ecce7: mov    QWORD PTR [rsp+0x80],rbp
    0x23eccef: mov    QWORD PTR [rsp+0x10],rbx
    0x23eccf4: mov    rdi,r14
    0x23eccf7: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23eccfc: mov    rax,QWORD PTR [rip+0x171ffd5]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23ecd03: add    rax,0x10
    0x23ecd07: mov    QWORD PTR [rsp+0x18],rax
    0x23ecd0c: xorps  xmm0,xmm0
    0x23ecd0f: movups XMMWORD PTR [rsp+0x68],xmm0
    0x23ecd14: movups XMMWORD PTR [rsp+0x58],xmm0
    0x23ecd19: mov    DWORD PTR [rsp+0x78],0x18
    0x23ecd21: lea    rdi,[rsp+0x10]
    0x23ecd26: lea    rsi,[rip+0xb17e29]        # 2f04b56 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x616>
    0x23ecd2d: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ecd32: mov    esi,DWORD PTR [r13+0x134]
    0x23ecd39: mov    rdi,rax
    0x23ecd3c: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23ecd41: lea    rsi,[rip+0xab8433]        # 2ea517b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfa4b>
    0x23ecd48: mov    rdi,rax
    0x23ecd4b: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ecd50: mov    esi,DWORD PTR [r13+0x130]
    0x23ecd57: mov    rdi,rax
    0x23ecd5a: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23ecd5f: lea    rsi,[rip+0xab82b1]        # 2ea5017 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8e7>
    0x23ecd66: mov    rdi,rax
    0x23ecd69: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ecd6e: mov    esi,DWORD PTR [r13+0x138]
    0x23ecd75: mov    rdi,rax
    0x23ecd78: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23ecd7d: mov    rdi,r15
    0x23ecd80: mov    rsi,r14
    0x23ecd83: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23ecd88: mov    rdi,rsp
    0x23ecd8b: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23ecd90: mov    rax,r15
    0x23ecd93: add    rsp,0x118
    0x23ecd9a: pop    rbx
    0x23ecd9b: pop    r12
    0x23ecd9d: pop    r13
    0x23ecd9f: pop    r14
    0x23ecda1: pop    r15
    0x23ecda3: pop    rbp
    0x23ecda4: ret
    0x23ecda5: mov    rbx,rax
    0x23ecda8: mov    rsi,QWORD PTR [rip+0x1722289]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23ecdaf: add    rsi,0x8
    0x23ecdb3: mov    rdi,rsp
    0x23ecdb6: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23ecdbb: jmp    23ecdc0
    0x23ecdbd: mov    rbx,rax
    0x23ecdc0: mov    rdi,r12
    0x23ecdc3: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23ecdc8: mov    rdi,rbx
    0x23ecdcb: call   1f76d40 <_Unwind_Resume@plt>
    0x23ecdd0: mov    rbx,rax
    0x23ecdd3: mov    rdi,rsp
    0x23ecdd6: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23ecddb: mov    rdi,rbx
    0x23ecdde: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23ecc60);
}

// XP2 pending 0x23ece00
bool Improvement::operator<(const GameEffects::IModifierObject & rhs) const {
    /* XP2 assembly
    0x23ece00: push   r15
    0x23ece02: push   r14
    0x23ece04: push   r12
    0x23ece06: push   rbx
    0x23ece07: push   rax
    0x23ece08: mov    rbx,rsi
    0x23ece0b: mov    r12,rdi
    0x23ece0e: movabs r14,0x451ad7781fac5e3a
    0x23ece18: movabs r15,0x190e6e0cea11a2a7
    0x23ece22: mov    rax,QWORD PTR [rbx]
    0x23ece25: mov    rdi,rbx
    0x23ece28: call   QWORD PTR [rax+0x10]
    0x23ece2b: mov    rdi,rax
    0x23ece2e: mov    rsi,rdx
    0x23ece31: mov    rdx,r14
    0x23ece34: mov    rcx,r15
    0x23ece37: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23ece3c: test   al,al
    0x23ece3e: je     23ece64
    0x23ece40: add    r12,0x128
    0x23ece47: add    rbx,0x128
    0x23ece4e: mov    rdi,r12
    0x23ece51: mov    rsi,rbx
    0x23ece54: add    rsp,0x8
    0x23ece58: pop    rbx
    0x23ece59: pop    r12
    0x23ece5b: pop    r14
    0x23ece5d: pop    r15
    0x23ece5f: jmp    1f3c530 <GameEffects::ImprovementReference::operator<(GameEffects::ImprovementReference const&) const@plt>
    0x23ece64: mov    rax,QWORD PTR [rbx]
    0x23ece67: mov    rdi,rbx
    0x23ece6a: call   QWORD PTR [rax+0x10]
    0x23ece6d: mov    rdi,rax
    0x23ece70: mov    rsi,rdx
    0x23ece73: mov    rdx,r14
    0x23ece76: mov    rcx,r15
    0x23ece79: add    rsp,0x8
    0x23ece7d: pop    rbx
    0x23ece7e: pop    r12
    0x23ece80: pop    r14
    0x23ece82: pop    r15
    0x23ece84: jmp    1f0cb20 <Types::operator<(Types::guid_t, Types::guid_t)@plt>
    */
    ::xp2::unimplemented(0x23ece00);
}

// XP2 pending 0x23ed590
void Player::Destruct() {
    /* XP2 assembly
    0x23ed590: push   rbx
    0x23ed591: mov    rbx,rdi
    0x23ed594: call   1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    0x23ed599: mov    rdi,rbx
    0x23ed59c: pop    rbx
    0x23ed59d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x23ed590);
}

// XP2 pending 0x23ed5f0
std::string Player::GetTypeName() const {
    /* XP2 assembly
    0x23ed5f0: push   r14
    0x23ed5f2: push   rbx
    0x23ed5f3: push   rax
    0x23ed5f4: mov    rbx,rdi
    0x23ed5f7: xorps  xmm0,xmm0
    0x23ed5fa: movups XMMWORD PTR [rbx],xmm0
    0x23ed5fd: mov    QWORD PTR [rbx+0x10],0x0
    0x23ed605: lea    r14,[rip+0xab7b7d]        # 2ea5189 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfa59>
    0x23ed60c: mov    rdi,r14
    0x23ed60f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23ed614: mov    rdi,rbx
    0x23ed617: mov    rsi,r14
    0x23ed61a: mov    rdx,rax
    0x23ed61d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23ed622: mov    rax,rbx
    0x23ed625: add    rsp,0x8
    0x23ed629: pop    rbx
    0x23ed62a: pop    r14
    0x23ed62c: ret
    */
    ::xp2::unimplemented(0x23ed5f0);
}

// XP2 pending 0x23ed630
std::string Player::GetName() const {
    /* XP2 assembly
    0x23ed630: push   r14
    0x23ed632: push   rbx
    0x23ed633: push   rax
    0x23ed634: mov    rbx,rdi
    0x23ed637: mov    rax,QWORD PTR [rsi]
    0x23ed63a: mov    rdi,rsi
    0x23ed63d: call   QWORD PTR [rax+0xf8]
    0x23ed643: test   rax,rax
    0x23ed646: je     23ed655
    0x23ed648: mov    rdi,rax
    0x23ed64b: call   1e93b50 <GameCore::Player::Instance::GetName() const@plt>
    0x23ed650: mov    r14,rax
    0x23ed653: jmp    23ed65c
    0x23ed655: lea    r14,[rip+0xab7b48]        # 2ea51a4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfa74>
    0x23ed65c: xorps  xmm0,xmm0
    0x23ed65f: movups XMMWORD PTR [rbx],xmm0
    0x23ed662: mov    QWORD PTR [rbx+0x10],0x0
    0x23ed66a: mov    rdi,r14
    0x23ed66d: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23ed672: mov    rdi,rbx
    0x23ed675: mov    rsi,r14
    0x23ed678: mov    rdx,rax
    0x23ed67b: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23ed680: mov    rax,rbx
    0x23ed683: add    rsp,0x8
    0x23ed687: pop    rbx
    0x23ed688: pop    r14
    0x23ed68a: ret
    */
    ::xp2::unimplemented(0x23ed630);
}

// XP2 pending 0x23ed780
bool Player::operator<(const GameEffects::IModifierObject & rhs) const {
    /* XP2 assembly
    0x23ed780: push   r15
    0x23ed782: push   r14
    0x23ed784: push   r12
    0x23ed786: push   rbx
    0x23ed787: push   rax
    0x23ed788: mov    rbx,rsi
    0x23ed78b: mov    r14,rdi
    0x23ed78e: mov    rax,QWORD PTR [rbx]
    0x23ed791: mov    rdi,rbx
    0x23ed794: call   QWORD PTR [rax+0x10]
    0x23ed797: mov    r15,rax
    0x23ed79a: mov    r12,rdx
    0x23ed79d: mov    rax,QWORD PTR [r14]
    0x23ed7a0: mov    rdi,r14
    0x23ed7a3: call   QWORD PTR [rax+0x10]
    0x23ed7a6: mov    rcx,rdx
    0x23ed7a9: mov    rdi,r15
    0x23ed7ac: mov    rsi,r12
    0x23ed7af: mov    rdx,rax
    0x23ed7b2: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23ed7b7: test   al,al
    0x23ed7b9: je     23ed7d6
    0x23ed7bb: mov    ecx,DWORD PTR [r14+0x110]
    0x23ed7c2: mov    edx,DWORD PTR [rbx+0x110]
    0x23ed7c8: mov    al,0x1
    0x23ed7ca: cmp    ecx,edx
    0x23ed7cc: jl     23ed82f
    0x23ed7ce: cmp    edx,ecx
    0x23ed7d0: jge    23ed80a
    0x23ed7d2: xor    eax,eax
    0x23ed7d4: jmp    23ed82f
    0x23ed7d6: mov    rax,QWORD PTR [rbx]
    0x23ed7d9: mov    rdi,rbx
    0x23ed7dc: call   QWORD PTR [rax+0x10]
    0x23ed7df: mov    rbx,rax
    0x23ed7e2: mov    r15,rdx
    0x23ed7e5: mov    rax,QWORD PTR [r14]
    0x23ed7e8: mov    rdi,r14
    0x23ed7eb: call   QWORD PTR [rax+0x10]
    0x23ed7ee: mov    rcx,rdx
    0x23ed7f1: mov    rdi,rbx
    0x23ed7f4: mov    rsi,r15
    0x23ed7f7: mov    rdx,rax
    0x23ed7fa: add    rsp,0x8
    0x23ed7fe: pop    rbx
    0x23ed7ff: pop    r12
    0x23ed801: pop    r14
    0x23ed803: pop    r15
    0x23ed805: jmp    1f0cb20 <Types::operator<(Types::guid_t, Types::guid_t)@plt>
    0x23ed80a: mov    ecx,DWORD PTR [r14+0x114]
    0x23ed811: mov    edx,DWORD PTR [rbx+0x114]
    0x23ed817: cmp    ecx,edx
    0x23ed819: jl     23ed82f
    0x23ed81b: cmp    edx,ecx
    0x23ed81d: jl     23ed7d2
    0x23ed81f: mov    eax,DWORD PTR [r14+0x118]
    0x23ed826: cmp    eax,DWORD PTR [rbx+0x118]
    0x23ed82c: setl   al
    0x23ed82f: add    rsp,0x8
    0x23ed833: pop    rbx
    0x23ed834: pop    r12
    0x23ed836: pop    r14
    0x23ed838: pop    r15
    0x23ed83a: ret
    */
    ::xp2::unimplemented(0x23ed780);
}

// XP2 pending 0x23ed8c0
std::string Player::ToString() const {
    /* XP2 assembly
    0x23ed8c0: push   rbp
    0x23ed8c1: push   r15
    0x23ed8c3: push   r14
    0x23ed8c5: push   r13
    0x23ed8c7: push   r12
    0x23ed8c9: push   rbx
    0x23ed8ca: sub    rsp,0x118
    0x23ed8d1: mov    r15,rsi
    0x23ed8d4: mov    r13,rdi
    0x23ed8d7: lea    r12,[rsp+0x80]
    0x23ed8df: mov    rbp,QWORD PTR [rip+0x172f9d2]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23ed8e6: lea    rbx,[rbp+0x40]
    0x23ed8ea: mov    QWORD PTR [rsp+0x10],rbx
    0x23ed8ef: lea    r14,[rsp+0x18]
    0x23ed8f4: mov    rax,QWORD PTR [rip+0x172a94d]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23ed8fb: lea    rcx,[rax+0x18]
    0x23ed8ff: mov    QWORD PTR [rsp],rcx
    0x23ed903: add    rax,0x40
    0x23ed907: mov    QWORD PTR [rsp+0x80],rax
    0x23ed90f: mov    QWORD PTR [rsp+0x8],0x0
    0x23ed918: mov    rdi,r12
    0x23ed91b: mov    rsi,r14
    0x23ed91e: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23ed923: mov    QWORD PTR [rsp+0x108],0x0
    0x23ed92f: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23ed934: mov    DWORD PTR [rsp+0x110],eax
    0x23ed93b: lea    rax,[rbp+0x18]
    0x23ed93f: mov    QWORD PTR [rsp],rax
    0x23ed943: add    rbp,0x68
    0x23ed947: mov    QWORD PTR [rsp+0x80],rbp
    0x23ed94f: mov    QWORD PTR [rsp+0x10],rbx
    0x23ed954: mov    rdi,r14
    0x23ed957: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23ed95c: mov    rax,QWORD PTR [rip+0x171f375]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23ed963: add    rax,0x10
    0x23ed967: mov    QWORD PTR [rsp+0x18],rax
    0x23ed96c: xorps  xmm0,xmm0
    0x23ed96f: movups XMMWORD PTR [rsp+0x68],xmm0
    0x23ed974: movups XMMWORD PTR [rsp+0x58],xmm0
    0x23ed979: mov    DWORD PTR [rsp+0x78],0x18
    0x23ed981: lea    rdi,[rsp+0x10]
    0x23ed986: lea    rsi,[rip+0xb6ae4a]        # 2f587d7 <Serialization::CurrentVersion+0x87b>
    0x23ed98d: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23ed992: mov    esi,DWORD PTR [r15+0x110]
    0x23ed999: mov    rdi,rax
    0x23ed99c: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23ed9a1: mov    rdi,r13
    0x23ed9a4: mov    rsi,r14
    0x23ed9a7: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23ed9ac: mov    rdi,rsp
    0x23ed9af: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23ed9b4: mov    rax,r13
    0x23ed9b7: add    rsp,0x118
    0x23ed9be: pop    rbx
    0x23ed9bf: pop    r12
    0x23ed9c1: pop    r13
    0x23ed9c3: pop    r14
    0x23ed9c5: pop    r15
    0x23ed9c7: pop    rbp
    0x23ed9c8: ret
    0x23ed9c9: mov    rbx,rax
    0x23ed9cc: mov    rsi,QWORD PTR [rip+0x1721665]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23ed9d3: add    rsi,0x8
    0x23ed9d7: mov    rdi,rsp
    0x23ed9da: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23ed9df: jmp    23ed9e4
    0x23ed9e1: mov    rbx,rax
    0x23ed9e4: mov    rdi,r12
    0x23ed9e7: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23ed9ec: mov    rdi,rbx
    0x23ed9ef: call   1f76d40 <_Unwind_Resume@plt>
    0x23ed9f4: mov    rbx,rax
    0x23ed9f7: mov    rdi,rsp
    0x23ed9fa: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23ed9ff: mov    rdi,rbx
    0x23eda02: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23ed8c0);
}

// XP2 pending 0x23ef800
void Team::Destruct() {
    /* XP2 assembly
    0x23ef800: push   rbx
    0x23ef801: mov    rbx,rdi
    0x23ef804: call   1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    0x23ef809: mov    rdi,rbx
    0x23ef80c: pop    rbx
    0x23ef80d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x23ef800);
}

// XP2 pending 0x23ef840
std::string Team::GetTypeName() const {
    /* XP2 assembly
    0x23ef840: push   r14
    0x23ef842: push   rbx
    0x23ef843: push   rax
    0x23ef844: mov    rbx,rdi
    0x23ef847: xorps  xmm0,xmm0
    0x23ef84a: movups XMMWORD PTR [rbx],xmm0
    0x23ef84d: mov    QWORD PTR [rbx+0x10],0x0
    0x23ef855: lea    r14,[rip+0xab5a27]        # 2ea5283 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfb53>
    0x23ef85c: mov    rdi,r14
    0x23ef85f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23ef864: mov    rdi,rbx
    0x23ef867: mov    rsi,r14
    0x23ef86a: mov    rdx,rax
    0x23ef86d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23ef872: mov    rax,rbx
    0x23ef875: add    rsp,0x8
    0x23ef879: pop    rbx
    0x23ef87a: pop    r14
    0x23ef87c: ret
    */
    ::xp2::unimplemented(0x23ef840);
}

// XP2 pending 0x23ef880
std::string Team::GetName() const {
    /* XP2 assembly
    0x23ef880: push   r14
    0x23ef882: push   rbx
    0x23ef883: sub    rsp,0x88
    0x23ef88a: mov    rbx,rsi
    0x23ef88d: mov    r14,rdi
    0x23ef890: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x23ef895: mov    edx,DWORD PTR [rbx+0x110]
    0x23ef89b: lea    rbx,[rsp+0x8]
    0x23ef8a0: mov    rdi,rbx
    0x23ef8a3: mov    rsi,rax
    0x23ef8a6: call   1efdcb0 <GameCore::Configuration::Game::Instance::GetTeamName(GameCore::TeamTypes) const@plt>
    0x23ef8ab: mov    rdi,rbx
    0x23ef8ae: call   1e68110 <Localization::String::toUTF8()@plt>
    0x23ef8b3: mov    rbx,rax
    0x23ef8b6: xorps  xmm0,xmm0
    0x23ef8b9: movups XMMWORD PTR [r14],xmm0
    0x23ef8bd: mov    QWORD PTR [r14+0x10],0x0
    0x23ef8c5: mov    rdi,rbx
    0x23ef8c8: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23ef8cd: mov    rdi,r14
    0x23ef8d0: mov    rsi,rbx
    0x23ef8d3: mov    rdx,rax
    0x23ef8d6: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23ef8db: lea    rdi,[rsp+0x8]
    0x23ef8e0: call   1e2f960 <Localization::String::~String()@plt>
    0x23ef8e5: mov    rax,r14
    0x23ef8e8: add    rsp,0x88
    0x23ef8ef: pop    rbx
    0x23ef8f0: pop    r14
    0x23ef8f2: ret
    0x23ef8f3: mov    rbx,rax
    0x23ef8f6: lea    rdi,[rsp+0x8]
    0x23ef8fb: call   1e2f960 <Localization::String::~String()@plt>
    0x23ef900: mov    rdi,rbx
    0x23ef903: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23ef880);
}

// XP2 pending 0x23efa00
bool Team::operator<(const GameEffects::IModifierObject & rhs) const {
    /* XP2 assembly
    0x23efa00: push   r15
    0x23efa02: push   r14
    0x23efa04: push   r12
    0x23efa06: push   rbx
    0x23efa07: push   rax
    0x23efa08: mov    rbx,rsi
    0x23efa0b: mov    r14,rdi
    0x23efa0e: mov    rax,QWORD PTR [rbx]
    0x23efa11: mov    rdi,rbx
    0x23efa14: call   QWORD PTR [rax+0x10]
    0x23efa17: mov    r15,rax
    0x23efa1a: mov    r12,rdx
    0x23efa1d: mov    rax,QWORD PTR [r14]
    0x23efa20: mov    rdi,r14
    0x23efa23: call   QWORD PTR [rax+0x10]
    0x23efa26: mov    rcx,rdx
    0x23efa29: mov    rdi,r15
    0x23efa2c: mov    rsi,r12
    0x23efa2f: mov    rdx,rax
    0x23efa32: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23efa37: test   al,al
    0x23efa39: je     23efa57
    0x23efa3b: mov    eax,DWORD PTR [r14+0x110]
    0x23efa42: cmp    eax,DWORD PTR [rbx+0x110]
    0x23efa48: setl   al
    0x23efa4b: add    rsp,0x8
    0x23efa4f: pop    rbx
    0x23efa50: pop    r12
    0x23efa52: pop    r14
    0x23efa54: pop    r15
    0x23efa56: ret
    0x23efa57: mov    rax,QWORD PTR [rbx]
    0x23efa5a: mov    rdi,rbx
    0x23efa5d: call   QWORD PTR [rax+0x10]
    0x23efa60: mov    rbx,rax
    0x23efa63: mov    r15,rdx
    0x23efa66: mov    rax,QWORD PTR [r14]
    0x23efa69: mov    rdi,r14
    0x23efa6c: call   QWORD PTR [rax+0x10]
    0x23efa6f: mov    rcx,rdx
    0x23efa72: mov    rdi,rbx
    0x23efa75: mov    rsi,r15
    0x23efa78: mov    rdx,rax
    0x23efa7b: add    rsp,0x8
    0x23efa7f: pop    rbx
    0x23efa80: pop    r12
    0x23efa82: pop    r14
    0x23efa84: pop    r15
    0x23efa86: jmp    1f0cb20 <Types::operator<(Types::guid_t, Types::guid_t)@plt>
    */
    ::xp2::unimplemented(0x23efa00);
}

// XP2 pending 0x23efaf0
std::string Team::ToString() const {
    /* XP2 assembly
    0x23efaf0: push   rbp
    0x23efaf1: push   r15
    0x23efaf3: push   r14
    0x23efaf5: push   r13
    0x23efaf7: push   r12
    0x23efaf9: push   rbx
    0x23efafa: sub    rsp,0x118
    0x23efb01: mov    r15,rsi
    0x23efb04: mov    r13,rdi
    0x23efb07: lea    r12,[rsp+0x80]
    0x23efb0f: mov    rbp,QWORD PTR [rip+0x172d7a2]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23efb16: lea    rbx,[rbp+0x40]
    0x23efb1a: mov    QWORD PTR [rsp+0x10],rbx
    0x23efb1f: lea    r14,[rsp+0x18]
    0x23efb24: mov    rax,QWORD PTR [rip+0x172871d]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23efb2b: lea    rcx,[rax+0x18]
    0x23efb2f: mov    QWORD PTR [rsp],rcx
    0x23efb33: add    rax,0x40
    0x23efb37: mov    QWORD PTR [rsp+0x80],rax
    0x23efb3f: mov    QWORD PTR [rsp+0x8],0x0
    0x23efb48: mov    rdi,r12
    0x23efb4b: mov    rsi,r14
    0x23efb4e: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23efb53: mov    QWORD PTR [rsp+0x108],0x0
    0x23efb5f: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23efb64: mov    DWORD PTR [rsp+0x110],eax
    0x23efb6b: lea    rax,[rbp+0x18]
    0x23efb6f: mov    QWORD PTR [rsp],rax
    0x23efb73: add    rbp,0x68
    0x23efb77: mov    QWORD PTR [rsp+0x80],rbp
    0x23efb7f: mov    QWORD PTR [rsp+0x10],rbx
    0x23efb84: mov    rdi,r14
    0x23efb87: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23efb8c: mov    rax,QWORD PTR [rip+0x171d145]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23efb93: add    rax,0x10
    0x23efb97: mov    QWORD PTR [rsp+0x18],rax
    0x23efb9c: xorps  xmm0,xmm0
    0x23efb9f: movups XMMWORD PTR [rsp+0x68],xmm0
    0x23efba4: movups XMMWORD PTR [rsp+0x58],xmm0
    0x23efba9: mov    DWORD PTR [rsp+0x78],0x18
    0x23efbb1: lea    rdi,[rsp+0x10]
    0x23efbb6: lea    rsi,[rip+0xab56df]        # 2ea529c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfb6c>
    0x23efbbd: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23efbc2: mov    esi,DWORD PTR [r15+0x110]
    0x23efbc9: mov    rdi,rax
    0x23efbcc: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23efbd1: mov    rdi,r13
    0x23efbd4: mov    rsi,r14
    0x23efbd7: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23efbdc: mov    rdi,rsp
    0x23efbdf: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23efbe4: mov    rax,r13
    0x23efbe7: add    rsp,0x118
    0x23efbee: pop    rbx
    0x23efbef: pop    r12
    0x23efbf1: pop    r13
    0x23efbf3: pop    r14
    0x23efbf5: pop    r15
    0x23efbf7: pop    rbp
    0x23efbf8: ret
    0x23efbf9: mov    rbx,rax
    0x23efbfc: mov    rsi,QWORD PTR [rip+0x171f435]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23efc03: add    rsi,0x8
    0x23efc07: mov    rdi,rsp
    0x23efc0a: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23efc0f: jmp    23efc14
    0x23efc11: mov    rbx,rax
    0x23efc14: mov    rdi,r12
    0x23efc17: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23efc1c: mov    rdi,rbx
    0x23efc1f: call   1f76d40 <_Unwind_Resume@plt>
    0x23efc24: mov    rbx,rax
    0x23efc27: mov    rdi,rsp
    0x23efc2a: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23efc2f: mov    rdi,rbx
    0x23efc32: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23efaf0);
}

// XP2 pending 0x23f0cc0
void Unit::Destruct() {
    /* XP2 assembly
    0x23f0cc0: push   rbx
    0x23f0cc1: mov    rbx,rdi
    0x23f0cc4: call   1e7cec0 <GameEffects::Objects::ModifierObject::~ModifierObject()@plt>
    0x23f0cc9: mov    rdi,rbx
    0x23f0ccc: pop    rbx
    0x23f0ccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x23f0cc0);
}

// XP2 pending 0x23f0d30
std::string Unit::GetTypeName() const {
    /* XP2 assembly
    0x23f0d30: push   r14
    0x23f0d32: push   rbx
    0x23f0d33: push   rax
    0x23f0d34: mov    rbx,rdi
    0x23f0d37: xorps  xmm0,xmm0
    0x23f0d3a: movups XMMWORD PTR [rbx],xmm0
    0x23f0d3d: mov    QWORD PTR [rbx+0x10],0x0
    0x23f0d45: lea    r14,[rip+0xab458a]        # 2ea52d6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfba6>
    0x23f0d4c: mov    rdi,r14
    0x23f0d4f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23f0d54: mov    rdi,rbx
    0x23f0d57: mov    rsi,r14
    0x23f0d5a: mov    rdx,rax
    0x23f0d5d: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23f0d62: mov    rax,rbx
    0x23f0d65: add    rsp,0x8
    0x23f0d69: pop    rbx
    0x23f0d6a: pop    r14
    0x23f0d6c: ret
    */
    ::xp2::unimplemented(0x23f0d30);
}

// XP2 pending 0x23f0d70
std::string Unit::GetName() const {
    /* XP2 assembly
    0x23f0d70: push   r14
    0x23f0d72: push   rbx
    0x23f0d73: push   rax
    0x23f0d74: mov    rbx,rdi
    0x23f0d77: mov    rdi,rsi
    0x23f0d7a: call   1f083c0 <GameEffects::Objects::Unit::GetUnit() const@plt>
    0x23f0d7f: test   rax,rax
    0x23f0d82: je     23f0d92
    0x23f0d84: mov    rcx,QWORD PTR [rax]
    0x23f0d87: mov    rdi,rax
    0x23f0d8a: call   QWORD PTR [rcx+0x30]
    0x23f0d8d: mov    r14,rax
    0x23f0d90: jmp    23f0d99
    0x23f0d92: lea    r14,[rip+0xab4556]        # 2ea52ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfbbf>
    0x23f0d99: xorps  xmm0,xmm0
    0x23f0d9c: movups XMMWORD PTR [rbx],xmm0
    0x23f0d9f: mov    QWORD PTR [rbx+0x10],0x0
    0x23f0da7: mov    rdi,r14
    0x23f0daa: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23f0daf: mov    rdi,rbx
    0x23f0db2: mov    rsi,r14
    0x23f0db5: mov    rdx,rax
    0x23f0db8: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23f0dbd: mov    rax,rbx
    0x23f0dc0: add    rsp,0x8
    0x23f0dc4: pop    rbx
    0x23f0dc5: pop    r14
    0x23f0dc7: ret
    */
    ::xp2::unimplemented(0x23f0d70);
}

// XP2 pending 0x23f0f20
std::string Unit::ToString() const {
    /* XP2 assembly
    0x23f0f20: push   rbp
    0x23f0f21: push   r15
    0x23f0f23: push   r14
    0x23f0f25: push   r13
    0x23f0f27: push   r12
    0x23f0f29: push   rbx
    0x23f0f2a: sub    rsp,0x118
    0x23f0f31: mov    r13,rsi
    0x23f0f34: mov    r15,rdi
    0x23f0f37: lea    r12,[rsp+0x80]
    0x23f0f3f: mov    rbp,QWORD PTR [rip+0x172c372]        # 3b1d2b8 <vtable for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xad268>
    0x23f0f46: lea    rbx,[rbp+0x40]
    0x23f0f4a: mov    QWORD PTR [rsp+0x10],rbx
    0x23f0f4f: lea    r14,[rsp+0x18]
    0x23f0f54: mov    rax,QWORD PTR [rip+0x17272ed]        # 3b18248 <construction vtable for std::__1::basic_istream<char, std::__1::char_traits<char> >-in-std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0xa80a8>
    0x23f0f5b: lea    rcx,[rax+0x18]
    0x23f0f5f: mov    QWORD PTR [rsp],rcx
    0x23f0f63: add    rax,0x40
    0x23f0f67: mov    QWORD PTR [rsp+0x80],rax
    0x23f0f6f: mov    QWORD PTR [rsp+0x8],0x0
    0x23f0f78: mov    rdi,r12
    0x23f0f7b: mov    rsi,r14
    0x23f0f7e: call   1f710e0 <std::__1::ios_base::init(void*)@plt>
    0x23f0f83: mov    QWORD PTR [rsp+0x108],0x0
    0x23f0f8f: call   1fa0820 <std::__1::char_traits<char>::eof()@plt>
    0x23f0f94: mov    DWORD PTR [rsp+0x110],eax
    0x23f0f9b: lea    rax,[rbp+0x18]
    0x23f0f9f: mov    QWORD PTR [rsp],rax
    0x23f0fa3: add    rbp,0x68
    0x23f0fa7: mov    QWORD PTR [rsp+0x80],rbp
    0x23f0faf: mov    QWORD PTR [rsp+0x10],rbx
    0x23f0fb4: mov    rdi,r14
    0x23f0fb7: call   1e06890 <std::__1::basic_streambuf<char, std::__1::char_traits<char> >::basic_streambuf()@plt>
    0x23f0fbc: mov    rax,QWORD PTR [rip+0x171bd15]        # 3b0ccd8 <vtable for std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ca80>
    0x23f0fc3: add    rax,0x10
    0x23f0fc7: mov    QWORD PTR [rsp+0x18],rax
    0x23f0fcc: xorps  xmm0,xmm0
    0x23f0fcf: movups XMMWORD PTR [rsp+0x68],xmm0
    0x23f0fd4: movups XMMWORD PTR [rsp+0x58],xmm0
    0x23f0fd9: mov    DWORD PTR [rsp+0x78],0x18
    0x23f0fe1: lea    r12,[rsp+0x10]
    0x23f0fe6: lea    rsi,[rip+0xab430f]        # 2ea52fc <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfbcc>
    0x23f0fed: mov    rdi,r12
    0x23f0ff0: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23f0ff5: mov    rbp,rax
    0x23f0ff8: lea    rbx,[r13+0x120]
    0x23f0fff: mov    rdi,rbx
    0x23f1002: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x23f1007: mov    rdi,rbp
    0x23f100a: mov    esi,eax
    0x23f100c: call   1f89f30 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(unsigned int)@plt>
    0x23f1011: lea    rsi,[rip+0xab3fff]        # 2ea5017 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf8e7>
    0x23f1018: mov    rdi,rax
    0x23f101b: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23f1020: mov    rbp,rax
    0x23f1023: mov    rdi,rbx
    0x23f1026: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x23f102b: mov    rdi,rbp
    0x23f102e: mov    esi,eax
    0x23f1030: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23f1035: lea    rsi,[rip+0xab4048]        # 2ea5084 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf954>
    0x23f103c: mov    rdi,rax
    0x23f103f: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23f1044: mov    esi,DWORD PTR [r13+0x128]
    0x23f104b: mov    rdi,rax
    0x23f104e: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23f1053: lea    rsi,[rip+0xab4036]        # 2ea5090 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf960>
    0x23f105a: mov    rdi,rax
    0x23f105d: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23f1062: mov    esi,DWORD PTR [r13+0x12c]
    0x23f1069: mov    rdi,rax
    0x23f106c: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23f1071: mov    rdi,r13
    0x23f1074: call   1f083c0 <GameEffects::Objects::Unit::GetUnit() const@plt>
    0x23f1079: mov    rbx,rax
    0x23f107c: test   rbx,rbx
    0x23f107f: je     23f10ed
    0x23f1081: lea    rsi,[rip+0xab427b]        # 2ea5303 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfbd3>
    0x23f1088: mov    rdi,r12
    0x23f108b: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23f1090: mov    r12,rax
    0x23f1093: mov    rdi,rbx
    0x23f1096: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x23f109b: mov    rdi,r12
    0x23f109e: mov    esi,eax
    0x23f10a0: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23f10a5: lea    rsi,[rip+0xab4260]        # 2ea530c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfbdc>
    0x23f10ac: mov    rdi,rax
    0x23f10af: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23f10b4: mov    rbp,rax
    0x23f10b7: mov    rdi,rbx
    0x23f10ba: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x23f10bf: mov    rdi,rbp
    0x23f10c2: mov    esi,eax
    0x23f10c4: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23f10c9: lea    rsi,[rip+0xb656fa]        # 2f567ca <Serialization::CurrentVersion+0x6a>
    0x23f10d0: mov    rdi,rax
    0x23f10d3: call   1e1fdc0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >& std::__1::operator<< <std::__1::char_traits<char> >(std::__1::basic_ostream<char, std::__1::char_traits<char> >&, char const*)@plt>
    0x23f10d8: mov    rbp,rax
    0x23f10db: mov    rdi,rbx
    0x23f10de: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x23f10e3: mov    rdi,rbp
    0x23f10e6: mov    esi,eax
    0x23f10e8: call   1f296a0 <std::__1::basic_ostream<char, std::__1::char_traits<char> >::operator<<(int)@plt>
    0x23f10ed: mov    rdi,r15
    0x23f10f0: mov    rsi,r14
    0x23f10f3: call   1eaf210 <std::__1::basic_stringbuf<char, std::__1::char_traits<char>, std::__1::allocator<char> >::str() const@plt>
    0x23f10f8: mov    rdi,rsp
    0x23f10fb: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23f1100: mov    rax,r15
    0x23f1103: add    rsp,0x118
    0x23f110a: pop    rbx
    0x23f110b: pop    r12
    0x23f110d: pop    r13
    0x23f110f: pop    r14
    0x23f1111: pop    r15
    0x23f1113: pop    rbp
    0x23f1114: ret
    0x23f1115: mov    rbx,rax
    0x23f1118: mov    rsi,QWORD PTR [rip+0x171df19]        # 3b0f038 <VTT for std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >+0x9ef68>
    0x23f111f: add    rsi,0x8
    0x23f1123: mov    rdi,rsp
    0x23f1126: call   1f9e700 <std::__1::basic_iostream<char, std::__1::char_traits<char> >::~basic_iostream()@plt>
    0x23f112b: jmp    23f1130
    0x23f112d: mov    rbx,rax
    0x23f1130: mov    rdi,r12
    0x23f1133: call   1f49c50 <std::__1::basic_ios<char, std::__1::char_traits<char> >::~basic_ios()@plt>
    0x23f1138: mov    rdi,rbx
    0x23f113b: call   1f76d40 <_Unwind_Resume@plt>
    0x23f1140: jmp    23f1142
    0x23f1142: mov    rbx,rax
    0x23f1145: mov    rdi,rsp
    0x23f1148: call   1ea90f0 <std::__1::basic_stringstream<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_stringstream()@plt>
    0x23f114d: mov    rdi,rbx
    0x23f1150: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23f0f20);
}

// XP2 pending 0x23f1160
bool Unit::operator<(const GameEffects::IModifierObject & rhs) const {
    /* XP2 assembly
    0x23f1160: push   rbp
    0x23f1161: push   r15
    0x23f1163: push   r14
    0x23f1165: push   r12
    0x23f1167: push   rbx
    0x23f1168: mov    rbx,rsi
    0x23f116b: mov    r14,rdi
    0x23f116e: movabs r15,0x67ad3324b6431193
    0x23f1178: movabs rbp,0x4735e437a06020a3
    0x23f1182: mov    rax,QWORD PTR [rbx]
    0x23f1185: mov    rdi,rbx
    0x23f1188: call   QWORD PTR [rax+0x10]
    0x23f118b: mov    rdi,rax
    0x23f118e: mov    rsi,rdx
    0x23f1191: mov    rdx,rbp
    0x23f1194: mov    rcx,r15
    0x23f1197: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23f119c: test   al,al
    0x23f119e: je     23f11d4
    0x23f11a0: lea    r12,[r14+0x120]
    0x23f11a7: lea    rbp,[rbx+0x120]
    0x23f11ae: mov    rdi,r12
    0x23f11b1: mov    rsi,rbp
    0x23f11b4: call   1face20 <GameCore::Player::ComponentID::operator<(GameCore::Player::ComponentID const&) const@plt>
    0x23f11b9: mov    r15b,0x1
    0x23f11bc: test   al,al
    0x23f11be: jne    23f121c
    0x23f11c0: mov    rdi,rbp
    0x23f11c3: mov    rsi,r12
    0x23f11c6: call   1face20 <GameCore::Player::ComponentID::operator<(GameCore::Player::ComponentID const&) const@plt>
    0x23f11cb: test   al,al
    0x23f11cd: je     23f11f6
    0x23f11cf: xor    r15d,r15d
    0x23f11d2: jmp    23f121c
    0x23f11d4: mov    rax,QWORD PTR [rbx]
    0x23f11d7: mov    rdi,rbx
    0x23f11da: call   QWORD PTR [rax+0x10]
    0x23f11dd: mov    rdi,rax
    0x23f11e0: mov    rsi,rdx
    0x23f11e3: mov    rdx,rbp
    0x23f11e6: mov    rcx,r15
    0x23f11e9: pop    rbx
    0x23f11ea: pop    r12
    0x23f11ec: pop    r14
    0x23f11ee: pop    r15
    0x23f11f0: pop    rbp
    0x23f11f1: jmp    1f0cb20 <Types::operator<(Types::guid_t, Types::guid_t)@plt>
    0x23f11f6: mov    eax,DWORD PTR [r14+0x128]
    0x23f11fd: mov    ecx,DWORD PTR [rbx+0x128]
    0x23f1203: cmp    eax,ecx
    0x23f1205: jl     23f121c
    0x23f1207: cmp    ecx,eax
    0x23f1209: jl     23f11cf
    0x23f120b: mov    eax,DWORD PTR [r14+0x12c]
    0x23f1212: cmp    eax,DWORD PTR [rbx+0x12c]
    0x23f1218: setl   r15b
    0x23f121c: mov    eax,r15d
    0x23f121f: pop    rbx
    0x23f1220: pop    r12
    0x23f1222: pop    r14
    0x23f1224: pop    r15
    0x23f1226: pop    rbp
    0x23f1227: ret
    */
    ::xp2::unimplemented(0x23f1160);
}

} // namespace GameEffects::Objects
