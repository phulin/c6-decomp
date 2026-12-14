#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Modifiers/DynamicModifier.hpp"

#include <map>
#include <span>

namespace c6::movement { struct UnitDefinition; }
namespace c6::modifiers {

struct LexicalConversion {
    enum Type : Id { Null, Integer, Decimal, Text };
    static Type GetLexicalType(const std::string&);
    static bool Convert(const std::string&, float&);
    static Id ToQ8(float);
};

struct ArgumentFunction {
    static std::vector<ArgumentFunction*>& GetFunctions();
    static void Add(ArgumentFunction*);
    static void Remove(ArgumentFunction*);
    std::string name;
    bool dependent;
    std::function<bool(Id value_q8, const std::string& extra, const std::string& second_extra,
                       Id& result_q8, const Object&)> evaluate;

public:
    // XP2 declaration 0x2325c10
    static void Construct();
    // XP2 declaration 0x2325cd0
    // XP2 declaration 0x233df80
    void Destruct();
};

class ArgumentProcessor {
public:
    ArgumentProcessor(const ModifierArguments&, const Object&);
    ArgumentProcessor(const GameEffects::ArgumentList&, const Object&);
    ArgumentProcessor(const Definition&, const Object&);
    ArgumentProcessor(const requirements::Parameters&,
                      const std::function<Object(const requirements::Object&)>& resolve);
    std::span<const ArgumentFunction> functions{};

    // Definition names in native collection index order.
    Id GetFeatureIndex(std::string_view, std::span<const std::string>, Id fallback) const;
    Id GetCivicIndex(std::string_view, std::span<const std::string>, Id fallback) const;
    Id GetYieldIndex(std::string_view, std::span<const std::string>, Id fallback) const;
    Id GetImprovementIndex(std::string_view, std::span<const std::string>, Id fallback) const;
    const ArgumentDefinition* FindArgument(std::string_view) const;
    bool GetArgumentDependencies(std::string_view, bool&) const;
    static bool Parse(const std::string&, bool&);
    static bool Parse(const std::string&, Id&);
    Id ProcessNumeric(const std::string& type, Id value_q8, const std::string& extra,
                      const std::string& second_extra) const;
    bool TryGetValue(std::string_view, bool&) const;
    bool TryGetValue(std::string_view, Id&) const;
    bool TryGetValue(std::string_view, std::string&) const;
    Id GetDefinitionIndex(std::string_view, const std::map<Id, movement::UnitDefinition>&, Id fallback) const;

    using ArgumentName = std::string_view;
    using ArgumentIndexList = std::array<std::uint32_t, 32>;

    // Linux XP2 template ArgumentProcessor.GetDefinitionIndex
    template<class Definitions>
    std::uint32_t GetDefinitionIndex(ArgumentName name, const Definitions& definitions,
                                     std::uint32_t fallback) const {
        std::string type;
        if (TryGetValue(name, type)) {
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
        if (TryGetValue(name, type)) {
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
        const auto end = GetStringValues(name, types);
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
    Id GetNumericValue(std::string_view, Id fallback_q8) const;
    std::string GetStringValue(std::string_view, const std::string& fallback) const;
    std::string GetStringValue(std::string_view, const char* fallback) const;
    static void Trim(std::string&);
    static void Tokenize(const std::string&, std::vector<std::string>&);
    bool* GetBooleanValues(std::string_view, std::array<bool, 32>&) const;
    Id* GetNumericValues(std::string_view, std::array<Id, 32>&) const;
    std::string* GetStringValues(std::string_view, std::array<std::string, 32>&) const;

private:
    template<class Predicate>
    const ArgumentFunction* FindFunction(Predicate matches) const {
        for (const auto& fn : functions) if (matches(fn)) return &fn;
        for (const auto* fn : ArgumentFunction::GetFunctions()) if (fn && matches(*fn)) return fn;
        return nullptr;
    }
    const ModifierArguments* arguments_ = nullptr;
    const GameEffects::ArgumentList* requirement_arguments_ = nullptr;
    Object owner_;

public:
    // XP2 declaration 0x20dd310
    // XP2 declaration 0x20e0c60
    void Destruct();
    // XP2 declaration 0x20df410
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>">) const;
    // XP2 declaration 0x20df860
    // DWARF: uint32_t GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> >(GameEffects::ArgumentProcessor::ArgumentName name, const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> & definitions, uint32_t default_value) const;
    uint32_t GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>">) const;
};

} // namespace c6::modifiers
