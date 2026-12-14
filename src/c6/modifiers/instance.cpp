#include "c6/modifiers/instance.hpp"

namespace c6::modifiers {

// Linux XP2 RVA 0x2328d60
void DatabaseUtility::Initialize(const Loaders& load) {
    if (load.modifiers) load.modifiers(modifiers);
    if (load.requirements) load.requirements(requirements);
    if (load.sets) load.sets(requirements);
}

// Linux XP2 RVA 0x23282d0
Instance::Instance(ObjectPool& pool, EffectBindings bindings)
    : pool_(pool), bindings_(std::move(bindings)), requirements_(std::move(bindings_.requirements)),
      database_(modifiers_, requirements_), metadata_(*this), text_(*this),
      combat_(&modifiers_), plots_(&modifiers_) {
    if (bindings_.bind_events) bindings_.bind_events(events_);
    if (!bindings_.modifiers.resolve) bindings_.modifiers.resolve = requirements_.Resolver();
    Initialize();
}

// Linux XP2 RVA 0x2328480
void Instance::Initialize() {
    if (bindings_.initialize_logging) bindings_.initialize_logging();
    Validation validation(*this);
    pool_.ClearObjects();
    if (bindings_.before_load) bindings_.before_load(validation);
    modifiers_.Initialize(bindings_.modifiers);
    requirements_.Initialize();
    database_.Initialize(bindings_.loaders);
    if (bindings_.after_load) bindings_.after_load(validation);
}

}  // namespace c6::modifiers

namespace c6::modifiers {

// XP2 pending 0x232eed0
::xp2::Type<"std::__1::vector<GameEffects::DatabaseUtility::DynamicModifier, std::__1::allocator<GameEffects::DatabaseUtility::DynamicModifier> >"> DatabaseUtility::GetDynamicModifiers() {
    /* XP2 assembly
    0x232eed0: push   r15
    0x232eed2: push   r14
    0x232eed4: push   rbx
    0x232eed5: sub    rsp,0x10
    0x232eed9: mov    r14,rdi
    0x232eedc: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x232eee1: mov    rdi,rax
    0x232eee4: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x232eee9: xorps  xmm0,xmm0
    0x232eeec: movups XMMWORD PTR [r14],xmm0
    0x232eef0: mov    QWORD PTR [r14+0x10],0x0
    0x232eef8: mov    rcx,QWORD PTR [rax]
    0x232eefb: lea    rsi,[rip+0xb71d4d]        # 2ea0c4f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb51f>
    0x232ef02: mov    edx,0xffffffff
    0x232ef07: mov    rdi,rax
    0x232ef0a: call   QWORD PTR [rcx+0x18]
    0x232ef0d: mov    rbx,rax
    0x232ef10: test   rbx,rbx
    0x232ef13: je     232ef9a
    0x232ef19: mov    r15,rsp
    0x232ef1c: jmp    232ef33
    0x232ef1e: xchg   ax,ax
    0x232ef20: mov    ecx,DWORD PTR [rsp+0x8]
    0x232ef24: mov    DWORD PTR [rax+0x8],ecx
    0x232ef27: mov    rcx,QWORD PTR [rsp]
    0x232ef2b: mov    QWORD PTR [rax],rcx
    0x232ef2e: add    QWORD PTR [r14+0x8],0xc
    0x232ef33: mov    rax,QWORD PTR [rbx]
    0x232ef36: mov    rdi,rbx
    0x232ef39: call   QWORD PTR [rax+0x20]
    0x232ef3c: test   al,al
    0x232ef3e: je     232ef92
    0x232ef40: mov    rax,QWORD PTR [rbx]
    0x232ef43: xor    esi,esi
    0x232ef45: mov    rdi,rbx
    0x232ef48: call   QWORD PTR [rax+0xf8]
    0x232ef4e: mov    DWORD PTR [rsp+0x8],eax
    0x232ef52: mov    rax,QWORD PTR [rbx]
    0x232ef55: mov    esi,0x1
    0x232ef5a: mov    rdi,rbx
    0x232ef5d: call   QWORD PTR [rax+0xf8]
    0x232ef63: mov    DWORD PTR [rsp],eax
    0x232ef66: mov    rax,QWORD PTR [rbx]
    0x232ef69: mov    esi,0x2
    0x232ef6e: mov    rdi,rbx
    0x232ef71: call   QWORD PTR [rax+0xf8]
    0x232ef77: mov    DWORD PTR [rsp+0x4],eax
    0x232ef7b: mov    rax,QWORD PTR [r14+0x8]
    0x232ef7f: cmp    rax,QWORD PTR [r14+0x10]
    0x232ef83: jne    232ef20
    0x232ef85: mov    rdi,r14
    0x232ef88: mov    rsi,r15
    0x232ef8b: call   1eaddb0 <void std::__1::vector<GameEffects::DatabaseUtility::DynamicModifier, std::__1::allocator<GameEffects::DatabaseUtility::DynamicModifier> >::__push_back_slow_path<GameEffects::DatabaseUtility::DynamicModifier const&>(GameEffects::DatabaseUtility::DynamicModifier const&)@plt>
    0x232ef90: jmp    232ef33
    0x232ef92: mov    rdi,rbx
    0x232ef95: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x232ef9a: mov    rax,r14
    0x232ef9d: add    rsp,0x10
    0x232efa1: pop    rbx
    0x232efa2: pop    r14
    0x232efa4: pop    r15
    0x232efa6: ret
    0x232efa7: mov    r15,rax
    0x232efaa: jmp    232efb9
    0x232efac: jmp    232efae
    0x232efae: mov    r15,rax
    0x232efb1: mov    rdi,rbx
    0x232efb4: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x232efb9: mov    rdi,r14
    0x232efbc: call   1ed7090 <std::__1::__vector_base<GameEffects::DatabaseUtility::DynamicModifier, std::__1::allocator<GameEffects::DatabaseUtility::DynamicModifier> >::~__vector_base()@plt>
    0x232efc1: mov    rdi,r15
    0x232efc4: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x232eed0);
}

// XP2 pending 0x23cab90
void DatabaseUtility::PopulateModifierDefinitions(Database::IDatabaseConnection1 * pDB, GameEffects::ModifierSystem & modifierSystem) {
    /* XP2 assembly
    0x23cab90: push   rbp
    0x23cab91: push   r15
    0x23cab93: push   r14
    0x23cab95: push   r13
    0x23cab97: push   r12
    0x23cab99: push   rbx
    0x23cab9a: sub    rsp,0x128
    0x23caba1: mov    r12,rsi
    0x23caba4: mov    rbp,rdi
    0x23caba7: mov    rax,QWORD PTR [rbp+0x0]
    0x23cabab: lea    rsi,[rip+0xad6fda]        # 2ea1b8c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc45c>
    0x23cabb2: mov    edx,0xffffffff
    0x23cabb7: call   QWORD PTR [rax+0x18]
    0x23cabba: mov    r14,rax
    0x23cabbd: mov    rax,QWORD PTR [rbp+0x0]
    0x23cabc1: lea    rsi,[rip+0xad70bc]        # 2ea1c84 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc554>
    0x23cabc8: mov    edx,0xffffffff
    0x23cabcd: mov    rdi,rbp
    0x23cabd0: call   QWORD PTR [rax+0x18]
    0x23cabd3: mov    r13,rax
    0x23cabd6: test   r14,r14
    0x23cabd9: je     23cabf1
    0x23cabdb: test   r13,r13
    0x23cabde: je     23cabf1
    0x23cabe0: lea    rbp,[rsp+0x68]
    0x23cabe5: xor    ebx,ebx
    0x23cabe7: mov    QWORD PTR [rsp+0xb0],r12
    0x23cabef: jmp    23cac44
    0x23cabf1: call   1ed3930 <GameEffects::Logging::ErrorLoadingModifierDefinitions()@plt>
    0x23cabf6: test   r13,r13
    0x23cabf9: je     23cac03
    0x23cabfb: mov    rdi,r13
    0x23cabfe: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cac03: test   r14,r14
    0x23cac06: je     23cac10
    0x23cac08: mov    rdi,r14
    0x23cac0b: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cac10: add    rsp,0x128
    0x23cac17: pop    rbx
    0x23cac18: pop    r12
    0x23cac1a: pop    r13
    0x23cac1c: pop    r14
    0x23cac1e: pop    r15
    0x23cac20: pop    rbp
    0x23cac21: ret
    0x23cac22: lea    rdi,[rsp+0xf8]
    0x23cac2a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cac2f: lea    rdi,[rsp+0x110]
    0x23cac37: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cac3c: mov    rdi,rbp
    0x23cac3f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cac44: mov    rax,QWORD PTR [r14]
    0x23cac47: mov    rdi,r14
    0x23cac4a: call   QWORD PTR [rax+0x20]
    0x23cac4d: test   al,al
    0x23cac4f: je     23cb0cd
    0x23cac55: mov    rax,QWORD PTR [r14]
    0x23cac58: xor    esi,esi
    0x23cac5a: mov    rdi,r14
    0x23cac5d: call   QWORD PTR [rax+0xe8]
    0x23cac63: mov    rdi,rbp
    0x23cac66: mov    rsi,rax
    0x23cac69: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cac6e: mov    rax,QWORD PTR [r14]
    0x23cac71: mov    esi,0x1
    0x23cac76: mov    rdi,r14
    0x23cac79: call   QWORD PTR [rax+0xf8]
    0x23cac7f: mov    DWORD PTR [rsp+0x1c],eax
    0x23cac83: mov    rax,QWORD PTR [r14]
    0x23cac86: mov    esi,0x2
    0x23cac8b: mov    rdi,r14
    0x23cac8e: call   QWORD PTR [rax+0xf0]
    0x23cac94: mov    BYTE PTR [rsp+0xf],al
    0x23cac98: mov    rax,QWORD PTR [r14]
    0x23cac9b: mov    esi,0x3
    0x23caca0: mov    rdi,r14
    0x23caca3: call   QWORD PTR [rax+0xf0]
    0x23caca9: mov    BYTE PTR [rsp+0xe],al
    0x23cacad: mov    rax,QWORD PTR [r14]
    0x23cacb0: mov    esi,0x4
    0x23cacb5: mov    rdi,r14
    0x23cacb8: call   QWORD PTR [rax+0xf0]
    0x23cacbe: mov    BYTE PTR [rsp+0xd],al
    0x23cacc2: mov    rax,QWORD PTR [r14]
    0x23cacc5: mov    esi,0x5
    0x23cacca: mov    rdi,r14
    0x23caccd: call   QWORD PTR [rax+0xf0]
    0x23cacd3: mov    BYTE PTR [rsp+0xc],al
    0x23cacd7: mov    rax,QWORD PTR [r14]
    0x23cacda: mov    esi,0x6
    0x23cacdf: mov    rdi,r14
    0x23cace2: call   QWORD PTR [rax+0xe8]
    0x23cace8: lea    rdi,[rsp+0x110]
    0x23cacf0: mov    rsi,rax
    0x23cacf3: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cacf8: mov    rax,QWORD PTR [r14]
    0x23cacfb: mov    esi,0x7
    0x23cad00: mov    rdi,r14
    0x23cad03: call   QWORD PTR [rax+0xe8]
    0x23cad09: lea    rdi,[rsp+0xf8]
    0x23cad11: mov    rsi,rax
    0x23cad14: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cad19: mov    rax,QWORD PTR [r14]
    0x23cad1c: mov    esi,0x8
    0x23cad21: mov    rdi,r14
    0x23cad24: call   QWORD PTR [rax+0xf8]
    0x23cad2a: mov    ebp,eax
    0x23cad2c: mov    rax,QWORD PTR [r14]
    0x23cad2f: mov    esi,0x9
    0x23cad34: mov    rdi,r14
    0x23cad37: call   QWORD PTR [rax+0xf8]
    0x23cad3d: mov    cl,BYTE PTR [rsp+0x68]
    0x23cad41: test   cl,0x1
    0x23cad44: je     23caf60
    0x23cad4a: mov    rcx,QWORD PTR [rsp+0x70]
    0x23cad4f: test   rcx,rcx
    0x23cad52: je     23caf6e
    0x23cad58: mov    DWORD PTR [rsp+0x14],eax
    0x23cad5c: mov    DWORD PTR [rsp+0x18],ebp
    0x23cad60: mov    DWORD PTR [rsp+0x10],ebx
    0x23cad64: xorps  xmm0,xmm0
    0x23cad67: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x23cad6c: mov    QWORD PTR [rsp+0x30],0x0
    0x23cad75: lea    rdi,[rsp+0x30]
    0x23cad7a: call   1fb81b0 <GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::Allocator()@plt>
    0x23cad7f: mov    rax,QWORD PTR [r13+0x0]
    0x23cad83: mov    rax,QWORD PTR [rax+0x90]
    0x23cad8a: test   BYTE PTR [rsp+0x68],0x1
    0x23cad8f: lea    rdx,[rsp+0x69]
    0x23cad94: je     23cad9b
    0x23cad96: mov    rdx,QWORD PTR [rsp+0x78]
    0x23cad9b: mov    esi,0x1
    0x23cada0: mov    ecx,0xffffffff
    0x23cada5: mov    rdi,r13
    0x23cada8: call   rax
    0x23cadaa: mov    QWORD PTR [rsp+0x60],r13
    0x23cadaf: jmp    23caded
    0x23cadb1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23cadc0: mov    rdi,rbx
    0x23cadc3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cadc8: mov    rdi,r13
    0x23cadcb: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cadd0: mov    rdi,r15
    0x23cadd3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cadd8: mov    rdi,r12
    0x23caddb: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cade0: mov    rdi,rbp
    0x23cade3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cade8: mov    r13,QWORD PTR [rsp+0x60]
    0x23caded: mov    rax,QWORD PTR [r13+0x0]
    0x23cadf1: mov    rdi,r13
    0x23cadf4: call   QWORD PTR [rax+0x20]
    0x23cadf7: test   al,al
    0x23cadf9: je     23caf78
    0x23cadff: mov    rax,QWORD PTR [r13+0x0]
    0x23cae03: xor    esi,esi
    0x23cae05: mov    rdi,r13
    0x23cae08: call   QWORD PTR [rax+0xe8]
    0x23cae0e: lea    rbp,[rsp+0xd0]
    0x23cae16: lea    rbx,[rsp+0x98]
    0x23cae1e: lea    rdi,[rsp+0x40]
    0x23cae23: mov    rsi,rax
    0x23cae26: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cae2b: mov    rax,QWORD PTR [r13+0x0]
    0x23cae2f: mov    esi,0x1
    0x23cae34: mov    rdi,r13
    0x23cae37: call   QWORD PTR [rax+0xe8]
    0x23cae3d: lea    rdi,[rsp+0x80]
    0x23cae45: mov    rsi,rax
    0x23cae48: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cae4d: mov    rax,QWORD PTR [r13+0x0]
    0x23cae51: mov    esi,0x2
    0x23cae56: mov    rdi,r13
    0x23cae59: call   QWORD PTR [rax+0xe8]
    0x23cae5f: mov    rdi,rbp
    0x23cae62: mov    rsi,rax
    0x23cae65: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cae6a: mov    rax,QWORD PTR [r13+0x0]
    0x23cae6e: mov    esi,0x3
    0x23cae73: mov    rdi,r13
    0x23cae76: call   QWORD PTR [rax+0xe8]
    0x23cae7c: lea    rdi,[rsp+0xb8]
    0x23cae84: mov    rsi,rax
    0x23cae87: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cae8c: mov    rax,QWORD PTR [r13+0x0]
    0x23cae90: mov    esi,0x4
    0x23cae95: mov    rdi,r13
    0x23cae98: call   QWORD PTR [rax+0xe8]
    0x23cae9e: mov    rdi,rbx
    0x23caea1: mov    rsi,rax
    0x23caea4: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23caea9: mov    rsi,QWORD PTR [rsp+0x28]
    0x23caeae: cmp    rsi,QWORD PTR [rsp+0x30]
    0x23caeb3: jae    23caf10
    0x23caeb5: sub    rsp,0x8
    0x23caeb9: lea    rdi,[rsp+0x38]
    0x23caebe: lea    rbp,[rsp+0x48]
    0x23caec3: mov    rdx,rbp
    0x23caec6: lea    r12,[rsp+0x88]
    0x23caece: mov    rcx,r12
    0x23caed1: lea    r15,[rsp+0xd8]
    0x23caed9: mov    r8,r15
    0x23caedc: lea    r13,[rsp+0xc0]
    0x23caee4: mov    r9,r13
    0x23caee7: lea    rbx,[rsp+0xa0]
    0x23caeef: push   rbx
    0x23caef0: call   1f0c5f0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(GameEffects::ArgumentDefinition*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&)@plt>
    0x23caef5: add    rsp,0x10
    0x23caef9: add    QWORD PTR [rsp+0x28],0x78
    0x23caeff: jmp    23cadc0
    0x23caf04: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23caf10: lea    rdi,[rsp+0x20]
    0x23caf15: lea    rbp,[rsp+0x40]
    0x23caf1a: mov    rsi,rbp
    0x23caf1d: lea    r12,[rsp+0x80]
    0x23caf25: mov    rdx,r12
    0x23caf28: lea    r15,[rsp+0xd0]
    0x23caf30: mov    rcx,r15
    0x23caf33: lea    r13,[rsp+0xb8]
    0x23caf3b: mov    r8,r13
    0x23caf3e: lea    rbx,[rsp+0x98]
    0x23caf46: mov    r9,rbx
    0x23caf49: call   1e688c0 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&)@plt>
    0x23caf4e: jmp    23cadc0
    0x23caf53: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23caf60: shr    cl,1
    0x23caf62: movzx  ecx,cl
    0x23caf65: test   rcx,rcx
    0x23caf68: jne    23cad58
    0x23caf6e: lea    rbp,[rsp+0x68]
    0x23caf73: jmp    23cac22
    0x23caf78: mov    rax,QWORD PTR [r13+0x0]
    0x23caf7c: mov    rdi,r13
    0x23caf7f: call   QWORD PTR [rax+0x38]
    0x23caf82: lea    r12,[rsp+0x98]
    0x23caf8a: mov    rdi,r12
    0x23caf8d: call   1ef8820 <GameEffects::ModifierFlags::ModifierFlags()@plt>
    0x23caf92: mov    al,BYTE PTR [rsp+0x98]
    0x23caf99: mov    cl,BYTE PTR [rsp+0xf]
    0x23caf9d: add    cl,cl
    0x23caf9f: and    al,0xf0
    0x23cafa1: mov    dl,BYTE PTR [rsp+0xd]
    0x23cafa5: shl    dl,0x2
    0x23cafa8: mov    bl,BYTE PTR [rsp+0xc]
    0x23cafac: shl    bl,0x3
    0x23cafaf: or     bl,dl
    0x23cafb1: or     cl,BYTE PTR [rsp+0xe]
    0x23cafb5: or     cl,bl
    0x23cafb7: or     cl,al
    0x23cafb9: mov    BYTE PTR [rsp+0x98],cl
    0x23cafc0: lea    rbp,[rsp+0x8]
    0x23cafc5: mov    rdi,rbp
    0x23cafc8: call   1eb3bf0 <GameEffects::Memory::Allocator<GameEffects::IModifierDefinition>::Allocator()@plt>
    0x23cafcd: mov    ecx,DWORD PTR [rsp+0x18]
    0x23cafd1: test   ecx,ecx
    0x23cafd3: mov    eax,0x0
    0x23cafd8: cmovg  ax,cx
    0x23cafdc: mov    ecx,DWORD PTR [rsp+0x14]
    0x23cafe0: test   ecx,ecx
    0x23cafe2: mov    WORD PTR [rsp+0xd0],ax
    0x23cafea: mov    eax,0x0
    0x23cafef: cmovle cx,ax
    0x23caff3: mov    WORD PTR [rsp+0xb8],cx
    0x23caffb: lea    r15,[rsp+0x80]
    0x23cb003: mov    rdi,r15
    0x23cb006: mov    rsi,rbp
    0x23cb009: lea    rbp,[rsp+0x68]
    0x23cb00e: mov    rdx,rbp
    0x23cb011: lea    rcx,[rsp+0x1c]
    0x23cb016: mov    r8,r12
    0x23cb019: lea    r9,[rsp+0x20]
    0x23cb01e: lea    rax,[rsp+0xb8]
    0x23cb026: push   rax
    0x23cb027: lea    rax,[rsp+0xd8]
    0x23cb02f: push   rax
    0x23cb030: lea    rax,[rsp+0x108]
    0x23cb038: push   rax
    0x23cb039: lea    rax,[rsp+0x128]
    0x23cb041: push   rax
    0x23cb042: call   1f42310 <std::__1::shared_ptr<GameEffects::SimpleModifierDefinition> std::__1::shared_ptr<GameEffects::SimpleModifierDefinition>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::IModifierDefinition>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int&, GameEffects::ModifierFlags&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned short, unsigned short>(GameEffects::Memory::Allocator<GameEffects::IModifierDefinition> const&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, unsigned int&, GameEffects::ModifierFlags&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, unsigned short&&, unsigned short&&)@plt>
    0x23cb047: add    rsp,0x20
    0x23cb04b: movaps xmm0,XMMWORD PTR [rsp+0x80]
    0x23cb053: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x23cb058: xorps  xmm0,xmm0
    0x23cb05b: movaps XMMWORD PTR [rsp+0x80],xmm0
    0x23cb063: mov    rdi,r15
    0x23cb066: call   1f32e50 <std::__1::shared_ptr<GameEffects::SimpleModifierDefinition>::~shared_ptr()@plt>
    0x23cb06b: movaps xmm0,XMMWORD PTR [rsp+0x40]
    0x23cb070: movups XMMWORD PTR [rsp+0xe8],xmm0
    0x23cb078: xorps  xmm0,xmm0
    0x23cb07b: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x23cb080: mov    r12,QWORD PTR [rsp+0xb0]
    0x23cb088: mov    rdi,r12
    0x23cb08b: lea    rbx,[rsp+0xe8]
    0x23cb093: mov    rsi,rbx
    0x23cb096: call   1f227b0 <GameEffects::ModifierSystem::AddModifierDefinition(std::__1::shared_ptr<GameEffects::IModifierDefinition>)@plt>
    0x23cb09b: mov    rdi,rbx
    0x23cb09e: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x23cb0a3: mov    ebx,DWORD PTR [rsp+0x10]
    0x23cb0a7: add    ebx,0x1
    0x23cb0aa: lea    rdi,[rsp+0x40]
    0x23cb0af: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x23cb0b4: lea    rdi,[rsp+0x8]
    0x23cb0b9: call   1f62fc0 <GameEffects::Memory::Allocator<GameEffects::IModifierDefinition>::~Allocator()@plt>
    0x23cb0be: lea    rdi,[rsp+0x20]
    0x23cb0c3: call   1ec2d40 <std::__1::__vector_base<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::~__vector_base()@plt>
    0x23cb0c8: jmp    23cac22
    0x23cb0cd: mov    edi,ebx
    0x23cb0cf: call   1fa4f00 <GameEffects::Logging::LoadedModifierDefinitions(unsigned int)@plt>
    0x23cb0d4: mov    rax,QWORD PTR [r14]
    0x23cb0d7: mov    rdi,r14
    0x23cb0da: call   QWORD PTR [rax+0x38]
    0x23cb0dd: jmp    23cabf6
    0x23cb0e2: jmp    23cb1bd
    0x23cb0e7: jmp    23cb1bd
    0x23cb0ec: mov    rbp,rax
    0x23cb0ef: test   r14,r14
    0x23cb0f2: jne    23cb219
    0x23cb0f8: jmp    23cb221
    0x23cb0fd: mov    rbp,rax
    0x23cb100: lea    rdi,[rsp+0xe8]
    0x23cb108: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x23cb10d: lea    rdi,[rsp+0x40]
    0x23cb112: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x23cb117: jmp    23cb11c
    0x23cb119: mov    rbp,rax
    0x23cb11c: lea    rdi,[rsp+0x8]
    0x23cb121: call   1f62fc0 <GameEffects::Memory::Allocator<GameEffects::IModifierDefinition>::~Allocator()@plt>
    0x23cb126: jmp    23cb1d9
    0x23cb12b: jmp    23cb1d6
    0x23cb130: jmp    23cb132
    0x23cb132: mov    rbp,rax
    0x23cb135: jmp    23cb1e3
    0x23cb13a: mov    rbp,rax
    0x23cb13d: lea    rdi,[rsp+0x98]
    0x23cb145: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb14a: mov    r13,QWORD PTR [rsp+0x60]
    0x23cb14f: jmp    23cb18a
    0x23cb151: mov    rbp,rax
    0x23cb154: jmp    23cb1fd
    0x23cb159: mov    rbp,rax
    0x23cb15c: jmp    23cb1fd
    0x23cb161: mov    rbp,rax
    0x23cb164: jmp    23cb1fd
    0x23cb169: mov    rbp,rax
    0x23cb16c: jmp    23cb1fd
    0x23cb171: mov    rbp,rax
    0x23cb174: jmp    23cb1fd
    0x23cb179: jmp    23cb1bd
    0x23cb17b: jmp    23cb1d6
    0x23cb17d: mov    rbp,rax
    0x23cb180: jmp    23cb1f0
    0x23cb182: mov    rbp,rax
    0x23cb185: jmp    23cb1fd
    0x23cb187: mov    rbp,rax
    0x23cb18a: lea    rdi,[rsp+0xb8]
    0x23cb192: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb197: jmp    23cb19c
    0x23cb199: mov    rbp,rax
    0x23cb19c: lea    rdi,[rsp+0xd0]
    0x23cb1a4: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb1a9: jmp    23cb1ae
    0x23cb1ab: mov    rbp,rax
    0x23cb1ae: lea    rdi,[rsp+0x80]
    0x23cb1b6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb1bb: jmp    23cb1ca
    0x23cb1bd: mov    rbp,rax
    0x23cb1c0: test   r13,r13
    0x23cb1c3: jne    23cb20c
    0x23cb1c5: jmp    23cb214
    0x23cb1c7: mov    rbp,rax
    0x23cb1ca: lea    rdi,[rsp+0x40]
    0x23cb1cf: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb1d4: jmp    23cb1d9
    0x23cb1d6: mov    rbp,rax
    0x23cb1d9: lea    rdi,[rsp+0x20]
    0x23cb1de: call   1ec2d40 <std::__1::__vector_base<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::~__vector_base()@plt>
    0x23cb1e3: lea    rdi,[rsp+0xf8]
    0x23cb1eb: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb1f0: lea    rdi,[rsp+0x110]
    0x23cb1f8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb1fd: lea    rdi,[rsp+0x68]
    0x23cb202: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb207: test   r13,r13
    0x23cb20a: je     23cb214
    0x23cb20c: mov    rdi,r13
    0x23cb20f: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cb214: test   r14,r14
    0x23cb217: je     23cb221
    0x23cb219: mov    rdi,r14
    0x23cb21c: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cb221: mov    rdi,rbp
    0x23cb224: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23cab90);
}

// XP2 pending 0x23cb230
void DatabaseUtility::PopulateRequirementDefinitions(Database::IDatabaseConnection1 * pDB, GameEffects::RequirementSystem & requirementSystem) {
    /* XP2 assembly
    0x23cb230: push   rbp
    0x23cb231: push   r15
    0x23cb233: push   r14
    0x23cb235: push   r13
    0x23cb237: push   r12
    0x23cb239: push   rbx
    0x23cb23a: sub    rsp,0x148
    0x23cb241: mov    rbx,rsi
    0x23cb244: mov    rbp,rdi
    0x23cb247: mov    rax,QWORD PTR [rbp+0x0]
    0x23cb24b: lea    rsi,[rip+0xad6a8b]        # 2ea1cdd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc5ad>
    0x23cb252: mov    edx,0xffffffff
    0x23cb257: call   QWORD PTR [rax+0x18]
    0x23cb25a: mov    r15,rax
    0x23cb25d: mov    rax,QWORD PTR [rbp+0x0]
    0x23cb261: lea    rsi,[rip+0xad6b44]        # 2ea1dac <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc67c>
    0x23cb268: mov    edx,0xffffffff
    0x23cb26d: mov    rdi,rbp
    0x23cb270: call   QWORD PTR [rax+0x18]
    0x23cb273: mov    r14,rax
    0x23cb276: test   r15,r15
    0x23cb279: je     23cb2bb
    0x23cb27b: test   r14,r14
    0x23cb27e: je     23cb2bb
    0x23cb280: mov    QWORD PTR [rsp+0x90],rbx
    0x23cb288: xorps  xmm0,xmm0
    0x23cb28b: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x23cb290: mov    QWORD PTR [rsp+0x40],0x0
    0x23cb299: mov    DWORD PTR [rsp+0x2c],0x0
    0x23cb2a1: lea    r12,[rsp+0xa0]
    0x23cb2a9: lea    r13,[rsp+0xe0]
    0x23cb2b1: lea    rbx,[rsp+0x130]
    0x23cb2b9: jmp    23cb2fa
    0x23cb2bb: call   1f1f6a0 <GameEffects::Logging::ErrorLoadingRequirementDefinitions()@plt>
    0x23cb2c0: test   r14,r14
    0x23cb2c3: je     23cb2cd
    0x23cb2c5: mov    rdi,r14
    0x23cb2c8: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cb2cd: test   r15,r15
    0x23cb2d0: je     23cb2da
    0x23cb2d2: mov    rdi,r15
    0x23cb2d5: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cb2da: add    rsp,0x148
    0x23cb2e1: pop    rbx
    0x23cb2e2: pop    r12
    0x23cb2e4: pop    r13
    0x23cb2e6: pop    r14
    0x23cb2e8: pop    r15
    0x23cb2ea: pop    rbp
    0x23cb2eb: ret
    0x23cb2ec: nop    DWORD PTR [rax+0x0]
    0x23cb2f0: lea    rdi,[rsp+0x10]
    0x23cb2f5: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb2fa: mov    rax,QWORD PTR [r15]
    0x23cb2fd: mov    rdi,r15
    0x23cb300: call   QWORD PTR [rax+0x20]
    0x23cb303: test   al,al
    0x23cb305: je     23cb68c
    0x23cb30b: mov    rax,QWORD PTR [r15]
    0x23cb30e: xor    esi,esi
    0x23cb310: mov    rdi,r15
    0x23cb313: call   QWORD PTR [rax+0xe8]
    0x23cb319: lea    rdi,[rsp+0x10]
    0x23cb31e: mov    rsi,rax
    0x23cb321: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cb326: mov    rax,QWORD PTR [r15]
    0x23cb329: mov    esi,0x1
    0x23cb32e: mov    rdi,r15
    0x23cb331: call   QWORD PTR [rax+0xf8]
    0x23cb337: mov    DWORD PTR [rsp+0x7c],eax
    0x23cb33b: mov    rax,QWORD PTR [r15]
    0x23cb33e: mov    esi,0x2
    0x23cb343: mov    rdi,r15
    0x23cb346: call   QWORD PTR [rax+0xf0]
    0x23cb34c: mov    BYTE PTR [rsp+0xf],al
    0x23cb350: mov    rax,QWORD PTR [r15]
    0x23cb353: mov    esi,0x3
    0x23cb358: mov    rdi,r15
    0x23cb35b: call   QWORD PTR [rax+0xf0]
    0x23cb361: mov    BYTE PTR [rsp+0xe],al
    0x23cb365: mov    rax,QWORD PTR [r15]
    0x23cb368: mov    esi,0x4
    0x23cb36d: mov    rdi,r15
    0x23cb370: call   QWORD PTR [rax+0xf0]
    0x23cb376: mov    BYTE PTR [rsp+0xd],al
    0x23cb37a: mov    rax,QWORD PTR [r15]
    0x23cb37d: mov    esi,0x5
    0x23cb382: mov    rdi,r15
    0x23cb385: call   QWORD PTR [rax+0xf0]
    0x23cb38b: mov    BYTE PTR [rsp+0xc],al
    0x23cb38f: mov    rax,QWORD PTR [r15]
    0x23cb392: mov    esi,0x6
    0x23cb397: mov    rdi,r15
    0x23cb39a: call   QWORD PTR [rax+0xf8]
    0x23cb3a0: mov    DWORD PTR [rsp+0x78],eax
    0x23cb3a4: mov    rax,QWORD PTR [r15]
    0x23cb3a7: mov    esi,0x7
    0x23cb3ac: mov    rdi,r15
    0x23cb3af: call   QWORD PTR [rax+0xf8]
    0x23cb3b5: mov    DWORD PTR [rsp+0x74],eax
    0x23cb3b9: mov    rax,QWORD PTR [r15]
    0x23cb3bc: mov    esi,0x8
    0x23cb3c1: mov    rdi,r15
    0x23cb3c4: call   QWORD PTR [rax+0xf8]
    0x23cb3ca: mov    DWORD PTR [rsp+0x70],eax
    0x23cb3ce: mov    al,BYTE PTR [rsp+0x10]
    0x23cb3d2: test   al,0x1
    0x23cb3d4: je     23cb3e0
    0x23cb3d6: mov    rax,QWORD PTR [rsp+0x18]
    0x23cb3db: jmp    23cb3e5
    0x23cb3dd: nop    DWORD PTR [rax]
    0x23cb3e0: shr    al,1
    0x23cb3e2: movzx  eax,al
    0x23cb3e5: xorps  xmm0,xmm0
    0x23cb3e8: test   rax,rax
    0x23cb3eb: je     23cb2f0
    0x23cb3f1: movaps XMMWORD PTR [rsp+0x50],xmm0
    0x23cb3f6: mov    QWORD PTR [rsp+0x60],0x0
    0x23cb3ff: lea    rdi,[rsp+0x60]
    0x23cb404: call   1fb81b0 <GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::Allocator()@plt>
    0x23cb409: mov    rax,QWORD PTR [r14]
    0x23cb40c: mov    rax,QWORD PTR [rax+0x90]
    0x23cb413: test   BYTE PTR [rsp+0x10],0x1
    0x23cb418: lea    rdx,[rsp+0x11]
    0x23cb41d: je     23cb424
    0x23cb41f: mov    rdx,QWORD PTR [rsp+0x20]
    0x23cb424: mov    esi,0x1
    0x23cb429: mov    ecx,0xffffffff
    0x23cb42e: mov    rdi,r14
    0x23cb431: call   rax
    0x23cb433: mov    QWORD PTR [rsp+0x98],r14
    0x23cb43b: jmp    23cb476
    0x23cb43d: nop    DWORD PTR [rax]
    0x23cb440: mov    rdi,rbx
    0x23cb443: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb448: mov    rdi,rbp
    0x23cb44b: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb450: mov    rdi,r13
    0x23cb453: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb458: mov    rdi,r14
    0x23cb45b: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb460: mov    rdi,r12
    0x23cb463: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb468: mov    rbx,rbp
    0x23cb46b: mov    r13,r14
    0x23cb46e: mov    r14,QWORD PTR [rsp+0x98]
    0x23cb476: mov    rax,QWORD PTR [r14]
    0x23cb479: mov    rdi,r14
    0x23cb47c: call   QWORD PTR [rax+0x20]
    0x23cb47f: test   al,al
    0x23cb481: je     23cb59f
    0x23cb487: mov    rax,QWORD PTR [r14]
    0x23cb48a: xor    esi,esi
    0x23cb48c: mov    rdi,r14
    0x23cb48f: call   QWORD PTR [rax+0xe8]
    0x23cb495: lea    rbp,[rsp+0x118]
    0x23cb49d: mov    rdi,r12
    0x23cb4a0: mov    rsi,rax
    0x23cb4a3: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cb4a8: mov    rax,QWORD PTR [r14]
    0x23cb4ab: mov    esi,0x1
    0x23cb4b0: mov    rdi,r14
    0x23cb4b3: call   QWORD PTR [rax+0xe8]
    0x23cb4b9: mov    rdi,r13
    0x23cb4bc: mov    rsi,rax
    0x23cb4bf: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cb4c4: mov    rax,QWORD PTR [r14]
    0x23cb4c7: mov    esi,0x2
    0x23cb4cc: mov    rdi,r14
    0x23cb4cf: call   QWORD PTR [rax+0xe8]
    0x23cb4d5: mov    rdi,rbp
    0x23cb4d8: mov    rsi,rax
    0x23cb4db: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cb4e0: mov    rax,QWORD PTR [r14]
    0x23cb4e3: mov    esi,0x3
    0x23cb4e8: mov    rdi,r14
    0x23cb4eb: call   QWORD PTR [rax+0xe8]
    0x23cb4f1: mov    rdi,rbx
    0x23cb4f4: mov    rsi,rax
    0x23cb4f7: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cb4fc: mov    rax,QWORD PTR [r14]
    0x23cb4ff: mov    esi,0x4
    0x23cb504: mov    rdi,r14
    0x23cb507: call   QWORD PTR [rax+0xe8]
    0x23cb50d: lea    rdi,[rsp+0x100]
    0x23cb515: mov    rsi,rax
    0x23cb518: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cb51d: mov    rsi,QWORD PTR [rsp+0x58]
    0x23cb522: cmp    rsi,QWORD PTR [rsp+0x60]
    0x23cb527: jae    23cb570
    0x23cb529: sub    rsp,0x8
    0x23cb52d: lea    rdi,[rsp+0x68]
    0x23cb532: mov    rdx,r12
    0x23cb535: mov    rcx,r13
    0x23cb538: mov    r8,rbp
    0x23cb53b: mov    r9,rbx
    0x23cb53e: mov    r14,r13
    0x23cb541: mov    r13,rbp
    0x23cb544: mov    rbp,rbx
    0x23cb547: lea    rbx,[rsp+0x108]
    0x23cb54f: push   rbx
    0x23cb550: call   1f0c5f0 <void GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::construct<GameEffects::ArgumentDefinition, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(GameEffects::ArgumentDefinition*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&)@plt>
    0x23cb555: add    rsp,0x10
    0x23cb559: add    QWORD PTR [rsp+0x58],0x78
    0x23cb55f: jmp    23cb440
    0x23cb564: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23cb570: lea    rdi,[rsp+0x50]
    0x23cb575: mov    rsi,r12
    0x23cb578: mov    rdx,r13
    0x23cb57b: mov    rcx,rbp
    0x23cb57e: mov    r8,rbx
    0x23cb581: mov    r14,r13
    0x23cb584: mov    r13,rbp
    0x23cb587: mov    rbp,rbx
    0x23cb58a: lea    rbx,[rsp+0x100]
    0x23cb592: mov    r9,rbx
    0x23cb595: call   1e688c0 <void std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::__emplace_back_slow_path<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&)@plt>
    0x23cb59a: jmp    23cb440
    0x23cb59f: mov    rax,QWORD PTR [r14]
    0x23cb5a2: mov    rdi,r14
    0x23cb5a5: call   QWORD PTR [rax+0x38]
    0x23cb5a8: lea    rbp,[rsp+0x118]
    0x23cb5b0: mov    rdi,rbp
    0x23cb5b3: call   1eba920 <GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition>::Allocator()@plt>
    0x23cb5b8: mov    rdi,r13
    0x23cb5bb: mov    rsi,rbp
    0x23cb5be: lea    rdx,[rsp+0x10]
    0x23cb5c3: lea    rcx,[rsp+0x7c]
    0x23cb5c8: lea    r8,[rsp+0x78]
    0x23cb5cd: lea    r9,[rsp+0x74]
    0x23cb5d2: lea    rax,[rsp+0x50]
    0x23cb5d7: push   rax
    0x23cb5d8: lea    rax,[rsp+0x14]
    0x23cb5dd: push   rax
    0x23cb5de: lea    rax,[rsp+0x1d]
    0x23cb5e3: push   rax
    0x23cb5e4: lea    rax,[rsp+0x26]
    0x23cb5e9: push   rax
    0x23cb5ea: lea    rax,[rsp+0x2f]
    0x23cb5ef: push   rax
    0x23cb5f0: lea    rax,[rsp+0x98]
    0x23cb5f8: push   rax
    0x23cb5f9: call   1f52fe0 <std::__1::shared_ptr<GameEffects::SimpleRequirementDefinition> std::__1::shared_ptr<GameEffects::SimpleRequirementDefinition>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int&, int&, int&, int&, bool&, bool&, bool&, bool&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > >(GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> const&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, unsigned int&, int&, int&, int&, bool&, bool&, bool&, bool&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >&&)@plt>
    0x23cb5fe: add    rsp,0x30
    0x23cb602: movaps xmm0,XMMWORD PTR [rsp+0xe0]
    0x23cb60a: movups XMMWORD PTR [rsp+0xa0],xmm0
    0x23cb612: xorps  xmm0,xmm0
    0x23cb615: movaps XMMWORD PTR [rsp+0xe0],xmm0
    0x23cb61d: mov    rdi,r13
    0x23cb620: call   1e97f10 <std::__1::shared_ptr<GameEffects::SimpleRequirementDefinition>::~shared_ptr()@plt>
    0x23cb625: mov    rax,QWORD PTR [rsp+0x38]
    0x23cb62a: cmp    rax,QWORD PTR [rsp+0x40]
    0x23cb62f: jae    23cb65b
    0x23cb631: mov    rcx,QWORD PTR [rsp+0xa0]
    0x23cb639: mov    QWORD PTR [rax],rcx
    0x23cb63c: mov    rcx,QWORD PTR [rsp+0xa8]
    0x23cb644: mov    QWORD PTR [rax+0x8],rcx
    0x23cb648: xorps  xmm0,xmm0
    0x23cb64b: movaps XMMWORD PTR [rsp+0xa0],xmm0
    0x23cb653: add    QWORD PTR [rsp+0x38],0x10
    0x23cb659: jmp    23cb668
    0x23cb65b: lea    rdi,[rsp+0x30]
    0x23cb660: mov    rsi,r12
    0x23cb663: call   1ed6f60 <void std::__1::vector<std::__1::shared_ptr<GameEffects::IRequirementDefinition>, std::__1::allocator<std::__1::shared_ptr<GameEffects::IRequirementDefinition> > >::__push_back_slow_path<std::__1::shared_ptr<GameEffects::IRequirementDefinition> >(std::__1::shared_ptr<GameEffects::IRequirementDefinition>&&)@plt>
    0x23cb668: add    DWORD PTR [rsp+0x2c],0x1
    0x23cb66d: mov    rdi,r12
    0x23cb670: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x23cb675: mov    rdi,rbp
    0x23cb678: call   1f83640 <GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition>::~Allocator()@plt>
    0x23cb67d: lea    rdi,[rsp+0x50]
    0x23cb682: call   1ec2d40 <std::__1::__vector_base<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::~__vector_base()@plt>
    0x23cb687: jmp    23cb2f0
    0x23cb68c: xorps  xmm0,xmm0
    0x23cb68f: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23cb694: mov    QWORD PTR [rsp+0x20],0x0
    0x23cb69d: mov    rcx,QWORD PTR [rsp+0x30]
    0x23cb6a2: cmp    rcx,QWORD PTR [rsp+0x38]
    0x23cb6a7: je     23cb8e3
    0x23cb6ad: mov    QWORD PTR [rsp+0x88],rcx
    0x23cb6b5: mov    r12,QWORD PTR [rsp+0x10]
    0x23cb6ba: mov    r13,QWORD PTR [rsp+0x18]
    0x23cb6bf: cmp    r13,r12
    0x23cb6c2: je     23cb6e2
    0x23cb6c4: mov    rbp,r12
    0x23cb6c7: sub    rbp,r13
    0x23cb6ca: add    r13,0xffffffffffffffe8
    0x23cb6ce: xchg   ax,ax
    0x23cb6d0: mov    rdi,r13
    0x23cb6d3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb6d8: add    r13,0xffffffffffffffe8
    0x23cb6dc: add    rbp,0x18
    0x23cb6e0: jne    23cb6d0
    0x23cb6e2: mov    QWORD PTR [rsp+0x18],r12
    0x23cb6e7: mov    r13,QWORD PTR [rsp+0x88]
    0x23cb6ef: mov    rax,QWORD PTR [r13+0x0]
    0x23cb6f3: mov    QWORD PTR [rsp+0xd0],rax
    0x23cb6fb: mov    rax,QWORD PTR [r13+0x8]
    0x23cb6ff: mov    QWORD PTR [rsp+0xd8],rax
    0x23cb707: test   rax,rax
    0x23cb70a: je     23cb715
    0x23cb70c: lock add QWORD PTR [rax+0x8],0x1
    0x23cb715: mov    rbp,QWORD PTR [rsp+0x90]
    0x23cb71d: mov    rdi,rbp
    0x23cb720: lea    r12,[rsp+0xd0]
    0x23cb728: mov    rsi,r12
    0x23cb72b: call   1e40070 <GameEffects::RequirementSystem::AddRequirementDefinition(std::__1::shared_ptr<GameEffects::IRequirementDefinition>)@plt>
    0x23cb730: mov    rdi,r12
    0x23cb733: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x23cb738: lea    rax,[r13+0x10]
    0x23cb73c: mov    QWORD PTR [rsp+0x80],rax
    0x23cb744: cmp    QWORD PTR [rsp+0x38],rax
    0x23cb749: je     23cb8cd
    0x23cb74f: mov    rax,QWORD PTR [rsp+0x80]
    0x23cb757: mov    r12,rax
    0x23cb75a: mov    rbx,rax
    0x23cb75d: mov    rdi,QWORD PTR [r13+0x0]
    0x23cb761: mov    rax,QWORD PTR [rdi]
    0x23cb764: mov    rsi,QWORD PTR [r12]
    0x23cb768: call   QWORD PTR [rax+0x68]
    0x23cb76b: test   al,al
    0x23cb76d: je     23cb7e3
    0x23cb76f: mov    rax,QWORD PTR [rbx]
    0x23cb772: mov    QWORD PTR [rsp+0xc0],rax
    0x23cb77a: mov    rax,QWORD PTR [r12+0x8]
    0x23cb77f: mov    QWORD PTR [rsp+0xc8],rax
    0x23cb787: test   rax,rax
    0x23cb78a: je     23cb795
    0x23cb78c: lock add QWORD PTR [rax+0x8],0x1
    0x23cb795: mov    rdi,rbp
    0x23cb798: lea    rbp,[rsp+0xc0]
    0x23cb7a0: mov    rsi,rbp
    0x23cb7a3: call   1e40070 <GameEffects::RequirementSystem::AddRequirementDefinition(std::__1::shared_ptr<GameEffects::IRequirementDefinition>)@plt>
    0x23cb7a8: mov    rdi,rbp
    0x23cb7ab: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x23cb7b0: mov    rdi,QWORD PTR [r13+0x0]
    0x23cb7b4: mov    rsi,QWORD PTR [r12]
    0x23cb7b8: call   1f30680 <GameEffects::Logging::DuplicateRequirementDefinition(GameEffects::IRequirementDefinition*, GameEffects::IRequirementDefinition*)@plt>
    0x23cb7bd: mov    rdi,QWORD PTR [r12]
    0x23cb7c1: mov    rax,QWORD PTR [rdi]
    0x23cb7c4: call   QWORD PTR [rax+0x10]
    0x23cb7c7: mov    rdi,QWORD PTR [rsp+0x18]
    0x23cb7cc: cmp    rdi,QWORD PTR [rsp+0x20]
    0x23cb7d1: jae    23cb7fa
    0x23cb7d3: mov    rsi,rax
    0x23cb7d6: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x23cb7db: add    QWORD PTR [rsp+0x18],0x18
    0x23cb7e1: jmp    23cb807
    0x23cb7e3: add    r12,0x10
    0x23cb7e7: mov    rbx,r12
    0x23cb7ea: cmp    QWORD PTR [rsp+0x38],rbx
    0x23cb7ef: jne    23cb75d
    0x23cb7f5: jmp    23cb8cd
    0x23cb7fa: lea    rdi,[rsp+0x10]
    0x23cb7ff: mov    rsi,rax
    0x23cb802: call   1f7cc80 <void std::__1::vector<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >::__emplace_back_slow_path<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&>(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x23cb807: mov    QWORD PTR [rsp+0xb8],rbx
    0x23cb80f: lea    rax,[r12+0x10]
    0x23cb814: mov    rbp,QWORD PTR [rsp+0x38]
    0x23cb819: cmp    rax,rbp
    0x23cb81c: lea    rbx,[rsp+0x50]
    0x23cb821: je     23cb871
    0x23cb823: add    rbp,0xfffffffffffffff0
    0x23cb827: nop    WORD PTR [rax+rax*1+0x0]
    0x23cb830: mov    rax,QWORD PTR [r12]
    0x23cb834: mov    rcx,QWORD PTR [r12+0x10]
    0x23cb839: mov    rdx,QWORD PTR [r12+0x18]
    0x23cb83e: xorps  xmm0,xmm0
    0x23cb841: movups XMMWORD PTR [r12+0x10],xmm0
    0x23cb847: mov    QWORD PTR [rsp+0x50],rax
    0x23cb84c: mov    QWORD PTR [r12],rcx
    0x23cb850: mov    rax,QWORD PTR [r12+0x8]
    0x23cb855: mov    QWORD PTR [rsp+0x58],rax
    0x23cb85a: mov    QWORD PTR [r12+0x8],rdx
    0x23cb85f: lea    r12,[r12+0x10]
    0x23cb864: mov    rdi,rbx
    0x23cb867: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x23cb86c: cmp    rbp,r12
    0x23cb86f: jne    23cb830
    0x23cb871: mov    rbp,QWORD PTR [rsp+0x38]
    0x23cb876: cmp    rbp,r12
    0x23cb879: je     23cb8a2
    0x23cb87b: mov    r13,r12
    0x23cb87e: sub    r13,rbp
    0x23cb881: add    rbp,0xfffffffffffffff0
    0x23cb885: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23cb890: mov    rdi,rbp
    0x23cb893: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x23cb898: add    rbp,0xfffffffffffffff0
    0x23cb89c: add    r13,0x10
    0x23cb8a0: jne    23cb890
    0x23cb8a2: mov    QWORD PTR [rsp+0x38],r12
    0x23cb8a7: mov    rbx,QWORD PTR [rsp+0xb8]
    0x23cb8af: mov    r12,rbx
    0x23cb8b2: mov    rbp,QWORD PTR [rsp+0x90]
    0x23cb8ba: mov    r13,QWORD PTR [rsp+0x88]
    0x23cb8c2: cmp    QWORD PTR [rsp+0x38],rbx
    0x23cb8c7: jne    23cb75d
    0x23cb8cd: mov    rax,QWORD PTR [rsp+0x80]
    0x23cb8d5: mov    rcx,rax
    0x23cb8d8: cmp    rax,QWORD PTR [rsp+0x38]
    0x23cb8dd: jne    23cb6ad
    0x23cb8e3: mov    edi,DWORD PTR [rsp+0x2c]
    0x23cb8e7: call   1e03880 <GameEffects::Logging::LoadedRequirementDefinitions(unsigned int)@plt>
    0x23cb8ec: mov    rax,QWORD PTR [r15]
    0x23cb8ef: mov    rdi,r15
    0x23cb8f2: call   QWORD PTR [rax+0x38]
    0x23cb8f5: lea    rdi,[rsp+0x10]
    0x23cb8fa: call   1e97120 <std::__1::__vector_base<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >::~__vector_base()@plt>
    0x23cb8ff: lea    rdi,[rsp+0x30]
    0x23cb904: call   1f451d0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IRequirementDefinition>, std::__1::allocator<std::__1::shared_ptr<GameEffects::IRequirementDefinition> > >::~__vector_base()@plt>
    0x23cb909: test   r14,r14
    0x23cb90c: jne    23cb2c5
    0x23cb912: jmp    23cb2cd
    0x23cb917: jmp    23cb986
    0x23cb919: mov    rbp,rax
    0x23cb91c: test   r14,r14
    0x23cb91f: jne    23cba44
    0x23cb925: jmp    23cba4c
    0x23cb92a: mov    rbp,rax
    0x23cb92d: test   r15,r15
    0x23cb930: jne    23cba51
    0x23cb936: jmp    23cba59
    0x23cb93b: mov    rbp,rax
    0x23cb93e: lea    rdi,[rsp+0xa0]
    0x23cb946: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x23cb94b: jmp    23cb950
    0x23cb94d: mov    rbp,rax
    0x23cb950: lea    rdi,[rsp+0x118]
    0x23cb958: call   1f83640 <GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition>::~Allocator()@plt>
    0x23cb95d: jmp    23cba21
    0x23cb962: mov    rbp,rax
    0x23cb965: lea    rdi,[rsp+0xd0]
    0x23cb96d: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x23cb972: jmp    23cb989
    0x23cb974: mov    rbp,rax
    0x23cb977: lea    rdi,[rsp+0xc0]
    0x23cb97f: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x23cb984: jmp    23cb989
    0x23cb986: mov    rbp,rax
    0x23cb989: lea    rdi,[rsp+0x10]
    0x23cb98e: call   1e97120 <std::__1::__vector_base<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >::~__vector_base()@plt>
    0x23cb993: jmp    23cba35
    0x23cb998: jmp    23cba1e
    0x23cb99d: jmp    23cb9c5
    0x23cb99f: jmp    23cb9c5
    0x23cb9a1: jmp    23cb9c5
    0x23cb9a3: jmp    23cb9c5
    0x23cb9a5: jmp    23cb9c5
    0x23cb9a7: jmp    23cb9c5
    0x23cb9a9: mov    rbp,rax
    0x23cb9ac: lea    rdi,[rsp+0x100]
    0x23cb9b4: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb9b9: mov    r14,QWORD PTR [rsp+0x98]
    0x23cb9c1: jmp    23cb9d4
    0x23cb9c3: jmp    23cb9c5
    0x23cb9c5: mov    rbp,rax
    0x23cb9c8: jmp    23cba2b
    0x23cb9ca: mov    rbp,rax
    0x23cb9cd: jmp    23cba35
    0x23cb9cf: jmp    23cba1e
    0x23cb9d1: mov    rbp,rax
    0x23cb9d4: lea    rdi,[rsp+0x130]
    0x23cb9dc: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb9e1: jmp    23cb9eb
    0x23cb9e3: mov    rbp,rax
    0x23cb9e6: jmp    23cba35
    0x23cb9e8: mov    rbp,rax
    0x23cb9eb: lea    rdi,[rsp+0x118]
    0x23cb9f3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cb9f8: jmp    23cb9fd
    0x23cb9fa: mov    rbp,rax
    0x23cb9fd: lea    rdi,[rsp+0xe0]
    0x23cba05: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cba0a: jmp    23cba0f
    0x23cba0c: mov    rbp,rax
    0x23cba0f: lea    rdi,[rsp+0xa0]
    0x23cba17: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cba1c: jmp    23cba21
    0x23cba1e: mov    rbp,rax
    0x23cba21: lea    rdi,[rsp+0x50]
    0x23cba26: call   1ec2d40 <std::__1::__vector_base<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::~__vector_base()@plt>
    0x23cba2b: lea    rdi,[rsp+0x10]
    0x23cba30: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cba35: lea    rdi,[rsp+0x30]
    0x23cba3a: call   1f451d0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IRequirementDefinition>, std::__1::allocator<std::__1::shared_ptr<GameEffects::IRequirementDefinition> > >::~__vector_base()@plt>
    0x23cba3f: test   r14,r14
    0x23cba42: je     23cba4c
    0x23cba44: mov    rdi,r14
    0x23cba47: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cba4c: test   r15,r15
    0x23cba4f: je     23cba59
    0x23cba51: mov    rdi,r15
    0x23cba54: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cba59: mov    rdi,rbp
    0x23cba5c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23cb230);
}

// XP2 pending 0x23cba70
void DatabaseUtility::PopulateRequirementSetDefinitions(Database::IDatabaseConnection1 * pDB, GameEffects::RequirementSystem & requirementSystem) {
    /* XP2 assembly
    0x23cba70: push   rbp
    0x23cba71: push   r15
    0x23cba73: push   r14
    0x23cba75: push   r13
    0x23cba77: push   r12
    0x23cba79: push   rbx
    0x23cba7a: sub    rsp,0x88
    0x23cba81: mov    r15,rsi
    0x23cba84: mov    rbx,rdi
    0x23cba87: mov    rax,QWORD PTR [rbx]
    0x23cba8a: lea    rsi,[rip+0xad637a]        # 2ea1e0b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc6db>
    0x23cba91: mov    edx,0xffffffff
    0x23cba96: call   QWORD PTR [rax+0x18]
    0x23cba99: mov    r14,rax
    0x23cba9c: mov    rax,QWORD PTR [rbx]
    0x23cba9f: lea    rsi,[rip+0xad6406]        # 2ea1eac <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc77c>
    0x23cbaa6: mov    edx,0xffffffff
    0x23cbaab: mov    rdi,rbx
    0x23cbaae: call   QWORD PTR [rax+0x18]
    0x23cbab1: mov    rbx,rax
    0x23cbab4: test   r14,r14
    0x23cbab7: je     23cbad7
    0x23cbab9: test   rbx,rbx
    0x23cbabc: je     23cbad7
    0x23cbabe: lea    rbp,[rsp+0x20]
    0x23cbac3: mov    DWORD PTR [rsp+0x8],0x0
    0x23cbacb: lea    r13,[rsp+0x48]
    0x23cbad0: lea    r12,[rsp+0x30]
    0x23cbad5: jmp    23cbb18
    0x23cbad7: call   1ef1150 <GameEffects::Logging::ErrorLoadingRequirementSetDefinitions()@plt>
    0x23cbadc: test   rbx,rbx
    0x23cbadf: je     23cbae9
    0x23cbae1: mov    rdi,rbx
    0x23cbae4: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cbae9: test   r14,r14
    0x23cbaec: je     23cbaf6
    0x23cbaee: mov    rdi,r14
    0x23cbaf1: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cbaf6: add    rsp,0x88
    0x23cbafd: pop    rbx
    0x23cbafe: pop    r12
    0x23cbb00: pop    r13
    0x23cbb02: pop    r14
    0x23cbb04: pop    r15
    0x23cbb06: pop    rbp
    0x23cbb07: ret
    0x23cbb08: nop    DWORD PTR [rax+rax*1+0x0]
    0x23cbb10: mov    rdi,r13
    0x23cbb13: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cbb18: mov    rax,QWORD PTR [r14]
    0x23cbb1b: mov    rdi,r14
    0x23cbb1e: call   QWORD PTR [rax+0x20]
    0x23cbb21: test   al,al
    0x23cbb23: je     23cbd02
    0x23cbb29: mov    rax,QWORD PTR [r14]
    0x23cbb2c: xor    esi,esi
    0x23cbb2e: mov    rdi,r14
    0x23cbb31: call   QWORD PTR [rax+0xe8]
    0x23cbb37: mov    rdi,r13
    0x23cbb3a: mov    rsi,rax
    0x23cbb3d: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cbb42: mov    rax,QWORD PTR [r14]
    0x23cbb45: mov    esi,0x1
    0x23cbb4a: mov    rdi,r14
    0x23cbb4d: call   QWORD PTR [rax+0xf8]
    0x23cbb53: mov    DWORD PTR [rsp+0xc],eax
    0x23cbb57: mov    al,BYTE PTR [rsp+0x48]
    0x23cbb5b: test   al,0x1
    0x23cbb5d: je     23cbb70
    0x23cbb5f: mov    rax,QWORD PTR [rsp+0x50]
    0x23cbb64: test   rax,rax
    0x23cbb67: jne    23cbb7a
    0x23cbb69: jmp    23cbb10
    0x23cbb6b: nop    DWORD PTR [rax+rax*1+0x0]
    0x23cbb70: shr    al,1
    0x23cbb72: movzx  eax,al
    0x23cbb75: test   rax,rax
    0x23cbb78: je     23cbb10
    0x23cbb7a: xorps  xmm0,xmm0
    0x23cbb7d: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23cbb82: mov    QWORD PTR [rsp+0x20],0x0
    0x23cbb8b: mov    rdi,rbp
    0x23cbb8e: call   1ea4a40 <GameEffects::Memory::Allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::Allocator()@plt>
    0x23cbb93: mov    rax,QWORD PTR [rbx]
    0x23cbb96: mov    rax,QWORD PTR [rax+0x90]
    0x23cbb9d: test   BYTE PTR [rsp+0x48],0x1
    0x23cbba2: lea    rdx,[rsp+0x49]
    0x23cbba7: je     23cbbae
    0x23cbba9: mov    rdx,QWORD PTR [rsp+0x58]
    0x23cbbae: mov    esi,0x1
    0x23cbbb3: mov    ecx,0xffffffff
    0x23cbbb8: mov    rdi,rbx
    0x23cbbbb: call   rax
    0x23cbbbd: jmp    23cbbc8
    0x23cbbbf: nop
    0x23cbbc0: mov    rdi,r12
    0x23cbbc3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cbbc8: mov    rax,QWORD PTR [rbx]
    0x23cbbcb: mov    rdi,rbx
    0x23cbbce: call   QWORD PTR [rax+0x20]
    0x23cbbd1: test   al,al
    0x23cbbd3: je     23cbc52
    0x23cbbd5: mov    rax,QWORD PTR [rbx]
    0x23cbbd8: xor    esi,esi
    0x23cbbda: mov    rdi,rbx
    0x23cbbdd: call   QWORD PTR [rax+0xe8]
    0x23cbbe3: mov    rdi,r12
    0x23cbbe6: mov    rsi,rax
    0x23cbbe9: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cbbee: movzx  eax,BYTE PTR [rsp+0x30]
    0x23cbbf3: test   al,0x1
    0x23cbbf5: je     23cbc10
    0x23cbbf7: mov    rax,QWORD PTR [rsp+0x38]
    0x23cbbfc: test   rax,rax
    0x23cbbff: jne    23cbc1a
    0x23cbc01: jmp    23cbbc0
    0x23cbc03: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23cbc10: shr    al,1
    0x23cbc12: movzx  eax,al
    0x23cbc15: test   rax,rax
    0x23cbc18: je     23cbbc0
    0x23cbc1a: mov    rsi,QWORD PTR [rsp+0x18]
    0x23cbc1f: cmp    rsi,QWORD PTR [rsp+0x20]
    0x23cbc24: jae    23cbc40
    0x23cbc26: mov    rdi,rbp
    0x23cbc29: mov    rdx,r12
    0x23cbc2c: call   1ec91b0 <void GameEffects::Memory::Allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >::construct<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >*, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&)@plt>
    0x23cbc31: add    QWORD PTR [rsp+0x18],0x18
    0x23cbc37: jmp    23cbbc0
    0x23cbc39: nop    DWORD PTR [rax+0x0]
    0x23cbc40: lea    rdi,[rsp+0x10]
    0x23cbc45: mov    rsi,r12
    0x23cbc48: call   1e8cf20 <void std::__1::vector<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, GameEffects::Memory::Allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >::__emplace_back_slow_path<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&)@plt>
    0x23cbc4d: jmp    23cbbc0
    0x23cbc52: mov    rax,QWORD PTR [rbx]
    0x23cbc55: mov    rdi,rbx
    0x23cbc58: call   QWORD PTR [rax+0x38]
    0x23cbc5b: mov    QWORD PTR [rsp+0x28],r15
    0x23cbc60: mov    rbp,r13
    0x23cbc63: mov    r13,rsp
    0x23cbc66: mov    rdi,r13
    0x23cbc69: call   1eba920 <GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition>::Allocator()@plt>
    0x23cbc6e: lea    r15,[rsp+0x60]
    0x23cbc73: mov    rdi,r15
    0x23cbc76: mov    rsi,r13
    0x23cbc79: mov    r13,rbp
    0x23cbc7c: mov    rdx,r13
    0x23cbc7f: lea    rcx,[rsp+0xc]
    0x23cbc84: lea    r8,[rsp+0x10]
    0x23cbc89: call   1f3ecf0 <std::__1::shared_ptr<GameEffects::SimpleRequirementSetDefinition> std::__1::shared_ptr<GameEffects::SimpleRequirementSetDefinition>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int&, std::__1::vector<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, GameEffects::Memory::Allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > >(GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition> const&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&&, unsigned int&, std::__1::vector<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, GameEffects::Memory::Allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >&&)@plt>
    0x23cbc8e: movaps xmm0,XMMWORD PTR [rsp+0x60]
    0x23cbc93: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x23cbc98: xorps  xmm0,xmm0
    0x23cbc9b: movaps XMMWORD PTR [rsp+0x60],xmm0
    0x23cbca0: mov    rdi,r15
    0x23cbca3: call   1ea2c80 <std::__1::shared_ptr<GameEffects::SimpleRequirementSetDefinition>::~shared_ptr()@plt>
    0x23cbca8: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x23cbcad: movups XMMWORD PTR [rsp+0x78],xmm0
    0x23cbcb2: xorps  xmm0,xmm0
    0x23cbcb5: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x23cbcba: mov    rdi,QWORD PTR [rsp+0x28]
    0x23cbcbf: lea    rbp,[rsp+0x78]
    0x23cbcc4: mov    rsi,rbp
    0x23cbcc7: call   1edea80 <GameEffects::RequirementSystem::AddRequirementSetDefinition(std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>)@plt>
    0x23cbccc: mov    rdi,rbp
    0x23cbccf: call   1e1e6b0 <std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>::~shared_ptr()@plt>
    0x23cbcd4: add    DWORD PTR [rsp+0x8],0x1
    0x23cbcd9: mov    rdi,r12
    0x23cbcdc: call   1e1e6b0 <std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>::~shared_ptr()@plt>
    0x23cbce1: mov    rdi,rsp
    0x23cbce4: call   1f83640 <GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition>::~Allocator()@plt>
    0x23cbce9: lea    rdi,[rsp+0x10]
    0x23cbcee: call   1f6aa00 <std::__1::__vector_base<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, GameEffects::Memory::Allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >::~__vector_base()@plt>
    0x23cbcf3: lea    rbp,[rsp+0x20]
    0x23cbcf8: mov    r15,QWORD PTR [rsp+0x28]
    0x23cbcfd: jmp    23cbb10
    0x23cbd02: mov    edi,DWORD PTR [rsp+0x8]
    0x23cbd06: call   1e3beb0 <GameEffects::Logging::LoadedRequirementSetDefinitions(unsigned int)@plt>
    0x23cbd0b: mov    rax,QWORD PTR [r14]
    0x23cbd0e: mov    rdi,r14
    0x23cbd11: call   QWORD PTR [rax+0x38]
    0x23cbd14: jmp    23cbadc
    0x23cbd19: jmp    23cbd77
    0x23cbd1b: jmp    23cbd77
    0x23cbd1d: mov    rbp,rax
    0x23cbd20: test   r14,r14
    0x23cbd23: je     23cbdb0
    0x23cbd29: mov    rdi,r14
    0x23cbd2c: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cbd31: mov    rdi,rbp
    0x23cbd34: call   1f76d40 <_Unwind_Resume@plt>
    0x23cbd39: mov    rbp,rax
    0x23cbd3c: lea    rdi,[rsp+0x78]
    0x23cbd41: call   1e1e6b0 <std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>::~shared_ptr()@plt>
    0x23cbd46: lea    rdi,[rsp+0x30]
    0x23cbd4b: call   1e1e6b0 <std::__1::shared_ptr<GameEffects::IRequirementSetDefinition>::~shared_ptr()@plt>
    0x23cbd50: jmp    23cbd55
    0x23cbd52: mov    rbp,rax
    0x23cbd55: mov    rdi,rsp
    0x23cbd58: call   1f83640 <GameEffects::Memory::Allocator<GameEffects::SimpleRequirementDefinition>::~Allocator()@plt>
    0x23cbd5d: jmp    23cbd86
    0x23cbd5f: jmp    23cbd83
    0x23cbd61: mov    rbp,rax
    0x23cbd64: jmp    23cbd90
    0x23cbd66: jmp    23cbd77
    0x23cbd68: mov    rbp,rax
    0x23cbd6b: lea    rdi,[rsp+0x30]
    0x23cbd70: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cbd75: jmp    23cbd86
    0x23cbd77: mov    rbp,rax
    0x23cbd7a: test   rbx,rbx
    0x23cbd7d: jne    23cbd9f
    0x23cbd7f: jmp    23cbda7
    0x23cbd81: jmp    23cbd83
    0x23cbd83: mov    rbp,rax
    0x23cbd86: lea    rdi,[rsp+0x10]
    0x23cbd8b: call   1f6aa00 <std::__1::__vector_base<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, GameEffects::Memory::Allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >::~__vector_base()@plt>
    0x23cbd90: lea    rdi,[rsp+0x48]
    0x23cbd95: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cbd9a: test   rbx,rbx
    0x23cbd9d: je     23cbda7
    0x23cbd9f: mov    rdi,rbx
    0x23cbda2: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cbda7: test   r14,r14
    0x23cbdaa: jne    23cbd29
    0x23cbdb0: mov    rdi,rbp
    0x23cbdb3: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23cba70);
}

// XP2 pending 0x23cbdc0
::xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> DatabaseUtility::CreateModifierQuery(const char * szQuery) const {
    /* XP2 assembly
    0x23cbdc0: push   r14
    0x23cbdc2: push   rbx
    0x23cbdc3: push   rax
    0x23cbdc4: mov    r14,rdx
    0x23cbdc7: mov    rbx,rdi
    0x23cbdca: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x23cbdcf: mov    rdi,rax
    0x23cbdd2: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x23cbdd7: test   rax,rax
    0x23cbdda: je     23cbdef
    0x23cbddc: mov    rcx,QWORD PTR [rax]
    0x23cbddf: mov    edx,0xffffffff
    0x23cbde4: mov    rdi,rax
    0x23cbde7: mov    rsi,r14
    0x23cbdea: call   QWORD PTR [rcx+0x18]
    0x23cbded: jmp    23cbdf1
    0x23cbdef: xor    eax,eax
    0x23cbdf1: mov    QWORD PTR [rbx],rax
    0x23cbdf4: mov    rax,rbx
    0x23cbdf7: add    rsp,0x8
    0x23cbdfb: pop    rbx
    0x23cbdfc: pop    r14
    0x23cbdfe: ret
    */
    ::xp2::unimplemented(0x23cbdc0);
}

// XP2 pending 0x23cbe00
bool DatabaseUtility::GetModifierDefinitions(Database::IDatabaseQuery1 * pQuery, GameEffects::ModifierDefinitionReferenceList & list) const {
    /* XP2 assembly
    0x23cbe00: push   rbp
    0x23cbe01: push   r15
    0x23cbe03: push   r14
    0x23cbe05: push   r13
    0x23cbe07: push   r12
    0x23cbe09: push   rbx
    0x23cbe0a: sub    rsp,0x58
    0x23cbe0e: mov    r14,rdx
    0x23cbe11: mov    rbx,rsi
    0x23cbe14: mov    r15,rdi
    0x23cbe17: test   rbx,rbx
    0x23cbe1a: je     23cbf83
    0x23cbe20: xorps  xmm0,xmm0
    0x23cbe23: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23cbe28: mov    QWORD PTR [rsp+0x20],0x0
    0x23cbe31: lea    rax,[r14+0x10]
    0x23cbe35: mov    QWORD PTR [rsp+0x50],rax
    0x23cbe3a: lea    rbp,[rsp+0x30]
    0x23cbe3f: lea    r13,[rsp+0xf]
    0x23cbe44: lea    r12,[rsp+0x10]
    0x23cbe49: jmp    23cbe58
    0x23cbe4b: nop    DWORD PTR [rax+rax*1+0x0]
    0x23cbe50: mov    rdi,rbp
    0x23cbe53: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x23cbe58: mov    rax,QWORD PTR [rbx]
    0x23cbe5b: mov    rdi,rbx
    0x23cbe5e: call   QWORD PTR [rax+0x20]
    0x23cbe61: test   al,al
    0x23cbe63: je     23cbf79
    0x23cbe69: mov    rax,QWORD PTR [rbx]
    0x23cbe6c: xor    esi,esi
    0x23cbe6e: mov    rdi,rbx
    0x23cbe71: call   QWORD PTR [rax+0xe8]
    0x23cbe77: mov    rdi,rbp
    0x23cbe7a: mov    rsi,rax
    0x23cbe7d: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cbe82: test   BYTE PTR [rsp+0x10],0x1
    0x23cbe87: jne    23cbeb0
    0x23cbe89: mov    BYTE PTR [rsp+0xf],0x0
    0x23cbe8e: lea    rdi,[rsp+0x11]
    0x23cbe93: mov    rsi,r13
    0x23cbe96: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x23cbe9b: mov    BYTE PTR [rsp+0x10],0x0
    0x23cbea0: jmp    23cbecb
    0x23cbea2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23cbeb0: mov    rdi,QWORD PTR [rsp+0x20]
    0x23cbeb5: mov    BYTE PTR [rsp+0xf],0x0
    0x23cbeba: mov    rsi,r13
    0x23cbebd: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x23cbec2: mov    QWORD PTR [rsp+0x18],0x0
    0x23cbecb: xor    esi,esi
    0x23cbecd: mov    rdi,r12
    0x23cbed0: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x23cbed5: mov    rax,QWORD PTR [rsp+0x40]
    0x23cbeda: mov    QWORD PTR [rsp+0x20],rax
    0x23cbedf: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x23cbee4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23cbee9: xorps  xmm0,xmm0
    0x23cbeec: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x23cbef1: mov    QWORD PTR [rsp+0x40],0x0
    0x23cbefa: mov    rdi,rbp
    0x23cbefd: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cbf02: movzx  eax,BYTE PTR [rsp+0x10]
    0x23cbf07: test   al,0x1
    0x23cbf09: je     23cbf20
    0x23cbf0b: mov    rax,QWORD PTR [rsp+0x18]
    0x23cbf10: test   rax,rax
    0x23cbf13: je     23cbe58
    0x23cbf19: jmp    23cbf2e
    0x23cbf1b: nop    DWORD PTR [rax+rax*1+0x0]
    0x23cbf20: shr    al,1
    0x23cbf22: movzx  eax,al
    0x23cbf25: test   rax,rax
    0x23cbf28: je     23cbe58
    0x23cbf2e: mov    rsi,QWORD PTR [r15]
    0x23cbf31: mov    rdi,rbp
    0x23cbf34: mov    rdx,r12
    0x23cbf37: call   1f587a0 <GameEffects::ModifierSystem::GetModifierDefinition(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x23cbf3c: cmp    QWORD PTR [rsp+0x30],0x0
    0x23cbf42: je     23cbe50
    0x23cbf48: mov    rsi,QWORD PTR [r14+0x8]
    0x23cbf4c: cmp    rsi,QWORD PTR [r14+0x10]
    0x23cbf50: jae    23cbf69
    0x23cbf52: mov    rdi,QWORD PTR [rsp+0x50]
    0x23cbf57: mov    rdx,rbp
    0x23cbf5a: call   1f0fe50 <void GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> >::construct<std::__1::shared_ptr<GameEffects::IModifierDefinition>, std::__1::shared_ptr<GameEffects::IModifierDefinition> >(std::__1::shared_ptr<GameEffects::IModifierDefinition>*, std::__1::shared_ptr<GameEffects::IModifierDefinition>&&)@plt>
    0x23cbf5f: add    QWORD PTR [r14+0x8],0x10
    0x23cbf64: jmp    23cbe50
    0x23cbf69: mov    rdi,r14
    0x23cbf6c: mov    rsi,rbp
    0x23cbf6f: call   1e86050 <void std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::__emplace_back_slow_path<std::__1::shared_ptr<GameEffects::IModifierDefinition> >(std::__1::shared_ptr<GameEffects::IModifierDefinition>&&)@plt>
    0x23cbf74: jmp    23cbe50
    0x23cbf79: lea    rdi,[rsp+0x10]
    0x23cbf7e: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cbf83: xor    eax,eax
    0x23cbf85: add    rsp,0x58
    0x23cbf89: pop    rbx
    0x23cbf8a: pop    r12
    0x23cbf8c: pop    r13
    0x23cbf8e: pop    r14
    0x23cbf90: pop    r15
    0x23cbf92: pop    rbp
    0x23cbf93: ret
    0x23cbf94: mov    rbx,rax
    0x23cbf97: lea    rdi,[rsp+0x30]
    0x23cbf9c: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x23cbfa1: jmp    23cbfb2
    0x23cbfa3: jmp    23cbfaf
    0x23cbfa5: mov    rdi,rax
    0x23cbfa8: call   1fcd1f0 <__clang_call_terminate>
    0x23cbfad: jmp    23cbfaf
    0x23cbfaf: mov    rbx,rax
    0x23cbfb2: lea    rdi,[rsp+0x10]
    0x23cbfb7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cbfbc: mov    rdi,rbx
    0x23cbfbf: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23cbe00);
}

// XP2 pending 0x23cbfd0
GameEffects::ModifierDefinitionReferenceList DatabaseUtility::GetModifierDefinitions(Database::IDatabaseQuery1 * pQuery) const {
    /* XP2 assembly
    0x23cbfd0: push   rbp
    0x23cbfd1: push   r15
    0x23cbfd3: push   r14
    0x23cbfd5: push   r13
    0x23cbfd7: push   r12
    0x23cbfd9: push   rbx
    0x23cbfda: sub    rsp,0x48
    0x23cbfde: mov    rbx,rdx
    0x23cbfe1: mov    r15,rsi
    0x23cbfe4: mov    r14,rdi
    0x23cbfe7: lea    r12,[r14+0x10]
    0x23cbfeb: xorps  xmm0,xmm0
    0x23cbfee: movups XMMWORD PTR [r14],xmm0
    0x23cbff2: mov    QWORD PTR [r14+0x10],0x0
    0x23cbffa: mov    rdi,r12
    0x23cbffd: call   1e82850 <GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> >::Allocator()@plt>
    0x23cc002: test   rbx,rbx
    0x23cc005: je     23cc16a
    0x23cc00b: xorps  xmm0,xmm0
    0x23cc00e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23cc013: mov    QWORD PTR [rsp+0x20],0x0
    0x23cc01c: lea    rbp,[rsp+0x30]
    0x23cc021: lea    r13,[rsp+0x10]
    0x23cc026: jmp    23cc038
    0x23cc028: nop    DWORD PTR [rax+rax*1+0x0]
    0x23cc030: mov    rdi,rbp
    0x23cc033: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x23cc038: mov    rax,QWORD PTR [rbx]
    0x23cc03b: mov    rdi,rbx
    0x23cc03e: call   QWORD PTR [rax+0x20]
    0x23cc041: test   al,al
    0x23cc043: je     23cc157
    0x23cc049: mov    rax,QWORD PTR [rbx]
    0x23cc04c: xor    esi,esi
    0x23cc04e: mov    rdi,rbx
    0x23cc051: call   QWORD PTR [rax+0xe8]
    0x23cc057: mov    rdi,rbp
    0x23cc05a: mov    rsi,rax
    0x23cc05d: call   1e08e10 <GameEffects::StringOrEmpty(char const*)@plt>
    0x23cc062: test   BYTE PTR [rsp+0x10],0x1
    0x23cc067: jne    23cc090
    0x23cc069: mov    BYTE PTR [rsp+0xf],0x0
    0x23cc06e: lea    rdi,[rsp+0x11]
    0x23cc073: lea    rsi,[rsp+0xf]
    0x23cc078: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x23cc07d: mov    BYTE PTR [rsp+0x10],0x0
    0x23cc082: jmp    23cc0ad
    0x23cc084: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23cc090: mov    rdi,QWORD PTR [rsp+0x20]
    0x23cc095: mov    BYTE PTR [rsp+0xf],0x0
    0x23cc09a: lea    rsi,[rsp+0xf]
    0x23cc09f: call   1ea91c0 <std::__1::char_traits<char>::assign(char&, char const&)@plt>
    0x23cc0a4: mov    QWORD PTR [rsp+0x18],0x0
    0x23cc0ad: xor    esi,esi
    0x23cc0af: mov    rdi,r13
    0x23cc0b2: call   1f8f050 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::reserve(unsigned long)@plt>
    0x23cc0b7: mov    rax,QWORD PTR [rsp+0x40]
    0x23cc0bc: mov    QWORD PTR [rsp+0x20],rax
    0x23cc0c1: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x23cc0c6: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23cc0cb: xorps  xmm0,xmm0
    0x23cc0ce: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x23cc0d3: mov    QWORD PTR [rsp+0x40],0x0
    0x23cc0dc: mov    rdi,rbp
    0x23cc0df: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cc0e4: movzx  eax,BYTE PTR [rsp+0x10]
    0x23cc0e9: test   al,0x1
    0x23cc0eb: je     23cc100
    0x23cc0ed: mov    rax,QWORD PTR [rsp+0x18]
    0x23cc0f2: test   rax,rax
    0x23cc0f5: je     23cc038
    0x23cc0fb: jmp    23cc10e
    0x23cc0fd: nop    DWORD PTR [rax]
    0x23cc100: shr    al,1
    0x23cc102: movzx  eax,al
    0x23cc105: test   rax,rax
    0x23cc108: je     23cc038
    0x23cc10e: mov    rsi,QWORD PTR [r15]
    0x23cc111: mov    rdi,rbp
    0x23cc114: mov    rdx,r13
    0x23cc117: call   1f587a0 <GameEffects::ModifierSystem::GetModifierDefinition(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x23cc11c: cmp    QWORD PTR [rsp+0x30],0x0
    0x23cc122: je     23cc030
    0x23cc128: mov    rsi,QWORD PTR [r14+0x8]
    0x23cc12c: cmp    rsi,QWORD PTR [r14+0x10]
    0x23cc130: jae    23cc147
    0x23cc132: mov    rdi,r12
    0x23cc135: mov    rdx,rbp
    0x23cc138: call   1f0fe50 <void GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> >::construct<std::__1::shared_ptr<GameEffects::IModifierDefinition>, std::__1::shared_ptr<GameEffects::IModifierDefinition> >(std::__1::shared_ptr<GameEffects::IModifierDefinition>*, std::__1::shared_ptr<GameEffects::IModifierDefinition>&&)@plt>
    0x23cc13d: add    QWORD PTR [r14+0x8],0x10
    0x23cc142: jmp    23cc030
    0x23cc147: mov    rdi,r14
    0x23cc14a: mov    rsi,rbp
    0x23cc14d: call   1e86050 <void std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::__emplace_back_slow_path<std::__1::shared_ptr<GameEffects::IModifierDefinition> >(std::__1::shared_ptr<GameEffects::IModifierDefinition>&&)@plt>
    0x23cc152: jmp    23cc030
    0x23cc157: mov    rax,QWORD PTR [rbx]
    0x23cc15a: mov    rdi,rbx
    0x23cc15d: call   QWORD PTR [rax+0x38]
    0x23cc160: lea    rdi,[rsp+0x10]
    0x23cc165: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cc16a: mov    rax,r14
    0x23cc16d: add    rsp,0x48
    0x23cc171: pop    rbx
    0x23cc172: pop    r12
    0x23cc174: pop    r13
    0x23cc176: pop    r14
    0x23cc178: pop    r15
    0x23cc17a: pop    rbp
    0x23cc17b: ret
    0x23cc17c: jmp    23cc199
    0x23cc17e: mov    rbx,rax
    0x23cc181: lea    rdi,[rsp+0x30]
    0x23cc186: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x23cc18b: jmp    23cc19c
    0x23cc18d: jmp    23cc199
    0x23cc18f: mov    rdi,rax
    0x23cc192: call   1fcd1f0 <__clang_call_terminate>
    0x23cc197: jmp    23cc199
    0x23cc199: mov    rbx,rax
    0x23cc19c: lea    rdi,[rsp+0x10]
    0x23cc1a1: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23cc1a6: mov    rdi,r14
    0x23cc1a9: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x23cc1ae: mov    rdi,rbx
    0x23cc1b1: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23cbfd0);
}

// XP2 pending 0x23cc1c0
GameEffects::ModifierDefinitionReferenceList DatabaseUtility::GetModifierDefinitions(const char * modQueryString) const {
    /* XP2 assembly
    0x23cc1c0: push   r15
    0x23cc1c2: push   r14
    0x23cc1c4: push   rbx
    0x23cc1c5: sub    rsp,0x20
    0x23cc1c9: mov    rbx,rdx
    0x23cc1cc: mov    r14,rsi
    0x23cc1cf: mov    r15,rdi
    0x23cc1d2: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x23cc1d7: mov    rdi,rax
    0x23cc1da: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x23cc1df: mov    rcx,QWORD PTR [rax]
    0x23cc1e2: mov    edx,0xffffffff
    0x23cc1e7: mov    rdi,rax
    0x23cc1ea: mov    rsi,rbx
    0x23cc1ed: call   QWORD PTR [rcx+0x18]
    0x23cc1f0: mov    rbx,rax
    0x23cc1f3: test   rbx,rbx
    0x23cc1f6: je     23cc210
    0x23cc1f8: mov    rdi,r15
    0x23cc1fb: mov    rsi,r14
    0x23cc1fe: mov    rdx,rbx
    0x23cc201: call   1f36eb0 <GameEffects::DatabaseUtility::GetModifierDefinitions(Database::IDatabaseQuery1*) const@plt>
    0x23cc206: mov    rdi,rbx
    0x23cc209: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cc20e: jmp    23cc279
    0x23cc210: lea    rbx,[rsp+0x10]
    0x23cc215: xorps  xmm0,xmm0
    0x23cc218: movaps XMMWORD PTR [rsp],xmm0
    0x23cc21c: mov    QWORD PTR [rsp+0x10],0x0
    0x23cc225: mov    rdi,rbx
    0x23cc228: call   1e82850 <GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> >::Allocator()@plt>
    0x23cc22d: lea    rdi,[r15+0x10]
    0x23cc231: xorps  xmm0,xmm0
    0x23cc234: movups XMMWORD PTR [r15],xmm0
    0x23cc238: mov    QWORD PTR [r15+0x10],0x0
    0x23cc240: mov    rsi,rbx
    0x23cc243: call   1efc230 <GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> >::Allocator(GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > const&)@plt>
    0x23cc248: mov    rax,QWORD PTR [rsp]
    0x23cc24c: mov    QWORD PTR [r15],rax
    0x23cc24f: mov    rax,QWORD PTR [rsp+0x8]
    0x23cc254: mov    QWORD PTR [r15+0x8],rax
    0x23cc258: mov    rax,QWORD PTR [rsp+0x10]
    0x23cc25d: mov    QWORD PTR [r15+0x10],rax
    0x23cc261: xorps  xmm0,xmm0
    0x23cc264: movaps XMMWORD PTR [rsp],xmm0
    0x23cc268: mov    QWORD PTR [rsp+0x10],0x0
    0x23cc271: mov    rdi,rsp
    0x23cc274: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x23cc279: mov    rax,r15
    0x23cc27c: add    rsp,0x20
    0x23cc280: pop    rbx
    0x23cc281: pop    r14
    0x23cc283: pop    r15
    0x23cc285: ret
    0x23cc286: mov    r14,rax
    0x23cc289: mov    rdi,rbx
    0x23cc28c: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cc291: mov    rdi,r14
    0x23cc294: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23cc1c0);
}

// XP2 pending 0x23cc2a0
GameEffects::ModifierDefinitionReferenceList DatabaseUtility::GetModifierDefinitions(const char * modQueryString, const char * modQueryArg1) const {
    /* XP2 assembly
    0x23cc2a0: push   r15
    0x23cc2a2: push   r14
    0x23cc2a4: push   r12
    0x23cc2a6: push   rbx
    0x23cc2a7: sub    rsp,0x18
    0x23cc2ab: mov    r15,rcx
    0x23cc2ae: mov    rbx,rdx
    0x23cc2b1: mov    r14,rsi
    0x23cc2b4: mov    r12,rdi
    0x23cc2b7: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x23cc2bc: mov    rdi,rax
    0x23cc2bf: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x23cc2c4: mov    rcx,QWORD PTR [rax]
    0x23cc2c7: mov    edx,0xffffffff
    0x23cc2cc: mov    rdi,rax
    0x23cc2cf: mov    rsi,rbx
    0x23cc2d2: call   QWORD PTR [rcx+0x18]
    0x23cc2d5: mov    rbx,rax
    0x23cc2d8: test   rbx,rbx
    0x23cc2db: je     23cc30e
    0x23cc2dd: mov    rax,QWORD PTR [rbx]
    0x23cc2e0: mov    esi,0x1
    0x23cc2e5: mov    ecx,0xffffffff
    0x23cc2ea: mov    rdi,rbx
    0x23cc2ed: mov    rdx,r15
    0x23cc2f0: call   QWORD PTR [rax+0x90]
    0x23cc2f6: mov    rdi,r12
    0x23cc2f9: mov    rsi,r14
    0x23cc2fc: mov    rdx,rbx
    0x23cc2ff: call   1f36eb0 <GameEffects::DatabaseUtility::GetModifierDefinitions(Database::IDatabaseQuery1*) const@plt>
    0x23cc304: mov    rdi,rbx
    0x23cc307: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cc30c: jmp    23cc37d
    0x23cc30e: lea    rbx,[rsp+0x10]
    0x23cc313: xorps  xmm0,xmm0
    0x23cc316: movaps XMMWORD PTR [rsp],xmm0
    0x23cc31a: mov    QWORD PTR [rsp+0x10],0x0
    0x23cc323: mov    rdi,rbx
    0x23cc326: call   1e82850 <GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> >::Allocator()@plt>
    0x23cc32b: lea    rdi,[r12+0x10]
    0x23cc330: xorps  xmm0,xmm0
    0x23cc333: movups XMMWORD PTR [r12],xmm0
    0x23cc338: mov    QWORD PTR [r12+0x10],0x0
    0x23cc341: mov    rsi,rbx
    0x23cc344: call   1efc230 <GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> >::Allocator(GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > const&)@plt>
    0x23cc349: mov    rax,QWORD PTR [rsp]
    0x23cc34d: mov    QWORD PTR [r12],rax
    0x23cc351: mov    rax,QWORD PTR [rsp+0x8]
    0x23cc356: mov    QWORD PTR [r12+0x8],rax
    0x23cc35b: mov    rax,QWORD PTR [rsp+0x10]
    0x23cc360: mov    QWORD PTR [r12+0x10],rax
    0x23cc365: xorps  xmm0,xmm0
    0x23cc368: movaps XMMWORD PTR [rsp],xmm0
    0x23cc36c: mov    QWORD PTR [rsp+0x10],0x0
    0x23cc375: mov    rdi,rsp
    0x23cc378: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x23cc37d: mov    rax,r12
    0x23cc380: add    rsp,0x18
    0x23cc384: pop    rbx
    0x23cc385: pop    r12
    0x23cc387: pop    r14
    0x23cc389: pop    r15
    0x23cc38b: ret
    0x23cc38c: mov    r14,rax
    0x23cc38f: mov    rdi,rbx
    0x23cc392: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cc397: mov    rdi,r14
    0x23cc39a: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23cc2a0);
}

// XP2 pending 0x23cc3a0
GameEffects::ModifierDefinitionReferenceList DatabaseUtility::GetModifierDefinitions(const char * modQueryString, const char * modQueryArg1, const char * modQueryArg2) const {
    /* XP2 assembly
    0x23cc3a0: push   r15
    0x23cc3a2: push   r14
    0x23cc3a4: push   r13
    0x23cc3a6: push   r12
    0x23cc3a8: push   rbx
    0x23cc3a9: sub    rsp,0x20
    0x23cc3ad: mov    r15,r8
    0x23cc3b0: mov    r13,rcx
    0x23cc3b3: mov    rbx,rdx
    0x23cc3b6: mov    r14,rsi
    0x23cc3b9: mov    r12,rdi
    0x23cc3bc: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x23cc3c1: mov    rdi,rax
    0x23cc3c4: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x23cc3c9: mov    rcx,QWORD PTR [rax]
    0x23cc3cc: mov    edx,0xffffffff
    0x23cc3d1: mov    rdi,rax
    0x23cc3d4: mov    rsi,rbx
    0x23cc3d7: call   QWORD PTR [rcx+0x18]
    0x23cc3da: mov    rbx,rax
    0x23cc3dd: test   rbx,rbx
    0x23cc3e0: je     23cc42c
    0x23cc3e2: mov    rax,QWORD PTR [rbx]
    0x23cc3e5: mov    esi,0x1
    0x23cc3ea: mov    ecx,0xffffffff
    0x23cc3ef: mov    rdi,rbx
    0x23cc3f2: mov    rdx,r13
    0x23cc3f5: call   QWORD PTR [rax+0x90]
    0x23cc3fb: mov    rax,QWORD PTR [rbx]
    0x23cc3fe: mov    esi,0x2
    0x23cc403: mov    ecx,0xffffffff
    0x23cc408: mov    rdi,rbx
    0x23cc40b: mov    rdx,r15
    0x23cc40e: call   QWORD PTR [rax+0x90]
    0x23cc414: mov    rdi,r12
    0x23cc417: mov    rsi,r14
    0x23cc41a: mov    rdx,rbx
    0x23cc41d: call   1f36eb0 <GameEffects::DatabaseUtility::GetModifierDefinitions(Database::IDatabaseQuery1*) const@plt>
    0x23cc422: mov    rdi,rbx
    0x23cc425: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cc42a: jmp    23cc49b
    0x23cc42c: lea    rbx,[rsp+0x10]
    0x23cc431: xorps  xmm0,xmm0
    0x23cc434: movaps XMMWORD PTR [rsp],xmm0
    0x23cc438: mov    QWORD PTR [rsp+0x10],0x0
    0x23cc441: mov    rdi,rbx
    0x23cc444: call   1e82850 <GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> >::Allocator()@plt>
    0x23cc449: lea    rdi,[r12+0x10]
    0x23cc44e: xorps  xmm0,xmm0
    0x23cc451: movups XMMWORD PTR [r12],xmm0
    0x23cc456: mov    QWORD PTR [r12+0x10],0x0
    0x23cc45f: mov    rsi,rbx
    0x23cc462: call   1efc230 <GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> >::Allocator(GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > const&)@plt>
    0x23cc467: mov    rax,QWORD PTR [rsp]
    0x23cc46b: mov    QWORD PTR [r12],rax
    0x23cc46f: mov    rax,QWORD PTR [rsp+0x8]
    0x23cc474: mov    QWORD PTR [r12+0x8],rax
    0x23cc479: mov    rax,QWORD PTR [rsp+0x10]
    0x23cc47e: mov    QWORD PTR [r12+0x10],rax
    0x23cc483: xorps  xmm0,xmm0
    0x23cc486: movaps XMMWORD PTR [rsp],xmm0
    0x23cc48a: mov    QWORD PTR [rsp+0x10],0x0
    0x23cc493: mov    rdi,rsp
    0x23cc496: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x23cc49b: mov    rax,r12
    0x23cc49e: add    rsp,0x20
    0x23cc4a2: pop    rbx
    0x23cc4a3: pop    r12
    0x23cc4a5: pop    r13
    0x23cc4a7: pop    r14
    0x23cc4a9: pop    r15
    0x23cc4ab: ret
    0x23cc4ac: mov    r14,rax
    0x23cc4af: mov    rdi,rbx
    0x23cc4b2: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x23cc4b7: mov    rdi,r14
    0x23cc4ba: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x23cc3a0);
}

// XP2 pending 0x23cc4c0
const char * DatabaseUtility::GetAllianceModifiersSingleLevelSql() {
    /* XP2 assembly
    0x23cc4c0: lea    rax,[rip+0xad4908]        # 2ea0dcf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb69f>
    0x23cc4c7: ret
    */
    ::xp2::unimplemented(0x23cc4c0);
}

// XP2 pending 0x23cc4d0
const char * DatabaseUtility::GetAllianceModifiersSql() {
    /* XP2 assembly
    0x23cc4d0: lea    rax,[rip+0xad4964]        # 2ea0e3b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb70b>
    0x23cc4d7: ret
    */
    ::xp2::unimplemented(0x23cc4d0);
}

// XP2 pending 0x23cc4e0
const char * DatabaseUtility::GetBuildingModifiersSql() {
    /* XP2 assembly
    0x23cc4e0: lea    rax,[rip+0xad49c1]        # 2ea0ea8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb778>
    0x23cc4e7: ret
    */
    ::xp2::unimplemented(0x23cc4e0);
}

// XP2 pending 0x23cc4f0
const char * DatabaseUtility::GetCivicModifiersSql() {
    /* XP2 assembly
    0x23cc4f0: lea    rax,[rip+0xad4a06]        # 2ea0efd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb7cd>
    0x23cc4f7: ret
    */
    ::xp2::unimplemented(0x23cc4f0);
}

// XP2 pending 0x23cc500
const char * DatabaseUtility::GetDistrictModifiersSql() {
    /* XP2 assembly
    0x23cc500: lea    rax,[rip+0xad4a45]        # 2ea0f4c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb81c>
    0x23cc507: ret
    */
    ::xp2::unimplemented(0x23cc500);
}

// XP2 pending 0x23cc510
const char * DatabaseUtility::GetGameModifiersSql() {
    /* XP2 assembly
    0x23cc510: lea    rax,[rip+0xad4a8a]        # 2ea0fa1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb871>
    0x23cc517: ret
    */
    ::xp2::unimplemented(0x23cc510);
}

// XP2 pending 0x23cc520
const char * DatabaseUtility::GetImprovementModifiersSql() {
    /* XP2 assembly
    0x23cc520: lea    rax,[rip+0xad4ab4]        # 2ea0fdb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb8ab>
    0x23cc527: ret
    */
    ::xp2::unimplemented(0x23cc520);
}

// XP2 pending 0x23cc530
const char * DatabaseUtility::GetPlayerTraitModifiersSql() {
    /* XP2 assembly
    0x23cc530: lea    rax,[rip+0xad4aff]        # 2ea1036 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb906>
    0x23cc537: ret
    */
    ::xp2::unimplemented(0x23cc530);
}

// XP2 pending 0x23cc540
const char * DatabaseUtility::GetProjectModifiersSql() {
    /* XP2 assembly
    0x23cc540: lea    rax,[rip+0xad4ce3]        # 2ea122a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbafa>
    0x23cc547: ret
    */
    ::xp2::unimplemented(0x23cc540);
}

// XP2 pending 0x23cc550
const char * DatabaseUtility::GetAgendaTraitModifiersSql() {
    /* XP2 assembly
    0x23cc550: lea    rax,[rip+0xad4d30]        # 2ea1287 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbb57>
    0x23cc557: ret
    */
    ::xp2::unimplemented(0x23cc550);
}

// XP2 pending 0x23cc560
const char * DatabaseUtility::GetPolicyModifiersSql() {
    /* XP2 assembly
    0x23cc560: lea    rax,[rip+0xad4de6]        # 2ea134d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbc1d>
    0x23cc567: ret
    */
    ::xp2::unimplemented(0x23cc560);
}

// XP2 pending 0x23cc570
const char * DatabaseUtility::GetGovernmentModifiersSql() {
    /* XP2 assembly
    0x23cc570: lea    rax,[rip+0xad4e27]        # 2ea139e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbc6e>
    0x23cc577: ret
    */
    ::xp2::unimplemented(0x23cc570);
}

// XP2 pending 0x23cc580
const char * DatabaseUtility::GetBeliefModifiersSql() {
    /* XP2 assembly
    0x23cc580: lea    rax,[rip+0xad4e70]        # 2ea13f7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbcc7>
    0x23cc587: ret
    */
    ::xp2::unimplemented(0x23cc580);
}

// XP2 pending 0x23cc590
const char * DatabaseUtility::GetTechModifiersSql() {
    /* XP2 assembly
    0x23cc590: lea    rax,[rip+0xad4eb1]        # 2ea1448 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbd18>
    0x23cc597: ret
    */
    ::xp2::unimplemented(0x23cc590);
}

// XP2 pending 0x23cc5a0
const char * DatabaseUtility::GetUnitAbilityModifiersSql() {
    /* XP2 assembly
    0x23cc5a0: lea    rax,[rip+0xad4efa]        # 2ea14a1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbd71>
    0x23cc5a7: ret
    */
    ::xp2::unimplemented(0x23cc5a0);
}

// XP2 pending 0x23cc5b0
const char * DatabaseUtility::GetUnitAbilityModifiersForUnitSql() {
    /* XP2 assembly
    0x23cc5b0: lea    rax,[rip+0xad4f45]        # 2ea14fc <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbdcc>
    0x23cc5b7: ret
    */
    ::xp2::unimplemented(0x23cc5b0);
}

// XP2 pending 0x23cc5c0
const char * DatabaseUtility::GetUnitPromotionModifiersSql() {
    /* XP2 assembly
    0x23cc5c0: lea    rax,[rip+0xad5080]        # 2ea1647 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbf17>
    0x23cc5c7: ret
    */
    ::xp2::unimplemented(0x23cc5c0);
}

// XP2 pending 0x23cc5d0
const char * DatabaseUtility::GetGoodyHutSql() {
    /* XP2 assembly
    0x23cc5d0: lea    rax,[rip+0xad50cf]        # 2ea16a6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbf76>
    0x23cc5d7: ret
    */
    ::xp2::unimplemented(0x23cc5d0);
}

// XP2 pending 0x23cc5e0
const char * DatabaseUtility::GetGreatPersonIndividualBirthModifiersSql() {
    /* XP2 assembly
    0x23cc5e0: lea    rax,[rip+0xad5116]        # 2ea16fd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbfcd>
    0x23cc5e7: ret
    */
    ::xp2::unimplemented(0x23cc5e0);
}

// XP2 pending 0x23cc5f0
const char * DatabaseUtility::GetGreatPersonIndividualActionModifiersSql() {
    /* XP2 assembly
    0x23cc5f0: lea    rax,[rip+0xad517a]        # 2ea1771 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc041>
    0x23cc5f7: ret
    */
    ::xp2::unimplemented(0x23cc5f0);
}

// XP2 pending 0x23cc600
const char * DatabaseUtility::GetGreatPersonIndividualActionModifiersWithTargetSql() {
    /* XP2 assembly
    0x23cc600: lea    rax,[rip+0xad51df]        # 2ea17e6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc0b6>
    0x23cc607: ret
    */
    ::xp2::unimplemented(0x23cc600);
}

// XP2 pending 0x23cc610
const char * DatabaseUtility::GetProjectCompletionModifiersSql() {
    /* XP2 assembly
    0x23cc610: lea    rax,[rip+0xad4c13]        # 2ea122a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xbafa>
    0x23cc617: ret
    */
    ::xp2::unimplemented(0x23cc610);
}

// XP2 pending 0x23cc620
const char * DatabaseUtility::GetGovernorModifiersSql() {
    /* XP2 assembly
    0x23cc620: lea    rax,[rip+0xad5267]        # 2ea188e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc15e>
    0x23cc627: ret
    */
    ::xp2::unimplemented(0x23cc620);
}

// XP2 pending 0x23cc630
const char * DatabaseUtility::GetGovernorPromotionsModifiersSql() {
    /* XP2 assembly
    0x23cc630: lea    rax,[rip+0xad5371]        # 2ea19a8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc278>
    0x23cc637: ret
    */
    ::xp2::unimplemented(0x23cc630);
}

// XP2 pending 0x23cc640
const char * DatabaseUtility::GetCommemorationModifiersSql() {
    /* XP2 assembly
    0x23cc640: lea    rax,[rip+0xad53c8]        # 2ea1a0f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc2df>
    0x23cc647: ret
    */
    ::xp2::unimplemented(0x23cc640);
}

// XP2 pending 0x23cc650
const char * DatabaseUtility::GetComplimentModifiersSql() {
    /* XP2 assembly
    0x23cc650: lea    rax,[rip+0xad5417]        # 2ea1a6e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc33e>
    0x23cc657: ret
    */
    ::xp2::unimplemented(0x23cc650);
}

// XP2 pending 0x23cc660
const char * DatabaseUtility::GetCongressResolutionModifiersSql() {
    /* XP2 assembly
    0x23cc660: lea    rax,[rip+0xad5463]        # 2ea1aca <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc39a>
    0x23cc667: ret
    */
    ::xp2::unimplemented(0x23cc660);
}

// XP2 pending 0x23cc670
const char * DatabaseUtility::GetGreatWorkModifiersSql() {
    /* XP2 assembly
    0x23cc670: lea    rax,[rip+0xad54be]        # 2ea1b35 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc405>
    0x23cc677: ret
    */
    ::xp2::unimplemented(0x23cc670);
}

} // namespace c6::modifiers

namespace c6::modifiers {

// XP2 pending 0x23284e0
void Instance::Destruct() {
    /* XP2 assembly
    0x23284e0: push   r15
    0x23284e2: push   r14
    0x23284e4: push   r12
    0x23284e6: push   rbx
    0x23284e7: push   rax
    0x23284e8: mov    r12,rdi
    0x23284eb: mov    rdi,QWORD PTR [r12]
    0x23284ef: call   1e0a430 <GameEffects::ModifierSystem::DisableAllModifiers()@plt>
    0x23284f4: mov    rdi,QWORD PTR [r12+0xa0]
    0x23284fc: call   1e3f050 <GameEffects::CombatProposals::ForgetAllCombat()@plt>
    0x2328501: mov    rdi,QWORD PTR [r12+0xa8]
    0x2328509: call   1e95570 <GameEffects::PlotYields::RemoveAllPlotYields()@plt>
    0x232850e: mov    rdi,QWORD PTR [r12]
    0x2328512: call   1e8fd60 <GameEffects::ModifierSystem::ClearAllModifiers()@plt>
    0x2328517: mov    rdi,QWORD PTR [r12]
    0x232851b: call   1eb0b30 <GameEffects::ModifierSystem::ClearAllModifierDefinitions()@plt>
    0x2328520: mov    rdi,QWORD PTR [r12+0x8]
    0x2328525: call   1f629d0 <GameEffects::RequirementSystem::ClearAllRequirementSetDefinitions()@plt>
    0x232852a: mov    rdi,QWORD PTR [r12+0x8]
    0x232852f: call   1f8b790 <GameEffects::RequirementSystem::ClearAllRequirementDefinitions()@plt>
    0x2328534: lea    rdi,[rip+0x18d8f9d]        # 3c014d8 <s_ObjectPool>
    0x232853b: call   1e6e350 <GameEffects::ObjectPool::ClearObjects()@plt>
    0x2328540: mov    r14,QWORD PTR [r12+0xa8]
    0x2328548: mov    QWORD PTR [r12+0xa8],0x0
    0x2328554: test   r14,r14
    0x2328557: je     2328569
    0x2328559: mov    rdi,r14
    0x232855c: call   1e34ce0 <GameEffects::PlotYields::~PlotYields()@plt>
    0x2328561: mov    rdi,r14
    0x2328564: call   1e79f60 <operator delete(void*)@plt>
    0x2328569: mov    r14,QWORD PTR [r12+0xa0]
    0x2328571: mov    QWORD PTR [r12+0xa0],0x0
    0x232857d: test   r14,r14
    0x2328580: je     2328592
    0x2328582: mov    rdi,r14
    0x2328585: call   1f94850 <GameEffects::CombatProposals::~CombatProposals()@plt>
    0x232858a: mov    rdi,r14
    0x232858d: call   1e79f60 <operator delete(void*)@plt>
    0x2328592: lea    rdi,[r12+0x20]
    0x2328597: call   1f166c0 <GameEffects::GameEventHandler::~GameEventHandler()@plt>
    0x232859c: mov    r14,QWORD PTR [r12+0x8]
    0x23285a1: mov    QWORD PTR [r12+0x8],0x0
    0x23285aa: test   r14,r14
    0x23285ad: je     23285bf
    0x23285af: mov    rdi,r14
    0x23285b2: call   1e83c20 <GameEffects::RequirementSystem::~RequirementSystem()@plt>
    0x23285b7: mov    rdi,r14
    0x23285ba: call   1e79f60 <operator delete(void*)@plt>
    0x23285bf: mov    rbx,QWORD PTR [r12]
    0x23285c3: mov    QWORD PTR [r12],0x0
    0x23285cb: test   rbx,rbx
    0x23285ce: je     23285eb
    0x23285d0: mov    rdi,rbx
    0x23285d3: call   1e621a0 <GameEffects::ModifierSystem::~ModifierSystem()@plt>
    0x23285d8: mov    rdi,rbx
    0x23285db: add    rsp,0x8
    0x23285df: pop    rbx
    0x23285e0: pop    r12
    0x23285e2: pop    r14
    0x23285e4: pop    r15
    0x23285e6: jmp    1e79f60 <operator delete(void*)@plt>
    0x23285eb: add    rsp,0x8
    0x23285ef: pop    rbx
    0x23285f0: pop    r12
    0x23285f2: pop    r14
    0x23285f4: pop    r15
    0x23285f6: ret
    0x23285f7: mov    r14,rax
    0x23285fa: mov    r15,QWORD PTR [r12+0xa8]
    0x2328602: mov    QWORD PTR [r12+0xa8],0x0
    0x232860e: test   r15,r15
    0x2328611: je     2328623
    0x2328613: mov    rdi,r15
    0x2328616: call   1e34ce0 <GameEffects::PlotYields::~PlotYields()@plt>
    0x232861b: mov    rdi,r15
    0x232861e: call   1e79f60 <operator delete(void*)@plt>
    0x2328623: mov    r15,QWORD PTR [r12+0xa0]
    0x232862b: mov    QWORD PTR [r12+0xa0],0x0
    0x2328637: test   r15,r15
    0x232863a: je     232864c
    0x232863c: mov    rdi,r15
    0x232863f: call   1f94850 <GameEffects::CombatProposals::~CombatProposals()@plt>
    0x2328644: mov    rdi,r15
    0x2328647: call   1e79f60 <operator delete(void*)@plt>
    0x232864c: lea    rdi,[r12+0x20]
    0x2328651: call   1f166c0 <GameEffects::GameEventHandler::~GameEventHandler()@plt>
    0x2328656: mov    r15,QWORD PTR [r12+0x8]
    0x232865b: mov    QWORD PTR [r12+0x8],0x0
    0x2328664: test   r15,r15
    0x2328667: je     2328679
    0x2328669: mov    rdi,r15
    0x232866c: call   1e83c20 <GameEffects::RequirementSystem::~RequirementSystem()@plt>
    0x2328671: mov    rdi,r15
    0x2328674: call   1e79f60 <operator delete(void*)@plt>
    0x2328679: mov    r15,QWORD PTR [r12]
    0x232867d: mov    QWORD PTR [r12],0x0
    0x2328685: test   r15,r15
    0x2328688: je     232869a
    0x232868a: mov    rdi,r15
    0x232868d: call   1e621a0 <GameEffects::ModifierSystem::~ModifierSystem()@plt>
    0x2328692: mov    rdi,r15
    0x2328695: call   1e79f60 <operator delete(void*)@plt>
    0x232869a: mov    rdi,r14
    0x232869d: call   1fcd1f0 <__clang_call_terminate>
    */
    ::xp2::unimplemented(0x23284e0);
}

// XP2 pending 0x2329200
GameCore::Game::Signals & Instance::GetSignals() {
    /* XP2 assembly
    0x2329200: push   rax
    0x2329201: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2329206: mov    rdi,rax
    0x2329209: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x232920e: pop    rcx
    0x232920f: ret
    */
    ::xp2::unimplemented(0x2329200);
}

// XP2 pending 0x2329210
const GameCore::Game::Signals & Instance::GetSignals() const {
    /* XP2 assembly
    0x2329210: push   rax
    0x2329211: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2329216: mov    rdi,rax
    0x2329219: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x232921e: pop    rcx
    0x232921f: ret
    */
    ::xp2::unimplemented(0x2329210);
}

} // namespace c6::modifiers

namespace c6::modifiers {

// XP2 pending 0x232eac0
bool MetaDataProvider::GetValue(GameEffects::ModifierReference & modifier, const ::xp2::Type<"std::__1::string"> & fieldName, GameCore::FixedPoint & value) {
    /* XP2 assembly
    0x232eac0: push   rbx
    0x232eac1: sub    rsp,0x10
    0x232eac5: mov    rdi,QWORD PTR [rsi]
    0x232eac8: mov    rax,QWORD PTR [rdi]
    0x232eacb: mov    rbx,QWORD PTR [rax+0x98]
    0x232ead2: xorps  xmm0,xmm0
    0x232ead5: movaps XMMWORD PTR [rsp],xmm0
    0x232ead9: mov    rax,rsp
    0x232eadc: mov    rsi,rdx
    0x232eadf: mov    rdx,rax
    0x232eae2: call   rbx
    0x232eae4: mov    ebx,eax
    0x232eae6: mov    rdi,rsp
    0x232eae9: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x232eaee: mov    eax,ebx
    0x232eaf0: add    rsp,0x10
    0x232eaf4: pop    rbx
    0x232eaf5: ret
    0x232eaf6: mov    rbx,rax
    0x232eaf9: mov    rdi,rsp
    0x232eafc: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x232eb01: mov    rdi,rbx
    0x232eb04: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x232eac0);
}

// XP2 pending 0x232eb10
bool MetaDataProvider::GetValue(GameEffects::ModifierReference & modifier, const ::xp2::Type<"std::__1::string"> & fieldName, ::xp2::Type<"std::__1::string"> & value) {
    /* XP2 assembly
    0x232eb10: push   rbx
    0x232eb11: sub    rsp,0x10
    0x232eb15: mov    rdi,QWORD PTR [rsi]
    0x232eb18: mov    rax,QWORD PTR [rdi]
    0x232eb1b: mov    rbx,QWORD PTR [rax+0xa0]
    0x232eb22: xorps  xmm0,xmm0
    0x232eb25: movaps XMMWORD PTR [rsp],xmm0
    0x232eb29: mov    rax,rsp
    0x232eb2c: mov    rsi,rdx
    0x232eb2f: mov    rdx,rax
    0x232eb32: call   rbx
    0x232eb34: mov    ebx,eax
    0x232eb36: mov    rdi,rsp
    0x232eb39: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x232eb3e: mov    eax,ebx
    0x232eb40: add    rsp,0x10
    0x232eb44: pop    rbx
    0x232eb45: ret
    0x232eb46: mov    rbx,rax
    0x232eb49: mov    rdi,rsp
    0x232eb4c: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x232eb51: mov    rdi,rbx
    0x232eb54: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x232eb10);
}

// XP2 pending 0x232eb60
bool MetaDataProvider::GetValue(GameEffects::ModifierReference & modifier, const ::xp2::Type<"std::__1::string"> & fieldName, const GameEffects::ModifierObjectReference & subject, GameCore::FixedPoint & value) {
    /* XP2 assembly
    0x232eb60: push   rbx
    0x232eb61: sub    rsp,0x10
    0x232eb65: mov    rdi,QWORD PTR [rsi]
    0x232eb68: mov    rax,QWORD PTR [rdi]
    0x232eb6b: mov    rbx,QWORD PTR [rax+0x98]
    0x232eb72: mov    rax,QWORD PTR [rcx]
    0x232eb75: mov    QWORD PTR [rsp],rax
    0x232eb79: mov    rax,QWORD PTR [rcx+0x8]
    0x232eb7d: mov    QWORD PTR [rsp+0x8],rax
    0x232eb82: test   rax,rax
    0x232eb85: je     232eb90
    0x232eb87: lock add QWORD PTR [rax+0x8],0x1
    0x232eb90: mov    rax,rsp
    0x232eb93: mov    rsi,rdx
    0x232eb96: mov    rdx,rax
    0x232eb99: mov    rcx,r8
    0x232eb9c: call   rbx
    0x232eb9e: mov    ebx,eax
    0x232eba0: mov    rdi,rsp
    0x232eba3: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x232eba8: mov    eax,ebx
    0x232ebaa: add    rsp,0x10
    0x232ebae: pop    rbx
    0x232ebaf: ret
    0x232ebb0: mov    rbx,rax
    0x232ebb3: mov    rdi,rsp
    0x232ebb6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x232ebbb: mov    rdi,rbx
    0x232ebbe: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x232eb60);
}

// XP2 pending 0x232ebd0
bool MetaDataProvider::GetValue(GameEffects::ModifierReference & modifier, const ::xp2::Type<"std::__1::string"> & fieldName, const GameEffects::ModifierObjectReference & subject, ::xp2::Type<"std::__1::string"> & value) {
    /* XP2 assembly
    0x232ebd0: push   rbx
    0x232ebd1: sub    rsp,0x10
    0x232ebd5: mov    rdi,QWORD PTR [rsi]
    0x232ebd8: mov    rax,QWORD PTR [rdi]
    0x232ebdb: mov    rbx,QWORD PTR [rax+0xa0]
    0x232ebe2: mov    rax,QWORD PTR [rcx]
    0x232ebe5: mov    QWORD PTR [rsp],rax
    0x232ebe9: mov    rax,QWORD PTR [rcx+0x8]
    0x232ebed: mov    QWORD PTR [rsp+0x8],rax
    0x232ebf2: test   rax,rax
    0x232ebf5: je     232ec00
    0x232ebf7: lock add QWORD PTR [rax+0x8],0x1
    0x232ec00: mov    rax,rsp
    0x232ec03: mov    rsi,rdx
    0x232ec06: mov    rdx,rax
    0x232ec09: mov    rcx,r8
    0x232ec0c: call   rbx
    0x232ec0e: mov    ebx,eax
    0x232ec10: mov    rdi,rsp
    0x232ec13: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x232ec18: mov    eax,ebx
    0x232ec1a: add    rsp,0x10
    0x232ec1e: pop    rbx
    0x232ec1f: ret
    0x232ec20: mov    rbx,rax
    0x232ec23: mov    rdi,rsp
    0x232ec26: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x232ec2b: mov    rdi,rbx
    0x232ec2e: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x232ebd0);
}

} // namespace c6::modifiers

namespace c6::modifiers {

// XP2 pending 0x233b950
GameEffects::LocalizedString TextProvider::GetDescription(GameEffects::ModifierReference modifier) const {
    /* XP2 assembly
    0x233b950: push   r15
    0x233b952: push   r14
    0x233b954: push   r12
    0x233b956: push   rbx
    0x233b957: sub    rsp,0x68
    0x233b95b: mov    r12,rdx
    0x233b95e: mov    r14,rsi
    0x233b961: mov    r15,rdi
    0x233b964: mov    rdi,QWORD PTR [r12]
    0x233b968: mov    rax,QWORD PTR [rdi]
    0x233b96b: call   QWORD PTR [rax+0x20]
    0x233b96e: mov    rdi,QWORD PTR [rax]
    0x233b971: mov    rax,QWORD PTR [rdi]
    0x233b974: call   QWORD PTR [rax+0x10]
    0x233b977: lea    rdi,[rsp+0x38]
    0x233b97c: mov    rsi,rax
    0x233b97f: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233b984: xorps  xmm0,xmm0
    0x233b987: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x233b98c: mov    QWORD PTR [rsp+0x30],0x0
    0x233b995: lea    rbx,[rip+0xbd3128]        # 2f0eac4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1d4>
    0x233b99c: mov    rdi,rbx
    0x233b99f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x233b9a4: lea    rdi,[rsp+0x20]
    0x233b9a9: mov    rsi,rbx
    0x233b9ac: mov    rdx,rax
    0x233b9af: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x233b9b4: lea    rdi,[rsp+0x50]
    0x233b9b9: lea    rdx,[rsp+0x38]
    0x233b9be: lea    rcx,[rsp+0x20]
    0x233b9c3: call   1f29960 <GameEffects::TextProvider::GetTextKeyByContext(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233b9c8: lea    rdi,[rsp+0x20]
    0x233b9cd: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233b9d2: lea    rdi,[rsp+0x38]
    0x233b9d7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233b9dc: mov    rax,QWORD PTR [r12]
    0x233b9e0: mov    QWORD PTR [rsp],rax
    0x233b9e4: mov    rax,QWORD PTR [r12+0x8]
    0x233b9e9: mov    QWORD PTR [rsp+0x8],rax
    0x233b9ee: test   rax,rax
    0x233b9f1: je     233b9fc
    0x233b9f3: lock add QWORD PTR [rax+0x8],0x1
    0x233b9fc: xorps  xmm0,xmm0
    0x233b9ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x233ba04: mov    rdx,rsp
    0x233ba07: lea    rcx,[rsp+0x50]
    0x233ba0c: lea    r8,[rsp+0x10]
    0x233ba11: mov    rdi,r15
    0x233ba14: mov    rsi,r14
    0x233ba17: call   1fb28b0 <GameEffects::TextProvider::GetText(std::__1::shared_ptr<GameEffects::IModifier>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x233ba1c: lea    rdi,[rsp+0x10]
    0x233ba21: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233ba26: mov    rdi,rsp
    0x233ba29: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x233ba2e: lea    rdi,[rsp+0x50]
    0x233ba33: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233ba38: mov    rax,r15
    0x233ba3b: add    rsp,0x68
    0x233ba3f: pop    rbx
    0x233ba40: pop    r12
    0x233ba42: pop    r14
    0x233ba44: pop    r15
    0x233ba46: ret
    0x233ba47: mov    rbx,rax
    0x233ba4a: lea    rdi,[rsp+0x10]
    0x233ba4f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233ba54: mov    rdi,rsp
    0x233ba57: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x233ba5c: lea    rdi,[rsp+0x50]
    0x233ba61: jmp    233ba7a
    0x233ba63: mov    rbx,rax
    0x233ba66: lea    rdi,[rsp+0x20]
    0x233ba6b: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233ba70: jmp    233ba75
    0x233ba72: mov    rbx,rax
    0x233ba75: lea    rdi,[rsp+0x38]
    0x233ba7a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233ba7f: mov    rdi,rbx
    0x233ba82: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233b950);
}

// XP2 pending 0x233ba90
::xp2::Type<"std::__1::string"> TextProvider::GetTextKeyByContext(GameEffects::ModifierId modifierId, const ::xp2::Type<"std::__1::string"> & context) const {
    /* XP2 assembly
    0x233ba90: push   r15
    0x233ba92: push   r14
    0x233ba94: push   r12
    0x233ba96: push   rbx
    0x233ba97: push   rax
    0x233ba98: mov    r15,rcx
    0x233ba9b: mov    r12,rdx
    0x233ba9e: mov    r14,rdi
    0x233baa1: xorps  xmm0,xmm0
    0x233baa4: movups XMMWORD PTR [r14],xmm0
    0x233baa8: mov    QWORD PTR [r14+0x10],0x0
    0x233bab0: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x233bab5: mov    rdi,rax
    0x233bab8: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x233babd: test   rax,rax
    0x233bac0: je     233bb78
    0x233bac6: mov    rcx,QWORD PTR [rax]
    0x233bac9: lea    rsi,[rip+0xb5ab58]        # 2e96628 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xef8>
    0x233bad0: mov    edx,0xffffffff
    0x233bad5: mov    rdi,rax
    0x233bad8: call   QWORD PTR [rcx+0x18]
    0x233badb: mov    rbx,rax
    0x233bade: test   rbx,rbx
    0x233bae1: je     233bb78
    0x233bae7: mov    rax,QWORD PTR [rbx]
    0x233baea: mov    rax,QWORD PTR [rax+0x90]
    0x233baf1: test   BYTE PTR [r12],0x1
    0x233baf6: jne    233bafe
    0x233baf8: add    r12,0x1
    0x233bafc: jmp    233bb03
    0x233bafe: mov    r12,QWORD PTR [r12+0x10]
    0x233bb03: mov    esi,0x1
    0x233bb08: mov    ecx,0xffffffff
    0x233bb0d: mov    rdi,rbx
    0x233bb10: mov    rdx,r12
    0x233bb13: call   rax
    0x233bb15: mov    rax,QWORD PTR [rbx]
    0x233bb18: mov    rax,QWORD PTR [rax+0x90]
    0x233bb1f: test   BYTE PTR [r15],0x1
    0x233bb23: je     233bb2b
    0x233bb25: mov    r15,QWORD PTR [r15+0x10]
    0x233bb29: jmp    233bb2f
    0x233bb2b: add    r15,0x1
    0x233bb2f: mov    esi,0x2
    0x233bb34: mov    ecx,0xffffffff
    0x233bb39: mov    rdi,rbx
    0x233bb3c: mov    rdx,r15
    0x233bb3f: call   rax
    0x233bb41: mov    rax,QWORD PTR [rbx]
    0x233bb44: mov    rdi,rbx
    0x233bb47: call   QWORD PTR [rax+0x20]
    0x233bb4a: test   al,al
    0x233bb4c: je     233bb67
    0x233bb4e: mov    rax,QWORD PTR [rbx]
    0x233bb51: xor    esi,esi
    0x233bb53: mov    rdi,rbx
    0x233bb56: call   QWORD PTR [rax+0xe8]
    0x233bb5c: mov    rdi,r14
    0x233bb5f: mov    rsi,rax
    0x233bb62: call   1e85e70 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::assign(char const*)@plt>
    0x233bb67: mov    rax,QWORD PTR [rbx]
    0x233bb6a: mov    rdi,rbx
    0x233bb6d: call   QWORD PTR [rax+0x38]
    0x233bb70: mov    rdi,rbx
    0x233bb73: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x233bb78: mov    rax,r14
    0x233bb7b: add    rsp,0x8
    0x233bb7f: pop    rbx
    0x233bb80: pop    r12
    0x233bb82: pop    r14
    0x233bb84: pop    r15
    0x233bb86: ret
    0x233bb87: jmp    233bb89
    0x233bb89: mov    r15,rax
    0x233bb8c: jmp    233bb99
    0x233bb8e: mov    r15,rax
    0x233bb91: mov    rdi,rbx
    0x233bb94: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x233bb99: mov    rdi,r14
    0x233bb9c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233bba1: mov    rdi,r15
    0x233bba4: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233ba90);
}

// XP2 pending 0x233bbb0
GameEffects::LocalizedString TextProvider::GetText(GameEffects::ModifierReference modifier, const ::xp2::Type<"std::__1::string"> & key, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x233bbb0: push   r15
    0x233bbb2: push   r14
    0x233bbb4: push   r12
    0x233bbb6: push   rbx
    0x233bbb7: sub    rsp,0x18
    0x233bbbb: mov    r14,r8
    0x233bbbe: mov    rbx,rdx
    0x233bbc1: mov    r15,rdi
    0x233bbc4: test   BYTE PTR [rcx],0x1
    0x233bbc7: lea    rsi,[rcx+0x1]
    0x233bbcb: cmovne rsi,QWORD PTR [rcx+0x10]
    0x233bbd0: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x233bbd5: mov    rdi,QWORD PTR [rbx]
    0x233bbd8: mov    rax,QWORD PTR [rdi]
    0x233bbdb: call   QWORD PTR [rax+0x20]
    0x233bbde: mov    r12,rax
    0x233bbe1: mov    rdi,QWORD PTR [rbx]
    0x233bbe4: mov    rax,QWORD PTR [rdi]
    0x233bbe7: call   QWORD PTR [rax+0x28]
    0x233bbea: mov    rsi,r12
    0x233bbed: mov    rdx,r15
    0x233bbf0: mov    rcx,rax
    0x233bbf3: call   1e9a210 <GameEffects::TextProvider::PushKnownArguments(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, Localization::String&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    0x233bbf8: mov    rdi,QWORD PTR [rbx]
    0x233bbfb: mov    rax,QWORD PTR [rdi]
    0x233bbfe: mov    rax,QWORD PTR [rax+0x90]
    0x233bc05: mov    rcx,QWORD PTR [r14]
    0x233bc08: mov    QWORD PTR [rsp+0x8],rcx
    0x233bc0d: mov    rcx,QWORD PTR [r14+0x8]
    0x233bc11: mov    QWORD PTR [rsp+0x10],rcx
    0x233bc16: test   rcx,rcx
    0x233bc19: je     233bc24
    0x233bc1b: lock add QWORD PTR [rcx+0x8],0x1
    0x233bc24: lea    rdx,[rsp+0x8]
    0x233bc29: mov    rsi,r15
    0x233bc2c: call   rax
    0x233bc2e: lea    rdi,[rsp+0x8]
    0x233bc33: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233bc38: mov    rax,r15
    0x233bc3b: add    rsp,0x18
    0x233bc3f: pop    rbx
    0x233bc40: pop    r12
    0x233bc42: pop    r14
    0x233bc44: pop    r15
    0x233bc46: ret
    0x233bc47: mov    rbx,rax
    0x233bc4a: lea    rdi,[rsp+0x8]
    0x233bc4f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233bc54: jmp    233bc59
    0x233bc56: mov    rbx,rax
    0x233bc59: mov    rdi,r15
    0x233bc5c: call   1e2f960 <Localization::String::~String()@plt>
    0x233bc61: mov    rdi,rbx
    0x233bc64: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233bbb0);
}

// XP2 pending 0x233bc70
GameEffects::LocalizedString TextProvider::GetSummary(GameEffects::ModifierId modifierId) const {
    /* XP2 assembly
    0x233bc70: push   r15
    0x233bc72: push   r14
    0x233bc74: push   r12
    0x233bc76: push   rbx
    0x233bc77: sub    rsp,0x68
    0x233bc7b: mov    r12,rdx
    0x233bc7e: mov    r14,rsi
    0x233bc81: mov    r15,rdi
    0x233bc84: lea    rdi,[rsp+0x38]
    0x233bc89: mov    rsi,r12
    0x233bc8c: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233bc91: xorps  xmm0,xmm0
    0x233bc94: movaps XMMWORD PTR [rsp],xmm0
    0x233bc98: mov    QWORD PTR [rsp+0x10],0x0
    0x233bca1: lea    rbx,[rip+0xbd2ec1]        # 2f0eb69 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x279>
    0x233bca8: mov    rdi,rbx
    0x233bcab: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x233bcb0: mov    rdi,rsp
    0x233bcb3: mov    rsi,rbx
    0x233bcb6: mov    rdx,rax
    0x233bcb9: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x233bcbe: lea    rdi,[rsp+0x50]
    0x233bcc3: lea    rdx,[rsp+0x38]
    0x233bcc8: mov    rcx,rsp
    0x233bccb: call   1f29960 <GameEffects::TextProvider::GetTextKeyByContext(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233bcd0: mov    rdi,rsp
    0x233bcd3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233bcd8: lea    rdi,[rsp+0x38]
    0x233bcdd: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233bce2: lea    rdi,[rsp+0x20]
    0x233bce7: mov    rsi,r12
    0x233bcea: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233bcef: lea    rdx,[rsp+0x20]
    0x233bcf4: lea    rcx,[rsp+0x50]
    0x233bcf9: mov    rdi,r15
    0x233bcfc: mov    rsi,r14
    0x233bcff: call   1e6de60 <GameEffects::TextProvider::GetText(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233bd04: lea    rdi,[rsp+0x20]
    0x233bd09: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233bd0e: lea    rdi,[rsp+0x50]
    0x233bd13: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233bd18: mov    rax,r15
    0x233bd1b: add    rsp,0x68
    0x233bd1f: pop    rbx
    0x233bd20: pop    r12
    0x233bd22: pop    r14
    0x233bd24: pop    r15
    0x233bd26: ret
    0x233bd27: mov    rbx,rax
    0x233bd2a: lea    rdi,[rsp+0x20]
    0x233bd2f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233bd34: jmp    233bd39
    0x233bd36: mov    rbx,rax
    0x233bd39: lea    rdi,[rsp+0x50]
    0x233bd3e: jmp    233bd55
    0x233bd40: mov    rbx,rax
    0x233bd43: mov    rdi,rsp
    0x233bd46: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233bd4b: jmp    233bd50
    0x233bd4d: mov    rbx,rax
    0x233bd50: lea    rdi,[rsp+0x38]
    0x233bd55: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233bd5a: mov    rdi,rbx
    0x233bd5d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233bc70);
}

// XP2 pending 0x233bd70
GameEffects::LocalizedString TextProvider::GetText(GameEffects::ModifierId modifierId, const ::xp2::Type<"std::__1::string"> & key) const {
    /* XP2 assembly
    0x233bd70: push   r15
    0x233bd72: push   r14
    0x233bd74: push   rbx
    0x233bd75: sub    rsp,0x20
    0x233bd79: mov    r15,rdx
    0x233bd7c: mov    rbx,rsi
    0x233bd7f: mov    r14,rdi
    0x233bd82: test   BYTE PTR [rcx],0x1
    0x233bd85: lea    rsi,[rcx+0x1]
    0x233bd89: cmovne rsi,QWORD PTR [rcx+0x10]
    0x233bd8e: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x233bd93: mov    rdi,QWORD PTR [rbx]
    0x233bd96: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x233bd9b: mov    rdi,rsp
    0x233bd9e: mov    rsi,rax
    0x233bda1: mov    rdx,r15
    0x233bda4: call   1f587a0 <GameEffects::ModifierSystem::GetModifierDefinition(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233bda9: cmp    QWORD PTR [rsp],0x0
    0x233bdae: je     233bdd4
    0x233bdb0: xorps  xmm0,xmm0
    0x233bdb3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x233bdb8: mov    rsi,rsp
    0x233bdbb: lea    rcx,[rsp+0x10]
    0x233bdc0: mov    rdx,r14
    0x233bdc3: call   1e9a210 <GameEffects::TextProvider::PushKnownArguments(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, Localization::String&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    0x233bdc8: lea    rdi,[rsp+0x10]
    0x233bdcd: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233bdd2: jmp    233bddc
    0x233bdd4: mov    rdi,r15
    0x233bdd7: call   1f8dc20 <GameEffects::Logging::CannotFindModifierDefinition(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233bddc: mov    rdi,rsp
    0x233bddf: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x233bde4: mov    rax,r14
    0x233bde7: add    rsp,0x20
    0x233bdeb: pop    rbx
    0x233bdec: pop    r14
    0x233bdee: pop    r15
    0x233bdf0: ret
    0x233bdf1: mov    rbx,rax
    0x233bdf4: jmp    233be03
    0x233bdf6: mov    rbx,rax
    0x233bdf9: lea    rdi,[rsp+0x10]
    0x233bdfe: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233be03: mov    rdi,rsp
    0x233be06: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x233be0b: jmp    233be10
    0x233be0d: mov    rbx,rax
    0x233be10: mov    rdi,r14
    0x233be13: call   1e2f960 <Localization::String::~String()@plt>
    0x233be18: mov    rdi,rbx
    0x233be1b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233bd70);
}

// XP2 pending 0x233be20
GameEffects::LocalizedString TextProvider::GetRequirementDescription(GameEffects::RequirementReference requirement) const {
    /* XP2 assembly
    0x233be20: push   r15
    0x233be22: push   r14
    0x233be24: push   r12
    0x233be26: push   rbx
    0x233be27: sub    rsp,0x58
    0x233be2b: mov    r12,rdx
    0x233be2e: mov    r14,rsi
    0x233be31: mov    r15,rdi
    0x233be34: mov    rdi,QWORD PTR [r12]
    0x233be38: mov    rax,QWORD PTR [rdi]
    0x233be3b: call   QWORD PTR [rax+0x28]
    0x233be3e: mov    rdi,QWORD PTR [rax]
    0x233be41: mov    rax,QWORD PTR [rdi]
    0x233be44: call   QWORD PTR [rax+0x10]
    0x233be47: lea    rdi,[rsp+0x28]
    0x233be4c: mov    rsi,rax
    0x233be4f: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233be54: xorps  xmm0,xmm0
    0x233be57: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x233be5c: mov    QWORD PTR [rsp+0x20],0x0
    0x233be65: lea    rbx,[rip+0xbd2c58]        # 2f0eac4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1d4>
    0x233be6c: mov    rdi,rbx
    0x233be6f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x233be74: lea    rdi,[rsp+0x10]
    0x233be79: mov    rsi,rbx
    0x233be7c: mov    rdx,rax
    0x233be7f: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x233be84: lea    rdi,[rsp+0x40]
    0x233be89: lea    rdx,[rsp+0x28]
    0x233be8e: lea    rcx,[rsp+0x10]
    0x233be93: call   1f3a3c0 <GameEffects::TextProvider::GetRequirementTextKeyByContext(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233be98: lea    rdi,[rsp+0x10]
    0x233be9d: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233bea2: lea    rdi,[rsp+0x28]
    0x233bea7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233beac: mov    rax,QWORD PTR [r12]
    0x233beb0: mov    QWORD PTR [rsp],rax
    0x233beb4: mov    rax,QWORD PTR [r12+0x8]
    0x233beb9: mov    QWORD PTR [rsp+0x8],rax
    0x233bebe: test   rax,rax
    0x233bec1: je     233becc
    0x233bec3: lock add QWORD PTR [rax+0x8],0x1
    0x233becc: mov    rdx,rsp
    0x233becf: lea    rcx,[rsp+0x40]
    0x233bed4: mov    rdi,r15
    0x233bed7: mov    rsi,r14
    0x233beda: call   1f135d0 <GameEffects::TextProvider::GetRequirementText(std::__1::shared_ptr<GameEffects::IRequirement>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233bedf: mov    rdi,rsp
    0x233bee2: call   1f0a290 <std::__1::shared_ptr<GameEffects::IRequirement>::~shared_ptr()@plt>
    0x233bee7: lea    rdi,[rsp+0x40]
    0x233beec: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233bef1: mov    rax,r15
    0x233bef4: add    rsp,0x58
    0x233bef8: pop    rbx
    0x233bef9: pop    r12
    0x233befb: pop    r14
    0x233befd: pop    r15
    0x233beff: ret
    0x233bf00: mov    rbx,rax
    0x233bf03: mov    rdi,rsp
    0x233bf06: call   1f0a290 <std::__1::shared_ptr<GameEffects::IRequirement>::~shared_ptr()@plt>
    0x233bf0b: lea    rdi,[rsp+0x40]
    0x233bf10: jmp    233bf29
    0x233bf12: mov    rbx,rax
    0x233bf15: lea    rdi,[rsp+0x10]
    0x233bf1a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233bf1f: jmp    233bf24
    0x233bf21: mov    rbx,rax
    0x233bf24: lea    rdi,[rsp+0x28]
    0x233bf29: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233bf2e: mov    rdi,rbx
    0x233bf31: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233be20);
}

// XP2 pending 0x233bf40
::xp2::Type<"std::__1::string"> TextProvider::GetRequirementTextKeyByContext(GameEffects::RequirementId requirementId, const ::xp2::Type<"std::__1::string"> & context) const {
    /* XP2 assembly
    0x233bf40: push   r15
    0x233bf42: push   r14
    0x233bf44: push   r12
    0x233bf46: push   rbx
    0x233bf47: push   rax
    0x233bf48: mov    r15,rcx
    0x233bf4b: mov    r12,rdx
    0x233bf4e: mov    r14,rdi
    0x233bf51: xorps  xmm0,xmm0
    0x233bf54: movups XMMWORD PTR [r14],xmm0
    0x233bf58: mov    QWORD PTR [r14+0x10],0x0
    0x233bf60: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x233bf65: mov    rdi,rax
    0x233bf68: call   1ef19a0 <GameCore::Context::Instance::GetGameplayDatabase()@plt>
    0x233bf6d: test   rax,rax
    0x233bf70: je     233c028
    0x233bf76: mov    rcx,QWORD PTR [rax]
    0x233bf79: lea    rsi,[rip+0xb5a6f6]        # 2e96676 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xf46>
    0x233bf80: mov    edx,0xffffffff
    0x233bf85: mov    rdi,rax
    0x233bf88: call   QWORD PTR [rcx+0x18]
    0x233bf8b: mov    rbx,rax
    0x233bf8e: test   rbx,rbx
    0x233bf91: je     233c028
    0x233bf97: mov    rax,QWORD PTR [rbx]
    0x233bf9a: mov    rax,QWORD PTR [rax+0x90]
    0x233bfa1: test   BYTE PTR [r12],0x1
    0x233bfa6: jne    233bfae
    0x233bfa8: add    r12,0x1
    0x233bfac: jmp    233bfb3
    0x233bfae: mov    r12,QWORD PTR [r12+0x10]
    0x233bfb3: mov    esi,0x1
    0x233bfb8: mov    ecx,0xffffffff
    0x233bfbd: mov    rdi,rbx
    0x233bfc0: mov    rdx,r12
    0x233bfc3: call   rax
    0x233bfc5: mov    rax,QWORD PTR [rbx]
    0x233bfc8: mov    rax,QWORD PTR [rax+0x90]
    0x233bfcf: test   BYTE PTR [r15],0x1
    0x233bfd3: je     233bfdb
    0x233bfd5: mov    r15,QWORD PTR [r15+0x10]
    0x233bfd9: jmp    233bfdf
    0x233bfdb: add    r15,0x1
    0x233bfdf: mov    esi,0x2
    0x233bfe4: mov    ecx,0xffffffff
    0x233bfe9: mov    rdi,rbx
    0x233bfec: mov    rdx,r15
    0x233bfef: call   rax
    0x233bff1: mov    rax,QWORD PTR [rbx]
    0x233bff4: mov    rdi,rbx
    0x233bff7: call   QWORD PTR [rax+0x20]
    0x233bffa: test   al,al
    0x233bffc: je     233c017
    0x233bffe: mov    rax,QWORD PTR [rbx]
    0x233c001: xor    esi,esi
    0x233c003: mov    rdi,rbx
    0x233c006: call   QWORD PTR [rax+0xe8]
    0x233c00c: mov    rdi,r14
    0x233c00f: mov    rsi,rax
    0x233c012: call   1e85e70 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::assign(char const*)@plt>
    0x233c017: mov    rax,QWORD PTR [rbx]
    0x233c01a: mov    rdi,rbx
    0x233c01d: call   QWORD PTR [rax+0x38]
    0x233c020: mov    rdi,rbx
    0x233c023: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x233c028: mov    rax,r14
    0x233c02b: add    rsp,0x8
    0x233c02f: pop    rbx
    0x233c030: pop    r12
    0x233c032: pop    r14
    0x233c034: pop    r15
    0x233c036: ret
    0x233c037: jmp    233c039
    0x233c039: mov    r15,rax
    0x233c03c: jmp    233c049
    0x233c03e: mov    r15,rax
    0x233c041: mov    rdi,rbx
    0x233c044: call   1eb0170 <Database::IDatabaseUnknown::operator delete(void*)@plt>
    0x233c049: mov    rdi,r14
    0x233c04c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c051: mov    rdi,r15
    0x233c054: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233bf40);
}

// XP2 pending 0x233c060
GameEffects::LocalizedString TextProvider::GetRequirementText(GameEffects::RequirementReference requirement, const ::xp2::Type<"std::__1::string"> & key) const {
    /* XP2 assembly
    0x233c060: push   r15
    0x233c062: push   r14
    0x233c064: push   rbx
    0x233c065: mov    r14,rdx
    0x233c068: mov    rbx,rdi
    0x233c06b: test   BYTE PTR [rcx],0x1
    0x233c06e: lea    rsi,[rcx+0x1]
    0x233c072: cmovne rsi,QWORD PTR [rcx+0x10]
    0x233c077: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x233c07c: mov    rdi,QWORD PTR [r14]
    0x233c07f: mov    rax,QWORD PTR [rdi]
    0x233c082: call   QWORD PTR [rax+0x28]
    0x233c085: mov    r15,rax
    0x233c088: mov    rdi,QWORD PTR [r14]
    0x233c08b: mov    rax,QWORD PTR [rdi]
    0x233c08e: call   QWORD PTR [rax+0x30]
    0x233c091: mov    rsi,r15
    0x233c094: mov    rdx,rbx
    0x233c097: mov    rcx,rax
    0x233c09a: call   1f842c0 <GameEffects::TextProvider::PushKnownArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition> const&, Localization::String&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    0x233c09f: mov    rdi,QWORD PTR [r14]
    0x233c0a2: mov    rax,QWORD PTR [rdi]
    0x233c0a5: mov    rsi,rbx
    0x233c0a8: call   QWORD PTR [rax+0xa8]
    0x233c0ae: mov    rax,rbx
    0x233c0b1: pop    rbx
    0x233c0b2: pop    r14
    0x233c0b4: pop    r15
    0x233c0b6: ret
    0x233c0b7: mov    r14,rax
    0x233c0ba: mov    rdi,rbx
    0x233c0bd: call   1e2f960 <Localization::String::~String()@plt>
    0x233c0c2: mov    rdi,r14
    0x233c0c5: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233c060);
}

// XP2 pending 0x233c0d0
GameEffects::LocalizedString TextProvider::GetRequirementSummary(GameEffects::RequirementId requirementId) const {
    /* XP2 assembly
    0x233c0d0: push   r15
    0x233c0d2: push   r14
    0x233c0d4: push   r12
    0x233c0d6: push   rbx
    0x233c0d7: sub    rsp,0x68
    0x233c0db: mov    r12,rdx
    0x233c0de: mov    r14,rsi
    0x233c0e1: mov    r15,rdi
    0x233c0e4: lea    rdi,[rsp+0x38]
    0x233c0e9: mov    rsi,r12
    0x233c0ec: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233c0f1: xorps  xmm0,xmm0
    0x233c0f4: movaps XMMWORD PTR [rsp],xmm0
    0x233c0f8: mov    QWORD PTR [rsp+0x10],0x0
    0x233c101: lea    rbx,[rip+0xbd2a61]        # 2f0eb69 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x279>
    0x233c108: mov    rdi,rbx
    0x233c10b: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x233c110: mov    rdi,rsp
    0x233c113: mov    rsi,rbx
    0x233c116: mov    rdx,rax
    0x233c119: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x233c11e: lea    rdi,[rsp+0x50]
    0x233c123: lea    rdx,[rsp+0x38]
    0x233c128: mov    rcx,rsp
    0x233c12b: call   1f3a3c0 <GameEffects::TextProvider::GetRequirementTextKeyByContext(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233c130: mov    rdi,rsp
    0x233c133: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c138: lea    rdi,[rsp+0x38]
    0x233c13d: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c142: lea    rdi,[rsp+0x20]
    0x233c147: mov    rsi,r12
    0x233c14a: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233c14f: lea    rdx,[rsp+0x20]
    0x233c154: lea    rcx,[rsp+0x50]
    0x233c159: mov    rdi,r15
    0x233c15c: mov    rsi,r14
    0x233c15f: call   1f9b630 <GameEffects::TextProvider::GetRequirementText(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233c164: lea    rdi,[rsp+0x20]
    0x233c169: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c16e: lea    rdi,[rsp+0x50]
    0x233c173: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c178: mov    rax,r15
    0x233c17b: add    rsp,0x68
    0x233c17f: pop    rbx
    0x233c180: pop    r12
    0x233c182: pop    r14
    0x233c184: pop    r15
    0x233c186: ret
    0x233c187: mov    rbx,rax
    0x233c18a: lea    rdi,[rsp+0x20]
    0x233c18f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c194: jmp    233c199
    0x233c196: mov    rbx,rax
    0x233c199: lea    rdi,[rsp+0x50]
    0x233c19e: jmp    233c1b5
    0x233c1a0: mov    rbx,rax
    0x233c1a3: mov    rdi,rsp
    0x233c1a6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c1ab: jmp    233c1b0
    0x233c1ad: mov    rbx,rax
    0x233c1b0: lea    rdi,[rsp+0x38]
    0x233c1b5: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c1ba: mov    rdi,rbx
    0x233c1bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233c0d0);
}

// XP2 pending 0x233c1d0
GameEffects::LocalizedString TextProvider::GetRequirementText(GameEffects::RequirementId requirementId, const ::xp2::Type<"std::__1::string"> & key) const {
    /* XP2 assembly
    0x233c1d0: push   r15
    0x233c1d2: push   r14
    0x233c1d4: push   rbx
    0x233c1d5: sub    rsp,0x20
    0x233c1d9: mov    r15,rdx
    0x233c1dc: mov    rbx,rsi
    0x233c1df: mov    r14,rdi
    0x233c1e2: test   BYTE PTR [rcx],0x1
    0x233c1e5: lea    rsi,[rcx+0x1]
    0x233c1e9: cmovne rsi,QWORD PTR [rcx+0x10]
    0x233c1ee: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x233c1f3: mov    rdi,QWORD PTR [rbx]
    0x233c1f6: call   1ea6540 <GameEffects::Instance::GetRequirementSystem()@plt>
    0x233c1fb: mov    rdi,rsp
    0x233c1fe: mov    rsi,rax
    0x233c201: mov    rdx,r15
    0x233c204: call   1eaaf80 <GameEffects::RequirementSystem::GetRequirementDefinition(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233c209: cmp    QWORD PTR [rsp],0x0
    0x233c20e: je     233c234
    0x233c210: xorps  xmm0,xmm0
    0x233c213: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x233c218: mov    rsi,rsp
    0x233c21b: lea    rcx,[rsp+0x10]
    0x233c220: mov    rdx,r14
    0x233c223: call   1f842c0 <GameEffects::TextProvider::PushKnownArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition> const&, Localization::String&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    0x233c228: lea    rdi,[rsp+0x10]
    0x233c22d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233c232: jmp    233c23c
    0x233c234: mov    rdi,r15
    0x233c237: call   1f8dc20 <GameEffects::Logging::CannotFindModifierDefinition(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233c23c: mov    rdi,rsp
    0x233c23f: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x233c244: mov    rax,r14
    0x233c247: add    rsp,0x20
    0x233c24b: pop    rbx
    0x233c24c: pop    r14
    0x233c24e: pop    r15
    0x233c250: ret
    0x233c251: mov    rbx,rax
    0x233c254: jmp    233c263
    0x233c256: mov    rbx,rax
    0x233c259: lea    rdi,[rsp+0x10]
    0x233c25e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233c263: mov    rdi,rsp
    0x233c266: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x233c26b: jmp    233c270
    0x233c26d: mov    rbx,rax
    0x233c270: mov    rdi,r14
    0x233c273: call   1e2f960 <Localization::String::~String()@plt>
    0x233c278: mov    rdi,rbx
    0x233c27b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233c1d0);
}

// XP2 pending 0x233c280
GameEffects::LocalizedString TextProvider::GetEffectDescription(GameEffects::ModifierReference modifier) const {
    /* XP2 assembly
    0x233c280: push   r15
    0x233c282: push   r14
    0x233c284: push   rbx
    0x233c285: sub    rsp,0x40
    0x233c289: mov    r14,rsi
    0x233c28c: mov    r15,rdi
    0x233c28f: mov    rax,QWORD PTR [rdx]
    0x233c292: mov    QWORD PTR [rsp],rax
    0x233c296: mov    rax,QWORD PTR [rdx+0x8]
    0x233c29a: mov    QWORD PTR [rsp+0x8],rax
    0x233c29f: test   rax,rax
    0x233c2a2: je     233c2ad
    0x233c2a4: lock add QWORD PTR [rax+0x8],0x1
    0x233c2ad: xorps  xmm0,xmm0
    0x233c2b0: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x233c2b5: mov    QWORD PTR [rsp+0x30],0x0
    0x233c2be: lea    rbx,[rip+0xc33dd6]        # 2f7009b <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x2eb>
    0x233c2c5: mov    rdi,rbx
    0x233c2c8: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x233c2cd: lea    rdi,[rsp+0x20]
    0x233c2d2: mov    rsi,rbx
    0x233c2d5: mov    rdx,rax
    0x233c2d8: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x233c2dd: xorps  xmm0,xmm0
    0x233c2e0: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x233c2e5: mov    rdx,rsp
    0x233c2e8: lea    rcx,[rsp+0x20]
    0x233c2ed: lea    r8,[rsp+0x10]
    0x233c2f2: mov    rdi,r15
    0x233c2f5: mov    rsi,r14
    0x233c2f8: call   1fb28b0 <GameEffects::TextProvider::GetText(std::__1::shared_ptr<GameEffects::IModifier>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x233c2fd: lea    rdi,[rsp+0x10]
    0x233c302: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233c307: lea    rdi,[rsp+0x20]
    0x233c30c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c311: mov    rdi,rsp
    0x233c314: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x233c319: mov    rax,r15
    0x233c31c: add    rsp,0x40
    0x233c320: pop    rbx
    0x233c321: pop    r14
    0x233c323: pop    r15
    0x233c325: ret
    0x233c326: mov    rbx,rax
    0x233c329: lea    rdi,[rsp+0x10]
    0x233c32e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233c333: lea    rdi,[rsp+0x20]
    0x233c338: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c33d: jmp    233c342
    0x233c33f: mov    rbx,rax
    0x233c342: mov    rdi,rsp
    0x233c345: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x233c34a: mov    rdi,rbx
    0x233c34d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233c280);
}

// XP2 pending 0x233c360
GameEffects::LocalizedString TextProvider::GetEffectDescriptionWithSource(GameEffects::ModifierReference modifier) const {
    /* XP2 assembly
    0x233c360: push   r15
    0x233c362: push   r14
    0x233c364: push   rbx
    0x233c365: sub    rsp,0xb0
    0x233c36c: mov    rbx,rdx
    0x233c36f: mov    r14,rsi
    0x233c372: mov    r15,rdi
    0x233c375: lea    rsi,[rip+0xb5a289]        # 2e96605 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xed5>
    0x233c37c: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x233c381: mov    rax,QWORD PTR [rbx]
    0x233c384: mov    QWORD PTR [rsp+0x8],rax
    0x233c389: mov    rax,QWORD PTR [rbx+0x8]
    0x233c38d: mov    QWORD PTR [rsp+0x10],rax
    0x233c392: test   rax,rax
    0x233c395: je     233c3a0
    0x233c397: lock add QWORD PTR [rax+0x8],0x1
    0x233c3a0: lea    rdi,[rsp+0x30]
    0x233c3a5: lea    rdx,[rsp+0x8]
    0x233c3aa: mov    rsi,r14
    0x233c3ad: call   1efbf40 <GameEffects::TextProvider::GetEffectDescription(std::__1::shared_ptr<GameEffects::IModifier>) const@plt>
    0x233c3b2: lea    rsi,[rsp+0x30]
    0x233c3b7: mov    rdi,r15
    0x233c3ba: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x233c3bf: mov    r14,rax
    0x233c3c2: mov    rdi,QWORD PTR [rbx]
    0x233c3c5: mov    rax,QWORD PTR [rdi]
    0x233c3c8: call   QWORD PTR [rax+0x28]
    0x233c3cb: mov    rsi,QWORD PTR [rax]
    0x233c3ce: mov    rax,QWORD PTR [rsi]
    0x233c3d1: lea    rdi,[rsp+0x18]
    0x233c3d6: call   QWORD PTR [rax+0x38]
    0x233c3d9: test   BYTE PTR [rsp+0x18],0x1
    0x233c3de: je     233c3e7
    0x233c3e0: mov    rsi,QWORD PTR [rsp+0x28]
    0x233c3e5: jmp    233c3ec
    0x233c3e7: lea    rsi,[rsp+0x19]
    0x233c3ec: mov    rdi,r14
    0x233c3ef: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x233c3f4: lea    rdi,[rsp+0x18]
    0x233c3f9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c3fe: lea    rdi,[rsp+0x30]
    0x233c403: call   1e2f960 <Localization::String::~String()@plt>
    0x233c408: lea    rdi,[rsp+0x8]
    0x233c40d: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x233c412: mov    rax,r15
    0x233c415: add    rsp,0xb0
    0x233c41c: pop    rbx
    0x233c41d: pop    r14
    0x233c41f: pop    r15
    0x233c421: ret
    0x233c422: mov    r14,rax
    0x233c425: lea    rdi,[rsp+0x18]
    0x233c42a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c42f: jmp    233c43b
    0x233c431: jmp    233c438
    0x233c433: mov    r14,rax
    0x233c436: jmp    233c445
    0x233c438: mov    r14,rax
    0x233c43b: lea    rdi,[rsp+0x30]
    0x233c440: call   1e2f960 <Localization::String::~String()@plt>
    0x233c445: lea    rdi,[rsp+0x8]
    0x233c44a: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x233c44f: mov    rdi,r15
    0x233c452: call   1e2f960 <Localization::String::~String()@plt>
    0x233c457: mov    rdi,r14
    0x233c45a: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233c360);
}

// XP2 pending 0x233c460
void TextProvider::PushKnownArguments(const GameEffects::ModifierDefinitionReference & definition, GameEffects::LocalizedString & str, const GameEffects::ModifierObjectReference & owner) const {
    /* XP2 assembly
    0x233c460: push   rbp
    0x233c461: push   r15
    0x233c463: push   r14
    0x233c465: push   r13
    0x233c467: push   r12
    0x233c469: push   rbx
    0x233c46a: sub    rsp,0x48
    0x233c46e: mov    rbx,rcx
    0x233c471: mov    r14,rdx
    0x233c474: mov    rdi,QWORD PTR [rsi]
    0x233c477: test   rdi,rdi
    0x233c47a: je     233c586
    0x233c480: mov    rax,QWORD PTR [rdi]
    0x233c483: call   QWORD PTR [rax+0x50]
    0x233c486: mov    rbp,rax
    0x233c489: lea    rdi,[rsp+0x28]
    0x233c48e: mov    rsi,rbp
    0x233c491: mov    rdx,rbx
    0x233c494: call   1f162f0 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x233c499: mov    rbx,QWORD PTR [rbp+0x0]
    0x233c49d: mov    rbp,QWORD PTR [rbp+0x8]
    0x233c4a1: cmp    rbx,rbp
    0x233c4a4: je     233c57c
    0x233c4aa: sub    rbp,rbx
    0x233c4ad: add    rbx,0x18
    0x233c4b1: lea    r15,[rsp+0x18]
    0x233c4b6: lea    r12,[rsp+0x8]
    0x233c4bb: lea    r13,[rsp+0x10]
    0x233c4c0: mov    rdi,rbx
    0x233c4c3: call   1e0da00 <GameEffects::LexicalConversion::GetLexicalType(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233c4c8: add    eax,0xffffffff
    0x233c4cb: cmp    eax,0x2
    0x233c4ce: jae    233c4e0
    0x233c4d0: test   BYTE PTR [rbx-0x18],0x1
    0x233c4d4: jne    233c4f0
    0x233c4d6: lea    rsi,[rbx-0x17]
    0x233c4da: jmp    233c4f4
    0x233c4dc: nop    DWORD PTR [rax+0x0]
    0x233c4e0: test   BYTE PTR [rbx],0x1
    0x233c4e3: jne    233c540
    0x233c4e5: lea    rsi,[rbx+0x1]
    0x233c4e9: jmp    233c544
    0x233c4eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x233c4f0: mov    rsi,QWORD PTR [rbx-0x8]
    0x233c4f4: mov    rdi,r15
    0x233c4f7: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x233c4fc: xor    esi,esi
    0x233c4fe: mov    rdi,r12
    0x233c501: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x233c506: mov    rdx,QWORD PTR [rsp+0x18]
    0x233c50b: mov    rcx,QWORD PTR [rsp+0x20]
    0x233c510: mov    rdi,r13
    0x233c513: lea    rsi,[rsp+0x28]
    0x233c518: mov    r8,r12
    0x233c51b: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x233c520: mov    rdi,r13
    0x233c523: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x233c528: mov    rdi,r14
    0x233c52b: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x233c530: jmp    233c54c
    0x233c532: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x233c540: mov    rsi,QWORD PTR [rbx+0x10]
    0x233c544: mov    rdi,r14
    0x233c547: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x233c54c: mov    rdi,r14
    0x233c54f: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x233c554: test   BYTE PTR [rbx-0x18],0x1
    0x233c558: jne    233c560
    0x233c55a: lea    rdx,[rbx-0x17]
    0x233c55e: jmp    233c564
    0x233c560: mov    rdx,QWORD PTR [rbx-0x8]
    0x233c564: mov    rdi,r14
    0x233c567: mov    esi,eax
    0x233c569: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x233c56e: add    rbx,0x78
    0x233c572: add    rbp,0xffffffffffffff88
    0x233c576: jne    233c4c0
    0x233c57c: lea    rdi,[rsp+0x28]
    0x233c581: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x233c586: add    rsp,0x48
    0x233c58a: pop    rbx
    0x233c58b: pop    r12
    0x233c58d: pop    r13
    0x233c58f: pop    r14
    0x233c591: pop    r15
    0x233c593: pop    rbp
    0x233c594: ret
    0x233c595: jmp    233c599
    0x233c597: jmp    233c599
    0x233c599: mov    rbx,rax
    0x233c59c: lea    rdi,[rsp+0x28]
    0x233c5a1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x233c5a6: mov    rdi,rbx
    0x233c5a9: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233c460);
}

// XP2 pending 0x233c5b0
void TextProvider::PushKnownArguments(const GameEffects::RequirementDefinitionReference & definition, GameEffects::LocalizedString & str, const GameEffects::ModifierObjectReference & owner) const {
    /* XP2 assembly
    0x233c5b0: push   rbp
    0x233c5b1: push   r15
    0x233c5b3: push   r14
    0x233c5b5: push   r13
    0x233c5b7: push   r12
    0x233c5b9: push   rbx
    0x233c5ba: sub    rsp,0x48
    0x233c5be: mov    rbx,rcx
    0x233c5c1: mov    r14,rdx
    0x233c5c4: mov    rdi,QWORD PTR [rsi]
    0x233c5c7: test   rdi,rdi
    0x233c5ca: je     233c6d6
    0x233c5d0: mov    rax,QWORD PTR [rdi]
    0x233c5d3: call   QWORD PTR [rax+0x20]
    0x233c5d6: mov    rbp,rax
    0x233c5d9: lea    rdi,[rsp+0x28]
    0x233c5de: mov    rsi,rbp
    0x233c5e1: mov    rdx,rbx
    0x233c5e4: call   1f162f0 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x233c5e9: mov    rbx,QWORD PTR [rbp+0x0]
    0x233c5ed: mov    rbp,QWORD PTR [rbp+0x8]
    0x233c5f1: cmp    rbx,rbp
    0x233c5f4: je     233c6cc
    0x233c5fa: sub    rbp,rbx
    0x233c5fd: add    rbx,0x18
    0x233c601: lea    r15,[rsp+0x18]
    0x233c606: lea    r12,[rsp+0x8]
    0x233c60b: lea    r13,[rsp+0x10]
    0x233c610: mov    rdi,rbx
    0x233c613: call   1e0da00 <GameEffects::LexicalConversion::GetLexicalType(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233c618: add    eax,0xffffffff
    0x233c61b: cmp    eax,0x2
    0x233c61e: jae    233c630
    0x233c620: test   BYTE PTR [rbx-0x18],0x1
    0x233c624: jne    233c640
    0x233c626: lea    rsi,[rbx-0x17]
    0x233c62a: jmp    233c644
    0x233c62c: nop    DWORD PTR [rax+0x0]
    0x233c630: test   BYTE PTR [rbx],0x1
    0x233c633: jne    233c690
    0x233c635: lea    rsi,[rbx+0x1]
    0x233c639: jmp    233c694
    0x233c63b: nop    DWORD PTR [rax+rax*1+0x0]
    0x233c640: mov    rsi,QWORD PTR [rbx-0x8]
    0x233c644: mov    rdi,r15
    0x233c647: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x233c64c: xor    esi,esi
    0x233c64e: mov    rdi,r12
    0x233c651: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x233c656: mov    rdx,QWORD PTR [rsp+0x18]
    0x233c65b: mov    rcx,QWORD PTR [rsp+0x20]
    0x233c660: mov    rdi,r13
    0x233c663: lea    rsi,[rsp+0x28]
    0x233c668: mov    r8,r12
    0x233c66b: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x233c670: mov    rdi,r13
    0x233c673: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x233c678: mov    rdi,r14
    0x233c67b: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x233c680: jmp    233c69c
    0x233c682: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x233c690: mov    rsi,QWORD PTR [rbx+0x10]
    0x233c694: mov    rdi,r14
    0x233c697: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x233c69c: mov    rdi,r14
    0x233c69f: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x233c6a4: test   BYTE PTR [rbx-0x18],0x1
    0x233c6a8: jne    233c6b0
    0x233c6aa: lea    rdx,[rbx-0x17]
    0x233c6ae: jmp    233c6b4
    0x233c6b0: mov    rdx,QWORD PTR [rbx-0x8]
    0x233c6b4: mov    rdi,r14
    0x233c6b7: mov    esi,eax
    0x233c6b9: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x233c6be: add    rbx,0x78
    0x233c6c2: add    rbp,0xffffffffffffff88
    0x233c6c6: jne    233c610
    0x233c6cc: lea    rdi,[rsp+0x28]
    0x233c6d1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x233c6d6: add    rsp,0x48
    0x233c6da: pop    rbx
    0x233c6db: pop    r12
    0x233c6dd: pop    r13
    0x233c6df: pop    r14
    0x233c6e1: pop    r15
    0x233c6e3: pop    rbp
    0x233c6e4: ret
    0x233c6e5: jmp    233c6e9
    0x233c6e7: jmp    233c6e9
    0x233c6e9: mov    rbx,rax
    0x233c6ec: lea    rdi,[rsp+0x28]
    0x233c6f1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x233c6f6: mov    rdi,rbx
    0x233c6f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233c5b0);
}

// XP2 pending 0x233c700
GameEffects::LocalizedString TextProvider::GetTextByContext(GameEffects::ModifierId modifierId, const ::xp2::Type<"std::__1::string"> & context) const {
    /* XP2 assembly
    0x233c700: push   r15
    0x233c702: push   r14
    0x233c704: push   r12
    0x233c706: push   rbx
    0x233c707: sub    rsp,0x48
    0x233c70b: mov    r12,rcx
    0x233c70e: mov    rbx,rdx
    0x233c711: mov    r14,rsi
    0x233c714: mov    r15,rdi
    0x233c717: lea    rdi,[rsp+0x30]
    0x233c71c: mov    rsi,rbx
    0x233c71f: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233c724: mov    rdi,rsp
    0x233c727: mov    rsi,rbx
    0x233c72a: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233c72f: lea    rdi,[rsp+0x18]
    0x233c734: mov    rdx,rsp
    0x233c737: mov    rcx,r12
    0x233c73a: call   1f29960 <GameEffects::TextProvider::GetTextKeyByContext(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233c73f: lea    rdx,[rsp+0x30]
    0x233c744: lea    rcx,[rsp+0x18]
    0x233c749: mov    rdi,r15
    0x233c74c: mov    rsi,r14
    0x233c74f: call   1e6de60 <GameEffects::TextProvider::GetText(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233c754: lea    rdi,[rsp+0x18]
    0x233c759: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c75e: mov    rdi,rsp
    0x233c761: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c766: lea    rdi,[rsp+0x30]
    0x233c76b: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c770: mov    rax,r15
    0x233c773: add    rsp,0x48
    0x233c777: pop    rbx
    0x233c778: pop    r12
    0x233c77a: pop    r14
    0x233c77c: pop    r15
    0x233c77e: ret
    0x233c77f: mov    rbx,rax
    0x233c782: lea    rdi,[rsp+0x18]
    0x233c787: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c78c: jmp    233c791
    0x233c78e: mov    rbx,rax
    0x233c791: mov    rdi,rsp
    0x233c794: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c799: jmp    233c79e
    0x233c79b: mov    rbx,rax
    0x233c79e: lea    rdi,[rsp+0x30]
    0x233c7a3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c7a8: mov    rdi,rbx
    0x233c7ab: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233c700);
}

// XP2 pending 0x233c7b0
GameEffects::LocalizedString TextProvider::GetTextByContext(GameEffects::ModifierReference modifier, const ::xp2::Type<"std::__1::string"> & context, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x233c7b0: push   r15
    0x233c7b2: push   r14
    0x233c7b4: push   r12
    0x233c7b6: push   rbx
    0x233c7b7: sub    rsp,0x58
    0x233c7bb: mov    rbx,r8
    0x233c7be: mov    r12,rcx
    0x233c7c1: mov    r14,rsi
    0x233c7c4: mov    r15,rdi
    0x233c7c7: mov    rax,QWORD PTR [rdx]
    0x233c7ca: mov    QWORD PTR [rsp+0x18],rax
    0x233c7cf: mov    rax,QWORD PTR [rdx+0x8]
    0x233c7d3: mov    QWORD PTR [rsp+0x20],rax
    0x233c7d8: test   rax,rax
    0x233c7db: je     233c7e6
    0x233c7dd: lock add QWORD PTR [rax+0x8],0x1
    0x233c7e6: mov    rdi,QWORD PTR [rdx]
    0x233c7e9: mov    rax,QWORD PTR [rdi]
    0x233c7ec: call   QWORD PTR [rax+0x20]
    0x233c7ef: mov    rdi,QWORD PTR [rax]
    0x233c7f2: mov    rax,QWORD PTR [rdi]
    0x233c7f5: call   QWORD PTR [rax+0x10]
    0x233c7f8: lea    rdi,[rsp+0x28]
    0x233c7fd: mov    rsi,rax
    0x233c800: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233c805: lea    rdi,[rsp+0x40]
    0x233c80a: lea    rdx,[rsp+0x28]
    0x233c80f: mov    rcx,r12
    0x233c812: call   1f29960 <GameEffects::TextProvider::GetTextKeyByContext(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233c817: mov    rax,QWORD PTR [rbx]
    0x233c81a: mov    QWORD PTR [rsp+0x8],rax
    0x233c81f: mov    rax,QWORD PTR [rbx+0x8]
    0x233c823: mov    QWORD PTR [rsp+0x10],rax
    0x233c828: test   rax,rax
    0x233c82b: je     233c836
    0x233c82d: lock add QWORD PTR [rax+0x8],0x1
    0x233c836: lea    rdx,[rsp+0x18]
    0x233c83b: lea    rcx,[rsp+0x40]
    0x233c840: lea    r8,[rsp+0x8]
    0x233c845: mov    rdi,r15
    0x233c848: mov    rsi,r14
    0x233c84b: call   1fb28b0 <GameEffects::TextProvider::GetText(std::__1::shared_ptr<GameEffects::IModifier>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x233c850: lea    rdi,[rsp+0x8]
    0x233c855: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233c85a: lea    rdi,[rsp+0x40]
    0x233c85f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c864: lea    rdi,[rsp+0x28]
    0x233c869: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c86e: lea    rdi,[rsp+0x18]
    0x233c873: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x233c878: mov    rax,r15
    0x233c87b: add    rsp,0x58
    0x233c87f: pop    rbx
    0x233c880: pop    r12
    0x233c882: pop    r14
    0x233c884: pop    r15
    0x233c886: ret
    0x233c887: mov    rbx,rax
    0x233c88a: lea    rdi,[rsp+0x8]
    0x233c88f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233c894: lea    rdi,[rsp+0x40]
    0x233c899: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c89e: jmp    233c8a3
    0x233c8a0: mov    rbx,rax
    0x233c8a3: lea    rdi,[rsp+0x28]
    0x233c8a8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c8ad: jmp    233c8b2
    0x233c8af: mov    rbx,rax
    0x233c8b2: lea    rdi,[rsp+0x18]
    0x233c8b7: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x233c8bc: mov    rdi,rbx
    0x233c8bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233c7b0);
}

// XP2 pending 0x233c8d0
GameEffects::LocalizedString TextProvider::GetRequirementTextByContext(GameEffects::RequirementId requirementId, const ::xp2::Type<"std::__1::string"> & context) const {
    /* XP2 assembly
    0x233c8d0: push   r15
    0x233c8d2: push   r14
    0x233c8d4: push   r12
    0x233c8d6: push   rbx
    0x233c8d7: sub    rsp,0x48
    0x233c8db: mov    r12,rcx
    0x233c8de: mov    rbx,rdx
    0x233c8e1: mov    r14,rsi
    0x233c8e4: mov    r15,rdi
    0x233c8e7: lea    rdi,[rsp+0x30]
    0x233c8ec: mov    rsi,rbx
    0x233c8ef: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233c8f4: mov    rdi,rsp
    0x233c8f7: mov    rsi,rbx
    0x233c8fa: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233c8ff: lea    rdi,[rsp+0x18]
    0x233c904: mov    rdx,rsp
    0x233c907: mov    rcx,r12
    0x233c90a: call   1f3a3c0 <GameEffects::TextProvider::GetRequirementTextKeyByContext(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233c90f: lea    rdx,[rsp+0x30]
    0x233c914: lea    rcx,[rsp+0x18]
    0x233c919: mov    rdi,r15
    0x233c91c: mov    rsi,r14
    0x233c91f: call   1f9b630 <GameEffects::TextProvider::GetRequirementText(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233c924: lea    rdi,[rsp+0x18]
    0x233c929: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c92e: mov    rdi,rsp
    0x233c931: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c936: lea    rdi,[rsp+0x30]
    0x233c93b: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c940: mov    rax,r15
    0x233c943: add    rsp,0x48
    0x233c947: pop    rbx
    0x233c948: pop    r12
    0x233c94a: pop    r14
    0x233c94c: pop    r15
    0x233c94e: ret
    0x233c94f: mov    rbx,rax
    0x233c952: lea    rdi,[rsp+0x18]
    0x233c957: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c95c: jmp    233c961
    0x233c95e: mov    rbx,rax
    0x233c961: mov    rdi,rsp
    0x233c964: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c969: jmp    233c96e
    0x233c96b: mov    rbx,rax
    0x233c96e: lea    rdi,[rsp+0x30]
    0x233c973: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c978: mov    rdi,rbx
    0x233c97b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233c8d0);
}

// XP2 pending 0x233c980
GameEffects::LocalizedString TextProvider::GetRequirementTextByContext(GameEffects::RequirementReference requirement, const ::xp2::Type<"std::__1::string"> & context) const {
    /* XP2 assembly
    0x233c980: push   r15
    0x233c982: push   r14
    0x233c984: push   rbx
    0x233c985: sub    rsp,0x40
    0x233c989: mov    r15,rcx
    0x233c98c: mov    r14,rsi
    0x233c98f: mov    rbx,rdi
    0x233c992: mov    rax,QWORD PTR [rdx]
    0x233c995: mov    QWORD PTR [rsp],rax
    0x233c999: mov    rax,QWORD PTR [rdx+0x8]
    0x233c99d: mov    QWORD PTR [rsp+0x8],rax
    0x233c9a2: test   rax,rax
    0x233c9a5: je     233c9b0
    0x233c9a7: lock add QWORD PTR [rax+0x8],0x1
    0x233c9b0: mov    rdi,QWORD PTR [rdx]
    0x233c9b3: mov    rax,QWORD PTR [rdi]
    0x233c9b6: call   QWORD PTR [rax+0x28]
    0x233c9b9: mov    rdi,QWORD PTR [rax]
    0x233c9bc: mov    rax,QWORD PTR [rdi]
    0x233c9bf: call   QWORD PTR [rax+0x10]
    0x233c9c2: lea    rdi,[rsp+0x10]
    0x233c9c7: mov    rsi,rax
    0x233c9ca: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233c9cf: lea    rdi,[rsp+0x28]
    0x233c9d4: lea    rdx,[rsp+0x10]
    0x233c9d9: mov    rcx,r15
    0x233c9dc: call   1f3a3c0 <GameEffects::TextProvider::GetRequirementTextKeyByContext(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233c9e1: mov    rdx,rsp
    0x233c9e4: lea    rcx,[rsp+0x28]
    0x233c9e9: mov    rdi,rbx
    0x233c9ec: mov    rsi,r14
    0x233c9ef: call   1f135d0 <GameEffects::TextProvider::GetRequirementText(std::__1::shared_ptr<GameEffects::IRequirement>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233c9f4: lea    rdi,[rsp+0x28]
    0x233c9f9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c9fe: lea    rdi,[rsp+0x10]
    0x233ca03: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233ca08: mov    rdi,rsp
    0x233ca0b: call   1f0a290 <std::__1::shared_ptr<GameEffects::IRequirement>::~shared_ptr()@plt>
    0x233ca10: mov    rax,rbx
    0x233ca13: add    rsp,0x40
    0x233ca17: pop    rbx
    0x233ca18: pop    r14
    0x233ca1a: pop    r15
    0x233ca1c: ret
    0x233ca1d: mov    rbx,rax
    0x233ca20: lea    rdi,[rsp+0x28]
    0x233ca25: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233ca2a: jmp    233ca2f
    0x233ca2c: mov    rbx,rax
    0x233ca2f: lea    rdi,[rsp+0x10]
    0x233ca34: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233ca39: jmp    233ca3e
    0x233ca3b: mov    rbx,rax
    0x233ca3e: mov    rdi,rsp
    0x233ca41: call   1f0a290 <std::__1::shared_ptr<GameEffects::IRequirement>::~shared_ptr()@plt>
    0x233ca46: mov    rdi,rbx
    0x233ca49: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233c980);
}

} // namespace c6::modifiers
