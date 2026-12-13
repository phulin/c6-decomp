#include "c6/effect_owners.hpp"

#include <bit>

namespace c6::modifiers::events {
namespace {
ObjectTypeId guid(std::uint64_t low, std::uint64_t high) {
    return std::bit_cast<ObjectTypeId>(std::array{low, high});
}
} // namespace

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

const City* Objects::FindCity(Component key) const {
    const auto player = world.players.find(key.owner);
    if (player == world.players.end()) return nullptr;
    const auto& cities = player->second.cities;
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
    return player < 0 || player > initialization::Initializer::scratch_id ? nullptr : objects.world.grants.game.GetPlayer(player);
}

// Linux XP2 RVA 0x23edaa0
Id PlayerObject::GetPlayerId() const { return player; }

// Linux XP2 RVA 0x23f0d20
const Unit* UnitObject::GetUnit() const {
    auto& players = objects.world.grants.players;
    const auto it = players.find(key.owner);
    return it == players.end() ? nullptr : it->second.FindByID(key.id);
}

// Linux XP2 RVA 0x23f13d0
Id UnitObject::GetPlayerId() const { return key.GetOwner(); }

// Linux XP2 RVA 0x23e8f00
const City* CityObject::GetCity() const {
    if (key.owner < 0 || !objects.world.grants.game.GetPlayer(key.owner)) return nullptr;
    return objects.FindCity(key);
}

// Linux XP2 RVA 0x23e9fe0
const District* DistrictObject::GetDistrict() const {
    if (key.owner < 0 || !objects.world.grants.game.GetPlayer(key.owner)) return nullptr;
    return objects.district(key);
}

// Linux XP2 RVA 0x23ea6f0
const City* DistrictObject::GetCity() const {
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
    return pool.Share(std::make_shared<BeliefObject>(belief, player, religion));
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

} // namespace c6::modifiers::events
