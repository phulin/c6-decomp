#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/Serialization/Functions.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/ObjectStream.hpp"
#include "Serialization/PlayerID.hpp"
#include "Serialization/Stream.hpp"

namespace GameEffects::Serialization {
namespace {
namespace wire = Simulation::MessageStream;
namespace events = Simulation::Modifiers::Events;
struct Fields {
    int owner;
    unsigned id;
    int subtype, value;
};

Fields readFields(::Serialization::IStream& in, unsigned expected) {
    unsigned version;
    wire::Read(in.bytes, version);
    if (version != expected) throw std::runtime_error("unexpected effect component version");
    Fields row;
    Simulation::Initialization::ReadPlayerID(in.bytes, row.owner);
    wire::Read(in.bytes, row.id);
    wire::Read(in.bytes, row.subtype);
    wire::Read(in.bytes, row.value);
    return row;
}

void writeFields(::Serialization::OStream& out, unsigned version,
                 GameCore::Player::ComponentID key, int subtype, int value) {
    wire::Write(out.bytes, version);
    Simulation::Initialization::WritePlayerID(out.bytes, int(key.GetOwner()));
    wire::Write(out.bytes, key.GetID());
    wire::Write(out.bytes, subtype);
    wire::Write(out.bytes, value);
}

GameCore::Player::Governors& governors(const events::ObjectStream& codec, int owner) {
    auto* manager = codec.governors ? codec.governors(owner) : nullptr;
    if (!manager) throw std::logic_error("missing governor manager");
    return *manager;
}
}

// Linux XP2 RVA 0x23e9760
bool Load(::Serialization::IStream& in, ModifierObjectReference& object, CityObject_t) {
    const auto row = readFields(in, 2);
    if (!in.objects) throw std::logic_error("missing object stream");
    auto& objects = in.objects->objects;
    auto* city = objects.FindPlayer(row.owner) ? objects.FindCity(
        {GameCore::PlayerTypes(row.owner), row.id, GameCore::Player::ComponentID::CITY}) : nullptr;
    if (!city) {
        object.reset();
        return false;
    }
    if (row.subtype == 1) {
        auto& manager = governors(*in.objects, row.owner);
        const auto* governor = manager.GetAssignedGovernor(Simulation::Governors::CityID{row.owner, row.id});
        object = events::MakeObject(objects, manager, governor, 0, 0);
    } else object = objects.MakeObject(city, row.subtype, row.value);
    return true;
}

// Linux XP2 RVA 0x23e98d0
bool Save(::Serialization::OStream& out, const ModifierObjectReference& object, CityObject_t) {
    const auto city = std::static_pointer_cast<Objects::City>(object);
    if (!city) return false;
    writeFields(out, 2, city->GetCityComponentId(), city->GetCitySubType(), city->GetCitySubValue());
    return true;
}

// Linux XP2 RVA 0x23ec660
bool Load(::Serialization::IStream& in, ModifierObjectReference& object, GovernorObject_t) {
    const auto row = readFields(in, 1);
    if (!in.objects) throw std::logic_error("missing object stream");
    auto& objects = in.objects->objects;
    if (objects.FindPlayer(row.owner)) {
        auto& manager = governors(*in.objects, row.owner);
        if (auto* governor = manager.GetGovernorByID(row.id)) {
            object = events::MakeObject(objects, manager, governor, row.subtype, row.value);
            return true;
        }
    }
    object.reset();
    return false;
}

// Linux XP2 RVA 0x23ec7a0
bool Save(::Serialization::OStream& out, const ModifierObjectReference& object, GovernorObject_t) {
    const auto governor = std::static_pointer_cast<Objects::Governor>(object);
    if (!governor) return false;
    writeFields(out, 1, governor->GetGovernorComponentId(), governor->GetGovernorSubType(), governor->GetGovernorSubValue());
    return true;
}
} // namespace GameEffects::Serialization
