#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

namespace GameEffects {

class ArgumentFunction {
public:
    // XP2 declaration 0x2325c10
    ArgumentFunction();
    // XP2 declaration 0x2325cd0
    // XP2 declaration 0x233df80
    virtual ~ArgumentFunction();
    virtual const char * GetTypeName() const = 0;
    virtual bool DependsOnOwner() const = 0;
    virtual bool Apply(const GameEffects::ArgumentNumeric &, const GameEffects::ArgumentString &, const GameEffects::ArgumentString &, GameEffects::ArgumentNumeric &, const GameEffects::ModifierObjectReference &) const = 0;
    // XP2 declaration 0x2325ce0
    static std::vector<GameEffects::ArgumentFunction *, GameEffects::Memory::Allocator<GameEffects::ArgumentFunction *> > & GetFunctions();
private:
    // XP2 declaration 0x2325c30
    static void Add(GameEffects::ArgumentFunction * t);
    // XP2 declaration 0x2325c80
    static void Remove(GameEffects::ArgumentFunction * t);
};

} // namespace GameEffects

namespace GameEffects { struct ArgumentDefinition; }
namespace GameEffects { struct EffectParameters; }
namespace GameEffects { struct RequirementParameters; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

namespace GameEffects {

class ArgumentProcessor {
    using ArgumentName = eastl::basic_string_view<char>;
    using ArgumentBoolList = std::array<bool, 32>;
    using ArgumentIndexList = std::array<unsigned int, 32>;
    using ArgumentNumericList = std::array<FixedPointT<8>, 32>;
    using ArgumentStringList = std::array<std::basic_string<char>, 32>;
public:
    static const uint32_t MAX_ARGUMENT_ITEMS = 32;
private:
    const GameEffects::ArgumentList * m_Arguments;
    GameEffects::ModifierObjectReference m_Owner;
public:
    // XP2 declaration 0x2326130
    ArgumentProcessor(const GameEffects::ArgumentList & arguments, const GameEffects::ModifierObjectReference & owner);
    // XP2 declaration 0x2326160
    ArgumentProcessor(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2326200
    ArgumentProcessor(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x20dd310
    // XP2 declaration 0x20e0c60
    virtual ~ArgumentProcessor() = default;
    // XP2 declaration 0x23262a0
    bool GetArgumentDependencies(GameEffects::ArgumentProcessor::ArgumentName name, bool & depends_on_owner) const;
    // XP2 declaration 0x23263c0
    bool TryGetValue(GameEffects::ArgumentProcessor::ArgumentName name, bool & out_value) const;
    // XP2 declaration 0x2326460
    bool TryGetValue(GameEffects::ArgumentProcessor::ArgumentName name, GameEffects::ArgumentNumeric & out_value) const;
    // XP2 declaration 0x2326620
    bool TryGetValue(GameEffects::ArgumentProcessor::ArgumentName name, GameEffects::ArgumentString & out_value) const;
    // XP2 declaration 0x2326650
    bool GetBooleanValue(GameEffects::ArgumentProcessor::ArgumentName name, bool default_value) const;
    // XP2 declaration 0x2326690
    GameEffects::ArgumentNumeric GetNumericValue(GameEffects::ArgumentProcessor::ArgumentName name, const GameEffects::ArgumentNumeric & default_value) const;
    // XP2 declaration 0x2326720
    GameEffects::ArgumentString GetStringValue(GameEffects::ArgumentProcessor::ArgumentName name, const GameEffects::ArgumentString & default_value) const;
    // XP2 declaration 0x2326760
    GameEffects::ArgumentString GetStringValue(GameEffects::ArgumentProcessor::ArgumentName name, const char * default_value) const;
    // XP2 declaration 0x23267d0
    std::array<bool, 32>::iterator GetBooleanValues(GameEffects::ArgumentProcessor::ArgumentName name, GameEffects::ArgumentProcessor::ArgumentBoolList & values) const;
    // XP2 declaration 0x2326b90
    std::array<FixedPointT<8>, 32>::iterator GetNumericValues(GameEffects::ArgumentProcessor::ArgumentName name, GameEffects::ArgumentProcessor::ArgumentNumericList & values) const;
    // XP2 declaration 0x2326cd0
    std::array<std::basic_string<char>, 32>::iterator GetStringValues(GameEffects::ArgumentProcessor::ArgumentName name, GameEffects::ArgumentProcessor::ArgumentStringList & values) const;
    // XP2 declaration 0x23264e0
    static bool Parse(const GameEffects::ArgumentString & from, GameEffects::ArgumentNumeric & to);
    // XP2 declaration 0x23263f0
    static bool Parse(const GameEffects::ArgumentString & from, bool & to);
protected:
    // XP2 declaration 0x23268a0
    void Tokenize(const std::string & str, std::vector<std::basic_string<char>, std::allocator<std::basic_string<char> > > & tokens) const;
    // XP2 declaration 0x2326ea0
    void Trim(std::string & s) const;
    // XP2 declaration 0x2326350
    const GameEffects::ArgumentDefinition * FindArgument(GameEffects::ArgumentProcessor::ArgumentName name) const;
    // XP2 declaration 0x2326530
    GameEffects::ArgumentNumeric ProcessNumeric(const GameEffects::ArgumentString & function, const GameEffects::ArgumentNumeric & base, const GameEffects::ArgumentString & extra, const GameEffects::ArgumentString & secondExtra) const;
public:
    // XP2 declaration 0x2425220
    // XP2 declaration 0x2426630
    // XP2 declaration 0x2426740
    // XP2 declaration 0x2427160
    // XP2 declaration 0x242b740
    // XP2 declaration 0x242d0d0
    // XP2 declaration 0x242d740
    template<class MethodT0>
    uint64_t GetDefinitionHash(GameEffects::ArgumentProcessor::ArgumentName name, const MethodT0 & definitions, uint64_t default_value) const;
    // XP2 declaration 0x20dd430
    // XP2 declaration 0x20dd540
    // XP2 declaration 0x20dd650
    // XP2 declaration 0x20dd760
    // XP2 declaration 0x20dda00
    // XP2 declaration 0x20ddf50
    // XP2 declaration 0x20de040
    // XP2 declaration 0x20de200
    // XP2 declaration 0x20de4a0
    // XP2 declaration 0x20de760
    // XP2 declaration 0x20deff0
    // XP2 declaration 0x20df220
    // XP2 declaration 0x20df410
    // XP2 declaration 0x20df550
    // XP2 declaration 0x20df860
    // XP2 declaration 0x20dfa60
    // XP2 declaration 0x20dfe20
    // XP2 declaration 0x20e09b0
    // XP2 declaration 0x241f7b0
    // XP2 declaration 0x2420120
    // XP2 declaration 0x24208a0
    // XP2 declaration 0x2420990
    // XP2 declaration 0x24255e0
    // XP2 declaration 0x2425740
    // XP2 declaration 0x2426380
    // XP2 declaration 0x2427970
    // XP2 declaration 0x2428190
    // XP2 declaration 0x24299d0
    // XP2 declaration 0x242a170
    // XP2 declaration 0x242aee0
    // XP2 declaration 0x242b0e0
    // XP2 declaration 0x242b8e0
    // XP2 declaration 0x242bc10
    // XP2 declaration 0x242c090
    // XP2 declaration 0x242c370
    // XP2 declaration 0x242c5c0
    // XP2 declaration 0x242c740
    // XP2 declaration 0x242d4d0
    template<class MethodT0>
    uint32_t GetDefinitionIndex(GameEffects::ArgumentProcessor::ArgumentName name, const MethodT0 & definitions, uint32_t default_value) const;
    // XP2 declaration 0x241fb30
    // XP2 declaration 0x241fca0
    // XP2 declaration 0x24205b0
    // XP2 declaration 0x2420ac0
    // XP2 declaration 0x2421c80
    // XP2 declaration 0x2422df0
    // XP2 declaration 0x2423fd0
    // XP2 declaration 0x2426f40
    // XP2 declaration 0x242b9d0
    template<class MethodT0>
    std::array<unsigned int, 32>::iterator GetDefinitionIndices(GameEffects::ArgumentProcessor::ArgumentName name, const MethodT0 & definitions, GameEffects::ArgumentProcessor::ArgumentIndexList & values) const;
};

inline ArgumentFunction::ArgumentFunction() {
    Add(this);
}
}
namespace GameEffects {
inline ArgumentFunction::~ArgumentFunction() {
    Remove(this);
}
}

namespace GameEffects {
inline const ArgumentDefinition* ArgumentProcessor::FindArgument(ArgumentName name) const {
    for (const auto& arg : *m_Arguments)
        if (name.compare(arg.Name.c_str()) == 0) return &arg;
    return nullptr;
}
}

namespace GameEffects {

// Linux XP2 template ArgumentProcessor.GetDefinitionIndex
template<class Definitions>
std::uint32_t ArgumentProcessor::GetDefinitionIndex(
    ArgumentName name, const Definitions& definitions, std::uint32_t fallback) const {
    std::string type;
    if (TryGetValue(name, type)) {
        for (const auto& row : definitions)
            if (type == row->GetTypeName()) return row->GetCollectionIndex();
    }
    return fallback;
}

// Linux XP2 template ArgumentProcessor.GetDefinitionHash
template<class Definitions>
std::uint64_t ArgumentProcessor::GetDefinitionHash(
    ArgumentName name, const Definitions& definitions, std::uint64_t fallback) const {
    std::string type;
    if (TryGetValue(name, type)) {
        for (const auto& row : definitions)
            if (type == row->GetTypeName()) return row->GetTypeHash();
    }
    return fallback;
}

// XP2 requires at most 32 string tokens and at most 32 matching rows in total.
// Repeated tokens and duplicate names each contribute to the match count.
// Linux XP2 template ArgumentProcessor.GetDefinitionIndices
template<class Definitions>
auto ArgumentProcessor::GetDefinitionIndices(
    ArgumentName name, const Definitions& definitions, ArgumentIndexList& values) const
    -> ArgumentIndexList::iterator {
    std::uint32_t counter = 0;
    ArgumentStringList tokens;
    auto endIt = GetStringValues(name, tokens);
    for (auto it = tokens.begin(); it != endIt; ++it) {
        for (const auto& definition : definitions) {
            if (*it == definition->GetTypeName()) {
                values[counter] = definition->GetCollectionIndex();
                counter++;
            }
        }
    }
    return std::next(std::begin(values), counter);
}

} // namespace GameEffects
