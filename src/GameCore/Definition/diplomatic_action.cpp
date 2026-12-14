#include "GameCore/Definition/diplomatic_action.hpp"

namespace GameCore::Definition {

// XP2 pending 0x206f030
const char * DiplomaticAction::GetDiplomaticActionType() const {
    /* XP2 assembly
    0x206f030: add    rdi,0x38
    0x206f034: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x206f030);
}

// XP2 pending 0x21f23a0
void DiplomaticAction::SetCivilopediaKey(const char * civilopediaKey) {
    /* XP2 assembly
    0x21f23a0: push   r14
    0x21f23a2: push   rbx
    0x21f23a3: push   rax
    0x21f23a4: mov    rbx,rdi
    0x21f23a7: test   rsi,rsi
    0x21f23aa: je     21f23d6
    0x21f23ac: mov    r14,rsp
    0x21f23af: mov    rdi,r14
    0x21f23b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f23b7: add    rbx,0x40
    0x21f23bb: mov    rdi,rbx
    0x21f23be: mov    rsi,r14
    0x21f23c1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f23c6: mov    rdi,rsp
    0x21f23c9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f23ce: add    rsp,0x8
    0x21f23d2: pop    rbx
    0x21f23d3: pop    r14
    0x21f23d5: ret
    0x21f23d6: add    rbx,0x40
    0x21f23da: mov    rdi,rbx
    0x21f23dd: add    rsp,0x8
    0x21f23e1: pop    rbx
    0x21f23e2: pop    r14
    0x21f23e4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f23e9: mov    rbx,rax
    0x21f23ec: mov    rdi,rsp
    0x21f23ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f23f4: mov    rdi,rbx
    0x21f23f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f23a0);
}

// XP2 pending 0x21f2400
void DiplomaticAction::SetDescription(const char * description) {
    /* XP2 assembly
    0x21f2400: push   r14
    0x21f2402: push   rbx
    0x21f2403: push   rax
    0x21f2404: mov    rbx,rdi
    0x21f2407: test   rsi,rsi
    0x21f240a: je     21f2436
    0x21f240c: mov    r14,rsp
    0x21f240f: mov    rdi,r14
    0x21f2412: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f2417: add    rbx,0x50
    0x21f241b: mov    rdi,rbx
    0x21f241e: mov    rsi,r14
    0x21f2421: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f2426: mov    rdi,rsp
    0x21f2429: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f242e: add    rsp,0x8
    0x21f2432: pop    rbx
    0x21f2433: pop    r14
    0x21f2435: ret
    0x21f2436: add    rbx,0x50
    0x21f243a: mov    rdi,rbx
    0x21f243d: add    rsp,0x8
    0x21f2441: pop    rbx
    0x21f2442: pop    r14
    0x21f2444: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f2449: mov    rbx,rax
    0x21f244c: mov    rdi,rsp
    0x21f244f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f2454: mov    rdi,rbx
    0x21f2457: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f2400);
}

// XP2 pending 0x21f2460
void DiplomaticAction::SetDiplomaticActionType(const char * diplomaticActionType) {
    /* XP2 assembly
    0x21f2460: push   r14
    0x21f2462: push   rbx
    0x21f2463: push   rax
    0x21f2464: mov    rbx,rsi
    0x21f2467: mov    r14,rdi
    0x21f246a: lea    rdi,[r14+0x38]
    0x21f246e: test   rbx,rbx
    0x21f2471: je     21f2485
    0x21f2473: mov    rsi,rbx
    0x21f2476: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f247b: mov    rdi,rbx
    0x21f247e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f2483: jmp    21f248c
    0x21f2485: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f248a: xor    eax,eax
    0x21f248c: mov    DWORD PTR [r14+0x18],eax
    0x21f2490: add    rsp,0x8
    0x21f2494: pop    rbx
    0x21f2495: pop    r14
    0x21f2497: ret
    */
    ::xp2::unimplemented(0x21f2460);
}

// XP2 pending 0x21f24a0
void DiplomaticAction::SetInitiatorObsoleteCivic(const char * initiatorObsoleteCivic) {
    /* XP2 assembly
    0x21f24a0: push   r14
    0x21f24a2: push   rbx
    0x21f24a3: push   rax
    0x21f24a4: mov    rbx,rdi
    0x21f24a7: test   rsi,rsi
    0x21f24aa: je     21f24d6
    0x21f24ac: mov    r14,rsp
    0x21f24af: mov    rdi,r14
    0x21f24b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f24b7: add    rbx,0x60
    0x21f24bb: mov    rdi,rbx
    0x21f24be: mov    rsi,r14
    0x21f24c1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f24c6: mov    rdi,rsp
    0x21f24c9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f24ce: add    rsp,0x8
    0x21f24d2: pop    rbx
    0x21f24d3: pop    r14
    0x21f24d5: ret
    0x21f24d6: add    rbx,0x60
    0x21f24da: mov    rdi,rbx
    0x21f24dd: add    rsp,0x8
    0x21f24e1: pop    rbx
    0x21f24e2: pop    r14
    0x21f24e4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f24e9: mov    rbx,rax
    0x21f24ec: mov    rdi,rsp
    0x21f24ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f24f4: mov    rdi,rbx
    0x21f24f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f24a0);
}

// XP2 pending 0x21f2500
void DiplomaticAction::SetInitiatorPrereqCivic(const char * initiatorPrereqCivic) {
    /* XP2 assembly
    0x21f2500: push   r14
    0x21f2502: push   rbx
    0x21f2503: push   rax
    0x21f2504: mov    rbx,rdi
    0x21f2507: test   rsi,rsi
    0x21f250a: je     21f2536
    0x21f250c: mov    r14,rsp
    0x21f250f: mov    rdi,r14
    0x21f2512: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f2517: add    rbx,0x70
    0x21f251b: mov    rdi,rbx
    0x21f251e: mov    rsi,r14
    0x21f2521: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f2526: mov    rdi,rsp
    0x21f2529: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f252e: add    rsp,0x8
    0x21f2532: pop    rbx
    0x21f2533: pop    r14
    0x21f2535: ret
    0x21f2536: add    rbx,0x70
    0x21f253a: mov    rdi,rbx
    0x21f253d: add    rsp,0x8
    0x21f2541: pop    rbx
    0x21f2542: pop    r14
    0x21f2544: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f2549: mov    rbx,rax
    0x21f254c: mov    rdi,rsp
    0x21f254f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f2554: mov    rdi,rbx
    0x21f2557: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f2500);
}

// XP2 pending 0x21f2560
void DiplomaticAction::SetInitiatorPrereqTech(const char * initiatorPrereqTech) {
    /* XP2 assembly
    0x21f2560: push   r14
    0x21f2562: push   rbx
    0x21f2563: push   rax
    0x21f2564: mov    rbx,rdi
    0x21f2567: test   rsi,rsi
    0x21f256a: je     21f2596
    0x21f256c: mov    r14,rsp
    0x21f256f: mov    rdi,r14
    0x21f2572: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f2577: sub    rbx,0xffffffffffffff80
    0x21f257b: mov    rdi,rbx
    0x21f257e: mov    rsi,r14
    0x21f2581: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f2586: mov    rdi,rsp
    0x21f2589: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f258e: add    rsp,0x8
    0x21f2592: pop    rbx
    0x21f2593: pop    r14
    0x21f2595: ret
    0x21f2596: sub    rbx,0xffffffffffffff80
    0x21f259a: mov    rdi,rbx
    0x21f259d: add    rsp,0x8
    0x21f25a1: pop    rbx
    0x21f25a2: pop    r14
    0x21f25a4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f25a9: mov    rbx,rax
    0x21f25ac: mov    rdi,rsp
    0x21f25af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f25b4: mov    rdi,rbx
    0x21f25b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f2560);
}

// XP2 pending 0x21f25c0
void DiplomaticAction::SetName(const char * name) {
    /* XP2 assembly
    0x21f25c0: push   r14
    0x21f25c2: push   rbx
    0x21f25c3: push   rax
    0x21f25c4: mov    rbx,rdi
    0x21f25c7: test   rsi,rsi
    0x21f25ca: je     21f25f9
    0x21f25cc: mov    r14,rsp
    0x21f25cf: mov    rdi,r14
    0x21f25d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f25d7: add    rbx,0x90
    0x21f25de: mov    rdi,rbx
    0x21f25e1: mov    rsi,r14
    0x21f25e4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f25e9: mov    rdi,rsp
    0x21f25ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f25f1: add    rsp,0x8
    0x21f25f5: pop    rbx
    0x21f25f6: pop    r14
    0x21f25f8: ret
    0x21f25f9: add    rbx,0x90
    0x21f2600: mov    rdi,rbx
    0x21f2603: add    rsp,0x8
    0x21f2607: pop    rbx
    0x21f2608: pop    r14
    0x21f260a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f260f: mov    rbx,rax
    0x21f2612: mov    rdi,rsp
    0x21f2615: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f261a: mov    rdi,rbx
    0x21f261d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f25c0);
}

// XP2 pending 0x21f2630
void DiplomaticAction::SetTargetPrereqCivic(const char * targetPrereqCivic) {
    /* XP2 assembly
    0x21f2630: push   r14
    0x21f2632: push   rbx
    0x21f2633: push   rax
    0x21f2634: mov    rbx,rdi
    0x21f2637: test   rsi,rsi
    0x21f263a: je     21f2669
    0x21f263c: mov    r14,rsp
    0x21f263f: mov    rdi,r14
    0x21f2642: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f2647: add    rbx,0xa0
    0x21f264e: mov    rdi,rbx
    0x21f2651: mov    rsi,r14
    0x21f2654: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f2659: mov    rdi,rsp
    0x21f265c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f2661: add    rsp,0x8
    0x21f2665: pop    rbx
    0x21f2666: pop    r14
    0x21f2668: ret
    0x21f2669: add    rbx,0xa0
    0x21f2670: mov    rdi,rbx
    0x21f2673: add    rsp,0x8
    0x21f2677: pop    rbx
    0x21f2678: pop    r14
    0x21f267a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f267f: mov    rbx,rax
    0x21f2682: mov    rdi,rsp
    0x21f2685: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f268a: mov    rdi,rbx
    0x21f268d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f2630);
}

// XP2 pending 0x21f26a0
void DiplomaticAction::SetTargetPrereqTech(const char * targetPrereqTech) {
    /* XP2 assembly
    0x21f26a0: push   r14
    0x21f26a2: push   rbx
    0x21f26a3: push   rax
    0x21f26a4: mov    rbx,rdi
    0x21f26a7: test   rsi,rsi
    0x21f26aa: je     21f26d9
    0x21f26ac: mov    r14,rsp
    0x21f26af: mov    rdi,r14
    0x21f26b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f26b7: add    rbx,0xb0
    0x21f26be: mov    rdi,rbx
    0x21f26c1: mov    rsi,r14
    0x21f26c4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f26c9: mov    rdi,rsp
    0x21f26cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f26d1: add    rsp,0x8
    0x21f26d5: pop    rbx
    0x21f26d6: pop    r14
    0x21f26d8: ret
    0x21f26d9: add    rbx,0xb0
    0x21f26e0: mov    rdi,rbx
    0x21f26e3: add    rsp,0x8
    0x21f26e7: pop    rbx
    0x21f26e8: pop    r14
    0x21f26ea: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f26ef: mov    rbx,rax
    0x21f26f2: mov    rdi,rsp
    0x21f26f5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f26fa: mov    rdi,rbx
    0x21f26fd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f26a0);
}

// XP2 pending 0x21f2710
void DiplomaticAction::SetUIGroup(const char * uIGroup) {
    /* XP2 assembly
    0x21f2710: push   r14
    0x21f2712: push   rbx
    0x21f2713: push   rax
    0x21f2714: mov    rbx,rdi
    0x21f2717: test   rsi,rsi
    0x21f271a: je     21f2749
    0x21f271c: mov    r14,rsp
    0x21f271f: mov    rdi,r14
    0x21f2722: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f2727: add    rbx,0xc0
    0x21f272e: mov    rdi,rbx
    0x21f2731: mov    rsi,r14
    0x21f2734: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f2739: mov    rdi,rsp
    0x21f273c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f2741: add    rsp,0x8
    0x21f2745: pop    rbx
    0x21f2746: pop    r14
    0x21f2748: ret
    0x21f2749: add    rbx,0xc0
    0x21f2750: mov    rdi,rbx
    0x21f2753: add    rsp,0x8
    0x21f2757: pop    rbx
    0x21f2758: pop    r14
    0x21f275a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f275f: mov    rbx,rax
    0x21f2762: mov    rdi,rsp
    0x21f2765: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f276a: mov    rdi,rbx
    0x21f276d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f2710);
}

// XP2 pending 0x222b850
void DiplomaticAction::Construct() {
    /* XP2 assembly
    0x222b850: push   rbp
    0x222b851: push   r15
    0x222b853: push   r14
    0x222b855: push   r13
    0x222b857: push   r12
    0x222b859: push   rbx
    0x222b85a: sub    rsp,0x28
    0x222b85e: mov    rbx,rdi
    0x222b861: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222b866: mov    rax,QWORD PTR [rip+0x18ddb23]        # 3b09390 <vtable for GameCore::Definition::DiplomaticAction+0xe4ea8>
    0x222b86d: add    rax,0x10
    0x222b871: mov    QWORD PTR [rbx],rax
    0x222b874: lea    r14,[rbx+0x38]
    0x222b878: mov    rdi,r14
    0x222b87b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222b880: lea    rbp,[rbx+0x40]
    0x222b884: mov    rdi,rbp
    0x222b887: mov    QWORD PTR [rsp+0x20],r14
    0x222b88c: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b891: lea    r15,[rbx+0x50]
    0x222b895: mov    rdi,r15
    0x222b898: mov    QWORD PTR [rsp+0x18],rbp
    0x222b89d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b8a2: lea    r12,[rbx+0x60]
    0x222b8a6: mov    rdi,r12
    0x222b8a9: mov    QWORD PTR [rsp+0x10],r15
    0x222b8ae: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b8b3: lea    rbp,[rbx+0x70]
    0x222b8b7: mov    rdi,rbp
    0x222b8ba: mov    QWORD PTR [rsp+0x8],r12
    0x222b8bf: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b8c4: mov    r14,rbx
    0x222b8c7: sub    r14,0xffffffffffffff80
    0x222b8cb: mov    rdi,r14
    0x222b8ce: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b8d3: lea    r15,[rbx+0x90]
    0x222b8da: mov    rdi,r15
    0x222b8dd: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b8e2: lea    r12,[rbx+0xa0]
    0x222b8e9: mov    rdi,r12
    0x222b8ec: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b8f1: lea    r13,[rbx+0xb0]
    0x222b8f8: mov    rdi,r13
    0x222b8fb: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b900: lea    rdi,[rbx+0xc0]
    0x222b907: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222b90c: add    rbx,0x100
    0x222b913: mov    rdi,rbx
    0x222b916: add    rsp,0x28
    0x222b91a: pop    rbx
    0x222b91b: pop    r12
    0x222b91d: pop    r13
    0x222b91f: pop    r14
    0x222b921: pop    r15
    0x222b923: pop    rbp
    0x222b924: jmp    1e2ce10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::DefinitionReferenceCollection()@plt>
    0x222b929: mov    QWORD PTR [rsp],rax
    0x222b92d: mov    rdi,r13
    0x222b930: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222b935: jmp    222b93b
    0x222b937: mov    QWORD PTR [rsp],rax
    0x222b93b: mov    rdi,r12
    0x222b93e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222b943: jmp    222b949
    0x222b945: mov    QWORD PTR [rsp],rax
    0x222b949: mov    rdi,r15
    0x222b94c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222b951: jmp    222b957
    0x222b953: mov    QWORD PTR [rsp],rax
    0x222b957: mov    rdi,r14
    0x222b95a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222b95f: jmp    222b965
    0x222b961: mov    QWORD PTR [rsp],rax
    0x222b965: mov    rdi,rbp
    0x222b968: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222b96d: mov    rdi,QWORD PTR [rsp+0x8]
    0x222b972: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222b977: mov    rdi,QWORD PTR [rsp+0x10]
    0x222b97c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222b981: mov    rdi,QWORD PTR [rsp+0x18]
    0x222b986: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222b98b: mov    rdi,QWORD PTR [rsp+0x20]
    0x222b990: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222b995: mov    rdi,rbx
    0x222b998: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222b99d: mov    rdi,QWORD PTR [rsp]
    0x222b9a1: call   1f76d40 <_Unwind_Resume@plt>
    0x222b9a6: mov    QWORD PTR [rsp],rax
    0x222b9aa: jmp    222b96d
    0x222b9ac: mov    QWORD PTR [rsp],rax
    0x222b9b0: jmp    222b977
    0x222b9b2: mov    QWORD PTR [rsp],rax
    0x222b9b6: jmp    222b981
    0x222b9b8: mov    QWORD PTR [rsp],rax
    0x222b9bc: jmp    222b98b
    0x222b9be: mov    QWORD PTR [rsp],rax
    0x222b9c2: jmp    222b995
    */
    ::xp2::unimplemented(0x222b850);
}

// XP2 pending 0x227a640
// XP2 pending 0x227a6d0
void DiplomaticAction::Destruct() {
    /* XP2 assembly
    0x227a640: push   rbx
    0x227a641: mov    rbx,rdi
    0x227a644: mov    rax,QWORD PTR [rip+0x188ed45]        # 3b09390 <vtable for GameCore::Definition::DiplomaticAction+0xe4ea8>
    0x227a64b: add    rax,0x10
    0x227a64f: mov    QWORD PTR [rbx],rax
    0x227a652: lea    rdi,[rbx+0x100]
    0x227a659: call   1f192e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState>::~DefinitionReferenceCollection()@plt>
    0x227a65e: lea    rdi,[rbx+0xc0]
    0x227a665: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a66a: lea    rdi,[rbx+0xb0]
    0x227a671: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a676: lea    rdi,[rbx+0xa0]
    0x227a67d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a682: lea    rdi,[rbx+0x90]
    0x227a689: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a68e: mov    rdi,rbx
    0x227a691: sub    rdi,0xffffffffffffff80
    0x227a695: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a69a: lea    rdi,[rbx+0x70]
    0x227a69e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a6a3: lea    rdi,[rbx+0x60]
    0x227a6a7: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a6ac: lea    rdi,[rbx+0x50]
    0x227a6b0: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a6b5: lea    rdi,[rbx+0x40]
    0x227a6b9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a6be: lea    rdi,[rbx+0x38]
    0x227a6c2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a6c7: mov    rdi,rbx
    0x227a6ca: pop    rbx
    0x227a6cb: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227a6d0: push   rbx
    0x227a6d1: mov    rbx,rdi
    0x227a6d4: call   1ec0fb0 <GameCore::Definition::DiplomaticAction::~DiplomaticAction()@plt>
    0x227a6d9: mov    rdi,rbx
    0x227a6dc: pop    rbx
    0x227a6dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227a640);
}

// XP2 pending 0x231b7c0
void DiplomaticAction::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b7c0: push   r14
    0x231b7c2: push   rbx
    0x231b7c3: push   rax
    0x231b7c4: mov    r14,rsi
    0x231b7c7: mov    rbx,rdi
    0x231b7ca: call   1e85fe0 <GameCore::Definition::DiplomaticAction::GetTypeName() const@plt>
    0x231b7cf: mov    rdi,rbx
    0x231b7d2: mov    rsi,r14
    0x231b7d5: mov    rdx,rax
    0x231b7d8: add    rsp,0x8
    0x231b7dc: pop    rbx
    0x231b7dd: pop    r14
    0x231b7df: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231b7c0);
}

} // namespace GameCore::Definition
