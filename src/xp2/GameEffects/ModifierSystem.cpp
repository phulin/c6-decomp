#include "xp2/GameEffects/ModifierSystem.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x232f040
ModifierSystem::~ModifierSystem() {
    /* XP2 assembly
    0x232f040: push   rbx
    0x232f041: mov    rbx,rdi
    0x232f044: sub    rdi,0xffffffffffffff80
    0x232f048: call   1e22880 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::shared_ptr<GameEffects::IModifierDefinition>, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::shared_ptr<GameEffects::IModifierDefinition> > >, false> >::~_Hash()@plt>
    0x232f04d: lea    rdi,[rbx+0x68]
    0x232f051: call   1f780a0 <std::__1::map<int, std::__1::shared_ptr<GameEffects::IModifier>, std::__1::less<int>, std::__1::allocator<std::__1::pair<int const, std::__1::shared_ptr<GameEffects::IModifier> > > >::~map()@plt>
    0x232f056: add    rbx,0x8
    0x232f05a: mov    rdi,rbx
    0x232f05d: pop    rbx
    0x232f05e: jmp    1e03280 <GameEffects::ModifierLibrary::~ModifierLibrary()@plt>
    */
    xp2::unimplemented(0x232f040);
}

// XP2 pending 0x232ffd0
xp2::Type<"FAutoArchive"> * ModifierSystem::CreateDynamicModifier(xp2::Type<"FAutoArchiveHeader"> & archiveHeader, Serialization::IStream & archiveData) {
    /* XP2 assembly
    0x232ffd0: push   rbp
    0x232ffd1: push   r15
    0x232ffd3: push   r14
    0x232ffd5: push   r13
    0x232ffd7: push   r12
    0x232ffd9: push   rbx
    0x232ffda: sub    rsp,0x4e8
    0x232ffe1: mov    rbx,rsi
    0x232ffe4: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x232ffe9: mov    rdi,rax
    0x232ffec: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x232fff1: lea    rbp,[rsp+0x1b8]
    0x232fff9: mov    rdi,rbp
    0x232fffc: mov    rsi,rax
    0x232ffff: call   1f0e7c0 <GameEffects::Modifiers::DynamicModifier::DynamicModifier(GameEffects::Instance&, GameEffects::Modifiers::DynamicModifierDummy_t)@plt>
    0x2330004: mov    rdi,rbp
    0x2330007: call   1e03400 <GameEffects::Modifiers::DynamicModifier::GetAutoArchive()@plt>
    0x233000c: mov    rdi,rax
    0x233000f: mov    rsi,rbx
    0x2330012: call   1f9a130 <FAutoArchive::load(Serialization::IStream&)@plt>
    0x2330017: lea    rdi,[rsp+0x1b8]
    0x233001f: call   1e03400 <GameEffects::Modifiers::DynamicModifier::GetAutoArchive()@plt>
    0x2330024: mov    esi,0xffffffff
    0x2330029: mov    rdi,rax
    0x233002c: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x2330031: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2330036: mov    rdi,rax
    0x2330039: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x233003e: mov    rdi,rax
    0x2330041: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x2330046: mov    r14,rax
    0x2330049: lea    rbx,[rsp+0x1b8]
    0x2330051: mov    rdi,rbx
    0x2330054: call   1eb4c90 <GameEffects::Modifiers::DynamicModifier::GetOwner() const@plt>
    0x2330059: mov    r15,rax
    0x233005c: mov    rdi,rbx
    0x233005f: call   1e60910 <GameEffects::Modifiers::DynamicModifier::GetDefinition() const@plt>
    0x2330064: mov    rcx,QWORD PTR [rax]
    0x2330067: mov    QWORD PTR [rsp+0x28],rcx
    0x233006c: mov    rax,QWORD PTR [rax+0x8]
    0x2330070: mov    QWORD PTR [rsp+0x30],rax
    0x2330075: test   rax,rax
    0x2330078: je     2330083
    0x233007a: lock add QWORD PTR [rax+0x8],0x1
    0x2330083: lea    rdi,[rsp+0x70]
    0x2330088: lea    rsi,[rsp+0x1b8]
    0x2330090: call   1f24c80 <GameEffects::Modifiers::DynamicModifier::GetSubjects() const@plt>
    0x2330095: lea    rdi,[rsp+0x58]
    0x233009a: lea    rsi,[rsp+0x1b8]
    0x23300a2: call   1e39ce0 <GameEffects::Modifiers::DynamicModifier::GetTrackedObjects() const@plt>
    0x23300a7: lea    r12,[rsp+0x88]
    0x23300af: lea    rsi,[rsp+0x1b8]
    0x23300b7: mov    rdi,r12
    0x23300ba: call   1e40af0 <GameEffects::Modifiers::DynamicModifier::GetIgnoredObjects() const@plt>
    0x23300bf: lea    rbp,[rsp+0x1b8]
    0x23300c7: mov    rdi,rbp
    0x23300ca: call   1f22f00 <GameEffects::Modifiers::DynamicModifier::IsActivated() const@plt>
    0x23300cf: mov    r13d,eax
    0x23300d2: mov    rdi,rbp
    0x23300d5: call   1e66910 <GameEffects::Modifiers::DynamicModifier::WasActivated() const@plt>
    0x23300da: mov    ebx,eax
    0x23300dc: mov    rdi,rbp
    0x23300df: call   1ecd1a0 <GameEffects::Modifiers::DynamicModifier::GetInstanceId() const@plt>
    0x23300e4: movzx  ebp,bl
    0x23300e7: movzx  ebx,r13b
    0x23300eb: lea    rdi,[rsp+0x8]
    0x23300f0: lea    rcx,[rsp+0x28]
    0x23300f5: lea    r8,[rsp+0x70]
    0x23300fa: lea    r9,[rsp+0x58]
    0x23300ff: mov    rsi,r14
    0x2330102: mov    rdx,r15
    0x2330105: push   rax
    0x2330106: push   rbp
    0x2330107: push   rbx
    0x2330108: push   r12
    0x233010a: call   1e5b7f0 <GameEffects::ModifierSystem::AttachModifierWithState(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::shared_ptr<GameEffects::IModifierDefinition>, std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >, std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >, std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >, bool, bool, int)@plt>
    0x233010f: add    rsp,0x20
    0x2330113: lea    rdi,[rsp+0x88]
    0x233011b: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330120: lea    rdi,[rsp+0x58]
    0x2330125: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x233012a: lea    rdi,[rsp+0x70]
    0x233012f: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330134: lea    rdi,[rsp+0x28]
    0x2330139: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x233013e: cmp    DWORD PTR [rsp+0x8],0x0
    0x2330143: je     2330357
    0x2330149: mov    QWORD PTR [rsp+0x20],0x1
    0x2330152: mov    QWORD PTR [rsp+0x50],0x1
    0x233015b: lea    rdi,[rsp+0x20]
    0x2330160: lea    rsi,[rsp+0x50]
    0x2330165: call   1e786c0 <Platform::GetLoggingOptions(unsigned long&, unsigned long&)@plt>
    0x233016a: cmp    QWORD PTR [rsp+0x20],0x0
    0x2330170: je     23302b4
    0x2330176: call   1f3f790 <Platform::GetSecondsSinceEpoch()@plt>
    0x233017b: lea    rdi,[rsp+0x38]
    0x2330180: mov    rsi,rax
    0x2330183: call   1e78190 <Platform::LocalTimeFromEpoch(Platform::DateTime*, long)@plt>
    0x2330188: mov    esi,DWORD PTR [rsp+0x8]
    0x233018c: lea    rdi,[rip+0xb65f6c]        # 2e960ff <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9cf>
    0x2330193: xor    eax,eax
    0x2330195: call   1e4df20 <Platform::vscprintf_dargs(char const*, ...)@plt>
    0x233019a: mov    r12d,eax
    0x233019d: mov    ecx,DWORD PTR [rsp+0x38]
    0x23301a1: mov    r8d,DWORD PTR [rsp+0x3c]
    0x23301a6: mov    r9d,DWORD PTR [rsp+0x40]
    0x23301ab: mov    r10d,DWORD PTR [rsp+0x44]
    0x23301b0: mov    ebx,DWORD PTR [rsp+0x48]
    0x23301b4: mov    ebp,DWORD PTR [rsp+0x4c]
    0x23301b8: sub    rsp,0x8
    0x23301bc: lea    rdx,[rip+0xaccb6f]        # 2dfcd32 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x562>
    0x23301c3: lea    rdi,[rsp+0xa8]
    0x23301cb: mov    esi,0x17
    0x23301d0: mov    eax,0x0
    0x23301d5: push   rbp
    0x23301d6: push   rbx
    0x23301d7: push   r10
    0x23301d9: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x23301de: add    rsp,0x20
    0x23301e2: mov    ebx,eax
    0x23301e4: add    r12d,ebx
    0x23301e7: cmp    r12d,0x118
    0x23301ee: jb     23302eb
    0x23301f4: lea    ebx,[r12+0x1]
    0x23301f9: lea    rsi,[rip+0xb65f40]        # 2e96140 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa10>
    0x2330200: mov    edx,0x13f
    0x2330205: mov    ecx,0x3
    0x233020a: xor    r8d,r8d
    0x233020d: mov    rdi,rbx
    0x2330210: call   1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    0x2330215: mov    r14,rax
    0x2330218: lea    rsi,[rip+0xb65f21]        # 2e96140 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa10>
    0x233021f: mov    edx,0x13f
    0x2330224: mov    ecx,0x3
    0x2330229: xor    r8d,r8d
    0x233022c: mov    rdi,rbx
    0x233022f: call   1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    0x2330234: mov    r15,rax
    0x2330237: xor    esi,esi
    0x2330239: mov    rdi,r14
    0x233023c: mov    rdx,rbx
    0x233023f: call   1fa8b40 <Platform::memset(void*, int, unsigned long)@plt>
    0x2330244: xor    esi,esi
    0x2330246: mov    rdi,r15
    0x2330249: mov    rdx,rbx
    0x233024c: call   1fa8b40 <Platform::memset(void*, int, unsigned long)@plt>
    0x2330251: mov    ebx,r12d
    0x2330254: mov    ecx,DWORD PTR [rsp+0x8]
    0x2330258: lea    rdx,[rip+0xb65ea0]        # 2e960ff <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9cf>
    0x233025f: xor    eax,eax
    0x2330261: mov    rdi,r14
    0x2330264: mov    rsi,rbx
    0x2330267: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x233026c: lea    rsi,[rsp+0xa0]
    0x2330274: mov    rdi,r15
    0x2330277: mov    rdx,rbx
    0x233027a: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x233027f: mov    rdi,r15
    0x2330282: mov    rsi,r14
    0x2330285: mov    rdx,rbx
    0x2330288: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x233028d: lea    rdi,[rip+0xaccb58]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x2330294: mov    rsi,r15
    0x2330297: mov    edx,r12d
    0x233029a: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x233029f: mov    rdi,r14
    0x23302a2: call   1ecaec0 <Platform::Free(void*)@plt>
    0x23302a7: mov    rdi,r15
    0x23302aa: call   1ecaec0 <Platform::Free(void*)@plt>
    0x23302af: jmp    233034c
    0x23302b4: mov    ecx,DWORD PTR [rsp+0x8]
    0x23302b8: lea    rdx,[rip+0xb65e40]        # 2e960ff <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9cf>
    0x23302bf: lea    rdi,[rsp+0xa0]
    0x23302c7: mov    esi,0x117
    0x23302cc: xor    eax,eax
    0x23302ce: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x23302d3: lea    rdi,[rip+0xaccb12]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x23302da: lea    rsi,[rsp+0xa0]
    0x23302e2: mov    edx,eax
    0x23302e4: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x23302e9: jmp    233034c
    0x23302eb: mov    ecx,DWORD PTR [rsp+0x8]
    0x23302ef: lea    rdx,[rip+0xb65e09]        # 2e960ff <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9cf>
    0x23302f6: lea    rdi,[rsp+0x3e0]
    0x23302fe: mov    esi,0x100
    0x2330303: xor    eax,eax
    0x2330305: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x233030a: mov    ebp,0x117
    0x233030f: mov    edx,0x117
    0x2330314: sub    edx,ebx
    0x2330316: lea    rdi,[rsp+0xa0]
    0x233031e: lea    rsi,[rsp+0x3e0]
    0x2330326: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x233032b: cmp    r12d,0x117
    0x2330332: cmovb  ebp,r12d
    0x2330336: lea    rdi,[rip+0xaccaaf]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x233033d: lea    rsi,[rsp+0xa0]
    0x2330345: mov    edx,ebp
    0x2330347: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x233034c: cmp    DWORD PTR [rsp+0x8],0x0
    0x2330351: je     2330357
    0x2330353: xor    ebx,ebx
    0x2330355: jmp    2330368
    0x2330357: mov    rdi,QWORD PTR [rsp+0x10]
    0x233035c: mov    rax,QWORD PTR [rdi]
    0x233035f: call   QWORD PTR [rax+0xb8]
    0x2330365: mov    rbx,rax
    0x2330368: lea    rdi,[rsp+0x8]
    0x233036d: call   1f2f630 <GameEffects::AttachModifierResult::~AttachModifierResult()@plt>
    0x2330372: lea    rdi,[rsp+0x1b8]
    0x233037a: call   1efcbf0 <GameEffects::Modifiers::DynamicModifier::~DynamicModifier()@plt>
    0x233037f: mov    rax,rbx
    0x2330382: add    rsp,0x4e8
    0x2330389: pop    rbx
    0x233038a: pop    r12
    0x233038c: pop    r13
    0x233038e: pop    r14
    0x2330390: pop    r15
    0x2330392: pop    rbp
    0x2330393: ret
    0x2330394: jmp    23303e3
    0x2330396: jmp    23303e3
    0x2330398: jmp    23303e3
    0x233039a: jmp    23303e3
    0x233039c: jmp    23303e3
    0x233039e: jmp    23303e3
    0x23303a0: mov    rbx,rax
    0x23303a3: lea    rdi,[rsp+0x88]
    0x23303ab: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x23303b0: jmp    23303b5
    0x23303b2: mov    rbx,rax
    0x23303b5: lea    rdi,[rsp+0x58]
    0x23303ba: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x23303bf: jmp    23303c4
    0x23303c1: mov    rbx,rax
    0x23303c4: lea    rdi,[rsp+0x70]
    0x23303c9: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x23303ce: jmp    23303d3
    0x23303d0: mov    rbx,rax
    0x23303d3: lea    rdi,[rsp+0x28]
    0x23303d8: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x23303dd: jmp    23303f5
    0x23303df: jmp    23303f2
    0x23303e1: jmp    23303e3
    0x23303e3: mov    rbx,rax
    0x23303e6: lea    rdi,[rsp+0x8]
    0x23303eb: call   1f2f630 <GameEffects::AttachModifierResult::~AttachModifierResult()@plt>
    0x23303f0: jmp    23303f5
    0x23303f2: mov    rbx,rax
    0x23303f5: lea    rdi,[rsp+0x1b8]
    0x23303fd: call   1efcbf0 <GameEffects::Modifiers::DynamicModifier::~DynamicModifier()@plt>
    0x2330402: mov    rdi,rbx
    0x2330405: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x232ffd0);
}

// XP2 pending 0x23306a0
bool ModifierSystem::DestroyDynamicModifier(xp2::Type<"FAutoArchiveHeader"> & destroyArchive) {
    /* XP2 assembly
    0x23306a0: push   r14
    0x23306a2: push   rbx
    0x23306a3: sub    rsp,0x18
    0x23306a7: call   1eb8360 <FAutoArchiveHeader::GetID() const@plt>
    0x23306ac: lea    r14,[rsp+0x10]
    0x23306b1: mov    rdi,r14
    0x23306b4: mov    rsi,rax
    0x23306b7: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x23306bc: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x23306c1: mov    rdi,rax
    0x23306c4: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x23306c9: mov    rdi,rax
    0x23306cc: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x23306d1: mov    rbx,rax
    0x23306d4: mov    rdi,r14
    0x23306d7: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x23306dc: mov    rdi,rsp
    0x23306df: mov    rsi,rbx
    0x23306e2: mov    edx,eax
    0x23306e4: call   1f56720 <GameEffects::ModifierSystem::GetModifier(int) const@plt>
    0x23306e9: mov    rdi,QWORD PTR [rsp]
    0x23306ed: test   rdi,rdi
    0x23306f0: je     233071f
    0x23306f2: mov    rax,QWORD PTR [rdi]
    0x23306f5: call   QWORD PTR [rax+0xa8]
    0x23306fb: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2330700: mov    rdi,rax
    0x2330703: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x2330708: mov    rdi,rax
    0x233070b: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x2330710: mov    bl,0x1
    0x2330712: mov    rsi,rsp
    0x2330715: mov    rdi,rax
    0x2330718: call   1fb0d40 <GameEffects::ModifierSystem::ClearModifier(std::__1::shared_ptr<GameEffects::IModifier> const&)@plt>
    0x233071d: jmp    2330721
    0x233071f: xor    ebx,ebx
    0x2330721: mov    rdi,rsp
    0x2330724: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x2330729: mov    eax,ebx
    0x233072b: add    rsp,0x18
    0x233072f: pop    rbx
    0x2330730: pop    r14
    0x2330732: ret
    0x2330733: mov    rbx,rax
    0x2330736: mov    rdi,rsp
    0x2330739: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x233073e: mov    rdi,rbx
    0x2330741: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23306a0);
}

// XP2 pending 0x23307d0
void ModifierSystem::DynamicModifierDesynced(xp2::Type<"FAutoVariableBase"> * desyncedVariable) {
    /* XP2 assembly
    0x23307d0: push   rbp
    0x23307d1: push   r15
    0x23307d3: push   r14
    0x23307d5: push   r13
    0x23307d7: push   r12
    0x23307d9: push   rbx
    0x23307da: sub    rsp,0x348
    0x23307e1: mov    rax,QWORD PTR [rdi]
    0x23307e4: call   QWORD PTR [rax+0x58]
    0x23307e7: lea    rbx,[rsp+0x18]
    0x23307ec: mov    rdi,rbx
    0x23307ef: mov    rsi,rax
    0x23307f2: call   1f0ade0 <GameCore::Player::ComponentID::ComponentID(unsigned long)@plt>
    0x23307f7: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x23307fc: mov    rdi,rax
    0x23307ff: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x2330804: mov    rdi,rax
    0x2330807: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x233080c: mov    rbp,rax
    0x233080f: mov    rdi,rbx
    0x2330812: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2330817: lea    rdi,[rsp+0x8]
    0x233081c: mov    rsi,rbp
    0x233081f: mov    edx,eax
    0x2330821: call   1f56720 <GameEffects::ModifierSystem::GetModifier(int) const@plt>
    0x2330826: mov    rdi,QWORD PTR [rsp+0x8]
    0x233082b: test   rdi,rdi
    0x233082e: jne    2330a76
    0x2330834: mov    QWORD PTR [rsp+0x88],0x1
    0x2330840: mov    QWORD PTR [rsp+0xa8],0x1
    0x233084c: lea    rdi,[rsp+0x88]
    0x2330854: lea    rsi,[rsp+0xa8]
    0x233085c: call   1e786c0 <Platform::GetLoggingOptions(unsigned long&, unsigned long&)@plt>
    0x2330861: cmp    QWORD PTR [rsp+0x88],0x0
    0x233086a: je     23309c0
    0x2330870: call   1f3f790 <Platform::GetSecondsSinceEpoch()@plt>
    0x2330875: lea    rdi,[rsp+0x20]
    0x233087a: mov    rsi,rax
    0x233087d: call   1e78190 <Platform::LocalTimeFromEpoch(Platform::DateTime*, long)@plt>
    0x2330882: lea    rdi,[rsp+0x18]
    0x2330887: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x233088c: mov    ecx,eax
    0x233088e: lea    rdi,[rip+0xb65925]        # 2e961ba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa8a>
    0x2330895: xor    eax,eax
    0x2330897: mov    esi,ecx
    0x2330899: call   1e4df20 <Platform::vscprintf_dargs(char const*, ...)@plt>
    0x233089e: mov    r12d,eax
    0x23308a1: mov    ecx,DWORD PTR [rsp+0x20]
    0x23308a5: mov    r8d,DWORD PTR [rsp+0x24]
    0x23308aa: mov    r9d,DWORD PTR [rsp+0x28]
    0x23308af: mov    r10d,DWORD PTR [rsp+0x2c]
    0x23308b4: mov    ebx,DWORD PTR [rsp+0x30]
    0x23308b8: mov    ebp,DWORD PTR [rsp+0x34]
    0x23308bc: sub    rsp,0x8
    0x23308c0: lea    rdx,[rip+0xacc46b]        # 2dfcd32 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x562>
    0x23308c7: lea    rdi,[rsp+0x128]
    0x23308cf: mov    esi,0x17
    0x23308d4: mov    eax,0x0
    0x23308d9: push   rbp
    0x23308da: push   rbx
    0x23308db: push   r10
    0x23308dd: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x23308e2: add    rsp,0x20
    0x23308e6: mov    ebp,eax
    0x23308e8: add    r12d,ebp
    0x23308eb: cmp    r12d,0x118
    0x23308f2: jb     23309ff
    0x23308f8: lea    ebp,[r12+0x1]
    0x23308fd: lea    rsi,[rip+0xb6583c]        # 2e96140 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa10>
    0x2330904: mov    edx,0x15a
    0x2330909: mov    ecx,0x3
    0x233090e: xor    r8d,r8d
    0x2330911: mov    rdi,rbp
    0x2330914: call   1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    0x2330919: mov    r14,rax
    0x233091c: lea    rsi,[rip+0xb6581d]        # 2e96140 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa10>
    0x2330923: mov    edx,0x15a
    0x2330928: mov    ecx,0x3
    0x233092d: xor    r8d,r8d
    0x2330930: mov    rdi,rbp
    0x2330933: call   1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    0x2330938: mov    r15,rax
    0x233093b: xor    esi,esi
    0x233093d: mov    rdi,r14
    0x2330940: mov    rdx,rbp
    0x2330943: call   1fa8b40 <Platform::memset(void*, int, unsigned long)@plt>
    0x2330948: xor    esi,esi
    0x233094a: mov    rdi,r15
    0x233094d: mov    rdx,rbp
    0x2330950: call   1fa8b40 <Platform::memset(void*, int, unsigned long)@plt>
    0x2330955: mov    ebp,r12d
    0x2330958: lea    rdi,[rsp+0x18]
    0x233095d: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2330962: mov    ecx,eax
    0x2330964: lea    rdx,[rip+0xb6584f]        # 2e961ba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa8a>
    0x233096b: xor    eax,eax
    0x233096d: mov    rdi,r14
    0x2330970: mov    rsi,rbp
    0x2330973: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2330978: lea    rsi,[rsp+0x120]
    0x2330980: mov    rdi,r15
    0x2330983: mov    rdx,rbp
    0x2330986: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x233098b: mov    rdi,r15
    0x233098e: mov    rsi,r14
    0x2330991: mov    rdx,rbp
    0x2330994: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x2330999: lea    rdi,[rip+0xacc44c]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x23309a0: mov    rsi,r15
    0x23309a3: mov    edx,r12d
    0x23309a6: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x23309ab: mov    rdi,r14
    0x23309ae: call   1ecaec0 <Platform::Free(void*)@plt>
    0x23309b3: mov    rdi,r15
    0x23309b6: call   1ecaec0 <Platform::Free(void*)@plt>
    0x23309bb: jmp    2330a68
    0x23309c0: lea    rdi,[rsp+0x18]
    0x23309c5: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x23309ca: mov    ecx,eax
    0x23309cc: lea    rdx,[rip+0xb657e7]        # 2e961ba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa8a>
    0x23309d3: lea    rdi,[rsp+0x120]
    0x23309db: mov    esi,0x117
    0x23309e0: xor    eax,eax
    0x23309e2: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x23309e7: lea    rdi,[rip+0xacc3fe]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x23309ee: lea    rsi,[rsp+0x120]
    0x23309f6: mov    edx,eax
    0x23309f8: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x23309fd: jmp    2330a68
    0x23309ff: lea    rdi,[rsp+0x18]
    0x2330a04: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2330a09: mov    ecx,eax
    0x2330a0b: lea    rdx,[rip+0xb657a8]        # 2e961ba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa8a>
    0x2330a12: lea    rdi,[rsp+0x240]
    0x2330a1a: mov    esi,0x100
    0x2330a1f: xor    eax,eax
    0x2330a21: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2330a26: mov    ebx,0x117
    0x2330a2b: mov    edx,0x117
    0x2330a30: sub    edx,ebp
    0x2330a32: lea    rdi,[rsp+0x120]
    0x2330a3a: lea    rsi,[rsp+0x240]
    0x2330a42: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x2330a47: cmp    r12d,0x117
    0x2330a4e: cmovb  ebx,r12d
    0x2330a52: lea    rdi,[rip+0xacc393]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x2330a59: lea    rsi,[rsp+0x120]
    0x2330a61: mov    edx,ebx
    0x2330a63: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x2330a68: mov    rdi,QWORD PTR [rsp+0x8]
    0x2330a6d: test   rdi,rdi
    0x2330a70: je     2330ecf
    0x2330a76: mov    rax,QWORD PTR [rdi]
    0x2330a79: call   QWORD PTR [rax+0x28]
    0x2330a7c: mov    rcx,QWORD PTR [rax]
    0x2330a7f: mov    QWORD PTR [rsp+0x60],rcx
    0x2330a84: mov    rax,QWORD PTR [rax+0x8]
    0x2330a88: mov    QWORD PTR [rsp+0x68],rax
    0x2330a8d: test   rax,rax
    0x2330a90: je     2330a9b
    0x2330a92: lock add QWORD PTR [rax+0x8],0x1
    0x2330a9b: mov    rdi,QWORD PTR [rsp+0x8]
    0x2330aa0: mov    rax,QWORD PTR [rdi]
    0x2330aa3: call   QWORD PTR [rax+0x20]
    0x2330aa6: mov    rcx,QWORD PTR [rax]
    0x2330aa9: mov    QWORD PTR [rsp+0x40],rcx
    0x2330aae: mov    rax,QWORD PTR [rax+0x8]
    0x2330ab2: mov    QWORD PTR [rsp+0x48],rax
    0x2330ab7: test   rax,rax
    0x2330aba: je     2330ac5
    0x2330abc: lock add QWORD PTR [rax+0x8],0x1
    0x2330ac5: mov    rsi,QWORD PTR [rsp+0x8]
    0x2330aca: mov    rax,QWORD PTR [rsi]
    0x2330acd: lea    rdi,[rsp+0x20]
    0x2330ad2: call   QWORD PTR [rax+0x30]
    0x2330ad5: mov    rsi,QWORD PTR [rsp+0x8]
    0x2330ada: mov    rax,QWORD PTR [rsi]
    0x2330add: lea    rdi,[rsp+0x88]
    0x2330ae5: call   QWORD PTR [rax+0x40]
    0x2330ae8: mov    rsi,QWORD PTR [rsp+0x8]
    0x2330aed: mov    rax,QWORD PTR [rsi]
    0x2330af0: lea    rdi,[rsp+0xa8]
    0x2330af8: call   QWORD PTR [rax+0x38]
    0x2330afb: mov    rdi,QWORD PTR [rsp+0x8]
    0x2330b00: mov    rax,QWORD PTR [rdi]
    0x2330b03: call   QWORD PTR [rax+0x70]
    0x2330b06: mov    r14d,eax
    0x2330b09: mov    rdi,QWORD PTR [rsp+0x8]
    0x2330b0e: mov    rax,QWORD PTR [rdi]
    0x2330b11: call   QWORD PTR [rax+0x78]
    0x2330b14: mov    r15d,eax
    0x2330b17: mov    rdi,QWORD PTR [rsp+0x8]
    0x2330b1c: mov    rax,QWORD PTR [rdi]
    0x2330b1f: call   QWORD PTR [rax+0xa8]
    0x2330b25: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2330b2a: mov    rdi,rax
    0x2330b2d: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x2330b32: mov    rdi,rax
    0x2330b35: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x2330b3a: lea    rsi,[rsp+0x8]
    0x2330b3f: mov    rdi,rax
    0x2330b42: call   1fb0d40 <GameEffects::ModifierSystem::ClearModifier(std::__1::shared_ptr<GameEffects::IModifier> const&)@plt>
    0x2330b47: xorps  xmm0,xmm0
    0x2330b4a: movaps XMMWORD PTR [rsp+0x240],xmm0
    0x2330b52: movaps xmm1,XMMWORD PTR [rsp+0x240]
    0x2330b5a: movaps XMMWORD PTR [rsp+0x240],xmm0
    0x2330b62: movups xmm0,XMMWORD PTR [rsp+0x8]
    0x2330b67: movups XMMWORD PTR [rsp+0x120],xmm0
    0x2330b6f: movups XMMWORD PTR [rsp+0x8],xmm1
    0x2330b74: lea    rdi,[rsp+0x120]
    0x2330b7c: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x2330b81: lea    rdi,[rsp+0x240]
    0x2330b89: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x2330b8e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2330b93: mov    rdi,rax
    0x2330b96: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x2330b9b: mov    rdi,rax
    0x2330b9e: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x2330ba3: mov    r13,rax
    0x2330ba6: mov    rax,QWORD PTR [rsp+0x40]
    0x2330bab: mov    QWORD PTR [rsp+0x50],rax
    0x2330bb0: mov    rax,QWORD PTR [rsp+0x48]
    0x2330bb5: mov    QWORD PTR [rsp+0x58],rax
    0x2330bba: test   rax,rax
    0x2330bbd: je     2330bc8
    0x2330bbf: lock add QWORD PTR [rax+0x8],0x1
    0x2330bc8: lea    rdi,[rsp+0xd8]
    0x2330bd0: lea    rsi,[rsp+0x20]
    0x2330bd5: call   1e17760 <std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::vector(std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > > const&)@plt>
    0x2330bda: lea    rdi,[rsp+0xc0]
    0x2330be2: lea    rsi,[rsp+0x88]
    0x2330bea: call   1e17760 <std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::vector(std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > > const&)@plt>
    0x2330bef: lea    r12,[rsp+0x108]
    0x2330bf7: lea    rsi,[rsp+0xa8]
    0x2330bff: mov    rdi,r12
    0x2330c02: call   1e17760 <std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::vector(std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > > const&)@plt>
    0x2330c07: lea    rdi,[rsp+0x18]
    0x2330c0c: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2330c11: movzx  ebx,r15b
    0x2330c15: movzx  ebp,r14b
    0x2330c19: lea    rdi,[rsp+0xf0]
    0x2330c21: lea    rdx,[rsp+0x60]
    0x2330c26: lea    rcx,[rsp+0x50]
    0x2330c2b: lea    r8,[rsp+0xd8]
    0x2330c33: lea    r9,[rsp+0xc0]
    0x2330c3b: mov    rsi,r13
    0x2330c3e: push   rax
    0x2330c3f: push   rbx
    0x2330c40: push   rbp
    0x2330c41: push   r12
    0x2330c43: call   1e5b7f0 <GameEffects::ModifierSystem::AttachModifierWithState(std::__1::shared_ptr<GameEffects::IModifierObject> const&, std::__1::shared_ptr<GameEffects::IModifierDefinition>, std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >, std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >, std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >, bool, bool, int)@plt>
    0x2330c48: add    rsp,0x20
    0x2330c4c: lea    rdi,[rsp+0x108]
    0x2330c54: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330c59: lea    rdi,[rsp+0xc0]
    0x2330c61: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330c66: lea    rdi,[rsp+0xd8]
    0x2330c6e: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330c73: lea    rdi,[rsp+0x50]
    0x2330c78: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x2330c7d: cmp    DWORD PTR [rsp+0xf0],0x0
    0x2330c85: je     2330e8a
    0x2330c8b: mov    QWORD PTR [rsp+0x38],0x1
    0x2330c94: mov    QWORD PTR [rsp+0xa0],0x1
    0x2330ca0: lea    rdi,[rsp+0x38]
    0x2330ca5: lea    rsi,[rsp+0xa0]
    0x2330cad: call   1e786c0 <Platform::GetLoggingOptions(unsigned long&, unsigned long&)@plt>
    0x2330cb2: cmp    QWORD PTR [rsp+0x38],0x0
    0x2330cb8: je     2330dfa
    0x2330cbe: call   1f3f790 <Platform::GetSecondsSinceEpoch()@plt>
    0x2330cc3: lea    rdi,[rsp+0x70]
    0x2330cc8: mov    rsi,rax
    0x2330ccb: call   1e78190 <Platform::LocalTimeFromEpoch(Platform::DateTime*, long)@plt>
    0x2330cd0: lea    rdi,[rip+0xb65523]        # 2e961fa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaca>
    0x2330cd7: xor    eax,eax
    0x2330cd9: call   1e4df20 <Platform::vscprintf_dargs(char const*, ...)@plt>
    0x2330cde: mov    r12d,eax
    0x2330ce1: mov    ecx,DWORD PTR [rsp+0x70]
    0x2330ce5: mov    r8d,DWORD PTR [rsp+0x74]
    0x2330cea: mov    r9d,DWORD PTR [rsp+0x78]
    0x2330cef: mov    r10d,DWORD PTR [rsp+0x7c]
    0x2330cf4: mov    ebx,DWORD PTR [rsp+0x80]
    0x2330cfb: mov    ebp,DWORD PTR [rsp+0x84]
    0x2330d02: sub    rsp,0x8
    0x2330d06: lea    rdx,[rip+0xacc025]        # 2dfcd32 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x562>
    0x2330d0d: lea    rdi,[rsp+0x128]
    0x2330d15: mov    esi,0x17
    0x2330d1a: mov    eax,0x0
    0x2330d1f: push   rbp
    0x2330d20: push   rbx
    0x2330d21: push   r10
    0x2330d23: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2330d28: add    rsp,0x20
    0x2330d2c: mov    ebp,eax
    0x2330d2e: add    r12d,ebp
    0x2330d31: cmp    r12d,0x118
    0x2330d38: jb     2330e2d
    0x2330d3e: lea    ebp,[r12+0x1]
    0x2330d43: lea    rsi,[rip+0xb653f6]        # 2e96140 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa10>
    0x2330d4a: mov    edx,0x16f
    0x2330d4f: mov    ecx,0x3
    0x2330d54: xor    r8d,r8d
    0x2330d57: mov    rdi,rbp
    0x2330d5a: call   1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    0x2330d5f: mov    r14,rax
    0x2330d62: lea    rsi,[rip+0xb653d7]        # 2e96140 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa10>
    0x2330d69: mov    edx,0x16f
    0x2330d6e: mov    ecx,0x3
    0x2330d73: xor    r8d,r8d
    0x2330d76: mov    rdi,rbp
    0x2330d79: call   1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    0x2330d7e: mov    r15,rax
    0x2330d81: xor    esi,esi
    0x2330d83: mov    rdi,r14
    0x2330d86: mov    rdx,rbp
    0x2330d89: call   1fa8b40 <Platform::memset(void*, int, unsigned long)@plt>
    0x2330d8e: xor    esi,esi
    0x2330d90: mov    rdi,r15
    0x2330d93: mov    rdx,rbp
    0x2330d96: call   1fa8b40 <Platform::memset(void*, int, unsigned long)@plt>
    0x2330d9b: mov    ebp,r12d
    0x2330d9e: lea    rdx,[rip+0xb65455]        # 2e961fa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaca>
    0x2330da5: xor    eax,eax
    0x2330da7: mov    rdi,r14
    0x2330daa: mov    rsi,rbp
    0x2330dad: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2330db2: lea    rsi,[rsp+0x120]
    0x2330dba: mov    rdi,r15
    0x2330dbd: mov    rdx,rbp
    0x2330dc0: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x2330dc5: mov    rdi,r15
    0x2330dc8: mov    rsi,r14
    0x2330dcb: mov    rdx,rbp
    0x2330dce: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x2330dd3: lea    rdi,[rip+0xacc012]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x2330dda: mov    rsi,r15
    0x2330ddd: mov    edx,r12d
    0x2330de0: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x2330de5: mov    rdi,r14
    0x2330de8: call   1ecaec0 <Platform::Free(void*)@plt>
    0x2330ded: mov    rdi,r15
    0x2330df0: call   1ecaec0 <Platform::Free(void*)@plt>
    0x2330df5: jmp    2330e8a
    0x2330dfa: lea    rdx,[rip+0xb653f9]        # 2e961fa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaca>
    0x2330e01: lea    rdi,[rsp+0x120]
    0x2330e09: mov    esi,0x117
    0x2330e0e: xor    eax,eax
    0x2330e10: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2330e15: lea    rdi,[rip+0xacbfd0]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x2330e1c: lea    rsi,[rsp+0x120]
    0x2330e24: mov    edx,eax
    0x2330e26: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x2330e2b: jmp    2330e8a
    0x2330e2d: lea    rdx,[rip+0xb653c6]        # 2e961fa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xaca>
    0x2330e34: lea    rdi,[rsp+0x240]
    0x2330e3c: mov    esi,0x100
    0x2330e41: xor    eax,eax
    0x2330e43: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2330e48: mov    ebx,0x117
    0x2330e4d: mov    edx,0x117
    0x2330e52: sub    edx,ebp
    0x2330e54: lea    rdi,[rsp+0x120]
    0x2330e5c: lea    rsi,[rsp+0x240]
    0x2330e64: call   1fab100 <Platform::strncat(char*, char const*, unsigned long)@plt>
    0x2330e69: cmp    r12d,0x117
    0x2330e70: cmovb  ebx,r12d
    0x2330e74: lea    rdi,[rip+0xacbf71]        # 2dfcdec <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x61c>
    0x2330e7b: lea    rsi,[rsp+0x120]
    0x2330e83: mov    edx,ebx
    0x2330e85: call   1f33250 <Platform::LogEvent(wchar_t const*, char const*, unsigned int)@plt>
    0x2330e8a: lea    rdi,[rsp+0xf0]
    0x2330e92: call   1f2f630 <GameEffects::AttachModifierResult::~AttachModifierResult()@plt>
    0x2330e97: lea    rdi,[rsp+0xa8]
    0x2330e9f: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330ea4: lea    rdi,[rsp+0x88]
    0x2330eac: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330eb1: lea    rdi,[rsp+0x20]
    0x2330eb6: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330ebb: lea    rdi,[rsp+0x40]
    0x2330ec0: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x2330ec5: lea    rdi,[rsp+0x60]
    0x2330eca: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2330ecf: lea    rdi,[rsp+0x8]
    0x2330ed4: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x2330ed9: add    rsp,0x348
    0x2330ee0: pop    rbx
    0x2330ee1: pop    r12
    0x2330ee3: pop    r13
    0x2330ee5: pop    r14
    0x2330ee7: pop    r15
    0x2330ee9: pop    rbp
    0x2330eea: ret
    0x2330eeb: jmp    2330f62
    0x2330eed: jmp    2330f67
    0x2330eef: jmp    2330f62
    0x2330ef1: jmp    2330f62
    0x2330ef3: jmp    2330f67
    0x2330ef5: jmp    2330f67
    0x2330ef7: jmp    2330f62
    0x2330ef9: jmp    2330f62
    0x2330efb: jmp    2330f67
    0x2330efd: jmp    2330f62
    0x2330eff: jmp    2330f67
    0x2330f01: mov    rbx,rax
    0x2330f04: lea    rdi,[rsp+0x108]
    0x2330f0c: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330f11: jmp    2330f16
    0x2330f13: mov    rbx,rax
    0x2330f16: lea    rdi,[rsp+0xc0]
    0x2330f1e: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330f23: jmp    2330f28
    0x2330f25: mov    rbx,rax
    0x2330f28: lea    rdi,[rsp+0xd8]
    0x2330f30: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330f35: jmp    2330f3a
    0x2330f37: mov    rbx,rax
    0x2330f3a: lea    rdi,[rsp+0x50]
    0x2330f3f: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x2330f44: jmp    2330f7c
    0x2330f46: jmp    2330f79
    0x2330f48: jmp    2330f79
    0x2330f4a: mov    rbx,rax
    0x2330f4d: jmp    2330f89
    0x2330f4f: mov    rbx,rax
    0x2330f52: jmp    2330f96
    0x2330f54: mov    rbx,rax
    0x2330f57: jmp    2330fa0
    0x2330f59: mov    rbx,rax
    0x2330f5c: jmp    2330faa
    0x2330f5e: jmp    2330f62
    0x2330f60: jmp    2330f67
    0x2330f62: mov    rbx,rax
    0x2330f65: jmp    2330fb4
    0x2330f67: mov    rbx,rax
    0x2330f6a: lea    rdi,[rsp+0xf0]
    0x2330f72: call   1f2f630 <GameEffects::AttachModifierResult::~AttachModifierResult()@plt>
    0x2330f77: jmp    2330f7c
    0x2330f79: mov    rbx,rax
    0x2330f7c: lea    rdi,[rsp+0xa8]
    0x2330f84: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330f89: lea    rdi,[rsp+0x88]
    0x2330f91: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330f96: lea    rdi,[rsp+0x20]
    0x2330f9b: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x2330fa0: lea    rdi,[rsp+0x40]
    0x2330fa5: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x2330faa: lea    rdi,[rsp+0x60]
    0x2330faf: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2330fb4: lea    rdi,[rsp+0x8]
    0x2330fb9: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x2330fbe: mov    rdi,rbx
    0x2330fc1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23307d0);
}

} // namespace xp2::GameEffects
