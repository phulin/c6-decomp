#include "FixedPointT.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Unit/Movement.hpp"

#include <cctype>
#include <cmath>
#include <limits>

namespace Simulation::Modifiers {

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

}

namespace GameEffects {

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
ArgumentProcessor::ArgumentProcessor(const Simulation::Requirements::Parameters& params,
                                     const std::function<Simulation::Modifiers::Object(const Simulation::Requirements::Object&)>& resolve)
    : requirement_arguments_(&params.definition->GetArguments()), owner_(resolve(params.context)) {}

ArgumentProcessor::ArgumentProcessor(const Simulation::Modifiers::ModifierArguments& arguments, const Simulation::Modifiers::Object& owner)
    : arguments_(&arguments), owner_(owner) {}

// Linux XP2 RVA 0x2326130
ArgumentProcessor::ArgumentProcessor(const GameEffects::ArgumentList& arguments, const Simulation::Modifiers::Object& owner)
    : requirement_arguments_(&arguments), owner_(owner) {}

// Linux XP2 RVA 0x2326160
ArgumentProcessor::ArgumentProcessor(const Simulation::Modifiers::Definition& definition, const Simulation::Modifiers::Object& owner)
    : arguments_(&definition->GetArguments()), owner_(owner) {}

// Linux XP2 RVA 0x20dd650
Simulation::Modifiers::Id ArgumentProcessor::GetDefinitionIndex(std::string_view key,
                                         const std::map<Simulation::Modifiers::Id, Simulation::Movement::UnitDefinition>& units, Simulation::Modifiers::Id fallback) const {
    std::string type;
    if (!TryGetValue(key, type)) return fallback;
    for (const auto& [index, unit] : units)
        if (type == unit.type.c_str()) return index;
    return fallback;
}

} // namespace GameEffects

namespace Simulation::Modifiers {

namespace {
Id definition_index(const GameEffects::ArgumentProcessor& args, std::string_view key,
                    std::span<const std::string> types, Id fallback) {
    std::string type;
    if (!args.TryGetValue(key, type)) return fallback;
    for (Id i = 0; i < std::ssize(types); ++i)
        if (types[i] == type) return i;
    return fallback;
}
} // namespace

}

namespace GameEffects {

// Linux XP2 RVA 0x20df550
Simulation::Modifiers::Id ArgumentProcessor::GetFeatureIndex(std::string_view key, std::span<const std::string> types, Simulation::Modifiers::Id fallback) const {
    return Simulation::Modifiers::definition_index(*this, key, types, fallback);
}

// Linux XP2 RVA 0x24208a0
Simulation::Modifiers::Id ArgumentProcessor::GetCivicIndex(std::string_view key, std::span<const std::string> types, Simulation::Modifiers::Id fallback) const {
    return Simulation::Modifiers::definition_index(*this, key, types, fallback);
}

// Linux XP2 RVA 0x20dd540
Simulation::Modifiers::Id ArgumentProcessor::GetYieldIndex(std::string_view key, std::span<const std::string> types, Simulation::Modifiers::Id fallback) const {
    return Simulation::Modifiers::definition_index(*this, key, types, fallback);
}

// Linux XP2 RVA 0x20ddf50
Simulation::Modifiers::Id ArgumentProcessor::GetImprovementIndex(std::string_view key, std::span<const std::string> types, Simulation::Modifiers::Id fallback) const {
    return Simulation::Modifiers::definition_index(*this, key, types, fallback);
}

// Linux XP2 RVA 0x2326350
const ArgumentDefinition* ArgumentProcessor::FindArgument(std::string_view name) const {
    const std::span<const ArgumentDefinition> arguments = arguments_
        ? std::span(*arguments_) : std::span(*requirement_arguments_);
    for (const auto& arg : arguments)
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
bool ArgumentProcessor::Parse(const std::string& text, Simulation::Modifiers::Id& value) {
    const auto type = Simulation::Modifiers::LexicalConversion::GetLexicalType(text);
    if (type != Simulation::Modifiers::LexicalConversion::Integer && type != Simulation::Modifiers::LexicalConversion::Decimal) return false;
    float number = 0;
    Simulation::Modifiers::LexicalConversion::Convert(text, number);
    value = Simulation::Modifiers::LexicalConversion::ToQ8(number);
    return true;
}

// Linux XP2 RVA 0x2326530
Simulation::Modifiers::Id ArgumentProcessor::ProcessNumeric(const std::string& type, Simulation::Modifiers::Id value, const std::string& extra,
                                     const std::string& second) const {
    if (type.empty()) return value;
    const auto* fn = FindFunction(
        // Linux XP2 RVA 0x23f9110
        [&type](const ArgumentFunction& fn) { return type == fn.name; });
    Simulation::Modifiers::Id output = 0;
    if (fn && fn->evaluate(value, extra, second, output, owner_)) return output;
    return value;
}

// Linux XP2 RVA 0x23263c0
bool ArgumentProcessor::TryGetValue(std::string_view name, bool& value) const {
    const auto* arg = FindArgument(name);
    return arg && Parse(arg->value, value);
}

// Linux XP2 RVA 0x2326460
bool ArgumentProcessor::TryGetValue(std::string_view name, Simulation::Modifiers::Id& value) const {
    const auto* arg = FindArgument(name);
    Simulation::Modifiers::Id parsed;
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
Simulation::Modifiers::Id ArgumentProcessor::GetNumericValue(std::string_view name, Simulation::Modifiers::Id fallback) const {
    Simulation::Modifiers::Id result;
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

} // namespace GameEffects

namespace Simulation::Modifiers {

namespace {
template<class T, class Parse>
T* ReadValues(const GameEffects::ArgumentDefinition* arg, std::array<T, 32>& out, Parse parse) {
    T* result = out.data();
    if (!arg) return result;
    std::vector<std::string> tokens;
    tokens.reserve(32);
    GameEffects::ArgumentProcessor::Tokenize(arg->value, tokens);
    for (const auto& token : tokens) {
        if (result == out.data() + out.size()) break;
        if (parse(token, *result)) ++result;
    }
    return result;
}
} // namespace

}

namespace GameEffects {

// Linux XP2 RVA 0x23267d0
bool* ArgumentProcessor::GetBooleanValues(std::string_view name, std::array<bool, 32>& out) const {
    return Simulation::Modifiers::ReadValues(FindArgument(name), out,
        [](const std::string& token, bool& result) { return Parse(token, result); });
}

// Linux XP2 RVA 0x2326b90
Simulation::Modifiers::Id* ArgumentProcessor::GetNumericValues(std::string_view name, std::array<Simulation::Modifiers::Id, 32>& out) const {
    const auto* arg = FindArgument(name);
    return Simulation::Modifiers::ReadValues(arg, out, [&](const std::string& token, Simulation::Modifiers::Id& result) {
        Simulation::Modifiers::Id parsed;
        if (!Parse(token, parsed)) return false;
        result = ProcessNumeric(arg->type, parsed, arg->extra, arg->second_extra);
        return true;
    });
}

// Linux XP2 RVA 0x2326cd0
std::string* ArgumentProcessor::GetStringValues(std::string_view name, std::array<std::string, 32>& out) const {
    return Simulation::Modifiers::ReadValues(FindArgument(name), out, [](const std::string& token, std::string& result) {
        result = token;
        return true;
    });
}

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

} // namespace GameEffects
