
#if 0 // XP2 scaffold
// GameCore::Exports::MapImprovement
// XP2 pending 0x2c8b550
GameCore::Exports::MapImprovement::MapImprovement(GameCore::Map::Improvement::Instance kImprovement) {
    /* XP2 assembly
    0x2c8b550: push   r14
    0x2c8b552: push   rbx
    0x2c8b553: push   rax
    0x2c8b554: mov    r14,rsi
    0x2c8b557: mov    rbx,rdi
    0x2c8b55a: call   1f4bcd0 <GameCore::Interfaces::IMapImprovement1::IMapImprovement1()@plt>
    0x2c8b55f: mov    rax,QWORD PTR [rip+0xe9094a]        # 3b1beb0 <vtable for GameCore::Exports::MapImprovement+0x2d8f0>
    0x2c8b566: add    rax,0x10
    0x2c8b56a: mov    QWORD PTR [rbx],rax
    0x2c8b56d: mov    QWORD PTR [rbx+0x8],r14
    0x2c8b571: mov    DWORD PTR [rbx+0x10],0x1
    0x2c8b578: add    rsp,0x8
    0x2c8b57c: pop    rbx
    0x2c8b57d: pop    r14
    0x2c8b57f: ret
    */
    throw "TODO: reconstruct 0x2c8b550";
}
// XP2 pending 0x2c8b580
GameCore::Exports::MapImprovement::~MapImprovement() {
    /* XP2 assembly
    0x2c8b580: ret
    */
    throw "TODO: reconstruct 0x2c8b580";
}
// XP2 pending 0x2c8b590
void * GameCore::Exports::MapImprovement::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c8b590: push   r15
    0x2c8b592: push   r14
    0x2c8b594: push   rbx
    0x2c8b595: mov    r15,rdx
    0x2c8b598: mov    rbx,rsi
    0x2c8b59b: mov    r14,rdi
    0x2c8b59e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c8b5a3: mov    rcx,rdx
    0x2c8b5a6: mov    rdi,rbx
    0x2c8b5a9: mov    rsi,r15
    0x2c8b5ac: mov    rdx,rax
    0x2c8b5af: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8b5b4: test   al,al
    0x2c8b5b6: jne    2c8b5d2
    0x2c8b5b8: call   1ea26f0 <GameCore::Interfaces::IMapImprovement1::GetInterfaceId()@plt>
    0x2c8b5bd: mov    rcx,rdx
    0x2c8b5c0: mov    rdi,rbx
    0x2c8b5c3: mov    rsi,r15
    0x2c8b5c6: mov    rdx,rax
    0x2c8b5c9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8b5ce: test   al,al
    0x2c8b5d0: je     2c8b5dc
    0x2c8b5d2: mov    rdi,r14
    0x2c8b5d5: call   1ee1570 <GameCore::Exports::MapImprovement::IncrementReference()@plt>
    0x2c8b5da: jmp    2c8b5df
    0x2c8b5dc: xor    r14d,r14d
    0x2c8b5df: mov    rax,r14
    0x2c8b5e2: pop    rbx
    0x2c8b5e3: pop    r14
    0x2c8b5e5: pop    r15
    0x2c8b5e7: ret
    */
    throw "TODO: reconstruct 0x2c8b590";
}
// XP2 pending 0x2c8b600
GameCore::ImprovementTypes GameCore::Exports::MapImprovement::GetType() const {
    /* XP2 assembly
    0x2c8b600: push   rbx
    0x2c8b601: mov    rbx,rdi
    0x2c8b604: add    rbx,0x8
    0x2c8b608: mov    rdi,rbx
    0x2c8b60b: call   1e18510 <GameCore::Map::Improvement::Instance::IsValid() const@plt>
    0x2c8b610: test   al,al
    0x2c8b612: je     2c8b61d
    0x2c8b614: mov    rdi,rbx
    0x2c8b617: pop    rbx
    0x2c8b618: jmp    1f96e50 <GameCore::Map::Improvement::Instance::GetType() const@plt>
    0x2c8b61d: mov    eax,0xffffffff
    0x2c8b622: pop    rbx
    0x2c8b623: ret
    */
    throw "TODO: reconstruct 0x2c8b600";
}
// XP2 pending 0x2c8b630
GameCore::PlayerTypes GameCore::Exports::MapImprovement::GetOwner() const {
    /* XP2 assembly
    0x2c8b630: push   rbx
    0x2c8b631: mov    rbx,rdi
    0x2c8b634: add    rbx,0x8
    0x2c8b638: mov    rdi,rbx
    0x2c8b63b: call   1e18510 <GameCore::Map::Improvement::Instance::IsValid() const@plt>
    0x2c8b640: test   al,al
    0x2c8b642: je     2c8b64d
    0x2c8b644: mov    rdi,rbx
    0x2c8b647: pop    rbx
    0x2c8b648: jmp    1fa9de0 <GameCore::Map::Improvement::Instance::GetOwner() const@plt>
    0x2c8b64d: mov    eax,0xffffffff
    0x2c8b652: pop    rbx
    0x2c8b653: ret
    */
    throw "TODO: reconstruct 0x2c8b630";
}
// XP2 pending 0x2c8b660
GameCore::Player::ComponentID GameCore::Exports::MapImprovement::GetID() const {
    /* XP2 assembly
    0x2c8b660: push   r14
    0x2c8b662: push   rbx
    0x2c8b663: push   rax
    0x2c8b664: mov    rbx,rsi
    0x2c8b667: mov    r14,rdi
    0x2c8b66a: add    rbx,0x8
    0x2c8b66e: mov    rdi,rbx
    0x2c8b671: call   1e18510 <GameCore::Map::Improvement::Instance::IsValid() const@plt>
    0x2c8b676: mov    rdi,r14
    0x2c8b679: test   al,al
    0x2c8b67b: je     2c8b687
    0x2c8b67d: mov    rsi,rbx
    0x2c8b680: call   1f75280 <GameCore::Map::Improvement::Instance::GetID() const@plt>
    0x2c8b685: jmp    2c8b68c
    0x2c8b687: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2c8b68c: mov    rax,r14
    0x2c8b68f: add    rsp,0x8
    0x2c8b693: pop    rbx
    0x2c8b694: pop    r14
    0x2c8b696: ret
    */
    throw "TODO: reconstruct 0x2c8b660";
}
// XP2 pending 0x2c8b6a0
bool GameCore::Exports::MapImprovement::HasDirection(GameCore::DirectionTypes eDirection) const {
    /* XP2 assembly
    0x2c8b6a0: push   rbp
    0x2c8b6a1: push   rbx
    0x2c8b6a2: push   rax
    0x2c8b6a3: mov    ebp,esi
    0x2c8b6a5: mov    rbx,rdi
    0x2c8b6a8: add    rbx,0x8
    0x2c8b6ac: mov    rdi,rbx
    0x2c8b6af: call   1e18510 <GameCore::Map::Improvement::Instance::IsValid() const@plt>
    0x2c8b6b4: test   al,al
    0x2c8b6b6: je     2c8b6c8
    0x2c8b6b8: mov    rdi,rbx
    0x2c8b6bb: mov    esi,ebp
    0x2c8b6bd: add    rsp,0x8
    0x2c8b6c1: pop    rbx
    0x2c8b6c2: pop    rbp
    0x2c8b6c3: jmp    1f0b9f0 <GameCore::Map::Improvement::Instance::HasDirection(GameCore::DirectionTypes) const@plt>
    0x2c8b6c8: xor    eax,eax
    0x2c8b6ca: add    rsp,0x8
    0x2c8b6ce: pop    rbx
    0x2c8b6cf: pop    rbp
    0x2c8b6d0: ret
    */
    throw "TODO: reconstruct 0x2c8b6a0";
}
// XP2 pending 0x2c8b6e0
uint GameCore::Exports::MapImprovement::GetDirections() const {
    /* XP2 assembly
    0x2c8b6e0: push   rbx
    0x2c8b6e1: mov    rbx,rdi
    0x2c8b6e4: add    rbx,0x8
    0x2c8b6e8: mov    rdi,rbx
    0x2c8b6eb: call   1e18510 <GameCore::Map::Improvement::Instance::IsValid() const@plt>
    0x2c8b6f0: test   al,al
    0x2c8b6f2: je     2c8b6fd
    0x2c8b6f4: mov    rdi,rbx
    0x2c8b6f7: pop    rbx
    0x2c8b6f8: jmp    1f22420 <GameCore::Map::Improvement::Instance::GetDirections() const@plt>
    0x2c8b6fd: xor    eax,eax
    0x2c8b6ff: pop    rbx
    0x2c8b700: ret
    */
    throw "TODO: reconstruct 0x2c8b6e0";
}
// XP2 pending 0x2c8b710
bool GameCore::Exports::MapImprovement::IsPillaged() const {
    /* XP2 assembly
    0x2c8b710: push   rbx
    0x2c8b711: mov    rbx,rdi
    0x2c8b714: add    rbx,0x8
    0x2c8b718: mov    rdi,rbx
    0x2c8b71b: call   1e18510 <GameCore::Map::Improvement::Instance::IsValid() const@plt>
    0x2c8b720: test   al,al
    0x2c8b722: je     2c8b72d
    0x2c8b724: mov    rdi,rbx
    0x2c8b727: pop    rbx
    0x2c8b728: jmp    1eebbf0 <GameCore::Map::Improvement::Instance::IsPillaged() const@plt>
    0x2c8b72d: xor    eax,eax
    0x2c8b72f: pop    rbx
    0x2c8b730: ret
    */
    throw "TODO: reconstruct 0x2c8b710";
}
// XP2 pending 0x2c8b740
const GameCore::Interfaces::IMapImprovement1::PropertyMap & GameCore::Exports::MapImprovement::GetProperties() const {
    /* XP2 assembly
    0x2c8b740: push   rbx
    0x2c8b741: mov    rbx,rdi
    0x2c8b744: add    rbx,0x8
    0x2c8b748: mov    rdi,rbx
    0x2c8b74b: call   1e18510 <GameCore::Map::Improvement::Instance::IsValid() const@plt>
    0x2c8b750: test   al,al
    0x2c8b752: je     2c8b75d
    0x2c8b754: mov    rdi,rbx
    0x2c8b757: pop    rbx
    0x2c8b758: jmp    1efeb10 <GameCore::Map::Improvement::Instance::GetProperties() const@plt>
    0x2c8b75d: lea    rax,[rip+0xf7b654]        # 3c06db8 <GameCore::Exports::ms_kEmptyProperties>
    0x2c8b764: pop    rbx
    0x2c8b765: ret
    */
    throw "TODO: reconstruct 0x2c8b740";
}
// XP2 pending 0x2c8b5f0
void GameCore::Exports::MapImprovement::Destroy() {
    /* XP2 assembly
    0x2c8b5f0: jmp    1e37130 <GameCore::Exports::MapImprovement::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c8b5f0";
}
// XP2 pending 0x2c8b7b0
unsigned int GameCore::Exports::MapImprovement::IncrementReference() {
    /* XP2 assembly
    0x2c8b7b0: mov    eax,DWORD PTR [rdi+0x10]
    0x2c8b7b3: add    eax,0x1
    0x2c8b7b6: mov    DWORD PTR [rdi+0x10],eax
    0x2c8b7b9: ret
    */
    throw "TODO: reconstruct 0x2c8b7b0";
}
// XP2 pending 0x2c8b7c0
unsigned int GameCore::Exports::MapImprovement::DecrementReference() {
    /* XP2 assembly
    0x2c8b7c0: mov    eax,DWORD PTR [rdi+0x10]
    0x2c8b7c3: cmp    eax,0x1
    0x2c8b7c6: jne    2c8b7d5
    0x2c8b7c8: push   rax
    0x2c8b7c9: call   1f724f0 <GameCore::Exports::MapImprovement::operator delete(void*)@plt>
    0x2c8b7ce: xor    eax,eax
    0x2c8b7d0: add    rsp,0x8
    0x2c8b7d4: ret
    0x2c8b7d5: add    eax,0xffffffff
    0x2c8b7d8: mov    DWORD PTR [rdi+0x10],eax
    0x2c8b7db: ret
    */
    throw "TODO: reconstruct 0x2c8b7c0";
}
// XP2 pending 0x2c8b530
void GameCore::Exports::MapImprovement::operator delete(void * p) {
    /* XP2 assembly
    0x2c8b530: push   rax
    0x2c8b531: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c8b536: pop    rax
    0x2c8b537: ret
    0x2c8b538: mov    rdi,rax
    0x2c8b53b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c8b530";
}
// XP2 pending 0x2c8b540
void * GameCore::Exports::MapImprovement::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c8b540: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c8b540";
}
#endif // XP2 scaffold
