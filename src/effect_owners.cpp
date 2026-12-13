#include "c6/effect_owners.hpp"
#include "c6/builder.hpp"
#include "c6/modifier_arguments.hpp"
#include "c6/player_events.hpp"
#include "c6/requirement_system.hpp"
#include "c6/requirements/game_effects_requirements_player_has_improvement.hpp"
#include "c6/game_effects_interfaces_objects.hpp"

#include <bit>

namespace c6::modifiers::events {
namespace {
ObjectTypeId guid(std::uint64_t low, std::uint64_t high) {
    return std::bit_cast<ObjectTypeId>(std::array{low, high});
}

const Player* valid_player(const Game& game, Id id) {
    if (static_cast<Hash>(id) > Game::scratch_id || game.GetPlayerToIndex()[id] == -1) return nullptr;
    return game.GetPlayer(id);
}
} // namespace

// Linux XP2 RVA 0x23e87b0
ObjectInterface* BeliefObject::QueryInterface(const ObjectTypeId& type, bool report) {
    if (type == IBeliefInterface::GetInterfaceTypeId()) return static_cast<BeliefInterface*>(this);
    if (type == IReligionInterface::GetInterfaceTypeId()) return static_cast<ReligionInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId()) return static_cast<GameInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23e8a30
bool BeliefObject::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23e8ff0
ObjectInterface* CityObject::QueryInterface(const ObjectTypeId& type, bool report) {
    if (type == ICityInterface::GetInterfaceTypeId()) return static_cast<CityInterface*>(this);
    if (type == IPlayerInterface::GetInterfaceTypeId()) return static_cast<PlayerInterface*>(this);
    if (type == IPlotInterface::GetInterfaceTypeId()) return static_cast<PlotInterface*>(this);
    if (type == ITeamInterface::GetInterfaceTypeId()) return static_cast<TeamInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId()) return static_cast<GameInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23e9460
bool CityObject::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23e9470
Id CityObject::GetCitySubType() const { return subtype; }

// Linux XP2 RVA 0x23e9480
Id CityObject::GetCitySubValue() const { return std::bit_cast<Id>(hash); }

// Linux XP2 RVA 0x23e9690
bool CityObject::IsFixedLocation() const { return true; }

// Linux XP2 RVA 0x23ea5b0
bool DistrictObject::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23ea5c0
Id DistrictObject::GetDistrictSubType() const { return subtype; }

// Linux XP2 RVA 0x23ea5d0
Id DistrictObject::GetDistrictSubValue() const { return std::bit_cast<Id>(hash); }

// Linux XP2 RVA 0x23ea680
Component DistrictObject::GetDistrictComponentId() const { return key; }

// Linux XP2 RVA 0x23ea8b0
bool DistrictObject::IsFixedLocation() const { return true; }

// Linux XP2 RVA 0x23eca80
ObjectInterface* ImprovementObject::QueryInterface(const ObjectTypeId& type, bool report) {
    if (type == guid(0x4b5d70aab9ce0f3a, 0xd61d859616313080)) return static_cast<ImprovementInterface*>(this);
    if (type == IPlotInterface::GetInterfaceTypeId()) return static_cast<PlotInterface*>(this);
    if (type == ICityInterface::GetInterfaceTypeId()) return GetCity() ? static_cast<CityInterface*>(this) : nullptr;
    if (type == IPlayerInterface::GetInterfaceTypeId()) return static_cast<PlayerInterface*>(this);
    if (type == ITeamInterface::GetInterfaceTypeId()) return static_cast<TeamInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId()) return static_cast<GameInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23ecdf0
bool ImprovementObject::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23ecf00
Id ImprovementObject::GetImprovement() const { return reference.type; }

// Linux XP2 RVA 0x23ed0b0
bool ImprovementObject::IsFixedLocation() const { return true; }

// Linux XP2 RVA 0x23eda10
bool PlayerObject::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23eda20
Id PlayerObject::GetPlayerSubType() const { return subtype; }

// Linux XP2 RVA 0x23eda30
Id PlayerObject::GetPlayerSubValue() const { return std::bit_cast<Id>(hash); }

// Linux XP2 RVA 0x23ef910
ObjectInterface* TeamObject::QueryInterface(const ObjectTypeId& type, bool report) {
    if (type == ITeamInterface::GetInterfaceTypeId()) return static_cast<TeamInterface*>(this);
    if (type == IPlayerInterface::GetInterfaceTypeId()) return static_cast<PlayerInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId()) return static_cast<GameInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23f0dd0
ObjectInterface* UnitObject::QueryInterface(const ObjectTypeId& type, bool report) {
    if (type == IUnitInterface::GetInterfaceTypeId()) return static_cast<UnitInterface*>(this);
    if (type == IPlayerInterface::GetInterfaceTypeId()) return static_cast<PlayerInterface*>(this);
    if (type == IPlotInterface::GetInterfaceTypeId()) return static_cast<PlotInterface*>(this);
    if (type == ITeamInterface::GetInterfaceTypeId()) return static_cast<TeamInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId()) return static_cast<GameInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23f12b0
bool UnitObject::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23f12c0
Id UnitObject::GetUnitSubType() const { return subtype; }

// Linux XP2 RVA 0x23f12d0
Id UnitObject::GetUnitSubValue() const { return std::bit_cast<Id>(hash); }

// Linux XP2 RVA 0x23f14a0
bool UnitObject::IsFixedLocation() const { return false; }

// Linux XP2 RVA 0x242ea20
ImprovementReference ImprovementReference::Create(const found_city::World& game, const Map::Plot* plot,
                                                  const builder::Parameters& parameters) {
    return ImprovementReference(game, plot, parameters.type);
}

// Linux XP2 RVA 0x23ddeb0
ImprovementReference::ImprovementReference() = default;

// Linux XP2 RVA 0x23dded0
ImprovementReference::ImprovementReference(const found_city::World& game, const Map::Plot* location, Id type)
    : ImprovementReference(game, location, type,
        location ? game.plots.at(location->index).GetImprovementOwner() : -1) {}

// Linux XP2 RVA 0x23ddfa0
ImprovementReference::ImprovementReference(const found_city::World& game, const Map::Plot* location, Id type, Id owner)
    : type(type), owner(owner) {
    if (!location) return;
    plot = location->index;
    if (const auto key = game.plots.at(plot).purchased) city.Set(key->owner, key->id);
}

// Linux XP2 RVA 0x23de050
bool ImprovementReference::operator==(const ImprovementReference& rhs) const {
    return plot == rhs.plot && city == rhs.city && type == rhs.type && owner == rhs.owner;
}

City* Objects::FindCity(Component key) const {
    const auto player = world.players.find(key.owner);
    if (player == world.players.end()) return nullptr;
    auto& cities = player->second.cities;
    const auto it = cities.find(key.id);
    return it == cities.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x23ed4c0
PlayerObject::PlayerObject(Objects& objects, const Player* value, Id subtype, Hash hash)
    : ModifierObject(0), objects(objects), player(value ? value->GetID() : -1),
      subtype(value ? subtype : 0), hash(value ? hash : 0) {}

// Linux XP2 RVA 0x23ed5d0
Object PlayerObject::GetPrimaryObject() { return objects.MakeObject(GetPlayer()); }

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
    return pool.Share(std::make_shared<PlayerObject>(*this, value, subtype, hash));
}

// Linux XP2 RVA 0x23e8d70
CityObject::CityObject(Objects& objects, const City* value, Id subtype, Hash hash)
    : ModifierObject(0), objects(objects), key(value ? value->GetComponentID() : Component{-1, 2, UINT32_MAX}),
      subtype(value ? subtype : 0), hash(value ? hash : 0) {}

// Linux XP2 RVA 0x23e8ee0
Object CityObject::GetPrimaryObject() { return objects.MakeObject(GetCity()); }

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
    return pool.Share(std::make_shared<CityObject>(*this, value, subtype, hash));
}

// Linux XP2 RVA 0x23f0b90
UnitObject::UnitObject(Objects& objects, const Unit* value, Id subtype, Hash hash)
    : ModifierObject(0), objects(objects), key(value ? unit_lifetime::GetComponentID(*value) : Component{-1, 1, UINT32_MAX}),
      subtype(value ? subtype : 0), hash(value ? hash : 0) {}

// Linux XP2 RVA 0x23f0d00
Object UnitObject::GetPrimaryObject() { return objects.MakeObject(GetUnit()); }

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
    return pool.Share(std::make_shared<UnitObject>(*this, value, subtype, hash));
}

// Linux XP2 RVA 0x23e9e40
DistrictObject::DistrictObject(Objects& objects, const District* value, Id subtype, Hash hash)
    : ModifierObject(0), objects(objects), key(value ? value->GetComponentID(objects.plots) : Component{-1, 3, UINT32_MAX}),
      subtype(value ? subtype : 0), hash(value ? hash : 0) {}

// Linux XP2 RVA 0x23e9fc0
Object DistrictObject::GetPrimaryObject() { return objects.MakeObject(GetDistrict()); }

// Linux XP2 RVA 0x23990a0
Object Objects::MakeObject(const District* value) {
    return MakeObject(value, 0, 0);
}

// Linux XP2 RVA 0x23ddb70
Object Objects::MakeObject(const District* value, Id subtype, Hash hash) {
    return pool.Share(std::make_shared<DistrictObject>(*this, value, subtype, hash));
}

// Linux XP2 RVA 0x23ed5b0
ObjectTypeId PlayerObject::GetTypeId() const {
    return guid(0x423a26ae6b60bc36ULL, 0x4d0d7b8c8a2240bcULL);
}

// Linux XP2 RVA 0x23ed840
bool PlayerObject::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const PlayerObject*>(&other);
    return rhs && player == rhs->player && subtype == rhs->subtype && hash == rhs->hash;
}

// Linux XP2 RVA 0x23e8ec0
ObjectTypeId CityObject::GetTypeId() const {
    return guid(0x4d5f3ad18f769784ULL, 0x601797ef21c756a5ULL);
}

// Linux XP2 RVA 0x23e93e0
bool CityObject::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const CityObject*>(&other);
    return rhs && key == rhs->key && subtype == rhs->subtype && hash == rhs->hash;
}

// Linux XP2 RVA 0x23e9fa0
ObjectTypeId DistrictObject::GetTypeId() const {
    return guid(0x44146d4f8e47cb11ULL, 0xc2d31d316f46c2abULL);
}

// Linux XP2 RVA 0x23ea530
bool DistrictObject::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const DistrictObject*>(&other);
    return rhs && key == rhs->key && subtype == rhs->subtype && hash == rhs->hash;
}

// Linux XP2 RVA 0x23f0ce0
ObjectTypeId UnitObject::GetTypeId() const {
    return guid(0x4735e437a06020a3ULL, 0x67ad3324b6431193ULL);
}

// Linux XP2 RVA 0x23f1230
bool UnitObject::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const UnitObject*>(&other);
    return rhs && key == rhs->key && subtype == rhs->subtype && hash == rhs->hash;
}

// Linux XP2 RVA 0x23e86d0
ObjectTypeId BeliefObject::GetTypeId() const {
    return guid(0x4345c3b50983574eULL, 0x97665b84749f5abfULL);
}

// Linux XP2 RVA 0x23e8b00
bool BeliefObject::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const BeliefObject*>(&other);
    return rhs && belief == rhs->belief && player == rhs->player && religion == rhs->religion;
}

// Linux XP2 RVA 0x23ec9a0
ObjectTypeId ImprovementObject::GetTypeId() const {
    return guid(0x451ad7781fac5e3aULL, 0x190e6e0cea11a2a7ULL);
}

// Linux XP2 RVA 0x23ece90
bool ImprovementObject::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const ImprovementObject*>(&other);
    return rhs && reference == rhs->reference;
}

// Linux XP2 RVA 0x23ef820
ObjectTypeId TeamObject::GetTypeId() const {
    return guid(0x41931abcce553169ULL, 0xea8d5479e1001297ULL);
}

// Linux XP2 RVA 0x23efa90
bool TeamObject::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const TeamObject*>(&other);
    return rhs && team == rhs->team;
}

// Linux XP2 RVA 0x23eda70
const Player* PlayerObject::GetPlayer() const {
    return valid_player(*GetGame(), player);
}

// Linux XP2 RVA 0x23edaa0
Id PlayerObject::GetPlayerId() const { return player; }

// Linux XP2 RVA 0x23f0d20
const Unit* UnitObject::GetUnit() const {
    if (!key.IsValid() || !GetPlayer()) return nullptr;
    auto& players = objects.world.grants.players;
    const auto it = players.find(key.owner);
    return it == players.end() ? nullptr : it->second.FindByID(key.id);
}

// Linux XP2 RVA 0x23f13d0
Id UnitObject::GetPlayerId() const { return key.GetOwner(); }

// Linux XP2 RVA 0x23e8f00
City* CityObject::GetCity() const {
    if (!GetPlayer()) return nullptr;
    return objects.FindCity(key);
}

// Linux XP2 RVA 0x23e9fe0
const District* DistrictObject::GetDistrict() const {
    if (!GetPlayer()) return nullptr;
    return objects.district ? objects.district(key) : nullptr;
}

// Linux XP2 RVA 0x23ea6f0
City* DistrictObject::GetCity() const {
    const auto* row = GetDistrict();
    return row ? objects.FindCity({key.owner, 2, row->GetCityID()}) : nullptr;
}

// Linux XP2 RVA 0x23f1310
Component UnitObject::GetUnitComponentId() const { return key; }

// Linux XP2 RVA 0x23e9530
Component CityObject::GetCityComponentId() const { return key; }

// Linux XP2 RVA 0x23ecf70
Component ImprovementObject::GetCityComponentId() const { return reference.city; }

// Linux XP2 RVA 0x23ea720
Component DistrictObject::GetCityComponentId() const {
    const auto* city = GetCity();
    return city ? city->GetComponentID() : Component{-1, 2, UINT32_MAX};
}

// Linux XP2 RVA 0x23efc40
bool TeamObject::IsTemporary() const { return false; }

// Linux XP2 RVA 0x23efda0
Id TeamObject::GetTeam() const { return team; }

// Linux XP2 RVA 0x23dde80
Object Objects::MakeObject(Id belief, Id player, Id religion) {
    return pool.Share(std::make_shared<BeliefObject>(*this, BeliefReference{belief, {player, religion}}));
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

// Linux XP2 RVA 0x23ddf40
ImprovementReference::ImprovementReference(const found_city::World& game, Component key, const Map::Plot* location, Id type)
    : city(key), plot(location ? location->index : -1), type(type),
      owner(location ? game.plots.at(plot).GetImprovementOwner() : key.GetOwner()) {}

// Linux XP2 RVA 0x23ed690
ObjectInterface* PlayerObject::QueryInterface(const ObjectTypeId& type, bool report) {
    if (type == IPlayerInterface::GetInterfaceTypeId()) return static_cast<PlayerInterface*>(this);
    if (type == ITeamInterface::GetInterfaceTypeId()) return static_cast<TeamInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId()) return static_cast<GameInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23edb30
Game* PlayerObject::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23edb50
const Game* PlayerObject::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23edac0
Id PlayerObject::GetTeam() const {
    const auto* value = GetPlayer();
    return value ? GetGame()->GetTeam(value->GetID()) : -1;
}

// Linux XP2 RVA 0x23edaf0
const std::vector<Id>* PlayerObject::GetTeamPlayers() const {
    const auto id = GetTeam();
    return id == -1 ? nullptr : GetGame()->GetTeamPlayers(id);
}

// Linux XP2 RVA 0x23eda40
Player* PlayerObject::EditPlayer() { return EditGame()->EditValidPlayer(GetPlayerId()); }

// Linux XP2 RVA 0x23e9490
City* CityObject::EditCity() { return GetPlayer() ? objects.FindCity(key) : nullptr; }

// Linux XP2 RVA 0x23e9720
Game* CityObject::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23e9740
const Game* CityObject::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23e96b0
Id CityObject::GetTeam() const {
    const auto* value = GetPlayer();
    return value ? GetGame()->GetTeam(value->GetID()) : -1;
}

// Linux XP2 RVA 0x23e96e0
const std::vector<Id>* CityObject::GetTeamPlayers() const {
    const auto id = GetTeam();
    return id == -1 ? nullptr : GetGame()->GetTeamPlayers(id);
}

// Linux XP2 RVA 0x23e9570
Player* CityObject::EditPlayer() { return EditGame()->EditValidPlayer(GetPlayerId()); }

// Linux XP2 RVA 0x23e94e0
const Player* CityObject::GetPlayer() const { return valid_player(*GetGame(), GetPlayerId()); }

// Linux XP2 RVA 0x23e95c0
Id CityObject::GetPlayerId() const { return key.GetOwner(); }

// Linux XP2 RVA 0x23e95e0
const Map::Plot* CityObject::GetPlot() const {
    const auto* value = GetCity();
    return value ? value->GetPlot(objects.plots.map) : nullptr;
}

// Linux XP2 RVA 0x23e9610
Id CityObject::GetPlotIndex() const {
    const auto* p = GetPlot();
    return p ? p->GetIndex(objects.plots.map) : -1;
}

// Linux XP2 RVA 0x23e9640
PlotCoord CityObject::GetPlotLocation() const {
    const auto* p = GetPlot();
    return p ? p->GetLocation() : PlotCoord::Default();
}

// Linux XP2 RVA 0x23ea0d0
ObjectInterface* DistrictObject::QueryInterface(const ObjectTypeId& type, bool report) {
    if (type == ICityInterface::GetInterfaceTypeId()) return static_cast<CityInterface*>(this);
    if (type == IDistrictInterface::GetInterfaceTypeId()) return static_cast<DistrictInterface*>(this);
    if (type == IPlayerInterface::GetInterfaceTypeId()) return static_cast<PlayerInterface*>(this);
    if (type == IPlotInterface::GetInterfaceTypeId()) return static_cast<PlotInterface*>(this);
    if (type == ITeamInterface::GetInterfaceTypeId()) return static_cast<TeamInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId()) return static_cast<GameInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x23ea5e0
District* DistrictObject::EditDistrict() {
    return GetPlayer() && objects.district ? objects.district(key) : nullptr;
}

// Linux XP2 RVA 0x23ea6c0
City* DistrictObject::EditCity() {
    const auto* row = EditDistrict();
    return row ? objects.FindCity({key.owner, 2, row->GetCityID()}) : nullptr;
}

// Linux XP2 RVA 0x23ea940
Game* DistrictObject::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23ea960
const Game* DistrictObject::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23ea8d0
Id DistrictObject::GetTeam() const {
    const auto* value = GetPlayer();
    return value ? GetGame()->GetTeam(value->GetID()) : -1;
}

// Linux XP2 RVA 0x23ea900
const std::vector<Id>* DistrictObject::GetTeamPlayers() const {
    const auto id = GetTeam();
    return id == -1 ? nullptr : GetGame()->GetTeamPlayers(id);
}

// Linux XP2 RVA 0x23ea790
Player* DistrictObject::EditPlayer() { return EditGame()->EditValidPlayer(GetPlayerId()); }

// Linux XP2 RVA 0x23ea630
const Player* DistrictObject::GetPlayer() const { return valid_player(*GetGame(), GetPlayerId()); }

// Linux XP2 RVA 0x23ea7e0
Id DistrictObject::GetPlayerId() const { return key.GetOwner(); }

// Linux XP2 RVA 0x23ea800
const Map::Plot* DistrictObject::GetPlot() const {
    const auto* value = GetDistrict();
    return value ? value->GetPlot(objects.plots.map) : nullptr;
}

// Linux XP2 RVA 0x23ea830
Id DistrictObject::GetPlotIndex() const {
    const auto* p = GetPlot();
    return p ? p->GetIndex(objects.plots.map) : -1;
}

// Linux XP2 RVA 0x23ea860
PlotCoord DistrictObject::GetPlotLocation() const {
    const auto* p = GetPlot();
    return p ? p->GetLocation() : PlotCoord::Default();
}

// Linux XP2 RVA 0x23f1530
Game* UnitObject::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23f1550
const Game* UnitObject::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23f14c0
Id UnitObject::GetTeam() const {
    const auto* value = GetPlayer();
    return value ? GetGame()->GetTeam(value->GetID()) : -1;
}

// Linux XP2 RVA 0x23f14f0
const std::vector<Id>* UnitObject::GetTeamPlayers() const {
    const auto id = GetTeam();
    return id == -1 ? nullptr : GetGame()->GetTeamPlayers(id);
}

// Linux XP2 RVA 0x23f1350
Player* UnitObject::EditPlayer() { return EditGame()->EditValidPlayer(GetPlayerId()); }

// Linux XP2 RVA 0x23f1390
const Player* UnitObject::GetPlayer() const { return valid_player(*GetGame(), GetPlayerId()); }

// Linux XP2 RVA 0x23f13f0
const Map::Plot* UnitObject::GetPlot() const {
    const auto* value = GetUnit();
    return value ? value->GetPlot(objects.plots.map) : nullptr;
}

// Linux XP2 RVA 0x23f1420
Id UnitObject::GetPlotIndex() const {
    const auto* p = GetPlot();
    return p ? p->GetIndex(objects.plots.map) : -1;
}

// Linux XP2 RVA 0x23f1450
PlotCoord UnitObject::GetPlotLocation() const {
    const auto* p = GetPlot();
    return p ? p->GetLocation() : PlotCoord::Default();
}

// Linux XP2 RVA 0x23f12e0
Unit* UnitObject::EditUnit() {
    if (!key.IsValid() || !EditPlayer()) return nullptr;
    auto& players = objects.world.grants.players;
    const auto it = players.find(key.owner);
    return it == players.end() ? nullptr : it->second.FindByID(key.id);
}

// Linux XP2 RVA 0x23e8620
BeliefObject::BeliefObject(Objects& objects, BeliefReference value)
    : ModifierObject(0), belief(value.first), player(value.second.first), religion(value.second.second),
      objects(objects) {}

// Linux XP2 RVA 0x23e8b80
BeliefReference BeliefObject::GetBelief() const { return {belief, {player, religion}}; }

// Linux XP2 RVA 0x23e8ba0
ReligionReference BeliefObject::GetReligion() const { return {player, religion}; }

// Linux XP2 RVA 0x23e8bc0
Game* BeliefObject::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23e8be0
const Game* BeliefObject::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23ec890
ImprovementObject::ImprovementObject(Objects& objects, const ImprovementReference& reference)
    : ModifierObject(0), reference(reference), objects(objects) {}

// Linux XP2 RVA 0x23ecf20
City* ImprovementObject::EditCity() {
    auto key = GetCityComponentId();
    const auto* value = GetPlayer();
    if (!value) return nullptr;
    key.SetOwner(value->GetID());
    return objects.FindCity(key);
}

// Linux XP2 RVA 0x23ecc10
City* ImprovementObject::GetCity() const {
    auto key = GetCityComponentId();
    const auto* value = GetPlayer();
    if (!value) return nullptr;
    key.SetOwner(value->GetID());
    return objects.FindCity(key);
}

// Linux XP2 RVA 0x23ed1b0
Game* ImprovementObject::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23ed1d0
const Game* ImprovementObject::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23ed0d0
Player* ImprovementObject::EditPlayer() { return EditGame()->EditValidPlayer(GetPlayerId()); }

// Linux XP2 RVA 0x23ecf90
const Player* ImprovementObject::GetPlayer() const { return valid_player(*GetGame(), GetPlayerId()); }

// Linux XP2 RVA 0x23ed100
Id ImprovementObject::GetPlayerId() const { return reference.owner; }

// Linux XP2 RVA 0x23ed140
Id ImprovementObject::GetTeam() const {
    const auto* value = GetPlayer();
    return value ? GetGame()->GetTeam(value->GetID()) : -1;
}

// Linux XP2 RVA 0x23ed170
const std::vector<Id>* ImprovementObject::GetTeamPlayers() const {
    const auto id = GetTeam();
    return id == -1 ? nullptr : GetGame()->GetTeamPlayers(id);
}

// Linux XP2 RVA 0x23ed000
const Map::Plot* ImprovementObject::GetPlot() const {
    return reference.plot == -1 ? nullptr : objects.plots.map.GetPlot(reference.plot);
}

// Linux XP2 RVA 0x23ed040
Id ImprovementObject::GetPlotIndex() const { return reference.plot; }

// Linux XP2 RVA 0x23ed060
PlotCoord ImprovementObject::GetPlotLocation() const {
    const auto* p = GetPlot();
    return p ? p->GetLocation() : PlotCoord::Default();
}

// Linux XP2 RVA 0x23ef780
TeamObject::TeamObject(Objects& objects, Id team)
    : ModifierObject(0), team(team), objects(objects) {}

// Linux XP2 RVA 0x23efd60
Game* TeamObject::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23efd80
const Game* TeamObject::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23efc50
Player* TeamObject::EditPlayer() { return EditGame()->EditValidPlayer(GetPlayerId()); }

// Linux XP2 RVA 0x23efc90
const Player* TeamObject::GetPlayer() const { return valid_player(*GetGame(), GetPlayerId()); }

// Linux XP2 RVA 0x23efcd0
Id TeamObject::GetPlayerId() const {
    const auto& game = *GetGame();
    // The simulator stores IDs in the historical roster, including inactive players.
    for (const auto id : game.GetWasEverAlive()) {
        if (game.GetTeam(id) == team) return id;
    }
    return -1;
}

// Linux XP2 RVA 0x23efdc0
const std::vector<Id>* TeamObject::GetTeamPlayers() const {
    const auto id = GetTeam();
    return id == -1 ? nullptr : GetGame()->GetTeamPlayers(id);
}

} // namespace c6::modifiers::events

namespace c6::requirements {
using modifiers::events::ImprovementReference;

void ImprovementConditions::Register(modifiers::RequirementSystem& system, std::uint32_t type) {
    system.leaf_types[type].create = [this] {
        auto leaf = std::make_shared<PlayerHasImprovement>();
        leaf->Bind(*this);
        return leaf;
    };
}

void PlayerHasImprovement::Disconnect() {
    for (auto* handle : {&m_ImprovementConstructedEventHandle, &m_ImprovementDestroyedEventHandle,
                         &m_ImprovementPillagedEventHandle, &m_ImprovementRepairedEventHandle})
        if (auto stop = std::exchange(*handle, {})) stop();
}

// Linux XP2 RVA 0x2383420
PlayerHasImprovement::~PlayerHasImprovement() { Disconnect(); }

// Linux XP2 RVA 0x23831a0
bool PlayerHasImprovement::OnInitialize(const Parameters& params) {
    if (!data_) throw std::logic_error("unbound improvement requirement");
    modifiers::ArgumentProcessor args(params, data_->resolve);
    m_eImprovementType = args.GetImprovementIndex("ImprovementType", data_->types, -1);
    auto& signals = data_->build.game.grants.game.GetSignals();
    Disconnect();
    m_ImprovementConstructedEventHandle = signals.improvement_constructed.Subscribe(
        // Linux XP2 RVA 0x2402fd0
        [this](const Map::Plot* plot, const builder::Parameters& built) {
            OnImprovementConstructedOrDestroyed(ImprovementReference::Create(
                data_->build.game, plot, builder::Parameters(built.type)));
        });
    m_ImprovementDestroyedEventHandle = signals.improvement_destroyed.Subscribe(
        // Linux XP2 RVA 0x24030f0
        [this](const Map::Plot* plot, std::int32_t previous_owner, std::int32_t, bool) {
            // XP2 passes the previous player in edx as the type, ignoring ecx.
            OnImprovementConstructedOrDestroyed(ImprovementReference::Create(
                data_->build.game, plot, builder::Parameters(previous_owner)));
        });
    // Linux XP2 RVA 0x2403210
    auto changed = [this](const Map::Plot* plot, std::int32_t type) {
        OnImprovementConstructedOrDestroyed(ImprovementReference::Create(
            data_->build.game, plot, builder::Parameters(type)));
    };
    m_ImprovementPillagedEventHandle = signals.improvement_pillaged.Subscribe(changed);
    m_ImprovementRepairedEventHandle = signals.improvement_repaired.Subscribe(changed);
    return true;
}

// Linux XP2 RVA 0x2383510
State PlayerHasImprovement::Test() {
    const auto context = data_->resolve(GetContext());
    const auto* interface = dynamic_cast<const modifiers::events::PlayerInterface*>(context.get());
    const auto* player = interface ? interface->GetPlayer() : nullptr;
    return player && data_->build.GetNumImprovementsOfType(player->GetID(), m_eImprovementType) > 0
        ? Met : NotMet;
}

// Linux XP2 RVA 0x2383560
void PlayerHasImprovement::OnImprovementConstructedOrDestroyed(const ImprovementReference& improvement) {
    if (improvement.type == m_eImprovementType) SetState(true);
}

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::ImprovementReference
// XP2 pending 0x242fe30
c6::modifiers::events::ImprovementReference::ImprovementReference(const GameEffects::ImprovementReference &) {
    throw "TODO: reconstruct 0x242fe30";
}
// XP2 pending 0x23de010
c6::modifiers::events::ImprovementReference::ImprovementReference(const GameCore::Player::CityID owner, const GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementTypes improvement, const GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x23de010";
}
// XP2 pending 0x23de0a0
bool c6::modifiers::events::ImprovementReference::operator<(const GameEffects::ImprovementReference & other) const {
    throw "TODO: reconstruct 0x23de0a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Objects::Belief
// XP2 pending 0x23e86b0
c6::modifiers::events::BeliefObject::~BeliefObject() {
    throw "TODO: reconstruct 0x23e86b0";
}
// XP2 pending 0x23e88a0
std::__1::string c6::modifiers::events::BeliefObject::ToString() const {
    throw "TODO: reconstruct 0x23e88a0";
}
// XP2 pending 0x23e86f0
std::__1::string c6::modifiers::events::BeliefObject::GetTypeName() const {
    throw "TODO: reconstruct 0x23e86f0";
}
// XP2 pending 0x23e8730
std::__1::string c6::modifiers::events::BeliefObject::GetName() const {
    throw "TODO: reconstruct 0x23e8730";
}
// XP2 pending 0x23e8a40
bool c6::modifiers::events::BeliefObject::operator<(const GameEffects::IModifierObject & rhs) const {
    throw "TODO: reconstruct 0x23e8a40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Objects::City
// XP2 pending 0x23e8ea0
c6::modifiers::events::CityObject::~CityObject() {
    throw "TODO: reconstruct 0x23e8ea0";
}
// XP2 pending 0x23e9140
std::__1::string c6::modifiers::events::CityObject::ToString() const {
    throw "TODO: reconstruct 0x23e9140";
}
// XP2 pending 0x23e8f50
std::__1::string c6::modifiers::events::CityObject::GetTypeName() const {
    throw "TODO: reconstruct 0x23e8f50";
}
// XP2 pending 0x23e8f90
std::__1::string c6::modifiers::events::CityObject::GetName() const {
    throw "TODO: reconstruct 0x23e8f90";
}
// XP2 pending 0x23e9310
bool c6::modifiers::events::CityObject::operator<(const GameEffects::IModifierObject & rhs) const {
    throw "TODO: reconstruct 0x23e9310";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Objects::District
// XP2 pending 0x23e9f80
c6::modifiers::events::DistrictObject::~DistrictObject() {
    throw "TODO: reconstruct 0x23e9f80";
}
// XP2 pending 0x23ea250
std::__1::string c6::modifiers::events::DistrictObject::ToString() const {
    throw "TODO: reconstruct 0x23ea250";
}
// XP2 pending 0x23ea030
std::__1::string c6::modifiers::events::DistrictObject::GetTypeName() const {
    throw "TODO: reconstruct 0x23ea030";
}
// XP2 pending 0x23ea070
std::__1::string c6::modifiers::events::DistrictObject::GetName() const {
    throw "TODO: reconstruct 0x23ea070";
}
// XP2 pending 0x23ea460
bool c6::modifiers::events::DistrictObject::operator<(const GameEffects::IModifierObject & rhs) const {
    throw "TODO: reconstruct 0x23ea460";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Objects::Improvement
// XP2 pending 0x23ec980
c6::modifiers::events::ImprovementObject::~ImprovementObject() {
    throw "TODO: reconstruct 0x23ec980";
}
// XP2 pending 0x23ecc60
std::__1::string c6::modifiers::events::ImprovementObject::ToString() const {
    throw "TODO: reconstruct 0x23ecc60";
}
// XP2 pending 0x23ec9c0
std::__1::string c6::modifiers::events::ImprovementObject::GetTypeName() const {
    throw "TODO: reconstruct 0x23ec9c0";
}
// XP2 pending 0x23eca00
std::__1::string c6::modifiers::events::ImprovementObject::GetName() const {
    throw "TODO: reconstruct 0x23eca00";
}
// XP2 pending 0x23ece00
bool c6::modifiers::events::ImprovementObject::operator<(const GameEffects::IModifierObject & rhs) const {
    throw "TODO: reconstruct 0x23ece00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Objects::Player
// XP2 pending 0x23ed590
c6::modifiers::events::PlayerObject::~PlayerObject() {
    throw "TODO: reconstruct 0x23ed590";
}
// XP2 pending 0x23ed8c0
std::__1::string c6::modifiers::events::PlayerObject::ToString() const {
    throw "TODO: reconstruct 0x23ed8c0";
}
// XP2 pending 0x23ed5f0
std::__1::string c6::modifiers::events::PlayerObject::GetTypeName() const {
    throw "TODO: reconstruct 0x23ed5f0";
}
// XP2 pending 0x23ed630
std::__1::string c6::modifiers::events::PlayerObject::GetName() const {
    throw "TODO: reconstruct 0x23ed630";
}
// XP2 pending 0x23ed780
bool c6::modifiers::events::PlayerObject::operator<(const GameEffects::IModifierObject & rhs) const {
    throw "TODO: reconstruct 0x23ed780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Objects::Team
// XP2 pending 0x23ef800
c6::modifiers::events::TeamObject::~TeamObject() {
    throw "TODO: reconstruct 0x23ef800";
}
// XP2 pending 0x23efaf0
std::__1::string c6::modifiers::events::TeamObject::ToString() const {
    throw "TODO: reconstruct 0x23efaf0";
}
// XP2 pending 0x23ef840
std::__1::string c6::modifiers::events::TeamObject::GetTypeName() const {
    throw "TODO: reconstruct 0x23ef840";
}
// XP2 pending 0x23ef880
std::__1::string c6::modifiers::events::TeamObject::GetName() const {
    throw "TODO: reconstruct 0x23ef880";
}
// XP2 pending 0x23efa00
bool c6::modifiers::events::TeamObject::operator<(const GameEffects::IModifierObject & rhs) const {
    throw "TODO: reconstruct 0x23efa00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Objects::Unit
// XP2 pending 0x23f0cc0
c6::modifiers::events::UnitObject::~UnitObject() {
    throw "TODO: reconstruct 0x23f0cc0";
}
// XP2 pending 0x23f0f20
std::__1::string c6::modifiers::events::UnitObject::ToString() const {
    throw "TODO: reconstruct 0x23f0f20";
}
// XP2 pending 0x23f0d30
std::__1::string c6::modifiers::events::UnitObject::GetTypeName() const {
    throw "TODO: reconstruct 0x23f0d30";
}
// XP2 pending 0x23f0d70
std::__1::string c6::modifiers::events::UnitObject::GetName() const {
    throw "TODO: reconstruct 0x23f0d70";
}
// XP2 pending 0x23f1160
bool c6::modifiers::events::UnitObject::operator<(const GameEffects::IModifierObject & rhs) const {
    throw "TODO: reconstruct 0x23f1160";
}
#endif // XP2 scaffold
