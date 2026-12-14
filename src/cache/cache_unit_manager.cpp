
#if 0 // XP2 scaffold
// GameCore::Cache::Unit::MovementNode
// XP2 pending 0x2807d60
GameCore::Cache::Unit::MovementNode::MovementNode(GameCore::Cache::Unit::MovementNode &&) {
    /* XP2 assembly
    0x2807d60: push   r14
    0x2807d62: push   rbx
    0x2807d63: push   rax
    0x2807d64: mov    rbx,rsi
    0x2807d67: mov    r14,rdi
    0x2807d6a: call   1f4ccf0 <GameCore::Pathfinder::ResultNode::ResultNode(GameCore::Pathfinder::ResultNode&&)@plt>
    0x2807d6f: mov    eax,DWORD PTR [rbx+0x10]
    0x2807d72: mov    DWORD PTR [r14+0x10],eax
    0x2807d76: add    rsp,0x8
    0x2807d7a: pop    rbx
    0x2807d7b: pop    r14
    0x2807d7d: ret
    */
    throw "TODO: reconstruct 0x2807d60";
}
// XP2 pending 0x2807cc0
GameCore::Cache::Unit::MovementNode::MovementNode() {
    /* XP2 assembly
    0x2807cc0: push   rbx
    0x2807cc1: mov    rbx,rdi
    0x2807cc4: call   1f12770 <GameCore::Pathfinder::ResultNode::ResultNode()@plt>
    0x2807cc9: mov    DWORD PTR [rbx+0x10],0xffffffff
    0x2807cd0: pop    rbx
    0x2807cd1: ret
    */
    throw "TODO: reconstruct 0x2807cc0";
}
// XP2 pending 0x2805f10
void GameCore::Cache::Unit::MovementNode::Copy(const GameCore::Pathfinder::ResultNode & kSrc) {
    /* XP2 assembly
    0x2805f10: jmp    1e81410 <GameCore::Pathfinder::ResultNode::operator=(GameCore::Pathfinder::ResultNode const&)@plt>
    */
    throw "TODO: reconstruct 0x2805f10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Unit::MovementNodeArray
// XP2 pending 0x27b3a90
GameCore::Cache::Unit::MovementNodeArray::MovementNodeArray() {
    /* XP2 assembly
    0x27b3a90: jmp    1e727c0 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    throw "TODO: reconstruct 0x27b3a90";
}
// XP2 pending 0x2805f20
const GameCore::Cache::Unit::MovementNode * GameCore::Cache::Unit::MovementNodeArray::GetTurnDest(int iTurn) const {
    /* XP2 assembly
    0x2805f20: push   rbp
    0x2805f21: push   r15
    0x2805f23: push   r14
    0x2805f25: push   r13
    0x2805f27: push   r12
    0x2805f29: push   rbx
    0x2805f2a: push   rax
    0x2805f2b: mov    r14d,esi
    0x2805f2e: mov    r15,rdi
    0x2805f31: call   1ee5cd0 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2805f36: mov    ebx,eax
    0x2805f38: test   ebx,ebx
    0x2805f3a: je     2805fad
    0x2805f3c: lea    r12d,[rbx-0x1]
    0x2805f40: mov    rdi,r15
    0x2805f43: mov    rsi,r12
    0x2805f46: call   1ed2430 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x2805f4b: mov    r13,rax
    0x2805f4e: cmp    DWORD PTR [r13+0x4],r14d
    0x2805f52: sete   al
    0x2805f55: test   r12d,r12d
    0x2805f58: je     2805fa3
    0x2805f5a: mov    ebp,0x1
    0x2805f5f: sub    ebp,ebx
    0x2805f61: add    ebx,0xfffffffe
    0x2805f64: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2805f70: test   al,0x1
    0x2805f72: je     2805f85
    0x2805f74: mov    rdi,r15
    0x2805f77: mov    rsi,rbx
    0x2805f7a: call   1ed2430 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x2805f7f: cmp    DWORD PTR [rax+0x4],r14d
    0x2805f83: jg     2805fb0
    0x2805f85: mov    rdi,r15
    0x2805f88: mov    rsi,rbx
    0x2805f8b: call   1ed2430 <Types::Vector<GameCore::Cache::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x2805f90: mov    r13,rax
    0x2805f93: cmp    DWORD PTR [r13+0x4],r14d
    0x2805f97: sete   al
    0x2805f9a: add    rbx,0xffffffffffffffff
    0x2805f9e: add    ebp,0x1
    0x2805fa1: jne    2805f70
    0x2805fa3: xor    ecx,ecx
    0x2805fa5: test   al,al
    0x2805fa7: cmove  r13,rcx
    0x2805fab: jmp    2805fb0
    0x2805fad: xor    r13d,r13d
    0x2805fb0: mov    rax,r13
    0x2805fb3: add    rsp,0x8
    0x2805fb7: pop    rbx
    0x2805fb8: pop    r12
    0x2805fba: pop    r13
    0x2805fbc: pop    r14
    0x2805fbe: pop    r15
    0x2805fc0: pop    rbp
    0x2805fc1: ret
    */
    throw "TODO: reconstruct 0x2805f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Unit::MovementObstacles
// XP2 pending 0x27b3aa0
GameCore::Cache::Unit::MovementObstacles::MovementObstacles() {
    /* XP2 assembly
    0x27b3aa0: jmp    1e39f70 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::Vector()@plt>
    */
    throw "TODO: reconstruct 0x27b3aa0";
}
// XP2 pending 0x27b3b00
GameCore::Cache::Unit::MovementObstacles::~MovementObstacles() {
    /* XP2 assembly
    0x27b3b00: jmp    1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x27b3b00";
}
#endif // XP2 scaffold
