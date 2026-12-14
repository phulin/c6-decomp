#include "GameCore/Definition/random_event.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2208520
void RandomEvent::SetDescription(const char * description) {
    /* XP2 assembly
    0x2208520: add    rdi,0x50
    0x2208524: test   rsi,rsi
    0x2208527: je     220852e
    0x2208529: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220852e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2208520);
}

// XP2 pending 0x2208540
void RandomEvent::SetEffectOperatorType(const char * effectOperatorType) {
    /* XP2 assembly
    0x2208540: push   r15
    0x2208542: push   r14
    0x2208544: push   rbx
    0x2208545: sub    rsp,0x10
    0x2208549: mov    rbx,rsi
    0x220854c: mov    r14,rdi
    0x220854f: test   rbx,rbx
    0x2208552: je     2208584
    0x2208554: lea    r15,[rsp+0x8]
    0x2208559: mov    rdi,r15
    0x220855c: mov    rsi,rbx
    0x220855f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2208564: lea    rdi,[r14+0x68]
    0x2208568: mov    rsi,r15
    0x220856b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2208570: lea    rdi,[rsp+0x8]
    0x2208575: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220857a: mov    rdi,rbx
    0x220857d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2208582: jmp    220858f
    0x2208584: lea    rdi,[r14+0x68]
    0x2208588: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x220858d: xor    eax,eax
    0x220858f: mov    DWORD PTR [r14+0x1c],eax
    0x2208593: add    rsp,0x10
    0x2208597: pop    rbx
    0x2208598: pop    r14
    0x220859a: pop    r15
    0x220859c: ret
    0x220859d: mov    rbx,rax
    0x22085a0: lea    rdi,[rsp+0x8]
    0x22085a5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22085aa: mov    rdi,rbx
    0x22085ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2208540);
}

// XP2 pending 0x22085c0
void RandomEvent::SetEffectString(const char * effectString) {
    /* XP2 assembly
    0x22085c0: push   r14
    0x22085c2: push   rbx
    0x22085c3: push   rax
    0x22085c4: mov    rbx,rdi
    0x22085c7: test   rsi,rsi
    0x22085ca: je     22085f6
    0x22085cc: mov    r14,rsp
    0x22085cf: mov    rdi,r14
    0x22085d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22085d7: add    rbx,0x78
    0x22085db: mov    rdi,rbx
    0x22085de: mov    rsi,r14
    0x22085e1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22085e6: mov    rdi,rsp
    0x22085e9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22085ee: add    rsp,0x8
    0x22085f2: pop    rbx
    0x22085f3: pop    r14
    0x22085f5: ret
    0x22085f6: add    rbx,0x78
    0x22085fa: mov    rdi,rbx
    0x22085fd: add    rsp,0x8
    0x2208601: pop    rbx
    0x2208602: pop    r14
    0x2208604: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2208609: mov    rbx,rax
    0x220860c: mov    rdi,rsp
    0x220860f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2208614: mov    rdi,rbx
    0x2208617: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22085c0);
}

// XP2 pending 0x2208620
void RandomEvent::SetIconLarge(const char * iconLarge) {
    /* XP2 assembly
    0x2208620: push   r14
    0x2208622: push   rbx
    0x2208623: push   rax
    0x2208624: mov    rbx,rdi
    0x2208627: test   rsi,rsi
    0x220862a: je     2208659
    0x220862c: mov    r14,rsp
    0x220862f: mov    rdi,r14
    0x2208632: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2208637: add    rbx,0x88
    0x220863e: mov    rdi,rbx
    0x2208641: mov    rsi,r14
    0x2208644: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2208649: mov    rdi,rsp
    0x220864c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2208651: add    rsp,0x8
    0x2208655: pop    rbx
    0x2208656: pop    r14
    0x2208658: ret
    0x2208659: add    rbx,0x88
    0x2208660: mov    rdi,rbx
    0x2208663: add    rsp,0x8
    0x2208667: pop    rbx
    0x2208668: pop    r14
    0x220866a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x220866f: mov    rbx,rax
    0x2208672: mov    rdi,rsp
    0x2208675: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220867a: mov    rdi,rbx
    0x220867d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2208620);
}

// XP2 pending 0x2208690
void RandomEvent::SetIconSmall(const char * iconSmall) {
    /* XP2 assembly
    0x2208690: push   r14
    0x2208692: push   rbx
    0x2208693: push   rax
    0x2208694: mov    rbx,rdi
    0x2208697: test   rsi,rsi
    0x220869a: je     22086c9
    0x220869c: mov    r14,rsp
    0x220869f: mov    rdi,r14
    0x22086a2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22086a7: add    rbx,0x98
    0x22086ae: mov    rdi,rbx
    0x22086b1: mov    rsi,r14
    0x22086b4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22086b9: mov    rdi,rsp
    0x22086bc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22086c1: add    rsp,0x8
    0x22086c5: pop    rbx
    0x22086c6: pop    r14
    0x22086c8: ret
    0x22086c9: add    rbx,0x98
    0x22086d0: mov    rdi,rbx
    0x22086d3: add    rsp,0x8
    0x22086d7: pop    rbx
    0x22086d8: pop    r14
    0x22086da: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22086df: mov    rbx,rax
    0x22086e2: mov    rdi,rsp
    0x22086e5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22086ea: mov    rdi,rbx
    0x22086ed: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2208690);
}

// XP2 pending 0x2208700
void RandomEvent::SetLongDescription(const char * longDescription) {
    /* XP2 assembly
    0x2208700: push   r14
    0x2208702: push   rbx
    0x2208703: push   rax
    0x2208704: mov    rbx,rdi
    0x2208707: test   rsi,rsi
    0x220870a: je     2208739
    0x220870c: mov    r14,rsp
    0x220870f: mov    rdi,r14
    0x2208712: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2208717: add    rbx,0xa8
    0x220871e: mov    rdi,rbx
    0x2208721: mov    rsi,r14
    0x2208724: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2208729: mov    rdi,rsp
    0x220872c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2208731: add    rsp,0x8
    0x2208735: pop    rbx
    0x2208736: pop    r14
    0x2208738: ret
    0x2208739: add    rbx,0xa8
    0x2208740: mov    rdi,rbx
    0x2208743: add    rsp,0x8
    0x2208747: pop    rbx
    0x2208748: pop    r14
    0x220874a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x220874f: mov    rbx,rax
    0x2208752: mov    rdi,rsp
    0x2208755: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220875a: mov    rdi,rbx
    0x220875d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2208700);
}

// XP2 pending 0x2208770
void RandomEvent::SetName(const char * name) {
    /* XP2 assembly
    0x2208770: add    rdi,0x58
    0x2208774: test   rsi,rsi
    0x2208777: je     220877e
    0x2208779: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220877e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2208770);
}

// XP2 pending 0x2208790
void RandomEvent::SetNaturalWonder(const char * naturalWonder) {
    /* XP2 assembly
    0x2208790: push   r14
    0x2208792: push   rbx
    0x2208793: push   rax
    0x2208794: mov    rbx,rdi
    0x2208797: test   rsi,rsi
    0x220879a: je     22087c9
    0x220879c: mov    r14,rsp
    0x220879f: mov    rdi,r14
    0x22087a2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22087a7: add    rbx,0xb8
    0x22087ae: mov    rdi,rbx
    0x22087b1: mov    rsi,r14
    0x22087b4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22087b9: mov    rdi,rsp
    0x22087bc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22087c1: add    rsp,0x8
    0x22087c5: pop    rbx
    0x22087c6: pop    r14
    0x22087c8: ret
    0x22087c9: add    rbx,0xb8
    0x22087d0: mov    rdi,rbx
    0x22087d3: add    rsp,0x8
    0x22087d7: pop    rbx
    0x22087d8: pop    r14
    0x22087da: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22087df: mov    rbx,rax
    0x22087e2: mov    rdi,rsp
    0x22087e5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22087ea: mov    rdi,rbx
    0x22087ed: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2208790);
}

// XP2 pending 0x2208800
void RandomEvent::SetRandomEventType(const char * randomEventType) {
    /* XP2 assembly
    0x2208800: push   r14
    0x2208802: push   rbx
    0x2208803: push   rax
    0x2208804: mov    rbx,rsi
    0x2208807: mov    r14,rdi
    0x220880a: lea    rdi,[r14+0x60]
    0x220880e: test   rbx,rbx
    0x2208811: je     2208825
    0x2208813: mov    rsi,rbx
    0x2208816: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220881b: mov    rdi,rbx
    0x220881e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2208823: jmp    220882c
    0x2208825: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220882a: xor    eax,eax
    0x220882c: mov    DWORD PTR [r14+0x18],eax
    0x2208830: add    rsp,0x8
    0x2208834: pop    rbx
    0x2208835: pop    r14
    0x2208837: ret
    */
    ::xp2::unimplemented(0x2208800);
}

// XP2 pending 0x2245100
void RandomEvent::Construct() {
    /* XP2 assembly
    0x2245100: push   rbp
    0x2245101: push   r15
    0x2245103: push   r14
    0x2245105: push   r13
    0x2245107: push   r12
    0x2245109: push   rbx
    0x224510a: sub    rsp,0x28
    0x224510e: mov    rbx,rdi
    0x2245111: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2245116: mov    rax,QWORD PTR [rip+0x18cb9b3]        # 3b10ad0 <vtable for GameCore::Definition::RandomEvent+0xe9e28>
    0x224511d: add    rax,0x10
    0x2245121: mov    QWORD PTR [rbx],rax
    0x2245124: lea    r14,[rbx+0x50]
    0x2245128: mov    rdi,r14
    0x224512b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245130: lea    rbp,[rbx+0x58]
    0x2245134: mov    rdi,rbp
    0x2245137: mov    QWORD PTR [rsp+0x20],r14
    0x224513c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245141: lea    r15,[rbx+0x60]
    0x2245145: mov    rdi,r15
    0x2245148: mov    QWORD PTR [rsp+0x18],rbp
    0x224514d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245152: lea    r13,[rbx+0x68]
    0x2245156: mov    rdi,r13
    0x2245159: mov    QWORD PTR [rsp+0x10],r15
    0x224515e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2245163: lea    rbp,[rbx+0x78]
    0x2245167: mov    rdi,rbp
    0x224516a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224516f: lea    r14,[rbx+0x88]
    0x2245176: mov    rdi,r14
    0x2245179: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224517e: lea    r15,[rbx+0x98]
    0x2245185: mov    rdi,r15
    0x2245188: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224518d: lea    r12,[rbx+0xa8]
    0x2245194: mov    rdi,r12
    0x2245197: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224519c: lea    rdi,[rbx+0xb8]
    0x22451a3: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22451a8: lea    rdi,[rbx+0xd0]
    0x22451af: call   1f0b9d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage>::DefinitionReferenceCollection()@plt>
    0x22451b4: lea    rdi,[rbx+0xe8]
    0x22451bb: call   1eafcd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency>::DefinitionReferenceCollection()@plt>
    0x22451c0: lea    rdi,[rbx+0x108]
    0x22451c7: call   1f9b7d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::DefinitionReferenceCollection()@plt>
    0x22451cc: lea    rdi,[rbx+0x120]
    0x22451d3: call   1e4ee20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain>::DefinitionReferenceCollection()@plt>
    0x22451d8: add    rbx,0x138
    0x22451df: mov    rdi,rbx
    0x22451e2: add    rsp,0x28
    0x22451e6: pop    rbx
    0x22451e7: pop    r12
    0x22451e9: pop    r13
    0x22451eb: pop    r14
    0x22451ed: pop    r15
    0x22451ef: pop    rbp
    0x22451f0: jmp    1e58120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield>::DefinitionReferenceCollection()@plt>
    0x22451f5: mov    QWORD PTR [rsp+0x8],rax
    0x22451fa: mov    rdi,r12
    0x22451fd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2245202: jmp    2245209
    0x2245204: mov    QWORD PTR [rsp+0x8],rax
    0x2245209: mov    rdi,r15
    0x224520c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2245211: jmp    2245218
    0x2245213: mov    QWORD PTR [rsp+0x8],rax
    0x2245218: mov    rdi,r14
    0x224521b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2245220: jmp    2245227
    0x2245222: mov    QWORD PTR [rsp+0x8],rax
    0x2245227: mov    rdi,rbp
    0x224522a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x224522f: jmp    2245236
    0x2245231: mov    QWORD PTR [rsp+0x8],rax
    0x2245236: mov    rdi,r13
    0x2245239: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x224523e: mov    rdi,QWORD PTR [rsp+0x10]
    0x2245243: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245248: mov    rdi,QWORD PTR [rsp+0x18]
    0x224524d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245252: mov    rdi,QWORD PTR [rsp+0x20]
    0x2245257: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224525c: mov    rdi,rbx
    0x224525f: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2245264: mov    rdi,QWORD PTR [rsp+0x8]
    0x2245269: call   1f76d40 <_Unwind_Resume@plt>
    0x224526e: mov    QWORD PTR [rsp+0x8],rax
    0x2245273: jmp    224523e
    0x2245275: mov    QWORD PTR [rsp+0x8],rax
    0x224527a: jmp    2245248
    0x224527c: mov    QWORD PTR [rsp+0x8],rax
    0x2245281: jmp    2245252
    0x2245283: mov    QWORD PTR [rsp+0x8],rax
    0x2245288: jmp    224525c
    */
    ::xp2::unimplemented(0x2245100);
}

// XP2 pending 0x2245290
void RandomEvent::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2245290: mov    DWORD PTR [rdi+0x10],esi
    0x2245293: ret
    */
    ::xp2::unimplemented(0x2245290);
}

// XP2 pending 0x22452a0
void RandomEvent::SetIsAvoidTerritory(bool avoidTerritory) {
    /* XP2 assembly
    0x22452a0: mov    al,BYTE PTR [rdi+0xc8]
    0x22452a6: and    al,0xfe
    0x22452a8: or     al,sil
    0x22452ab: mov    BYTE PTR [rdi+0xc8],al
    0x22452b1: ret
    */
    ::xp2::unimplemented(0x22452a0);
}

// XP2 pending 0x22452c0
void RandomEvent::SetChanceIncreasePerDegree(int32_t chanceIncreasePerDegree) {
    /* XP2 assembly
    0x22452c0: mov    DWORD PTR [rdi+0x20],esi
    0x22452c3: ret
    */
    ::xp2::unimplemented(0x22452c0);
}

// XP2 pending 0x22452d0
void RandomEvent::SetClimateChangePoints(int32_t climateChangePoints) {
    /* XP2 assembly
    0x22452d0: mov    DWORD PTR [rdi+0x24],esi
    0x22452d3: ret
    */
    ::xp2::unimplemented(0x22452d0);
}

// XP2 pending 0x22452e0
void RandomEvent::SetDuration(int32_t duration) {
    /* XP2 assembly
    0x22452e0: mov    DWORD PTR [rdi+0x28],esi
    0x22452e3: ret
    */
    ::xp2::unimplemented(0x22452e0);
}

// XP2 pending 0x22452f0
void RandomEvent::SetFertilityRemovalChance(int32_t fertilityRemovalChance) {
    /* XP2 assembly
    0x22452f0: mov    DWORD PTR [rdi+0x2c],esi
    0x22452f3: ret
    */
    ::xp2::unimplemented(0x22452f0);
}

// XP2 pending 0x2245300
void RandomEvent::SetIsGlobal(bool global) {
    /* XP2 assembly
    0x2245300: mov    al,BYTE PTR [rdi+0xc8]
    0x2245306: add    sil,sil
    0x2245309: and    al,0xfd
    0x224530b: or     al,sil
    0x224530e: mov    BYTE PTR [rdi+0xc8],al
    0x2245314: ret
    */
    ::xp2::unimplemented(0x2245300);
}

// XP2 pending 0x2245320
void RandomEvent::SetIsHaltsFloodFertility(bool haltsFloodFertility) {
    /* XP2 assembly
    0x2245320: mov    al,BYTE PTR [rdi+0xc8]
    0x2245326: shl    sil,0x2
    0x224532a: and    al,0xfb
    0x224532c: or     al,sil
    0x224532f: mov    BYTE PTR [rdi+0xc8],al
    0x2245335: ret
    */
    ::xp2::unimplemented(0x2245320);
}

// XP2 pending 0x2245340
void RandomEvent::SetIsHaltsStormFertility(bool haltsStormFertility) {
    /* XP2 assembly
    0x2245340: mov    al,BYTE PTR [rdi+0xc8]
    0x2245346: shl    sil,0x3
    0x224534a: and    al,0xf7
    0x224534c: or     al,sil
    0x224534f: mov    BYTE PTR [rdi+0xc8],al
    0x2245355: ret
    */
    ::xp2::unimplemented(0x2245340);
}

// XP2 pending 0x2245360
void RandomEvent::SetHexes(int32_t hexes) {
    /* XP2 assembly
    0x2245360: mov    DWORD PTR [rdi+0x30],esi
    0x2245363: ret
    */
    ::xp2::unimplemented(0x2245360);
}

// XP2 pending 0x2245370
void RandomEvent::SetIceLoss(int32_t iceLoss) {
    /* XP2 assembly
    0x2245370: mov    DWORD PTR [rdi+0x34],esi
    0x2245373: ret
    */
    ::xp2::unimplemented(0x2245370);
}

// XP2 pending 0x2245380
void RandomEvent::SetMinTurnAtRisk(int32_t minTurnAtRisk) {
    /* XP2 assembly
    0x2245380: mov    DWORD PTR [rdi+0x38],esi
    0x2245383: ret
    */
    ::xp2::unimplemented(0x2245380);
}

// XP2 pending 0x2245390
void RandomEvent::SetMitigatedYieldReduction(int32_t mitigatedYieldReduction) {
    /* XP2 assembly
    0x2245390: mov    DWORD PTR [rdi+0x3c],esi
    0x2245393: ret
    */
    ::xp2::unimplemented(0x2245390);
}

// XP2 pending 0x22453a0
void RandomEvent::SetMovement(int32_t movement) {
    /* XP2 assembly
    0x22453a0: mov    DWORD PTR [rdi+0x40],esi
    0x22453a3: ret
    */
    ::xp2::unimplemented(0x22453a0);
}

// XP2 pending 0x22453b0
void RandomEvent::SetSeverity(int32_t severity) {
    /* XP2 assembly
    0x22453b0: mov    DWORD PTR [rdi+0x44],esi
    0x22453b3: ret
    */
    ::xp2::unimplemented(0x22453b0);
}

// XP2 pending 0x22453c0
void RandomEvent::SetSpacing(int32_t spacing) {
    /* XP2 assembly
    0x22453c0: mov    DWORD PTR [rdi+0x48],esi
    0x22453c3: ret
    */
    ::xp2::unimplemented(0x22453c0);
}

// XP2 pending 0x22453d0
void RandomEvent::SetIsTargetCities(bool targetCities) {
    /* XP2 assembly
    0x22453d0: mov    al,BYTE PTR [rdi+0xc8]
    0x22453d6: shl    sil,0x4
    0x22453da: and    al,0xef
    0x22453dc: or     al,sil
    0x22453df: mov    BYTE PTR [rdi+0xc8],al
    0x22453e5: ret
    */
    ::xp2::unimplemented(0x22453d0);
}

// XP2 pending 0x22453f0
void RandomEvent::SetIsUnitTriggered(bool unitTriggered) {
    /* XP2 assembly
    0x22453f0: mov    al,BYTE PTR [rdi+0xc8]
    0x22453f6: shl    sil,0x5
    0x22453fa: and    al,0xdf
    0x22453fc: or     al,sil
    0x22453ff: mov    BYTE PTR [rdi+0xc8],al
    0x2245405: ret
    */
    ::xp2::unimplemented(0x22453f0);
}

// XP2 pending 0x227f3c0
// XP2 pending 0x227f480
void RandomEvent::Destruct() {
    /* XP2 assembly
    0x227f3c0: push   rbx
    0x227f3c1: mov    rbx,rdi
    0x227f3c4: mov    rax,QWORD PTR [rip+0x1891705]        # 3b10ad0 <vtable for GameCore::Definition::RandomEvent+0xe9e28>
    0x227f3cb: add    rax,0x10
    0x227f3cf: mov    QWORD PTR [rbx],rax
    0x227f3d2: lea    rdi,[rbx+0x138]
    0x227f3d9: call   1f8fbc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield>::~DefinitionReferenceCollection()@plt>
    0x227f3de: lea    rdi,[rbx+0x120]
    0x227f3e5: call   1f138a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain>::~DefinitionReferenceCollection()@plt>
    0x227f3ea: lea    rdi,[rbx+0x108]
    0x227f3f1: call   1f87b10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::~DefinitionReferenceCollection()@plt>
    0x227f3f6: lea    rdi,[rbx+0xe8]
    0x227f3fd: call   1e114c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency>::~DefinitionReferenceCollection()@plt>
    0x227f402: lea    rdi,[rbx+0xd0]
    0x227f409: call   1e94610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage>::~DefinitionReferenceCollection()@plt>
    0x227f40e: lea    rdi,[rbx+0xb8]
    0x227f415: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227f41a: lea    rdi,[rbx+0xa8]
    0x227f421: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227f426: lea    rdi,[rbx+0x98]
    0x227f42d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227f432: lea    rdi,[rbx+0x88]
    0x227f439: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227f43e: lea    rdi,[rbx+0x78]
    0x227f442: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227f447: lea    rdi,[rbx+0x68]
    0x227f44b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227f450: lea    rdi,[rbx+0x60]
    0x227f454: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f459: lea    rdi,[rbx+0x58]
    0x227f45d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f462: lea    rdi,[rbx+0x50]
    0x227f466: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f46b: mov    rdi,rbx
    0x227f46e: pop    rbx
    0x227f46f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f480: push   rbx
    0x227f481: mov    rbx,rdi
    0x227f484: call   1ebe710 <GameCore::Definition::RandomEvent::~RandomEvent()@plt>
    0x227f489: mov    rdi,rbx
    0x227f48c: pop    rbx
    0x227f48d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227f3c0);
}

// XP2 pending 0x229c7f0
int32_t RandomEvent::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229c7f0: mov    eax,DWORD PTR [rdi+0x10]
    0x229c7f3: ret
    */
    ::xp2::unimplemented(0x229c7f0);
}

// XP2 pending 0x229cad0
void RandomEvent::SetDamageCollection(GameCore::Definition::RandomEvent_DamageReferenceCollection && damageCollection) {
    /* XP2 assembly
    0x229cad0: add    rdi,0xd0
    0x229cad7: jmp    1e86700 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage>&&)@plt>
    */
    ::xp2::unimplemented(0x229cad0);
}

// XP2 pending 0x229ce50
void RandomEvent::SetFrequencyCollection(GameCore::Definition::RandomEvent_FrequencyReferenceCollection && frequencyCollection) {
    /* XP2 assembly
    0x229ce50: add    rdi,0xe8
    0x229ce57: jmp    1e11900 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency>&&)@plt>
    */
    ::xp2::unimplemented(0x229ce50);
}

// XP2 pending 0x229cf10
void RandomEvent::SetNaturalWonderReference(const GameCore::Definition::Feature * naturalWonderReference) {
    /* XP2 assembly
    0x229cf10: mov    QWORD PTR [rdi+0x100],rsi
    0x229cf17: ret
    */
    ::xp2::unimplemented(0x229cf10);
}

// XP2 pending 0x229d200
void RandomEvent::SetPillagedImprovementCollection(GameCore::Definition::RandomEvent_PillagedImprovementReferenceCollection && pillagedImprovementCollection) {
    /* XP2 assembly
    0x229d200: add    rdi,0x108
    0x229d207: jmp    1f99350 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement>&&)@plt>
    */
    ::xp2::unimplemented(0x229d200);
}

// XP2 pending 0x229d580
void RandomEvent::SetTerrainCollection(GameCore::Definition::RandomEvent_TerrainReferenceCollection && terrainCollection) {
    /* XP2 assembly
    0x229d580: add    rdi,0x120
    0x229d587: jmp    1f1fa10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain>&&)@plt>
    */
    ::xp2::unimplemented(0x229d580);
}

// XP2 pending 0x229d900
void RandomEvent::SetYieldCollection(GameCore::Definition::RandomEvent_YieldReferenceCollection && yieldCollection) {
    /* XP2 assembly
    0x229d900: add    rdi,0x138
    0x229d907: jmp    1ea09d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield>&&)@plt>
    */
    ::xp2::unimplemented(0x229d900);
}

// XP2 pending 0x22f8830
void RandomEvent::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f8830: mov    DWORD PTR [rdi+0x14],esi
    0x22f8833: ret
    */
    ::xp2::unimplemented(0x22f8830);
}

// XP2 pending 0x231d9e0
void RandomEvent::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d9e0: push   r14
    0x231d9e2: push   rbx
    0x231d9e3: push   rax
    0x231d9e4: mov    r14,rsi
    0x231d9e7: mov    rbx,rdi
    0x231d9ea: call   1f3fe90 <GameCore::Definition::RandomEvent::GetTypeName() const@plt>
    0x231d9ef: mov    rdi,rbx
    0x231d9f2: mov    rsi,r14
    0x231d9f5: mov    rdx,rax
    0x231d9f8: add    rsp,0x8
    0x231d9fc: pop    rbx
    0x231d9fd: pop    r14
    0x231d9ff: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d9e0);
}

} // namespace GameCore::Definition
