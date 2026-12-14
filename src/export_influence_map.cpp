
#if 0 // XP2 scaffold
// GameCore::Exports::InfluenceMap
// XP2 pending 0x2c89660
GameCore::Exports::InfluenceMap::InfluenceMap(GameCore::AI::InfluenceMap * pkInfluenceMap) {
    /* XP2 assembly
    0x2c89660: push   r14
    0x2c89662: push   rbx
    0x2c89663: push   rax
    0x2c89664: mov    r14,rsi
    0x2c89667: mov    rbx,rdi
    0x2c8966a: call   1e89f00 <GameCore::Interfaces::IInfluenceMap1::IInfluenceMap1()@plt>
    0x2c8966f: mov    rax,QWORD PTR [rip+0xe969ca]        # 3b20040 <vtable for GameCore::Exports::InfluenceMap+0x32130>
    0x2c89676: add    rax,0x10
    0x2c8967a: mov    QWORD PTR [rbx],rax
    0x2c8967d: mov    QWORD PTR [rbx+0x8],r14
    0x2c89681: mov    QWORD PTR [rbx+0x10],0x0
    0x2c89689: mov    DWORD PTR [rbx+0x18],0x1
    0x2c89690: add    rsp,0x8
    0x2c89694: pop    rbx
    0x2c89695: pop    r14
    0x2c89697: ret
    */
    throw "TODO: reconstruct 0x2c89660";
}
// XP2 pending 0x2c896a0
GameCore::Exports::InfluenceMap::InfluenceMap(const GameCore::Cache::AI::InfluenceMap * pkInfluenceMap) {
    /* XP2 assembly
    0x2c896a0: push   r14
    0x2c896a2: push   rbx
    0x2c896a3: push   rax
    0x2c896a4: mov    r14,rsi
    0x2c896a7: mov    rbx,rdi
    0x2c896aa: call   1e89f00 <GameCore::Interfaces::IInfluenceMap1::IInfluenceMap1()@plt>
    0x2c896af: mov    rax,QWORD PTR [rip+0xe9698a]        # 3b20040 <vtable for GameCore::Exports::InfluenceMap+0x32130>
    0x2c896b6: add    rax,0x10
    0x2c896ba: mov    QWORD PTR [rbx],rax
    0x2c896bd: mov    QWORD PTR [rbx+0x8],0x0
    0x2c896c5: mov    QWORD PTR [rbx+0x10],r14
    0x2c896c9: mov    DWORD PTR [rbx+0x18],0x1
    0x2c896d0: add    rsp,0x8
    0x2c896d4: pop    rbx
    0x2c896d5: pop    r14
    0x2c896d7: ret
    */
    throw "TODO: reconstruct 0x2c896a0";
}
// XP2 pending 0x2c896e0
GameCore::Exports::InfluenceMap::~InfluenceMap() {
    /* XP2 assembly
    0x2c896e0: ret
    */
    throw "TODO: reconstruct 0x2c896e0";
}
// XP2 pending 0x2c896f0
void * GameCore::Exports::InfluenceMap::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c896f0: push   r15
    0x2c896f2: push   r14
    0x2c896f4: push   rbx
    0x2c896f5: mov    r15,rdx
    0x2c896f8: mov    rbx,rsi
    0x2c896fb: mov    r14,rdi
    0x2c896fe: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c89703: mov    rcx,rdx
    0x2c89706: mov    rdi,rbx
    0x2c89709: mov    rsi,r15
    0x2c8970c: mov    rdx,rax
    0x2c8970f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c89714: test   al,al
    0x2c89716: jne    2c89732
    0x2c89718: call   1e10f40 <GameCore::Interfaces::IInfluenceMap1::GetInterfaceId()@plt>
    0x2c8971d: mov    rcx,rdx
    0x2c89720: mov    rdi,rbx
    0x2c89723: mov    rsi,r15
    0x2c89726: mov    rdx,rax
    0x2c89729: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8972e: test   al,al
    0x2c89730: je     2c8973c
    0x2c89732: mov    rdi,r14
    0x2c89735: call   1e202b0 <GameCore::Exports::InfluenceMap::IncrementReference()@plt>
    0x2c8973a: jmp    2c8973f
    0x2c8973c: xor    r14d,r14d
    0x2c8973f: mov    rax,r14
    0x2c89742: pop    rbx
    0x2c89743: pop    r14
    0x2c89745: pop    r15
    0x2c89747: ret
    */
    throw "TODO: reconstruct 0x2c896f0";
}
// XP2 pending 0x2c89760
int GameCore::Exports::InfluenceMap::NumCells() const {
    /* XP2 assembly
    0x2c89760: mov    rax,QWORD PTR [rdi+0x8]
    0x2c89764: test   rax,rax
    0x2c89767: je     2c89771
    0x2c89769: mov    rdi,rax
    0x2c8976c: jmp    1e97850 <GameCore::AI::InfluenceMap::NumCells() const@plt>
    0x2c89771: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c89775: jmp    1dfed00 <GameCore::Cache::AI::InfluenceMap::NumCells() const@plt>
    */
    throw "TODO: reconstruct 0x2c89760";
}
// XP2 pending 0x2c89780
void GameCore::Exports::InfluenceMap::FillCells(short * cellData, uint mapSize) const {
    /* XP2 assembly
    0x2c89780: push   rbp
    0x2c89781: push   r15
    0x2c89783: push   r14
    0x2c89785: push   rbx
    0x2c89786: push   rax
    0x2c89787: mov    ebp,edx
    0x2c89789: mov    r14,rsi
    0x2c8978c: mov    rbx,rdi
    0x2c8978f: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c89793: test   rdi,rdi
    0x2c89796: je     2c897cd
    0x2c89798: call   1e97850 <GameCore::AI::InfluenceMap::NumCells() const@plt>
    0x2c8979d: mov    r15d,ebp
    0x2c897a0: cmp    eax,ebp
    0x2c897a2: ja     2c897b0
    0x2c897a4: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c897a8: call   1e97850 <GameCore::AI::InfluenceMap::NumCells() const@plt>
    0x2c897ad: mov    r15d,eax
    0x2c897b0: test   ebp,ebp
    0x2c897b2: je     2c89815
    0x2c897b4: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c897b8: call   1e53020 <GameCore::AI::InfluenceMap::front() const@plt>
    0x2c897bd: test   rax,rax
    0x2c897c0: je     2c89815
    0x2c897c2: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c897c6: call   1e53020 <GameCore::AI::InfluenceMap::front() const@plt>
    0x2c897cb: jmp    2c897fa
    0x2c897cd: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c897d1: call   1dfed00 <GameCore::Cache::AI::InfluenceMap::NumCells() const@plt>
    0x2c897d6: mov    r15d,ebp
    0x2c897d9: cmp    eax,ebp
    0x2c897db: ja     2c897e9
    0x2c897dd: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c897e1: call   1dfed00 <GameCore::Cache::AI::InfluenceMap::NumCells() const@plt>
    0x2c897e6: mov    r15d,eax
    0x2c897e9: test   ebp,ebp
    0x2c897eb: je     2c89815
    0x2c897ed: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c897f1: add    rdi,0x8
    0x2c897f5: call   1e19a00 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::front() const@plt>
    0x2c897fa: mov    edx,r15d
    0x2c897fd: add    rdx,rdx
    0x2c89800: mov    rdi,r14
    0x2c89803: mov    rsi,rax
    0x2c89806: add    rsp,0x8
    0x2c8980a: pop    rbx
    0x2c8980b: pop    r14
    0x2c8980d: pop    r15
    0x2c8980f: pop    rbp
    0x2c89810: jmp    1e25e30 <memcpy@plt>
    0x2c89815: add    rsp,0x8
    0x2c89819: pop    rbx
    0x2c8981a: pop    r14
    0x2c8981c: pop    r15
    0x2c8981e: pop    rbp
    0x2c8981f: ret
    */
    throw "TODO: reconstruct 0x2c89780";
}
// XP2 pending 0x2c89820
int GameCore::Exports::InfluenceMap::Find(GameCore::PlotCoord plot) const {
    /* XP2 assembly
    0x2c89820: push   r14
    0x2c89822: push   rbx
    0x2c89823: push   rax
    0x2c89824: mov    rax,QWORD PTR [rdi+0x8]
    0x2c89828: test   rax,rax
    0x2c8982b: je     2c8983c
    0x2c8982d: mov    rdi,rax
    0x2c89830: add    rsp,0x8
    0x2c89834: pop    rbx
    0x2c89835: pop    r14
    0x2c89837: jmp    1f9ac50 <GameCore::AI::InfluenceMap::GetInfluence(GameCore::PlotCoord const&) const@plt>
    0x2c8983c: mov    rbx,QWORD PTR [rdi+0x10]
    0x2c89840: mov    r14,rsp
    0x2c89843: mov    rdi,r14
    0x2c89846: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c8984b: mov    rdi,rbx
    0x2c8984e: mov    rsi,r14
    0x2c89851: call   1fa7190 <GameCore::Cache::AI::InfluenceMap::Find(GameCore::PlotCoord) const@plt>
    0x2c89856: add    rsp,0x8
    0x2c8985a: pop    rbx
    0x2c8985b: pop    r14
    0x2c8985d: ret
    */
    throw "TODO: reconstruct 0x2c89820";
}
// XP2 pending 0x2c89860
int GameCore::Exports::InfluenceMap::Find(int plot) const {
    /* XP2 assembly
    0x2c89860: mov    rax,QWORD PTR [rdi+0x8]
    0x2c89864: test   rax,rax
    0x2c89867: je     2c89871
    0x2c89869: mov    rdi,rax
    0x2c8986c: jmp    1e13e10 <GameCore::AI::InfluenceMap::GetInfluence(int) const@plt>
    0x2c89871: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c89875: jmp    1f60c70 <GameCore::Cache::AI::InfluenceMap::Find(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2c89860";
}
// XP2 pending 0x2c89750
void GameCore::Exports::InfluenceMap::Destroy() {
    /* XP2 assembly
    0x2c89750: jmp    1f215b0 <GameCore::Exports::InfluenceMap::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c89750";
}
// XP2 pending 0x2c898c0
unsigned int GameCore::Exports::InfluenceMap::IncrementReference() {
    /* XP2 assembly
    0x2c898c0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c898c3: add    eax,0x1
    0x2c898c6: mov    DWORD PTR [rdi+0x18],eax
    0x2c898c9: ret
    */
    throw "TODO: reconstruct 0x2c898c0";
}
// XP2 pending 0x2c898d0
unsigned int GameCore::Exports::InfluenceMap::DecrementReference() {
    /* XP2 assembly
    0x2c898d0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c898d3: cmp    eax,0x1
    0x2c898d6: jne    2c898e5
    0x2c898d8: push   rax
    0x2c898d9: call   1e954f0 <GameCore::Exports::InfluenceMap::operator delete(void*)@plt>
    0x2c898de: xor    eax,eax
    0x2c898e0: add    rsp,0x8
    0x2c898e4: ret
    0x2c898e5: add    eax,0xffffffff
    0x2c898e8: mov    DWORD PTR [rdi+0x18],eax
    0x2c898eb: ret
    */
    throw "TODO: reconstruct 0x2c898d0";
}
// XP2 pending 0x2c89640
void GameCore::Exports::InfluenceMap::operator delete(void * p) {
    /* XP2 assembly
    0x2c89640: push   rax
    0x2c89641: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c89646: pop    rax
    0x2c89647: ret
    0x2c89648: mov    rdi,rax
    0x2c8964b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c89640";
}
// XP2 pending 0x2c89650
void * GameCore::Exports::InfluenceMap::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c89650: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c89650";
}
#endif // XP2 scaffold
