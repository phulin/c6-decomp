
#if 0 // XP2 scaffold
// GameCore::Exports::YieldManager
// XP2 pending 0x2c947e0
GameCore::Exports::YieldManager::YieldManager(GameCore::Map::Improvement::Yields * pkYieldManager) {
    /* XP2 assembly
    0x2c947e0: push   r14
    0x2c947e2: push   rbx
    0x2c947e3: push   rax
    0x2c947e4: mov    r14,rsi
    0x2c947e7: mov    rbx,rdi
    0x2c947ea: call   1f775d0 <GameCore::Interfaces::IYieldManager1::IYieldManager1()@plt>
    0x2c947ef: mov    rax,QWORD PTR [rip+0xe8adaa]        # 3b1f5a0 <vtable for GameCore::Exports::YieldManager+0x2e6c0>
    0x2c947f6: add    rax,0x10
    0x2c947fa: mov    QWORD PTR [rbx],rax
    0x2c947fd: mov    QWORD PTR [rbx+0x8],r14
    0x2c94801: mov    DWORD PTR [rbx+0x10],0x1
    0x2c94808: add    rsp,0x8
    0x2c9480c: pop    rbx
    0x2c9480d: pop    r14
    0x2c9480f: ret
    */
    throw "TODO: reconstruct 0x2c947e0";
}
// XP2 pending 0x2c94810
GameCore::Exports::YieldManager::~YieldManager() {
    /* XP2 assembly
    0x2c94810: ret
    */
    throw "TODO: reconstruct 0x2c94810";
}
// XP2 pending 0x2c94820
void * GameCore::Exports::YieldManager::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c94820: push   r15
    0x2c94822: push   r14
    0x2c94824: push   rbx
    0x2c94825: mov    r15,rdx
    0x2c94828: mov    rbx,rsi
    0x2c9482b: mov    r14,rdi
    0x2c9482e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c94833: mov    rcx,rdx
    0x2c94836: mov    rdi,rbx
    0x2c94839: mov    rsi,r15
    0x2c9483c: mov    rdx,rax
    0x2c9483f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c94844: test   al,al
    0x2c94846: jne    2c94862
    0x2c94848: call   1e00f90 <GameCore::Interfaces::IYieldManager1::GetInterfaceId()@plt>
    0x2c9484d: mov    rcx,rdx
    0x2c94850: mov    rdi,rbx
    0x2c94853: mov    rsi,r15
    0x2c94856: mov    rdx,rax
    0x2c94859: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c9485e: test   al,al
    0x2c94860: je     2c9486c
    0x2c94862: mov    rdi,r14
    0x2c94865: call   1f505e0 <GameCore::Exports::YieldManager::IncrementReference()@plt>
    0x2c9486a: jmp    2c9486f
    0x2c9486c: xor    r14d,r14d
    0x2c9486f: mov    rax,r14
    0x2c94872: pop    rbx
    0x2c94873: pop    r14
    0x2c94875: pop    r15
    0x2c94877: ret
    */
    throw "TODO: reconstruct 0x2c94820";
}
// XP2 pending 0x2c94890
int GameCore::Exports::YieldManager::GetYieldFrom(GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield, uint uiPlotIndex) {
    /* XP2 assembly
    0x2c94890: push   rbp
    0x2c94891: push   r15
    0x2c94893: push   r14
    0x2c94895: push   rbx
    0x2c94896: push   rax
    0x2c94897: mov    ebp,ecx
    0x2c94899: mov    r14d,edx
    0x2c9489c: mov    r15d,esi
    0x2c9489f: mov    rbx,QWORD PTR [rdi+0x8]
    0x2c948a3: test   rbx,rbx
    0x2c948a6: je     2c948d6
    0x2c948a8: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2c948ad: mov    rcx,QWORD PTR [rax]
    0x2c948b0: mov    rdi,rax
    0x2c948b3: mov    esi,ebp
    0x2c948b5: call   QWORD PTR [rcx+0x48]
    0x2c948b8: xor    r8d,r8d
    0x2c948bb: mov    rdi,rbx
    0x2c948be: mov    esi,r15d
    0x2c948c1: mov    edx,r14d
    0x2c948c4: mov    rcx,rax
    0x2c948c7: add    rsp,0x8
    0x2c948cb: pop    rbx
    0x2c948cc: pop    r14
    0x2c948ce: pop    r15
    0x2c948d0: pop    rbp
    0x2c948d1: jmp    1f9b480 <GameCore::Map::Improvement::Yields::GetYieldFrom(GameCore::DistrictTypes, GameCore::YieldTypes, GameCore::Map::Plot::Instance const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> > const*) const@plt>
    0x2c948d6: xor    eax,eax
    0x2c948d8: add    rsp,0x8
    0x2c948dc: pop    rbx
    0x2c948dd: pop    r14
    0x2c948df: pop    r15
    0x2c948e1: pop    rbp
    0x2c948e2: ret
    */
    throw "TODO: reconstruct 0x2c94890";
}
// XP2 pending 0x2c948f0
int GameCore::Exports::YieldManager::GetYieldFrom(GameCore::ImprovementTypes eImprovement, GameCore::YieldTypes eYield, uint uiPlotIndex) {
    /* XP2 assembly
    0x2c948f0: push   rbp
    0x2c948f1: push   r15
    0x2c948f3: push   r14
    0x2c948f5: push   rbx
    0x2c948f6: push   rax
    0x2c948f7: mov    ebp,ecx
    0x2c948f9: mov    r14d,edx
    0x2c948fc: mov    r15d,esi
    0x2c948ff: mov    rbx,QWORD PTR [rdi+0x8]
    0x2c94903: test   rbx,rbx
    0x2c94906: je     2c94936
    0x2c94908: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2c9490d: mov    rcx,QWORD PTR [rax]
    0x2c94910: mov    rdi,rax
    0x2c94913: mov    esi,ebp
    0x2c94915: call   QWORD PTR [rcx+0x48]
    0x2c94918: xor    r8d,r8d
    0x2c9491b: mov    rdi,rbx
    0x2c9491e: mov    esi,r15d
    0x2c94921: mov    edx,r14d
    0x2c94924: mov    rcx,rax
    0x2c94927: add    rsp,0x8
    0x2c9492b: pop    rbx
    0x2c9492c: pop    r14
    0x2c9492e: pop    r15
    0x2c94930: pop    rbp
    0x2c94931: jmp    1e4c6a0 <GameCore::Map::Improvement::Yields::GetYieldFrom(GameCore::ImprovementTypes, GameCore::YieldTypes, GameCore::Map::Plot::Instance const*, std::__1::list<GameCore::Map::Improvement::Yields::YieldContributions, std::__1::allocator<GameCore::Map::Improvement::Yields::YieldContributions> >*) const@plt>
    0x2c94936: xor    eax,eax
    0x2c94938: add    rsp,0x8
    0x2c9493c: pop    rbx
    0x2c9493d: pop    r14
    0x2c9493f: pop    r15
    0x2c94941: pop    rbp
    0x2c94942: ret
    */
    throw "TODO: reconstruct 0x2c948f0";
}
// XP2 pending 0x2c94950
int GameCore::Exports::YieldManager::GetPlayerYieldFrom(GameCore::PlayerTypes ePlayer, GameCore::ImprovementTypes eImprovement, GameCore::YieldTypes eYield, uint uiPlotIndex, GameCore::Interfaces::YieldContributions::Container * pkContributions) {
    /* XP2 assembly
    0x2c94950: push   rbp
    0x2c94951: push   r15
    0x2c94953: push   r14
    0x2c94955: push   r13
    0x2c94957: push   r12
    0x2c94959: push   rbx
    0x2c9495a: sub    rsp,0x18
    0x2c9495e: mov    r14,r9
    0x2c94961: mov    ebp,r8d
    0x2c94964: mov    r15d,ecx
    0x2c94967: mov    r12d,edx
    0x2c9496a: mov    r13d,esi
    0x2c9496d: mov    rbx,QWORD PTR [rdi+0x8]
    0x2c94971: test   rbx,rbx
    0x2c94974: je     2c949ce
    0x2c94976: mov    rax,rsp
    0x2c94979: mov    QWORD PTR [rsp],rax
    0x2c9497d: mov    QWORD PTR [rsp+0x8],rax
    0x2c94982: mov    QWORD PTR [rsp+0x10],0x0
    0x2c9498b: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2c94990: mov    rcx,QWORD PTR [rax]
    0x2c94993: mov    rdi,rax
    0x2c94996: mov    esi,ebp
    0x2c94998: call   QWORD PTR [rcx+0x48]
    0x2c9499b: mov    r9,rsp
    0x2c9499e: mov    rdi,rbx
    0x2c949a1: mov    esi,r13d
    0x2c949a4: mov    edx,r12d
    0x2c949a7: mov    ecx,r15d
    0x2c949aa: mov    r8,rax
    0x2c949ad: call   1f3dc60 <GameCore::Map::Improvement::Yields::GetPlayerYieldFrom(GameCore::PlayerTypes, GameCore::ImprovementTypes, GameCore::YieldTypes, GameCore::Map::Plot::Instance const*, std::__1::list<GameCore::Map::Improvement::Yields::YieldContributions, std::__1::allocator<GameCore::Map::Improvement::Yields::YieldContributions> >*) const@plt>
    0x2c949b2: mov    ebx,eax
    0x2c949b4: test   r14,r14
    0x2c949b7: je     2c949c4
    0x2c949b9: mov    rsi,rsp
    0x2c949bc: mov    rdi,r14
    0x2c949bf: call   2c94a00 <GameCore::Exports::CopyTo(Data::TypedVariantMap*, std::__1::list<GameCore::Map::Improvement::Yields::YieldContributions, std::__1::allocator<GameCore::Map::Improvement::Yields::YieldContributions> > const&)>
    0x2c949c4: mov    rdi,rsp
    0x2c949c7: call   1f6abe0 <std::__1::__list_imp<GameCore::Map::Improvement::Yields::YieldContributions, std::__1::allocator<GameCore::Map::Improvement::Yields::YieldContributions> >::~__list_imp()@plt>
    0x2c949cc: jmp    2c949d0
    0x2c949ce: xor    ebx,ebx
    0x2c949d0: mov    eax,ebx
    0x2c949d2: add    rsp,0x18
    0x2c949d6: pop    rbx
    0x2c949d7: pop    r12
    0x2c949d9: pop    r13
    0x2c949db: pop    r14
    0x2c949dd: pop    r15
    0x2c949df: pop    rbp
    0x2c949e0: ret
    0x2c949e1: mov    rbx,rax
    0x2c949e4: mov    rdi,rsp
    0x2c949e7: call   1f6abe0 <std::__1::__list_imp<GameCore::Map::Improvement::Yields::YieldContributions, std::__1::allocator<GameCore::Map::Improvement::Yields::YieldContributions> >::~__list_imp()@plt>
    0x2c949ec: mov    rdi,rbx
    0x2c949ef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c94950";
}
// XP2 pending 0x2c94880
void GameCore::Exports::YieldManager::Destroy() {
    /* XP2 assembly
    0x2c94880: jmp    1e3d230 <GameCore::Exports::YieldManager::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c94880";
}
// XP2 pending 0x2c94b80
unsigned int GameCore::Exports::YieldManager::IncrementReference() {
    /* XP2 assembly
    0x2c94b80: mov    eax,DWORD PTR [rdi+0x10]
    0x2c94b83: add    eax,0x1
    0x2c94b86: mov    DWORD PTR [rdi+0x10],eax
    0x2c94b89: ret
    */
    throw "TODO: reconstruct 0x2c94b80";
}
// XP2 pending 0x2c94b90
unsigned int GameCore::Exports::YieldManager::DecrementReference() {
    /* XP2 assembly
    0x2c94b90: mov    eax,DWORD PTR [rdi+0x10]
    0x2c94b93: cmp    eax,0x1
    0x2c94b96: jne    2c94ba5
    0x2c94b98: push   rax
    0x2c94b99: call   1ee2ab0 <GameCore::Exports::YieldManager::operator delete(void*)@plt>
    0x2c94b9e: xor    eax,eax
    0x2c94ba0: add    rsp,0x8
    0x2c94ba4: ret
    0x2c94ba5: add    eax,0xffffffff
    0x2c94ba8: mov    DWORD PTR [rdi+0x10],eax
    0x2c94bab: ret
    */
    throw "TODO: reconstruct 0x2c94b90";
}
// XP2 pending 0x2c947c0
void GameCore::Exports::YieldManager::operator delete(void * p) {
    /* XP2 assembly
    0x2c947c0: push   rax
    0x2c947c1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c947c6: pop    rax
    0x2c947c7: ret
    0x2c947c8: mov    rdi,rax
    0x2c947cb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c947c0";
}
// XP2 pending 0x2c947d0
void * GameCore::Exports::YieldManager::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c947d0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c947d0";
}
#endif // XP2 scaffold
