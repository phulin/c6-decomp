#include "EffectPoolFixture.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/RequirementStream.hpp"
#include "Serialization/StringStream.hpp"

#include <array>
#include <sstream>

namespace {
void requirement_stream() {
    using Simulation::MessageStream::Write;
    using Simulation::MessageStream::WriteString;
    using GameEffects::RequirementState;
    auto fixture = std::make_unique<EffectPoolFixture>();
    auto& pool = fixture->effects.pool();
    auto& system = fixture->effects.GetRequirementSystem();
    auto owner = std::make_shared<GameEffects::Objects::ModifierObject>();
    auto subject = std::make_shared<GameEffects::Objects::ModifierObject>();
    auto other = std::make_shared<GameEffects::Objects::ModifierObject>();
    auto definition = std::make_shared<GameEffects::SimpleRequirementDefinition>("eligible", 4);
    auto group = std::make_shared<GameEffects::SimpleRequirementSetDefinition>();
    group->id = "condition";
    group->type = 5;
    group->members = {"eligible", "eligible"};
    struct Ephemeral final : GameEffects::Requirements::ConstRequirement {
        bool IsEphemeral() const override { return true; }
    };
    system.leaf_types[6].create = [] { return std::make_shared<Ephemeral>(); };
    system.AddRequirementDefinition(std::make_shared<GameEffects::SimpleRequirementDefinition>("transient", 6));
    system.leaf_types[4].create = [] { return std::make_shared<GameEffects::Requirements::ConstRequirement>(); };
    system.set_types[5] = [] { return std::make_shared<GameEffects::RequirementSets::TestAll>(); };
    system.AddRequirementDefinition(definition);
    system.AddRequirementSetDefinition(group);
    pool.SetNextInstanceId(337);
    pool.Append(owner);
    pool.SetNextInstanceId(339);
    pool.Append(subject);
    other->temporary = true;
    pool.Append(other);
    auto& definitions = fixture->defs;
    std::stringstream data;
    Serialization::IStream in{.bytes=data, .definitions=definitions, .yields={}, .objects=&fixture->codec};
    auto row = [](std::ostream& bytes, const std::string& name, int owner, int subject, std::uint8_t state) {
        WriteString(bytes, name);
        Write(bytes, owner);
        Write(bytes, subject);
        Write(bytes, state);
    };
    Write(data, std::uint8_t{3});
    auto ephemeral = system.GetRequirement(owner, subject, "transient");
    Write(data, std::uint32_t{7});
    row(data, "transient", 337, 339, 4);
    row(data, "missing", 337, 339, 4);
    row(data, "eligible", 337, 999, 1);
    row(data, "eligible", 0, 339, 4);
    row(data, "eligible", 337, 339, 1);
    row(data, "eligible", 337, 339, 4);
    row(data, "eligible", 339, 337, 0);
    data.put('!');
    check(&(in >> system) == &in && data.get() == '!', "requirement end");
    check(ephemeral && ephemeral->GetState() == RequirementState::NotMet, "ephemeral state unchanged");
    ephemeral.reset();
    auto first = system.GetRequirement(2);
    check(first && first->GetContext() == owner && first->GetSubject() == subject &&
          first->GetDefinition() == definition && first->GetState() == RequirementState::MetOnce &&
          system.GetAllRequirements().size() == 2 && system.GetRequirement(3)->GetState() == RequirementState::Met,
          "pooled references, duplicate state and temporary retention");
    {
        auto ignored = system.GetRequirement(owner, subject, "transient");
        auto a = system.GetRequirement(other, subject, "eligible");
        auto b = system.GetRequirement(owner, other, "eligible");
        check(a && b, "temporary objects create requirements");
        std::ostringstream expected, written;
        Serialization::OStream out{written, definitions, {}};
        Write(expected, std::uint8_t{3});
        Write(expected, std::uint32_t{2});
        row(expected, "eligible", 337, 339, 4);
        row(expected, "eligible", 339, 337, 0);
        check(&(out << system) == &out && written.str() == expected.str(), "ordered state and temporary filtering");
    }
    auto set = system.GetRequirementSet(owner, subject, "condition");
    check(set && set->GetRequirements() == std::vector<Simulation::Requirements::Leaf>{first, first}, "set reuses restored requirement");
    first.reset();
    system.ReleaseTemporaryRequirements();
    check(system.GetAllRequirements().size() == 1 && system.GetRequirement(2)->GetState() == RequirementState::MetOnce,
          "set keeps restored state after temporary release");
    set.reset();
    check(system.GetAllRequirements().empty(), "subject cache is weak");
}

void captured_requirements() {
    auto f = std::make_unique<EffectPoolFixture>();
    f->bind(std::cin);
    auto& system = f->effects.GetRequirementSystem();
    // The archived comparison isolates restore from evaluation and event wiring.
    // Use the captured definition IDs with one constant test factory.
    system.leaf_types[4].create = [] { return std::make_shared<GameEffects::Requirements::ConstRequirement>(); };
    for (unsigned i = 0; i < 157; ++i) {
        std::string name;
        std::getline(std::cin, name);
        system.AddRequirementDefinition(std::make_shared<GameEffects::SimpleRequirementDefinition>(name, 4));
    }
    Serialization::IStream reader{.bytes=std::cin, .definitions=f->defs, .yields={}, .objects=&f->codec};
    const auto refs = Serialization::ReadObjectPool(reader, f->effects);
    reader >> system;
    check(std::cin.get() == 5, "modifier system boundary");
    auto& pool = f->effects.pool();
    std::array<unsigned, 5> counts{};
    for (const auto& leaf : system.GetAllRequirements()) {
        const auto& context = leaf->GetContext();
        const auto& subject = leaf->GetSubject();
        check(context == pool.FindObject(context->GetInstanceId()) &&
              subject == pool.FindObject(subject->GetInstanceId()), "captured requirement identity");
        ++counts.at(leaf->GetState());
    }
    check(counts == std::array<unsigned, 5>{6231, 21768, 0, 0, 305}, "captured requirement states");
    Serialization::OStream writer{.bytes=std::cout, .definitions=f->defs, .yields={}, .objects=&f->codec};
    writer << system;
    system.ReleaseTemporaryRequirements();
    check(system.GetAllRequirements().empty(), "no modifier graph retains captured requirements");
}
} // namespace

int main(int argc, char** argv) {
    if (argc == 2 && std::string_view(argv[1]) == "--requirements") {
        captured_requirements();
        return 0;
    }
    requirement_stream();
}
