#include "Serialization/ModifierStream.hpp"

#include "GameEffects/Instance.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/StringStream.hpp"

#include <algorithm>
#include <stdexcept>
#include <unordered_set>

namespace Serialization {
using Simulation::MessageStream::Read;
using Simulation::MessageStream::ReadString;
using Simulation::MessageStream::Write;
using Simulation::MessageStream::WriteString;

// Linux XP2 RVA 0x23f8720
OStream& operator<<(OStream& out, const GameEffects::ArgumentDefinition& arg) {
    WriteString(out.bytes, "a");
    WriteString(out.bytes, arg.name);
    WriteString(out.bytes, arg.value);
    WriteString(out.bytes, arg.type);
    WriteString(out.bytes, arg.extra);
    WriteString(out.bytes, arg.second_extra);
    return out;
}

// Linux XP2 RVA 0x23f87e0
IStream& operator>>(IStream& in, GameEffects::ArgumentDefinition& arg) {
    std::string marker;
    ReadString(in.bytes, marker);
    if (marker != "a") throw std::runtime_error("unsupported XP2 modifier argument version");
    ReadString(in.bytes, arg.name);
    ReadString(in.bytes, arg.value);
    ReadString(in.bytes, arg.type);
    ReadString(in.bytes, arg.extra);
    ReadString(in.bytes, arg.second_extra);
    return in;
}

// Linux XP2 RVA 0x23f7fe0
OStream& operator<<(OStream& out, const GameEffects::ModifierDefinitionReference& definition) {
    const auto id = definition->GetId();
    const auto type = definition->GetTypeId();
    const bool permanent = definition->IsPermanent();
    const bool run_once = definition->IsRunOnce();
    const bool new_only = definition->IsNewOnly();
    const bool repeatable = definition->IsRepeatable();
    const auto owner = definition->GetOwnerRequirementSetId();
    const auto subject = definition->GetSubjectRequirementSetId();
    const auto arguments = definition->GetArguments();
    const auto owner_limit = definition->GetOwnerStackLimit();
    const auto subject_limit = definition->GetSubjectStackLimit();

    Write(out.bytes, std::uint8_t{3});
    WriteString(out.bytes, id);
    Write(out.bytes, type);
    Write(out.bytes, permanent);
    Write(out.bytes, run_once);
    WriteString(out.bytes, owner);
    WriteString(out.bytes, subject);
    Write(out.bytes, static_cast<std::uint32_t>(arguments.size()));
    for (const auto& arg : arguments) out << arg;
    Write(out.bytes, new_only);
    Write(out.bytes, owner_limit);
    Write(out.bytes, subject_limit);
    Write(out.bytes, repeatable);
    return out;
}

// Linux XP2 RVA 0x23f81d0
IStream& operator>>(IStream& in, GameEffects::ModifierDefinitionReference& definition) {
    std::uint8_t version;
    Read(in.bytes, version);
    if (version != 3) throw std::runtime_error("unsupported XP2 modifier definition version");
    GameEffects::ModifierId id;
    GameEffects::ModifierTypeId type;
    GameEffects::RequirementSetId owner, subject;
    bool permanent, run_once, new_only, repeatable;
    std::uint16_t owner_limit, subject_limit;
    ReadString(in.bytes, id);
    Read(in.bytes, type);
    Read(in.bytes, permanent);
    Read(in.bytes, run_once);
    ReadString(in.bytes, owner);
    ReadString(in.bytes, subject);
    std::uint32_t count;
    Read(in.bytes, count);
    GameEffects::ArgumentList arguments;
    while (count--) in >> arguments.emplace_back();
    Read(in.bytes, new_only);
    Read(in.bytes, owner_limit);
    Read(in.bytes, subject_limit);
    Read(in.bytes, repeatable);
    GameEffects::ModifierFlags flags;
    flags.permanent = permanent;
    flags.run_once = run_once;
    flags.new_only = new_only;
    flags.repeatable = repeatable;
    definition = std::make_shared<GameEffects::SimpleModifierDefinition>(
        std::move(id), type, flags, std::move(arguments), std::move(owner), std::move(subject),
        owner_limit, subject_limit);
    return in;
}

namespace {

// Linux XP2 RVA 0x241af20
int ModifierObjectId(const Simulation::Modifiers::Object& object) {
    return object && !object->temporary ? object->GetInstanceId() : 0;
}

std::vector<int> ModifierObjectIds(const Simulation::Modifiers::Objects& objects) {
    std::vector<int> ids;
    ids.reserve(objects.size());
    for (const auto& object : objects) ids.push_back(ModifierObjectId(object));
    std::sort(ids.begin(), ids.end());
    std::erase(ids, 0);
    return ids;
}

void WriteModifierObjectIds(OStream& out, const std::vector<int>& ids) {
    Write(out.bytes, static_cast<std::uint32_t>(ids.size()));
    for (int id : ids) Write(out.bytes, id);
}

std::vector<int> ReadModifierObjectIds(IStream& in) {
    std::uint32_t count;
    Read(in.bytes, count);
    std::vector<int> ids;
    while (count--) Read(in.bytes, ids.emplace_back());
    return ids;
}

Simulation::Modifiers::Objects RestoreModifierObjects(GameEffects::ObjectPool& pool, const std::vector<int>& ids) {
    Simulation::Modifiers::Objects objects;
    objects.reserve(ids.size());
    // Linux XP2 RVA 0x23f8460
    const auto resolve = [&pool](int id) { return pool.FindObject(id); };
    for (int id : ids) objects.push_back(resolve(id));
    return objects;
}

} // namespace

// Linux XP2 RVA 0x23f5750
OStream& operator<<(OStream& out, const GameEffects::ModifierSystem& system) {
    Write(out.bytes, std::uint8_t{5});
    Write(out.bytes, system.GetNextModifierId());
    const auto modifiers = system.GetAllModifiers();
    std::vector<GameEffects::ModifierDefinitionReference> definitions;
    definitions.reserve(modifiers.size());
    std::unordered_set<const GameEffects::IModifierDefinition*> seen;
    for (const auto& modifier : modifiers) {
        const auto& definition = modifier->GetDefinition();
        // The simulator exposes a read-only handle. Keep the original shared ownership.
        if (seen.insert(definition.get()).second)
            definitions.push_back(std::const_pointer_cast<GameEffects::SimpleModifierDefinition>(definition));
    }
    Write(out.bytes, static_cast<std::uint32_t>(definitions.size()));
    for (const auto& definition : definitions) out << definition;
    Write(out.bytes, static_cast<std::uint32_t>(modifiers.size()));
    for (const auto& modifier : modifiers) {
        const auto& owner = modifier->GetOwner();
        const auto& definition = modifier->GetDefinition();
        const auto subjects = modifier->GetSubjects();
        const auto ignored = modifier->GetIgnoredObjects();
        const auto tracked = modifier->GetTrackedObjects();
        const auto it = std::find(definitions.begin(), definitions.end(), definition);
        const auto subject_ids = ModifierObjectIds(subjects);
        const auto tracked_ids = ModifierObjectIds(tracked);
        const auto ignored_ids = ModifierObjectIds(ignored);
        Write(out.bytes, owner->GetInstanceId());
        Write(out.bytes, static_cast<std::uint32_t>(it - definitions.begin()));
        WriteModifierObjectIds(out, subject_ids);
        Write(out.bytes, modifier->IsActivated());
        Write(out.bytes, modifier->WasActivated());
        Write(out.bytes, modifier->GetInstanceId());
        WriteModifierObjectIds(out, tracked_ids);
        WriteModifierObjectIds(out, ignored_ids);
    }
    return out;
}

// Linux XP2 RVA 0x23f7030
IStream& operator>>(IStream& in, GameEffects::ModifierSystem& system) {
    std::uint8_t version;
    Read(in.bytes, version);
    if (version != 5) throw std::runtime_error("unsupported XP2 ModifierSystem version");
    int next;
    Read(in.bytes, next);
    system.SetNextModifierId(next);
    std::uint32_t count;
    Read(in.bytes, count);
    std::vector<GameEffects::ModifierDefinitionReference> definitions;
    while (count--) in >> definitions.emplace_back();
    Read(in.bytes, count);
    while (count--) {
        int owner_id, id;
        std::uint32_t index;
        bool active, was_active;
        Read(in.bytes, owner_id);
        Read(in.bytes, index);
        // The native definition reader always constructs SimpleModifierDefinition.
        auto definition = std::static_pointer_cast<GameEffects::SimpleModifierDefinition>(definitions.at(index));
        const auto subject_ids = ReadModifierObjectIds(in);
        Read(in.bytes, active);
        Read(in.bytes, was_active);
        Read(in.bytes, id);
        const auto tracked_ids = ReadModifierObjectIds(in);
        const auto ignored_ids = ReadModifierObjectIds(in);
        auto* effects = system.GetLibrary().m_GameEffects;
        if (!effects) throw std::logic_error("modifier load needs a GameEffects instance");
        auto& pool = effects->pool();
        auto owner = pool.FindObject(owner_id);
        auto subjects = RestoreModifierObjects(pool, subject_ids);
        auto tracked = RestoreModifierObjects(pool, tracked_ids);
        auto ignored = RestoreModifierObjects(pool, ignored_ids);
        system.AttachModifierWithState(owner, std::move(definition), std::move(subjects), std::move(tracked),
                                       ignored, active, was_active, id);
    }
    return in;
}

} // namespace Serialization
