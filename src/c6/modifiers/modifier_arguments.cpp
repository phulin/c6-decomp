#include "c6/fixed_point.hpp"
#include "c6/modifiers/modifier_arguments.hpp"
#include "c6/movement/movement.hpp"

#include <cctype>
#include <cmath>
#include <limits>

namespace c6::modifiers {

// Linux XP2 RVA 0x2326da0
LexicalConversion::Type LexicalConversion::GetLexicalType(const std::string& value) {
    if (value.empty()) return Null;
    if (value.size() >= 4 && std::toupper(value[0] & 255) == 'N' && std::toupper(value[1] & 255) == 'U' &&
        std::toupper(value[2] & 255) == 'L' && std::toupper(value[3] & 255) == 'L') return Null;
    const auto digit = [](char c) { return c >= '0' && c <= '9'; };
    bool point = false;
    for (std::size_t i = 0; i < value.size(); ++i) {
        if ((i == 0 && value[i] == '-') || digit(value[i])) continue;
        if (point || value[i] != '.' || !digit(value[i + 1])) return Text;
        point = true;
    }
    return point ? Decimal : Integer;
}

// Linux XP2 RVA 0x2326e80
bool LexicalConversion::Convert(const std::string& value, float& out) {
    out = std::stof(value);
    return true;
}

// Linux XP2 RVA 0x1fceb70
Id LexicalConversion::ToQ8(float value) {
    return FixedPointT<8>::FromFloat(value);
}

// Linux XP2 RVA 0x2325ce0
std::vector<ArgumentFunction*>& ArgumentFunction::GetFunctions() {
    static std::vector<ArgumentFunction*> functions;
    return functions;
}

// Linux XP2 RVA 0x2325c30
void ArgumentFunction::Add(ArgumentFunction* fn) { GetFunctions().push_back(fn); }

// Linux XP2 RVA 0x2325c80
void ArgumentFunction::Remove(ArgumentFunction* fn) { std::erase(GetFunctions(), fn); }

// Linux XP2 RVA 0x2326200
ArgumentProcessor::ArgumentProcessor(const requirements::Parameters& params,
                                     const std::function<Object(const requirements::Object&)>& resolve)
    : arguments_(params.definition->GetArguments()), owner_(resolve(params.context)) {}

// Linux XP2 RVA 0x2326130
ArgumentProcessor::ArgumentProcessor(const ModifierArguments& arguments, const Object& owner)
    : arguments_(arguments), owner_(owner) {}

// Linux XP2 RVA 0x2326160
ArgumentProcessor::ArgumentProcessor(const Definition& definition, const Object& owner)
    : arguments_(definition->GetArguments()), owner_(owner) {}

// Linux XP2 RVA 0x20dd650
Id ArgumentProcessor::GetDefinitionIndex(std::string_view key,
                                         const std::map<Id, movement::UnitDefinition>& units, Id fallback) const {
    std::string type;
    if (!TryGetValue(key, type)) return fallback;
    for (const auto& [index, unit] : units)
        if (type == unit.type.c_str()) return index;
    return fallback;
}

namespace {
Id definition_index(const ArgumentProcessor& args, std::string_view key,
                    std::span<const std::string> types, Id fallback) {
    std::string type;
    if (!args.TryGetValue(key, type)) return fallback;
    for (Id i = 0; i < std::ssize(types); ++i)
        if (types[i] == type) return i;
    return fallback;
}
} // namespace

// Linux XP2 RVA 0x20df550
Id ArgumentProcessor::GetFeatureIndex(std::string_view key, std::span<const std::string> types, Id fallback) const {
    return definition_index(*this, key, types, fallback);
}

// Linux XP2 RVA 0x24208a0
Id ArgumentProcessor::GetCivicIndex(std::string_view key, std::span<const std::string> types, Id fallback) const {
    return definition_index(*this, key, types, fallback);
}

// Linux XP2 RVA 0x20dd540
Id ArgumentProcessor::GetYieldIndex(std::string_view key, std::span<const std::string> types, Id fallback) const {
    return definition_index(*this, key, types, fallback);
}

// Linux XP2 RVA 0x20ddf50
Id ArgumentProcessor::GetImprovementIndex(std::string_view key, std::span<const std::string> types, Id fallback) const {
    return definition_index(*this, key, types, fallback);
}

// Linux XP2 RVA 0x2326350
const ArgumentDefinition* ArgumentProcessor::FindArgument(std::string_view name) const {
    for (const auto& arg : arguments_)
        if (name == arg.name.c_str()) return &arg;
    return nullptr;
}

// Linux XP2 RVA 0x23262a0
bool ArgumentProcessor::GetArgumentDependencies(std::string_view name, bool& dependent) const {
    const auto* arg = FindArgument(name);
    if (!arg) return false;
    dependent = false;
    if (!arg->type.empty()) {
        const auto* fn = FindFunction(
            // Linux XP2 RVA 0x23f90a0
            [arg](const ArgumentFunction& fn) { return arg->type == fn.name; });
        if (fn) dependent = fn->dependent;
    }
    return true;
}

// Linux XP2 RVA 0x23263f0
bool ArgumentProcessor::Parse(const std::string& text, bool& value) {
    if (text.empty()) return false;
    switch (text.front()) {
        case '0': case 'F': case 'f': value = false; return true;
        case '1': case 'T': case 't': value = true; return true;
        default: return false;
    }
}

// Linux XP2 RVA 0x23264e0
bool ArgumentProcessor::Parse(const std::string& text, Id& value) {
    const auto type = LexicalConversion::GetLexicalType(text);
    if (type != LexicalConversion::Integer && type != LexicalConversion::Decimal) return false;
    float number = 0;
    LexicalConversion::Convert(text, number);
    value = LexicalConversion::ToQ8(number);
    return true;
}

// Linux XP2 RVA 0x2326530
Id ArgumentProcessor::ProcessNumeric(const std::string& type, Id value, const std::string& extra,
                                     const std::string& second) const {
    if (type.empty()) return value;
    const auto* fn = FindFunction(
        // Linux XP2 RVA 0x23f9110
        [&type](const ArgumentFunction& fn) { return type == fn.name; });
    Id output = 0;
    if (fn && fn->evaluate(value, extra, second, output, owner_)) return output;
    return value;
}

// Linux XP2 RVA 0x23263c0
bool ArgumentProcessor::TryGetValue(std::string_view name, bool& value) const {
    const auto* arg = FindArgument(name);
    return arg && Parse(arg->value, value);
}

// Linux XP2 RVA 0x2326460
bool ArgumentProcessor::TryGetValue(std::string_view name, Id& value) const {
    const auto* arg = FindArgument(name);
    Id parsed;
    if (!arg || !Parse(arg->value, parsed)) return false;
    value = ProcessNumeric(arg->type, parsed, arg->extra, arg->second_extra);
    return true;
}

// Linux XP2 RVA 0x2326620
bool ArgumentProcessor::TryGetValue(std::string_view name, std::string& value) const {
    const auto* arg = FindArgument(name);
    if (!arg) return false;
    value = arg->value;
    return true;
}

// Linux XP2 RVA 0x2326650
bool ArgumentProcessor::GetBooleanValue(std::string_view name, bool fallback) const {
    bool result;
    return TryGetValue(name, result) ? result : fallback;
}

// Linux XP2 RVA 0x2326690
Id ArgumentProcessor::GetNumericValue(std::string_view name, Id fallback) const {
    Id result;
    return TryGetValue(name, result) ? result : fallback;
}

// Linux XP2 RVA 0x2326720
std::string ArgumentProcessor::GetStringValue(std::string_view name, const std::string& fallback) const {
    const auto* arg = FindArgument(name);
    return arg ? arg->value : fallback;
}

// Linux XP2 RVA 0x2326760
std::string ArgumentProcessor::GetStringValue(std::string_view name, const char* fallback) const {
    const auto* arg = FindArgument(name);
    return arg ? arg->value : fallback ? fallback : "";
}

// Linux XP2 RVA 0x2326ea0
void ArgumentProcessor::Trim(std::string& text) {
    while (!text.empty() && std::isspace(static_cast<unsigned char>(text.back()))) text.pop_back();
    const auto start = std::find_if_not(text.begin(), text.end(),
        [](unsigned char c) { return std::isspace(c); });
    text.erase(text.begin(), start);
}

// Linux XP2 RVA 0x23268a0
void ArgumentProcessor::Tokenize(const std::string& text, std::vector<std::string>& out) {
    auto start = text.find_first_not_of(',');
    while (start != std::string::npos) {
        const auto end = text.find(',', start);
        auto token = text.substr(start, end - start);
        Trim(token);
        out.push_back(std::move(token));
        start = text.find_first_not_of(',', end);
    }
}

namespace {
template<class T, class Parse>
T* ReadValues(const ArgumentDefinition* arg, std::array<T, 32>& out, Parse parse) {
    T* result = out.data();
    if (!arg) return result;
    std::vector<std::string> tokens;
    tokens.reserve(32);
    ArgumentProcessor::Tokenize(arg->value, tokens);
    for (const auto& token : tokens) {
        if (result == out.data() + out.size()) break;
        if (parse(token, *result)) ++result;
    }
    return result;
}
} // namespace

// Linux XP2 RVA 0x23267d0
bool* ArgumentProcessor::GetBooleanValues(std::string_view name, std::array<bool, 32>& out) const {
    return ReadValues(FindArgument(name), out,
        [](const std::string& token, bool& result) { return Parse(token, result); });
}

// Linux XP2 RVA 0x2326b90
Id* ArgumentProcessor::GetNumericValues(std::string_view name, std::array<Id, 32>& out) const {
    const auto* arg = FindArgument(name);
    return ReadValues(arg, out, [&](const std::string& token, Id& result) {
        Id parsed;
        if (!Parse(token, parsed)) return false;
        result = ProcessNumeric(arg->type, parsed, arg->extra, arg->second_extra);
        return true;
    });
}

// Linux XP2 RVA 0x2326cd0
std::string* ArgumentProcessor::GetStringValues(std::string_view name, std::array<std::string, 32>& out) const {
    return ReadValues(FindArgument(name), out, [](const std::string& token, std::string& result) {
        result = token;
        return true;
    });
}

} // namespace c6::modifiers

namespace c6::modifiers {

// XP2 pending 0x2325c10
void ArgumentFunction::Construct() {
    /* XP2 assembly
    0x2325c10: mov    rax,QWORD PTR [rip+0x17eb5b1]        # 3b111c8 <vtable for GameEffects::ArgumentFunction+0xe8ce8>
    0x2325c17: add    rax,0x10
    0x2325c1b: mov    QWORD PTR [rdi],rax
    0x2325c1e: jmp    1f89130 <GameEffects::ArgumentFunction::Add(GameEffects::ArgumentFunction*)@plt>
    */
    ::xp2::unimplemented(0x2325c10);
}

// XP2 pending 0x2325cd0
// XP2 pending 0x233df80
void ArgumentFunction::Destruct() {
    /* XP2 assembly
    0x2325cd0: ud2
    */
    /* XP2 assembly
    0x233df80: push   rax
    0x233df81: mov    rax,QWORD PTR [rip+0x17d3240]        # 3b111c8 <vtable for GameEffects::ArgumentFunction+0xe8ce8>
    0x233df88: add    rax,0x10
    0x233df8c: mov    QWORD PTR [rdi],rax
    0x233df8f: call   1f355a0 <GameEffects::ArgumentFunction::Remove(GameEffects::ArgumentFunction*)@plt>
    0x233df94: pop    rax
    0x233df95: ret
    0x233df96: mov    rdi,rax
    0x233df99: call   1fcd1f0 <__clang_call_terminate>
    */
    ::xp2::unimplemented(0x2325cd0);
}

} // namespace c6::modifiers

namespace c6::modifiers {

// XP2 pending 0x20dd310
// XP2 pending 0x20e0c60
void ArgumentProcessor::Destruct() {
    /* XP2 assembly
    0x20dd310: mov    rax,QWORD PTR [rip+0x1a3b359]        # 3b18670 <vtable for GameEffects::ArgumentProcessor+0x107718>
    0x20dd317: add    rax,0x10
    0x20dd31b: mov    QWORD PTR [rdi],rax
    0x20dd31e: add    rdi,0x10
    0x20dd322: jmp    1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    */
    /* XP2 assembly
    0x20e0c60: push   rbx
    0x20e0c61: mov    rbx,rdi
    0x20e0c64: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20e0c69: mov    rdi,rbx
    0x20e0c6c: pop    rbx
    0x20e0c6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x20dd310);
}

// XP2 pending 0x20dd760
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>">) const {
    /* XP2 assembly
    0x20dd760: push   rbp
    0x20dd761: push   r15
    0x20dd763: push   r14
    0x20dd765: push   r12
    0x20dd767: push   rbx
    0x20dd768: sub    rsp,0x20
    0x20dd76c: mov    r14d,r8d
    0x20dd76f: mov    rbp,rcx
    0x20dd772: xorps  xmm0,xmm0
    0x20dd775: movaps XMMWORD PTR [rsp],xmm0
    0x20dd779: mov    QWORD PTR [rsp+0x10],0x0
    0x20dd782: mov    rcx,rsp
    0x20dd785: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x20dd78a: test   al,al
    0x20dd78c: je     20dd81b
    0x20dd792: mov    rdi,rbp
    0x20dd795: call   1f93850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin() const@plt>
    0x20dd79a: mov    rbx,rax
    0x20dd79d: mov    rdi,rbp
    0x20dd7a0: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x20dd7a5: mov    r12,rax
    0x20dd7a8: cmp    rbx,r12
    0x20dd7ab: je     20dd81b
    0x20dd7ad: mov    r15,rsp
    0x20dd7b0: mov    rdi,QWORD PTR [rbx]
    0x20dd7b3: call   1efa1c0 <GameCore::Definition::District::GetTypeName() const@plt>
    0x20dd7b8: mov    rbp,rax
    0x20dd7bb: mov    rdi,rbp
    0x20dd7be: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20dd7c3: movzx  ecx,BYTE PTR [rsp]
    0x20dd7c7: test   cl,0x1
    0x20dd7ca: je     20dd7e0
    0x20dd7cc: mov    rcx,QWORD PTR [rsp+0x8]
    0x20dd7d1: cmp    rax,rcx
    0x20dd7d4: je     20dd7ea
    0x20dd7d6: jmp    20dd805
    0x20dd7d8: nop    DWORD PTR [rax+rax*1+0x0]
    0x20dd7e0: shr    cl,1
    0x20dd7e2: movzx  ecx,cl
    0x20dd7e5: cmp    rax,rcx
    0x20dd7e8: jne    20dd805
    0x20dd7ea: xor    esi,esi
    0x20dd7ec: mov    rdx,0xffffffffffffffff
    0x20dd7f3: mov    rdi,r15
    0x20dd7f6: mov    rcx,rbp
    0x20dd7f9: mov    r8,rax
    0x20dd7fc: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x20dd801: test   eax,eax
    0x20dd803: je     20dd810
    0x20dd805: add    rbx,0x8
    0x20dd809: cmp    r12,rbx
    0x20dd80c: jne    20dd7b0
    0x20dd80e: jmp    20dd81b
    0x20dd810: mov    rdi,QWORD PTR [rbx]
    0x20dd813: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20dd818: mov    r14d,eax
    0x20dd81b: mov    rdi,rsp
    0x20dd81e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20dd823: mov    eax,r14d
    0x20dd826: add    rsp,0x20
    0x20dd82a: pop    rbx
    0x20dd82b: pop    r12
    0x20dd82d: pop    r14
    0x20dd82f: pop    r15
    0x20dd831: pop    rbp
    0x20dd832: ret
    0x20dd833: jmp    20dd83d
    0x20dd835: mov    rdi,rax
    0x20dd838: call   1fcd1f0 <__clang_call_terminate>
    0x20dd83d: mov    rbx,rax
    0x20dd840: mov    rdi,rsp
    0x20dd843: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20dd848: mov    rdi,rbx
    0x20dd84b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x20dd760);
}

// XP2 pending 0x20dda00
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>">) const {
    /* XP2 assembly
    0x20dda00: push   rbp
    0x20dda01: push   r15
    0x20dda03: push   r14
    0x20dda05: push   r12
    0x20dda07: push   rbx
    0x20dda08: sub    rsp,0x20
    0x20dda0c: mov    r14d,r8d
    0x20dda0f: mov    rbp,rcx
    0x20dda12: xorps  xmm0,xmm0
    0x20dda15: movaps XMMWORD PTR [rsp],xmm0
    0x20dda19: mov    QWORD PTR [rsp+0x10],0x0
    0x20dda22: mov    rcx,rsp
    0x20dda25: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x20dda2a: test   al,al
    0x20dda2c: je     20ddabb
    0x20dda32: mov    rdi,rbp
    0x20dda35: call   1eb91c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::begin() const@plt>
    0x20dda3a: mov    rbx,rax
    0x20dda3d: mov    rdi,rbp
    0x20dda40: call   1e848a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::end() const@plt>
    0x20dda45: mov    r12,rax
    0x20dda48: cmp    rbx,r12
    0x20dda4b: je     20ddabb
    0x20dda4d: mov    r15,rsp
    0x20dda50: mov    rdi,QWORD PTR [rbx]
    0x20dda53: call   1f0a1c0 <GameCore::Definition::Era::GetTypeName() const@plt>
    0x20dda58: mov    rbp,rax
    0x20dda5b: mov    rdi,rbp
    0x20dda5e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20dda63: movzx  ecx,BYTE PTR [rsp]
    0x20dda67: test   cl,0x1
    0x20dda6a: je     20dda80
    0x20dda6c: mov    rcx,QWORD PTR [rsp+0x8]
    0x20dda71: cmp    rax,rcx
    0x20dda74: je     20dda8a
    0x20dda76: jmp    20ddaa5
    0x20dda78: nop    DWORD PTR [rax+rax*1+0x0]
    0x20dda80: shr    cl,1
    0x20dda82: movzx  ecx,cl
    0x20dda85: cmp    rax,rcx
    0x20dda88: jne    20ddaa5
    0x20dda8a: xor    esi,esi
    0x20dda8c: mov    rdx,0xffffffffffffffff
    0x20dda93: mov    rdi,r15
    0x20dda96: mov    rcx,rbp
    0x20dda99: mov    r8,rax
    0x20dda9c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x20ddaa1: test   eax,eax
    0x20ddaa3: je     20ddab0
    0x20ddaa5: add    rbx,0x8
    0x20ddaa9: cmp    r12,rbx
    0x20ddaac: jne    20dda50
    0x20ddaae: jmp    20ddabb
    0x20ddab0: mov    rdi,QWORD PTR [rbx]
    0x20ddab3: call   1f83f90 <GameCore::Definition::Era::GetCollectionIndex() const@plt>
    0x20ddab8: mov    r14d,eax
    0x20ddabb: mov    rdi,rsp
    0x20ddabe: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ddac3: mov    eax,r14d
    0x20ddac6: add    rsp,0x20
    0x20ddaca: pop    rbx
    0x20ddacb: pop    r12
    0x20ddacd: pop    r14
    0x20ddacf: pop    r15
    0x20ddad1: pop    rbp
    0x20ddad2: ret
    0x20ddad3: jmp    20ddadd
    0x20ddad5: mov    rdi,rax
    0x20ddad8: call   1fcd1f0 <__clang_call_terminate>
    0x20ddadd: mov    rbx,rax
    0x20ddae0: mov    rdi,rsp
    0x20ddae3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ddae8: mov    rdi,rbx
    0x20ddaeb: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x20dda00);
}

// XP2 pending 0x20de040
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>">) const {
    /* XP2 assembly
    0x20de040: push   rbp
    0x20de041: push   r15
    0x20de043: push   r14
    0x20de045: push   r12
    0x20de047: push   rbx
    0x20de048: sub    rsp,0x20
    0x20de04c: mov    r14d,r8d
    0x20de04f: mov    rbp,rcx
    0x20de052: xorps  xmm0,xmm0
    0x20de055: movaps XMMWORD PTR [rsp],xmm0
    0x20de059: mov    QWORD PTR [rsp+0x10],0x0
    0x20de062: mov    rcx,rsp
    0x20de065: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x20de06a: test   al,al
    0x20de06c: je     20de0fb
    0x20de072: mov    rdi,rbp
    0x20de075: call   1e93760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::begin() const@plt>
    0x20de07a: mov    rbx,rax
    0x20de07d: mov    rdi,rbp
    0x20de080: call   1e7ad50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::end() const@plt>
    0x20de085: mov    r12,rax
    0x20de088: cmp    rbx,r12
    0x20de08b: je     20de0fb
    0x20de08d: mov    r15,rsp
    0x20de090: mov    rdi,QWORD PTR [rbx]
    0x20de093: call   1eda950 <GameCore::Definition::GreatWorkObjectType::GetTypeName() const@plt>
    0x20de098: mov    rbp,rax
    0x20de09b: mov    rdi,rbp
    0x20de09e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20de0a3: movzx  ecx,BYTE PTR [rsp]
    0x20de0a7: test   cl,0x1
    0x20de0aa: je     20de0c0
    0x20de0ac: mov    rcx,QWORD PTR [rsp+0x8]
    0x20de0b1: cmp    rax,rcx
    0x20de0b4: je     20de0ca
    0x20de0b6: jmp    20de0e5
    0x20de0b8: nop    DWORD PTR [rax+rax*1+0x0]
    0x20de0c0: shr    cl,1
    0x20de0c2: movzx  ecx,cl
    0x20de0c5: cmp    rax,rcx
    0x20de0c8: jne    20de0e5
    0x20de0ca: xor    esi,esi
    0x20de0cc: mov    rdx,0xffffffffffffffff
    0x20de0d3: mov    rdi,r15
    0x20de0d6: mov    rcx,rbp
    0x20de0d9: mov    r8,rax
    0x20de0dc: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x20de0e1: test   eax,eax
    0x20de0e3: je     20de0f0
    0x20de0e5: add    rbx,0x8
    0x20de0e9: cmp    r12,rbx
    0x20de0ec: jne    20de090
    0x20de0ee: jmp    20de0fb
    0x20de0f0: mov    rdi,QWORD PTR [rbx]
    0x20de0f3: call   1e7abc0 <GameCore::Definition::GreatWorkObjectType::GetCollectionIndex() const@plt>
    0x20de0f8: mov    r14d,eax
    0x20de0fb: mov    rdi,rsp
    0x20de0fe: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20de103: mov    eax,r14d
    0x20de106: add    rsp,0x20
    0x20de10a: pop    rbx
    0x20de10b: pop    r12
    0x20de10d: pop    r14
    0x20de10f: pop    r15
    0x20de111: pop    rbp
    0x20de112: ret
    0x20de113: jmp    20de11d
    0x20de115: mov    rdi,rax
    0x20de118: call   1fcd1f0 <__clang_call_terminate>
    0x20de11d: mov    rbx,rax
    0x20de120: mov    rdi,rsp
    0x20de123: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20de128: mov    rdi,rbx
    0x20de12b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x20de040);
}

// XP2 pending 0x20de200
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>">) const {
    /* XP2 assembly
    0x20de200: push   rbp
    0x20de201: push   r15
    0x20de203: push   r14
    0x20de205: push   r12
    0x20de207: push   rbx
    0x20de208: sub    rsp,0x20
    0x20de20c: mov    r14d,r8d
    0x20de20f: mov    rbp,rcx
    0x20de212: xorps  xmm0,xmm0
    0x20de215: movaps XMMWORD PTR [rsp],xmm0
    0x20de219: mov    QWORD PTR [rsp+0x10],0x0
    0x20de222: mov    rcx,rsp
    0x20de225: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x20de22a: test   al,al
    0x20de22c: je     20de2bb
    0x20de232: mov    rdi,rbp
    0x20de235: call   1e14930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::begin() const@plt>
    0x20de23a: mov    rbx,rax
    0x20de23d: mov    rdi,rbp
    0x20de240: call   1e2c7e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::end() const@plt>
    0x20de245: mov    r12,rax
    0x20de248: cmp    rbx,r12
    0x20de24b: je     20de2bb
    0x20de24d: mov    r15,rsp
    0x20de250: mov    rdi,QWORD PTR [rbx]
    0x20de253: call   1f625a0 <GameCore::Definition::Project::GetTypeName() const@plt>
    0x20de258: mov    rbp,rax
    0x20de25b: mov    rdi,rbp
    0x20de25e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20de263: movzx  ecx,BYTE PTR [rsp]
    0x20de267: test   cl,0x1
    0x20de26a: je     20de280
    0x20de26c: mov    rcx,QWORD PTR [rsp+0x8]
    0x20de271: cmp    rax,rcx
    0x20de274: je     20de28a
    0x20de276: jmp    20de2a5
    0x20de278: nop    DWORD PTR [rax+rax*1+0x0]
    0x20de280: shr    cl,1
    0x20de282: movzx  ecx,cl
    0x20de285: cmp    rax,rcx
    0x20de288: jne    20de2a5
    0x20de28a: xor    esi,esi
    0x20de28c: mov    rdx,0xffffffffffffffff
    0x20de293: mov    rdi,r15
    0x20de296: mov    rcx,rbp
    0x20de299: mov    r8,rax
    0x20de29c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x20de2a1: test   eax,eax
    0x20de2a3: je     20de2b0
    0x20de2a5: add    rbx,0x8
    0x20de2a9: cmp    r12,rbx
    0x20de2ac: jne    20de250
    0x20de2ae: jmp    20de2bb
    0x20de2b0: mov    rdi,QWORD PTR [rbx]
    0x20de2b3: call   1e54a70 <GameCore::Definition::Project::GetCollectionIndex() const@plt>
    0x20de2b8: mov    r14d,eax
    0x20de2bb: mov    rdi,rsp
    0x20de2be: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20de2c3: mov    eax,r14d
    0x20de2c6: add    rsp,0x20
    0x20de2ca: pop    rbx
    0x20de2cb: pop    r12
    0x20de2cd: pop    r14
    0x20de2cf: pop    r15
    0x20de2d1: pop    rbp
    0x20de2d2: ret
    0x20de2d3: jmp    20de2dd
    0x20de2d5: mov    rdi,rax
    0x20de2d8: call   1fcd1f0 <__clang_call_terminate>
    0x20de2dd: mov    rbx,rax
    0x20de2e0: mov    rdi,rsp
    0x20de2e3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20de2e8: mov    rdi,rbx
    0x20de2eb: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x20de200);
}

// XP2 pending 0x20de4a0
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>">) const {
    /* XP2 assembly
    0x20de4a0: push   rbp
    0x20de4a1: push   r15
    0x20de4a3: push   r14
    0x20de4a5: push   r12
    0x20de4a7: push   rbx
    0x20de4a8: sub    rsp,0x20
    0x20de4ac: mov    r14d,r8d
    0x20de4af: mov    rbp,rcx
    0x20de4b2: xorps  xmm0,xmm0
    0x20de4b5: movaps XMMWORD PTR [rsp],xmm0
    0x20de4b9: mov    QWORD PTR [rsp+0x10],0x0
    0x20de4c2: mov    rcx,rsp
    0x20de4c5: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x20de4ca: test   al,al
    0x20de4cc: je     20de55b
    0x20de4d2: mov    rdi,rbp
    0x20de4d5: call   1e21bd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::begin() const@plt>
    0x20de4da: mov    rbx,rax
    0x20de4dd: mov    rdi,rbp
    0x20de4e0: call   1e37620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::end() const@plt>
    0x20de4e5: mov    r12,rax
    0x20de4e8: cmp    rbx,r12
    0x20de4eb: je     20de55b
    0x20de4ed: mov    r15,rsp
    0x20de4f0: mov    rdi,QWORD PTR [rbx]
    0x20de4f3: call   1e349c0 <GameCore::Definition::GreatPersonClass::GetTypeName() const@plt>
    0x20de4f8: mov    rbp,rax
    0x20de4fb: mov    rdi,rbp
    0x20de4fe: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20de503: movzx  ecx,BYTE PTR [rsp]
    0x20de507: test   cl,0x1
    0x20de50a: je     20de520
    0x20de50c: mov    rcx,QWORD PTR [rsp+0x8]
    0x20de511: cmp    rax,rcx
    0x20de514: je     20de52a
    0x20de516: jmp    20de545
    0x20de518: nop    DWORD PTR [rax+rax*1+0x0]
    0x20de520: shr    cl,1
    0x20de522: movzx  ecx,cl
    0x20de525: cmp    rax,rcx
    0x20de528: jne    20de545
    0x20de52a: xor    esi,esi
    0x20de52c: mov    rdx,0xffffffffffffffff
    0x20de533: mov    rdi,r15
    0x20de536: mov    rcx,rbp
    0x20de539: mov    r8,rax
    0x20de53c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x20de541: test   eax,eax
    0x20de543: je     20de550
    0x20de545: add    rbx,0x8
    0x20de549: cmp    r12,rbx
    0x20de54c: jne    20de4f0
    0x20de54e: jmp    20de55b
    0x20de550: mov    rdi,QWORD PTR [rbx]
    0x20de553: call   1e0b030 <GameCore::Definition::GreatPersonClass::GetCollectionIndex() const@plt>
    0x20de558: mov    r14d,eax
    0x20de55b: mov    rdi,rsp
    0x20de55e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20de563: mov    eax,r14d
    0x20de566: add    rsp,0x20
    0x20de56a: pop    rbx
    0x20de56b: pop    r12
    0x20de56d: pop    r14
    0x20de56f: pop    r15
    0x20de571: pop    rbp
    0x20de572: ret
    0x20de573: jmp    20de57d
    0x20de575: mov    rdi,rax
    0x20de578: call   1fcd1f0 <__clang_call_terminate>
    0x20de57d: mov    rbx,rax
    0x20de580: mov    rdi,rsp
    0x20de583: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20de588: mov    rdi,rbx
    0x20de58b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x20de4a0);
}

// XP2 pending 0x20de760
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>">) const {
    /* XP2 assembly
    0x20de760: push   rbp
    0x20de761: push   r15
    0x20de763: push   r14
    0x20de765: push   r12
    0x20de767: push   rbx
    0x20de768: sub    rsp,0x20
    0x20de76c: mov    r14d,r8d
    0x20de76f: mov    rbp,rcx
    0x20de772: xorps  xmm0,xmm0
    0x20de775: movaps XMMWORD PTR [rsp],xmm0
    0x20de779: mov    QWORD PTR [rsp+0x10],0x0
    0x20de782: mov    rcx,rsp
    0x20de785: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x20de78a: test   al,al
    0x20de78c: je     20de81b
    0x20de792: mov    rdi,rbp
    0x20de795: call   1e80fa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::begin() const@plt>
    0x20de79a: mov    rbx,rax
    0x20de79d: mov    rdi,rbp
    0x20de7a0: call   1e128f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::end() const@plt>
    0x20de7a5: mov    r12,rax
    0x20de7a8: cmp    rbx,r12
    0x20de7ab: je     20de81b
    0x20de7ad: mov    r15,rsp
    0x20de7b0: mov    rdi,QWORD PTR [rbx]
    0x20de7b3: call   1f535f0 <GameCore::Definition::GovernmentSlot::GetTypeName() const@plt>
    0x20de7b8: mov    rbp,rax
    0x20de7bb: mov    rdi,rbp
    0x20de7be: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20de7c3: movzx  ecx,BYTE PTR [rsp]
    0x20de7c7: test   cl,0x1
    0x20de7ca: je     20de7e0
    0x20de7cc: mov    rcx,QWORD PTR [rsp+0x8]
    0x20de7d1: cmp    rax,rcx
    0x20de7d4: je     20de7ea
    0x20de7d6: jmp    20de805
    0x20de7d8: nop    DWORD PTR [rax+rax*1+0x0]
    0x20de7e0: shr    cl,1
    0x20de7e2: movzx  ecx,cl
    0x20de7e5: cmp    rax,rcx
    0x20de7e8: jne    20de805
    0x20de7ea: xor    esi,esi
    0x20de7ec: mov    rdx,0xffffffffffffffff
    0x20de7f3: mov    rdi,r15
    0x20de7f6: mov    rcx,rbp
    0x20de7f9: mov    r8,rax
    0x20de7fc: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x20de801: test   eax,eax
    0x20de803: je     20de810
    0x20de805: add    rbx,0x8
    0x20de809: cmp    r12,rbx
    0x20de80c: jne    20de7b0
    0x20de80e: jmp    20de81b
    0x20de810: mov    rdi,QWORD PTR [rbx]
    0x20de813: call   1e31510 <GameCore::Definition::GovernmentSlot::GetCollectionIndex() const@plt>
    0x20de818: mov    r14d,eax
    0x20de81b: mov    rdi,rsp
    0x20de81e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20de823: mov    eax,r14d
    0x20de826: add    rsp,0x20
    0x20de82a: pop    rbx
    0x20de82b: pop    r12
    0x20de82d: pop    r14
    0x20de82f: pop    r15
    0x20de831: pop    rbp
    0x20de832: ret
    0x20de833: jmp    20de83d
    0x20de835: mov    rdi,rax
    0x20de838: call   1fcd1f0 <__clang_call_terminate>
    0x20de83d: mov    rbx,rax
    0x20de840: mov    rdi,rsp
    0x20de843: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20de848: mov    rdi,rbx
    0x20de84b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x20de760);
}

// XP2 pending 0x20deff0
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>">) const {
    /* XP2 assembly
    0x20deff0: push   rbp
    0x20deff1: push   r15
    0x20deff3: push   r14
    0x20deff5: push   r12
    0x20deff7: push   rbx
    0x20deff8: sub    rsp,0x20
    0x20deffc: mov    r14d,r8d
    0x20defff: mov    rbp,rcx
    0x20df002: xorps  xmm0,xmm0
    0x20df005: movaps XMMWORD PTR [rsp],xmm0
    0x20df009: mov    QWORD PTR [rsp+0x10],0x0
    0x20df012: mov    rcx,rsp
    0x20df015: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x20df01a: test   al,al
    0x20df01c: je     20df0ab
    0x20df022: mov    rdi,rbp
    0x20df025: call   1e32220 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::begin() const@plt>
    0x20df02a: mov    rbx,rax
    0x20df02d: mov    rdi,rbp
    0x20df030: call   1efbe00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::end() const@plt>
    0x20df035: mov    r12,rax
    0x20df038: cmp    rbx,r12
    0x20df03b: je     20df0ab
    0x20df03d: mov    r15,rsp
    0x20df040: mov    rdi,QWORD PTR [rbx]
    0x20df043: call   1ed4570 <GameCore::Definition::UnitPromotionClass::GetTypeName() const@plt>
    0x20df048: mov    rbp,rax
    0x20df04b: mov    rdi,rbp
    0x20df04e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20df053: movzx  ecx,BYTE PTR [rsp]
    0x20df057: test   cl,0x1
    0x20df05a: je     20df070
    0x20df05c: mov    rcx,QWORD PTR [rsp+0x8]
    0x20df061: cmp    rax,rcx
    0x20df064: je     20df07a
    0x20df066: jmp    20df095
    0x20df068: nop    DWORD PTR [rax+rax*1+0x0]
    0x20df070: shr    cl,1
    0x20df072: movzx  ecx,cl
    0x20df075: cmp    rax,rcx
    0x20df078: jne    20df095
    0x20df07a: xor    esi,esi
    0x20df07c: mov    rdx,0xffffffffffffffff
    0x20df083: mov    rdi,r15
    0x20df086: mov    rcx,rbp
    0x20df089: mov    r8,rax
    0x20df08c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x20df091: test   eax,eax
    0x20df093: je     20df0a0
    0x20df095: add    rbx,0x8
    0x20df099: cmp    r12,rbx
    0x20df09c: jne    20df040
    0x20df09e: jmp    20df0ab
    0x20df0a0: mov    rdi,QWORD PTR [rbx]
    0x20df0a3: call   1eb23e0 <GameCore::Definition::UnitPromotionClass::GetCollectionIndex() const@plt>
    0x20df0a8: mov    r14d,eax
    0x20df0ab: mov    rdi,rsp
    0x20df0ae: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20df0b3: mov    eax,r14d
    0x20df0b6: add    rsp,0x20
    0x20df0ba: pop    rbx
    0x20df0bb: pop    r12
    0x20df0bd: pop    r14
    0x20df0bf: pop    r15
    0x20df0c1: pop    rbp
    0x20df0c2: ret
    0x20df0c3: jmp    20df0cd
    0x20df0c5: mov    rdi,rax
    0x20df0c8: call   1fcd1f0 <__clang_call_terminate>
    0x20df0cd: mov    rbx,rax
    0x20df0d0: mov    rdi,rsp
    0x20df0d3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20df0d8: mov    rdi,rbx
    0x20df0db: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x20deff0);
}

// XP2 pending 0x20df220
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>">) const {
    /* XP2 assembly
    0x20df220: push   rbp
    0x20df221: push   r15
    0x20df223: push   r14
    0x20df225: push   r12
    0x20df227: push   rbx
    0x20df228: sub    rsp,0x20
    0x20df22c: mov    r14d,r8d
    0x20df22f: mov    rbp,rcx
    0x20df232: xorps  xmm0,xmm0
    0x20df235: movaps XMMWORD PTR [rsp],xmm0
    0x20df239: mov    QWORD PTR [rsp+0x10],0x0
    0x20df242: mov    rcx,rsp
    0x20df245: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x20df24a: test   al,al
    0x20df24c: je     20df2db
    0x20df252: mov    rdi,rbp
    0x20df255: call   1f11820 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::begin() const@plt>
    0x20df25a: mov    rbx,rax
    0x20df25d: mov    rdi,rbp
    0x20df260: call   1f32bd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::end() const@plt>
    0x20df265: mov    r12,rax
    0x20df268: cmp    rbx,r12
    0x20df26b: je     20df2db
    0x20df26d: mov    r15,rsp
    0x20df270: mov    rdi,QWORD PTR [rbx]
    0x20df273: call   1f241c0 <GameCore::Definition::Terrain::GetTypeName() const@plt>
    0x20df278: mov    rbp,rax
    0x20df27b: mov    rdi,rbp
    0x20df27e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20df283: movzx  ecx,BYTE PTR [rsp]
    0x20df287: test   cl,0x1
    0x20df28a: je     20df2a0
    0x20df28c: mov    rcx,QWORD PTR [rsp+0x8]
    0x20df291: cmp    rax,rcx
    0x20df294: je     20df2aa
    0x20df296: jmp    20df2c5
    0x20df298: nop    DWORD PTR [rax+rax*1+0x0]
    0x20df2a0: shr    cl,1
    0x20df2a2: movzx  ecx,cl
    0x20df2a5: cmp    rax,rcx
    0x20df2a8: jne    20df2c5
    0x20df2aa: xor    esi,esi
    0x20df2ac: mov    rdx,0xffffffffffffffff
    0x20df2b3: mov    rdi,r15
    0x20df2b6: mov    rcx,rbp
    0x20df2b9: mov    r8,rax
    0x20df2bc: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x20df2c1: test   eax,eax
    0x20df2c3: je     20df2d0
    0x20df2c5: add    rbx,0x8
    0x20df2c9: cmp    r12,rbx
    0x20df2cc: jne    20df270
    0x20df2ce: jmp    20df2db
    0x20df2d0: mov    rdi,QWORD PTR [rbx]
    0x20df2d3: call   1f02b10 <GameCore::Definition::Terrain::GetCollectionIndex() const@plt>
    0x20df2d8: mov    r14d,eax
    0x20df2db: mov    rdi,rsp
    0x20df2de: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20df2e3: mov    eax,r14d
    0x20df2e6: add    rsp,0x20
    0x20df2ea: pop    rbx
    0x20df2eb: pop    r12
    0x20df2ed: pop    r14
    0x20df2ef: pop    r15
    0x20df2f1: pop    rbp
    0x20df2f2: ret
    0x20df2f3: jmp    20df2fd
    0x20df2f5: mov    rdi,rax
    0x20df2f8: call   1fcd1f0 <__clang_call_terminate>
    0x20df2fd: mov    rbx,rax
    0x20df300: mov    rdi,rsp
    0x20df303: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20df308: mov    rdi,rbx
    0x20df30b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x20df220);
}

// XP2 pending 0x20df410
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>">) const {
    /* XP2 assembly
    0x20df410: push   rbp
    0x20df411: push   r15
    0x20df413: push   r14
    0x20df415: push   r12
    0x20df417: push   rbx
    0x20df418: sub    rsp,0x20
    0x20df41c: mov    r14d,r8d
    0x20df41f: mov    rbp,rcx
    0x20df422: xorps  xmm0,xmm0
    0x20df425: movaps XMMWORD PTR [rsp],xmm0
    0x20df429: mov    QWORD PTR [rsp+0x10],0x0
    0x20df432: mov    rcx,rsp
    0x20df435: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x20df43a: test   al,al
    0x20df43c: je     20df4cb
    0x20df442: mov    rdi,rbp
    0x20df445: call   1eed9c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::begin() const@plt>
    0x20df44a: mov    rbx,rax
    0x20df44d: mov    rdi,rbp
    0x20df450: call   1ec8430 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::end() const@plt>
    0x20df455: mov    r12,rax
    0x20df458: cmp    rbx,r12
    0x20df45b: je     20df4cb
    0x20df45d: mov    r15,rsp
    0x20df460: mov    rdi,QWORD PTR [rbx]
    0x20df463: call   1f2ecd0 <GameCore::Definition::WMD::GetTypeName() const@plt>
    0x20df468: mov    rbp,rax
    0x20df46b: mov    rdi,rbp
    0x20df46e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20df473: movzx  ecx,BYTE PTR [rsp]
    0x20df477: test   cl,0x1
    0x20df47a: je     20df490
    0x20df47c: mov    rcx,QWORD PTR [rsp+0x8]
    0x20df481: cmp    rax,rcx
    0x20df484: je     20df49a
    0x20df486: jmp    20df4b5
    0x20df488: nop    DWORD PTR [rax+rax*1+0x0]
    0x20df490: shr    cl,1
    0x20df492: movzx  ecx,cl
    0x20df495: cmp    rax,rcx
    0x20df498: jne    20df4b5
    0x20df49a: xor    esi,esi
    0x20df49c: mov    rdx,0xffffffffffffffff
    0x20df4a3: mov    rdi,r15
    0x20df4a6: mov    rcx,rbp
    0x20df4a9: mov    r8,rax
    0x20df4ac: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x20df4b1: test   eax,eax
    0x20df4b3: je     20df4c0
    0x20df4b5: add    rbx,0x8
    0x20df4b9: cmp    r12,rbx
    0x20df4bc: jne    20df460
    0x20df4be: jmp    20df4cb
    0x20df4c0: mov    rdi,QWORD PTR [rbx]
    0x20df4c3: call   1e16ef0 <GameCore::Definition::WMD::GetCollectionIndex() const@plt>
    0x20df4c8: mov    r14d,eax
    0x20df4cb: mov    rdi,rsp
    0x20df4ce: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20df4d3: mov    eax,r14d
    0x20df4d6: add    rsp,0x20
    0x20df4da: pop    rbx
    0x20df4db: pop    r12
    0x20df4dd: pop    r14
    0x20df4df: pop    r15
    0x20df4e1: pop    rbp
    0x20df4e2: ret
    0x20df4e3: jmp    20df4ed
    0x20df4e5: mov    rdi,rax
    0x20df4e8: call   1fcd1f0 <__clang_call_terminate>
    0x20df4ed: mov    rbx,rax
    0x20df4f0: mov    rdi,rsp
    0x20df4f3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20df4f8: mov    rdi,rbx
    0x20df4fb: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x20df410);
}

// XP2 pending 0x20df860
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>">) const {
    /* XP2 assembly
    0x20df860: push   rbp
    0x20df861: push   r15
    0x20df863: push   r14
    0x20df865: push   r12
    0x20df867: push   rbx
    0x20df868: sub    rsp,0x20
    0x20df86c: mov    r14d,r8d
    0x20df86f: mov    rbp,rcx
    0x20df872: xorps  xmm0,xmm0
    0x20df875: movaps XMMWORD PTR [rsp],xmm0
    0x20df879: mov    QWORD PTR [rsp+0x10],0x0
    0x20df882: mov    rcx,rsp
    0x20df885: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x20df88a: test   al,al
    0x20df88c: je     20df91b
    0x20df892: mov    rdi,rbp
    0x20df895: call   1e39800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::begin() const@plt>
    0x20df89a: mov    rbx,rax
    0x20df89d: mov    rdi,rbp
    0x20df8a0: call   1ebac70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::end() const@plt>
    0x20df8a5: mov    r12,rax
    0x20df8a8: cmp    rbx,r12
    0x20df8ab: je     20df91b
    0x20df8ad: mov    r15,rsp
    0x20df8b0: mov    rdi,QWORD PTR [rbx]
    0x20df8b3: call   1ec2300 <GameCore::Definition::HeroClass::GetTypeName() const@plt>
    0x20df8b8: mov    rbp,rax
    0x20df8bb: mov    rdi,rbp
    0x20df8be: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20df8c3: movzx  ecx,BYTE PTR [rsp]
    0x20df8c7: test   cl,0x1
    0x20df8ca: je     20df8e0
    0x20df8cc: mov    rcx,QWORD PTR [rsp+0x8]
    0x20df8d1: cmp    rax,rcx
    0x20df8d4: je     20df8ea
    0x20df8d6: jmp    20df905
    0x20df8d8: nop    DWORD PTR [rax+rax*1+0x0]
    0x20df8e0: shr    cl,1
    0x20df8e2: movzx  ecx,cl
    0x20df8e5: cmp    rax,rcx
    0x20df8e8: jne    20df905
    0x20df8ea: xor    esi,esi
    0x20df8ec: mov    rdx,0xffffffffffffffff
    0x20df8f3: mov    rdi,r15
    0x20df8f6: mov    rcx,rbp
    0x20df8f9: mov    r8,rax
    0x20df8fc: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x20df901: test   eax,eax
    0x20df903: je     20df910
    0x20df905: add    rbx,0x8
    0x20df909: cmp    r12,rbx
    0x20df90c: jne    20df8b0
    0x20df90e: jmp    20df91b
    0x20df910: mov    rdi,QWORD PTR [rbx]
    0x20df913: call   1f87570 <GameCore::Definition::HeroClass::GetCollectionIndex() const@plt>
    0x20df918: mov    r14d,eax
    0x20df91b: mov    rdi,rsp
    0x20df91e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20df923: mov    eax,r14d
    0x20df926: add    rsp,0x20
    0x20df92a: pop    rbx
    0x20df92b: pop    r12
    0x20df92d: pop    r14
    0x20df92f: pop    r15
    0x20df931: pop    rbp
    0x20df932: ret
    0x20df933: jmp    20df93d
    0x20df935: mov    rdi,rax
    0x20df938: call   1fcd1f0 <__clang_call_terminate>
    0x20df93d: mov    rbx,rax
    0x20df940: mov    rdi,rsp
    0x20df943: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20df948: mov    rdi,rbx
    0x20df94b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x20df860);
}

// XP2 pending 0x20dfa60
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>">) const {
    /* XP2 assembly
    0x20dfa60: push   rbp
    0x20dfa61: push   r15
    0x20dfa63: push   r14
    0x20dfa65: push   r12
    0x20dfa67: push   rbx
    0x20dfa68: sub    rsp,0x20
    0x20dfa6c: mov    r14d,r8d
    0x20dfa6f: mov    rbp,rcx
    0x20dfa72: xorps  xmm0,xmm0
    0x20dfa75: movaps XMMWORD PTR [rsp],xmm0
    0x20dfa79: mov    QWORD PTR [rsp+0x10],0x0
    0x20dfa82: mov    rcx,rsp
    0x20dfa85: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x20dfa8a: test   al,al
    0x20dfa8c: je     20dfb1b
    0x20dfa92: mov    rdi,rbp
    0x20dfa95: call   1e8f190 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::begin() const@plt>
    0x20dfa9a: mov    rbx,rax
    0x20dfa9d: mov    rdi,rbp
    0x20dfaa0: call   1ebb5f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::end() const@plt>
    0x20dfaa5: mov    r12,rax
    0x20dfaa8: cmp    rbx,r12
    0x20dfaab: je     20dfb1b
    0x20dfaad: mov    r15,rsp
    0x20dfab0: mov    rdi,QWORD PTR [rbx]
    0x20dfab3: call   1efe5d0 <GameCore::Definition::UnitAbility::GetTypeName() const@plt>
    0x20dfab8: mov    rbp,rax
    0x20dfabb: mov    rdi,rbp
    0x20dfabe: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20dfac3: movzx  ecx,BYTE PTR [rsp]
    0x20dfac7: test   cl,0x1
    0x20dfaca: je     20dfae0
    0x20dfacc: mov    rcx,QWORD PTR [rsp+0x8]
    0x20dfad1: cmp    rax,rcx
    0x20dfad4: je     20dfaea
    0x20dfad6: jmp    20dfb05
    0x20dfad8: nop    DWORD PTR [rax+rax*1+0x0]
    0x20dfae0: shr    cl,1
    0x20dfae2: movzx  ecx,cl
    0x20dfae5: cmp    rax,rcx
    0x20dfae8: jne    20dfb05
    0x20dfaea: xor    esi,esi
    0x20dfaec: mov    rdx,0xffffffffffffffff
    0x20dfaf3: mov    rdi,r15
    0x20dfaf6: mov    rcx,rbp
    0x20dfaf9: mov    r8,rax
    0x20dfafc: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x20dfb01: test   eax,eax
    0x20dfb03: je     20dfb10
    0x20dfb05: add    rbx,0x8
    0x20dfb09: cmp    r12,rbx
    0x20dfb0c: jne    20dfab0
    0x20dfb0e: jmp    20dfb1b
    0x20dfb10: mov    rdi,QWORD PTR [rbx]
    0x20dfb13: call   1ee1b20 <GameCore::Definition::UnitAbility::GetCollectionIndex() const@plt>
    0x20dfb18: mov    r14d,eax
    0x20dfb1b: mov    rdi,rsp
    0x20dfb1e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20dfb23: mov    eax,r14d
    0x20dfb26: add    rsp,0x20
    0x20dfb2a: pop    rbx
    0x20dfb2b: pop    r12
    0x20dfb2d: pop    r14
    0x20dfb2f: pop    r15
    0x20dfb31: pop    rbp
    0x20dfb32: ret
    0x20dfb33: jmp    20dfb3d
    0x20dfb35: mov    rdi,rax
    0x20dfb38: call   1fcd1f0 <__clang_call_terminate>
    0x20dfb3d: mov    rbx,rax
    0x20dfb40: mov    rdi,rsp
    0x20dfb43: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20dfb48: mov    rdi,rbx
    0x20dfb4b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x20dfa60);
}

// XP2 pending 0x20e09b0
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>">) const {
    /* XP2 assembly
    0x20e09b0: push   rbp
    0x20e09b1: push   r15
    0x20e09b3: push   r14
    0x20e09b5: push   r12
    0x20e09b7: push   rbx
    0x20e09b8: sub    rsp,0x20
    0x20e09bc: mov    r14d,r8d
    0x20e09bf: mov    rbp,rcx
    0x20e09c2: xorps  xmm0,xmm0
    0x20e09c5: movaps XMMWORD PTR [rsp],xmm0
    0x20e09c9: mov    QWORD PTR [rsp+0x10],0x0
    0x20e09d2: mov    rcx,rsp
    0x20e09d5: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x20e09da: test   al,al
    0x20e09dc: je     20e0a6b
    0x20e09e2: mov    rdi,rbp
    0x20e09e5: call   1ef81a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::begin() const@plt>
    0x20e09ea: mov    rbx,rax
    0x20e09ed: mov    rdi,rbp
    0x20e09f0: call   1f93be0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::end() const@plt>
    0x20e09f5: mov    r12,rax
    0x20e09f8: cmp    rbx,r12
    0x20e09fb: je     20e0a6b
    0x20e09fd: mov    r15,rsp
    0x20e0a00: mov    rdi,QWORD PTR [rbx]
    0x20e0a03: call   1ef7370 <GameCore::Definition::UnitOperation::GetTypeName() const@plt>
    0x20e0a08: mov    rbp,rax
    0x20e0a0b: mov    rdi,rbp
    0x20e0a0e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20e0a13: movzx  ecx,BYTE PTR [rsp]
    0x20e0a17: test   cl,0x1
    0x20e0a1a: je     20e0a30
    0x20e0a1c: mov    rcx,QWORD PTR [rsp+0x8]
    0x20e0a21: cmp    rax,rcx
    0x20e0a24: je     20e0a3a
    0x20e0a26: jmp    20e0a55
    0x20e0a28: nop    DWORD PTR [rax+rax*1+0x0]
    0x20e0a30: shr    cl,1
    0x20e0a32: movzx  ecx,cl
    0x20e0a35: cmp    rax,rcx
    0x20e0a38: jne    20e0a55
    0x20e0a3a: xor    esi,esi
    0x20e0a3c: mov    rdx,0xffffffffffffffff
    0x20e0a43: mov    rdi,r15
    0x20e0a46: mov    rcx,rbp
    0x20e0a49: mov    r8,rax
    0x20e0a4c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x20e0a51: test   eax,eax
    0x20e0a53: je     20e0a60
    0x20e0a55: add    rbx,0x8
    0x20e0a59: cmp    r12,rbx
    0x20e0a5c: jne    20e0a00
    0x20e0a5e: jmp    20e0a6b
    0x20e0a60: mov    rdi,QWORD PTR [rbx]
    0x20e0a63: call   1ebadd0 <GameCore::Definition::UnitOperation::GetCollectionIndex() const@plt>
    0x20e0a68: mov    r14d,eax
    0x20e0a6b: mov    rdi,rsp
    0x20e0a6e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20e0a73: mov    eax,r14d
    0x20e0a76: add    rsp,0x20
    0x20e0a7a: pop    rbx
    0x20e0a7b: pop    r12
    0x20e0a7d: pop    r14
    0x20e0a7f: pop    r15
    0x20e0a81: pop    rbp
    0x20e0a82: ret
    0x20e0a83: jmp    20e0a8d
    0x20e0a85: mov    rdi,rax
    0x20e0a88: call   1fcd1f0 <__clang_call_terminate>
    0x20e0a8d: mov    rbx,rax
    0x20e0a90: mov    rdi,rsp
    0x20e0a93: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20e0a98: mov    rdi,rbx
    0x20e0a9b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x20e09b0);
}

// XP2 pending 0x241f7b0
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>">) const {
    /* XP2 assembly
    0x241f7b0: push   rbp
    0x241f7b1: push   r15
    0x241f7b3: push   r14
    0x241f7b5: push   r12
    0x241f7b7: push   rbx
    0x241f7b8: sub    rsp,0x20
    0x241f7bc: mov    r14d,r8d
    0x241f7bf: mov    rbp,rcx
    0x241f7c2: xorps  xmm0,xmm0
    0x241f7c5: movaps XMMWORD PTR [rsp],xmm0
    0x241f7c9: mov    QWORD PTR [rsp+0x10],0x0
    0x241f7d2: mov    rcx,rsp
    0x241f7d5: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x241f7da: test   al,al
    0x241f7dc: je     241f86b
    0x241f7e2: mov    rdi,rbp
    0x241f7e5: call   1f8a480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::begin() const@plt>
    0x241f7ea: mov    rbx,rax
    0x241f7ed: mov    rdi,rbp
    0x241f7f0: call   1fb6850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticVisibilitySource>::end() const@plt>
    0x241f7f5: mov    r12,rax
    0x241f7f8: cmp    rbx,r12
    0x241f7fb: je     241f86b
    0x241f7fd: mov    r15,rsp
    0x241f800: mov    rdi,QWORD PTR [rbx]
    0x241f803: call   1f9fa40 <GameCore::Definition::DiplomaticVisibilitySource::GetTypeName() const@plt>
    0x241f808: mov    rbp,rax
    0x241f80b: mov    rdi,rbp
    0x241f80e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x241f813: movzx  ecx,BYTE PTR [rsp]
    0x241f817: test   cl,0x1
    0x241f81a: je     241f830
    0x241f81c: mov    rcx,QWORD PTR [rsp+0x8]
    0x241f821: cmp    rax,rcx
    0x241f824: je     241f83a
    0x241f826: jmp    241f855
    0x241f828: nop    DWORD PTR [rax+rax*1+0x0]
    0x241f830: shr    cl,1
    0x241f832: movzx  ecx,cl
    0x241f835: cmp    rax,rcx
    0x241f838: jne    241f855
    0x241f83a: xor    esi,esi
    0x241f83c: mov    rdx,0xffffffffffffffff
    0x241f843: mov    rdi,r15
    0x241f846: mov    rcx,rbp
    0x241f849: mov    r8,rax
    0x241f84c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x241f851: test   eax,eax
    0x241f853: je     241f860
    0x241f855: add    rbx,0x8
    0x241f859: cmp    r12,rbx
    0x241f85c: jne    241f800
    0x241f85e: jmp    241f86b
    0x241f860: mov    rdi,QWORD PTR [rbx]
    0x241f863: call   1f1c760 <GameCore::Definition::DiplomaticVisibilitySource::GetCollectionIndex() const@plt>
    0x241f868: mov    r14d,eax
    0x241f86b: mov    rdi,rsp
    0x241f86e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x241f873: mov    eax,r14d
    0x241f876: add    rsp,0x20
    0x241f87a: pop    rbx
    0x241f87b: pop    r12
    0x241f87d: pop    r14
    0x241f87f: pop    r15
    0x241f881: pop    rbp
    0x241f882: ret
    0x241f883: jmp    241f88d
    0x241f885: mov    rdi,rax
    0x241f888: call   1fcd1f0 <__clang_call_terminate>
    0x241f88d: mov    rbx,rax
    0x241f890: mov    rdi,rsp
    0x241f893: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x241f898: mov    rdi,rbx
    0x241f89b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x241f7b0);
}

// XP2 pending 0x241fb30
::xp2::Type<"std::__1::array<unsigned int, 32>::iterator"> ArgumentProcessor::GetDefinitionIndices(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>"> & definitions, ::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentIndexList"> & values, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>">) const {
    /* XP2 assembly
    0x241fb30: push   rbp
    0x241fb31: push   r15
    0x241fb33: push   r14
    0x241fb35: push   r13
    0x241fb37: push   r12
    0x241fb39: push   rbx
    0x241fb3a: sub    rsp,0x318
    0x241fb41: mov    QWORD PTR [rsp+0x8],r8
    0x241fb46: mov    r15,rcx
    0x241fb49: mov    r12,rdx
    0x241fb4c: mov    rbp,rsi
    0x241fb4f: mov    rbx,rdi
    0x241fb52: lea    r13,[rsp+0x18]
    0x241fb57: mov    rdi,r13
    0x241fb5a: call   1f856b0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::array()@plt>
    0x241fb5f: mov    rdi,rbx
    0x241fb62: mov    rsi,rbp
    0x241fb65: mov    rdx,r12
    0x241fb68: mov    rcx,r13
    0x241fb6b: call   1e2a4f0 <GameEffects::ArgumentProcessor::GetStringValues(eastl::basic_string_view<char>, std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>&) const@plt>
    0x241fb70: mov    rcx,rax
    0x241fb73: xor    r14d,r14d
    0x241fb76: cmp    r13,rcx
    0x241fb79: je     241fc2b
    0x241fb7f: mov    QWORD PTR [rsp+0x10],rcx
    0x241fb84: mov    rdi,r15
    0x241fb87: call   1eceb00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::begin() const@plt>
    0x241fb8c: mov    rbx,rax
    0x241fb8f: mov    rdi,r15
    0x241fb92: call   1e09660 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::end() const@plt>
    0x241fb97: mov    rbp,rax
    0x241fb9a: cmp    rbx,rbp
    0x241fb9d: je     241fc19
    0x241fb9f: nop
    0x241fba0: mov    rdi,QWORD PTR [rbx]
    0x241fba3: call   1ea7cd0 <GameCore::Definition::Building::GetTypeName() const@plt>
    0x241fba8: mov    r12,rax
    0x241fbab: mov    rdi,r12
    0x241fbae: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x241fbb3: movzx  ecx,BYTE PTR [r13+0x0]
    0x241fbb8: test   cl,0x1
    0x241fbbb: je     241fbd0
    0x241fbbd: mov    rcx,QWORD PTR [r13+0x8]
    0x241fbc1: cmp    rax,rcx
    0x241fbc4: je     241fbda
    0x241fbc6: jmp    241fc10
    0x241fbc8: nop    DWORD PTR [rax+rax*1+0x0]
    0x241fbd0: shr    cl,1
    0x241fbd2: movzx  ecx,cl
    0x241fbd5: cmp    rax,rcx
    0x241fbd8: jne    241fc10
    0x241fbda: xor    esi,esi
    0x241fbdc: mov    rdx,0xffffffffffffffff
    0x241fbe3: mov    rdi,r13
    0x241fbe6: mov    rcx,r12
    0x241fbe9: mov    r8,rax
    0x241fbec: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x241fbf1: test   eax,eax
    0x241fbf3: jne    241fc10
    0x241fbf5: mov    rdi,QWORD PTR [rbx]
    0x241fbf8: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x241fbfd: mov    ecx,r14d
    0x241fc00: mov    rdx,QWORD PTR [rsp+0x8]
    0x241fc05: mov    DWORD PTR [rdx+rcx*4],eax
    0x241fc08: add    r14d,0x1
    0x241fc0c: nop    DWORD PTR [rax+0x0]
    0x241fc10: add    rbx,0x8
    0x241fc14: cmp    rbp,rbx
    0x241fc17: jne    241fba0
    0x241fc19: add    r13,0x18
    0x241fc1d: mov    rcx,QWORD PTR [rsp+0x10]
    0x241fc22: cmp    r13,rcx
    0x241fc25: jne    241fb84
    0x241fc2b: mov    eax,r14d
    0x241fc2e: mov    rcx,QWORD PTR [rsp+0x8]
    0x241fc33: lea    rbx,[rcx+rax*4]
    0x241fc37: lea    rdi,[rsp+0x18]
    0x241fc3c: call   1e5a1f0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::~array()@plt>
    0x241fc41: mov    rax,rbx
    0x241fc44: add    rsp,0x318
    0x241fc4b: pop    rbx
    0x241fc4c: pop    r12
    0x241fc4e: pop    r13
    0x241fc50: pop    r14
    0x241fc52: pop    r15
    0x241fc54: pop    rbp
    0x241fc55: ret
    0x241fc56: jmp    241fc60
    0x241fc58: mov    rdi,rax
    0x241fc5b: call   1fcd1f0 <__clang_call_terminate>
    0x241fc60: mov    rbx,rax
    0x241fc63: lea    rdi,[rsp+0x18]
    0x241fc68: call   1e5a1f0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::~array()@plt>
    0x241fc6d: mov    rdi,rbx
    0x241fc70: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x241fb30);
}

// XP2 pending 0x241fca0
::xp2::Type<"std::__1::array<unsigned int, 32>::iterator"> ArgumentProcessor::GetDefinitionIndices(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>"> & definitions, ::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentIndexList"> & values, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>">) const {
    /* XP2 assembly
    0x241fca0: push   rbp
    0x241fca1: push   r15
    0x241fca3: push   r14
    0x241fca5: push   r13
    0x241fca7: push   r12
    0x241fca9: push   rbx
    0x241fcaa: sub    rsp,0x318
    0x241fcb1: mov    QWORD PTR [rsp+0x8],r8
    0x241fcb6: mov    r15,rcx
    0x241fcb9: mov    r12,rdx
    0x241fcbc: mov    rbp,rsi
    0x241fcbf: mov    rbx,rdi
    0x241fcc2: lea    r13,[rsp+0x18]
    0x241fcc7: mov    rdi,r13
    0x241fcca: call   1f856b0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::array()@plt>
    0x241fccf: mov    rdi,rbx
    0x241fcd2: mov    rsi,rbp
    0x241fcd5: mov    rdx,r12
    0x241fcd8: mov    rcx,r13
    0x241fcdb: call   1e2a4f0 <GameEffects::ArgumentProcessor::GetStringValues(eastl::basic_string_view<char>, std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>&) const@plt>
    0x241fce0: mov    rcx,rax
    0x241fce3: xor    r14d,r14d
    0x241fce6: cmp    r13,rcx
    0x241fce9: je     241fd9b
    0x241fcef: mov    QWORD PTR [rsp+0x10],rcx
    0x241fcf4: mov    rdi,r15
    0x241fcf7: call   1f93850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin() const@plt>
    0x241fcfc: mov    rbx,rax
    0x241fcff: mov    rdi,r15
    0x241fd02: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x241fd07: mov    rbp,rax
    0x241fd0a: cmp    rbx,rbp
    0x241fd0d: je     241fd89
    0x241fd0f: nop
    0x241fd10: mov    rdi,QWORD PTR [rbx]
    0x241fd13: call   1efa1c0 <GameCore::Definition::District::GetTypeName() const@plt>
    0x241fd18: mov    r12,rax
    0x241fd1b: mov    rdi,r12
    0x241fd1e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x241fd23: movzx  ecx,BYTE PTR [r13+0x0]
    0x241fd28: test   cl,0x1
    0x241fd2b: je     241fd40
    0x241fd2d: mov    rcx,QWORD PTR [r13+0x8]
    0x241fd31: cmp    rax,rcx
    0x241fd34: je     241fd4a
    0x241fd36: jmp    241fd80
    0x241fd38: nop    DWORD PTR [rax+rax*1+0x0]
    0x241fd40: shr    cl,1
    0x241fd42: movzx  ecx,cl
    0x241fd45: cmp    rax,rcx
    0x241fd48: jne    241fd80
    0x241fd4a: xor    esi,esi
    0x241fd4c: mov    rdx,0xffffffffffffffff
    0x241fd53: mov    rdi,r13
    0x241fd56: mov    rcx,r12
    0x241fd59: mov    r8,rax
    0x241fd5c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x241fd61: test   eax,eax
    0x241fd63: jne    241fd80
    0x241fd65: mov    rdi,QWORD PTR [rbx]
    0x241fd68: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x241fd6d: mov    ecx,r14d
    0x241fd70: mov    rdx,QWORD PTR [rsp+0x8]
    0x241fd75: mov    DWORD PTR [rdx+rcx*4],eax
    0x241fd78: add    r14d,0x1
    0x241fd7c: nop    DWORD PTR [rax+0x0]
    0x241fd80: add    rbx,0x8
    0x241fd84: cmp    rbp,rbx
    0x241fd87: jne    241fd10
    0x241fd89: add    r13,0x18
    0x241fd8d: mov    rcx,QWORD PTR [rsp+0x10]
    0x241fd92: cmp    r13,rcx
    0x241fd95: jne    241fcf4
    0x241fd9b: mov    eax,r14d
    0x241fd9e: mov    rcx,QWORD PTR [rsp+0x8]
    0x241fda3: lea    rbx,[rcx+rax*4]
    0x241fda7: lea    rdi,[rsp+0x18]
    0x241fdac: call   1e5a1f0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::~array()@plt>
    0x241fdb1: mov    rax,rbx
    0x241fdb4: add    rsp,0x318
    0x241fdbb: pop    rbx
    0x241fdbc: pop    r12
    0x241fdbe: pop    r13
    0x241fdc0: pop    r14
    0x241fdc2: pop    r15
    0x241fdc4: pop    rbp
    0x241fdc5: ret
    0x241fdc6: jmp    241fdd0
    0x241fdc8: mov    rdi,rax
    0x241fdcb: call   1fcd1f0 <__clang_call_terminate>
    0x241fdd0: mov    rbx,rax
    0x241fdd3: lea    rdi,[rsp+0x18]
    0x241fdd8: call   1e5a1f0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::~array()@plt>
    0x241fddd: mov    rdi,rbx
    0x241fde0: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x241fca0);
}

// XP2 pending 0x2420120
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>">) const {
    /* XP2 assembly
    0x2420120: push   rbp
    0x2420121: push   r15
    0x2420123: push   r14
    0x2420125: push   r12
    0x2420127: push   rbx
    0x2420128: sub    rsp,0x20
    0x242012c: mov    r14d,r8d
    0x242012f: mov    rbp,rcx
    0x2420132: xorps  xmm0,xmm0
    0x2420135: movaps XMMWORD PTR [rsp],xmm0
    0x2420139: mov    QWORD PTR [rsp+0x10],0x0
    0x2420142: mov    rcx,rsp
    0x2420145: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x242014a: test   al,al
    0x242014c: je     24201db
    0x2420152: mov    rdi,rbp
    0x2420155: call   1e25510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::begin() const@plt>
    0x242015a: mov    rbx,rax
    0x242015d: mov    rdi,rbp
    0x2420160: call   1ee0bf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Happiness>::end() const@plt>
    0x2420165: mov    r12,rax
    0x2420168: cmp    rbx,r12
    0x242016b: je     24201db
    0x242016d: mov    r15,rsp
    0x2420170: mov    rdi,QWORD PTR [rbx]
    0x2420173: call   1e60fa0 <GameCore::Definition::Happiness::GetTypeName() const@plt>
    0x2420178: mov    rbp,rax
    0x242017b: mov    rdi,rbp
    0x242017e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2420183: movzx  ecx,BYTE PTR [rsp]
    0x2420187: test   cl,0x1
    0x242018a: je     24201a0
    0x242018c: mov    rcx,QWORD PTR [rsp+0x8]
    0x2420191: cmp    rax,rcx
    0x2420194: je     24201aa
    0x2420196: jmp    24201c5
    0x2420198: nop    DWORD PTR [rax+rax*1+0x0]
    0x24201a0: shr    cl,1
    0x24201a2: movzx  ecx,cl
    0x24201a5: cmp    rax,rcx
    0x24201a8: jne    24201c5
    0x24201aa: xor    esi,esi
    0x24201ac: mov    rdx,0xffffffffffffffff
    0x24201b3: mov    rdi,r15
    0x24201b6: mov    rcx,rbp
    0x24201b9: mov    r8,rax
    0x24201bc: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x24201c1: test   eax,eax
    0x24201c3: je     24201d0
    0x24201c5: add    rbx,0x8
    0x24201c9: cmp    r12,rbx
    0x24201cc: jne    2420170
    0x24201ce: jmp    24201db
    0x24201d0: mov    rdi,QWORD PTR [rbx]
    0x24201d3: call   1f76a70 <GameCore::Definition::Happiness::GetCollectionIndex() const@plt>
    0x24201d8: mov    r14d,eax
    0x24201db: mov    rdi,rsp
    0x24201de: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x24201e3: mov    eax,r14d
    0x24201e6: add    rsp,0x20
    0x24201ea: pop    rbx
    0x24201eb: pop    r12
    0x24201ed: pop    r14
    0x24201ef: pop    r15
    0x24201f1: pop    rbp
    0x24201f2: ret
    0x24201f3: jmp    24201fd
    0x24201f5: mov    rdi,rax
    0x24201f8: call   1fcd1f0 <__clang_call_terminate>
    0x24201fd: mov    rbx,rax
    0x2420200: mov    rdi,rsp
    0x2420203: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2420208: mov    rdi,rbx
    0x242020b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2420120);
}

// XP2 pending 0x24205b0
::xp2::Type<"std::__1::array<unsigned int, 32>::iterator"> ArgumentProcessor::GetDefinitionIndices(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>"> & definitions, ::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentIndexList"> & values, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>">) const {
    /* XP2 assembly
    0x24205b0: push   rbp
    0x24205b1: push   r15
    0x24205b3: push   r14
    0x24205b5: push   r13
    0x24205b7: push   r12
    0x24205b9: push   rbx
    0x24205ba: sub    rsp,0x318
    0x24205c1: mov    QWORD PTR [rsp+0x8],r8
    0x24205c6: mov    r15,rcx
    0x24205c9: mov    r12,rdx
    0x24205cc: mov    rbp,rsi
    0x24205cf: mov    rbx,rdi
    0x24205d2: lea    r13,[rsp+0x18]
    0x24205d7: mov    rdi,r13
    0x24205da: call   1f856b0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::array()@plt>
    0x24205df: mov    rdi,rbx
    0x24205e2: mov    rsi,rbp
    0x24205e5: mov    rdx,r12
    0x24205e8: mov    rcx,r13
    0x24205eb: call   1e2a4f0 <GameEffects::ArgumentProcessor::GetStringValues(eastl::basic_string_view<char>, std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>&) const@plt>
    0x24205f0: mov    rcx,rax
    0x24205f3: xor    r14d,r14d
    0x24205f6: cmp    r13,rcx
    0x24205f9: je     24206ab
    0x24205ff: mov    QWORD PTR [rsp+0x10],rcx
    0x2420604: mov    rdi,r15
    0x2420607: call   1e778d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::begin() const@plt>
    0x242060c: mov    rbx,rax
    0x242060f: mov    rdi,r15
    0x2420612: call   1f64f30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::end() const@plt>
    0x2420617: mov    rbp,rax
    0x242061a: cmp    rbx,rbp
    0x242061d: je     2420699
    0x242061f: nop
    0x2420620: mov    rdi,QWORD PTR [rbx]
    0x2420623: call   1f5b530 <GameCore::Definition::Yield::GetTypeName() const@plt>
    0x2420628: mov    r12,rax
    0x242062b: mov    rdi,r12
    0x242062e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2420633: movzx  ecx,BYTE PTR [r13+0x0]
    0x2420638: test   cl,0x1
    0x242063b: je     2420650
    0x242063d: mov    rcx,QWORD PTR [r13+0x8]
    0x2420641: cmp    rax,rcx
    0x2420644: je     242065a
    0x2420646: jmp    2420690
    0x2420648: nop    DWORD PTR [rax+rax*1+0x0]
    0x2420650: shr    cl,1
    0x2420652: movzx  ecx,cl
    0x2420655: cmp    rax,rcx
    0x2420658: jne    2420690
    0x242065a: xor    esi,esi
    0x242065c: mov    rdx,0xffffffffffffffff
    0x2420663: mov    rdi,r13
    0x2420666: mov    rcx,r12
    0x2420669: mov    r8,rax
    0x242066c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x2420671: test   eax,eax
    0x2420673: jne    2420690
    0x2420675: mov    rdi,QWORD PTR [rbx]
    0x2420678: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x242067d: mov    ecx,r14d
    0x2420680: mov    rdx,QWORD PTR [rsp+0x8]
    0x2420685: mov    DWORD PTR [rdx+rcx*4],eax
    0x2420688: add    r14d,0x1
    0x242068c: nop    DWORD PTR [rax+0x0]
    0x2420690: add    rbx,0x8
    0x2420694: cmp    rbp,rbx
    0x2420697: jne    2420620
    0x2420699: add    r13,0x18
    0x242069d: mov    rcx,QWORD PTR [rsp+0x10]
    0x24206a2: cmp    r13,rcx
    0x24206a5: jne    2420604
    0x24206ab: mov    eax,r14d
    0x24206ae: mov    rcx,QWORD PTR [rsp+0x8]
    0x24206b3: lea    rbx,[rcx+rax*4]
    0x24206b7: lea    rdi,[rsp+0x18]
    0x24206bc: call   1e5a1f0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::~array()@plt>
    0x24206c1: mov    rax,rbx
    0x24206c4: add    rsp,0x318
    0x24206cb: pop    rbx
    0x24206cc: pop    r12
    0x24206ce: pop    r13
    0x24206d0: pop    r14
    0x24206d2: pop    r15
    0x24206d4: pop    rbp
    0x24206d5: ret
    0x24206d6: jmp    24206e0
    0x24206d8: mov    rdi,rax
    0x24206db: call   1fcd1f0 <__clang_call_terminate>
    0x24206e0: mov    rbx,rax
    0x24206e3: lea    rdi,[rsp+0x18]
    0x24206e8: call   1e5a1f0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::~array()@plt>
    0x24206ed: mov    rdi,rbx
    0x24206f0: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x24205b0);
}

// XP2 pending 0x2420990
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>">) const {
    /* XP2 assembly
    0x2420990: push   rbp
    0x2420991: push   r15
    0x2420993: push   r14
    0x2420995: push   r12
    0x2420997: push   rbx
    0x2420998: sub    rsp,0x20
    0x242099c: mov    r14d,r8d
    0x242099f: mov    rbp,rcx
    0x24209a2: xorps  xmm0,xmm0
    0x24209a5: movaps XMMWORD PTR [rsp],xmm0
    0x24209a9: mov    QWORD PTR [rsp+0x10],0x0
    0x24209b2: mov    rcx,rsp
    0x24209b5: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x24209ba: test   al,al
    0x24209bc: je     2420a4b
    0x24209c2: mov    rdi,rbp
    0x24209c5: call   1f3e7b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::begin() const@plt>
    0x24209ca: mov    rbx,rax
    0x24209cd: mov    rdi,rbp
    0x24209d0: call   1ebbef0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::end() const@plt>
    0x24209d5: mov    r12,rax
    0x24209d8: cmp    rbx,r12
    0x24209db: je     2420a4b
    0x24209dd: mov    r15,rsp
    0x24209e0: mov    rdi,QWORD PTR [rbx]
    0x24209e3: call   1e6a670 <GameCore::Definition::Technology::GetTypeName() const@plt>
    0x24209e8: mov    rbp,rax
    0x24209eb: mov    rdi,rbp
    0x24209ee: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x24209f3: movzx  ecx,BYTE PTR [rsp]
    0x24209f7: test   cl,0x1
    0x24209fa: je     2420a10
    0x24209fc: mov    rcx,QWORD PTR [rsp+0x8]
    0x2420a01: cmp    rax,rcx
    0x2420a04: je     2420a1a
    0x2420a06: jmp    2420a35
    0x2420a08: nop    DWORD PTR [rax+rax*1+0x0]
    0x2420a10: shr    cl,1
    0x2420a12: movzx  ecx,cl
    0x2420a15: cmp    rax,rcx
    0x2420a18: jne    2420a35
    0x2420a1a: xor    esi,esi
    0x2420a1c: mov    rdx,0xffffffffffffffff
    0x2420a23: mov    rdi,r15
    0x2420a26: mov    rcx,rbp
    0x2420a29: mov    r8,rax
    0x2420a2c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x2420a31: test   eax,eax
    0x2420a33: je     2420a40
    0x2420a35: add    rbx,0x8
    0x2420a39: cmp    r12,rbx
    0x2420a3c: jne    24209e0
    0x2420a3e: jmp    2420a4b
    0x2420a40: mov    rdi,QWORD PTR [rbx]
    0x2420a43: call   1e61780 <GameCore::Definition::Technology::GetCollectionIndex() const@plt>
    0x2420a48: mov    r14d,eax
    0x2420a4b: mov    rdi,rsp
    0x2420a4e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2420a53: mov    eax,r14d
    0x2420a56: add    rsp,0x20
    0x2420a5a: pop    rbx
    0x2420a5b: pop    r12
    0x2420a5d: pop    r14
    0x2420a5f: pop    r15
    0x2420a61: pop    rbp
    0x2420a62: ret
    0x2420a63: jmp    2420a6d
    0x2420a65: mov    rdi,rax
    0x2420a68: call   1fcd1f0 <__clang_call_terminate>
    0x2420a6d: mov    rbx,rax
    0x2420a70: mov    rdi,rsp
    0x2420a73: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2420a78: mov    rdi,rbx
    0x2420a7b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2420990);
}

// XP2 pending 0x2420ac0
::xp2::Type<"std::__1::array<unsigned int, 32>::iterator"> ArgumentProcessor::GetDefinitionIndices(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>"> & definitions, ::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentIndexList"> & values, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>">) const {
    /* XP2 assembly
    0x2420ac0: push   rbp
    0x2420ac1: push   r15
    0x2420ac3: push   r14
    0x2420ac5: push   r13
    0x2420ac7: push   r12
    0x2420ac9: push   rbx
    0x2420aca: sub    rsp,0x318
    0x2420ad1: mov    QWORD PTR [rsp+0x8],r8
    0x2420ad6: mov    r15,rcx
    0x2420ad9: mov    r12,rdx
    0x2420adc: mov    rbp,rsi
    0x2420adf: mov    rbx,rdi
    0x2420ae2: lea    r13,[rsp+0x18]
    0x2420ae7: mov    rdi,r13
    0x2420aea: call   1f856b0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::array()@plt>
    0x2420aef: mov    rdi,rbx
    0x2420af2: mov    rsi,rbp
    0x2420af5: mov    rdx,r12
    0x2420af8: mov    rcx,r13
    0x2420afb: call   1e2a4f0 <GameEffects::ArgumentProcessor::GetStringValues(eastl::basic_string_view<char>, std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>&) const@plt>
    0x2420b00: mov    rcx,rax
    0x2420b03: xor    r14d,r14d
    0x2420b06: cmp    r13,rcx
    0x2420b09: je     2420bbb
    0x2420b0f: mov    QWORD PTR [rsp+0x10],rcx
    0x2420b14: mov    rdi,r15
    0x2420b17: call   1ef4400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::begin() const@plt>
    0x2420b1c: mov    rbx,rax
    0x2420b1f: mov    rdi,r15
    0x2420b22: call   1f25c50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::end() const@plt>
    0x2420b27: mov    rbp,rax
    0x2420b2a: cmp    rbx,rbp
    0x2420b2d: je     2420ba9
    0x2420b2f: nop
    0x2420b30: mov    rdi,QWORD PTR [rbx]
    0x2420b33: call   1e85fe0 <GameCore::Definition::DiplomaticAction::GetTypeName() const@plt>
    0x2420b38: mov    r12,rax
    0x2420b3b: mov    rdi,r12
    0x2420b3e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2420b43: movzx  ecx,BYTE PTR [r13+0x0]
    0x2420b48: test   cl,0x1
    0x2420b4b: je     2420b60
    0x2420b4d: mov    rcx,QWORD PTR [r13+0x8]
    0x2420b51: cmp    rax,rcx
    0x2420b54: je     2420b6a
    0x2420b56: jmp    2420ba0
    0x2420b58: nop    DWORD PTR [rax+rax*1+0x0]
    0x2420b60: shr    cl,1
    0x2420b62: movzx  ecx,cl
    0x2420b65: cmp    rax,rcx
    0x2420b68: jne    2420ba0
    0x2420b6a: xor    esi,esi
    0x2420b6c: mov    rdx,0xffffffffffffffff
    0x2420b73: mov    rdi,r13
    0x2420b76: mov    rcx,r12
    0x2420b79: mov    r8,rax
    0x2420b7c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x2420b81: test   eax,eax
    0x2420b83: jne    2420ba0
    0x2420b85: mov    rdi,QWORD PTR [rbx]
    0x2420b88: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x2420b8d: mov    ecx,r14d
    0x2420b90: mov    rdx,QWORD PTR [rsp+0x8]
    0x2420b95: mov    DWORD PTR [rdx+rcx*4],eax
    0x2420b98: add    r14d,0x1
    0x2420b9c: nop    DWORD PTR [rax+0x0]
    0x2420ba0: add    rbx,0x8
    0x2420ba4: cmp    rbp,rbx
    0x2420ba7: jne    2420b30
    0x2420ba9: add    r13,0x18
    0x2420bad: mov    rcx,QWORD PTR [rsp+0x10]
    0x2420bb2: cmp    r13,rcx
    0x2420bb5: jne    2420b14
    0x2420bbb: mov    eax,r14d
    0x2420bbe: mov    rcx,QWORD PTR [rsp+0x8]
    0x2420bc3: lea    rbx,[rcx+rax*4]
    0x2420bc7: lea    rdi,[rsp+0x18]
    0x2420bcc: call   1e5a1f0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::~array()@plt>
    0x2420bd1: mov    rax,rbx
    0x2420bd4: add    rsp,0x318
    0x2420bdb: pop    rbx
    0x2420bdc: pop    r12
    0x2420bde: pop    r13
    0x2420be0: pop    r14
    0x2420be2: pop    r15
    0x2420be4: pop    rbp
    0x2420be5: ret
    0x2420be6: jmp    2420bf0
    0x2420be8: mov    rdi,rax
    0x2420beb: call   1fcd1f0 <__clang_call_terminate>
    0x2420bf0: mov    rbx,rax
    0x2420bf3: lea    rdi,[rsp+0x18]
    0x2420bf8: call   1e5a1f0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::~array()@plt>
    0x2420bfd: mov    rdi,rbx
    0x2420c00: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2420ac0);
}

// XP2 pending 0x2421c80
::xp2::Type<"std::__1::array<unsigned int, 32>::iterator"> ArgumentProcessor::GetDefinitionIndices(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>"> & definitions, ::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentIndexList"> & values, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>">) const {
    /* XP2 assembly
    0x2421c80: push   rbp
    0x2421c81: push   r15
    0x2421c83: push   r14
    0x2421c85: push   r13
    0x2421c87: push   r12
    0x2421c89: push   rbx
    0x2421c8a: sub    rsp,0x318
    0x2421c91: mov    QWORD PTR [rsp+0x8],r8
    0x2421c96: mov    r15,rcx
    0x2421c99: mov    r12,rdx
    0x2421c9c: mov    rbp,rsi
    0x2421c9f: mov    rbx,rdi
    0x2421ca2: lea    r13,[rsp+0x18]
    0x2421ca7: mov    rdi,r13
    0x2421caa: call   1f856b0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::array()@plt>
    0x2421caf: mov    rdi,rbx
    0x2421cb2: mov    rsi,rbp
    0x2421cb5: mov    rdx,r12
    0x2421cb8: mov    rcx,r13
    0x2421cbb: call   1e2a4f0 <GameEffects::ArgumentProcessor::GetStringValues(eastl::basic_string_view<char>, std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>&) const@plt>
    0x2421cc0: mov    rcx,rax
    0x2421cc3: xor    r14d,r14d
    0x2421cc6: cmp    r13,rcx
    0x2421cc9: je     2421d7b
    0x2421ccf: mov    QWORD PTR [rsp+0x10],rcx
    0x2421cd4: mov    rdi,r15
    0x2421cd7: call   1e7a2e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::begin() const@plt>
    0x2421cdc: mov    rbx,rax
    0x2421cdf: mov    rdi,r15
    0x2421ce2: call   1e4bc70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::end() const@plt>
    0x2421ce7: mov    rbp,rax
    0x2421cea: cmp    rbx,rbp
    0x2421ced: je     2421d69
    0x2421cef: nop
    0x2421cf0: mov    rdi,QWORD PTR [rbx]
    0x2421cf3: call   1f95a00 <GameCore::Definition::Improvement::GetTypeName() const@plt>
    0x2421cf8: mov    r12,rax
    0x2421cfb: mov    rdi,r12
    0x2421cfe: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2421d03: movzx  ecx,BYTE PTR [r13+0x0]
    0x2421d08: test   cl,0x1
    0x2421d0b: je     2421d20
    0x2421d0d: mov    rcx,QWORD PTR [r13+0x8]
    0x2421d11: cmp    rax,rcx
    0x2421d14: je     2421d2a
    0x2421d16: jmp    2421d60
    0x2421d18: nop    DWORD PTR [rax+rax*1+0x0]
    0x2421d20: shr    cl,1
    0x2421d22: movzx  ecx,cl
    0x2421d25: cmp    rax,rcx
    0x2421d28: jne    2421d60
    0x2421d2a: xor    esi,esi
    0x2421d2c: mov    rdx,0xffffffffffffffff
    0x2421d33: mov    rdi,r13
    0x2421d36: mov    rcx,r12
    0x2421d39: mov    r8,rax
    0x2421d3c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x2421d41: test   eax,eax
    0x2421d43: jne    2421d60
    0x2421d45: mov    rdi,QWORD PTR [rbx]
    0x2421d48: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x2421d4d: mov    ecx,r14d
    0x2421d50: mov    rdx,QWORD PTR [rsp+0x8]
    0x2421d55: mov    DWORD PTR [rdx+rcx*4],eax
    0x2421d58: add    r14d,0x1
    0x2421d5c: nop    DWORD PTR [rax+0x0]
    0x2421d60: add    rbx,0x8
    0x2421d64: cmp    rbp,rbx
    0x2421d67: jne    2421cf0
    0x2421d69: add    r13,0x18
    0x2421d6d: mov    rcx,QWORD PTR [rsp+0x10]
    0x2421d72: cmp    r13,rcx
    0x2421d75: jne    2421cd4
    0x2421d7b: mov    eax,r14d
    0x2421d7e: mov    rcx,QWORD PTR [rsp+0x8]
    0x2421d83: lea    rbx,[rcx+rax*4]
    0x2421d87: lea    rdi,[rsp+0x18]
    0x2421d8c: call   1e5a1f0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::~array()@plt>
    0x2421d91: mov    rax,rbx
    0x2421d94: add    rsp,0x318
    0x2421d9b: pop    rbx
    0x2421d9c: pop    r12
    0x2421d9e: pop    r13
    0x2421da0: pop    r14
    0x2421da2: pop    r15
    0x2421da4: pop    rbp
    0x2421da5: ret
    0x2421da6: jmp    2421db0
    0x2421da8: mov    rdi,rax
    0x2421dab: call   1fcd1f0 <__clang_call_terminate>
    0x2421db0: mov    rbx,rax
    0x2421db3: lea    rdi,[rsp+0x18]
    0x2421db8: call   1e5a1f0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::~array()@plt>
    0x2421dbd: mov    rdi,rbx
    0x2421dc0: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2421c80);
}

// XP2 pending 0x2422df0
::xp2::Type<"std::__1::array<unsigned int, 32>::iterator"> ArgumentProcessor::GetDefinitionIndices(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>"> & definitions, ::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentIndexList"> & values, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>">) const {
    /* XP2 assembly
    0x2422df0: push   rbp
    0x2422df1: push   r15
    0x2422df3: push   r14
    0x2422df5: push   r13
    0x2422df7: push   r12
    0x2422df9: push   rbx
    0x2422dfa: sub    rsp,0x318
    0x2422e01: mov    QWORD PTR [rsp+0x8],r8
    0x2422e06: mov    r15,rcx
    0x2422e09: mov    r12,rdx
    0x2422e0c: mov    rbp,rsi
    0x2422e0f: mov    rbx,rdi
    0x2422e12: lea    r13,[rsp+0x18]
    0x2422e17: mov    rdi,r13
    0x2422e1a: call   1f856b0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::array()@plt>
    0x2422e1f: mov    rdi,rbx
    0x2422e22: mov    rsi,rbp
    0x2422e25: mov    rdx,r12
    0x2422e28: mov    rcx,r13
    0x2422e2b: call   1e2a4f0 <GameEffects::ArgumentProcessor::GetStringValues(eastl::basic_string_view<char>, std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>&) const@plt>
    0x2422e30: mov    rcx,rax
    0x2422e33: xor    r14d,r14d
    0x2422e36: cmp    r13,rcx
    0x2422e39: je     2422eeb
    0x2422e3f: mov    QWORD PTR [rsp+0x10],rcx
    0x2422e44: mov    rdi,r15
    0x2422e47: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x2422e4c: mov    rbx,rax
    0x2422e4f: mov    rdi,r15
    0x2422e52: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x2422e57: mov    rbp,rax
    0x2422e5a: cmp    rbx,rbp
    0x2422e5d: je     2422ed9
    0x2422e5f: nop
    0x2422e60: mov    rdi,QWORD PTR [rbx]
    0x2422e63: call   1f345b0 <GameCore::Definition::Unit::GetTypeName() const@plt>
    0x2422e68: mov    r12,rax
    0x2422e6b: mov    rdi,r12
    0x2422e6e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2422e73: movzx  ecx,BYTE PTR [r13+0x0]
    0x2422e78: test   cl,0x1
    0x2422e7b: je     2422e90
    0x2422e7d: mov    rcx,QWORD PTR [r13+0x8]
    0x2422e81: cmp    rax,rcx
    0x2422e84: je     2422e9a
    0x2422e86: jmp    2422ed0
    0x2422e88: nop    DWORD PTR [rax+rax*1+0x0]
    0x2422e90: shr    cl,1
    0x2422e92: movzx  ecx,cl
    0x2422e95: cmp    rax,rcx
    0x2422e98: jne    2422ed0
    0x2422e9a: xor    esi,esi
    0x2422e9c: mov    rdx,0xffffffffffffffff
    0x2422ea3: mov    rdi,r13
    0x2422ea6: mov    rcx,r12
    0x2422ea9: mov    r8,rax
    0x2422eac: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x2422eb1: test   eax,eax
    0x2422eb3: jne    2422ed0
    0x2422eb5: mov    rdi,QWORD PTR [rbx]
    0x2422eb8: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x2422ebd: mov    ecx,r14d
    0x2422ec0: mov    rdx,QWORD PTR [rsp+0x8]
    0x2422ec5: mov    DWORD PTR [rdx+rcx*4],eax
    0x2422ec8: add    r14d,0x1
    0x2422ecc: nop    DWORD PTR [rax+0x0]
    0x2422ed0: add    rbx,0x8
    0x2422ed4: cmp    rbp,rbx
    0x2422ed7: jne    2422e60
    0x2422ed9: add    r13,0x18
    0x2422edd: mov    rcx,QWORD PTR [rsp+0x10]
    0x2422ee2: cmp    r13,rcx
    0x2422ee5: jne    2422e44
    0x2422eeb: mov    eax,r14d
    0x2422eee: mov    rcx,QWORD PTR [rsp+0x8]
    0x2422ef3: lea    rbx,[rcx+rax*4]
    0x2422ef7: lea    rdi,[rsp+0x18]
    0x2422efc: call   1e5a1f0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::~array()@plt>
    0x2422f01: mov    rax,rbx
    0x2422f04: add    rsp,0x318
    0x2422f0b: pop    rbx
    0x2422f0c: pop    r12
    0x2422f0e: pop    r13
    0x2422f10: pop    r14
    0x2422f12: pop    r15
    0x2422f14: pop    rbp
    0x2422f15: ret
    0x2422f16: jmp    2422f20
    0x2422f18: mov    rdi,rax
    0x2422f1b: call   1fcd1f0 <__clang_call_terminate>
    0x2422f20: mov    rbx,rax
    0x2422f23: lea    rdi,[rsp+0x18]
    0x2422f28: call   1e5a1f0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::~array()@plt>
    0x2422f2d: mov    rdi,rbx
    0x2422f30: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2422df0);
}

// XP2 pending 0x2423fd0
::xp2::Type<"std::__1::array<unsigned int, 32>::iterator"> ArgumentProcessor::GetDefinitionIndices(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>"> & definitions, ::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentIndexList"> & values, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>">) const {
    /* XP2 assembly
    0x2423fd0: push   rbp
    0x2423fd1: push   r15
    0x2423fd3: push   r14
    0x2423fd5: push   r13
    0x2423fd7: push   r12
    0x2423fd9: push   rbx
    0x2423fda: sub    rsp,0x318
    0x2423fe1: mov    QWORD PTR [rsp+0x8],r8
    0x2423fe6: mov    r15,rcx
    0x2423fe9: mov    r12,rdx
    0x2423fec: mov    rbp,rsi
    0x2423fef: mov    rbx,rdi
    0x2423ff2: lea    r13,[rsp+0x18]
    0x2423ff7: mov    rdi,r13
    0x2423ffa: call   1f856b0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::array()@plt>
    0x2423fff: mov    rdi,rbx
    0x2424002: mov    rsi,rbp
    0x2424005: mov    rdx,r12
    0x2424008: mov    rcx,r13
    0x242400b: call   1e2a4f0 <GameEffects::ArgumentProcessor::GetStringValues(eastl::basic_string_view<char>, std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>&) const@plt>
    0x2424010: mov    rcx,rax
    0x2424013: xor    r14d,r14d
    0x2424016: cmp    r13,rcx
    0x2424019: je     24240cb
    0x242401f: mov    QWORD PTR [rsp+0x10],rcx
    0x2424024: mov    rdi,r15
    0x2424027: call   1f851e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::begin() const@plt>
    0x242402c: mov    rbx,rax
    0x242402f: mov    rdi,r15
    0x2424032: call   1ea5950 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::end() const@plt>
    0x2424037: mov    rbp,rax
    0x242403a: cmp    rbx,rbp
    0x242403d: je     24240b9
    0x242403f: nop
    0x2424040: mov    rdi,QWORD PTR [rbx]
    0x2424043: call   1ec8a60 <GameCore::Definition::UnitPromotion::GetTypeName() const@plt>
    0x2424048: mov    r12,rax
    0x242404b: mov    rdi,r12
    0x242404e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2424053: movzx  ecx,BYTE PTR [r13+0x0]
    0x2424058: test   cl,0x1
    0x242405b: je     2424070
    0x242405d: mov    rcx,QWORD PTR [r13+0x8]
    0x2424061: cmp    rax,rcx
    0x2424064: je     242407a
    0x2424066: jmp    24240b0
    0x2424068: nop    DWORD PTR [rax+rax*1+0x0]
    0x2424070: shr    cl,1
    0x2424072: movzx  ecx,cl
    0x2424075: cmp    rax,rcx
    0x2424078: jne    24240b0
    0x242407a: xor    esi,esi
    0x242407c: mov    rdx,0xffffffffffffffff
    0x2424083: mov    rdi,r13
    0x2424086: mov    rcx,r12
    0x2424089: mov    r8,rax
    0x242408c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x2424091: test   eax,eax
    0x2424093: jne    24240b0
    0x2424095: mov    rdi,QWORD PTR [rbx]
    0x2424098: call   1efdff0 <GameCore::Definition::UnitPromotion::GetCollectionIndex() const@plt>
    0x242409d: mov    ecx,r14d
    0x24240a0: mov    rdx,QWORD PTR [rsp+0x8]
    0x24240a5: mov    DWORD PTR [rdx+rcx*4],eax
    0x24240a8: add    r14d,0x1
    0x24240ac: nop    DWORD PTR [rax+0x0]
    0x24240b0: add    rbx,0x8
    0x24240b4: cmp    rbp,rbx
    0x24240b7: jne    2424040
    0x24240b9: add    r13,0x18
    0x24240bd: mov    rcx,QWORD PTR [rsp+0x10]
    0x24240c2: cmp    r13,rcx
    0x24240c5: jne    2424024
    0x24240cb: mov    eax,r14d
    0x24240ce: mov    rcx,QWORD PTR [rsp+0x8]
    0x24240d3: lea    rbx,[rcx+rax*4]
    0x24240d7: lea    rdi,[rsp+0x18]
    0x24240dc: call   1e5a1f0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::~array()@plt>
    0x24240e1: mov    rax,rbx
    0x24240e4: add    rsp,0x318
    0x24240eb: pop    rbx
    0x24240ec: pop    r12
    0x24240ee: pop    r13
    0x24240f0: pop    r14
    0x24240f2: pop    r15
    0x24240f4: pop    rbp
    0x24240f5: ret
    0x24240f6: jmp    2424100
    0x24240f8: mov    rdi,rax
    0x24240fb: call   1fcd1f0 <__clang_call_terminate>
    0x2424100: mov    rbx,rax
    0x2424103: lea    rdi,[rsp+0x18]
    0x2424108: call   1e5a1f0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::~array()@plt>
    0x242410d: mov    rdi,rbx
    0x2424110: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2423fd0);
}

// XP2 pending 0x2425220
uint64_t ArgumentProcessor::GetDefinitionHash(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>"> & definitions, uint64_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>">) const {
    /* XP2 assembly
    0x2425220: push   r15
    0x2425222: push   r14
    0x2425224: push   r13
    0x2425226: push   r12
    0x2425228: push   rbx
    0x2425229: sub    rsp,0x20
    0x242522d: mov    r14,r8
    0x2425230: mov    r15,rcx
    0x2425233: xorps  xmm0,xmm0
    0x2425236: movaps XMMWORD PTR [rsp],xmm0
    0x242523a: mov    QWORD PTR [rsp+0x10],0x0
    0x2425243: mov    rcx,rsp
    0x2425246: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x242524b: test   al,al
    0x242524d: je     24252eb
    0x2425253: mov    rdi,r15
    0x2425256: call   1f2adf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::begin() const@plt>
    0x242525b: mov    rbx,rax
    0x242525e: mov    rdi,r15
    0x2425261: call   1f7dca0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::end() const@plt>
    0x2425266: mov    r15,rax
    0x2425269: cmp    rbx,r15
    0x242526c: je     24252eb
    0x242526e: mov    r12,rsp
    0x2425271: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2425280: mov    rdi,QWORD PTR [rbx]
    0x2425283: call   1f94140 <GameCore::Definition::Victory::GetTypeName() const@plt>
    0x2425288: mov    r13,rax
    0x242528b: mov    rdi,r13
    0x242528e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2425293: movzx  ecx,BYTE PTR [rsp]
    0x2425297: test   cl,0x1
    0x242529a: je     24252b0
    0x242529c: mov    rcx,QWORD PTR [rsp+0x8]
    0x24252a1: cmp    rax,rcx
    0x24252a4: je     24252ba
    0x24252a6: jmp    24252d5
    0x24252a8: nop    DWORD PTR [rax+rax*1+0x0]
    0x24252b0: shr    cl,1
    0x24252b2: movzx  ecx,cl
    0x24252b5: cmp    rax,rcx
    0x24252b8: jne    24252d5
    0x24252ba: xor    esi,esi
    0x24252bc: mov    rdx,0xffffffffffffffff
    0x24252c3: mov    rdi,r12
    0x24252c6: mov    rcx,r13
    0x24252c9: mov    r8,rax
    0x24252cc: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x24252d1: test   eax,eax
    0x24252d3: je     24252e0
    0x24252d5: add    rbx,0x8
    0x24252d9: cmp    r15,rbx
    0x24252dc: jne    2425280
    0x24252de: jmp    24252eb
    0x24252e0: mov    rdi,QWORD PTR [rbx]
    0x24252e3: call   1f3b9e0 <GameCore::Definition::Victory::GetTypeHash() const@plt>
    0x24252e8: mov    r14d,eax
    0x24252eb: mov    rdi,rsp
    0x24252ee: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x24252f3: mov    rax,r14
    0x24252f6: add    rsp,0x20
    0x24252fa: pop    rbx
    0x24252fb: pop    r12
    0x24252fd: pop    r13
    0x24252ff: pop    r14
    0x2425301: pop    r15
    0x2425303: ret
    0x2425304: jmp    242530e
    0x2425306: mov    rdi,rax
    0x2425309: call   1fcd1f0 <__clang_call_terminate>
    0x242530e: mov    rbx,rax
    0x2425311: mov    rdi,rsp
    0x2425314: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2425319: mov    rdi,rbx
    0x242531c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2425220);
}

// XP2 pending 0x24255e0
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>">) const {
    /* XP2 assembly
    0x24255e0: push   rbp
    0x24255e1: push   r15
    0x24255e3: push   r14
    0x24255e5: push   r12
    0x24255e7: push   rbx
    0x24255e8: sub    rsp,0x20
    0x24255ec: mov    r14d,r8d
    0x24255ef: mov    rbp,rcx
    0x24255f2: xorps  xmm0,xmm0
    0x24255f5: movaps XMMWORD PTR [rsp],xmm0
    0x24255f9: mov    QWORD PTR [rsp+0x10],0x0
    0x2425602: mov    rcx,rsp
    0x2425605: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x242560a: test   al,al
    0x242560c: je     242569b
    0x2425612: mov    rdi,rbp
    0x2425615: call   1ebfdc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::begin() const@plt>
    0x242561a: mov    rbx,rax
    0x242561d: mov    rdi,rbp
    0x2425620: call   1e91f30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::end() const@plt>
    0x2425625: mov    r12,rax
    0x2425628: cmp    rbx,r12
    0x242562b: je     242569b
    0x242562d: mov    r15,rsp
    0x2425630: mov    rdi,QWORD PTR [rbx]
    0x2425633: call   1e730a0 <GameCore::Definition::Belief::GetTypeName() const@plt>
    0x2425638: mov    rbp,rax
    0x242563b: mov    rdi,rbp
    0x242563e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2425643: movzx  ecx,BYTE PTR [rsp]
    0x2425647: test   cl,0x1
    0x242564a: je     2425660
    0x242564c: mov    rcx,QWORD PTR [rsp+0x8]
    0x2425651: cmp    rax,rcx
    0x2425654: je     242566a
    0x2425656: jmp    2425685
    0x2425658: nop    DWORD PTR [rax+rax*1+0x0]
    0x2425660: shr    cl,1
    0x2425662: movzx  ecx,cl
    0x2425665: cmp    rax,rcx
    0x2425668: jne    2425685
    0x242566a: xor    esi,esi
    0x242566c: mov    rdx,0xffffffffffffffff
    0x2425673: mov    rdi,r15
    0x2425676: mov    rcx,rbp
    0x2425679: mov    r8,rax
    0x242567c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x2425681: test   eax,eax
    0x2425683: je     2425690
    0x2425685: add    rbx,0x8
    0x2425689: cmp    r12,rbx
    0x242568c: jne    2425630
    0x242568e: jmp    242569b
    0x2425690: mov    rdi,QWORD PTR [rbx]
    0x2425693: call   1eb8f60 <GameCore::Definition::Belief::GetCollectionIndex() const@plt>
    0x2425698: mov    r14d,eax
    0x242569b: mov    rdi,rsp
    0x242569e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x24256a3: mov    eax,r14d
    0x24256a6: add    rsp,0x20
    0x24256aa: pop    rbx
    0x24256ab: pop    r12
    0x24256ad: pop    r14
    0x24256af: pop    r15
    0x24256b1: pop    rbp
    0x24256b2: ret
    0x24256b3: jmp    24256bd
    0x24256b5: mov    rdi,rax
    0x24256b8: call   1fcd1f0 <__clang_call_terminate>
    0x24256bd: mov    rbx,rax
    0x24256c0: mov    rdi,rsp
    0x24256c3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x24256c8: mov    rdi,rbx
    0x24256cb: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x24255e0);
}

// XP2 pending 0x2425740
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>">) const {
    /* XP2 assembly
    0x2425740: push   rbp
    0x2425741: push   r15
    0x2425743: push   r14
    0x2425745: push   r12
    0x2425747: push   rbx
    0x2425748: sub    rsp,0x20
    0x242574c: mov    r14d,r8d
    0x242574f: mov    rbp,rcx
    0x2425752: xorps  xmm0,xmm0
    0x2425755: movaps XMMWORD PTR [rsp],xmm0
    0x2425759: mov    QWORD PTR [rsp+0x10],0x0
    0x2425762: mov    rcx,rsp
    0x2425765: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x242576a: test   al,al
    0x242576c: je     24257fb
    0x2425772: mov    rdi,rbp
    0x2425775: call   1ea0e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::begin() const@plt>
    0x242577a: mov    rbx,rax
    0x242577d: mov    rdi,rbp
    0x2425780: call   1f0c360 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::end() const@plt>
    0x2425785: mov    r12,rax
    0x2425788: cmp    rbx,r12
    0x242578b: je     24257fb
    0x242578d: mov    r15,rsp
    0x2425790: mov    rdi,QWORD PTR [rbx]
    0x2425793: call   1e39930 <GameCore::Definition::Difficulty::GetTypeName() const@plt>
    0x2425798: mov    rbp,rax
    0x242579b: mov    rdi,rbp
    0x242579e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x24257a3: movzx  ecx,BYTE PTR [rsp]
    0x24257a7: test   cl,0x1
    0x24257aa: je     24257c0
    0x24257ac: mov    rcx,QWORD PTR [rsp+0x8]
    0x24257b1: cmp    rax,rcx
    0x24257b4: je     24257ca
    0x24257b6: jmp    24257e5
    0x24257b8: nop    DWORD PTR [rax+rax*1+0x0]
    0x24257c0: shr    cl,1
    0x24257c2: movzx  ecx,cl
    0x24257c5: cmp    rax,rcx
    0x24257c8: jne    24257e5
    0x24257ca: xor    esi,esi
    0x24257cc: mov    rdx,0xffffffffffffffff
    0x24257d3: mov    rdi,r15
    0x24257d6: mov    rcx,rbp
    0x24257d9: mov    r8,rax
    0x24257dc: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x24257e1: test   eax,eax
    0x24257e3: je     24257f0
    0x24257e5: add    rbx,0x8
    0x24257e9: cmp    r12,rbx
    0x24257ec: jne    2425790
    0x24257ee: jmp    24257fb
    0x24257f0: mov    rdi,QWORD PTR [rbx]
    0x24257f3: call   1e411d0 <GameCore::Definition::Difficulty::GetCollectionIndex() const@plt>
    0x24257f8: mov    r14d,eax
    0x24257fb: mov    rdi,rsp
    0x24257fe: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2425803: mov    eax,r14d
    0x2425806: add    rsp,0x20
    0x242580a: pop    rbx
    0x242580b: pop    r12
    0x242580d: pop    r14
    0x242580f: pop    r15
    0x2425811: pop    rbp
    0x2425812: ret
    0x2425813: jmp    242581d
    0x2425815: mov    rdi,rax
    0x2425818: call   1fcd1f0 <__clang_call_terminate>
    0x242581d: mov    rbx,rax
    0x2425820: mov    rdi,rsp
    0x2425823: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2425828: mov    rdi,rbx
    0x242582b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2425740);
}

// XP2 pending 0x2426380
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>">) const {
    /* XP2 assembly
    0x2426380: push   rbp
    0x2426381: push   r15
    0x2426383: push   r14
    0x2426385: push   r12
    0x2426387: push   rbx
    0x2426388: sub    rsp,0x20
    0x242638c: mov    r14d,r8d
    0x242638f: mov    rbp,rcx
    0x2426392: xorps  xmm0,xmm0
    0x2426395: movaps XMMWORD PTR [rsp],xmm0
    0x2426399: mov    QWORD PTR [rsp+0x10],0x0
    0x24263a2: mov    rcx,rsp
    0x24263a5: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x24263aa: test   al,al
    0x24263ac: je     242643b
    0x24263b2: mov    rdi,rbp
    0x24263b5: call   1e517d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::begin() const@plt>
    0x24263ba: mov    rbx,rax
    0x24263bd: mov    rdi,rbp
    0x24263c0: call   1ed2bf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::end() const@plt>
    0x24263c5: mov    r12,rax
    0x24263c8: cmp    rbx,r12
    0x24263cb: je     242643b
    0x24263cd: mov    r15,rsp
    0x24263d0: mov    rdi,QWORD PTR [rbx]
    0x24263d3: call   1e3cbc0 <GameCore::Definition::Leader::GetTypeName() const@plt>
    0x24263d8: mov    rbp,rax
    0x24263db: mov    rdi,rbp
    0x24263de: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x24263e3: movzx  ecx,BYTE PTR [rsp]
    0x24263e7: test   cl,0x1
    0x24263ea: je     2426400
    0x24263ec: mov    rcx,QWORD PTR [rsp+0x8]
    0x24263f1: cmp    rax,rcx
    0x24263f4: je     242640a
    0x24263f6: jmp    2426425
    0x24263f8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2426400: shr    cl,1
    0x2426402: movzx  ecx,cl
    0x2426405: cmp    rax,rcx
    0x2426408: jne    2426425
    0x242640a: xor    esi,esi
    0x242640c: mov    rdx,0xffffffffffffffff
    0x2426413: mov    rdi,r15
    0x2426416: mov    rcx,rbp
    0x2426419: mov    r8,rax
    0x242641c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x2426421: test   eax,eax
    0x2426423: je     2426430
    0x2426425: add    rbx,0x8
    0x2426429: cmp    r12,rbx
    0x242642c: jne    24263d0
    0x242642e: jmp    242643b
    0x2426430: mov    rdi,QWORD PTR [rbx]
    0x2426433: call   1e947a0 <GameCore::Definition::Leader::GetCollectionIndex() const@plt>
    0x2426438: mov    r14d,eax
    0x242643b: mov    rdi,rsp
    0x242643e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2426443: mov    eax,r14d
    0x2426446: add    rsp,0x20
    0x242644a: pop    rbx
    0x242644b: pop    r12
    0x242644d: pop    r14
    0x242644f: pop    r15
    0x2426451: pop    rbp
    0x2426452: ret
    0x2426453: jmp    242645d
    0x2426455: mov    rdi,rax
    0x2426458: call   1fcd1f0 <__clang_call_terminate>
    0x242645d: mov    rbx,rax
    0x2426460: mov    rdi,rsp
    0x2426463: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2426468: mov    rdi,rbx
    0x242646b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2426380);
}

// XP2 pending 0x2426630
uint64_t ArgumentProcessor::GetDefinitionHash(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>"> & definitions, uint64_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>">) const {
    /* XP2 assembly
    0x2426630: push   r15
    0x2426632: push   r14
    0x2426634: push   r13
    0x2426636: push   r12
    0x2426638: push   rbx
    0x2426639: sub    rsp,0x20
    0x242663d: mov    r14,r8
    0x2426640: mov    r15,rcx
    0x2426643: xorps  xmm0,xmm0
    0x2426646: movaps XMMWORD PTR [rsp],xmm0
    0x242664a: mov    QWORD PTR [rsp+0x10],0x0
    0x2426653: mov    rcx,rsp
    0x2426656: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x242665b: test   al,al
    0x242665d: je     24266fb
    0x2426663: mov    rdi,r15
    0x2426666: call   1f945b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::begin() const@plt>
    0x242666b: mov    rbx,rax
    0x242666e: mov    rdi,r15
    0x2426671: call   1f62540 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::end() const@plt>
    0x2426676: mov    r15,rax
    0x2426679: cmp    rbx,r15
    0x242667c: je     24266fb
    0x242667e: mov    r12,rsp
    0x2426681: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2426690: mov    rdi,QWORD PTR [rbx]
    0x2426693: call   1f1ca90 <GameCore::Definition::Civilization::GetTypeName() const@plt>
    0x2426698: mov    r13,rax
    0x242669b: mov    rdi,r13
    0x242669e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x24266a3: movzx  ecx,BYTE PTR [rsp]
    0x24266a7: test   cl,0x1
    0x24266aa: je     24266c0
    0x24266ac: mov    rcx,QWORD PTR [rsp+0x8]
    0x24266b1: cmp    rax,rcx
    0x24266b4: je     24266ca
    0x24266b6: jmp    24266e5
    0x24266b8: nop    DWORD PTR [rax+rax*1+0x0]
    0x24266c0: shr    cl,1
    0x24266c2: movzx  ecx,cl
    0x24266c5: cmp    rax,rcx
    0x24266c8: jne    24266e5
    0x24266ca: xor    esi,esi
    0x24266cc: mov    rdx,0xffffffffffffffff
    0x24266d3: mov    rdi,r12
    0x24266d6: mov    rcx,r13
    0x24266d9: mov    r8,rax
    0x24266dc: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x24266e1: test   eax,eax
    0x24266e3: je     24266f0
    0x24266e5: add    rbx,0x8
    0x24266e9: cmp    r15,rbx
    0x24266ec: jne    2426690
    0x24266ee: jmp    24266fb
    0x24266f0: mov    rdi,QWORD PTR [rbx]
    0x24266f3: call   1f46f60 <GameCore::Definition::Civilization::GetTypeHash() const@plt>
    0x24266f8: mov    r14d,eax
    0x24266fb: mov    rdi,rsp
    0x24266fe: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2426703: mov    rax,r14
    0x2426706: add    rsp,0x20
    0x242670a: pop    rbx
    0x242670b: pop    r12
    0x242670d: pop    r13
    0x242670f: pop    r14
    0x2426711: pop    r15
    0x2426713: ret
    0x2426714: jmp    242671e
    0x2426716: mov    rdi,rax
    0x2426719: call   1fcd1f0 <__clang_call_terminate>
    0x242671e: mov    rbx,rax
    0x2426721: mov    rdi,rsp
    0x2426724: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2426729: mov    rdi,rbx
    0x242672c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2426630);
}

// XP2 pending 0x2426740
uint64_t ArgumentProcessor::GetDefinitionHash(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>"> & definitions, uint64_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>">) const {
    /* XP2 assembly
    0x2426740: push   r15
    0x2426742: push   r14
    0x2426744: push   r13
    0x2426746: push   r12
    0x2426748: push   rbx
    0x2426749: sub    rsp,0x20
    0x242674d: mov    r14,r8
    0x2426750: mov    r15,rcx
    0x2426753: xorps  xmm0,xmm0
    0x2426756: movaps XMMWORD PTR [rsp],xmm0
    0x242675a: mov    QWORD PTR [rsp+0x10],0x0
    0x2426763: mov    rcx,rsp
    0x2426766: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x242676b: test   al,al
    0x242676d: je     242680b
    0x2426773: mov    rdi,r15
    0x2426776: call   1e517d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::begin() const@plt>
    0x242677b: mov    rbx,rax
    0x242677e: mov    rdi,r15
    0x2426781: call   1ed2bf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::end() const@plt>
    0x2426786: mov    r15,rax
    0x2426789: cmp    rbx,r15
    0x242678c: je     242680b
    0x242678e: mov    r12,rsp
    0x2426791: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x24267a0: mov    rdi,QWORD PTR [rbx]
    0x24267a3: call   1e3cbc0 <GameCore::Definition::Leader::GetTypeName() const@plt>
    0x24267a8: mov    r13,rax
    0x24267ab: mov    rdi,r13
    0x24267ae: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x24267b3: movzx  ecx,BYTE PTR [rsp]
    0x24267b7: test   cl,0x1
    0x24267ba: je     24267d0
    0x24267bc: mov    rcx,QWORD PTR [rsp+0x8]
    0x24267c1: cmp    rax,rcx
    0x24267c4: je     24267da
    0x24267c6: jmp    24267f5
    0x24267c8: nop    DWORD PTR [rax+rax*1+0x0]
    0x24267d0: shr    cl,1
    0x24267d2: movzx  ecx,cl
    0x24267d5: cmp    rax,rcx
    0x24267d8: jne    24267f5
    0x24267da: xor    esi,esi
    0x24267dc: mov    rdx,0xffffffffffffffff
    0x24267e3: mov    rdi,r12
    0x24267e6: mov    rcx,r13
    0x24267e9: mov    r8,rax
    0x24267ec: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x24267f1: test   eax,eax
    0x24267f3: je     2426800
    0x24267f5: add    rbx,0x8
    0x24267f9: cmp    r15,rbx
    0x24267fc: jne    24267a0
    0x24267fe: jmp    242680b
    0x2426800: mov    rdi,QWORD PTR [rbx]
    0x2426803: call   1e115e0 <GameCore::Definition::Leader::GetTypeHash() const@plt>
    0x2426808: mov    r14d,eax
    0x242680b: mov    rdi,rsp
    0x242680e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2426813: mov    rax,r14
    0x2426816: add    rsp,0x20
    0x242681a: pop    rbx
    0x242681b: pop    r12
    0x242681d: pop    r13
    0x242681f: pop    r14
    0x2426821: pop    r15
    0x2426823: ret
    0x2426824: jmp    242682e
    0x2426826: mov    rdi,rax
    0x2426829: call   1fcd1f0 <__clang_call_terminate>
    0x242682e: mov    rbx,rax
    0x2426831: mov    rdi,rsp
    0x2426834: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2426839: mov    rdi,rbx
    0x242683c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2426740);
}

// XP2 pending 0x2426f40
::xp2::Type<"std::__1::array<unsigned int, 32>::iterator"> ArgumentProcessor::GetDefinitionIndices(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>"> & definitions, ::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentIndexList"> & values, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>">) const {
    /* XP2 assembly
    0x2426f40: push   rbp
    0x2426f41: push   r15
    0x2426f43: push   r14
    0x2426f45: push   r13
    0x2426f47: push   r12
    0x2426f49: push   rbx
    0x2426f4a: sub    rsp,0x318
    0x2426f51: mov    QWORD PTR [rsp+0x8],r8
    0x2426f56: mov    r15,rcx
    0x2426f59: mov    r12,rdx
    0x2426f5c: mov    rbp,rsi
    0x2426f5f: mov    rbx,rdi
    0x2426f62: lea    r13,[rsp+0x18]
    0x2426f67: mov    rdi,r13
    0x2426f6a: call   1f856b0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::array()@plt>
    0x2426f6f: mov    rdi,rbx
    0x2426f72: mov    rsi,rbp
    0x2426f75: mov    rdx,r12
    0x2426f78: mov    rcx,r13
    0x2426f7b: call   1e2a4f0 <GameEffects::ArgumentProcessor::GetStringValues(eastl::basic_string_view<char>, std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>&) const@plt>
    0x2426f80: mov    rcx,rax
    0x2426f83: xor    r14d,r14d
    0x2426f86: cmp    r13,rcx
    0x2426f89: je     242703b
    0x2426f8f: mov    QWORD PTR [rsp+0x10],rcx
    0x2426f94: mov    rdi,r15
    0x2426f97: call   1e03ba0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::begin() const@plt>
    0x2426f9c: mov    rbx,rax
    0x2426f9f: mov    rdi,r15
    0x2426fa2: call   1e2dd70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::end() const@plt>
    0x2426fa7: mov    rbp,rax
    0x2426faa: cmp    rbx,rbp
    0x2426fad: je     2427029
    0x2426faf: nop
    0x2426fb0: mov    rdi,QWORD PTR [rbx]
    0x2426fb3: call   1eb3140 <GameCore::Definition::Resource::GetTypeName() const@plt>
    0x2426fb8: mov    r12,rax
    0x2426fbb: mov    rdi,r12
    0x2426fbe: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2426fc3: movzx  ecx,BYTE PTR [r13+0x0]
    0x2426fc8: test   cl,0x1
    0x2426fcb: je     2426fe0
    0x2426fcd: mov    rcx,QWORD PTR [r13+0x8]
    0x2426fd1: cmp    rax,rcx
    0x2426fd4: je     2426fea
    0x2426fd6: jmp    2427020
    0x2426fd8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2426fe0: shr    cl,1
    0x2426fe2: movzx  ecx,cl
    0x2426fe5: cmp    rax,rcx
    0x2426fe8: jne    2427020
    0x2426fea: xor    esi,esi
    0x2426fec: mov    rdx,0xffffffffffffffff
    0x2426ff3: mov    rdi,r13
    0x2426ff6: mov    rcx,r12
    0x2426ff9: mov    r8,rax
    0x2426ffc: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x2427001: test   eax,eax
    0x2427003: jne    2427020
    0x2427005: mov    rdi,QWORD PTR [rbx]
    0x2427008: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x242700d: mov    ecx,r14d
    0x2427010: mov    rdx,QWORD PTR [rsp+0x8]
    0x2427015: mov    DWORD PTR [rdx+rcx*4],eax
    0x2427018: add    r14d,0x1
    0x242701c: nop    DWORD PTR [rax+0x0]
    0x2427020: add    rbx,0x8
    0x2427024: cmp    rbp,rbx
    0x2427027: jne    2426fb0
    0x2427029: add    r13,0x18
    0x242702d: mov    rcx,QWORD PTR [rsp+0x10]
    0x2427032: cmp    r13,rcx
    0x2427035: jne    2426f94
    0x242703b: mov    eax,r14d
    0x242703e: mov    rcx,QWORD PTR [rsp+0x8]
    0x2427043: lea    rbx,[rcx+rax*4]
    0x2427047: lea    rdi,[rsp+0x18]
    0x242704c: call   1e5a1f0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::~array()@plt>
    0x2427051: mov    rax,rbx
    0x2427054: add    rsp,0x318
    0x242705b: pop    rbx
    0x242705c: pop    r12
    0x242705e: pop    r13
    0x2427060: pop    r14
    0x2427062: pop    r15
    0x2427064: pop    rbp
    0x2427065: ret
    0x2427066: jmp    2427070
    0x2427068: mov    rdi,rax
    0x242706b: call   1fcd1f0 <__clang_call_terminate>
    0x2427070: mov    rbx,rax
    0x2427073: lea    rdi,[rsp+0x18]
    0x2427078: call   1e5a1f0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::~array()@plt>
    0x242707d: mov    rdi,rbx
    0x2427080: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2426f40);
}

// XP2 pending 0x2427160
uint64_t ArgumentProcessor::GetDefinitionHash(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>"> & definitions, uint64_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>">) const {
    /* XP2 assembly
    0x2427160: push   r15
    0x2427162: push   r14
    0x2427164: push   r13
    0x2427166: push   r12
    0x2427168: push   rbx
    0x2427169: sub    rsp,0x20
    0x242716d: mov    r14,r8
    0x2427170: mov    r15,rcx
    0x2427173: xorps  xmm0,xmm0
    0x2427176: movaps XMMWORD PTR [rsp],xmm0
    0x242717a: mov    QWORD PTR [rsp+0x10],0x0
    0x2427183: mov    rcx,rsp
    0x2427186: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x242718b: test   al,al
    0x242718d: je     242722b
    0x2427193: mov    rdi,r15
    0x2427196: call   1ef8120 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::begin() const@plt>
    0x242719b: mov    rbx,rax
    0x242719e: mov    rdi,r15
    0x24271a1: call   1ed0930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::end() const@plt>
    0x24271a6: mov    r15,rax
    0x24271a9: cmp    rbx,r15
    0x24271ac: je     242722b
    0x24271ae: mov    r12,rsp
    0x24271b1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x24271c0: mov    rdi,QWORD PTR [rbx]
    0x24271c3: call   1f163c0 <GameCore::Definition::TerrainClass::GetTypeName() const@plt>
    0x24271c8: mov    r13,rax
    0x24271cb: mov    rdi,r13
    0x24271ce: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x24271d3: movzx  ecx,BYTE PTR [rsp]
    0x24271d7: test   cl,0x1
    0x24271da: je     24271f0
    0x24271dc: mov    rcx,QWORD PTR [rsp+0x8]
    0x24271e1: cmp    rax,rcx
    0x24271e4: je     24271fa
    0x24271e6: jmp    2427215
    0x24271e8: nop    DWORD PTR [rax+rax*1+0x0]
    0x24271f0: shr    cl,1
    0x24271f2: movzx  ecx,cl
    0x24271f5: cmp    rax,rcx
    0x24271f8: jne    2427215
    0x24271fa: xor    esi,esi
    0x24271fc: mov    rdx,0xffffffffffffffff
    0x2427203: mov    rdi,r12
    0x2427206: mov    rcx,r13
    0x2427209: mov    r8,rax
    0x242720c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x2427211: test   eax,eax
    0x2427213: je     2427220
    0x2427215: add    rbx,0x8
    0x2427219: cmp    r15,rbx
    0x242721c: jne    24271c0
    0x242721e: jmp    242722b
    0x2427220: mov    rdi,QWORD PTR [rbx]
    0x2427223: call   1e6cfc0 <GameCore::Definition::TerrainClass::GetTypeHash() const@plt>
    0x2427228: mov    r14d,eax
    0x242722b: mov    rdi,rsp
    0x242722e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2427233: mov    rax,r14
    0x2427236: add    rsp,0x20
    0x242723a: pop    rbx
    0x242723b: pop    r12
    0x242723d: pop    r13
    0x242723f: pop    r14
    0x2427241: pop    r15
    0x2427243: ret
    0x2427244: jmp    242724e
    0x2427246: mov    rdi,rax
    0x2427249: call   1fcd1f0 <__clang_call_terminate>
    0x242724e: mov    rbx,rax
    0x2427251: mov    rdi,rsp
    0x2427254: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2427259: mov    rdi,rbx
    0x242725c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2427160);
}

// XP2 pending 0x2427970
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>">) const {
    /* XP2 assembly
    0x2427970: push   rbp
    0x2427971: push   r15
    0x2427973: push   r14
    0x2427975: push   r12
    0x2427977: push   rbx
    0x2427978: sub    rsp,0x20
    0x242797c: mov    r14d,r8d
    0x242797f: mov    rbp,rcx
    0x2427982: xorps  xmm0,xmm0
    0x2427985: movaps XMMWORD PTR [rsp],xmm0
    0x2427989: mov    QWORD PTR [rsp+0x10],0x0
    0x2427992: mov    rcx,rsp
    0x2427995: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x242799a: test   al,al
    0x242799c: je     2427a2b
    0x24279a2: mov    rdi,rbp
    0x24279a5: call   1f851e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::begin() const@plt>
    0x24279aa: mov    rbx,rax
    0x24279ad: mov    rdi,rbp
    0x24279b0: call   1ea5950 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::end() const@plt>
    0x24279b5: mov    r12,rax
    0x24279b8: cmp    rbx,r12
    0x24279bb: je     2427a2b
    0x24279bd: mov    r15,rsp
    0x24279c0: mov    rdi,QWORD PTR [rbx]
    0x24279c3: call   1ec8a60 <GameCore::Definition::UnitPromotion::GetTypeName() const@plt>
    0x24279c8: mov    rbp,rax
    0x24279cb: mov    rdi,rbp
    0x24279ce: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x24279d3: movzx  ecx,BYTE PTR [rsp]
    0x24279d7: test   cl,0x1
    0x24279da: je     24279f0
    0x24279dc: mov    rcx,QWORD PTR [rsp+0x8]
    0x24279e1: cmp    rax,rcx
    0x24279e4: je     24279fa
    0x24279e6: jmp    2427a15
    0x24279e8: nop    DWORD PTR [rax+rax*1+0x0]
    0x24279f0: shr    cl,1
    0x24279f2: movzx  ecx,cl
    0x24279f5: cmp    rax,rcx
    0x24279f8: jne    2427a15
    0x24279fa: xor    esi,esi
    0x24279fc: mov    rdx,0xffffffffffffffff
    0x2427a03: mov    rdi,r15
    0x2427a06: mov    rcx,rbp
    0x2427a09: mov    r8,rax
    0x2427a0c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x2427a11: test   eax,eax
    0x2427a13: je     2427a20
    0x2427a15: add    rbx,0x8
    0x2427a19: cmp    r12,rbx
    0x2427a1c: jne    24279c0
    0x2427a1e: jmp    2427a2b
    0x2427a20: mov    rdi,QWORD PTR [rbx]
    0x2427a23: call   1efdff0 <GameCore::Definition::UnitPromotion::GetCollectionIndex() const@plt>
    0x2427a28: mov    r14d,eax
    0x2427a2b: mov    rdi,rsp
    0x2427a2e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2427a33: mov    eax,r14d
    0x2427a36: add    rsp,0x20
    0x2427a3a: pop    rbx
    0x2427a3b: pop    r12
    0x2427a3d: pop    r14
    0x2427a3f: pop    r15
    0x2427a41: pop    rbp
    0x2427a42: ret
    0x2427a43: jmp    2427a4d
    0x2427a45: mov    rdi,rax
    0x2427a48: call   1fcd1f0 <__clang_call_terminate>
    0x2427a4d: mov    rbx,rax
    0x2427a50: mov    rdi,rsp
    0x2427a53: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2427a58: mov    rdi,rbx
    0x2427a5b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2427970);
}

// XP2 pending 0x2428190
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>">) const {
    /* XP2 assembly
    0x2428190: push   rbp
    0x2428191: push   r15
    0x2428193: push   r14
    0x2428195: push   r12
    0x2428197: push   rbx
    0x2428198: sub    rsp,0x20
    0x242819c: mov    r14d,r8d
    0x242819f: mov    rbp,rcx
    0x24281a2: xorps  xmm0,xmm0
    0x24281a5: movaps XMMWORD PTR [rsp],xmm0
    0x24281a9: mov    QWORD PTR [rsp+0x10],0x0
    0x24281b2: mov    rcx,rsp
    0x24281b5: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x24281ba: test   al,al
    0x24281bc: je     242824b
    0x24281c2: mov    rdi,rbp
    0x24281c5: call   1ef4400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::begin() const@plt>
    0x24281ca: mov    rbx,rax
    0x24281cd: mov    rdi,rbp
    0x24281d0: call   1f25c50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::DiplomaticAction>::end() const@plt>
    0x24281d5: mov    r12,rax
    0x24281d8: cmp    rbx,r12
    0x24281db: je     242824b
    0x24281dd: mov    r15,rsp
    0x24281e0: mov    rdi,QWORD PTR [rbx]
    0x24281e3: call   1e85fe0 <GameCore::Definition::DiplomaticAction::GetTypeName() const@plt>
    0x24281e8: mov    rbp,rax
    0x24281eb: mov    rdi,rbp
    0x24281ee: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x24281f3: movzx  ecx,BYTE PTR [rsp]
    0x24281f7: test   cl,0x1
    0x24281fa: je     2428210
    0x24281fc: mov    rcx,QWORD PTR [rsp+0x8]
    0x2428201: cmp    rax,rcx
    0x2428204: je     242821a
    0x2428206: jmp    2428235
    0x2428208: nop    DWORD PTR [rax+rax*1+0x0]
    0x2428210: shr    cl,1
    0x2428212: movzx  ecx,cl
    0x2428215: cmp    rax,rcx
    0x2428218: jne    2428235
    0x242821a: xor    esi,esi
    0x242821c: mov    rdx,0xffffffffffffffff
    0x2428223: mov    rdi,r15
    0x2428226: mov    rcx,rbp
    0x2428229: mov    r8,rax
    0x242822c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x2428231: test   eax,eax
    0x2428233: je     2428240
    0x2428235: add    rbx,0x8
    0x2428239: cmp    r12,rbx
    0x242823c: jne    24281e0
    0x242823e: jmp    242824b
    0x2428240: mov    rdi,QWORD PTR [rbx]
    0x2428243: call   1f55530 <GameCore::Definition::DiplomaticAction::GetCollectionIndex() const@plt>
    0x2428248: mov    r14d,eax
    0x242824b: mov    rdi,rsp
    0x242824e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2428253: mov    eax,r14d
    0x2428256: add    rsp,0x20
    0x242825a: pop    rbx
    0x242825b: pop    r12
    0x242825d: pop    r14
    0x242825f: pop    r15
    0x2428261: pop    rbp
    0x2428262: ret
    0x2428263: jmp    242826d
    0x2428265: mov    rdi,rax
    0x2428268: call   1fcd1f0 <__clang_call_terminate>
    0x242826d: mov    rbx,rax
    0x2428270: mov    rdi,rsp
    0x2428273: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2428278: mov    rdi,rbx
    0x242827b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2428190);
}

// XP2 pending 0x24299d0
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>">) const {
    /* XP2 assembly
    0x24299d0: push   rbp
    0x24299d1: push   r15
    0x24299d3: push   r14
    0x24299d5: push   r12
    0x24299d7: push   rbx
    0x24299d8: sub    rsp,0x20
    0x24299dc: mov    r14d,r8d
    0x24299df: mov    rbp,rcx
    0x24299e2: xorps  xmm0,xmm0
    0x24299e5: movaps XMMWORD PTR [rsp],xmm0
    0x24299e9: mov    QWORD PTR [rsp+0x10],0x0
    0x24299f2: mov    rcx,rsp
    0x24299f5: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x24299fa: test   al,al
    0x24299fc: je     2429a8b
    0x2429a02: mov    rdi,rbp
    0x2429a05: call   1f97fd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::begin() const@plt>
    0x2429a0a: mov    rbx,rax
    0x2429a0d: mov    rdi,rbp
    0x2429a10: call   1e81cb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::end() const@plt>
    0x2429a15: mov    r12,rax
    0x2429a18: cmp    rbx,r12
    0x2429a1b: je     2429a8b
    0x2429a1d: mov    r15,rsp
    0x2429a20: mov    rdi,QWORD PTR [rbx]
    0x2429a23: call   1e7e660 <GameCore::Definition::GovernorPromotion::GetTypeName() const@plt>
    0x2429a28: mov    rbp,rax
    0x2429a2b: mov    rdi,rbp
    0x2429a2e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2429a33: movzx  ecx,BYTE PTR [rsp]
    0x2429a37: test   cl,0x1
    0x2429a3a: je     2429a50
    0x2429a3c: mov    rcx,QWORD PTR [rsp+0x8]
    0x2429a41: cmp    rax,rcx
    0x2429a44: je     2429a5a
    0x2429a46: jmp    2429a75
    0x2429a48: nop    DWORD PTR [rax+rax*1+0x0]
    0x2429a50: shr    cl,1
    0x2429a52: movzx  ecx,cl
    0x2429a55: cmp    rax,rcx
    0x2429a58: jne    2429a75
    0x2429a5a: xor    esi,esi
    0x2429a5c: mov    rdx,0xffffffffffffffff
    0x2429a63: mov    rdi,r15
    0x2429a66: mov    rcx,rbp
    0x2429a69: mov    r8,rax
    0x2429a6c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x2429a71: test   eax,eax
    0x2429a73: je     2429a80
    0x2429a75: add    rbx,0x8
    0x2429a79: cmp    r12,rbx
    0x2429a7c: jne    2429a20
    0x2429a7e: jmp    2429a8b
    0x2429a80: mov    rdi,QWORD PTR [rbx]
    0x2429a83: call   1f9a420 <GameCore::Definition::GovernorPromotion::GetCollectionIndex() const@plt>
    0x2429a88: mov    r14d,eax
    0x2429a8b: mov    rdi,rsp
    0x2429a8e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2429a93: mov    eax,r14d
    0x2429a96: add    rsp,0x20
    0x2429a9a: pop    rbx
    0x2429a9b: pop    r12
    0x2429a9d: pop    r14
    0x2429a9f: pop    r15
    0x2429aa1: pop    rbp
    0x2429aa2: ret
    0x2429aa3: jmp    2429aad
    0x2429aa5: mov    rdi,rax
    0x2429aa8: call   1fcd1f0 <__clang_call_terminate>
    0x2429aad: mov    rbx,rax
    0x2429ab0: mov    rdi,rsp
    0x2429ab3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2429ab8: mov    rdi,rbx
    0x2429abb: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x24299d0);
}

// XP2 pending 0x242a170
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>">) const {
    /* XP2 assembly
    0x242a170: push   rbp
    0x242a171: push   r15
    0x242a173: push   r14
    0x242a175: push   r12
    0x242a177: push   rbx
    0x242a178: sub    rsp,0x20
    0x242a17c: mov    r14d,r8d
    0x242a17f: mov    rbp,rcx
    0x242a182: xorps  xmm0,xmm0
    0x242a185: movaps XMMWORD PTR [rsp],xmm0
    0x242a189: mov    QWORD PTR [rsp+0x10],0x0
    0x242a192: mov    rcx,rsp
    0x242a195: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x242a19a: test   al,al
    0x242a19c: je     242a22b
    0x242a1a2: mov    rdi,rbp
    0x242a1a5: call   1ec41a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::begin() const@plt>
    0x242a1aa: mov    rbx,rax
    0x242a1ad: mov    rdi,rbp
    0x242a1b0: call   1e68b50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::end() const@plt>
    0x242a1b5: mov    r12,rax
    0x242a1b8: cmp    rbx,r12
    0x242a1bb: je     242a22b
    0x242a1bd: mov    r15,rsp
    0x242a1c0: mov    rdi,QWORD PTR [rbx]
    0x242a1c3: call   1ecced0 <GameCore::Definition::GreatPersonIndividual::GetTypeName() const@plt>
    0x242a1c8: mov    rbp,rax
    0x242a1cb: mov    rdi,rbp
    0x242a1ce: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x242a1d3: movzx  ecx,BYTE PTR [rsp]
    0x242a1d7: test   cl,0x1
    0x242a1da: je     242a1f0
    0x242a1dc: mov    rcx,QWORD PTR [rsp+0x8]
    0x242a1e1: cmp    rax,rcx
    0x242a1e4: je     242a1fa
    0x242a1e6: jmp    242a215
    0x242a1e8: nop    DWORD PTR [rax+rax*1+0x0]
    0x242a1f0: shr    cl,1
    0x242a1f2: movzx  ecx,cl
    0x242a1f5: cmp    rax,rcx
    0x242a1f8: jne    242a215
    0x242a1fa: xor    esi,esi
    0x242a1fc: mov    rdx,0xffffffffffffffff
    0x242a203: mov    rdi,r15
    0x242a206: mov    rcx,rbp
    0x242a209: mov    r8,rax
    0x242a20c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x242a211: test   eax,eax
    0x242a213: je     242a220
    0x242a215: add    rbx,0x8
    0x242a219: cmp    r12,rbx
    0x242a21c: jne    242a1c0
    0x242a21e: jmp    242a22b
    0x242a220: mov    rdi,QWORD PTR [rbx]
    0x242a223: call   1e26a80 <GameCore::Definition::GreatPersonIndividual::GetCollectionIndex() const@plt>
    0x242a228: mov    r14d,eax
    0x242a22b: mov    rdi,rsp
    0x242a22e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242a233: mov    eax,r14d
    0x242a236: add    rsp,0x20
    0x242a23a: pop    rbx
    0x242a23b: pop    r12
    0x242a23d: pop    r14
    0x242a23f: pop    r15
    0x242a241: pop    rbp
    0x242a242: ret
    0x242a243: jmp    242a24d
    0x242a245: mov    rdi,rax
    0x242a248: call   1fcd1f0 <__clang_call_terminate>
    0x242a24d: mov    rbx,rax
    0x242a250: mov    rdi,rsp
    0x242a253: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242a258: mov    rdi,rbx
    0x242a25b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x242a170);
}

// XP2 pending 0x242aee0
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>">) const {
    /* XP2 assembly
    0x242aee0: push   rbp
    0x242aee1: push   r15
    0x242aee3: push   r14
    0x242aee5: push   r12
    0x242aee7: push   rbx
    0x242aee8: sub    rsp,0x20
    0x242aeec: mov    r14d,r8d
    0x242aeef: mov    rbp,rcx
    0x242aef2: xorps  xmm0,xmm0
    0x242aef5: movaps XMMWORD PTR [rsp],xmm0
    0x242aef9: mov    QWORD PTR [rsp+0x10],0x0
    0x242af02: mov    rcx,rsp
    0x242af05: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x242af0a: test   al,al
    0x242af0c: je     242af9b
    0x242af12: mov    rdi,rbp
    0x242af15: call   1ec78a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::begin() const@plt>
    0x242af1a: mov    rbx,rax
    0x242af1d: mov    rdi,rbp
    0x242af20: call   1eb53b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::end() const@plt>
    0x242af25: mov    r12,rax
    0x242af28: cmp    rbx,r12
    0x242af2b: je     242af9b
    0x242af2d: mov    r15,rsp
    0x242af30: mov    rdi,QWORD PTR [rbx]
    0x242af33: call   1eb4bc0 <GameCore::Definition::Religion::GetTypeName() const@plt>
    0x242af38: mov    rbp,rax
    0x242af3b: mov    rdi,rbp
    0x242af3e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x242af43: movzx  ecx,BYTE PTR [rsp]
    0x242af47: test   cl,0x1
    0x242af4a: je     242af60
    0x242af4c: mov    rcx,QWORD PTR [rsp+0x8]
    0x242af51: cmp    rax,rcx
    0x242af54: je     242af6a
    0x242af56: jmp    242af85
    0x242af58: nop    DWORD PTR [rax+rax*1+0x0]
    0x242af60: shr    cl,1
    0x242af62: movzx  ecx,cl
    0x242af65: cmp    rax,rcx
    0x242af68: jne    242af85
    0x242af6a: xor    esi,esi
    0x242af6c: mov    rdx,0xffffffffffffffff
    0x242af73: mov    rdi,r15
    0x242af76: mov    rcx,rbp
    0x242af79: mov    r8,rax
    0x242af7c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x242af81: test   eax,eax
    0x242af83: je     242af90
    0x242af85: add    rbx,0x8
    0x242af89: cmp    r12,rbx
    0x242af8c: jne    242af30
    0x242af8e: jmp    242af9b
    0x242af90: mov    rdi,QWORD PTR [rbx]
    0x242af93: call   1e96100 <GameCore::Definition::Religion::GetCollectionIndex() const@plt>
    0x242af98: mov    r14d,eax
    0x242af9b: mov    rdi,rsp
    0x242af9e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242afa3: mov    eax,r14d
    0x242afa6: add    rsp,0x20
    0x242afaa: pop    rbx
    0x242afab: pop    r12
    0x242afad: pop    r14
    0x242afaf: pop    r15
    0x242afb1: pop    rbp
    0x242afb2: ret
    0x242afb3: jmp    242afbd
    0x242afb5: mov    rdi,rax
    0x242afb8: call   1fcd1f0 <__clang_call_terminate>
    0x242afbd: mov    rbx,rax
    0x242afc0: mov    rdi,rsp
    0x242afc3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242afc8: mov    rdi,rbx
    0x242afcb: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x242aee0);
}

// XP2 pending 0x242b0e0
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>">) const {
    /* XP2 assembly
    0x242b0e0: push   rbp
    0x242b0e1: push   r15
    0x242b0e3: push   r14
    0x242b0e5: push   r12
    0x242b0e7: push   rbx
    0x242b0e8: sub    rsp,0x20
    0x242b0ec: mov    r14d,r8d
    0x242b0ef: mov    rbp,rcx
    0x242b0f2: xorps  xmm0,xmm0
    0x242b0f5: movaps XMMWORD PTR [rsp],xmm0
    0x242b0f9: mov    QWORD PTR [rsp+0x10],0x0
    0x242b102: mov    rcx,rsp
    0x242b105: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x242b10a: test   al,al
    0x242b10c: je     242b19b
    0x242b112: mov    rdi,rbp
    0x242b115: call   1f945b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::begin() const@plt>
    0x242b11a: mov    rbx,rax
    0x242b11d: mov    rdi,rbp
    0x242b120: call   1f62540 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::end() const@plt>
    0x242b125: mov    r12,rax
    0x242b128: cmp    rbx,r12
    0x242b12b: je     242b19b
    0x242b12d: mov    r15,rsp
    0x242b130: mov    rdi,QWORD PTR [rbx]
    0x242b133: call   1f1ca90 <GameCore::Definition::Civilization::GetTypeName() const@plt>
    0x242b138: mov    rbp,rax
    0x242b13b: mov    rdi,rbp
    0x242b13e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x242b143: movzx  ecx,BYTE PTR [rsp]
    0x242b147: test   cl,0x1
    0x242b14a: je     242b160
    0x242b14c: mov    rcx,QWORD PTR [rsp+0x8]
    0x242b151: cmp    rax,rcx
    0x242b154: je     242b16a
    0x242b156: jmp    242b185
    0x242b158: nop    DWORD PTR [rax+rax*1+0x0]
    0x242b160: shr    cl,1
    0x242b162: movzx  ecx,cl
    0x242b165: cmp    rax,rcx
    0x242b168: jne    242b185
    0x242b16a: xor    esi,esi
    0x242b16c: mov    rdx,0xffffffffffffffff
    0x242b173: mov    rdi,r15
    0x242b176: mov    rcx,rbp
    0x242b179: mov    r8,rax
    0x242b17c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x242b181: test   eax,eax
    0x242b183: je     242b190
    0x242b185: add    rbx,0x8
    0x242b189: cmp    r12,rbx
    0x242b18c: jne    242b130
    0x242b18e: jmp    242b19b
    0x242b190: mov    rdi,QWORD PTR [rbx]
    0x242b193: call   1f39a30 <GameCore::Definition::Civilization::GetCollectionIndex() const@plt>
    0x242b198: mov    r14d,eax
    0x242b19b: mov    rdi,rsp
    0x242b19e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242b1a3: mov    eax,r14d
    0x242b1a6: add    rsp,0x20
    0x242b1aa: pop    rbx
    0x242b1ab: pop    r12
    0x242b1ad: pop    r14
    0x242b1af: pop    r15
    0x242b1b1: pop    rbp
    0x242b1b2: ret
    0x242b1b3: jmp    242b1bd
    0x242b1b5: mov    rdi,rax
    0x242b1b8: call   1fcd1f0 <__clang_call_terminate>
    0x242b1bd: mov    rbx,rax
    0x242b1c0: mov    rdi,rsp
    0x242b1c3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242b1c8: mov    rdi,rbx
    0x242b1cb: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x242b0e0);
}

// XP2 pending 0x242b740
uint64_t ArgumentProcessor::GetDefinitionHash(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>"> & definitions, uint64_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>">) const {
    /* XP2 assembly
    0x242b740: push   r15
    0x242b742: push   r14
    0x242b744: push   r13
    0x242b746: push   r12
    0x242b748: push   rbx
    0x242b749: sub    rsp,0x20
    0x242b74d: mov    r14,r8
    0x242b750: mov    r15,rcx
    0x242b753: xorps  xmm0,xmm0
    0x242b756: movaps XMMWORD PTR [rsp],xmm0
    0x242b75a: mov    QWORD PTR [rsp+0x10],0x0
    0x242b763: mov    rcx,rsp
    0x242b766: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x242b76b: test   al,al
    0x242b76d: je     242b80b
    0x242b773: mov    rdi,r15
    0x242b776: call   1f48b80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::begin() const@plt>
    0x242b77b: mov    rbx,rax
    0x242b77e: mov    rdi,r15
    0x242b781: call   1f9a170 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::end() const@plt>
    0x242b786: mov    r15,rax
    0x242b789: cmp    rbx,r15
    0x242b78c: je     242b80b
    0x242b78e: mov    r12,rsp
    0x242b791: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x242b7a0: mov    rdi,QWORD PTR [rbx]
    0x242b7a3: call   1e5dc00 <GameCore::Definition::RealismSetting::GetTypeName() const@plt>
    0x242b7a8: mov    r13,rax
    0x242b7ab: mov    rdi,r13
    0x242b7ae: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x242b7b3: movzx  ecx,BYTE PTR [rsp]
    0x242b7b7: test   cl,0x1
    0x242b7ba: je     242b7d0
    0x242b7bc: mov    rcx,QWORD PTR [rsp+0x8]
    0x242b7c1: cmp    rax,rcx
    0x242b7c4: je     242b7da
    0x242b7c6: jmp    242b7f5
    0x242b7c8: nop    DWORD PTR [rax+rax*1+0x0]
    0x242b7d0: shr    cl,1
    0x242b7d2: movzx  ecx,cl
    0x242b7d5: cmp    rax,rcx
    0x242b7d8: jne    242b7f5
    0x242b7da: xor    esi,esi
    0x242b7dc: mov    rdx,0xffffffffffffffff
    0x242b7e3: mov    rdi,r12
    0x242b7e6: mov    rcx,r13
    0x242b7e9: mov    r8,rax
    0x242b7ec: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x242b7f1: test   eax,eax
    0x242b7f3: je     242b800
    0x242b7f5: add    rbx,0x8
    0x242b7f9: cmp    r15,rbx
    0x242b7fc: jne    242b7a0
    0x242b7fe: jmp    242b80b
    0x242b800: mov    rdi,QWORD PTR [rbx]
    0x242b803: call   1e93cd0 <GameCore::Definition::RealismSetting::GetTypeHash() const@plt>
    0x242b808: mov    r14d,eax
    0x242b80b: mov    rdi,rsp
    0x242b80e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242b813: mov    rax,r14
    0x242b816: add    rsp,0x20
    0x242b81a: pop    rbx
    0x242b81b: pop    r12
    0x242b81d: pop    r13
    0x242b81f: pop    r14
    0x242b821: pop    r15
    0x242b823: ret
    0x242b824: jmp    242b82e
    0x242b826: mov    rdi,rax
    0x242b829: call   1fcd1f0 <__clang_call_terminate>
    0x242b82e: mov    rbx,rax
    0x242b831: mov    rdi,rsp
    0x242b834: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242b839: mov    rdi,rbx
    0x242b83c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x242b740);
}

// XP2 pending 0x242b8e0
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>">) const {
    /* XP2 assembly
    0x242b8e0: push   rbp
    0x242b8e1: push   r15
    0x242b8e3: push   r14
    0x242b8e5: push   r12
    0x242b8e7: push   rbx
    0x242b8e8: sub    rsp,0x20
    0x242b8ec: mov    r14d,r8d
    0x242b8ef: mov    rbp,rcx
    0x242b8f2: xorps  xmm0,xmm0
    0x242b8f5: movaps XMMWORD PTR [rsp],xmm0
    0x242b8f9: mov    QWORD PTR [rsp+0x10],0x0
    0x242b902: mov    rcx,rsp
    0x242b905: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x242b90a: test   al,al
    0x242b90c: je     242b99b
    0x242b912: mov    rdi,rbp
    0x242b915: call   1ebacd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::begin() const@plt>
    0x242b91a: mov    rbx,rax
    0x242b91d: mov    rdi,rbp
    0x242b920: call   1f1b4c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::end() const@plt>
    0x242b925: mov    r12,rax
    0x242b928: cmp    rbx,r12
    0x242b92b: je     242b99b
    0x242b92d: mov    r15,rsp
    0x242b930: mov    rdi,QWORD PTR [rbx]
    0x242b933: call   1f39c40 <GameCore::Definition::Government::GetTypeName() const@plt>
    0x242b938: mov    rbp,rax
    0x242b93b: mov    rdi,rbp
    0x242b93e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x242b943: movzx  ecx,BYTE PTR [rsp]
    0x242b947: test   cl,0x1
    0x242b94a: je     242b960
    0x242b94c: mov    rcx,QWORD PTR [rsp+0x8]
    0x242b951: cmp    rax,rcx
    0x242b954: je     242b96a
    0x242b956: jmp    242b985
    0x242b958: nop    DWORD PTR [rax+rax*1+0x0]
    0x242b960: shr    cl,1
    0x242b962: movzx  ecx,cl
    0x242b965: cmp    rax,rcx
    0x242b968: jne    242b985
    0x242b96a: xor    esi,esi
    0x242b96c: mov    rdx,0xffffffffffffffff
    0x242b973: mov    rdi,r15
    0x242b976: mov    rcx,rbp
    0x242b979: mov    r8,rax
    0x242b97c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x242b981: test   eax,eax
    0x242b983: je     242b990
    0x242b985: add    rbx,0x8
    0x242b989: cmp    r12,rbx
    0x242b98c: jne    242b930
    0x242b98e: jmp    242b99b
    0x242b990: mov    rdi,QWORD PTR [rbx]
    0x242b993: call   1f527a0 <GameCore::Definition::Government::GetCollectionIndex() const@plt>
    0x242b998: mov    r14d,eax
    0x242b99b: mov    rdi,rsp
    0x242b99e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242b9a3: mov    eax,r14d
    0x242b9a6: add    rsp,0x20
    0x242b9aa: pop    rbx
    0x242b9ab: pop    r12
    0x242b9ad: pop    r14
    0x242b9af: pop    r15
    0x242b9b1: pop    rbp
    0x242b9b2: ret
    0x242b9b3: jmp    242b9bd
    0x242b9b5: mov    rdi,rax
    0x242b9b8: call   1fcd1f0 <__clang_call_terminate>
    0x242b9bd: mov    rbx,rax
    0x242b9c0: mov    rdi,rsp
    0x242b9c3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242b9c8: mov    rdi,rbx
    0x242b9cb: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x242b8e0);
}

// XP2 pending 0x242b9d0
::xp2::Type<"std::__1::array<unsigned int, 32>::iterator"> ArgumentProcessor::GetDefinitionIndices(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>"> & definitions, ::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentIndexList"> & values, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>">) const {
    /* XP2 assembly
    0x242b9d0: push   rbp
    0x242b9d1: push   r15
    0x242b9d3: push   r14
    0x242b9d5: push   r13
    0x242b9d7: push   r12
    0x242b9d9: push   rbx
    0x242b9da: sub    rsp,0x318
    0x242b9e1: mov    QWORD PTR [rsp+0x8],r8
    0x242b9e6: mov    r15,rcx
    0x242b9e9: mov    r12,rdx
    0x242b9ec: mov    rbp,rsi
    0x242b9ef: mov    rbx,rdi
    0x242b9f2: lea    r13,[rsp+0x18]
    0x242b9f7: mov    rdi,r13
    0x242b9fa: call   1f856b0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::array()@plt>
    0x242b9ff: mov    rdi,rbx
    0x242ba02: mov    rsi,rbp
    0x242ba05: mov    rdx,r12
    0x242ba08: mov    rcx,r13
    0x242ba0b: call   1e2a4f0 <GameEffects::ArgumentProcessor::GetStringValues(eastl::basic_string_view<char>, std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>&) const@plt>
    0x242ba10: mov    rcx,rax
    0x242ba13: xor    r14d,r14d
    0x242ba16: cmp    r13,rcx
    0x242ba19: je     242bacb
    0x242ba1f: mov    QWORD PTR [rsp+0x10],rcx
    0x242ba24: mov    rdi,r15
    0x242ba27: call   1e80fa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::begin() const@plt>
    0x242ba2c: mov    rbx,rax
    0x242ba2f: mov    rdi,r15
    0x242ba32: call   1e128f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::end() const@plt>
    0x242ba37: mov    rbp,rax
    0x242ba3a: cmp    rbx,rbp
    0x242ba3d: je     242bab9
    0x242ba3f: nop
    0x242ba40: mov    rdi,QWORD PTR [rbx]
    0x242ba43: call   1f535f0 <GameCore::Definition::GovernmentSlot::GetTypeName() const@plt>
    0x242ba48: mov    r12,rax
    0x242ba4b: mov    rdi,r12
    0x242ba4e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x242ba53: movzx  ecx,BYTE PTR [r13+0x0]
    0x242ba58: test   cl,0x1
    0x242ba5b: je     242ba70
    0x242ba5d: mov    rcx,QWORD PTR [r13+0x8]
    0x242ba61: cmp    rax,rcx
    0x242ba64: je     242ba7a
    0x242ba66: jmp    242bab0
    0x242ba68: nop    DWORD PTR [rax+rax*1+0x0]
    0x242ba70: shr    cl,1
    0x242ba72: movzx  ecx,cl
    0x242ba75: cmp    rax,rcx
    0x242ba78: jne    242bab0
    0x242ba7a: xor    esi,esi
    0x242ba7c: mov    rdx,0xffffffffffffffff
    0x242ba83: mov    rdi,r13
    0x242ba86: mov    rcx,r12
    0x242ba89: mov    r8,rax
    0x242ba8c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x242ba91: test   eax,eax
    0x242ba93: jne    242bab0
    0x242ba95: mov    rdi,QWORD PTR [rbx]
    0x242ba98: call   1e31510 <GameCore::Definition::GovernmentSlot::GetCollectionIndex() const@plt>
    0x242ba9d: mov    ecx,r14d
    0x242baa0: mov    rdx,QWORD PTR [rsp+0x8]
    0x242baa5: mov    DWORD PTR [rdx+rcx*4],eax
    0x242baa8: add    r14d,0x1
    0x242baac: nop    DWORD PTR [rax+0x0]
    0x242bab0: add    rbx,0x8
    0x242bab4: cmp    rbp,rbx
    0x242bab7: jne    242ba40
    0x242bab9: add    r13,0x18
    0x242babd: mov    rcx,QWORD PTR [rsp+0x10]
    0x242bac2: cmp    r13,rcx
    0x242bac5: jne    242ba24
    0x242bacb: mov    eax,r14d
    0x242bace: mov    rcx,QWORD PTR [rsp+0x8]
    0x242bad3: lea    rbx,[rcx+rax*4]
    0x242bad7: lea    rdi,[rsp+0x18]
    0x242badc: call   1e5a1f0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::~array()@plt>
    0x242bae1: mov    rax,rbx
    0x242bae4: add    rsp,0x318
    0x242baeb: pop    rbx
    0x242baec: pop    r12
    0x242baee: pop    r13
    0x242baf0: pop    r14
    0x242baf2: pop    r15
    0x242baf4: pop    rbp
    0x242baf5: ret
    0x242baf6: jmp    242bb00
    0x242baf8: mov    rdi,rax
    0x242bafb: call   1fcd1f0 <__clang_call_terminate>
    0x242bb00: mov    rbx,rax
    0x242bb03: lea    rdi,[rsp+0x18]
    0x242bb08: call   1e5a1f0 <std::__1::array<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 32ul>::~array()@plt>
    0x242bb0d: mov    rdi,rbx
    0x242bb10: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x242b9d0);
}

// XP2 pending 0x242bc10
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>">) const {
    /* XP2 assembly
    0x242bc10: push   rbp
    0x242bc11: push   r15
    0x242bc13: push   r14
    0x242bc15: push   r12
    0x242bc17: push   rbx
    0x242bc18: sub    rsp,0x20
    0x242bc1c: mov    r14d,r8d
    0x242bc1f: mov    rbp,rcx
    0x242bc22: xorps  xmm0,xmm0
    0x242bc25: movaps XMMWORD PTR [rsp],xmm0
    0x242bc29: mov    QWORD PTR [rsp+0x10],0x0
    0x242bc32: mov    rcx,rsp
    0x242bc35: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x242bc3a: test   al,al
    0x242bc3c: je     242bccb
    0x242bc42: mov    rdi,rbp
    0x242bc45: call   1e22e40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::begin() const@plt>
    0x242bc4a: mov    rbx,rax
    0x242bc4d: mov    rdi,rbp
    0x242bc50: call   1e50360 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::end() const@plt>
    0x242bc55: mov    r12,rax
    0x242bc58: cmp    rbx,r12
    0x242bc5b: je     242bccb
    0x242bc5d: mov    r15,rsp
    0x242bc60: mov    rdi,QWORD PTR [rbx]
    0x242bc63: call   1f26430 <GameCore::Definition::Governor::GetTypeName() const@plt>
    0x242bc68: mov    rbp,rax
    0x242bc6b: mov    rdi,rbp
    0x242bc6e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x242bc73: movzx  ecx,BYTE PTR [rsp]
    0x242bc77: test   cl,0x1
    0x242bc7a: je     242bc90
    0x242bc7c: mov    rcx,QWORD PTR [rsp+0x8]
    0x242bc81: cmp    rax,rcx
    0x242bc84: je     242bc9a
    0x242bc86: jmp    242bcb5
    0x242bc88: nop    DWORD PTR [rax+rax*1+0x0]
    0x242bc90: shr    cl,1
    0x242bc92: movzx  ecx,cl
    0x242bc95: cmp    rax,rcx
    0x242bc98: jne    242bcb5
    0x242bc9a: xor    esi,esi
    0x242bc9c: mov    rdx,0xffffffffffffffff
    0x242bca3: mov    rdi,r15
    0x242bca6: mov    rcx,rbp
    0x242bca9: mov    r8,rax
    0x242bcac: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x242bcb1: test   eax,eax
    0x242bcb3: je     242bcc0
    0x242bcb5: add    rbx,0x8
    0x242bcb9: cmp    r12,rbx
    0x242bcbc: jne    242bc60
    0x242bcbe: jmp    242bccb
    0x242bcc0: mov    rdi,QWORD PTR [rbx]
    0x242bcc3: call   1f3e4f0 <GameCore::Definition::Governor::GetCollectionIndex() const@plt>
    0x242bcc8: mov    r14d,eax
    0x242bccb: mov    rdi,rsp
    0x242bcce: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242bcd3: mov    eax,r14d
    0x242bcd6: add    rsp,0x20
    0x242bcda: pop    rbx
    0x242bcdb: pop    r12
    0x242bcdd: pop    r14
    0x242bcdf: pop    r15
    0x242bce1: pop    rbp
    0x242bce2: ret
    0x242bce3: jmp    242bced
    0x242bce5: mov    rdi,rax
    0x242bce8: call   1fcd1f0 <__clang_call_terminate>
    0x242bced: mov    rbx,rax
    0x242bcf0: mov    rdi,rsp
    0x242bcf3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242bcf8: mov    rdi,rbx
    0x242bcfb: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x242bc10);
}

// XP2 pending 0x242c090
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>">) const {
    /* XP2 assembly
    0x242c090: push   rbp
    0x242c091: push   r15
    0x242c093: push   r14
    0x242c095: push   r12
    0x242c097: push   rbx
    0x242c098: sub    rsp,0x20
    0x242c09c: mov    r14d,r8d
    0x242c09f: mov    rbp,rcx
    0x242c0a2: xorps  xmm0,xmm0
    0x242c0a5: movaps XMMWORD PTR [rsp],xmm0
    0x242c0a9: mov    QWORD PTR [rsp+0x10],0x0
    0x242c0b2: mov    rcx,rsp
    0x242c0b5: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x242c0ba: test   al,al
    0x242c0bc: je     242c14b
    0x242c0c2: mov    rdi,rbp
    0x242c0c5: call   1e0e7d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::begin() const@plt>
    0x242c0ca: mov    rbx,rax
    0x242c0cd: mov    rdi,rbp
    0x242c0d0: call   1ecadc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::end() const@plt>
    0x242c0d5: mov    r12,rax
    0x242c0d8: cmp    rbx,r12
    0x242c0db: je     242c14b
    0x242c0dd: mov    r15,rsp
    0x242c0e0: mov    rdi,QWORD PTR [rbx]
    0x242c0e3: call   1e18500 <GameCore::Definition::Policy::GetTypeName() const@plt>
    0x242c0e8: mov    rbp,rax
    0x242c0eb: mov    rdi,rbp
    0x242c0ee: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x242c0f3: movzx  ecx,BYTE PTR [rsp]
    0x242c0f7: test   cl,0x1
    0x242c0fa: je     242c110
    0x242c0fc: mov    rcx,QWORD PTR [rsp+0x8]
    0x242c101: cmp    rax,rcx
    0x242c104: je     242c11a
    0x242c106: jmp    242c135
    0x242c108: nop    DWORD PTR [rax+rax*1+0x0]
    0x242c110: shr    cl,1
    0x242c112: movzx  ecx,cl
    0x242c115: cmp    rax,rcx
    0x242c118: jne    242c135
    0x242c11a: xor    esi,esi
    0x242c11c: mov    rdx,0xffffffffffffffff
    0x242c123: mov    rdi,r15
    0x242c126: mov    rcx,rbp
    0x242c129: mov    r8,rax
    0x242c12c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x242c131: test   eax,eax
    0x242c133: je     242c140
    0x242c135: add    rbx,0x8
    0x242c139: cmp    r12,rbx
    0x242c13c: jne    242c0e0
    0x242c13e: jmp    242c14b
    0x242c140: mov    rdi,QWORD PTR [rbx]
    0x242c143: call   1ef2a50 <GameCore::Definition::Policy::GetCollectionIndex() const@plt>
    0x242c148: mov    r14d,eax
    0x242c14b: mov    rdi,rsp
    0x242c14e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242c153: mov    eax,r14d
    0x242c156: add    rsp,0x20
    0x242c15a: pop    rbx
    0x242c15b: pop    r12
    0x242c15d: pop    r14
    0x242c15f: pop    r15
    0x242c161: pop    rbp
    0x242c162: ret
    0x242c163: jmp    242c16d
    0x242c165: mov    rdi,rax
    0x242c168: call   1fcd1f0 <__clang_call_terminate>
    0x242c16d: mov    rbx,rax
    0x242c170: mov    rdi,rsp
    0x242c173: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242c178: mov    rdi,rbx
    0x242c17b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x242c090);
}

// XP2 pending 0x242c370
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>">) const {
    /* XP2 assembly
    0x242c370: push   rbp
    0x242c371: push   r15
    0x242c373: push   r14
    0x242c375: push   r12
    0x242c377: push   rbx
    0x242c378: sub    rsp,0x20
    0x242c37c: mov    r14d,r8d
    0x242c37f: mov    rbp,rcx
    0x242c382: xorps  xmm0,xmm0
    0x242c385: movaps XMMWORD PTR [rsp],xmm0
    0x242c389: mov    QWORD PTR [rsp+0x10],0x0
    0x242c392: mov    rcx,rsp
    0x242c395: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x242c39a: test   al,al
    0x242c39c: je     242c42b
    0x242c3a2: mov    rdi,rbp
    0x242c3a5: call   1fb0720 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::begin() const@plt>
    0x242c3aa: mov    rbx,rax
    0x242c3ad: mov    rdi,rbp
    0x242c3b0: call   1e1e7c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::end() const@plt>
    0x242c3b5: mov    r12,rax
    0x242c3b8: cmp    rbx,r12
    0x242c3bb: je     242c42b
    0x242c3bd: mov    r15,rsp
    0x242c3c0: mov    rdi,QWORD PTR [rbx]
    0x242c3c3: call   1e223a0 <GameCore::Definition::Resolution::GetTypeName() const@plt>
    0x242c3c8: mov    rbp,rax
    0x242c3cb: mov    rdi,rbp
    0x242c3ce: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x242c3d3: movzx  ecx,BYTE PTR [rsp]
    0x242c3d7: test   cl,0x1
    0x242c3da: je     242c3f0
    0x242c3dc: mov    rcx,QWORD PTR [rsp+0x8]
    0x242c3e1: cmp    rax,rcx
    0x242c3e4: je     242c3fa
    0x242c3e6: jmp    242c415
    0x242c3e8: nop    DWORD PTR [rax+rax*1+0x0]
    0x242c3f0: shr    cl,1
    0x242c3f2: movzx  ecx,cl
    0x242c3f5: cmp    rax,rcx
    0x242c3f8: jne    242c415
    0x242c3fa: xor    esi,esi
    0x242c3fc: mov    rdx,0xffffffffffffffff
    0x242c403: mov    rdi,r15
    0x242c406: mov    rcx,rbp
    0x242c409: mov    r8,rax
    0x242c40c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x242c411: test   eax,eax
    0x242c413: je     242c420
    0x242c415: add    rbx,0x8
    0x242c419: cmp    r12,rbx
    0x242c41c: jne    242c3c0
    0x242c41e: jmp    242c42b
    0x242c420: mov    rdi,QWORD PTR [rbx]
    0x242c423: call   1e3b660 <GameCore::Definition::Resolution::GetCollectionIndex() const@plt>
    0x242c428: mov    r14d,eax
    0x242c42b: mov    rdi,rsp
    0x242c42e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242c433: mov    eax,r14d
    0x242c436: add    rsp,0x20
    0x242c43a: pop    rbx
    0x242c43b: pop    r12
    0x242c43d: pop    r14
    0x242c43f: pop    r15
    0x242c441: pop    rbp
    0x242c442: ret
    0x242c443: jmp    242c44d
    0x242c445: mov    rdi,rax
    0x242c448: call   1fcd1f0 <__clang_call_terminate>
    0x242c44d: mov    rbx,rax
    0x242c450: mov    rdi,rsp
    0x242c453: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242c458: mov    rdi,rbx
    0x242c45b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x242c370);
}

// XP2 pending 0x242c5c0
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>">) const {
    /* XP2 assembly
    0x242c5c0: push   rbp
    0x242c5c1: push   r15
    0x242c5c3: push   r14
    0x242c5c5: push   r12
    0x242c5c7: push   rbx
    0x242c5c8: sub    rsp,0x20
    0x242c5cc: mov    r14d,r8d
    0x242c5cf: mov    rbp,rcx
    0x242c5d2: xorps  xmm0,xmm0
    0x242c5d5: movaps XMMWORD PTR [rsp],xmm0
    0x242c5d9: mov    QWORD PTR [rsp+0x10],0x0
    0x242c5e2: mov    rcx,rsp
    0x242c5e5: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x242c5ea: test   al,al
    0x242c5ec: je     242c67b
    0x242c5f2: mov    rdi,rbp
    0x242c5f5: call   1ecdc20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::begin() const@plt>
    0x242c5fa: mov    rbx,rax
    0x242c5fd: mov    rdi,rbp
    0x242c600: call   1e15020 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::end() const@plt>
    0x242c605: mov    r12,rax
    0x242c608: cmp    rbx,r12
    0x242c60b: je     242c67b
    0x242c60d: mov    r15,rsp
    0x242c610: mov    rdi,QWORD PTR [rbx]
    0x242c613: call   1f3fe90 <GameCore::Definition::RandomEvent::GetTypeName() const@plt>
    0x242c618: mov    rbp,rax
    0x242c61b: mov    rdi,rbp
    0x242c61e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x242c623: movzx  ecx,BYTE PTR [rsp]
    0x242c627: test   cl,0x1
    0x242c62a: je     242c640
    0x242c62c: mov    rcx,QWORD PTR [rsp+0x8]
    0x242c631: cmp    rax,rcx
    0x242c634: je     242c64a
    0x242c636: jmp    242c665
    0x242c638: nop    DWORD PTR [rax+rax*1+0x0]
    0x242c640: shr    cl,1
    0x242c642: movzx  ecx,cl
    0x242c645: cmp    rax,rcx
    0x242c648: jne    242c665
    0x242c64a: xor    esi,esi
    0x242c64c: mov    rdx,0xffffffffffffffff
    0x242c653: mov    rdi,r15
    0x242c656: mov    rcx,rbp
    0x242c659: mov    r8,rax
    0x242c65c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x242c661: test   eax,eax
    0x242c663: je     242c670
    0x242c665: add    rbx,0x8
    0x242c669: cmp    r12,rbx
    0x242c66c: jne    242c610
    0x242c66e: jmp    242c67b
    0x242c670: mov    rdi,QWORD PTR [rbx]
    0x242c673: call   1ec2160 <GameCore::Definition::RandomEvent::GetCollectionIndex() const@plt>
    0x242c678: mov    r14d,eax
    0x242c67b: mov    rdi,rsp
    0x242c67e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242c683: mov    eax,r14d
    0x242c686: add    rsp,0x20
    0x242c68a: pop    rbx
    0x242c68b: pop    r12
    0x242c68d: pop    r14
    0x242c68f: pop    r15
    0x242c691: pop    rbp
    0x242c692: ret
    0x242c693: jmp    242c69d
    0x242c695: mov    rdi,rax
    0x242c698: call   1fcd1f0 <__clang_call_terminate>
    0x242c69d: mov    rbx,rax
    0x242c6a0: mov    rdi,rsp
    0x242c6a3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242c6a8: mov    rdi,rbx
    0x242c6ab: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x242c5c0);
}

// XP2 pending 0x242c740
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>">) const {
    /* XP2 assembly
    0x242c740: push   rbp
    0x242c741: push   r15
    0x242c743: push   r14
    0x242c745: push   r12
    0x242c747: push   rbx
    0x242c748: sub    rsp,0x20
    0x242c74c: mov    r14d,r8d
    0x242c74f: mov    rbp,rcx
    0x242c752: xorps  xmm0,xmm0
    0x242c755: movaps XMMWORD PTR [rsp],xmm0
    0x242c759: mov    QWORD PTR [rsp+0x10],0x0
    0x242c762: mov    rcx,rsp
    0x242c765: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x242c76a: test   al,al
    0x242c76c: je     242c7fb
    0x242c772: mov    rdi,rbp
    0x242c775: call   1ef36c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::begin() const@plt>
    0x242c77a: mov    rbx,rax
    0x242c77d: mov    rdi,rbp
    0x242c780: call   1e36760 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::end() const@plt>
    0x242c785: mov    r12,rax
    0x242c788: cmp    rbx,r12
    0x242c78b: je     242c7fb
    0x242c78d: mov    r15,rsp
    0x242c790: mov    rdi,QWORD PTR [rbx]
    0x242c793: call   1ee2de0 <GameCore::Definition::MinorCivBonus::GetTypeName() const@plt>
    0x242c798: mov    rbp,rax
    0x242c79b: mov    rdi,rbp
    0x242c79e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x242c7a3: movzx  ecx,BYTE PTR [rsp]
    0x242c7a7: test   cl,0x1
    0x242c7aa: je     242c7c0
    0x242c7ac: mov    rcx,QWORD PTR [rsp+0x8]
    0x242c7b1: cmp    rax,rcx
    0x242c7b4: je     242c7ca
    0x242c7b6: jmp    242c7e5
    0x242c7b8: nop    DWORD PTR [rax+rax*1+0x0]
    0x242c7c0: shr    cl,1
    0x242c7c2: movzx  ecx,cl
    0x242c7c5: cmp    rax,rcx
    0x242c7c8: jne    242c7e5
    0x242c7ca: xor    esi,esi
    0x242c7cc: mov    rdx,0xffffffffffffffff
    0x242c7d3: mov    rdi,r15
    0x242c7d6: mov    rcx,rbp
    0x242c7d9: mov    r8,rax
    0x242c7dc: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x242c7e1: test   eax,eax
    0x242c7e3: je     242c7f0
    0x242c7e5: add    rbx,0x8
    0x242c7e9: cmp    r12,rbx
    0x242c7ec: jne    242c790
    0x242c7ee: jmp    242c7fb
    0x242c7f0: mov    rdi,QWORD PTR [rbx]
    0x242c7f3: call   1e0cf50 <GameCore::Definition::MinorCivBonus::GetCollectionIndex() const@plt>
    0x242c7f8: mov    r14d,eax
    0x242c7fb: mov    rdi,rsp
    0x242c7fe: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242c803: mov    eax,r14d
    0x242c806: add    rsp,0x20
    0x242c80a: pop    rbx
    0x242c80b: pop    r12
    0x242c80d: pop    r14
    0x242c80f: pop    r15
    0x242c811: pop    rbp
    0x242c812: ret
    0x242c813: jmp    242c81d
    0x242c815: mov    rdi,rax
    0x242c818: call   1fcd1f0 <__clang_call_terminate>
    0x242c81d: mov    rbx,rax
    0x242c820: mov    rdi,rsp
    0x242c823: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242c828: mov    rdi,rbx
    0x242c82b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x242c740);
}

// XP2 pending 0x242d0d0
uint64_t ArgumentProcessor::GetDefinitionHash(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>"> & definitions, uint64_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>">) const {
    /* XP2 assembly
    0x242d0d0: push   r15
    0x242d0d2: push   r14
    0x242d0d4: push   r13
    0x242d0d6: push   r12
    0x242d0d8: push   rbx
    0x242d0d9: sub    rsp,0x20
    0x242d0dd: mov    r14,r8
    0x242d0e0: mov    r15,rcx
    0x242d0e3: xorps  xmm0,xmm0
    0x242d0e6: movaps XMMWORD PTR [rsp],xmm0
    0x242d0ea: mov    QWORD PTR [rsp+0x10],0x0
    0x242d0f3: mov    rcx,rsp
    0x242d0f6: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x242d0fb: test   al,al
    0x242d0fd: je     242d19b
    0x242d103: mov    rdi,r15
    0x242d106: call   1e32220 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::begin() const@plt>
    0x242d10b: mov    rbx,rax
    0x242d10e: mov    rdi,r15
    0x242d111: call   1efbe00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::end() const@plt>
    0x242d116: mov    r15,rax
    0x242d119: cmp    rbx,r15
    0x242d11c: je     242d19b
    0x242d11e: mov    r12,rsp
    0x242d121: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x242d130: mov    rdi,QWORD PTR [rbx]
    0x242d133: call   1ed4570 <GameCore::Definition::UnitPromotionClass::GetTypeName() const@plt>
    0x242d138: mov    r13,rax
    0x242d13b: mov    rdi,r13
    0x242d13e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x242d143: movzx  ecx,BYTE PTR [rsp]
    0x242d147: test   cl,0x1
    0x242d14a: je     242d160
    0x242d14c: mov    rcx,QWORD PTR [rsp+0x8]
    0x242d151: cmp    rax,rcx
    0x242d154: je     242d16a
    0x242d156: jmp    242d185
    0x242d158: nop    DWORD PTR [rax+rax*1+0x0]
    0x242d160: shr    cl,1
    0x242d162: movzx  ecx,cl
    0x242d165: cmp    rax,rcx
    0x242d168: jne    242d185
    0x242d16a: xor    esi,esi
    0x242d16c: mov    rdx,0xffffffffffffffff
    0x242d173: mov    rdi,r12
    0x242d176: mov    rcx,r13
    0x242d179: mov    r8,rax
    0x242d17c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x242d181: test   eax,eax
    0x242d183: je     242d190
    0x242d185: add    rbx,0x8
    0x242d189: cmp    r15,rbx
    0x242d18c: jne    242d130
    0x242d18e: jmp    242d19b
    0x242d190: mov    rdi,QWORD PTR [rbx]
    0x242d193: call   1f92d60 <GameCore::Definition::UnitPromotionClass::GetTypeHash() const@plt>
    0x242d198: mov    r14d,eax
    0x242d19b: mov    rdi,rsp
    0x242d19e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242d1a3: mov    rax,r14
    0x242d1a6: add    rsp,0x20
    0x242d1aa: pop    rbx
    0x242d1ab: pop    r12
    0x242d1ad: pop    r13
    0x242d1af: pop    r14
    0x242d1b1: pop    r15
    0x242d1b3: ret
    0x242d1b4: jmp    242d1be
    0x242d1b6: mov    rdi,rax
    0x242d1b9: call   1fcd1f0 <__clang_call_terminate>
    0x242d1be: mov    rbx,rax
    0x242d1c1: mov    rdi,rsp
    0x242d1c4: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242d1c9: mov    rdi,rbx
    0x242d1cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x242d0d0);
}

// XP2 pending 0x242d4d0
uint32_t ArgumentProcessor::GetDefinitionIndex(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>"> & definitions, uint32_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>">) const {
    /* XP2 assembly
    0x242d4d0: push   rbp
    0x242d4d1: push   r15
    0x242d4d3: push   r14
    0x242d4d5: push   r12
    0x242d4d7: push   rbx
    0x242d4d8: sub    rsp,0x20
    0x242d4dc: mov    r14d,r8d
    0x242d4df: mov    rbp,rcx
    0x242d4e2: xorps  xmm0,xmm0
    0x242d4e5: movaps XMMWORD PTR [rsp],xmm0
    0x242d4e9: mov    QWORD PTR [rsp+0x10],0x0
    0x242d4f2: mov    rcx,rsp
    0x242d4f5: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x242d4fa: test   al,al
    0x242d4fc: je     242d58b
    0x242d502: mov    rdi,rbp
    0x242d505: call   1e3c2b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::begin() const@plt>
    0x242d50a: mov    rbx,rax
    0x242d50d: mov    rdi,rbp
    0x242d510: call   1ec2420 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::end() const@plt>
    0x242d515: mov    r12,rax
    0x242d518: cmp    rbx,r12
    0x242d51b: je     242d58b
    0x242d51d: mov    r15,rsp
    0x242d520: mov    rdi,QWORD PTR [rbx]
    0x242d523: call   1e52b20 <GameCore::Definition::Route::GetTypeName() const@plt>
    0x242d528: mov    rbp,rax
    0x242d52b: mov    rdi,rbp
    0x242d52e: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x242d533: movzx  ecx,BYTE PTR [rsp]
    0x242d537: test   cl,0x1
    0x242d53a: je     242d550
    0x242d53c: mov    rcx,QWORD PTR [rsp+0x8]
    0x242d541: cmp    rax,rcx
    0x242d544: je     242d55a
    0x242d546: jmp    242d575
    0x242d548: nop    DWORD PTR [rax+rax*1+0x0]
    0x242d550: shr    cl,1
    0x242d552: movzx  ecx,cl
    0x242d555: cmp    rax,rcx
    0x242d558: jne    242d575
    0x242d55a: xor    esi,esi
    0x242d55c: mov    rdx,0xffffffffffffffff
    0x242d563: mov    rdi,r15
    0x242d566: mov    rcx,rbp
    0x242d569: mov    r8,rax
    0x242d56c: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x242d571: test   eax,eax
    0x242d573: je     242d580
    0x242d575: add    rbx,0x8
    0x242d579: cmp    r12,rbx
    0x242d57c: jne    242d520
    0x242d57e: jmp    242d58b
    0x242d580: mov    rdi,QWORD PTR [rbx]
    0x242d583: call   1eb1d70 <GameCore::Definition::Route::GetCollectionIndex() const@plt>
    0x242d588: mov    r14d,eax
    0x242d58b: mov    rdi,rsp
    0x242d58e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242d593: mov    eax,r14d
    0x242d596: add    rsp,0x20
    0x242d59a: pop    rbx
    0x242d59b: pop    r12
    0x242d59d: pop    r14
    0x242d59f: pop    r15
    0x242d5a1: pop    rbp
    0x242d5a2: ret
    0x242d5a3: jmp    242d5ad
    0x242d5a5: mov    rdi,rax
    0x242d5a8: call   1fcd1f0 <__clang_call_terminate>
    0x242d5ad: mov    rbx,rax
    0x242d5b0: mov    rdi,rsp
    0x242d5b3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242d5b8: mov    rdi,rbx
    0x242d5bb: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x242d4d0);
}

// XP2 pending 0x242d740
uint64_t ArgumentProcessor::GetDefinitionHash(::xp2::Type<"GameEffects::ArgumentProcessor::ArgumentName"> name, const ::xp2::Type<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>"> & definitions, uint64_t default_value, ::xp2::Specialization<"GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>">) const {
    /* XP2 assembly
    0x242d740: push   r15
    0x242d742: push   r14
    0x242d744: push   r13
    0x242d746: push   r12
    0x242d748: push   rbx
    0x242d749: sub    rsp,0x20
    0x242d74d: mov    r14,r8
    0x242d750: mov    r15,rcx
    0x242d753: xorps  xmm0,xmm0
    0x242d756: movaps XMMWORD PTR [rsp],xmm0
    0x242d75a: mov    QWORD PTR [rsp+0x10],0x0
    0x242d763: mov    rcx,rsp
    0x242d766: call   1e56750 <GameEffects::ArgumentProcessor::TryGetValue(eastl::basic_string_view<char>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&) const@plt>
    0x242d76b: test   al,al
    0x242d76d: je     242d80b
    0x242d773: mov    rdi,r15
    0x242d776: call   1eed370 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::begin() const@plt>
    0x242d77b: mov    rbx,rax
    0x242d77e: mov    rdi,r15
    0x242d781: call   1eee370 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::end() const@plt>
    0x242d786: mov    r15,rax
    0x242d789: cmp    rbx,r15
    0x242d78c: je     242d80b
    0x242d78e: mov    r12,rsp
    0x242d791: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x242d7a0: mov    rdi,QWORD PTR [rbx]
    0x242d7a3: call   1eb2900 <GameCore::Definition::EmergencyAlliance::GetTypeName() const@plt>
    0x242d7a8: mov    r13,rax
    0x242d7ab: mov    rdi,r13
    0x242d7ae: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x242d7b3: movzx  ecx,BYTE PTR [rsp]
    0x242d7b7: test   cl,0x1
    0x242d7ba: je     242d7d0
    0x242d7bc: mov    rcx,QWORD PTR [rsp+0x8]
    0x242d7c1: cmp    rax,rcx
    0x242d7c4: je     242d7da
    0x242d7c6: jmp    242d7f5
    0x242d7c8: nop    DWORD PTR [rax+rax*1+0x0]
    0x242d7d0: shr    cl,1
    0x242d7d2: movzx  ecx,cl
    0x242d7d5: cmp    rax,rcx
    0x242d7d8: jne    242d7f5
    0x242d7da: xor    esi,esi
    0x242d7dc: mov    rdx,0xffffffffffffffff
    0x242d7e3: mov    rdi,r12
    0x242d7e6: mov    rcx,r13
    0x242d7e9: mov    r8,rax
    0x242d7ec: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x242d7f1: test   eax,eax
    0x242d7f3: je     242d800
    0x242d7f5: add    rbx,0x8
    0x242d7f9: cmp    r15,rbx
    0x242d7fc: jne    242d7a0
    0x242d7fe: jmp    242d80b
    0x242d800: mov    rdi,QWORD PTR [rbx]
    0x242d803: call   1f8f5d0 <GameCore::Definition::EmergencyAlliance::GetTypeHash() const@plt>
    0x242d808: mov    r14d,eax
    0x242d80b: mov    rdi,rsp
    0x242d80e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242d813: mov    rax,r14
    0x242d816: add    rsp,0x20
    0x242d81a: pop    rbx
    0x242d81b: pop    r12
    0x242d81d: pop    r13
    0x242d81f: pop    r14
    0x242d821: pop    r15
    0x242d823: ret
    0x242d824: jmp    242d82e
    0x242d826: mov    rdi,rax
    0x242d829: call   1fcd1f0 <__clang_call_terminate>
    0x242d82e: mov    rbx,rax
    0x242d831: mov    rdi,rsp
    0x242d834: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x242d839: mov    rdi,rbx
    0x242d83c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x242d740);
}

} // namespace c6::modifiers
