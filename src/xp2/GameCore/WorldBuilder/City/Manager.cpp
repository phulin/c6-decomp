#include "xp2/GameCore/WorldBuilder/City/Manager.hpp"
#include "xp2/GameCore/Player/CityID.hpp"

namespace xp2::GameCore::WorldBuilder::City {

// XP2 pending 0x2d59590
Manager::Manager() {
    /* XP2 assembly
    0x2d59590: push   r15
    0x2d59592: push   r14
    0x2d59594: push   rbx
    0x2d59595: mov    rbx,rdi
    0x2d59598: call   1f2d1a0 <std::MSVC2012::unordered_map<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> > >::unordered_map()@plt>
    0x2d5959d: lea    r14,[rbx+0x48]
    0x2d595a1: mov    rdi,r14
    0x2d595a4: call   1f2d1a0 <std::MSVC2012::unordered_map<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> > >::unordered_map()@plt>
    0x2d595a9: lea    rdi,[rbx+0x90]
    0x2d595b0: call   1ecdc30 <GameCore::WorldBuilder::ChangedObjects::ChangedObjects()@plt>
    0x2d595b5: pop    rbx
    0x2d595b6: pop    r14
    0x2d595b8: pop    r15
    0x2d595ba: ret
    0x2d595bb: mov    r15,rax
    0x2d595be: mov    rdi,r14
    0x2d595c1: call   1e31b90 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::~_Hash()@plt>
    0x2d595c6: jmp    2d595cb
    0x2d595c8: mov    r15,rax
    0x2d595cb: mov    rdi,rbx
    0x2d595ce: call   1e31b90 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::~_Hash()@plt>
    0x2d595d3: mov    rdi,r15
    0x2d595d6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d59590);
}

// XP2 pending 0x2d595e0
Manager::~Manager() {
    /* XP2 assembly
    0x2d595e0: push   r14
    0x2d595e2: push   rbx
    0x2d595e3: push   rax
    0x2d595e4: mov    rbx,rdi
    0x2d595e7: call   1f06aa0 <GameCore::WorldBuilder::City::Manager::Uninitialize()@plt>
    0x2d595ec: lea    rdi,[rbx+0x90]
    0x2d595f3: call   1e92200 <GameCore::WorldBuilder::ChangedObjects::~ChangedObjects()@plt>
    0x2d595f8: lea    rdi,[rbx+0x48]
    0x2d595fc: call   1e31b90 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::~_Hash()@plt>
    0x2d59601: mov    rdi,rbx
    0x2d59604: add    rsp,0x8
    0x2d59608: pop    rbx
    0x2d59609: pop    r14
    0x2d5960b: jmp    1e31b90 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::~_Hash()@plt>
    0x2d59610: mov    r14,rax
    0x2d59613: lea    rdi,[rbx+0x90]
    0x2d5961a: call   1e92200 <GameCore::WorldBuilder::ChangedObjects::~ChangedObjects()@plt>
    0x2d5961f: lea    rdi,[rbx+0x48]
    0x2d59623: call   1e31b90 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::~_Hash()@plt>
    0x2d59628: mov    rdi,rbx
    0x2d5962b: call   1e31b90 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::~_Hash()@plt>
    0x2d59630: mov    rdi,r14
    0x2d59633: call   1fcd1f0 <__clang_call_terminate>
    */
    xp2::unimplemented(0x2d595e0);
}

// XP2 pending 0x2d59640
void Manager::Uninitialize() {
    /* XP2 assembly
    0x2d59640: push   rbx
    0x2d59641: mov    rbx,rdi
    0x2d59644: call   1f5fd50 <GameCore::WorldBuilder::City::Manager::ClearValueHandlers()@plt>
    0x2d59649: add    rbx,0x90
    0x2d59650: mov    rdi,rbx
    0x2d59653: pop    rbx
    0x2d59654: jmp    1f48e70 <GameCore::WorldBuilder::ChangedObjects::Clear()@plt>
    */
    xp2::unimplemented(0x2d59640);
}

// XP2 pending 0x2d59660
void Manager::Initialize() {
    /* XP2 assembly
    0x2d59660: push   rbp
    0x2d59661: push   r15
    0x2d59663: push   r14
    0x2d59665: push   rbx
    0x2d59666: push   rax
    0x2d59667: mov    rbx,rdi
    0x2d5966a: call   1f5fd50 <GameCore::WorldBuilder::City::Manager::ClearValueHandlers()@plt>
    0x2d5966f: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d59674: mov    r14d,eax
    0x2d59677: lea    rdx,[rip+0x22fb67]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d5967e: mov    edi,0x10
    0x2d59683: mov    ecx,0x2ba
    0x2d59688: mov    r8d,0x33
    0x2d5968e: xor    r9d,r9d
    0x2d59691: mov    esi,r14d
    0x2d59694: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d59699: mov    rbp,rax
    0x2d5969c: lea    r15,[rbx+0x90]
    0x2d596a3: mov    rdi,rbp
    0x2d596a6: mov    rsi,r15
    0x2d596a9: call   1e99ed0 <GameCore::WorldBuilder::City::PopulationHandler::PopulationHandler(GameCore::WorldBuilder::ChangedObjects*)@plt>
    0x2d596ae: mov    esi,0x2
    0x2d596b3: mov    edx,0x4eb5c27
    0x2d596b8: mov    rdi,rbx
    0x2d596bb: mov    rcx,rbp
    0x2d596be: call   1e0d510 <GameCore::WorldBuilder::City::Manager::RegisterValueHandler(GameCore::Player::ComponentID::Type, unsigned int, GameCore::WorldBuilder::ValueChangeHandler*)@plt>
    0x2d596c3: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d596c8: lea    rdx,[rip+0x22fb16]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d596cf: mov    edi,0x10
    0x2d596d4: mov    ecx,0x2bb
    0x2d596d9: mov    r8d,0x33
    0x2d596df: xor    r9d,r9d
    0x2d596e2: mov    esi,eax
    0x2d596e4: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d596e9: mov    rbp,rax
    0x2d596ec: mov    rdi,rbp
    0x2d596ef: mov    rsi,r15
    0x2d596f2: call   1f96ea0 <GameCore::WorldBuilder::District::PillagedHandler::PillagedHandler(GameCore::WorldBuilder::ChangedObjects*)@plt>
    0x2d596f7: mov    esi,0x3
    0x2d596fc: mov    edx,0x6e76f86b
    0x2d59701: mov    rdi,rbx
    0x2d59704: mov    rcx,rbp
    0x2d59707: add    rsp,0x8
    0x2d5970b: pop    rbx
    0x2d5970c: pop    r14
    0x2d5970e: pop    r15
    0x2d59710: pop    rbp
    0x2d59711: jmp    1e0d510 <GameCore::WorldBuilder::City::Manager::RegisterValueHandler(GameCore::Player::ComponentID::Type, unsigned int, GameCore::WorldBuilder::ValueChangeHandler*)@plt>
    0x2d59716: mov    rbx,rax
    0x2d59719: lea    rdx,[rip+0x22fac5]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d59720: mov    ecx,0x2ba
    0x2d59725: mov    r8d,0x33
    0x2d5972b: xor    r9d,r9d
    0x2d5972e: mov    rdi,rbp
    0x2d59731: mov    esi,r14d
    0x2d59734: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d59739: mov    rdi,rbx
    0x2d5973c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d59660);
}

// XP2 pending 0x2d59750
void Manager::ClearValueHandlers() {
    /* XP2 assembly
    0x2d59750: push   r15
    0x2d59752: push   r14
    0x2d59754: push   rbx
    0x2d59755: mov    r14,rdi
    0x2d59758: call   1f785f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::begin()@plt>
    0x2d5975d: mov    rbx,rax
    0x2d59760: jmp    2d59774
    0x2d59762: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d59770: mov    rbx,QWORD PTR [rbx+0x8]
    0x2d59774: mov    rdi,r14
    0x2d59777: call   1f9d8f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::end()@plt>
    0x2d5977c: cmp    rax,rbx
    0x2d5977f: je     2d59792
    0x2d59781: mov    rdi,QWORD PTR [rbx+0x18]
    0x2d59785: test   rdi,rdi
    0x2d59788: je     2d59770
    0x2d5978a: mov    rax,QWORD PTR [rdi]
    0x2d5978d: call   QWORD PTR [rax+0x28]
    0x2d59790: jmp    2d59770
    0x2d59792: lea    r15,[r14+0x48]
    0x2d59796: mov    rdi,r15
    0x2d59799: call   1f785f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::begin()@plt>
    0x2d5979e: mov    rbx,rax
    0x2d597a1: jmp    2d597b4
    0x2d597a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d597b0: mov    rbx,QWORD PTR [rbx+0x8]
    0x2d597b4: mov    rdi,r15
    0x2d597b7: call   1f9d8f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::end()@plt>
    0x2d597bc: cmp    rax,rbx
    0x2d597bf: je     2d597d2
    0x2d597c1: mov    rdi,QWORD PTR [rbx+0x18]
    0x2d597c5: test   rdi,rdi
    0x2d597c8: je     2d597b0
    0x2d597ca: mov    rax,QWORD PTR [rdi]
    0x2d597cd: call   QWORD PTR [rax+0x28]
    0x2d597d0: jmp    2d597b0
    0x2d597d2: mov    rdi,r14
    0x2d597d5: call   1ed1710 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::clear()@plt>
    0x2d597da: mov    rdi,r15
    0x2d597dd: pop    rbx
    0x2d597de: pop    r14
    0x2d597e0: pop    r15
    0x2d597e2: jmp    1ed1710 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::clear()@plt>
    */
    xp2::unimplemented(0x2d59750);
}

// XP2 pending 0x2d597f0
void Manager::RegisterValueHandler(xp2::Type<"GameCore::Player::ComponentID::Type"> eComponentType, unsigned int uiType, GameCore::WorldBuilder::ValueChangeHandler * pkHandler) {
    /* XP2 assembly
    0x2d597f0: push   r15
    0x2d597f2: push   r14
    0x2d597f4: push   rbx
    0x2d597f5: sub    rsp,0x10
    0x2d597f9: mov    r14,rcx
    0x2d597fc: mov    DWORD PTR [rsp+0xc],edx
    0x2d59800: call   1e5bbc0 <GameCore::WorldBuilder::City::Manager::GetValueHandlerMap(GameCore::Player::ComponentID::Type)@plt>
    0x2d59805: mov    rbx,rax
    0x2d59808: test   rbx,rbx
    0x2d5980b: je     2d59866
    0x2d5980d: lea    rsi,[rsp+0xc]
    0x2d59812: mov    rdi,rbx
    0x2d59815: call   1fa72c0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::find(unsigned int const&)@plt>
    0x2d5981a: mov    r15,rax
    0x2d5981d: mov    rdi,rbx
    0x2d59820: call   1f9d8f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::end()@plt>
    0x2d59825: cmp    r15,rax
    0x2d59828: je     2d59844
    0x2d5982a: mov    rdi,QWORD PTR [r15+0x18]
    0x2d5982e: test   rdi,rdi
    0x2d59831: je     2d59839
    0x2d59833: mov    rax,QWORD PTR [rdi]
    0x2d59836: call   QWORD PTR [rax+0x28]
    0x2d59839: test   r14,r14
    0x2d5983c: je     2d5985b
    0x2d5983e: mov    QWORD PTR [r15+0x18],r14
    0x2d59842: jmp    2d59849
    0x2d59844: test   r14,r14
    0x2d59847: je     2d59866
    0x2d59849: lea    rsi,[rsp+0xc]
    0x2d5984e: mov    rdi,rbx
    0x2d59851: call   1f89740 <std::MSVC2012::unordered_map<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> > >::operator[](unsigned int const&)@plt>
    0x2d59856: mov    QWORD PTR [rax],r14
    0x2d59859: jmp    2d59866
    0x2d5985b: mov    rdi,rbx
    0x2d5985e: mov    rsi,r15
    0x2d59861: call   1e99130 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::erase(std::__1::__list_const_iterator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*>, void*>)@plt>
    0x2d59866: add    rsp,0x10
    0x2d5986a: pop    rbx
    0x2d5986b: pop    r14
    0x2d5986d: pop    r15
    0x2d5986f: ret
    */
    xp2::unimplemented(0x2d597f0);
}

// XP2 pending 0x2d59870
GameCore::Player::CityID Manager::Create(GameCore::PlayerTypes eOwner, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d59870: push   rbp
    0x2d59871: push   r15
    0x2d59873: push   r14
    0x2d59875: push   rbx
    0x2d59876: sub    rsp,0x28
    0x2d5987a: mov    r15,rcx
    0x2d5987d: mov    ebx,edx
    0x2d5987f: mov    r14,rdi
    0x2d59882: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d59887: mov    rbp,rax
    0x2d5988a: mov    rdi,rbp
    0x2d5988d: mov    esi,ebx
    0x2d5988f: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d59894: test   al,al
    0x2d59896: je     2d5996a
    0x2d5989c: mov    rdi,rbp
    0x2d5989f: mov    esi,ebx
    0x2d598a1: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d598a6: mov    rdi,rax
    0x2d598a9: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x2d598ae: mov    rbx,rax
    0x2d598b1: lea    rdi,[rsp+0x8]
    0x2d598b6: call   1e4db30 <GameCore::City::InitializationParameters::InitializationParameters()@plt>
    0x2d598bb: mov    rdi,rbx
    0x2d598be: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x2d598c3: test   eax,eax
    0x2d598c5: sete   BYTE PTR [rsp+0x20]
    0x2d598ca: je     2d598d0
    0x2d598cc: xor    eax,eax
    0x2d598ce: jmp    2d598de
    0x2d598d0: mov    rdi,rbx
    0x2d598d3: call   1f5f950 <GameCore::Player::Cities::GetOriginalCapitalCity() const@plt>
    0x2d598d8: test   rax,rax
    0x2d598db: sete   al
    0x2d598de: mov    BYTE PTR [rsp+0x21],al
    0x2d598e2: mov    edx,DWORD PTR [r15]
    0x2d598e5: mov    ecx,DWORD PTR [r15+0x4]
    0x2d598e9: lea    rsi,[rsp+0x8]
    0x2d598ee: xor    r8d,r8d
    0x2d598f1: mov    rdi,rbx
    0x2d598f4: call   1eb85f0 <GameCore::Player::Cities::Create(GameCore::City::InitializationParameters const&, int, int, GameCore::City::Placement::Parameters const*)@plt>
    0x2d598f9: mov    rbx,rax
    0x2d598fc: test   rbx,rbx
    0x2d598ff: je     2d59960
    0x2d59901: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d59906: mov    r15d,eax
    0x2d59909: lea    rdx,[rip+0x22f8d5]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d59910: mov    edi,0x20
    0x2d59915: mov    ecx,0x2d4
    0x2d5991a: mov    r8d,0x33
    0x2d59920: xor    r9d,r9d
    0x2d59923: mov    esi,r15d
    0x2d59926: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d5992b: mov    rbp,rax
    0x2d5992e: mov    rdi,rbp
    0x2d59931: mov    rsi,rbx
    0x2d59934: call   1e2f0f0 <GameCore::WorldBuilder::City::CommandCreate::CommandCreate(GameCore::City::Instance*)@plt>
    0x2d59939: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d5993e: mov    rdi,rax
    0x2d59941: mov    rsi,rbp
    0x2d59944: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d59949: mov    rdi,r14
    0x2d5994c: mov    rsi,rbx
    0x2d5994f: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2d59954: lea    rdi,[rsp+0x8]
    0x2d59959: call   1eb3e30 <GameCore::City::InitializationParameters::~InitializationParameters()@plt>
    0x2d5995e: jmp    2d59972
    0x2d59960: lea    rdi,[rsp+0x8]
    0x2d59965: call   1eb3e30 <GameCore::City::InitializationParameters::~InitializationParameters()@plt>
    0x2d5996a: mov    rdi,r14
    0x2d5996d: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2d59972: mov    rax,r14
    0x2d59975: add    rsp,0x28
    0x2d59979: pop    rbx
    0x2d5997a: pop    r14
    0x2d5997c: pop    r15
    0x2d5997e: pop    rbp
    0x2d5997f: ret
    0x2d59980: mov    rbx,rax
    0x2d59983: lea    rdx,[rip+0x22f85b]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d5998a: mov    ecx,0x2d4
    0x2d5998f: mov    r8d,0x33
    0x2d59995: xor    r9d,r9d
    0x2d59998: mov    rdi,rbp
    0x2d5999b: mov    esi,r15d
    0x2d5999e: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d599a3: jmp    2d599ac
    0x2d599a5: jmp    2d599a9
    0x2d599a7: jmp    2d599a9
    0x2d599a9: mov    rbx,rax
    0x2d599ac: lea    rdi,[rsp+0x8]
    0x2d599b1: call   1eb3e30 <GameCore::City::InitializationParameters::~InitializationParameters()@plt>
    0x2d599b6: mov    rdi,rbx
    0x2d599b9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d59870);
}

// XP2 pending 0x2d599c0
void Manager::Remove(const GameCore::Player::CityID & kCity) {
    /* XP2 assembly
    0x2d599c0: push   rbp
    0x2d599c1: push   r14
    0x2d599c3: push   rbx
    0x2d599c4: mov    rbx,rsi
    0x2d599c7: mov    rdi,rbx
    0x2d599ca: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2d599cf: test   al,al
    0x2d599d1: je     2d59a3c
    0x2d599d3: mov    rdi,rbx
    0x2d599d6: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2d599db: mov    rbx,rax
    0x2d599de: test   rbx,rbx
    0x2d599e1: je     2d59a3c
    0x2d599e3: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d599e8: mov    r14d,eax
    0x2d599eb: lea    rdx,[rip+0x22f7f3]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d599f2: mov    edi,0x28
    0x2d599f7: mov    ecx,0x2e6
    0x2d599fc: mov    r8d,0x33
    0x2d59a02: xor    r9d,r9d
    0x2d59a05: mov    esi,r14d
    0x2d59a08: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d59a0d: mov    rbp,rax
    0x2d59a10: mov    rdi,rbp
    0x2d59a13: mov    rsi,rbx
    0x2d59a16: call   1e62b30 <GameCore::WorldBuilder::City::CommandRemove::CommandRemove(GameCore::City::Instance*)@plt>
    0x2d59a1b: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d59a20: mov    rdi,rax
    0x2d59a23: mov    rsi,rbp
    0x2d59a26: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d59a2b: mov    esi,0x1
    0x2d59a30: mov    rdi,rbx
    0x2d59a33: pop    rbx
    0x2d59a34: pop    r14
    0x2d59a36: pop    rbp
    0x2d59a37: jmp    1e26060 <GameCore::City::Manager::Destroy(GameCore::City::Instance*, bool)@plt>
    0x2d59a3c: pop    rbx
    0x2d59a3d: pop    r14
    0x2d59a3f: pop    rbp
    0x2d59a40: ret
    0x2d59a41: mov    rbx,rax
    0x2d59a44: lea    rdx,[rip+0x22f79a]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d59a4b: mov    ecx,0x2e6
    0x2d59a50: mov    r8d,0x33
    0x2d59a56: xor    r9d,r9d
    0x2d59a59: mov    rdi,rbp
    0x2d59a5c: mov    esi,r14d
    0x2d59a5f: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d59a64: mov    rdi,rbx
    0x2d59a67: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d599c0);
}

// XP2 pending 0x2d59a70
void Manager::RemoveAll(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d59a70: push   r15
    0x2d59a72: push   r14
    0x2d59a74: push   r12
    0x2d59a76: push   rbx
    0x2d59a77: sub    rsp,0x18
    0x2d59a7b: mov    ebx,esi
    0x2d59a7d: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d59a82: mov    rdi,rax
    0x2d59a85: mov    esi,ebx
    0x2d59a87: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d59a8c: test   al,al
    0x2d59a8e: je     2d59b85
    0x2d59a94: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d59a99: mov    rdi,rax
    0x2d59a9c: mov    esi,ebx
    0x2d59a9e: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2d59aa3: mov    rbx,rax
    0x2d59aa6: mov    rdi,rbx
    0x2d59aa9: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2d59aae: mov    rdi,rax
    0x2d59ab1: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x2d59ab6: test   eax,eax
    0x2d59ab8: je     2d59b85
    0x2d59abe: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d59ac3: mov    rdi,rax
    0x2d59ac6: call   1f6aad0 <GameCore::WorldBuilder::Manager::GetCommandManager()@plt>
    0x2d59acb: mov    rdi,rax
    0x2d59ace: call   1ecf5b0 <GameCore::WorldBuilder::Command::Manager::StartBlock()@plt>
    0x2d59ad3: mov    rdi,rbx
    0x2d59ad6: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x2d59adb: mov    rbx,rax
    0x2d59ade: mov    rdi,rbx
    0x2d59ae1: call   1fa1310 <GameCore::Player::Cities::Begin()@plt>
    0x2d59ae6: mov    QWORD PTR [rsp+0x8],rax
    0x2d59aeb: mov    rdi,rbx
    0x2d59aee: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x2d59af3: mov    QWORD PTR [rsp],rax
    0x2d59af7: lea    rdi,[rsp+0x8]
    0x2d59afc: mov    rsi,rsp
    0x2d59aff: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2d59b04: test   al,al
    0x2d59b06: je     2d59b70
    0x2d59b08: lea    r14,[rsp+0x10]
    0x2d59b0d: mov    r15,rsp
    0x2d59b10: lea    r12,[rsp+0x8]
    0x2d59b15: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d59b20: mov    rdi,rbx
    0x2d59b23: call   1fa1310 <GameCore::Player::Cities::Begin()@plt>
    0x2d59b28: mov    QWORD PTR [rsp+0x10],rax
    0x2d59b2d: mov    rdi,r14
    0x2d59b30: call   1fa9010 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x2d59b35: mov    rdi,r15
    0x2d59b38: mov    rsi,rax
    0x2d59b3b: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2d59b40: mov    rsi,r15
    0x2d59b43: call   1e62da0 <GameCore::WorldBuilder::City::Manager::Remove(GameCore::Player::CityID const&)@plt>
    0x2d59b48: mov    rdi,rbx
    0x2d59b4b: call   1fa1310 <GameCore::Player::Cities::Begin()@plt>
    0x2d59b50: mov    QWORD PTR [rsp+0x8],rax
    0x2d59b55: mov    rdi,rbx
    0x2d59b58: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x2d59b5d: mov    QWORD PTR [rsp],rax
    0x2d59b61: mov    rdi,r12
    0x2d59b64: mov    rsi,r15
    0x2d59b67: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2d59b6c: test   al,al
    0x2d59b6e: jne    2d59b20
    0x2d59b70: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d59b75: mov    rdi,rax
    0x2d59b78: call   1f6aad0 <GameCore::WorldBuilder::Manager::GetCommandManager()@plt>
    0x2d59b7d: mov    rdi,rax
    0x2d59b80: call   1f53660 <GameCore::WorldBuilder::Command::Manager::EndBlock()@plt>
    0x2d59b85: add    rsp,0x18
    0x2d59b89: pop    rbx
    0x2d59b8a: pop    r12
    0x2d59b8c: pop    r14
    0x2d59b8e: pop    r15
    0x2d59b90: ret
    */
    xp2::unimplemented(0x2d59a70);
}

// XP2 pending 0x2d59ba0
void Manager::SetCityValue(const GameCore::Player::CityID & kCity, unsigned int uiType, const char * pszName, xp2::Type<"Data::TypedVariant"> && kValue) {
    /* XP2 assembly
    0x2d59ba0: push   rbp
    0x2d59ba1: push   r15
    0x2d59ba3: push   r14
    0x2d59ba5: push   r13
    0x2d59ba7: push   r12
    0x2d59ba9: push   rbx
    0x2d59baa: sub    rsp,0x28
    0x2d59bae: mov    r13,r8
    0x2d59bb1: mov    rbp,rcx
    0x2d59bb4: mov    r14d,edx
    0x2d59bb7: mov    r15,rsi
    0x2d59bba: mov    r12,rdi
    0x2d59bbd: mov    rbx,rsp
    0x2d59bc0: mov    rdi,rbx
    0x2d59bc3: call   1e3b790 <GameCore::WorldBuilder::ValueEntry::ValueEntry()@plt>
    0x2d59bc8: mov    rdi,rbx
    0x2d59bcb: mov    rsi,rbp
    0x2d59bce: call   1f5bd50 <GameCore::WorldBuilder::ValueEntry::SetName(char const*)@plt>
    0x2d59bd3: mov    rdi,rsp
    0x2d59bd6: mov    rsi,r13
    0x2d59bd9: call   1e55a00 <GameCore::WorldBuilder::ValueEntry::SetValue(Data::TypedVariant&&)@plt>
    0x2d59bde: mov    rcx,rsp
    0x2d59be1: mov    rdi,r12
    0x2d59be4: mov    rsi,r15
    0x2d59be7: mov    edx,r14d
    0x2d59bea: call   1f37c50 <GameCore::WorldBuilder::City::Manager::SetCityValue(GameCore::Player::CityID const&, unsigned int, GameCore::WorldBuilder::ValueEntry&&)@plt>
    0x2d59bef: mov    rdi,rsp
    0x2d59bf2: call   1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d59bf7: add    rsp,0x28
    0x2d59bfb: pop    rbx
    0x2d59bfc: pop    r12
    0x2d59bfe: pop    r13
    0x2d59c00: pop    r14
    0x2d59c02: pop    r15
    0x2d59c04: pop    rbp
    0x2d59c05: ret
    0x2d59c06: mov    rbx,rax
    0x2d59c09: mov    rdi,rsp
    0x2d59c0c: call   1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d59c11: mov    rdi,rbx
    0x2d59c14: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d59ba0);
}

// XP2 pending 0x2d59c20
void Manager::SetCityValue(const GameCore::Player::CityID & kCity, unsigned int uiType, GameCore::WorldBuilder::ValueEntry && kValue) {
    /* XP2 assembly
    0x2d59c20: push   rbp
    0x2d59c21: push   r15
    0x2d59c23: push   r14
    0x2d59c25: push   rbx
    0x2d59c26: push   rax
    0x2d59c27: mov    r14,rcx
    0x2d59c2a: mov    r15d,edx
    0x2d59c2d: mov    rbx,rsi
    0x2d59c30: mov    rbp,rdi
    0x2d59c33: mov    rdi,rbx
    0x2d59c36: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x2d59c3b: test   rax,rax
    0x2d59c3e: je     2d59c75
    0x2d59c40: mov    esi,0x2
    0x2d59c45: mov    rdi,rbp
    0x2d59c48: mov    edx,r15d
    0x2d59c4b: call   1f6b7d0 <GameCore::WorldBuilder::City::Manager::FindValueHandler(GameCore::Player::ComponentID::Type, unsigned int)@plt>
    0x2d59c50: test   rax,rax
    0x2d59c53: je     2d59c75
    0x2d59c55: mov    rcx,QWORD PTR [rax]
    0x2d59c58: mov    r8,QWORD PTR [rcx+0x38]
    0x2d59c5c: mov    rdi,rax
    0x2d59c5f: mov    rsi,rbx
    0x2d59c62: mov    edx,r15d
    0x2d59c65: mov    rcx,r14
    0x2d59c68: add    rsp,0x8
    0x2d59c6c: pop    rbx
    0x2d59c6d: pop    r14
    0x2d59c6f: pop    r15
    0x2d59c71: pop    rbp
    0x2d59c72: jmp    r8
    0x2d59c75: add    rsp,0x8
    0x2d59c79: pop    rbx
    0x2d59c7a: pop    r14
    0x2d59c7c: pop    r15
    0x2d59c7e: pop    rbp
    0x2d59c7f: ret
    */
    xp2::unimplemented(0x2d59c20);
}

// XP2 pending 0x2d59c80
GameCore::WorldBuilder::ValueChangeHandler * Manager::FindValueHandler(xp2::Type<"GameCore::Player::ComponentID::Type"> eComponentType, unsigned int uiType) {
    /* XP2 assembly
    0x2d59c80: push   r14
    0x2d59c82: push   rbx
    0x2d59c83: push   rax
    0x2d59c84: mov    DWORD PTR [rsp+0x4],edx
    0x2d59c88: call   1e5bbc0 <GameCore::WorldBuilder::City::Manager::GetValueHandlerMap(GameCore::Player::ComponentID::Type)@plt>
    0x2d59c8d: mov    rbx,rax
    0x2d59c90: test   rbx,rbx
    0x2d59c93: je     2d59cb8
    0x2d59c95: lea    rsi,[rsp+0x4]
    0x2d59c9a: mov    rdi,rbx
    0x2d59c9d: call   1fa72c0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::find(unsigned int const&)@plt>
    0x2d59ca2: mov    r14,rax
    0x2d59ca5: mov    rdi,rbx
    0x2d59ca8: call   1f9d8f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::end()@plt>
    0x2d59cad: cmp    r14,rax
    0x2d59cb0: je     2d59cb8
    0x2d59cb2: mov    rax,QWORD PTR [r14+0x18]
    0x2d59cb6: jmp    2d59cba
    0x2d59cb8: xor    eax,eax
    0x2d59cba: add    rsp,0x8
    0x2d59cbe: pop    rbx
    0x2d59cbf: pop    r14
    0x2d59cc1: ret
    */
    xp2::unimplemented(0x2d59c80);
}

// XP2 pending 0x2d59cd0
const GameCore::WorldBuilder::ValueEntry & Manager::GetCityValue(const GameCore::Player::CityID & kCity, unsigned int uiType) {
    /* XP2 assembly
    0x2d59cd0: push   r14
    0x2d59cd2: push   rbx
    0x2d59cd3: push   rax
    0x2d59cd4: mov    ebx,edx
    0x2d59cd6: mov    r14,rsi
    0x2d59cd9: mov    esi,0x2
    0x2d59cde: call   1f6b7d0 <GameCore::WorldBuilder::City::Manager::FindValueHandler(GameCore::Player::ComponentID::Type, unsigned int)@plt>
    0x2d59ce3: test   rax,rax
    0x2d59ce6: je     2d59cfb
    0x2d59ce8: mov    r8,QWORD PTR [rax]
    0x2d59ceb: xor    ecx,ecx
    0x2d59ced: mov    rdi,rax
    0x2d59cf0: mov    rsi,r14
    0x2d59cf3: mov    edx,ebx
    0x2d59cf5: call   QWORD PTR [r8+0x40]
    0x2d59cf9: jmp    2d59d02
    0x2d59cfb: lea    rax,[rip+0xeadd0e]        # 3c07a10 <GameCore::WorldBuilder::City::ms_kEmptyValueEntry>
    0x2d59d02: add    rsp,0x8
    0x2d59d06: pop    rbx
    0x2d59d07: pop    r14
    0x2d59d09: ret
    */
    xp2::unimplemented(0x2d59cd0);
}

// XP2 pending 0x2d59d10
const GameCore::WorldBuilder::ValueEntry & Manager::GetCityValue(const GameCore::Player::CityID & kCity, unsigned int uiType, const char * pszName) {
    /* XP2 assembly
    0x2d59d10: push   rbp
    0x2d59d11: push   r15
    0x2d59d13: push   r14
    0x2d59d15: push   rbx
    0x2d59d16: push   rax
    0x2d59d17: mov    r14,rcx
    0x2d59d1a: mov    ebp,edx
    0x2d59d1c: mov    r15,rsi
    0x2d59d1f: mov    esi,0x2
    0x2d59d24: call   1f6b7d0 <GameCore::WorldBuilder::City::Manager::FindValueHandler(GameCore::Player::ComponentID::Type, unsigned int)@plt>
    0x2d59d29: test   rax,rax
    0x2d59d2c: je     2d59d41
    0x2d59d2e: mov    rbx,QWORD PTR [rax]
    0x2d59d31: mov    rdi,rax
    0x2d59d34: mov    rsi,r15
    0x2d59d37: mov    edx,ebp
    0x2d59d39: mov    rcx,r14
    0x2d59d3c: call   QWORD PTR [rbx+0x40]
    0x2d59d3f: jmp    2d59d48
    0x2d59d41: lea    rax,[rip+0xeadcc8]        # 3c07a10 <GameCore::WorldBuilder::City::ms_kEmptyValueEntry>
    0x2d59d48: add    rsp,0x8
    0x2d59d4c: pop    rbx
    0x2d59d4d: pop    r14
    0x2d59d4f: pop    r15
    0x2d59d51: pop    rbp
    0x2d59d52: ret
    */
    xp2::unimplemented(0x2d59d10);
}

// XP2 pending 0x2d59d60
void Manager::SetDistrictValue(const GameCore::Player::DistrictID & kDistrict, unsigned int uiType, const char * pszName, xp2::Type<"Data::TypedVariant"> && kValue) {
    /* XP2 assembly
    0x2d59d60: push   rbp
    0x2d59d61: push   r15
    0x2d59d63: push   r14
    0x2d59d65: push   r13
    0x2d59d67: push   r12
    0x2d59d69: push   rbx
    0x2d59d6a: sub    rsp,0x28
    0x2d59d6e: mov    r13,r8
    0x2d59d71: mov    rbp,rcx
    0x2d59d74: mov    r14d,edx
    0x2d59d77: mov    r15,rsi
    0x2d59d7a: mov    r12,rdi
    0x2d59d7d: mov    rbx,rsp
    0x2d59d80: mov    rdi,rbx
    0x2d59d83: call   1e3b790 <GameCore::WorldBuilder::ValueEntry::ValueEntry()@plt>
    0x2d59d88: mov    rdi,rbx
    0x2d59d8b: mov    rsi,rbp
    0x2d59d8e: call   1f5bd50 <GameCore::WorldBuilder::ValueEntry::SetName(char const*)@plt>
    0x2d59d93: mov    rdi,rsp
    0x2d59d96: mov    rsi,r13
    0x2d59d99: call   1e55a00 <GameCore::WorldBuilder::ValueEntry::SetValue(Data::TypedVariant&&)@plt>
    0x2d59d9e: mov    rcx,rsp
    0x2d59da1: mov    rdi,r12
    0x2d59da4: mov    rsi,r15
    0x2d59da7: mov    edx,r14d
    0x2d59daa: call   1e30600 <GameCore::WorldBuilder::City::Manager::SetDistrictValue(GameCore::Player::DistrictID const&, unsigned int, GameCore::WorldBuilder::ValueEntry&&)@plt>
    0x2d59daf: mov    rdi,rsp
    0x2d59db2: call   1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d59db7: add    rsp,0x28
    0x2d59dbb: pop    rbx
    0x2d59dbc: pop    r12
    0x2d59dbe: pop    r13
    0x2d59dc0: pop    r14
    0x2d59dc2: pop    r15
    0x2d59dc4: pop    rbp
    0x2d59dc5: ret
    0x2d59dc6: mov    rbx,rax
    0x2d59dc9: mov    rdi,rsp
    0x2d59dcc: call   1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d59dd1: mov    rdi,rbx
    0x2d59dd4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d59d60);
}

// XP2 pending 0x2d59de0
void Manager::SetDistrictValue(const GameCore::Player::DistrictID & kDistrict, unsigned int uiType, GameCore::WorldBuilder::ValueEntry && kValue) {
    /* XP2 assembly
    0x2d59de0: push   rbp
    0x2d59de1: push   r15
    0x2d59de3: push   r14
    0x2d59de5: push   rbx
    0x2d59de6: push   rax
    0x2d59de7: mov    r14,rcx
    0x2d59dea: mov    r15d,edx
    0x2d59ded: mov    rbx,rsi
    0x2d59df0: mov    rbp,rdi
    0x2d59df3: mov    rdi,rbx
    0x2d59df6: call   1e5fb60 <GameCore::City::CManager::EditDistrict(GameCore::Player::ComponentID const&)@plt>
    0x2d59dfb: test   rax,rax
    0x2d59dfe: je     2d59e35
    0x2d59e00: mov    esi,0x3
    0x2d59e05: mov    rdi,rbp
    0x2d59e08: mov    edx,r15d
    0x2d59e0b: call   1f6b7d0 <GameCore::WorldBuilder::City::Manager::FindValueHandler(GameCore::Player::ComponentID::Type, unsigned int)@plt>
    0x2d59e10: test   rax,rax
    0x2d59e13: je     2d59e35
    0x2d59e15: mov    rcx,QWORD PTR [rax]
    0x2d59e18: mov    r8,QWORD PTR [rcx+0x38]
    0x2d59e1c: mov    rdi,rax
    0x2d59e1f: mov    rsi,rbx
    0x2d59e22: mov    edx,r15d
    0x2d59e25: mov    rcx,r14
    0x2d59e28: add    rsp,0x8
    0x2d59e2c: pop    rbx
    0x2d59e2d: pop    r14
    0x2d59e2f: pop    r15
    0x2d59e31: pop    rbp
    0x2d59e32: jmp    r8
    0x2d59e35: add    rsp,0x8
    0x2d59e39: pop    rbx
    0x2d59e3a: pop    r14
    0x2d59e3c: pop    r15
    0x2d59e3e: pop    rbp
    0x2d59e3f: ret
    */
    xp2::unimplemented(0x2d59de0);
}

// XP2 pending 0x2d59e40
const GameCore::WorldBuilder::ValueEntry & Manager::GetDistrictValue(const GameCore::Player::DistrictID & kDistrict, unsigned int uiType) {
    /* XP2 assembly
    0x2d59e40: push   r14
    0x2d59e42: push   rbx
    0x2d59e43: push   rax
    0x2d59e44: mov    ebx,edx
    0x2d59e46: mov    r14,rsi
    0x2d59e49: mov    esi,0x3
    0x2d59e4e: call   1f6b7d0 <GameCore::WorldBuilder::City::Manager::FindValueHandler(GameCore::Player::ComponentID::Type, unsigned int)@plt>
    0x2d59e53: test   rax,rax
    0x2d59e56: je     2d59e6b
    0x2d59e58: mov    r8,QWORD PTR [rax]
    0x2d59e5b: xor    ecx,ecx
    0x2d59e5d: mov    rdi,rax
    0x2d59e60: mov    rsi,r14
    0x2d59e63: mov    edx,ebx
    0x2d59e65: call   QWORD PTR [r8+0x40]
    0x2d59e69: jmp    2d59e72
    0x2d59e6b: lea    rax,[rip+0xeadb9e]        # 3c07a10 <GameCore::WorldBuilder::City::ms_kEmptyValueEntry>
    0x2d59e72: add    rsp,0x8
    0x2d59e76: pop    rbx
    0x2d59e77: pop    r14
    0x2d59e79: ret
    */
    xp2::unimplemented(0x2d59e40);
}

// XP2 pending 0x2d59e80
const GameCore::WorldBuilder::ValueEntry & Manager::GetDistrictValue(const GameCore::Player::DistrictID & kDistrict, unsigned int uiType, const char * pszName) {
    /* XP2 assembly
    0x2d59e80: push   rbp
    0x2d59e81: push   r15
    0x2d59e83: push   r14
    0x2d59e85: push   rbx
    0x2d59e86: push   rax
    0x2d59e87: mov    r14,rcx
    0x2d59e8a: mov    ebp,edx
    0x2d59e8c: mov    r15,rsi
    0x2d59e8f: mov    esi,0x3
    0x2d59e94: call   1f6b7d0 <GameCore::WorldBuilder::City::Manager::FindValueHandler(GameCore::Player::ComponentID::Type, unsigned int)@plt>
    0x2d59e99: test   rax,rax
    0x2d59e9c: je     2d59eb1
    0x2d59e9e: mov    rbx,QWORD PTR [rax]
    0x2d59ea1: mov    rdi,rax
    0x2d59ea4: mov    rsi,r15
    0x2d59ea7: mov    edx,ebp
    0x2d59ea9: mov    rcx,r14
    0x2d59eac: call   QWORD PTR [rbx+0x40]
    0x2d59eaf: jmp    2d59eb8
    0x2d59eb1: lea    rax,[rip+0xeadb58]        # 3c07a10 <GameCore::WorldBuilder::City::ms_kEmptyValueEntry>
    0x2d59eb8: add    rsp,0x8
    0x2d59ebc: pop    rbx
    0x2d59ebd: pop    r14
    0x2d59ebf: pop    r15
    0x2d59ec1: pop    rbp
    0x2d59ec2: ret
    */
    xp2::unimplemented(0x2d59e80);
}

// XP2 pending 0x2d59ed0
void Manager::SetPlotOwner(const GameCore::PlotCoord & kLocation, const GameCore::Player::CityID & kCity) {
    /* XP2 assembly
    0x2d59ed0: push   rbp
    0x2d59ed1: push   r15
    0x2d59ed3: push   r14
    0x2d59ed5: push   rbx
    0x2d59ed6: sub    rsp,0x18
    0x2d59eda: mov    r14,rdx
    0x2d59edd: mov    rbx,rsi
    0x2d59ee0: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d59ee5: mov    rcx,QWORD PTR [rax]
    0x2d59ee8: mov    rdi,rax
    0x2d59eeb: mov    rsi,rbx
    0x2d59eee: call   QWORD PTR [rcx+0x70]
    0x2d59ef1: mov    rbx,rax
    0x2d59ef4: test   rbx,rbx
    0x2d59ef7: je     2d59fd1
    0x2d59efd: mov    rax,QWORD PTR [rbx]
    0x2d59f00: mov    rdi,rbx
    0x2d59f03: call   QWORD PTR [rax+0x38]
    0x2d59f06: mov    rdi,rsp
    0x2d59f09: mov    rsi,rax
    0x2d59f0c: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2d59f11: mov    rax,QWORD PTR [rbx]
    0x2d59f14: mov    rdi,rbx
    0x2d59f17: call   QWORD PTR [rax+0x38]
    0x2d59f1a: mov    rdi,rax
    0x2d59f1d: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x2d59f22: cmp    eax,0xffffffff
    0x2d59f25: jne    2d59fd1
    0x2d59f2b: mov    rdi,r14
    0x2d59f2e: call   1ed5670 <GameCore::Player::ComponentID::GetPlayer() const@plt>
    0x2d59f33: cmp    eax,0xffffffff
    0x2d59f36: je     2d59f58
    0x2d59f38: mov    rdi,r14
    0x2d59f3b: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d59f40: test   rax,rax
    0x2d59f43: je     2d59fd1
    0x2d59f49: mov    rdi,rsp
    0x2d59f4c: mov    rsi,r14
    0x2d59f4f: call   1fa6cc0 <GameCore::Player::ComponentID::operator!=(GameCore::Player::ComponentID const&) const@plt>
    0x2d59f54: test   al,al
    0x2d59f56: je     2d59fd1
    0x2d59f58: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d59f5d: mov    r15d,eax
    0x2d59f60: lea    rdx,[rip+0x22f27e]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d59f67: mov    edi,0x20
    0x2d59f6c: mov    ecx,0x381
    0x2d59f71: mov    r8d,0x33
    0x2d59f77: xor    r9d,r9d
    0x2d59f7a: mov    esi,r15d
    0x2d59f7d: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d59f82: mov    rbp,rax
    0x2d59f85: lea    rdi,[rsp+0x10]
    0x2d59f8a: mov    rsi,rsp
    0x2d59f8d: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2d59f92: lea    rdi,[rsp+0x8]
    0x2d59f97: mov    rsi,r14
    0x2d59f9a: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2d59f9f: lea    rsi,[rsp+0x10]
    0x2d59fa4: lea    rdx,[rsp+0x8]
    0x2d59fa9: mov    rdi,rbp
    0x2d59fac: mov    rcx,rbx
    0x2d59faf: call   1f38f10 <GameCore::WorldBuilder::City::CommandSetPlotOwner::CommandSetPlotOwner(GameCore::Player::CityID, GameCore::Player::CityID, GameCore::Map::Plot::Instance*)@plt>
    0x2d59fb4: mov    esi,0x1
    0x2d59fb9: mov    rdi,rbp
    0x2d59fbc: call   1e6ea60 <GameCore::WorldBuilder::City::CommandSetPlotOwner::Apply(GameCore::WorldBuilder::Command::ApplyTypes)@plt>
    0x2d59fc1: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d59fc6: mov    rdi,rax
    0x2d59fc9: mov    rsi,rbp
    0x2d59fcc: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d59fd1: add    rsp,0x18
    0x2d59fd5: pop    rbx
    0x2d59fd6: pop    r14
    0x2d59fd8: pop    r15
    0x2d59fda: pop    rbp
    0x2d59fdb: ret
    0x2d59fdc: mov    rbx,rax
    0x2d59fdf: lea    rdx,[rip+0x22f1ff]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d59fe6: mov    ecx,0x381
    0x2d59feb: mov    r8d,0x33
    0x2d59ff1: xor    r9d,r9d
    0x2d59ff4: mov    rdi,rbp
    0x2d59ff7: mov    esi,r15d
    0x2d59ffa: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d59fff: mov    rdi,rbx
    0x2d5a002: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d59ed0);
}

// XP2 pending 0x2d5a010
bool Manager::CreateBuilding(const GameCore::Player::CityID & kCity, GameCore::BuildingTypes eBuilding, unsigned int uiConstructionPercent, const GameCore::PlotCoord & kLocation, xp2::Type<"GameCore::Requirements::Results"> * pkResult) {
    /* XP2 assembly
    0x2d5a010: push   rbp
    0x2d5a011: push   r15
    0x2d5a013: push   r14
    0x2d5a015: push   r13
    0x2d5a017: push   r12
    0x2d5a019: push   rbx
    0x2d5a01a: sub    rsp,0x18
    0x2d5a01e: mov    r14,r9
    0x2d5a021: mov    rbp,r8
    0x2d5a024: mov    r12d,ecx
    0x2d5a027: mov    r15d,edx
    0x2d5a02a: mov    rbx,rsi
    0x2d5a02d: mov    rdi,rbx
    0x2d5a030: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d5a035: test   rax,rax
    0x2d5a038: je     2d5a0ed
    0x2d5a03e: mov    edi,r15d
    0x2d5a041: call   1fb6db0 <GameCore::Types::GetIndex(GameCore::BuildingTypes)@plt>
    0x2d5a046: cmp    eax,0xffffffff
    0x2d5a049: je     2d5a0ed
    0x2d5a04f: mov    QWORD PTR [rsp+0x8],rbp
    0x2d5a054: mov    QWORD PTR [rsp],r14
    0x2d5a058: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d5a05d: mov    ebp,eax
    0x2d5a05f: lea    rdx,[rip+0x22f17f]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d5a066: mov    edi,0x20
    0x2d5a06b: mov    ecx,0x390
    0x2d5a070: mov    r8d,0x33
    0x2d5a076: xor    r9d,r9d
    0x2d5a079: mov    esi,ebp
    0x2d5a07b: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d5a080: mov    r13,rax
    0x2d5a083: mov    rdi,r13
    0x2d5a086: call   1ea0970 <GameCore::WorldBuilder::City::CommandCreateBuilding::CommandCreateBuilding()@plt>
    0x2d5a08b: lea    r14,[rsp+0x10]
    0x2d5a090: mov    rdi,r14
    0x2d5a093: mov    rsi,rbx
    0x2d5a096: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2d5a09b: mov    rdi,r13
    0x2d5a09e: mov    rsi,r14
    0x2d5a0a1: mov    edx,r15d
    0x2d5a0a4: mov    ecx,r12d
    0x2d5a0a7: mov    r8,QWORD PTR [rsp+0x8]
    0x2d5a0ac: call   1f809c0 <GameCore::WorldBuilder::City::CommandCreateBuilding::Initialize(GameCore::Player::CityID, GameCore::BuildingTypes, unsigned int, GameCore::PlotCoord const&)@plt>
    0x2d5a0b1: test   al,al
    0x2d5a0b3: je     2d5a0de
    0x2d5a0b5: mov    esi,0x1
    0x2d5a0ba: mov    rdi,r13
    0x2d5a0bd: mov    rdx,QWORD PTR [rsp]
    0x2d5a0c1: call   1e970a0 <GameCore::WorldBuilder::City::CommandCreateBuilding::Apply(GameCore::WorldBuilder::Command::ApplyTypes, GameCore::Requirements::Results&)@plt>
    0x2d5a0c6: test   al,al
    0x2d5a0c8: je     2d5a0de
    0x2d5a0ca: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d5a0cf: mov    rdi,rax
    0x2d5a0d2: mov    rsi,r13
    0x2d5a0d5: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d5a0da: mov    al,0x1
    0x2d5a0dc: jmp    2d5a0ef
    0x2d5a0de: test   r13,r13
    0x2d5a0e1: je     2d5a0ed
    0x2d5a0e3: mov    rax,QWORD PTR [r13+0x0]
    0x2d5a0e7: mov    rdi,r13
    0x2d5a0ea: call   QWORD PTR [rax+0x8]
    0x2d5a0ed: xor    eax,eax
    0x2d5a0ef: add    rsp,0x18
    0x2d5a0f3: pop    rbx
    0x2d5a0f4: pop    r12
    0x2d5a0f6: pop    r13
    0x2d5a0f8: pop    r14
    0x2d5a0fa: pop    r15
    0x2d5a0fc: pop    rbp
    0x2d5a0fd: ret
    0x2d5a0fe: mov    rbx,rax
    0x2d5a101: lea    rdx,[rip+0x22f0dd]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d5a108: mov    ecx,0x390
    0x2d5a10d: mov    r8d,0x33
    0x2d5a113: xor    r9d,r9d
    0x2d5a116: mov    rdi,r13
    0x2d5a119: mov    esi,ebp
    0x2d5a11b: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d5a120: mov    rdi,rbx
    0x2d5a123: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d5a010);
}

// XP2 pending 0x2d5a130
bool Manager::RemoveBuilding(const GameCore::Player::CityID & kCity, GameCore::BuildingTypes eBuilding) {
    /* XP2 assembly
    0x2d5a130: push   rbp
    0x2d5a131: push   r15
    0x2d5a133: push   r14
    0x2d5a135: push   rbx
    0x2d5a136: push   rax
    0x2d5a137: mov    ebp,edx
    0x2d5a139: mov    rbx,rsi
    0x2d5a13c: mov    rdi,rbx
    0x2d5a13f: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d5a144: test   rax,rax
    0x2d5a147: je     2d5a1e4
    0x2d5a14d: mov    edi,ebp
    0x2d5a14f: call   1fb6db0 <GameCore::Types::GetIndex(GameCore::BuildingTypes)@plt>
    0x2d5a154: cmp    eax,0xffffffff
    0x2d5a157: je     2d5a1e4
    0x2d5a15d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d5a162: mov    r15d,eax
    0x2d5a165: lea    rdx,[rip+0x22f079]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d5a16c: mov    edi,0x20
    0x2d5a171: mov    ecx,0x3a9
    0x2d5a176: mov    r8d,0x33
    0x2d5a17c: xor    r9d,r9d
    0x2d5a17f: mov    esi,r15d
    0x2d5a182: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d5a187: mov    r14,rax
    0x2d5a18a: mov    rdi,r14
    0x2d5a18d: call   1f28840 <GameCore::WorldBuilder::City::CommandRemoveBuilding::CommandRemoveBuilding()@plt>
    0x2d5a192: mov    r15,rsp
    0x2d5a195: mov    rdi,r15
    0x2d5a198: mov    rsi,rbx
    0x2d5a19b: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2d5a1a0: mov    rdi,r14
    0x2d5a1a3: mov    rsi,r15
    0x2d5a1a6: mov    edx,ebp
    0x2d5a1a8: call   1edc770 <GameCore::WorldBuilder::City::CommandRemoveBuilding::Initialize(GameCore::Player::CityID, GameCore::BuildingTypes)@plt>
    0x2d5a1ad: test   al,al
    0x2d5a1af: je     2d5a1d6
    0x2d5a1b1: mov    esi,0x1
    0x2d5a1b6: mov    rdi,r14
    0x2d5a1b9: call   1e8e210 <GameCore::WorldBuilder::City::CommandRemoveBuilding::Apply(GameCore::WorldBuilder::Command::ApplyTypes)@plt>
    0x2d5a1be: test   al,al
    0x2d5a1c0: je     2d5a1d6
    0x2d5a1c2: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d5a1c7: mov    rdi,rax
    0x2d5a1ca: mov    rsi,r14
    0x2d5a1cd: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d5a1d2: mov    al,0x1
    0x2d5a1d4: jmp    2d5a1e6
    0x2d5a1d6: test   r14,r14
    0x2d5a1d9: je     2d5a1e4
    0x2d5a1db: mov    rax,QWORD PTR [r14]
    0x2d5a1de: mov    rdi,r14
    0x2d5a1e1: call   QWORD PTR [rax+0x8]
    0x2d5a1e4: xor    eax,eax
    0x2d5a1e6: add    rsp,0x8
    0x2d5a1ea: pop    rbx
    0x2d5a1eb: pop    r14
    0x2d5a1ed: pop    r15
    0x2d5a1ef: pop    rbp
    0x2d5a1f0: ret
    0x2d5a1f1: mov    rbx,rax
    0x2d5a1f4: lea    rdx,[rip+0x22efea]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d5a1fb: mov    ecx,0x3a9
    0x2d5a200: mov    r8d,0x33
    0x2d5a206: xor    r9d,r9d
    0x2d5a209: mov    rdi,r14
    0x2d5a20c: mov    esi,r15d
    0x2d5a20f: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d5a214: mov    rdi,rbx
    0x2d5a217: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d5a130);
}

// XP2 pending 0x2d5a220
bool Manager::RemoveAllBuildings(const GameCore::Player::CityID & kOwningCity) {
    /* XP2 assembly
    0x2d5a220: xor    eax,eax
    0x2d5a222: ret
    */
    xp2::unimplemented(0x2d5a220);
}

// XP2 pending 0x2d5a230
bool Manager::CreateDistrict(const GameCore::Player::CityID & kCity, GameCore::DistrictTypes eDistrict, unsigned int uiConstructionPercent, const GameCore::PlotCoord & kLocation, xp2::Type<"GameCore::Requirements::Results"> * pkResult) {
    /* XP2 assembly
    0x2d5a230: push   rbp
    0x2d5a231: push   r15
    0x2d5a233: push   r14
    0x2d5a235: push   r13
    0x2d5a237: push   r12
    0x2d5a239: push   rbx
    0x2d5a23a: sub    rsp,0x18
    0x2d5a23e: mov    r14,r9
    0x2d5a241: mov    rbp,r8
    0x2d5a244: mov    r12d,ecx
    0x2d5a247: mov    r15d,edx
    0x2d5a24a: mov    rbx,rsi
    0x2d5a24d: mov    rdi,rbx
    0x2d5a250: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d5a255: test   rax,rax
    0x2d5a258: je     2d5a30d
    0x2d5a25e: mov    edi,r15d
    0x2d5a261: call   1e28220 <GameCore::Types::GetIndex(GameCore::DistrictTypes)@plt>
    0x2d5a266: cmp    eax,0xffffffff
    0x2d5a269: je     2d5a30d
    0x2d5a26f: mov    QWORD PTR [rsp+0x8],rbp
    0x2d5a274: mov    QWORD PTR [rsp],r14
    0x2d5a278: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d5a27d: mov    ebp,eax
    0x2d5a27f: lea    rdx,[rip+0x22ef5f]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d5a286: mov    edi,0x20
    0x2d5a28b: mov    ecx,0x3c8
    0x2d5a290: mov    r8d,0x33
    0x2d5a296: xor    r9d,r9d
    0x2d5a299: mov    esi,ebp
    0x2d5a29b: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d5a2a0: mov    r13,rax
    0x2d5a2a3: mov    rdi,r13
    0x2d5a2a6: call   1e66490 <GameCore::WorldBuilder::City::CommandCreateDistrict::CommandCreateDistrict()@plt>
    0x2d5a2ab: lea    r14,[rsp+0x10]
    0x2d5a2b0: mov    rdi,r14
    0x2d5a2b3: mov    rsi,rbx
    0x2d5a2b6: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2d5a2bb: mov    rdi,r13
    0x2d5a2be: mov    rsi,r14
    0x2d5a2c1: mov    edx,r15d
    0x2d5a2c4: mov    ecx,r12d
    0x2d5a2c7: mov    r8,QWORD PTR [rsp+0x8]
    0x2d5a2cc: call   1efe150 <GameCore::WorldBuilder::City::CommandCreateDistrict::Initialize(GameCore::Player::CityID, GameCore::DistrictTypes, unsigned int, GameCore::PlotCoord const&)@plt>
    0x2d5a2d1: test   al,al
    0x2d5a2d3: je     2d5a2fe
    0x2d5a2d5: mov    esi,0x1
    0x2d5a2da: mov    rdi,r13
    0x2d5a2dd: mov    rdx,QWORD PTR [rsp]
    0x2d5a2e1: call   1e0bf00 <GameCore::WorldBuilder::City::CommandCreateDistrict::Apply(GameCore::WorldBuilder::Command::ApplyTypes, GameCore::Requirements::Results&)@plt>
    0x2d5a2e6: test   al,al
    0x2d5a2e8: je     2d5a2fe
    0x2d5a2ea: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d5a2ef: mov    rdi,rax
    0x2d5a2f2: mov    rsi,r13
    0x2d5a2f5: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d5a2fa: mov    al,0x1
    0x2d5a2fc: jmp    2d5a30f
    0x2d5a2fe: test   r13,r13
    0x2d5a301: je     2d5a30d
    0x2d5a303: mov    rax,QWORD PTR [r13+0x0]
    0x2d5a307: mov    rdi,r13
    0x2d5a30a: call   QWORD PTR [rax+0x8]
    0x2d5a30d: xor    eax,eax
    0x2d5a30f: add    rsp,0x18
    0x2d5a313: pop    rbx
    0x2d5a314: pop    r12
    0x2d5a316: pop    r13
    0x2d5a318: pop    r14
    0x2d5a31a: pop    r15
    0x2d5a31c: pop    rbp
    0x2d5a31d: ret
    0x2d5a31e: mov    rbx,rax
    0x2d5a321: lea    rdx,[rip+0x22eebd]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d5a328: mov    ecx,0x3c8
    0x2d5a32d: mov    r8d,0x33
    0x2d5a333: xor    r9d,r9d
    0x2d5a336: mov    rdi,r13
    0x2d5a339: mov    esi,ebp
    0x2d5a33b: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d5a340: mov    rdi,rbx
    0x2d5a343: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d5a230);
}

// XP2 pending 0x2d5a350
bool Manager::RemoveDistrict(const GameCore::Player::CityID & kCity, GameCore::DistrictTypes eDistrict) {
    /* XP2 assembly
    0x2d5a350: push   rbp
    0x2d5a351: push   r15
    0x2d5a353: push   r14
    0x2d5a355: push   rbx
    0x2d5a356: push   rax
    0x2d5a357: mov    ebp,edx
    0x2d5a359: mov    rbx,rsi
    0x2d5a35c: mov    rdi,rbx
    0x2d5a35f: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2d5a364: test   rax,rax
    0x2d5a367: je     2d5a404
    0x2d5a36d: mov    edi,ebp
    0x2d5a36f: call   1e28220 <GameCore::Types::GetIndex(GameCore::DistrictTypes)@plt>
    0x2d5a374: cmp    eax,0xffffffff
    0x2d5a377: je     2d5a404
    0x2d5a37d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d5a382: mov    r15d,eax
    0x2d5a385: lea    rdx,[rip+0x22ee59]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d5a38c: mov    edi,0x20
    0x2d5a391: mov    ecx,0x3e1
    0x2d5a396: mov    r8d,0x33
    0x2d5a39c: xor    r9d,r9d
    0x2d5a39f: mov    esi,r15d
    0x2d5a3a2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d5a3a7: mov    r14,rax
    0x2d5a3aa: mov    rdi,r14
    0x2d5a3ad: call   1ea8b30 <GameCore::WorldBuilder::City::CommandRemoveDistrict::CommandRemoveDistrict()@plt>
    0x2d5a3b2: mov    r15,rsp
    0x2d5a3b5: mov    rdi,r15
    0x2d5a3b8: mov    rsi,rbx
    0x2d5a3bb: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2d5a3c0: mov    rdi,r14
    0x2d5a3c3: mov    rsi,r15
    0x2d5a3c6: mov    edx,ebp
    0x2d5a3c8: call   1f91e70 <GameCore::WorldBuilder::City::CommandRemoveDistrict::Initialize(GameCore::Player::CityID, GameCore::DistrictTypes)@plt>
    0x2d5a3cd: test   al,al
    0x2d5a3cf: je     2d5a3f6
    0x2d5a3d1: mov    esi,0x1
    0x2d5a3d6: mov    rdi,r14
    0x2d5a3d9: call   1e354e0 <GameCore::WorldBuilder::City::CommandRemoveDistrict::Apply(GameCore::WorldBuilder::Command::ApplyTypes)@plt>
    0x2d5a3de: test   al,al
    0x2d5a3e0: je     2d5a3f6
    0x2d5a3e2: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d5a3e7: mov    rdi,rax
    0x2d5a3ea: mov    rsi,r14
    0x2d5a3ed: call   1f98980 <GameCore::WorldBuilder::Command::Manager::Add(GameCore::WorldBuilder::Command::Instance*)@plt>
    0x2d5a3f2: mov    al,0x1
    0x2d5a3f4: jmp    2d5a406
    0x2d5a3f6: test   r14,r14
    0x2d5a3f9: je     2d5a404
    0x2d5a3fb: mov    rax,QWORD PTR [r14]
    0x2d5a3fe: mov    rdi,r14
    0x2d5a401: call   QWORD PTR [rax+0x8]
    0x2d5a404: xor    eax,eax
    0x2d5a406: add    rsp,0x8
    0x2d5a40a: pop    rbx
    0x2d5a40b: pop    r14
    0x2d5a40d: pop    r15
    0x2d5a40f: pop    rbp
    0x2d5a410: ret
    0x2d5a411: mov    rbx,rax
    0x2d5a414: lea    rdx,[rip+0x22edca]        # 2f891e5 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x1c5>
    0x2d5a41b: mov    ecx,0x3e1
    0x2d5a420: mov    r8d,0x33
    0x2d5a426: xor    r9d,r9d
    0x2d5a429: mov    rdi,r14
    0x2d5a42c: mov    esi,r15d
    0x2d5a42f: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d5a434: mov    rdi,rbx
    0x2d5a437: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d5a350);
}

// XP2 pending 0x2d5a440
bool Manager::RemoveAllDistricts(const GameCore::Player::CityID & kOwningCity) {
    /* XP2 assembly
    0x2d5a440: xor    eax,eax
    0x2d5a442: ret
    */
    xp2::unimplemented(0x2d5a440);
}

// XP2 pending 0x2d5a450
xp2::Type<"GameCore::WorldBuilder::City::Manager::ValueHandlerMap"> * Manager::GetValueHandlerMap(xp2::Type<"GameCore::Player::ComponentID::Type"> eComponentType) {
    /* XP2 assembly
    0x2d5a450: cmp    esi,0x3
    0x2d5a453: je     2d5a45e
    0x2d5a455: cmp    esi,0x2
    0x2d5a458: jne    2d5a466
    0x2d5a45a: mov    rax,rdi
    0x2d5a45d: ret
    0x2d5a45e: add    rdi,0x48
    0x2d5a462: mov    rax,rdi
    0x2d5a465: ret
    0x2d5a466: xor    edi,edi
    0x2d5a468: mov    rax,rdi
    0x2d5a46b: ret
    */
    xp2::unimplemented(0x2d5a450);
}

// XP2 pending 0x2d5a470
GameCore::WorldBuilder::City::Manager & Manager::GetInstance() {
    /* XP2 assembly
    0x2d5a470: push   rax
    0x2d5a471: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d5a476: mov    rdi,rax
    0x2d5a479: call   1f94490 <GameCore::WorldBuilder::Manager::GetCityManager()@plt>
    0x2d5a47e: pop    rcx
    0x2d5a47f: ret
    */
    xp2::unimplemented(0x2d5a470);
}

// XP2 pending 0x2d5cbe0
const GameCore::WorldBuilder::ChangedObjects & Manager::GetChangedObjects() const {
    /* XP2 assembly
    0x2d5cbe0: lea    rax,[rdi+0x90]
    0x2d5cbe7: ret
    */
    xp2::unimplemented(0x2d5cbe0);
}

} // namespace xp2::GameCore::WorldBuilder::City
