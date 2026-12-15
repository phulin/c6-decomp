#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/IModifierDefinition.hpp"

#include <EASTL/string_view.h>
#include <map>
#include <span>
#include <string_view>

namespace Simulation::Movement { struct UnitDefinition; }
namespace Simulation::Modifiers {

// Keep the simulator's immutable definition alive across a native factory call.
struct DefinitionRef : GameEffects::IModifierDefinition {
    explicit DefinitionRef(Definition value) : definition(std::move(value)) {}
    const GameEffects::ModifierId& GetId() const override { return definition->GetId(); }
    GameEffects::ModifierTypeId GetTypeId() const override { return definition->GetTypeId(); }
    bool IsPermanent() const override { return definition->IsPermanent(); }
    bool IsRunOnce() const override { return definition->IsRunOnce(); }
    bool IsNewOnly() const override { return definition->IsNewOnly(); }
    bool IsRepeatable() const override { return definition->IsRepeatable(); }
    std::uint16_t GetOwnerStackLimit() const override { return definition->GetOwnerStackLimit(); }
    std::uint16_t GetSubjectStackLimit() const override { return definition->GetSubjectStackLimit(); }
    const GameEffects::ArgumentList& GetArguments() const override { return definition->GetArguments(); }
    const GameEffects::RequirementSetId& GetOwnerRequirementSetId() const override { return definition->GetOwnerRequirementSetId(); }
    const GameEffects::RequirementSetId& GetSubjectRequirementSetId() const override { return definition->GetSubjectRequirementSetId(); }
    Definition definition;
};

struct LexicalConversion {
    enum Type : Id { Null, Integer, Decimal, Text };
    static Type GetLexicalType(const std::string&);
    static bool Convert(const std::string&, float&);
    static Id ToQ8(float);
};

}

namespace GameEffects {

struct ArgumentFunction {
    static std::vector<ArgumentFunction*>& GetFunctions();
    static void Add(ArgumentFunction*);
    static void Remove(ArgumentFunction*);
    std::string name;
    bool dependent;
    std::function<bool(Simulation::Modifiers::Id value_q8, const std::string& extra, const std::string& second_extra,
                       Simulation::Modifiers::Id& result_q8, const Simulation::Modifiers::Object&)> evaluate;

public:
    // XP2 declaration 0x2325c10
    static void Construct();
    // XP2 declaration 0x2325cd0
    // XP2 declaration 0x233df80
    void Destruct();
};

class ArgumentProcessor {
public:
    explicit ArgumentProcessor(const EffectParameters&);
    explicit ArgumentProcessor(const RequirementParameters&);
    ArgumentProcessor(const ArgumentList&, const ModifierObjectReference&);
    // Linux XP2 RVA 0x20dd310 0x20e0c60
    virtual ~ArgumentProcessor() = default;
    ArgumentProcessor(const Simulation::Modifiers::Definition&, const Simulation::Modifiers::Object&);
    ArgumentProcessor(const Simulation::Requirements::Parameters&,
                      const std::function<Simulation::Modifiers::Object(const Simulation::Requirements::Object&)>& resolve);

    // Definition names in native collection index order.
    Simulation::Modifiers::Id GetFeatureIndex(std::string_view, std::span<const std::string>, Simulation::Modifiers::Id fallback) const;
    Simulation::Modifiers::Id GetCivicIndex(std::string_view, std::span<const std::string>, Simulation::Modifiers::Id fallback) const;
    Simulation::Modifiers::Id GetYieldIndex(std::string_view, std::span<const std::string>, Simulation::Modifiers::Id fallback) const;
    Simulation::Modifiers::Id GetImprovementIndex(std::string_view, std::span<const std::string>, Simulation::Modifiers::Id fallback) const;
    const ArgumentDefinition* FindArgument(std::string_view) const;
    bool GetArgumentDependencies(std::string_view, bool&) const;
    static bool Parse(const std::string&, bool&);
    static bool Parse(const std::string&, Simulation::Modifiers::Id&);
    Simulation::Modifiers::Id ProcessNumeric(const std::string& type, Simulation::Modifiers::Id value_q8, const std::string& extra,
                      const std::string& second_extra) const;
    bool TryGetValue(std::string_view, bool&) const;
    bool TryGetValue(std::string_view, Simulation::Modifiers::Id&) const;
    bool TryGetValue(std::string_view, std::string&) const;
    Simulation::Modifiers::Id GetDefinitionIndex(std::string_view, const std::map<Simulation::Modifiers::Id, Simulation::Movement::UnitDefinition>&, Simulation::Modifiers::Id fallback) const;

    using ArgumentName = eastl::basic_string_view<char>;
    using ArgumentIndexList = std::array<std::uint32_t, 32>;

    // Linux XP2 template ArgumentProcessor.GetDefinitionIndex
    template<class Definitions>
    std::uint32_t GetDefinitionIndex(ArgumentName name, const Definitions& definitions,
                                     std::uint32_t fallback) const {
        std::string type;
        if (TryGetValue(std::string_view(name.data(), name.size()), type)) {
            for (const auto& row : definitions)
                if (type == row->GetTypeName()) return row->GetCollectionIndex();
        }
        return fallback;
    }

    // Linux XP2 template ArgumentProcessor.GetDefinitionHash
    template<class Definitions>
    std::uint64_t GetDefinitionHash(ArgumentName name, const Definitions& definitions,
                                    std::uint64_t fallback) const {
        std::string type;
        if (TryGetValue(std::string_view(name.data(), name.size()), type)) {
            for (const auto& row : definitions)
                if (type == row->GetTypeName()) return row->GetTypeHash();
        }
        return fallback;
    }

    // Linux XP2 template ArgumentProcessor.GetDefinitionIndices
    template<class Definitions>
    ArgumentIndexList::iterator GetDefinitionIndices(ArgumentName name, const Definitions& definitions,
                                                     ArgumentIndexList& values) const {
        std::array<std::string, 32> types;
        const auto end = GetStringValues(std::string_view(name.data(), name.size()), types);
        auto out = values.begin();
        for (auto type = types.begin(); type != end; ++type) {
            for (const auto& row : definitions) {
                if (*type != row->GetTypeName()) continue;
                // A malformed catalog with duplicate names can exceed the native buffer.
                if (out == values.end()) return out;
                *out++ = row->GetCollectionIndex();
            }
        }
        return out;
    }

    bool GetBooleanValue(std::string_view, bool fallback) const;
    Simulation::Modifiers::Id GetNumericValue(std::string_view, Simulation::Modifiers::Id fallback_q8) const;
    std::string GetStringValue(std::string_view, const std::string& fallback) const;
    std::string GetStringValue(std::string_view, const char* fallback) const;
    static void Trim(std::string&);
    static void Tokenize(const std::string&, std::vector<std::string>&);
    bool* GetBooleanValues(std::string_view, std::array<bool, 32>&) const;
    Simulation::Modifiers::Id* GetNumericValues(std::string_view, std::array<Simulation::Modifiers::Id, 32>&) const;
    std::string* GetStringValues(std::string_view, std::array<std::string, 32>&) const;

private:
    template<class Predicate>
    const ArgumentFunction* FindFunction(Predicate matches) const {
        for (const auto& fn : functions) if (matches(fn)) return &fn;
        for (const auto* fn : ArgumentFunction::GetFunctions()) if (fn && matches(*fn)) return fn;
        return nullptr;
    }
    const ArgumentList* m_Arguments;
    ModifierObjectReference m_Owner;

public:
    // Simulator-only argument functions are borrowed for the evaluation.
    std::span<const ArgumentFunction> functions{};
};

} // namespace GameEffects
