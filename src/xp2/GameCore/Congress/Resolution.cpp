#include "xp2/GameCore/Congress/Resolution.hpp"

namespace xp2::GameCore::Congress {

// XP2 pending 0x280cdc0
String::Basic Resolution::GetTargetStringForUI() const {
    /* XP2 assembly
    0x280cdc0: push   rbx
    0x280cdc1: mov    rbx,rdi
    0x280cdc4: mov    rsi,QWORD PTR [rsi+0x208]
    0x280cdcb: test   rsi,rsi
    0x280cdce: je     280cddb
    0x280cdd0: mov    rax,QWORD PTR [rsi]
    0x280cdd3: mov    rdi,rbx
    0x280cdd6: call   QWORD PTR [rax+0x10]
    0x280cdd9: jmp    280cde3
    0x280cddb: mov    rdi,rbx
    0x280cdde: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x280cde3: mov    rax,rbx
    0x280cde6: pop    rbx
    0x280cde7: ret
    */
    xp2::unimplemented(0x280cdc0);
}

// XP2 pending 0x2c4f4c0
Resolution::~Resolution() {
    /* XP2 assembly
    0x2c4f4c0: add    rdi,0x208
    0x2c4f4c7: jmp    1f44090 <std::__1::shared_ptr<GameCore::Congress::ResolutionTarget>::~shared_ptr()@plt>
    */
    xp2::unimplemented(0x2c4f4c0);
}

// XP2 pending 0x2c50ec0
GameCore::Congress::Resolution & Resolution::operator=(const GameCore::Congress::Resolution &) {
    /* XP2 assembly
    0x2c50ec0: push   r14
    0x2c50ec2: push   rbx
    0x2c50ec3: sub    rsp,0x18
    0x2c50ec7: mov    r14,rsi
    0x2c50eca: mov    rbx,rdi
    0x2c50ecd: mov    edx,0x208
    0x2c50ed2: call   1e25e30 <memcpy@plt>
    0x2c50ed7: mov    rax,QWORD PTR [r14+0x208]
    0x2c50ede: mov    QWORD PTR [rsp+0x8],rax
    0x2c50ee3: mov    rcx,QWORD PTR [r14+0x210]
    0x2c50eea: mov    QWORD PTR [rsp+0x10],rcx
    0x2c50eef: test   rcx,rcx
    0x2c50ef2: je     2c50efd
    0x2c50ef4: lock add QWORD PTR [rcx+0x8],0x1
    0x2c50efd: mov    rcx,QWORD PTR [rbx+0x208]
    0x2c50f04: mov    QWORD PTR [rsp+0x8],rcx
    0x2c50f09: mov    QWORD PTR [rbx+0x208],rax
    0x2c50f10: mov    rax,QWORD PTR [rsp+0x10]
    0x2c50f15: mov    rcx,QWORD PTR [rbx+0x210]
    0x2c50f1c: mov    QWORD PTR [rsp+0x10],rcx
    0x2c50f21: mov    QWORD PTR [rbx+0x210],rax
    0x2c50f28: lea    rdi,[rsp+0x8]
    0x2c50f2d: call   1f44090 <std::__1::shared_ptr<GameCore::Congress::ResolutionTarget>::~shared_ptr()@plt>
    0x2c50f32: mov    rax,rbx
    0x2c50f35: add    rsp,0x18
    0x2c50f39: pop    rbx
    0x2c50f3a: pop    r14
    0x2c50f3c: ret
    */
    xp2::unimplemented(0x2c50ec0);
}

// XP2 pending 0x2c542a0
GameCore::Congress::Resolution & Resolution::operator=(GameCore::Congress::Resolution &&) {
    /* XP2 assembly
    0x2c542a0: push   r14
    0x2c542a2: push   rbx
    0x2c542a3: sub    rsp,0x18
    0x2c542a7: mov    r14,rsi
    0x2c542aa: mov    rbx,rdi
    0x2c542ad: mov    edx,0x208
    0x2c542b2: call   1e25e30 <memcpy@plt>
    0x2c542b7: mov    rax,QWORD PTR [r14+0x208]
    0x2c542be: mov    rcx,QWORD PTR [r14+0x210]
    0x2c542c5: xorps  xmm0,xmm0
    0x2c542c8: movups XMMWORD PTR [r14+0x208],xmm0
    0x2c542d0: mov    rdx,QWORD PTR [rbx+0x208]
    0x2c542d7: mov    QWORD PTR [rsp+0x8],rdx
    0x2c542dc: mov    QWORD PTR [rbx+0x208],rax
    0x2c542e3: mov    rax,QWORD PTR [rbx+0x210]
    0x2c542ea: mov    QWORD PTR [rsp+0x10],rax
    0x2c542ef: mov    QWORD PTR [rbx+0x210],rcx
    0x2c542f6: lea    rdi,[rsp+0x8]
    0x2c542fb: call   1f44090 <std::__1::shared_ptr<GameCore::Congress::ResolutionTarget>::~shared_ptr()@plt>
    0x2c54300: mov    rax,rbx
    0x2c54303: add    rsp,0x18
    0x2c54307: pop    rbx
    0x2c54308: pop    r14
    0x2c5430a: ret
    */
    xp2::unimplemented(0x2c542a0);
}

// XP2 pending 0x2c56780
void Resolution::LogVotes(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes) {
    /* XP2 assembly
    0x2c56780: push   rbp
    0x2c56781: push   r15
    0x2c56783: push   r14
    0x2c56785: push   r13
    0x2c56787: push   r12
    0x2c56789: push   rbx
    0x2c5678a: push   rax
    0x2c5678b: mov    r14d,ecx
    0x2c5678e: mov    r15d,edx
    0x2c56791: mov    rbx,rsi
    0x2c56794: mov    rbp,rdi
    0x2c56797: test   rbx,rbx
    0x2c5679a: je     2c56804
    0x2c5679c: mov    rax,QWORD PTR [rbx]
    0x2c5679f: mov    rdi,rbx
    0x2c567a2: call   QWORD PTR [rax+0x38]
    0x2c567a5: test   al,al
    0x2c567a7: je     2c56804
    0x2c567a9: mov    rax,QWORD PTR [rbx]
    0x2c567ac: mov    r13,QWORD PTR [rax+0x10]
    0x2c567b0: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2c567b5: mov    rdi,rax
    0x2c567b8: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2c567bd: mov    r12d,eax
    0x2c567c0: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x2c567c5: mov    esi,DWORD PTR [rbp+0x0]
    0x2c567c8: mov    rdi,rax
    0x2c567cb: call   1ef09f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::At(unsigned int) const@plt>
    0x2c567d0: mov    rdi,rax
    0x2c567d3: call   1f224d0 <GameCore::Definition::Resolution::GetResolutionType() const@plt>
    0x2c567d8: mov    rcx,rax
    0x2c567db: lea    rsi,[rip+0x31dc18]        # 2f743fa <typeinfo name for GameCore::Congress::ResolutionUnitOperationTarget+0x8a>
    0x2c567e2: xor    eax,eax
    0x2c567e4: mov    rdi,rbx
    0x2c567e7: mov    edx,r12d
    0x2c567ea: mov    r8d,r15d
    0x2c567ed: mov    r9d,r14d
    0x2c567f0: mov    r11,r13
    0x2c567f3: add    rsp,0x8
    0x2c567f7: pop    rbx
    0x2c567f8: pop    r12
    0x2c567fa: pop    r13
    0x2c567fc: pop    r14
    0x2c567fe: pop    r15
    0x2c56800: pop    rbp
    0x2c56801: jmp    r11
    0x2c56804: add    rsp,0x8
    0x2c56808: pop    rbx
    0x2c56809: pop    r12
    0x2c5680b: pop    r13
    0x2c5680d: pop    r14
    0x2c5680f: pop    r15
    0x2c56811: pop    rbp
    0x2c56812: ret
    */
    xp2::unimplemented(0x2c56780);
}

// XP2 pending 0x2c56820
void Resolution::LogBids(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes) {
    /* XP2 assembly
    0x2c56820: push   rbp
    0x2c56821: push   r15
    0x2c56823: push   r14
    0x2c56825: push   r13
    0x2c56827: push   r12
    0x2c56829: push   rbx
    0x2c5682a: push   rax
    0x2c5682b: mov    r14d,ecx
    0x2c5682e: mov    r15d,edx
    0x2c56831: mov    rbx,rsi
    0x2c56834: mov    rbp,rdi
    0x2c56837: test   rbx,rbx
    0x2c5683a: je     2c568a4
    0x2c5683c: mov    rax,QWORD PTR [rbx]
    0x2c5683f: mov    rdi,rbx
    0x2c56842: call   QWORD PTR [rax+0x38]
    0x2c56845: test   al,al
    0x2c56847: je     2c568a4
    0x2c56849: mov    rax,QWORD PTR [rbx]
    0x2c5684c: mov    r13,QWORD PTR [rax+0x10]
    0x2c56850: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2c56855: mov    rdi,rax
    0x2c56858: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2c5685d: mov    r12d,eax
    0x2c56860: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x2c56865: mov    esi,DWORD PTR [rbp+0x0]
    0x2c56868: mov    rdi,rax
    0x2c5686b: call   1ef09f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::At(unsigned int) const@plt>
    0x2c56870: mov    rdi,rax
    0x2c56873: call   1f224d0 <GameCore::Definition::Resolution::GetResolutionType() const@plt>
    0x2c56878: mov    rcx,rax
    0x2c5687b: lea    rsi,[rip+0x31db8e]        # 2f74410 <typeinfo name for GameCore::Congress::ResolutionUnitOperationTarget+0xa0>
    0x2c56882: xor    eax,eax
    0x2c56884: mov    rdi,rbx
    0x2c56887: mov    edx,r12d
    0x2c5688a: mov    r8d,r15d
    0x2c5688d: mov    r9d,r14d
    0x2c56890: mov    r11,r13
    0x2c56893: add    rsp,0x8
    0x2c56897: pop    rbx
    0x2c56898: pop    r12
    0x2c5689a: pop    r13
    0x2c5689c: pop    r14
    0x2c5689e: pop    r15
    0x2c568a0: pop    rbp
    0x2c568a1: jmp    r11
    0x2c568a4: add    rsp,0x8
    0x2c568a8: pop    rbx
    0x2c568a9: pop    r12
    0x2c568ab: pop    r13
    0x2c568ad: pop    r14
    0x2c568af: pop    r15
    0x2c568b1: pop    rbp
    0x2c568b2: ret
    */
    xp2::unimplemented(0x2c56820);
}

// XP2 pending 0x2c568c0
void Resolution::LogOptionsChosen(GameCore::PlayerTypes player, int option, int target) {
    /* XP2 assembly
    0x2c568c0: push   rbp
    0x2c568c1: push   r15
    0x2c568c3: push   r14
    0x2c568c5: push   r13
    0x2c568c7: push   r12
    0x2c568c9: push   rbx
    0x2c568ca: sub    rsp,0x18
    0x2c568ce: mov    r12d,ecx
    0x2c568d1: mov    r14d,edx
    0x2c568d4: mov    r15d,esi
    0x2c568d7: mov    rbx,rdi
    0x2c568da: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2c568df: mov    rcx,QWORD PTR [rax]
    0x2c568e2: mov    esi,0xab763662
    0x2c568e7: mov    rdi,rax
    0x2c568ea: call   QWORD PTR [rcx+0x48]
    0x2c568ed: mov    rbp,rax
    0x2c568f0: test   rbp,rbp
    0x2c568f3: je     2c56957
    0x2c568f5: mov    rax,QWORD PTR [rbp+0x0]
    0x2c568f9: mov    rdi,rbp
    0x2c568fc: call   QWORD PTR [rax+0x38]
    0x2c568ff: test   al,al
    0x2c56901: je     2c56957
    0x2c56903: mov    rax,QWORD PTR [rbp+0x0]
    0x2c56907: mov    rax,QWORD PTR [rax+0x10]
    0x2c5690b: mov    QWORD PTR [rsp+0x10],rax
    0x2c56910: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2c56915: mov    rdi,rax
    0x2c56918: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2c5691d: mov    r13d,eax
    0x2c56920: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x2c56925: mov    esi,DWORD PTR [rbx]
    0x2c56927: mov    rdi,rax
    0x2c5692a: call   1ef09f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::At(unsigned int) const@plt>
    0x2c5692f: mov    rdi,rax
    0x2c56932: call   1f224d0 <GameCore::Definition::Resolution::GetResolutionType() const@plt>
    0x2c56937: mov    rcx,rax
    0x2c5693a: mov    DWORD PTR [rsp],r12d
    0x2c5693e: lea    rsi,[rip+0x31dae3]        # 2f74428 <typeinfo name for GameCore::Congress::ResolutionUnitOperationTarget+0xb8>
    0x2c56945: xor    eax,eax
    0x2c56947: mov    rdi,rbp
    0x2c5694a: mov    edx,r13d
    0x2c5694d: mov    r8d,r15d
    0x2c56950: mov    r9d,r14d
    0x2c56953: call   QWORD PTR [rsp+0x10]
    0x2c56957: add    rsp,0x18
    0x2c5695b: pop    rbx
    0x2c5695c: pop    r12
    0x2c5695e: pop    r13
    0x2c56960: pop    r14
    0x2c56962: pop    r15
    0x2c56964: pop    rbp
    0x2c56965: ret
    */
    xp2::unimplemented(0x2c568c0);
}

// XP2 pending 0x2c58420
void Resolution::GetResolutionTargets(GameCore::PlayerTypes player, xp2::Type<"GameCore::Congress::Resolution::PossibleResolutionVector<String::BasicT<String::BasicStringAlloc, ASCII> >"> & output, xp2::Specialization<"String::BasicT<String::BasicStringAlloc, ASCII>">) const {
    /* XP2 assembly
    0x2c58420: cmp    esi,0x3f
    0x2c58423: ja     2c5843a
    0x2c58425: mov    rdi,QWORD PTR [rdi+0x208]
    0x2c5842c: test   rdi,rdi
    0x2c5842f: je     2c5843a
    0x2c58431: mov    rax,QWORD PTR [rdi]
    0x2c58434: mov    rax,QWORD PTR [rax+0x20]
    0x2c58438: jmp    rax
    0x2c5843a: ret
    */
    xp2::unimplemented(0x2c58420);
}

// XP2 pending 0x2c58440
void Resolution::GetResolutionTargetsForUI(GameCore::PlayerTypes player, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c58440: cmp    esi,0x3f
    0x2c58443: ja     2c5845a
    0x2c58445: mov    rdi,QWORD PTR [rdi+0x208]
    0x2c5844c: test   rdi,rdi
    0x2c5844f: je     2c5845a
    0x2c58451: mov    rax,QWORD PTR [rdi]
    0x2c58454: mov    rax,QWORD PTR [rax+0x28]
    0x2c58458: jmp    rax
    0x2c5845a: ret
    */
    xp2::unimplemented(0x2c58440);
}

// XP2 pending 0x2c58460
void Resolution::GetChosenTargetsForUI(xp2::Type<"Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64>"> & output) const {
    /* XP2 assembly
    0x2c58460: mov    rdi,QWORD PTR [rdi+0x208]
    0x2c58467: mov    rax,QWORD PTR [rdi]
    0x2c5846a: mov    rax,QWORD PTR [rax+0x150]
    0x2c58471: jmp    rax
    */
    xp2::unimplemented(0x2c58460);
}

} // namespace xp2::GameCore::Congress
