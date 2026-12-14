
#if 0 // XP2 scaffold
// GameCore::Unit::MovementNodeArray
// XP2 pending 0x2ce59b0
GameCore::Unit::MovementNodeArray::MovementNodeArray() {
    /* XP2 assembly
    0x2ce59b0: jmp    1eda1b0 <Types::Vector<GameCore::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    throw "TODO: reconstruct 0x2ce59b0";
}
// XP2 pending 0x26aec30
const GameCore::Unit::MovementNode * GameCore::Unit::MovementNodeArray::GetTurnDest(int iTurn) const {
    /* XP2 assembly
    0x26aec30: push   rbp
    0x26aec31: push   r15
    0x26aec33: push   r14
    0x26aec35: push   r13
    0x26aec37: push   r12
    0x26aec39: push   rbx
    0x26aec3a: push   rax
    0x26aec3b: mov    r14d,esi
    0x26aec3e: mov    r15,rdi
    0x26aec41: call   1f2e950 <Types::Vector<GameCore::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26aec46: mov    ebx,eax
    0x26aec48: test   ebx,ebx
    0x26aec4a: je     26aecbd
    0x26aec4c: lea    r12d,[rbx-0x1]
    0x26aec50: mov    rdi,r15
    0x26aec53: mov    rsi,r12
    0x26aec56: call   1f50360 <Types::Vector<GameCore::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26aec5b: mov    r13,rax
    0x26aec5e: cmp    DWORD PTR [r13+0x4],r14d
    0x26aec62: sete   al
    0x26aec65: test   r12d,r12d
    0x26aec68: je     26aecb3
    0x26aec6a: mov    ebp,0x1
    0x26aec6f: sub    ebp,ebx
    0x26aec71: add    ebx,0xfffffffe
    0x26aec74: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26aec80: test   al,0x1
    0x26aec82: je     26aec95
    0x26aec84: mov    rdi,r15
    0x26aec87: mov    rsi,rbx
    0x26aec8a: call   1f50360 <Types::Vector<GameCore::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26aec8f: cmp    DWORD PTR [rax+0x4],r14d
    0x26aec93: jg     26aecc0
    0x26aec95: mov    rdi,r15
    0x26aec98: mov    rsi,rbx
    0x26aec9b: call   1f50360 <Types::Vector<GameCore::Unit::MovementNode, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26aeca0: mov    r13,rax
    0x26aeca3: cmp    DWORD PTR [r13+0x4],r14d
    0x26aeca7: sete   al
    0x26aecaa: add    rbx,0xffffffffffffffff
    0x26aecae: add    ebp,0x1
    0x26aecb1: jne    26aec80
    0x26aecb3: xor    ecx,ecx
    0x26aecb5: test   al,al
    0x26aecb7: cmove  r13,rcx
    0x26aecbb: jmp    26aecc0
    0x26aecbd: xor    r13d,r13d
    0x26aecc0: mov    rax,r13
    0x26aecc3: add    rsp,0x8
    0x26aecc7: pop    rbx
    0x26aecc8: pop    r12
    0x26aecca: pop    r13
    0x26aeccc: pop    r14
    0x26aecce: pop    r15
    0x26aecd0: pop    rbp
    0x26aecd1: ret
    */
    throw "TODO: reconstruct 0x26aec30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::MovementObstacles
// XP2 pending 0x2ce59c0
GameCore::Unit::MovementObstacles::MovementObstacles() {
    /* XP2 assembly
    0x2ce59c0: jmp    1e39f70 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::Vector()@plt>
    */
    throw "TODO: reconstruct 0x2ce59c0";
}
// XP2 pending 0x2ce5a00
GameCore::Unit::MovementObstacles::~MovementObstacles() {
    /* XP2 assembly
    0x2ce5a00: jmp    1fa7770 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2ce5a00";
}
#endif // XP2 scaffold
