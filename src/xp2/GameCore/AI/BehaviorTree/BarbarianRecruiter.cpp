#include "xp2/GameCore/AI/BehaviorTree/BarbarianRecruiter.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26b2420
bool BarbarianRecruiter::ChooseUnitsFrom(xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & availableUnits) {
    /* XP2 assembly
    0x26b2420: push   rbp
    0x26b2421: push   r15
    0x26b2423: push   r14
    0x26b2425: push   r13
    0x26b2427: push   r12
    0x26b2429: push   rbx
    0x26b242a: sub    rsp,0xa8
    0x26b2431: mov    r15,rsi
    0x26b2434: mov    rbp,rdi
    0x26b2437: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x26b243c: mov    esi,DWORD PTR [rbp+0x8]
    0x26b243f: mov    rdi,rax
    0x26b2442: call   1f609d0 <GameCore::Barbarian::Manager::GetTribeType(int) const@plt>
    0x26b2447: mov    ebx,eax
    0x26b2449: call   1e476f0 <GameCore::Definitions::GetBarbarianTribeNameDefinitions()@plt>
    0x26b244e: mov    rdi,rax
    0x26b2451: mov    esi,ebx
    0x26b2453: call   1f2dcc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>::At(unsigned int) const@plt>
    0x26b2458: mov    rdi,rax
    0x26b245b: call   1e1b4d0 <GameCore::Definition::BarbarianTribeName::GetTribeTypeReference() const@plt>
    0x26b2460: mov    rbx,rax
    0x26b2463: mov    rdi,QWORD PTR [rbp+0x20]
    0x26b2467: test   rdi,rdi
    0x26b246a: je     26b2473
    0x26b246c: call   1f4fc10 <GameCore::Definition::BarbarianAttackForce::GetMeleeTag() const@plt>
    0x26b2471: jmp    26b247b
    0x26b2473: mov    rdi,rbx
    0x26b2476: call   1f9d6c0 <GameCore::Definition::BarbarianTribe::GetMeleeTag() const@plt>
    0x26b247b: mov    QWORD PTR [rsp+0x30],rax
    0x26b2480: mov    rdi,QWORD PTR [rbp+0x20]
    0x26b2484: test   rdi,rdi
    0x26b2487: je     26b2490
    0x26b2489: call   1e30430 <GameCore::Definition::BarbarianAttackForce::GetRangeTag() const@plt>
    0x26b248e: jmp    26b2498
    0x26b2490: mov    rdi,rbx
    0x26b2493: call   1e69ee0 <GameCore::Definition::BarbarianTribe::GetRangedTag() const@plt>
    0x26b2498: mov    QWORD PTR [rsp+0x28],rax
    0x26b249d: mov    rdi,QWORD PTR [rbp+0x20]
    0x26b24a1: test   rdi,rdi
    0x26b24a4: je     26b24ad
    0x26b24a6: call   1f74810 <GameCore::Definition::BarbarianAttackForce::GetSiegeTag() const@plt>
    0x26b24ab: jmp    26b24b5
    0x26b24ad: mov    rdi,rbx
    0x26b24b0: call   1e89d40 <GameCore::Definition::BarbarianTribe::GetSiegeTag() const@plt>
    0x26b24b5: mov    QWORD PTR [rsp+0x18],rax
    0x26b24ba: mov    rdi,QWORD PTR [rbp+0x20]
    0x26b24be: test   rdi,rdi
    0x26b24c1: je     26b24ca
    0x26b24c3: call   1e91a20 <GameCore::Definition::BarbarianAttackForce::GetSupportTag() const@plt>
    0x26b24c8: jmp    26b24d2
    0x26b24ca: mov    rdi,rbx
    0x26b24cd: call   1ef2650 <GameCore::Definition::BarbarianTribe::GetSupportTag() const@plt>
    0x26b24d2: mov    QWORD PTR [rsp+0x20],rax
    0x26b24d7: lea    rbx,[rsp+0x80]
    0x26b24df: mov    rdi,rbx
    0x26b24e2: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26b24e7: mov    esi,DWORD PTR [rbp+0xc]
    0x26b24ea: mov    rdi,rbx
    0x26b24ed: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26b24f2: lea    rdi,[rsp+0x68]
    0x26b24f7: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26b24fc: mov    esi,DWORD PTR [rbp+0x10]
    0x26b24ff: lea    rdi,[rsp+0x68]
    0x26b2504: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26b2509: lea    rdi,[rsp+0x50]
    0x26b250e: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26b2513: mov    esi,DWORD PTR [rbp+0x14]
    0x26b2516: lea    rdi,[rsp+0x50]
    0x26b251b: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26b2520: lea    rdi,[rsp+0x38]
    0x26b2525: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26b252a: mov    esi,DWORD PTR [rbp+0x18]
    0x26b252d: lea    rdi,[rsp+0x38]
    0x26b2532: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26b2537: call   1e4b5b0 <GameCore::Context::Globals::GetTags()@plt>
    0x26b253c: mov    QWORD PTR [rsp+0x8],rax
    0x26b2541: mov    rdi,r15
    0x26b2544: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b2549: mov    r12,rax
    0x26b254c: mov    QWORD PTR [rsp+0x98],r15
    0x26b2554: mov    rdi,r15
    0x26b2557: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b255c: mov    QWORD PTR [rsp+0xa0],rax
    0x26b2564: cmp    r12,rax
    0x26b2567: je     26b2847
    0x26b256d: lea    r15,[rsp+0x50]
    0x26b2572: lea    r14,[rsp+0x38]
    0x26b2577: mov    QWORD PTR [rsp+0x10],rbp
    0x26b257c: nop    DWORD PTR [rax+0x0]
    0x26b2580: mov    rdi,QWORD PTR [r12]
    0x26b2584: call   1f28580 <GameCore::Unit::Instance::GetBarbarianTribeIndex() const@plt>
    0x26b2589: cmp    eax,DWORD PTR [rbp+0x8]
    0x26b258c: jne    26b2830
    0x26b2592: mov    rdi,QWORD PTR [r12]
    0x26b2596: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26b259b: mov    rdi,rax
    0x26b259e: call   1ebfc00 <GameCore::Definition::Unit::GetTypeHash() const@plt>
    0x26b25a3: mov    ebp,eax
    0x26b25a5: cmp    QWORD PTR [rsp+0x30],0x0
    0x26b25ab: je     26b25e0
    0x26b25ad: mov    rdi,QWORD PTR [rsp+0x8]
    0x26b25b2: mov    esi,ebp
    0x26b25b4: mov    rdx,QWORD PTR [rsp+0x30]
    0x26b25b9: call   1f3be20 <GameCore::Tag::Repository::HasTag(unsigned int, char const*) const@plt>
    0x26b25be: test   al,al
    0x26b25c0: je     26b25e0
    0x26b25c2: mov    rdi,QWORD PTR [rsp+0x8]
    0x26b25c7: mov    esi,ebp
    0x26b25c9: lea    rdx,[rip+0x8516bf]        # 2f03c8f <typeinfo name for GameCore::Unit::IManager+0x3f>
    0x26b25d0: call   1f3be20 <GameCore::Tag::Repository::HasTag(unsigned int, char const*) const@plt>
    0x26b25d5: test   al,al
    0x26b25d7: je     26b26c4
    0x26b25dd: nop    DWORD PTR [rax]
    0x26b25e0: cmp    QWORD PTR [rsp+0x28],0x0
    0x26b25e6: je     26b2630
    0x26b25e8: mov    rdi,QWORD PTR [rsp+0x8]
    0x26b25ed: mov    esi,ebp
    0x26b25ef: mov    rdx,QWORD PTR [rsp+0x28]
    0x26b25f4: call   1f3be20 <GameCore::Tag::Repository::HasTag(unsigned int, char const*) const@plt>
    0x26b25f9: test   al,al
    0x26b25fb: je     26b2630
    0x26b25fd: lea    rbx,[rsp+0x68]
    0x26b2602: mov    rdi,rbx
    0x26b2605: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b260a: mov    rcx,QWORD PTR [rsp+0x10]
    0x26b260f: cmp    eax,DWORD PTR [rcx+0x10]
    0x26b2612: jae    26b26f2
    0x26b2618: mov    rdi,rbx
    0x26b261b: mov    rsi,r12
    0x26b261e: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26b2623: jmp    26b2830
    0x26b2628: nop    DWORD PTR [rax+rax*1+0x0]
    0x26b2630: cmp    QWORD PTR [rsp+0x20],0x0
    0x26b2636: je     26b2676
    0x26b2638: mov    rdi,QWORD PTR [rsp+0x8]
    0x26b263d: mov    esi,ebp
    0x26b263f: mov    rdx,QWORD PTR [rsp+0x20]
    0x26b2644: call   1f3be20 <GameCore::Tag::Repository::HasTag(unsigned int, char const*) const@plt>
    0x26b2649: test   al,al
    0x26b264b: je     26b2676
    0x26b264d: mov    rbx,r14
    0x26b2650: mov    rdi,rbx
    0x26b2653: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2658: mov    rcx,QWORD PTR [rsp+0x10]
    0x26b265d: cmp    eax,DWORD PTR [rcx+0x18]
    0x26b2660: jae    26b274a
    0x26b2666: mov    rdi,rbx
    0x26b2669: mov    rsi,r12
    0x26b266c: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26b2671: jmp    26b2830
    0x26b2676: cmp    QWORD PTR [rsp+0x18],0x0
    0x26b267c: je     26b2830
    0x26b2682: mov    rdi,QWORD PTR [rsp+0x8]
    0x26b2687: mov    esi,ebp
    0x26b2689: mov    rdx,QWORD PTR [rsp+0x18]
    0x26b268e: call   1f3be20 <GameCore::Tag::Repository::HasTag(unsigned int, char const*) const@plt>
    0x26b2693: test   al,al
    0x26b2695: je     26b2830
    0x26b269b: mov    rbx,r15
    0x26b269e: mov    rdi,rbx
    0x26b26a1: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b26a6: mov    rcx,QWORD PTR [rsp+0x10]
    0x26b26ab: cmp    eax,DWORD PTR [rcx+0x14]
    0x26b26ae: jae    26b27e3
    0x26b26b4: mov    rdi,rbx
    0x26b26b7: mov    rsi,r12
    0x26b26ba: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26b26bf: jmp    26b2830
    0x26b26c4: lea    rbx,[rsp+0x80]
    0x26b26cc: mov    rdi,rbx
    0x26b26cf: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b26d4: mov    rcx,QWORD PTR [rsp+0x10]
    0x26b26d9: cmp    eax,DWORD PTR [rcx+0xc]
    0x26b26dc: jae    26b279a
    0x26b26e2: mov    rdi,rbx
    0x26b26e5: mov    rsi,r12
    0x26b26e8: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26b26ed: jmp    26b2830
    0x26b26f2: mov    rdi,rbx
    0x26b26f5: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b26fa: mov    rbp,rax
    0x26b26fd: mov    rdi,rbx
    0x26b2700: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b2705: mov    r13,rax
    0x26b2708: cmp    rbp,r13
    0x26b270b: je     26b2830
    0x26b2711: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26b2720: mov    rdi,QWORD PTR [r12]
    0x26b2724: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26b2729: mov    ebx,eax
    0x26b272b: mov    rdi,QWORD PTR [rbp+0x0]
    0x26b272f: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26b2734: cmp    ebx,eax
    0x26b2736: jl     26b2823
    0x26b273c: add    rbp,0x8
    0x26b2740: cmp    r13,rbp
    0x26b2743: jne    26b2720
    0x26b2745: jmp    26b2830
    0x26b274a: mov    rdi,rbx
    0x26b274d: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b2752: mov    rbp,rax
    0x26b2755: mov    rdi,rbx
    0x26b2758: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b275d: mov    r13,rax
    0x26b2760: cmp    rbp,r13
    0x26b2763: je     26b2830
    0x26b2769: nop    DWORD PTR [rax+0x0]
    0x26b2770: mov    rdi,QWORD PTR [r12]
    0x26b2774: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26b2779: mov    ebx,eax
    0x26b277b: mov    rdi,QWORD PTR [rbp+0x0]
    0x26b277f: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26b2784: cmp    ebx,eax
    0x26b2786: jl     26b2823
    0x26b278c: add    rbp,0x8
    0x26b2790: cmp    r13,rbp
    0x26b2793: jne    26b2770
    0x26b2795: jmp    26b2830
    0x26b279a: mov    rdi,rbx
    0x26b279d: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b27a2: mov    rbp,rax
    0x26b27a5: mov    rdi,rbx
    0x26b27a8: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b27ad: mov    r13,rax
    0x26b27b0: cmp    rbp,r13
    0x26b27b3: je     26b2830
    0x26b27b5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26b27c0: mov    rdi,QWORD PTR [r12]
    0x26b27c4: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26b27c9: mov    ebx,eax
    0x26b27cb: mov    rdi,QWORD PTR [rbp+0x0]
    0x26b27cf: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26b27d4: cmp    ebx,eax
    0x26b27d6: jl     26b2823
    0x26b27d8: add    rbp,0x8
    0x26b27dc: cmp    r13,rbp
    0x26b27df: jne    26b27c0
    0x26b27e1: jmp    26b2830
    0x26b27e3: mov    rdi,rbx
    0x26b27e6: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26b27eb: mov    rbp,rax
    0x26b27ee: mov    rdi,rbx
    0x26b27f1: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26b27f6: mov    r13,rax
    0x26b27f9: cmp    rbp,r13
    0x26b27fc: je     26b2830
    0x26b27fe: xchg   ax,ax
    0x26b2800: mov    rdi,QWORD PTR [r12]
    0x26b2804: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26b2809: mov    ebx,eax
    0x26b280b: mov    rdi,QWORD PTR [rbp+0x0]
    0x26b280f: call   1ed2cd0 <GameCore::Unit::Instance::GetDamage() const@plt>
    0x26b2814: cmp    ebx,eax
    0x26b2816: jl     26b2823
    0x26b2818: add    rbp,0x8
    0x26b281c: cmp    r13,rbp
    0x26b281f: jne    26b2800
    0x26b2821: jmp    26b2830
    0x26b2823: mov    rax,QWORD PTR [r12]
    0x26b2827: mov    QWORD PTR [rbp+0x0],rax
    0x26b282b: nop    DWORD PTR [rax+rax*1+0x0]
    0x26b2830: add    r12,0x8
    0x26b2834: cmp    r12,QWORD PTR [rsp+0xa0]
    0x26b283c: mov    rbp,QWORD PTR [rsp+0x10]
    0x26b2841: jne    26b2580
    0x26b2847: lea    rdi,[rsp+0x80]
    0x26b284f: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2854: cmp    eax,DWORD PTR [rbp+0xc]
    0x26b2857: jb     26b288a
    0x26b2859: lea    rdi,[rsp+0x68]
    0x26b285e: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2863: cmp    eax,DWORD PTR [rbp+0x10]
    0x26b2866: jb     26b288a
    0x26b2868: lea    rdi,[rsp+0x38]
    0x26b286d: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2872: cmp    eax,DWORD PTR [rbp+0x18]
    0x26b2875: jb     26b288a
    0x26b2877: lea    rdi,[rsp+0x50]
    0x26b287c: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2881: cmp    eax,DWORD PTR [rbp+0x14]
    0x26b2884: jae    26b29ba
    0x26b288a: lea    r14,[rbp+0x28]
    0x26b288e: mov    rdi,r14
    0x26b2891: call   1e93590 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2896: test   eax,eax
    0x26b2898: jne    26b2979
    0x26b289e: mov    esi,DWORD PTR [rbp+0x10]
    0x26b28a1: add    esi,DWORD PTR [rbp+0xc]
    0x26b28a4: add    esi,DWORD PTR [rbp+0x14]
    0x26b28a7: add    esi,DWORD PTR [rbp+0x18]
    0x26b28aa: mov    rdi,r14
    0x26b28ad: call   1edb2a0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26b28b2: mov    rdi,rsp
    0x26b28b5: mov    rsi,QWORD PTR [rsp+0x30]
    0x26b28ba: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x26b28bf: mov    ebx,DWORD PTR [rbp+0xc]
    0x26b28c2: lea    rdi,[rsp+0x80]
    0x26b28ca: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b28cf: sub    ebx,eax
    0x26b28d1: mov    rsi,rsp
    0x26b28d4: mov    rdi,r14
    0x26b28d7: mov    edx,ebx
    0x26b28d9: call   1ede9d0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back_copy(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, unsigned int)@plt>
    0x26b28de: mov    rdi,rsp
    0x26b28e1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26b28e6: mov    rdi,rsp
    0x26b28e9: mov    rsi,QWORD PTR [rsp+0x28]
    0x26b28ee: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x26b28f3: mov    ebx,DWORD PTR [rbp+0x10]
    0x26b28f6: lea    rdi,[rsp+0x68]
    0x26b28fb: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2900: sub    ebx,eax
    0x26b2902: mov    rsi,rsp
    0x26b2905: mov    rdi,r14
    0x26b2908: mov    edx,ebx
    0x26b290a: call   1ede9d0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back_copy(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, unsigned int)@plt>
    0x26b290f: mov    rdi,rsp
    0x26b2912: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26b2917: mov    rdi,rsp
    0x26b291a: mov    rsi,QWORD PTR [rsp+0x18]
    0x26b291f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x26b2924: mov    ebx,DWORD PTR [rbp+0x14]
    0x26b2927: lea    rdi,[rsp+0x50]
    0x26b292c: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2931: sub    ebx,eax
    0x26b2933: mov    rsi,rsp
    0x26b2936: mov    rdi,r14
    0x26b2939: mov    edx,ebx
    0x26b293b: call   1ede9d0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back_copy(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, unsigned int)@plt>
    0x26b2940: mov    rdi,rsp
    0x26b2943: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26b2948: mov    rdi,rsp
    0x26b294b: mov    rsi,QWORD PTR [rsp+0x20]
    0x26b2950: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x26b2955: mov    ebx,DWORD PTR [rbp+0x18]
    0x26b2958: lea    rdi,[rsp+0x38]
    0x26b295d: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2962: sub    ebx,eax
    0x26b2964: mov    rsi,rsp
    0x26b2967: mov    rdi,r14
    0x26b296a: mov    edx,ebx
    0x26b296c: call   1ede9d0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back_copy(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&, unsigned int)@plt>
    0x26b2971: mov    rdi,rsp
    0x26b2974: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26b2979: xor    ebx,ebx
    0x26b297b: lea    rdi,[rsp+0x38]
    0x26b2980: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b2985: lea    rdi,[rsp+0x50]
    0x26b298a: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b298f: lea    rdi,[rsp+0x68]
    0x26b2994: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b2999: lea    rdi,[rsp+0x80]
    0x26b29a1: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b29a6: mov    eax,ebx
    0x26b29a8: add    rsp,0xa8
    0x26b29af: pop    rbx
    0x26b29b0: pop    r12
    0x26b29b2: pop    r13
    0x26b29b4: pop    r14
    0x26b29b6: pop    r15
    0x26b29b8: pop    rbp
    0x26b29b9: ret
    0x26b29ba: lea    rsi,[rsp+0x80]
    0x26b29c2: mov    r14,QWORD PTR [rsp+0x98]
    0x26b29ca: mov    rdi,r14
    0x26b29cd: call   1fb5450 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x26b29d2: lea    rbx,[rsp+0x68]
    0x26b29d7: mov    rdi,rbx
    0x26b29da: call   1f5a1a0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x26b29df: mov    rbp,rax
    0x26b29e2: mov    rdi,rbx
    0x26b29e5: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b29ea: mov    rdi,r14
    0x26b29ed: mov    rsi,rbp
    0x26b29f0: mov    edx,eax
    0x26b29f2: call   1e85a00 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const*, unsigned int)@plt>
    0x26b29f7: lea    rbx,[rsp+0x50]
    0x26b29fc: mov    rdi,rbx
    0x26b29ff: call   1f5a1a0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x26b2a04: mov    rbp,rax
    0x26b2a07: mov    rdi,rbx
    0x26b2a0a: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2a0f: mov    rdi,r14
    0x26b2a12: mov    rsi,rbp
    0x26b2a15: mov    edx,eax
    0x26b2a17: call   1e85a00 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const*, unsigned int)@plt>
    0x26b2a1c: lea    rbx,[rsp+0x38]
    0x26b2a21: mov    rdi,rbx
    0x26b2a24: call   1f5a1a0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x26b2a29: mov    rbp,rax
    0x26b2a2c: mov    rdi,rbx
    0x26b2a2f: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26b2a34: mov    bl,0x1
    0x26b2a36: mov    rdi,r14
    0x26b2a39: mov    rsi,rbp
    0x26b2a3c: mov    edx,eax
    0x26b2a3e: call   1e85a00 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const*, unsigned int)@plt>
    0x26b2a43: jmp    26b297b
    0x26b2a48: jmp    26b2a54
    0x26b2a4a: jmp    26b2a89
    0x26b2a4c: jmp    26b2a54
    0x26b2a4e: jmp    26b2a89
    0x26b2a50: jmp    26b2a54
    0x26b2a52: jmp    26b2a89
    0x26b2a54: mov    rbx,rax
    0x26b2a57: mov    rdi,rsp
    0x26b2a5a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26b2a5f: jmp    26b2a8c
    0x26b2a61: jmp    26b2a89
    0x26b2a63: jmp    26b2a89
    0x26b2a65: jmp    26b2a89
    0x26b2a67: jmp    26b2a89
    0x26b2a69: mov    rbx,rax
    0x26b2a6c: jmp    26b2a96
    0x26b2a6e: mov    rbx,rax
    0x26b2a71: jmp    26b2a96
    0x26b2a73: mov    rbx,rax
    0x26b2a76: jmp    26b2aa0
    0x26b2a78: mov    rbx,rax
    0x26b2a7b: jmp    26b2aa0
    0x26b2a7d: mov    rbx,rax
    0x26b2a80: jmp    26b2aaa
    0x26b2a82: mov    rbx,rax
    0x26b2a85: jmp    26b2aaa
    0x26b2a87: jmp    26b2a89
    0x26b2a89: mov    rbx,rax
    0x26b2a8c: lea    rdi,[rsp+0x38]
    0x26b2a91: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b2a96: lea    rdi,[rsp+0x50]
    0x26b2a9b: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b2aa0: lea    rdi,[rsp+0x68]
    0x26b2aa5: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b2aaa: lea    rdi,[rsp+0x80]
    0x26b2ab2: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26b2ab7: mov    rdi,rbx
    0x26b2aba: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26b2420);
}

// XP2 pending 0x26b3460
BarbarianRecruiter::BarbarianRecruiter(int tribe, unsigned int melee, unsigned int ranged, unsigned int siege, unsigned int support, GameCore::Definition::BarbarianAttackForceReference def) {
    /* XP2 assembly
    0x26b3460: push   rbp
    0x26b3461: push   r15
    0x26b3463: push   r14
    0x26b3465: push   r13
    0x26b3467: push   r12
    0x26b3469: push   rbx
    0x26b346a: push   rax
    0x26b346b: mov    DWORD PTR [rsp+0x4],r9d
    0x26b3470: mov    r15d,r8d
    0x26b3473: mov    r12d,ecx
    0x26b3476: mov    r13d,edx
    0x26b3479: mov    ebx,esi
    0x26b347b: mov    rbp,rdi
    0x26b347e: mov    r14,QWORD PTR [rsp+0x40]
    0x26b3483: call   1dfe380 <GameCore::AI::Control::UnitEvaluator::UnitEvaluator()@plt>
    0x26b3488: mov    rax,QWORD PTR [rip+0x1453f41]        # 3b073d0 <vtable for GameCore::AI::BehaviorTree::BarbarianRecruiter+0x54060>
    0x26b348f: add    rax,0x10
    0x26b3493: mov    QWORD PTR [rbp+0x0],rax
    0x26b3497: mov    DWORD PTR [rbp+0x8],ebx
    0x26b349a: mov    DWORD PTR [rbp+0xc],r13d
    0x26b349e: mov    DWORD PTR [rbp+0x10],r12d
    0x26b34a2: mov    DWORD PTR [rbp+0x14],r15d
    0x26b34a6: mov    eax,DWORD PTR [rsp+0x4]
    0x26b34aa: mov    DWORD PTR [rbp+0x18],eax
    0x26b34ad: mov    QWORD PTR [rbp+0x20],r14
    0x26b34b1: add    rbp,0x28
    0x26b34b5: mov    rdi,rbp
    0x26b34b8: add    rsp,0x8
    0x26b34bc: pop    rbx
    0x26b34bd: pop    r12
    0x26b34bf: pop    r13
    0x26b34c1: pop    r14
    0x26b34c3: pop    r15
    0x26b34c5: pop    rbp
    0x26b34c6: jmp    1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x26b3460);
}

// XP2 pending 0x26b34d0
const xp2::Type<"GameCore::AI::BehaviorTree::BarbarianRecruiter::TagList"> & BarbarianRecruiter::GetNeededUnitTags() {
    /* XP2 assembly
    0x26b34d0: lea    rax,[rdi+0x28]
    0x26b34d4: ret
    */
    xp2::unimplemented(0x26b34d0);
}

// XP2 pending 0x26b34e0
BarbarianRecruiter::~BarbarianRecruiter() {
    /* XP2 assembly
    0x26b34e0: mov    rax,QWORD PTR [rip+0x1453ee9]        # 3b073d0 <vtable for GameCore::AI::BehaviorTree::BarbarianRecruiter+0x54060>
    0x26b34e7: add    rax,0x10
    0x26b34eb: mov    QWORD PTR [rdi],rax
    0x26b34ee: add    rdi,0x28
    0x26b34f2: jmp    1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x26b34e0);
}

} // namespace xp2::GameCore::AI::BehaviorTree
