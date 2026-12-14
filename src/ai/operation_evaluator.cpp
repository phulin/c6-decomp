
#if 0 // XP2 scaffold
// GameCore::AI::Operation::OperationEvaluator
// XP2 pending 0x2159710
GameCore::AI::Operation::OperationEvaluator::OperationEvaluator(const GameCore::AI::Operation::OperationEvaluator &) {
    /* XP2 assembly
    0x2159710: push   r14
    0x2159712: push   rbx
    0x2159713: push   rax
    0x2159714: mov    r14,rsi
    0x2159717: mov    rbx,rdi
    0x215971a: call   1ea7950 <Platform::Job::Job(Platform::Job const&)@plt>
    0x215971f: mov    rax,QWORD PTR [rip+0x19c1e1a]        # 3b1b540 <vtable for GameCore::AI::Operation::OperationEvaluator+0xfc720>
    0x2159726: add    rax,0x10
    0x215972a: mov    QWORD PTR [rbx],rax
    0x215972d: mov    rax,QWORD PTR [r14+0x38]
    0x2159731: mov    QWORD PTR [rbx+0x38],rax
    0x2159735: movups xmm0,XMMWORD PTR [r14+0x28]
    0x215973a: movups XMMWORD PTR [rbx+0x28],xmm0
    0x215973e: lea    rdi,[rbx+0x40]
    0x2159742: lea    rsi,[r14+0x40]
    0x2159746: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x215974b: movups xmm0,XMMWORD PTR [r14+0x48]
    0x2159750: movups XMMWORD PTR [rbx+0x48],xmm0
    0x2159754: lea    rdi,[rbx+0x58]
    0x2159758: lea    rsi,[r14+0x58]
    0x215975c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2159761: lea    rdi,[rbx+0x5c]
    0x2159765: lea    rsi,[r14+0x5c]
    0x2159769: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x215976e: add    rbx,0x64
    0x2159772: add    r14,0x64
    0x2159776: mov    rdi,rbx
    0x2159779: mov    rsi,r14
    0x215977c: add    rsp,0x8
    0x2159780: pop    rbx
    0x2159781: pop    r14
    0x2159783: jmp    1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2159788: mov    r14,rax
    0x215978b: mov    rdi,rbx
    0x215978e: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2159793: mov    rdi,r14
    0x2159796: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2159710";
}
// XP2 pending 0x216fe00
GameCore::AI::Operation::OperationEvaluator::OperationEvaluator(const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x216fe00: push   r14
    0x216fe02: push   rbx
    0x216fe03: push   rax
    0x216fe04: mov    r14,rsi
    0x216fe07: mov    rbx,rdi
    0x216fe0a: call   1f4b010 <Platform::Job::Job()@plt>
    0x216fe0f: mov    rax,QWORD PTR [rip+0x19ab72a]        # 3b1b540 <vtable for GameCore::AI::Operation::OperationEvaluator+0xfc720>
    0x216fe16: add    rax,0x10
    0x216fe1a: mov    QWORD PTR [rbx],rax
    0x216fe1d: mov    QWORD PTR [rbx+0x28],0x0
    0x216fe25: mov    QWORD PTR [rbx+0x30],r14
    0x216fe29: mov    QWORD PTR [rbx+0x38],0x0
    0x216fe31: lea    rdi,[rbx+0x40]
    0x216fe35: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x216fe3a: mov    QWORD PTR [rbx+0x48],0xffffffffffffffff
    0x216fe42: mov    BYTE PTR [rbx+0x50],0x0
    0x216fe46: mov    DWORD PTR [rbx+0x54],0x0
    0x216fe4d: lea    rdi,[rbx+0x58]
    0x216fe51: xor    esi,esi
    0x216fe53: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x216fe58: lea    rdi,[rbx+0x5c]
    0x216fe5c: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x216fe61: lea    rdi,[rbx+0x64]
    0x216fe65: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x216fe6a: add    rsp,0x8
    0x216fe6e: pop    rbx
    0x216fe6f: pop    r14
    0x216fe71: ret
    0x216fe72: mov    r14,rax
    0x216fe75: mov    rdi,rbx
    0x216fe78: call   1e147b0 <Platform::Job::~Job()@plt>
    0x216fe7d: mov    rdi,r14
    0x216fe80: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x216fe00";
}
// XP2 pending 0x216fe90
GameCore::AI::Operation::OperationEvaluator::~OperationEvaluator() {
    /* XP2 assembly
    0x216fe90: jmp    1e147b0 <Platform::Job::~Job()@plt>
    */
    throw "TODO: reconstruct 0x216fe90";
}
// XP2 pending 0x216fea0
GameCore::AI::Operation::OperationEvaluator::~OperationEvaluator() {
    /* XP2 assembly
    0x216fea0: push   rbx
    0x216fea1: mov    rbx,rdi
    0x216fea4: call   1f57450 <GameCore::AI::Operation::OperationEvaluator::~OperationEvaluator()@plt>
    0x216fea9: mov    rdi,rbx
    0x216feac: pop    rbx
    0x216fead: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x216fea0";
}
// XP2 pending 0x216fec0
void GameCore::AI::Operation::OperationEvaluator::Reset() {
    /* XP2 assembly
    0x216fec0: mov    QWORD PTR [rdi+0x28],0x0
    0x216fec8: mov    QWORD PTR [rdi+0x38],0x0
    0x216fed0: mov    DWORD PTR [rdi+0x4c],0xffffffff
    0x216fed7: ret
    */
    throw "TODO: reconstruct 0x216fec0";
}
// XP2 pending 0x216fee0
void GameCore::AI::Operation::OperationEvaluator::Initialize(const GameCore::AI::Operation::OperationDef & op, GameCore::PlayerTypes enemy) {
    /* XP2 assembly
    0x216fee0: push   rbp
    0x216fee1: push   rbx
    0x216fee2: push   rax
    0x216fee3: mov    ebp,edx
    0x216fee5: mov    rbx,rdi
    0x216fee8: mov    QWORD PTR [rbx+0x28],rsi
    0x216feec: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x216fef1: mov    rdi,rax
    0x216fef4: mov    esi,ebp
    0x216fef6: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x216fefb: mov    QWORD PTR [rbx+0x38],rax
    0x216feff: mov    BYTE PTR [rbx+0x50],0x0
    0x216ff03: mov    DWORD PTR [rbx+0x4c],0xffffffff
    0x216ff0a: add    rsp,0x8
    0x216ff0e: pop    rbx
    0x216ff0f: pop    rbp
    0x216ff10: ret
    */
    throw "TODO: reconstruct 0x216fee0";
}
// XP2 pending 0x216ff20
void GameCore::AI::Operation::OperationEvaluator::SetBackupTargetSearch(const GameCore::PlotCoord & searchFrom, int searchStrength, GameCore::AI::Operation::Operation * op) {
    /* XP2 assembly
    0x216ff20: push   rbx
    0x216ff21: mov    rbx,rdi
    0x216ff24: mov    rax,QWORD PTR [rsi]
    0x216ff27: mov    QWORD PTR [rbx+0x40],rax
    0x216ff2b: mov    DWORD PTR [rbx+0x48],edx
    0x216ff2e: mov    rdi,rcx
    0x216ff31: call   1e0b8c0 <GameCore::AI::Operation::Operation::GetControlId() const@plt>
    0x216ff36: mov    DWORD PTR [rbx+0x4c],eax
    0x216ff39: pop    rbx
    0x216ff3a: ret
    */
    throw "TODO: reconstruct 0x216ff20";
}
// XP2 pending 0x216ff40
void GameCore::AI::Operation::OperationEvaluator::Execute(const uint32 threadId) {
    /* XP2 assembly
    0x216ff40: push   rbp
    0x216ff41: push   r15
    0x216ff43: push   r14
    0x216ff45: push   r13
    0x216ff47: push   r12
    0x216ff49: push   rbx
    0x216ff4a: sub    rsp,0xa8
    0x216ff51: mov    rbp,rdi
    0x216ff54: mov    rax,QWORD PTR [rbp+0x28]
    0x216ff58: test   rax,rax
    0x216ff5b: je     216ffcb
    0x216ff5d: mov    rbx,QWORD PTR [rbp+0x30]
    0x216ff61: test   rbx,rbx
    0x216ff64: je     216ffcb
    0x216ff66: cmp    BYTE PTR [rax+0x79],0x0
    0x216ff6a: je     216ff88
    0x216ff6c: mov    rdi,QWORD PTR [rbp+0x38]
    0x216ff70: test   rdi,rdi
    0x216ff73: je     216ffcb
    0x216ff75: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x216ff7a: mov    rdi,rbx
    0x216ff7d: mov    esi,eax
    0x216ff7f: call   1f09ab0 <GameCore::Player::Instance::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x216ff84: test   al,al
    0x216ff86: je     216ffcb
    0x216ff88: mov    rax,QWORD PTR [rbp+0x28]
    0x216ff8c: cmp    BYTE PTR [rax+0x7a],0x0
    0x216ff90: je     216ffa7
    0x216ff92: mov    rdi,QWORD PTR [rbp+0x30]
    0x216ff96: call   1f63ed0 <GameCore::Player::Instance::GetWMDs() const@plt>
    0x216ff9b: mov    rdi,rax
    0x216ff9e: call   1f8fe50 <GameCore::Player::WMDs::GetAllWMDCounts() const@plt>
    0x216ffa3: test   eax,eax
    0x216ffa5: jle    216ffcb
    0x216ffa7: mov    rax,QWORD PTR [rbp+0x28]
    0x216ffab: cmp    DWORD PTR [rax+0x7c],0x0
    0x216ffaf: jle    216ffe1
    0x216ffb1: mov    rdi,QWORD PTR [rbp+0x30]
    0x216ffb5: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x216ffba: mov    rdi,rax
    0x216ffbd: call   1f135f0 <GameCore::Player::Units::GetCount() const@plt>
    0x216ffc2: mov    rcx,QWORD PTR [rbp+0x28]
    0x216ffc6: cmp    eax,DWORD PTR [rcx+0x7c]
    0x216ffc9: jae    216ffe1
    0x216ffcb: mov    BYTE PTR [rbp+0x50],0x0
    0x216ffcf: add    rsp,0xa8
    0x216ffd6: pop    rbx
    0x216ffd7: pop    r12
    0x216ffd9: pop    r13
    0x216ffdb: pop    r14
    0x216ffdd: pop    r15
    0x216ffdf: pop    rbp
    0x216ffe0: ret
    0x216ffe1: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x216ffe6: mov    r14,rax
    0x216ffe9: mov    rdi,QWORD PTR [rbp+0x30]
    0x216ffed: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x216fff2: mov    rdi,rax
    0x216fff5: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x216fffa: mov    QWORD PTR [rsp+0x68],rax
    0x216ffff: mov    DWORD PTR [rbp+0x54],0xbf800000
    0x2170006: mov    DWORD PTR [rsp+0x2c],0x0
    0x217000e: mov    DWORD PTR [rsp+0x1c],0x0
    0x2170016: lea    rbx,[rsp+0x10]
    0x217001b: mov    rdi,rbx
    0x217001e: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2170023: mov    QWORD PTR [rsp+0x30],rbp
    0x2170028: lea    rbp,[rsp+0x8]
    0x217002d: xor    esi,esi
    0x217002f: mov    rdi,rbp
    0x2170032: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2170037: lea    rsi,[rsp+0x2c]
    0x217003c: lea    rcx,[rsp+0x1c]
    0x2170041: mov    rdi,QWORD PTR [rsp+0x30]
    0x2170046: mov    rdx,rbx
    0x2170049: mov    r8,rbp
    0x217004c: mov    rbp,QWORD PTR [rsp+0x30]
    0x2170051: call   1ea9230 <GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const@plt>
    0x2170056: test   al,al
    0x2170058: je     216ffcf
    0x217005e: lea    r12,[rbp+0x40]
    0x2170062: lea    rax,[rbp+0x64]
    0x2170066: mov    QWORD PTR [rsp+0x60],rax
    0x217006b: lea    rax,[rbp+0x58]
    0x217006f: mov    QWORD PTR [rsp+0x38],rax
    0x2170074: lea    r13,[rsp+0x10]
    0x2170079: lea    rbx,[rsp+0x48]
    0x217007e: mov    QWORD PTR [rsp+0x80],r14
    0x2170086: mov    QWORD PTR [rsp+0x78],r12
    0x217008b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2170090: cmp    QWORD PTR [rbp+0x38],0x0
    0x2170095: je     21700b6
    0x2170097: xor    esi,esi
    0x2170099: mov    rdi,rbx
    0x217009c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21700a1: lea    rdi,[rsp+0x8]
    0x21700a6: mov    rsi,rbx
    0x21700a9: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x21700ae: test   al,al
    0x21700b0: jne    21704ef
    0x21700b6: mov    rax,QWORD PTR [r14]
    0x21700b9: mov    rdi,r14
    0x21700bc: mov    rsi,r13
    0x21700bf: call   QWORD PTR [rax+0x78]
    0x21700c2: test   rax,rax
    0x21700c5: jne    21700dd
    0x21700c7: mov    rcx,QWORD PTR [rbp+0x28]
    0x21700cb: mov    edx,DWORD PTR [rcx+0x28]
    0x21700ce: mov    rcx,QWORD PTR [rip+0x19aff73]        # 3b20048 <GameCore::AI::TARGET_SCRIPT_SUPPLIED-0xe0898>
    0x21700d5: cmp    edx,DWORD PTR [rcx]
    0x21700d7: jne    216ffcf
    0x21700dd: mov    QWORD PTR [rsp+0x70],rax
    0x21700e2: mov    rdi,QWORD PTR [rbp+0x30]
    0x21700e6: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x21700eb: mov    rdi,rax
    0x21700ee: call   1e25b40 <GameCore::AI::Targets::GetOperationStartPoints() const@plt>
    0x21700f3: mov    rbx,rax
    0x21700f6: mov    rdi,rbx
    0x21700f9: call   1f78eb0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21700fe: mov    r15,rax
    0x2170101: mov    rdi,rbx
    0x2170104: call   1e3acf0 <Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2170109: mov    QWORD PTR [rsp+0x88],rax
    0x2170111: cmp    r15,rax
    0x2170114: je     21704a8
    0x217011a: mov    eax,DWORD PTR [rsp+0x1c]
    0x217011e: mov    DWORD PTR [rsp+0x44],eax
    0x2170122: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2170130: lea    rdi,[rsp+0x20]
    0x2170135: mov    rsi,r15
    0x2170138: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x217013d: mov    rdi,r12
    0x2170140: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2170145: test   al,al
    0x2170147: je     2170152
    0x2170149: mov    rax,QWORD PTR [r12]
    0x217014d: mov    QWORD PTR [rsp+0x20],rax
    0x2170152: mov    rdi,r14
    0x2170155: lea    rsi,[rsp+0x20]
    0x217015a: mov    rdx,r13
    0x217015d: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2170162: mov    DWORD PTR [rsp+0x4],eax
    0x2170166: test   eax,eax
    0x2170168: jne    2170180
    0x217016a: mov    rax,QWORD PTR [rbp+0x28]
    0x217016e: mov    eax,DWORD PTR [rax+0x28]
    0x2170171: mov    rcx,QWORD PTR [rip+0x199c710]        # 3b0c888 <GameCore::AI::TARGET_MY_CITY-0xf4010>
    0x2170178: cmp    eax,DWORD PTR [rcx]
    0x217017a: jne    2170496
    0x2170180: mov    rax,QWORD PTR [r14]
    0x2170183: mov    rdi,r14
    0x2170186: lea    rsi,[rsp+0x20]
    0x217018b: call   QWORD PTR [rax+0x78]
    0x217018e: mov    rbx,rax
    0x2170191: test   rbx,rbx
    0x2170194: je     2170496
    0x217019a: mov    rax,QWORD PTR [rbp+0x28]
    0x217019e: mov    eax,DWORD PTR [rax+0x28]
    0x21701a1: mov    rcx,QWORD PTR [rip+0x19afea0]        # 3b20048 <GameCore::AI::TARGET_SCRIPT_SUPPLIED-0xe0898>
    0x21701a8: cmp    eax,DWORD PTR [rcx]
    0x21701aa: je     2170220
    0x21701ac: mov    rdi,rbx
    0x21701af: call   1f3a0b0 <GameCore::Map::Plot::Instance::GetArea() const@plt>
    0x21701b4: mov    rbp,rax
    0x21701b7: mov    r13,QWORD PTR [rsp+0x70]
    0x21701bc: mov    rdi,r13
    0x21701bf: call   1f3a0b0 <GameCore::Map::Plot::Instance::GetArea() const@plt>
    0x21701c4: cmp    rbp,rax
    0x21701c7: je     21701d7
    0x21701c9: mov    rbp,QWORD PTR [rsp+0x30]
    0x21701ce: mov    rax,QWORD PTR [rbp+0x28]
    0x21701d2: mov    eax,DWORD PTR [rax+0x68]
    0x21701d5: jmp    2170200
    0x21701d7: mov    rdi,rbx
    0x21701da: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x21701df: mov    rbx,rax
    0x21701e2: mov    rdi,r13
    0x21701e5: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x21701ea: mov    rbp,QWORD PTR [rsp+0x30]
    0x21701ef: mov    rcx,QWORD PTR [rbp+0x28]
    0x21701f3: cmp    rbx,rax
    0x21701f6: je     21701fd
    0x21701f8: mov    eax,DWORD PTR [rcx+0x64]
    0x21701fb: jmp    2170200
    0x21701fd: mov    eax,DWORD PTR [rcx+0x60]
    0x2170200: test   eax,eax
    0x2170202: lea    r13,[rsp+0x10]
    0x2170207: js     2170220
    0x2170209: cmp    DWORD PTR [rsp+0x4],eax
    0x217020d: jg     2170496
    0x2170213: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2170220: mov    r13d,DWORD PTR [rbp+0x48]
    0x2170224: test   r13d,r13d
    0x2170227: jns    2170271
    0x2170229: lea    rbx,[rsp+0x48]
    0x217022e: mov    rdi,rbx
    0x2170231: call   1effc20 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2170236: mov    rdi,QWORD PTR [rbp+0x30]
    0x217023a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x217023f: mov    ecx,0xa
    0x2170244: mov    r9d,0x0
    0x217024a: mov    rdi,QWORD PTR [rsp+0x68]
    0x217024f: mov    esi,eax
    0x2170251: lea    rdx,[rsp+0x20]
    0x2170256: mov    r8,rbx
    0x2170259: push   0x0
    0x217025b: push   0x2
    0x217025d: call   1e7c6f0 <GameCore::AI::CivKnowledge::GetArmyAt(GameCore::PlayerTypes, GameCore::PlotCoord const&, unsigned int, Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, int, unsigned int, bool) const@plt>
    0x2170262: add    rsp,0x10
    0x2170266: mov    r13d,eax
    0x2170269: mov    rdi,rbx
    0x217026c: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2170271: mov    rdi,QWORD PTR [rbp+0x38]
    0x2170275: test   rdi,rdi
    0x2170278: je     2170298
    0x217027a: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x217027f: mov    rdi,rax
    0x2170282: call   1e57970 <GameCore::Player::Stats::GetMaxMeleeStrengthTrained() const@plt>
    0x2170287: mov    r12d,eax
    0x217028a: test   r12d,r12d
    0x217028d: mov    ebx,0x1
    0x2170292: cmovle r12d,ebx
    0x2170296: jmp    21702a3
    0x2170298: mov    r12d,0x1
    0x217029e: mov    ebx,0x1
    0x21702a3: mov    rdi,QWORD PTR [rbp+0x30]
    0x21702a7: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21702ac: mov    rdi,rax
    0x21702af: call   1e57970 <GameCore::Player::Stats::GetMaxMeleeStrengthTrained() const@plt>
    0x21702b4: mov    r14d,eax
    0x21702b7: test   r14d,r14d
    0x21702ba: cmovle r14d,ebx
    0x21702be: cmp    r14d,r12d
    0x21702c1: mov    eax,r12d
    0x21702c4: cmovle eax,r14d
    0x21702c8: mov    ecx,r13d
    0x21702cb: mov    edx,DWORD PTR [rsp+0x44]
    0x21702cf: sub    ecx,edx
    0x21702d1: cvtsi2ss xmm0,ecx
    0x21702d5: cvtsi2ss xmm1,eax
    0x21702d9: divss  xmm0,xmm1
    0x21702dd: addss  xmm0,DWORD PTR [rip+0xc8a987]        # 2dfac6c <_fini+0xc98>
    0x21702e5: mov    eax,edx
    0x21702e7: sub    eax,r13d
    0x21702ea: mov    ecx,0x0
    0x21702ef: cmovs  eax,ecx
    0x21702f2: mulss  xmm0,DWORD PTR [rip+0xc8c05a]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21702fa: movss  xmm1,DWORD PTR [rip+0xcbcf36]        # 2e2d238 <typeinfo name for FAutoVariable<bool, GameCore::AI::Operation::Operation>+0x38>
    0x2170302: movaps xmm2,xmm1
    0x2170305: mov    ecx,DWORD PTR [rsp+0x4]
    0x2170309: xorps  xmm1,xmm1
    0x217030c: cvtsi2ss xmm1,ecx
    0x2170310: minss  xmm2,xmm0
    0x2170314: movss  DWORD PTR [rsp+0x4],xmm2
    0x217031a: mulss  xmm1,DWORD PTR [rip+0xc9aab6]        # 2e0add8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x38>
    0x2170322: cvttss2si ecx,xmm1
    0x2170326: add    ecx,eax
    0x2170328: xorps  xmm1,xmm1
    0x217032b: cvtsi2ss xmm1,ecx
    0x217032f: movss  xmm0,DWORD PTR [rip+0xcbcf05]        # 2e2d23c <typeinfo name for FAutoVariable<bool, GameCore::AI::Operation::Operation>+0x3c>
    0x2170337: call   1eb3400 <powf@plt>
    0x217033c: mulss  xmm0,DWORD PTR [rsp+0x4]
    0x2170342: movss  DWORD PTR [rsp+0x48],xmm0
    0x2170348: cmp    QWORD PTR [rbp+0x38],0x0
    0x217034d: lea    r13,[rsp+0x10]
    0x2170352: je     21703b6
    0x2170354: mov    eax,r14d
    0x2170357: sub    eax,r12d
    0x217035a: jge    217038a
    0x217035c: sub    r12d,r14d
    0x217035f: xorps  xmm1,xmm1
    0x2170362: cvtsi2ss xmm1,r12d
    0x2170367: mulss  xmm1,DWORD PTR [rip+0xcbced5]        # 2e2d244 <typeinfo name for FAutoVariable<bool, GameCore::AI::Operation::Operation>+0x44>
    0x217036f: divss  xmm1,DWORD PTR [rip+0xcbcec9]        # 2e2d240 <typeinfo name for FAutoVariable<bool, GameCore::AI::Operation::Operation>+0x40>
    0x2170377: addss  xmm1,DWORD PTR [rip+0xc8a8ed]        # 2dfac6c <_fini+0xc98>
    0x217037f: ucomiss xmm0,xmm1
    0x2170382: jbe    21703ae
    0x2170384: movd   eax,xmm1
    0x2170388: jmp    21703b2
    0x217038a: xorps  xmm1,xmm1
    0x217038d: cvtsi2ss xmm1,eax
    0x2170391: mulss  xmm1,DWORD PTR [rip+0xc9aa3f]        # 2e0add8 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x38>
    0x2170399: divss  xmm1,DWORD PTR [rip+0xcbce9f]        # 2e2d240 <typeinfo name for FAutoVariable<bool, GameCore::AI::Operation::Operation>+0x40>
    0x21703a1: minss  xmm1,DWORD PTR [rip+0xc8a8c3]        # 2dfac6c <_fini+0xc98>
    0x21703a9: ucomiss xmm1,xmm0
    0x21703ac: ja     2170384
    0x21703ae: mov    eax,DWORD PTR [rsp+0x48]
    0x21703b2: mov    DWORD PTR [rsp+0x48],eax
    0x21703b6: mov    rax,QWORD PTR [rbp+0x28]
    0x21703ba: movss  xmm0,DWORD PTR [rax+0x74]
    0x21703bf: xorps  xmm1,xmm1
    0x21703c2: ucomiss xmm1,xmm0
    0x21703c5: mov    ebx,DWORD PTR [rsp+0x48]
    0x21703c9: movd   xmm1,ebx
    0x21703cd: jae    21703d8
    0x21703cf: ucomiss xmm1,xmm0
    0x21703d2: jbe    217047d
    0x21703d8: mov    rdi,QWORD PTR [rsp+0x60]
    0x21703dd: movd   DWORD PTR [rsp+0x4],xmm1
    0x21703e3: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x21703e8: movss  xmm0,DWORD PTR [rsp+0x4]
    0x21703ee: test   al,al
    0x21703f0: je     2170455
    0x21703f2: lea    r14,[rsp+0xa0]
    0x21703fa: mov    rdi,r14
    0x21703fd: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2170402: lea    r12,[rsp+0x40]
    0x2170407: mov    rdi,r12
    0x217040a: lea    rsi,[rsp+0x8]
    0x217040f: mov    rdx,r14
    0x2170412: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2170417: movss  xmm0,DWORD PTR [rbp+0x54]
    0x217041c: lea    r14,[rsp+0x90]
    0x2170424: mov    rdi,r14
    0x2170427: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x217042c: lea    r12,[rsp+0x98]
    0x2170434: mov    rdi,r12
    0x2170437: mov    rsi,QWORD PTR [rsp+0x38]
    0x217043c: mov    rdx,r14
    0x217043f: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2170444: lea    rdi,[rsp+0x40]
    0x2170449: mov    rsi,r12
    0x217044c: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x2170451: test   al,al
    0x2170453: je     217047d
    0x2170455: mov    BYTE PTR [rbp+0x50],0x1
    0x2170459: mov    DWORD PTR [rbp+0x54],ebx
    0x217045c: mov    rax,QWORD PTR [rsp+0x10]
    0x2170461: mov    QWORD PTR [rbp+0x64],rax
    0x2170465: mov    rax,QWORD PTR [rsp+0x20]
    0x217046a: mov    QWORD PTR [rbp+0x5c],rax
    0x217046e: mov    rdi,QWORD PTR [rsp+0x38]
    0x2170473: lea    rsi,[rsp+0x8]
    0x2170478: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x217047d: mov    r12,QWORD PTR [rsp+0x78]
    0x2170482: mov    rdi,r12
    0x2170485: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x217048a: test   al,al
    0x217048c: mov    r14,QWORD PTR [rsp+0x80]
    0x2170494: jne    21704a8
    0x2170496: add    r15,0x8
    0x217049a: cmp    QWORD PTR [rsp+0x88],r15
    0x21704a2: jne    2170130
    0x21704a8: mov    rax,QWORD PTR [rbp+0x28]
    0x21704ac: mov    eax,DWORD PTR [rax+0x28]
    0x21704af: mov    rcx,QWORD PTR [rip+0x19afb92]        # 3b20048 <GameCore::AI::TARGET_SCRIPT_SUPPLIED-0xe0898>
    0x21704b6: cmp    eax,DWORD PTR [rcx]
    0x21704b8: lea    rbx,[rsp+0x48]
    0x21704bd: jne    21704ef
    0x21704bf: mov    DWORD PTR [rbp+0x54],0x3f800000
    0x21704c6: mov    rax,QWORD PTR [rsp+0x10]
    0x21704cb: mov    QWORD PTR [rbp+0x64],rax
    0x21704cf: mov    QWORD PTR [rbp+0x5c],rax
    0x21704d3: mov    rdi,QWORD PTR [rsp+0x38]
    0x21704d8: lea    rsi,[rsp+0x8]
    0x21704dd: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21704e2: mov    rdi,QWORD PTR [rsp+0x60]
    0x21704e7: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x21704ec: mov    BYTE PTR [rbp+0x50],al
    0x21704ef: mov    rdi,rbp
    0x21704f2: lea    rsi,[rsp+0x2c]
    0x21704f7: mov    rdx,r13
    0x21704fa: lea    rcx,[rsp+0x1c]
    0x21704ff: lea    r8,[rsp+0x8]
    0x2170504: call   1ea9230 <GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const@plt>
    0x2170509: test   al,al
    0x217050b: jne    2170090
    0x2170511: jmp    216ffcf
    0x2170516: mov    rbx,rax
    0x2170519: lea    rdi,[rsp+0x48]
    0x217051e: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2170523: mov    rdi,rbx
    0x2170526: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x216ff40";
}
// XP2 pending 0x214ebc0
bool GameCore::AI::Operation::OperationEvaluator::IsValid() const {
    /* XP2 assembly
    0x214ebc0: mov    al,BYTE PTR [rdi+0x50]
    0x214ebc3: ret
    */
    throw "TODO: reconstruct 0x214ebc0";
}
// XP2 pending 0x214eba0
GameCore::IDType GameCore::AI::Operation::OperationEvaluator::GetRunningOperation() const {
    /* XP2 assembly
    0x214eba0: mov    eax,DWORD PTR [rdi+0x4c]
    0x214eba3: ret
    */
    throw "TODO: reconstruct 0x214eba0";
}
// XP2 pending 0x214f0e0
float GameCore::AI::Operation::OperationEvaluator::GetOdds() const {
    /* XP2 assembly
    0x214f0e0: movss  xmm0,DWORD PTR [rdi+0x54]
    0x214f0e5: ret
    */
    throw "TODO: reconstruct 0x214f0e0";
}
// XP2 pending 0x214f0f0
GameCore::FixedPoint GameCore::AI::Operation::OperationEvaluator::Value() const {
    /* XP2 assembly
    0x214f0f0: push   rbx
    0x214f0f1: mov    rbx,rdi
    0x214f0f4: add    rsi,0x58
    0x214f0f8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x214f0fd: mov    rax,rbx
    0x214f100: pop    rbx
    0x214f101: ret
    */
    throw "TODO: reconstruct 0x214f0f0";
}
// XP2 pending 0x214ebb0
const GameCore::AI::Operation::OperationDef * GameCore::AI::Operation::OperationEvaluator::GetOp() const {
    /* XP2 assembly
    0x214ebb0: mov    rax,QWORD PTR [rdi+0x28]
    0x214ebb4: ret
    */
    throw "TODO: reconstruct 0x214ebb0";
}
// XP2 pending 0x214ed30
const GameCore::PlotCoord & GameCore::AI::Operation::OperationEvaluator::GetTarget() const {
    /* XP2 assembly
    0x214ed30: lea    rax,[rdi+0x64]
    0x214ed34: ret
    */
    throw "TODO: reconstruct 0x214ed30";
}
// XP2 pending 0x214ed40
const GameCore::PlotCoord & GameCore::AI::Operation::OperationEvaluator::GetRally() const {
    /* XP2 assembly
    0x214ed40: lea    rax,[rdi+0x5c]
    0x214ed44: ret
    */
    throw "TODO: reconstruct 0x214ed40";
}
// XP2 pending 0x2171420
GameCore::PlayerTypes GameCore::AI::Operation::OperationEvaluator::GetEnemy() const {
    /* XP2 assembly
    0x2171420: mov    rdi,QWORD PTR [rdi+0x38]
    0x2171424: test   rdi,rdi
    0x2171427: je     217142e
    0x2171429: jmp    1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x217142e: mov    eax,0xffffffff
    0x2171433: ret
    */
    throw "TODO: reconstruct 0x2171420";
}
// XP2 pending 0x216fde0
void GameCore::AI::Operation::OperationEvaluator::StartupGame() {
    /* XP2 assembly
    0x216fde0: ret
    */
    throw "TODO: reconstruct 0x216fde0";
}
// XP2 pending 0x216fdf0
void GameCore::AI::Operation::OperationEvaluator::ShutdownGame() {
    /* XP2 assembly
    0x216fdf0: lea    rdi,[rip+0x1a91089]        # 3c00e80 <GameCore::AI::Operation::ms_kVariantManager>
    0x216fdf7: jmp    1e45800 <Data::VariantManager::Clear()@plt>
    */
    throw "TODO: reconstruct 0x216fdf0";
}
// XP2 pending 0x2170530
bool GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int & i, GameCore::PlotCoord & location, int & strength, GameCore::FixedPoint & targetValue) const {
    /* XP2 assembly
    0x2170530: push   rbp
    0x2170531: push   r15
    0x2170533: push   r14
    0x2170535: push   r13
    0x2170537: push   r12
    0x2170539: push   rbx
    0x217053a: sub    rsp,0xf8
    0x2170541: mov    QWORD PTR [rsp+0x48],rcx
    0x2170546: mov    rbx,rdx
    0x2170549: mov    r15,rsi
    0x217054c: mov    r13,rdi
    0x217054f: xor    esi,esi
    0x2170551: mov    QWORD PTR [rsp+0x28],r8
    0x2170556: mov    rdi,r8
    0x2170559: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x217055e: mov    rdi,QWORD PTR [r13+0x30]
    0x2170562: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2170567: mov    rdi,rax
    0x217056a: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x217056f: mov    QWORD PTR [rsp+0x10],rax
    0x2170574: cmp    DWORD PTR [r13+0x4c],0xffffffff
    0x2170579: mov    QWORD PTR [rsp+0x8],rbx
    0x217057e: je     2170597
    0x2170580: mov    rdi,QWORD PTR [r13+0x30]
    0x2170584: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x2170589: mov    esi,DWORD PTR [r13+0x4c]
    0x217058d: mov    rdi,rax
    0x2170590: call   1e77280 <GameCore::AI::Military::GetOperation(unsigned int) const@plt>
    0x2170595: jmp    2170599
    0x2170597: xor    eax,eax
    0x2170599: mov    QWORD PTR [rsp+0x40],rax
    0x217059e: lea    r14,[rsp+0x50]
    0x21705a3: mov    DWORD PTR [rsp+0x4],0x0
    0x21705ab: mov    rdi,QWORD PTR [r13+0x38]
    0x21705af: test   rdi,rdi
    0x21705b2: je     21705e0
    0x21705b4: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21705b9: mov    rdi,rax
    0x21705bc: call   1e57970 <GameCore::Player::Stats::GetMaxMeleeStrengthTrained() const@plt>
    0x21705c1: mov    ebp,eax
    0x21705c3: add    ebp,0x1e
    0x21705c6: mov    rdi,QWORD PTR [r13+0x30]
    0x21705ca: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21705cf: mov    rdi,rax
    0x21705d2: call   1e57970 <GameCore::Player::Stats::GetMaxMeleeStrengthTrained() const@plt>
    0x21705d7: cmp    ebp,eax
    0x21705d9: setl   dl
    0x21705dc: jmp    21705e2
    0x21705de: xchg   ax,ax
    0x21705e0: mov    dl,0x1
    0x21705e2: mov    rax,QWORD PTR [r13+0x28]
    0x21705e6: mov    eax,DWORD PTR [rax+0x28]
    0x21705e9: mov    rcx,QWORD PTR [rip+0x19a3b28]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x21705f0: cmp    eax,DWORD PTR [rcx]
    0x21705f2: je     2170800
    0x21705f8: mov    rcx,QWORD PTR [rip+0x199a769]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x21705ff: cmp    eax,DWORD PTR [rcx]
    0x2170601: je     2170800
    0x2170607: mov    rcx,QWORD PTR [rip+0x19ab542]        # 3b1bb50 <GameCore::AI::TARGET_ALLY_SUPPORT-0xe4d84>
    0x217060e: cmp    eax,DWORD PTR [rcx]
    0x2170610: jne    2170a20
    0x2170616: cmp    QWORD PTR [r13+0x38],0x0
    0x217061b: mov    rbp,QWORD PTR [rsp+0x10]
    0x2170620: je     2171390
    0x2170626: mov    ebx,DWORD PTR [r15]
    0x2170629: mov    rdi,rbp
    0x217062c: call   1f6f210 <GameCore::AI::CivKnowledge::NumKnownCities() const@plt>
    0x2170631: cmp    ebx,eax
    0x2170633: jge    2171390
    0x2170639: mov    esi,DWORD PTR [r15]
    0x217063c: mov    rdi,rbp
    0x217063f: call   1ebcab0 <GameCore::AI::CivKnowledge::GetKnownCity(unsigned int) const@plt>
    0x2170644: mov    r14,rax
    0x2170647: lea    r12,[rsp+0x80]
    0x217064f: mov    rdi,r12
    0x2170652: call   1effc20 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2170657: mov    ebx,DWORD PTR [r15]
    0x217065a: lea    eax,[rbx+0x1]
    0x217065d: mov    DWORD PTR [r15],eax
    0x2170660: mov    rdi,QWORD PTR [rsp+0x10]
    0x2170665: call   1f6f210 <GameCore::AI::CivKnowledge::NumKnownCities() const@plt>
    0x217066a: cmp    ebx,eax
    0x217066c: jge    21712a1
    0x2170672: mov    rdi,QWORD PTR [r13+0x38]
    0x2170676: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x217067b: mov    rdi,r14
    0x217067e: mov    esi,eax
    0x2170680: call   1f6eb40 <GameCore::AI::CityKnowledge::OwnedBy(GameCore::PlayerTypes) const@plt>
    0x2170685: test   al,al
    0x2170687: je     2170780
    0x217068d: mov    rdi,QWORD PTR [r13+0x30]
    0x2170691: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2170696: mov    rbp,rax
    0x2170699: mov    rdi,QWORD PTR [r13+0x38]
    0x217069d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21706a2: mov    rdi,rbp
    0x21706a5: mov    esi,eax
    0x21706a7: call   1fb9230 <GameCore::Player::Diplomacy::HasAllied(GameCore::PlayerTypes) const@plt>
    0x21706ac: test   al,al
    0x21706ae: je     2170780
    0x21706b4: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21706b9: mov    QWORD PTR [rsp+0x38],r15
    0x21706be: mov    rdi,rax
    0x21706c1: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x21706c6: mov    rbx,rax
    0x21706c9: mov    rdi,rbx
    0x21706cc: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21706d1: mov    r12,rax
    0x21706d4: mov    rdi,rbx
    0x21706d7: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21706dc: mov    r15,rax
    0x21706df: cmp    r12,r15
    0x21706e2: je     217075b
    0x21706e4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21706f0: mov    rdi,QWORD PTR [r13+0x30]
    0x21706f4: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21706f9: mov    esi,DWORD PTR [r12]
    0x21706fd: mov    rdi,rax
    0x2170700: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2170705: test   al,al
    0x2170707: je     2170752
    0x2170709: mov    ebx,DWORD PTR [r12]
    0x217070d: mov    rdi,r14
    0x2170710: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x2170715: mov    ecx,0x5
    0x217071a: mov    r9d,0x0
    0x2170720: mov    rdi,QWORD PTR [rsp+0x10]
    0x2170725: mov    esi,ebx
    0x2170727: mov    rdx,rax
    0x217072a: lea    r8,[rsp+0x80]
    0x2170732: push   0x0
    0x2170734: push   0x2
    0x2170736: call   1e7c6f0 <GameCore::AI::CivKnowledge::GetArmyAt(GameCore::PlayerTypes, GameCore::PlotCoord const&, unsigned int, Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, int, unsigned int, bool) const@plt>
    0x217073b: add    rsp,0x10
    0x217073f: xorps  xmm0,xmm0
    0x2170742: cvtsi2ss xmm0,eax
    0x2170746: addss  xmm0,DWORD PTR [rsp+0x4]
    0x217074c: movss  DWORD PTR [rsp+0x4],xmm0
    0x2170752: add    r12,0x4
    0x2170756: cmp    r15,r12
    0x2170759: jne    21706f0
    0x217075b: movss  xmm0,DWORD PTR [rsp+0x4]
    0x2170761: ucomiss xmm0,DWORD PTR [rip+0xc8d418]        # 2dfdb80 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x50>
    0x2170768: mov    r15,QWORD PTR [rsp+0x38]
    0x217076d: lea    r12,[rsp+0x80]
    0x2170775: jbe    2170657
    0x217077b: jmp    217127f
    0x2170780: mov    rdi,QWORD PTR [r13+0x30]
    0x2170784: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2170789: mov    rbp,rax
    0x217078c: mov    rdi,r14
    0x217078f: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x2170794: mov    rdi,rbp
    0x2170797: mov    esi,eax
    0x2170799: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x217079e: test   al,al
    0x21707a0: je     2170657
    0x21707a6: mov    rdi,QWORD PTR [r13+0x38]
    0x21707aa: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21707af: mov    ebp,eax
    0x21707b1: mov    rdi,r14
    0x21707b4: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x21707b9: mov    ecx,0x5
    0x21707be: mov    r9d,0x0
    0x21707c4: mov    rdi,QWORD PTR [rsp+0x10]
    0x21707c9: mov    esi,ebp
    0x21707cb: mov    rdx,rax
    0x21707ce: mov    r8,r12
    0x21707d1: push   0x0
    0x21707d3: push   0x2
    0x21707d5: call   1e7c6f0 <GameCore::AI::CivKnowledge::GetArmyAt(GameCore::PlayerTypes, GameCore::PlotCoord const&, unsigned int, Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, int, unsigned int, bool) const@plt>
    0x21707da: add    rsp,0x10
    0x21707de: cvtsi2ss xmm0,eax
    0x21707e2: addss  xmm0,DWORD PTR [rsp+0x4]
    0x21707e8: movss  DWORD PTR [rsp+0x4],xmm0
    0x21707ee: ucomiss xmm0,DWORD PTR [rip+0xc8d38b]        # 2dfdb80 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x50>
    0x21707f5: jbe    2170657
    0x21707fb: jmp    217127f
    0x2170800: mov    DWORD PTR [rsp+0x18],edx
    0x2170804: cmp    QWORD PTR [r13+0x38],0x0
    0x2170809: mov    r12,QWORD PTR [rsp+0x10]
    0x217080e: je     2171390
    0x2170814: mov    ebx,DWORD PTR [r15]
    0x2170817: mov    rdi,r12
    0x217081a: call   1f6f210 <GameCore::AI::CivKnowledge::NumKnownCities() const@plt>
    0x217081f: cmp    ebx,eax
    0x2170821: jge    2171390
    0x2170827: mov    esi,DWORD PTR [r15]
    0x217082a: mov    rdi,r12
    0x217082d: call   1ebcab0 <GameCore::AI::CivKnowledge::GetKnownCity(unsigned int) const@plt>
    0x2170832: mov    r14,rax
    0x2170835: mov    ebx,DWORD PTR [r15]
    0x2170838: lea    eax,[rbx+0x1]
    0x217083b: mov    DWORD PTR [r15],eax
    0x217083e: mov    rdi,r12
    0x2170841: call   1f6f210 <GameCore::AI::CivKnowledge::NumKnownCities() const@plt>
    0x2170846: cmp    ebx,eax
    0x2170848: jge    2170a10
    0x217084e: lea    r12,[rsp+0x80]
    0x2170856: cs nop WORD PTR [rax+rax*1+0x0]
    0x2170860: mov    rdi,QWORD PTR [r13+0x38]
    0x2170864: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2170869: mov    rdi,r14
    0x217086c: mov    esi,eax
    0x217086e: call   1f6eb40 <GameCore::AI::CityKnowledge::OwnedBy(GameCore::PlayerTypes) const@plt>
    0x2170873: test   al,al
    0x2170875: je     21709c0
    0x217087b: mov    rdi,r14
    0x217087e: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x2170883: mov    rdi,rax
    0x2170886: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x217088b: test   al,al
    0x217088d: je     21709c0
    0x2170893: mov    rax,QWORD PTR [r13+0x28]
    0x2170897: cmp    DWORD PTR [rax+0x2c],0x0
    0x217089b: jne    21708b7
    0x217089d: mov    rdi,r14
    0x21708a0: call   1e75fb0 <GameCore::AI::CityKnowledge::GetNumDefenses() const@plt>
    0x21708a5: mov    ebx,eax
    0x21708a7: mov    rdi,r14
    0x21708aa: call   1e834b0 <GameCore::AI::CityKnowledge::GetNumDefensiveDistricts() const@plt>
    0x21708af: cmp    ebx,eax
    0x21708b1: jg     21709a0
    0x21708b7: cmp    QWORD PTR [rsp+0x40],0x0
    0x21708bd: je     21708e7
    0x21708bf: mov    rdi,r14
    0x21708c2: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x21708c7: mov    rbx,rax
    0x21708ca: mov    rdi,QWORD PTR [rsp+0x40]
    0x21708cf: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x21708d4: mov    rdi,rbx
    0x21708d7: mov    rsi,rax
    0x21708da: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x21708df: test   al,al
    0x21708e1: jne    21709a0
    0x21708e7: mov    rdi,QWORD PTR [r13+0x30]
    0x21708eb: call   1e9f9c0 <GameCore::Player::Instance::GetMilitaryAI() const@plt>
    0x21708f0: mov    rbx,rax
    0x21708f3: mov    rdi,r14
    0x21708f6: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x21708fb: mov    rdi,rbx
    0x21708fe: mov    rsi,rax
    0x2170901: call   1f28e80 <GameCore::AI::Military::IsActivelyTargeting(GameCore::PlotCoord const&) const@plt>
    0x2170906: test   al,al
    0x2170908: jne    21709a0
    0x217090e: mov    rdi,QWORD PTR [r13+0x30]
    0x2170912: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2170917: mov    rbx,rax
    0x217091a: mov    rdi,rbx
    0x217091d: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x2170922: mov    QWORD PTR [rsp+0x80],rax
    0x217092a: mov    rdi,rbx
    0x217092d: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x2170932: mov    QWORD PTR [rsp+0x20],rax
    0x2170937: jmp    2170948
    0x2170939: nop    DWORD PTR [rax+0x0]
    0x2170940: mov    rdi,r12
    0x2170943: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2170948: mov    rdi,r12
    0x217094b: lea    rsi,[rsp+0x20]
    0x2170950: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2170955: test   al,al
    0x2170957: je     21709a0
    0x2170959: mov    rdi,r12
    0x217095c: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2170961: mov    rdi,rax
    0x2170964: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x2170969: mov    rdi,rax
    0x217096c: call   1eb2170 <GameCore::AI::CityBuild::GetTrade() const@plt>
    0x2170971: mov    rbx,rax
    0x2170974: lea    rbp,[rsp+0x30]
    0x2170979: mov    rdi,rbp
    0x217097c: mov    rsi,r14
    0x217097f: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x2170984: mov    rdi,rbx
    0x2170987: mov    rsi,rbp
    0x217098a: call   1e7e9a0 <GameCore::AI::Trade::City::HasTradePathTo(GameCore::Player::CityID const&) const@plt>
    0x217098f: test   al,al
    0x2170991: je     2170940
    0x2170993: jmp    2170a73
    0x2170998: nop    DWORD PTR [rax+rax*1+0x0]
    0x21709a0: mov    ebx,DWORD PTR [r15]
    0x21709a3: lea    eax,[rbx+0x1]
    0x21709a6: mov    DWORD PTR [r15],eax
    0x21709a9: mov    rdi,QWORD PTR [rsp+0x10]
    0x21709ae: call   1f6f210 <GameCore::AI::CivKnowledge::NumKnownCities() const@plt>
    0x21709b3: cmp    ebx,eax
    0x21709b5: jl     2170860
    0x21709bb: jmp    2170afe
    0x21709c0: mov    ebp,DWORD PTR [r15]
    0x21709c3: mov    rbx,QWORD PTR [rsp+0x10]
    0x21709c8: mov    rdi,rbx
    0x21709cb: call   1f6f210 <GameCore::AI::CivKnowledge::NumKnownCities() const@plt>
    0x21709d0: cmp    ebp,eax
    0x21709d2: jge    2171390
    0x21709d8: mov    esi,DWORD PTR [r15]
    0x21709db: mov    rdi,rbx
    0x21709de: call   1ebcab0 <GameCore::AI::CivKnowledge::GetKnownCity(unsigned int) const@plt>
    0x21709e3: mov    r14,rax
    0x21709e6: mov    r12d,DWORD PTR [r15]
    0x21709e9: lea    eax,[r12+0x1]
    0x21709ee: mov    DWORD PTR [r15],eax
    0x21709f1: mov    rdi,rbx
    0x21709f4: call   1f6f210 <GameCore::AI::CivKnowledge::NumKnownCities() const@plt>
    0x21709f9: cmp    r12d,eax
    0x21709fc: jl     217084e
    0x2170a02: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2170a10: lea    r12,[rsp+0x80]
    0x2170a18: jmp    2170afe
    0x2170a1d: nop    DWORD PTR [rax]
    0x2170a20: mov    rcx,QWORD PTR [rip+0x199be61]        # 3b0c888 <GameCore::AI::TARGET_MY_CITY-0xf4010>
    0x2170a27: cmp    eax,DWORD PTR [rcx]
    0x2170a29: jne    2170b0c
    0x2170a2f: mov    r14d,edx
    0x2170a32: cmp    QWORD PTR [r13+0x38],0x0
    0x2170a37: mov    rbx,QWORD PTR [rsp+0x10]
    0x2170a3c: jne    2171390
    0x2170a42: mov    ebp,DWORD PTR [r15]
    0x2170a45: mov    rdi,rbx
    0x2170a48: call   1f6f210 <GameCore::AI::CivKnowledge::NumKnownCities() const@plt>
    0x2170a4d: cmp    ebp,eax
    0x2170a4f: jge    2171390
    0x2170a55: mov    esi,DWORD PTR [r15]
    0x2170a58: mov    rdi,rbx
    0x2170a5b: call   1ebcab0 <GameCore::AI::CivKnowledge::GetKnownCity(unsigned int) const@plt>
    0x2170a60: mov    rbp,rax
    0x2170a63: mov    r12d,DWORD PTR [r15]
    0x2170a66: lea    eax,[r12+0x1]
    0x2170a6b: mov    DWORD PTR [r15],eax
    0x2170a6e: jmp    2170ea3
    0x2170a73: mov    rdi,r14
    0x2170a76: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x2170a7b: mov    rax,QWORD PTR [rax]
    0x2170a7e: mov    rbx,QWORD PTR [rsp+0x8]
    0x2170a83: mov    QWORD PTR [rbx],rax
    0x2170a86: mov    rax,QWORD PTR [r13+0x28]
    0x2170a8a: cmp    BYTE PTR [rax+0x7a],0x0
    0x2170a8e: je     2170aa4
    0x2170a90: call   1f055e0 <GameCore::Game::Fallout::Manager::Get()@plt>
    0x2170a95: mov    rdi,rax
    0x2170a98: mov    rsi,rbx
    0x2170a9b: call   1f37ed0 <GameCore::Game::Fallout::Manager::HasFallout(GameCore::PlotCoord const&) const@plt>
    0x2170aa0: test   al,al
    0x2170aa2: jne    2170afe
    0x2170aa4: mov    rdi,r12
    0x2170aa7: mov    rsi,r14
    0x2170aaa: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x2170aaf: mov    rdi,QWORD PTR [r13+0x30]
    0x2170ab3: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2170ab8: lea    rbp,[rsp+0xe8]
    0x2170ac0: mov    rdi,rbp
    0x2170ac3: mov    rsi,rax
    0x2170ac6: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2170acb: mov    rax,QWORD PTR [r13+0x28]
    0x2170acf: mov    rcx,QWORD PTR [r13+0x30]
    0x2170ad3: movzx  r8d,BYTE PTR [rax+0x7a]
    0x2170ad8: mov    r9d,0x1
    0x2170ade: lea    rbx,[rsp+0x20]
    0x2170ae3: mov    rdi,rbx
    0x2170ae6: mov    rsi,r12
    0x2170ae9: mov    rdx,rbp
    0x2170aec: call   1ed7950 <GameCore::AI::ValueManager::CityCaptureValue(GameCore::Player::CityID const&, FixedPointT<8u>, GameCore::Player::Instance const&, bool, bool)@plt>
    0x2170af1: mov    rdi,QWORD PTR [rsp+0x28]
    0x2170af6: mov    rsi,rbx
    0x2170af9: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2170afe: lea    r14,[rsp+0x50]
    0x2170b03: mov    edx,DWORD PTR [rsp+0x18]
    0x2170b07: jmp    2171076
    0x2170b0c: mov    rcx,QWORD PTR [rip+0x19ac4a5]        # 3b1cfb8 <GameCore::AI::TARGET_SETTLE_LOCATION-0xe3914>
    0x2170b13: cmp    eax,DWORD PTR [rcx]
    0x2170b15: jne    2170b45
    0x2170b17: mov    r14d,edx
    0x2170b1a: mov    rdi,QWORD PTR [rsp+0x40]
    0x2170b1f: test   rdi,rdi
    0x2170b22: je     2170fed
    0x2170b28: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x2170b2d: lea    r12,[rsp+0x80]
    0x2170b35: mov    rdi,r12
    0x2170b38: mov    rsi,rax
    0x2170b3b: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2170b40: jmp    2170ffd
    0x2170b45: mov    rcx,QWORD PTR [rip+0x19994ec]        # 3b0a038 <GameCore::AI::TARGET_BARBARIAN_CAMP-0xf6870>
    0x2170b4c: cmp    eax,DWORD PTR [rcx]
    0x2170b4e: jne    2170cb4
    0x2170b54: mov    r14d,edx
    0x2170b57: mov    rdi,QWORD PTR [rsp+0x10]
    0x2170b5c: call   1f0de70 <GameCore::AI::CivKnowledge::GetKnownBarbCamps() const@plt>
    0x2170b61: mov    rbp,r15
    0x2170b64: mov    r15,rax
    0x2170b67: mov    ebx,DWORD PTR [rbp+0x0]
    0x2170b6a: mov    rdi,r15
    0x2170b6d: call   1e01d10 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2170b72: cmp    ebx,eax
    0x2170b74: jge    2171390
    0x2170b7a: mov    rdi,QWORD PTR [r13+0x30]
    0x2170b7e: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x2170b83: test   al,al
    0x2170b85: jne    2170b9d
    0x2170b87: mov    rdi,QWORD PTR [r13+0x38]
    0x2170b8b: test   rdi,rdi
    0x2170b8e: je     2170b9d
    0x2170b90: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x2170b95: test   al,al
    0x2170b97: je     2171390
    0x2170b9d: movsxd rsi,DWORD PTR [rbp+0x0]
    0x2170ba1: lea    eax,[rsi+0x1]
    0x2170ba4: mov    QWORD PTR [rsp+0x38],rbp
    0x2170ba9: mov    DWORD PTR [rbp+0x0],eax
    0x2170bac: mov    rdi,r15
    0x2170baf: call   1e36d50 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2170bb4: mov    QWORD PTR [rsp+0x18],rax
    0x2170bb9: mov    DWORD PTR [rsp+0x4],0x40c00000
    0x2170bc1: mov    rdi,QWORD PTR [r13+0x30]
    0x2170bc5: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x2170bca: test   al,al
    0x2170bcc: lea    r12,[rsp+0x80]
    0x2170bd4: mov    rbx,QWORD PTR [rsp+0x8]
    0x2170bd9: jne    2170c85
    0x2170bdf: cmp    QWORD PTR [r13+0x38],0x0
    0x2170be4: jne    2170c85
    0x2170bea: mov    rdi,r12
    0x2170bed: call   1effc20 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2170bf2: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2170bf7: mov    rdi,rax
    0x2170bfa: call   1f05ea0 <GameCore::Player::Manager::GetAliveBarbarianIDs() const@plt>
    0x2170bff: mov    rbx,rax
    0x2170c02: mov    rdi,rbx
    0x2170c05: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2170c0a: mov    rbp,rax
    0x2170c0d: mov    rdi,rbx
    0x2170c10: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2170c15: mov    r12,rax
    0x2170c18: cmp    rbp,r12
    0x2170c1b: je     2170c70
    0x2170c1d: mov    ebx,DWORD PTR [rbp+0x0]
    0x2170c20: mov    rdi,QWORD PTR [rsp+0x18]
    0x2170c25: call   1fb33f0 <GameCore::AI::BarbarianKnowledge::GetLocation() const@plt>
    0x2170c2a: mov    ecx,0x3
    0x2170c2f: mov    r9d,0x0
    0x2170c35: mov    rdi,QWORD PTR [rsp+0x10]
    0x2170c3a: mov    esi,ebx
    0x2170c3c: mov    rdx,rax
    0x2170c3f: lea    r8,[rsp+0x80]
    0x2170c47: push   0x0
    0x2170c49: push   0x2
    0x2170c4b: call   1e7c6f0 <GameCore::AI::CivKnowledge::GetArmyAt(GameCore::PlayerTypes, GameCore::PlotCoord const&, unsigned int, Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, int, unsigned int, bool) const@plt>
    0x2170c50: add    rsp,0x10
    0x2170c54: xorps  xmm0,xmm0
    0x2170c57: cvtsi2ss xmm0,eax
    0x2170c5b: addss  xmm0,DWORD PTR [rsp+0x4]
    0x2170c61: movss  DWORD PTR [rsp+0x4],xmm0
    0x2170c67: add    rbp,0x4
    0x2170c6b: cmp    r12,rbp
    0x2170c6e: jne    2170c1d
    0x2170c70: lea    r12,[rsp+0x80]
    0x2170c78: mov    rdi,r12
    0x2170c7b: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2170c80: mov    rbx,QWORD PTR [rsp+0x8]
    0x2170c85: mov    rdi,QWORD PTR [rsp+0x18]
    0x2170c8a: call   1fb33f0 <GameCore::AI::BarbarianKnowledge::GetLocation() const@plt>
    0x2170c8f: mov    rax,QWORD PTR [rax]
    0x2170c92: mov    QWORD PTR [rbx],rax
    0x2170c95: mov    rdi,r15
    0x2170c98: call   1e01d10 <Types::Vector<GameCore::AI::BarbarianKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2170c9d: imul   esi,eax,0x32
    0x2170ca0: mov    rdi,QWORD PTR [rsp+0x28]
    0x2170ca5: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2170caa: mov    r15,QWORD PTR [rsp+0x38]
    0x2170caf: jmp    217106e
    0x2170cb4: mov    rcx,QWORD PTR [rip+0x19a58ad]        # 3b16568 <GameCore::AI::TARGET_NAVAL_SUPERIORITY-0xea374>
    0x2170cbb: cmp    eax,DWORD PTR [rcx]
    0x2170cbd: jne    21710fd
    0x2170cc3: mov    DWORD PTR [rsp+0x18],edx
    0x2170cc7: mov    eax,DWORD PTR [r15]
    0x2170cca: lea    ecx,[rax+0x1]
    0x2170ccd: mov    DWORD PTR [r15],ecx
    0x2170cd0: test   eax,eax
    0x2170cd2: jne    2171390
    0x2170cd8: mov    QWORD PTR [rsp+0x38],r15
    0x2170cdd: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2170ce2: mov    QWORD PTR [rsp+0xd8],rax
    0x2170cea: mov    rdi,QWORD PTR [r13+0x30]
    0x2170cee: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2170cf3: mov    rbx,rax
    0x2170cf6: mov    rdi,rbx
    0x2170cf9: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x2170cfe: mov    QWORD PTR [rsp+0x80],rax
    0x2170d06: mov    rdi,rbx
    0x2170d09: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x2170d0e: mov    QWORD PTR [rsp+0x20],rax
    0x2170d13: lea    r12,[rsp+0x80]
    0x2170d1b: mov    rdi,r12
    0x2170d1e: lea    rsi,[rsp+0x20]
    0x2170d23: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2170d28: test   al,al
    0x2170d2a: mov    r15,QWORD PTR [rsp+0x8]
    0x2170d2f: je     2170e00
    0x2170d35: xor    ebx,ebx
    0x2170d37: nop    WORD PTR [rax+rax*1+0x0]
    0x2170d40: mov    rdi,r12
    0x2170d43: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2170d48: mov    rbp,rax
    0x2170d4b: mov    rdi,rbp
    0x2170d4e: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x2170d53: cmp    eax,ebx
    0x2170d55: jle    2170de3
    0x2170d5b: xor    esi,esi
    0x2170d5d: mov    rdi,rbp
    0x2170d60: call   1eb81f0 <GameCore::City::Instance::CanBuildUnitsOfDomain(GameCore::DomainTypes) const@plt>
    0x2170d65: test   al,al
    0x2170d67: je     2170de3
    0x2170d69: mov    r15,r14
    0x2170d6c: lea    r14,[rsp+0x30]
    0x2170d71: mov    rdi,r14
    0x2170d74: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2170d79: mov    rdi,rbp
    0x2170d7c: call   1f8bf40 <GameCore::City::IInstance::GetPlot() const@plt>
    0x2170d81: mov    QWORD PTR [rsp+0xe0],rax
    0x2170d89: mov    rdi,r15
    0x2170d8c: mov    rsi,r14
    0x2170d8f: call   2171440 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0, void>(GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0)>
    0x2170d94: mov    edx,0x4
    0x2170d99: mov    rdi,QWORD PTR [rsp+0xd8]
    0x2170da1: mov    rsi,QWORD PTR [rsp+0xe0]
    0x2170da9: mov    rcx,r15
    0x2170dac: call   1f7fbd0 <GameCore::Map::IInstance::IterateNeighbors(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x2170db1: mov    rdi,r15
    0x2170db4: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2170db9: lea    rdi,[rsp+0x30]
    0x2170dbe: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2170dc3: test   al,al
    0x2170dc5: mov    r15,QWORD PTR [rsp+0x8]
    0x2170dca: je     2170dde
    0x2170dcc: mov    rdi,rbp
    0x2170dcf: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x2170dd4: mov    ebx,eax
    0x2170dd6: mov    rax,QWORD PTR [rsp+0x30]
    0x2170ddb: mov    QWORD PTR [r15],rax
    0x2170dde: lea    r14,[rsp+0x50]
    0x2170de3: mov    rdi,r12
    0x2170de6: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2170deb: mov    rdi,r12
    0x2170dee: lea    rsi,[rsp+0x20]
    0x2170df3: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2170df8: test   al,al
    0x2170dfa: jne    2170d40
    0x2170e00: mov    rdi,r15
    0x2170e03: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2170e08: test   al,al
    0x2170e0a: je     2170e7c
    0x2170e0c: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2170e11: mov    rdi,rax
    0x2170e14: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x2170e19: mov    rbx,rax
    0x2170e1c: mov    rdi,rbx
    0x2170e1f: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2170e24: mov    rbp,rax
    0x2170e27: mov    rdi,rbx
    0x2170e2a: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2170e2f: mov    r15,rax
    0x2170e32: cmp    rbp,r15
    0x2170e35: je     2170e6d
    0x2170e37: nop    WORD PTR [rax+rax*1+0x0]
    0x2170e40: mov    rdi,QWORD PTR [rbp+0x0]
    0x2170e44: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2170e49: mov    rdi,rax
    0x2170e4c: call   1e57970 <GameCore::Player::Stats::GetMaxMeleeStrengthTrained() const@plt>
    0x2170e51: xorps  xmm0,xmm0
    0x2170e54: cvtsi2ss xmm0,eax
    0x2170e58: maxss  xmm0,DWORD PTR [rsp+0x4]
    0x2170e5e: movss  DWORD PTR [rsp+0x4],xmm0
    0x2170e64: add    rbp,0x8
    0x2170e68: cmp    r15,rbp
    0x2170e6b: jne    2170e40
    0x2170e6d: mov    esi,0x64
    0x2170e72: mov    rdi,QWORD PTR [rsp+0x28]
    0x2170e77: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2170e7c: mov    r15,QWORD PTR [rsp+0x38]
    0x2170e81: mov    edx,DWORD PTR [rsp+0x18]
    0x2170e85: jmp    2171076
    0x2170e8a: mov    esi,DWORD PTR [r15]
    0x2170e8d: mov    rdi,rbx
    0x2170e90: call   1ebcab0 <GameCore::AI::CivKnowledge::GetKnownCity(unsigned int) const@plt>
    0x2170e95: mov    rbp,rax
    0x2170e98: mov    r12d,DWORD PTR [r15]
    0x2170e9b: lea    eax,[r12+0x1]
    0x2170ea0: mov    DWORD PTR [r15],eax
    0x2170ea3: mov    rdi,rbx
    0x2170ea6: call   1f6f210 <GameCore::AI::CivKnowledge::NumKnownCities() const@plt>
    0x2170eab: cmp    r12d,eax
    0x2170eae: jge    2170fc8
    0x2170eb4: lea    r12,[rsp+0x80]
    0x2170ebc: nop    DWORD PTR [rax+0x0]
    0x2170ec0: mov    rdi,QWORD PTR [r13+0x30]
    0x2170ec4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2170ec9: mov    rdi,rbp
    0x2170ecc: mov    esi,eax
    0x2170ece: call   1f6eb40 <GameCore::AI::CityKnowledge::OwnedBy(GameCore::PlayerTypes) const@plt>
    0x2170ed3: test   al,al
    0x2170ed5: je     2170fab
    0x2170edb: mov    rdi,r12
    0x2170ede: mov    rsi,rbp
    0x2170ee1: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x2170ee6: mov    rdi,r12
    0x2170ee9: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2170eee: test   rax,rax
    0x2170ef1: je     2170f8b
    0x2170ef7: mov    rcx,QWORD PTR [r13+0x28]
    0x2170efb: cmp    DWORD PTR [rcx+0x2c],0x0
    0x2170eff: jle    2170f15
    0x2170f01: mov    rdi,rax
    0x2170f04: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x2170f09: mov    rdi,rax
    0x2170f0c: call   1e066f0 <GameCore::AI::CityBuild::IsUnderThreat() const@plt>
    0x2170f11: test   al,al
    0x2170f13: je     2170f8b
    0x2170f15: xor    esi,esi
    0x2170f17: mov    rdi,rbp
    0x2170f1a: call   1ebd8b0 <GameCore::AI::CityKnowledge::GetDefense(bool) const@plt>
    0x2170f1f: xorps  xmm0,xmm0
    0x2170f22: cvtsi2ss xmm0,eax
    0x2170f26: movss  DWORD PTR [rsp+0x4],xmm0
    0x2170f2c: mov    rdi,rbp
    0x2170f2f: call   1e75fb0 <GameCore::AI::CityKnowledge::GetNumDefenses() const@plt>
    0x2170f34: cmp    eax,0x2
    0x2170f37: jl     2170f4d
    0x2170f39: movss  xmm0,DWORD PTR [rsp+0x4]
    0x2170f3f: mulss  xmm0,DWORD PTR [rip+0xc8b401]        # 2dfc348 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x98>
    0x2170f47: movss  DWORD PTR [rsp+0x4],xmm0
    0x2170f4d: mov    rdi,rbp
    0x2170f50: call   1e834b0 <GameCore::AI::CityKnowledge::GetNumDefensiveDistricts() const@plt>
    0x2170f55: cmp    eax,0x2
    0x2170f58: jl     2170f6e
    0x2170f5a: movss  xmm0,DWORD PTR [rsp+0x4]
    0x2170f60: mulss  xmm0,DWORD PTR [rip+0xc8b3e0]        # 2dfc348 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x98>
    0x2170f68: movss  DWORD PTR [rsp+0x4],xmm0
    0x2170f6e: mov    rax,QWORD PTR [r13+0x28]
    0x2170f72: mov    eax,DWORD PTR [rax+0x6c]
    0x2170f75: test   eax,eax
    0x2170f77: js     2170fd5
    0x2170f79: xorps  xmm0,xmm0
    0x2170f7c: cvtsi2ss xmm0,eax
    0x2170f80: movss  xmm1,DWORD PTR [rsp+0x4]
    0x2170f86: ucomiss xmm1,xmm0
    0x2170f89: jbe    2170fd5
    0x2170f8b: mov    ebx,DWORD PTR [r15]
    0x2170f8e: lea    eax,[rbx+0x1]
    0x2170f91: mov    DWORD PTR [r15],eax
    0x2170f94: mov    rdi,QWORD PTR [rsp+0x10]
    0x2170f99: call   1f6f210 <GameCore::AI::CivKnowledge::NumKnownCities() const@plt>
    0x2170f9e: cmp    ebx,eax
    0x2170fa0: jl     2170ec0
    0x2170fa6: jmp    217106e
    0x2170fab: mov    ebp,DWORD PTR [r15]
    0x2170fae: mov    rbx,QWORD PTR [rsp+0x10]
    0x2170fb3: mov    rdi,rbx
    0x2170fb6: call   1f6f210 <GameCore::AI::CivKnowledge::NumKnownCities() const@plt>
    0x2170fbb: cmp    ebp,eax
    0x2170fbd: jl     2170e8a
    0x2170fc3: jmp    2171390
    0x2170fc8: lea    r12,[rsp+0x80]
    0x2170fd0: jmp    217106e
    0x2170fd5: mov    rdi,rbp
    0x2170fd8: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x2170fdd: mov    rax,QWORD PTR [rax]
    0x2170fe0: mov    rcx,QWORD PTR [rsp+0x8]
    0x2170fe5: mov    QWORD PTR [rcx],rax
    0x2170fe8: jmp    217106e
    0x2170fed: lea    r12,[rsp+0x80]
    0x2170ff5: mov    rdi,r12
    0x2170ff8: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2170ffd: mov    eax,DWORD PTR [r15]
    0x2171000: lea    ecx,[rax+0x1]
    0x2171003: mov    DWORD PTR [r15],ecx
    0x2171006: test   eax,eax
    0x2171008: jne    2171390
    0x217100e: mov    rdi,QWORD PTR [r13+0x30]
    0x2171012: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2171017: mov    rbx,rax
    0x217101a: lea    rbp,[rsp+0xf0]
    0x2171022: mov    rdi,rbp
    0x2171025: mov    rsi,r12
    0x2171028: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x217102d: mov    rdi,rbx
    0x2171030: mov    rsi,QWORD PTR [rsp+0x8]
    0x2171035: mov    rdx,rbp
    0x2171038: call   1e7dbc0 <GameCore::AI::GrandStrategic::GetBestSettleLocation(GameCore::PlotCoord&, GameCore::PlotCoord) const@plt>
    0x217103d: mov    rbx,QWORD PTR [rsp+0x28]
    0x2171042: mov    rdi,rbx
    0x2171045: mov    esi,eax
    0x2171047: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x217104c: xor    esi,esi
    0x217104e: lea    rbp,[rsp+0x20]
    0x2171053: mov    rdi,rbp
    0x2171056: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x217105b: mov    rdi,rbx
    0x217105e: mov    rsi,rbp
    0x2171061: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x2171066: test   al,al
    0x2171068: jne    2171390
    0x217106e: mov    edx,r14d
    0x2171071: lea    r14,[rsp+0x50]
    0x2171076: cvttss2si eax,DWORD PTR [rsp+0x4]
    0x217107c: mov    rcx,QWORD PTR [rsp+0x48]
    0x2171081: mov    DWORD PTR [rcx],eax
    0x2171083: cmp    QWORD PTR [r13+0x38],0x0
    0x2171088: je     217135c
    0x217108e: test   dl,dl
    0x2171090: je     217135c
    0x2171096: mov    rdi,r12
    0x2171099: call   1effc20 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x217109e: mov    rdi,QWORD PTR [r13+0x38]
    0x21710a2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21710a7: mov    ecx,0x3
    0x21710ac: mov    r9d,0x0
    0x21710b2: mov    rdi,QWORD PTR [rsp+0x10]
    0x21710b7: mov    esi,eax
    0x21710b9: mov    rdx,QWORD PTR [rsp+0x8]
    0x21710be: mov    r8,r12
    0x21710c1: push   0x0
    0x21710c3: push   0x2
    0x21710c5: call   1e7c6f0 <GameCore::AI::CivKnowledge::GetArmyAt(GameCore::PlayerTypes, GameCore::PlotCoord const&, unsigned int, Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >&, int, unsigned int, bool) const@plt>
    0x21710ca: add    rsp,0x10
    0x21710ce: mov    ebp,eax
    0x21710d0: mov    rax,QWORD PTR [rsp+0x48]
    0x21710d5: add    ebp,DWORD PTR [rax]
    0x21710d7: mov    DWORD PTR [rax],ebp
    0x21710d9: mov    rax,QWORD PTR [r13+0x28]
    0x21710dd: mov    ebx,DWORD PTR [rax+0x70]
    0x21710e0: mov    rdi,r12
    0x21710e3: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21710e8: cmp    ebp,ebx
    0x21710ea: jle    217135c
    0x21710f0: test   ebx,ebx
    0x21710f2: jns    21705a3
    0x21710f8: jmp    217135c
    0x21710fd: mov    rcx,QWORD PTR [rip+0x1996624]        # 3b07728 <GameCore::AI::TARGET_DISASTER_CAPABLE-0xf91bc>
    0x2171104: cmp    eax,DWORD PTR [rcx]
    0x2171106: jne    217117a
    0x2171108: mov    r14d,edx
    0x217110b: mov    rdi,QWORD PTR [r13+0x38]
    0x217110f: test   rdi,rdi
    0x2171112: je     2171132
    0x2171114: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x2171119: test   al,al
    0x217111b: jne    2171390
    0x2171121: mov    rdi,QWORD PTR [r13+0x38]
    0x2171125: call   1f2c450 <GameCore::Player::Instance::IsFreeCities() const@plt>
    0x217112a: test   al,al
    0x217112c: jne    2171390
    0x2171132: mov    rbx,r15
    0x2171135: lea    r12,[rsp+0x80]
    0x217113d: mov    rdi,r12
    0x2171140: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2171145: cmp    QWORD PTR [r13+0x38],0x0
    0x217114a: je     21712b0
    0x2171150: call   1ea8500 <GameCore::Game::RandomEvents::Get()@plt>
    0x2171155: mov    r15,rax
    0x2171158: mov    rdi,QWORD PTR [r13+0x30]
    0x217115c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2171161: mov    ebp,eax
    0x2171163: mov    rdi,QWORD PTR [r13+0x38]
    0x2171167: test   rdi,rdi
    0x217116a: je     21712d0
    0x2171170: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2171175: jmp    21712d9
    0x217117a: mov    rcx,QWORD PTR [rip+0x19aeec7]        # 3b20048 <GameCore::AI::TARGET_SCRIPT_SUPPLIED-0xe0898>
    0x2171181: cmp    eax,DWORD PTR [rcx]
    0x2171183: jne    2171272
    0x2171189: mov    r14d,edx
    0x217118c: mov    eax,DWORD PTR [r15]
    0x217118f: lea    ecx,[rax+0x1]
    0x2171192: mov    DWORD PTR [r15],ecx
    0x2171195: test   eax,eax
    0x2171197: jne    2171390
    0x217119d: mov    rbx,r15
    0x21711a0: mov    rbp,QWORD PTR [r13+0x28]
    0x21711a4: lea    rdi,[rsp+0x20]
    0x21711a9: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21711ae: lea    r12,[rsp+0x80]
    0x21711b6: mov    rdi,r12
    0x21711b9: lea    rsi,[rip+0x1a8fcc0]        # 3c00e80 <GameCore::AI::Operation::ms_kVariantManager>
    0x21711c0: call   1f2be10 <Data::TypedVariantMap::TypedVariantMap(Data::TypedVariantManager*)@plt>
    0x21711c5: lea    rdi,[rsp+0x30]
    0x21711ca: call   1e9b140 <GameCore::Lua::Args::Handle::Handle()@plt>
    0x21711cf: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x21711d4: mov    r15,rax
    0x21711d7: add    rbp,0x10
    0x21711db: mov    rdi,rbp
    0x21711de: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21711e3: mov    rbp,rax
    0x21711e6: lea    rdi,[rsp+0x30]
    0x21711eb: call   1f3abb0 <GameCore::Lua::Args::Handle::get() const@plt>
    0x21711f0: mov    rdi,r15
    0x21711f3: mov    rsi,rbp
    0x21711f6: mov    rdx,rax
    0x21711f9: mov    rcx,r12
    0x21711fc: call   1ed1640 <GameCore::Lua::Utility::CallProcessor(GameCore::Interfaces::IScriptSystem1*, char const*, GameCore::Interfaces::IScriptSystemArgs1*, Data::TypedVariantMap&)@plt>
    0x2171201: test   al,al
    0x2171203: je     2171258
    0x2171205: mov    esi,0x1d5666bb
    0x217120a: mov    rdi,r12
    0x217120d: call   1ee7910 <Data::TypedVariantMap::FindVariant(unsigned int)@plt>
    0x2171212: test   rax,rax
    0x2171215: je     2171258
    0x2171217: mov    rdi,rax
    0x217121a: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x217121f: mov    rcx,QWORD PTR [rsp+0x8]
    0x2171224: mov    DWORD PTR [rcx],eax
    0x2171226: mov    esi,0x6a51562d
    0x217122b: mov    rdi,r12
    0x217122e: call   1e81e60 <Data::TypedVariantMap::GetVariant(unsigned int) const@plt>
    0x2171233: mov    rdi,rax
    0x2171236: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x217123b: mov    rcx,QWORD PTR [rsp+0x8]
    0x2171240: mov    DWORD PTR [rcx+0x4],eax
    0x2171243: mov    esi,0x7301dd9e
    0x2171248: mov    rdi,r12
    0x217124b: call   1e81e60 <Data::TypedVariantMap::GetVariant(unsigned int) const@plt>
    0x2171250: mov    rdi,rax
    0x2171253: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2171258: lea    rdi,[rsp+0x30]
    0x217125d: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2171262: mov    rdi,r12
    0x2171265: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x217126a: mov    r15,rbx
    0x217126d: jmp    217106e
    0x2171272: lea    r12,[rsp+0x80]
    0x217127a: jmp    2171076
    0x217127f: mov    esi,0x64
    0x2171284: mov    rdi,QWORD PTR [rsp+0x28]
    0x2171289: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x217128e: mov    rdi,r14
    0x2171291: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x2171296: mov    rax,QWORD PTR [rax]
    0x2171299: mov    rcx,QWORD PTR [rsp+0x8]
    0x217129e: mov    QWORD PTR [rcx],rax
    0x21712a1: mov    rdi,r12
    0x21712a4: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21712a9: xor    edx,edx
    0x21712ab: jmp    2171071
    0x21712b0: call   1eab850 <GameCore::Map::Feature::Manager::Get()@plt>
    0x21712b5: mov    rbp,rax
    0x21712b8: mov    rdi,QWORD PTR [r13+0x30]
    0x21712bc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21712c1: mov    rdi,rbp
    0x21712c4: mov    esi,eax
    0x21712c6: mov    rdx,r12
    0x21712c9: call   1ed2580 <GameCore::Map::Feature::Manager::GetEruptionSusceptibleTiles(GameCore::PlayerTypes, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x21712ce: jmp    21712e8
    0x21712d0: mov    rdi,QWORD PTR [r13+0x30]
    0x21712d4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21712d9: mov    rdi,r15
    0x21712dc: mov    esi,ebp
    0x21712de: mov    rdx,r12
    0x21712e1: mov    ecx,eax
    0x21712e3: call   1fb5560 <GameCore::Game::RandomEvents::GetLocationsForPossibleTriggerableEvents(GameCore::PlayerTypes, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::PlayerTypes) const@plt>
    0x21712e8: mov    r15,rbx
    0x21712eb: mov    ebx,DWORD PTR [r15]
    0x21712ee: mov    rdi,r12
    0x21712f1: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21712f6: cmp    ebx,eax
    0x21712f8: jge    2171383
    0x21712fe: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2171303: mov    rbp,rax
    0x2171306: mov    rax,QWORD PTR [rbp+0x0]
    0x217130a: mov    rbx,QWORD PTR [rax+0x48]
    0x217130e: movsxd rsi,DWORD PTR [r15]
    0x2171311: lea    eax,[rsi+0x1]
    0x2171314: mov    DWORD PTR [r15],eax
    0x2171317: mov    rdi,r12
    0x217131a: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x217131f: mov    esi,DWORD PTR [rax]
    0x2171321: mov    rdi,rbp
    0x2171324: call   rbx
    0x2171326: lea    rdi,[rsp+0x20]
    0x217132b: mov    rsi,rax
    0x217132e: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2171333: mov    rax,QWORD PTR [rsp+0x20]
    0x2171338: mov    rcx,QWORD PTR [rsp+0x8]
    0x217133d: mov    QWORD PTR [rcx],rax
    0x2171340: mov    esi,0x3e8
    0x2171345: mov    rdi,QWORD PTR [rsp+0x28]
    0x217134a: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x217134f: mov    rdi,r12
    0x2171352: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2171357: jmp    217106e
    0x217135c: mov    rdi,QWORD PTR [rsp+0x8]
    0x2171361: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2171366: mov    ecx,eax
    0x2171368: mov    al,0x1
    0x217136a: test   cl,cl
    0x217136c: jne    2171392
    0x217136e: mov    rax,QWORD PTR [r13+0x28]
    0x2171372: mov    eax,DWORD PTR [rax+0x28]
    0x2171375: mov    rcx,QWORD PTR [rip+0x19aeccc]        # 3b20048 <GameCore::AI::TARGET_SCRIPT_SUPPLIED-0xe0898>
    0x217137c: cmp    eax,DWORD PTR [rcx]
    0x217137e: sete   al
    0x2171381: jmp    2171392
    0x2171383: lea    rdi,[rsp+0x80]
    0x217138b: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2171390: xor    eax,eax
    0x2171392: add    rsp,0xf8
    0x2171399: pop    rbx
    0x217139a: pop    r12
    0x217139c: pop    r13
    0x217139e: pop    r14
    0x21713a0: pop    r15
    0x21713a2: pop    rbp
    0x21713a3: ret
    0x21713a4: mov    rbx,rax
    0x21713a7: jmp    21713bc
    0x21713a9: jmp    21713ee
    0x21713ab: jmp    21713cd
    0x21713ad: jmp    21713af
    0x21713af: mov    rbx,rax
    0x21713b2: lea    rdi,[rsp+0x30]
    0x21713b7: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x21713bc: lea    rdi,[rsp+0x80]
    0x21713c4: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x21713c9: jmp    217140c
    0x21713cb: jmp    21713cd
    0x21713cd: mov    rbx,rax
    0x21713d0: lea    rdi,[rsp+0x80]
    0x21713d8: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21713dd: jmp    217140c
    0x21713df: mov    rbx,rax
    0x21713e2: lea    rdi,[rsp+0x50]
    0x21713e7: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x21713ec: jmp    217140c
    0x21713ee: mov    rbx,rax
    0x21713f1: jmp    21713ff
    0x21713f3: jmp    21713fc
    0x21713f5: mov    rbx,rax
    0x21713f8: jmp    21713ff
    0x21713fa: jmp    21713fc
    0x21713fc: mov    rbx,rax
    0x21713ff: lea    rdi,[rsp+0x80]
    0x2171407: call   1e45000 <Types::Vector<GameCore::AI::CivKnowledge::ArmyUnitInfo, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x217140c: mov    rdi,rbx
    0x217140f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2170530";
}
// XP2 pending 0x2171460
bool GameCore::AI::Operation::OperationEvaluator::GetNextPotentialStartPoint(uint & i, GameCore::PlotCoord & location) const {
    /* XP2 assembly
    0x2171460: push   rbp
    0x2171461: push   r15
    0x2171463: push   r14
    0x2171465: push   r12
    0x2171467: push   rbx
    0x2171468: mov    r14,rdx
    0x217146b: mov    rbx,rsi
    0x217146e: mov    r15,rdi
    0x2171471: lea    r12,[r15+0x40]
    0x2171475: mov    rdi,r12
    0x2171478: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x217147d: test   al,al
    0x217147f: je     2171496
    0x2171481: mov    rax,QWORD PTR [r12]
    0x2171485: mov    QWORD PTR [r14],rax
    0x2171488: mov    eax,DWORD PTR [rbx]
    0x217148a: lea    ecx,[rax+0x1]
    0x217148d: mov    DWORD PTR [rbx],ecx
    0x217148f: test   eax,eax
    0x2171491: sete   al
    0x2171494: jmp    21714f9
    0x2171496: mov    ebp,DWORD PTR [rbx]
    0x2171498: mov    rdi,QWORD PTR [r15+0x30]
    0x217149c: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21714a1: mov    rdi,rax
    0x21714a4: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x21714a9: mov    rdi,rax
    0x21714ac: call   1f7e3f0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::Size() const@plt>
    0x21714b1: cmp    ebp,eax
    0x21714b3: jae    21714f7
    0x21714b5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21714c0: mov    rdi,QWORD PTR [r15+0x30]
    0x21714c4: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21714c9: mov    rdi,rax
    0x21714cc: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x21714d1: mov    esi,DWORD PTR [rbx]
    0x21714d3: lea    ecx,[rsi+0x1]
    0x21714d6: mov    DWORD PTR [rbx],ecx
    0x21714d8: mov    rdi,rax
    0x21714db: call   1e8c0b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::GetAtIndex(int) const@plt>
    0x21714e0: test   rax,rax
    0x21714e3: je     21714c0
    0x21714e5: mov    rdi,rax
    0x21714e8: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21714ed: mov    rax,QWORD PTR [rax]
    0x21714f0: mov    QWORD PTR [r14],rax
    0x21714f3: mov    al,0x1
    0x21714f5: jmp    21714f9
    0x21714f7: xor    eax,eax
    0x21714f9: pop    rbx
    0x21714fa: pop    r12
    0x21714fc: pop    r14
    0x21714fe: pop    r15
    0x2171500: pop    rbp
    0x2171501: ret
    */
    throw "TODO: reconstruct 0x2171460";
}
#endif // XP2 scaffold
