#include "Serialization/RequirementStream.hpp"
#include "Serialization/Stream.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "Serialization/ObjectStream.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/StringStream.hpp"

#include <stdexcept>
#include <utility>

namespace Serialization {
namespace {

bool TemporaryObject(const GameEffects::IRequirement::Object& object) {
    const auto* live = dynamic_cast<const GameEffects::Objects::ModifierObject*>(object.get());
    return live && live->temporary;
}

bool SaveRequirement(const GameEffects::IRequirement& leaf) {
    if (leaf.IsEphemeral()) return false;
    const auto& definition = leaf.GetDefinition();
    if (!definition || definition->GetId().empty()) return false;
    const auto& subject = leaf.GetSubject();
    const auto& context = leaf.GetContext();
    return subject && !TemporaryObject(subject) && !TemporaryObject(context);
}

} // namespace

// Linux XP2 RVA 0x23f54c0
OStream& operator<<(OStream& out, const GameEffects::RequirementSystem& system) {
    using Simulation::MessageStream::Write;
    Write(out.bytes, std::uint8_t{3});
    const auto leaves = system.GetAllRequirements();
    std::uint32_t count = 0;
    for (const auto& leaf : leaves)
        if (SaveRequirement(*leaf)) ++count;
    Write(out.bytes, count);
    for (const auto& leaf : leaves) {
        if (!SaveRequirement(*leaf)) continue;
        Simulation::MessageStream::WriteString(out.bytes, leaf->GetDefinition()->GetId());
        const auto& context = leaf->GetContext();
        Write(out.bytes, context ? context->GetInstanceId() : 0);
        Write(out.bytes, leaf->GetSubject()->GetInstanceId());
        Write(out.bytes, static_cast<std::uint8_t>(leaf->GetState()));
    }
    return out;
}

// Linux XP2 RVA 0x23f7d20
IStream& operator>>(IStream& in, GameEffects::RequirementSystem& system) {
    using Simulation::MessageStream::Read;
    std::uint8_t version;
    Read(in.bytes, version);
    if (version != 3) throw std::runtime_error("unsupported XP2 RequirementSystem version");
    std::uint32_t count;
    Read(in.bytes, count);
    system.ReserveTemporaryRequirements(count);
    while (count--) {
        std::string name;
        Simulation::MessageStream::ReadString(in.bytes, name);
        int context_id, subject_id;
        Read(in.bytes, context_id);
        Read(in.bytes, subject_id);
        if (!in.objects) throw std::logic_error("requirement load needs a GameEffects object pool");
        auto& pool = in.objects->objects.pool;
        auto context = pool.FindObject(context_id);
        auto subject = pool.FindObject(subject_id);
        std::uint8_t state;
        Read(in.bytes, state);
        if (!subject) continue;
        auto leaf = system.GetRequirement(context, subject, name);
        if (!leaf || leaf->IsEphemeral()) continue;
        leaf->ForceState(static_cast<GameEffects::RequirementState>(state));
        system.AddTemporaryRequirement(std::move(leaf));
    }
    return in;
}

} // namespace Serialization
