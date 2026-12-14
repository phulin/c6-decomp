
#if 0 // XP2 scaffold
// GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >
// XP2 pending 0x2a527a0
GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >::NodeVector() {
    /* XP2 assembly
    0x2a527a0: push   rbx
    0x2a527a1: mov    rbx,rdi
    0x2a527a4: call   1f10600 <Types::LinearAlloc::Default<1u, 0u>::Default()@plt>
    0x2a527a9: mov    rdi,rbx
    0x2a527ac: pop    rbx
    0x2a527ad: jmp    1e77660 <Types::LinearAlloc::InlinedLinearBlock<GameCore::Pathfinder::PackedCoord, 6u>::InlinedLinearBlock()@plt>
    */
    throw "TODO: reconstruct 0x2a527a0";
}
// XP2 pending 0x2a54610
GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >::~NodeVector() {
    /* XP2 assembly
    0x2a54610: push   r14
    0x2a54612: push   rbx
    0x2a54613: sub    rsp,0x18
    0x2a54617: mov    rbx,rdi
    0x2a5461a: call   1efa950 <Types::LinearAlloc::InlinedLinearBlock<GameCore::Pathfinder::PackedCoord, 6u>::data()@plt>
    0x2a5461f: mov    r14,rax
    0x2a54622: mov    rdi,rbx
    0x2a54625: call   1e64db0 <GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6u, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2a5462a: mov    rdi,rbx
    0x2a5462d: mov    rsi,r14
    0x2a54630: mov    edx,eax
    0x2a54632: call   1f6a220 <GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6u, Types::LinearAlloc::Default<1u, 0u> >::Destroy(GameCore::Pathfinder::PackedCoord*, unsigned int)@plt>
    0x2a54637: mov    rdi,rbx
    0x2a5463a: call   1ecfa90 <Types::LinearAlloc::InlinedLinearBlock<GameCore::Pathfinder::PackedCoord, 6u>::get_external_allocation_block()@plt>
    0x2a5463f: mov    QWORD PTR [rsp+0x8],rax
    0x2a54644: mov    QWORD PTR [rsp+0x10],rdx
    0x2a54649: lea    rsi,[rsp+0x8]
    0x2a5464e: mov    rdi,rbx
    0x2a54651: call   1e22380 <void Types::LinearAlloc::DefaultStatic<Platform::StaticHeapAllocator<1, 0> >::FreeLinearBlock<Types::LinearAlloc::LinearBlock<GameCore::Pathfinder::PackedCoord> >(Types::LinearAlloc::LinearBlock<GameCore::Pathfinder::PackedCoord> const&)@plt>
    0x2a54656: mov    rdi,rbx
    0x2a54659: call   1f41480 <Types::LinearAlloc::InlinedLinearBlock<GameCore::Pathfinder::PackedCoord, 6u>::release()@plt>
    0x2a5465e: add    rsp,0x18
    0x2a54662: pop    rbx
    0x2a54663: pop    r14
    0x2a54665: ret
    0x2a54666: mov    rdi,rax
    0x2a54669: call   1fcd1f0 <__clang_call_terminate>
    0x2a5466e: mov    rdi,rax
    0x2a54671: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2a54610";
}
// XP2 pending 0x2a52ac0
unsigned int GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >::push_back(GameCore::Pathfinder::PackedCoord && kVal) {
    /* XP2 assembly
    0x2a52ac0: push   rbp
    0x2a52ac1: push   r14
    0x2a52ac3: push   rbx
    0x2a52ac4: mov    r14,rsi
    0x2a52ac7: mov    rbx,rdi
    0x2a52aca: call   1e64db0 <GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6u, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2a52acf: mov    ebp,eax
    0x2a52ad1: mov    rdi,rbx
    0x2a52ad4: call   1e3cb00 <Types::LinearAlloc::InlinedLinearBlock<GameCore::Pathfinder::PackedCoord, 6u>::capacity() const@plt>
    0x2a52ad9: cmp    ebp,eax
    0x2a52adb: jne    2a52af2
    0x2a52add: mov    rdi,rbx
    0x2a52ae0: call   1e3cb00 <Types::LinearAlloc::InlinedLinearBlock<GameCore::Pathfinder::PackedCoord, 6u>::capacity() const@plt>
    0x2a52ae5: lea    esi,[rax+0x1]
    0x2a52ae8: xor    edx,edx
    0x2a52aea: mov    rdi,rbx
    0x2a52aed: call   1efab10 <GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6u, Types::LinearAlloc::Default<1u, 0u> >::RequestLinearBlock(unsigned int, bool)@plt>
    0x2a52af2: mov    rdi,rbx
    0x2a52af5: call   1efa950 <Types::LinearAlloc::InlinedLinearBlock<GameCore::Pathfinder::PackedCoord, 6u>::data()@plt>
    0x2a52afa: mov    rbp,rax
    0x2a52afd: mov    rdi,rbx
    0x2a52b00: call   1e64db0 <GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6u, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2a52b05: mov    eax,eax
    0x2a52b07: movzx  ecx,WORD PTR [r14]
    0x2a52b0b: mov    WORD PTR [rbp+rax*2+0x0],cx
    0x2a52b10: mov    rdi,rbx
    0x2a52b13: call   1e64db0 <GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6u, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2a52b18: lea    esi,[rax+0x1]
    0x2a52b1b: mov    rdi,rbx
    0x2a52b1e: call   1fa91b0 <Types::LinearAlloc::InlinedLinearBlock<GameCore::Pathfinder::PackedCoord, 6u>::set_size(unsigned int)@plt>
    0x2a52b23: mov    rdi,rbx
    0x2a52b26: pop    rbx
    0x2a52b27: pop    r14
    0x2a52b29: pop    rbp
    0x2a52b2a: jmp    1e64db0 <GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6u, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x2a52ac0";
}
// XP2 pending 0x2a52930
void GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >::clear() {
    /* XP2 assembly
    0x2a52930: push   r14
    0x2a52932: push   rbx
    0x2a52933: push   rax
    0x2a52934: mov    rbx,rdi
    0x2a52937: call   1efa950 <Types::LinearAlloc::InlinedLinearBlock<GameCore::Pathfinder::PackedCoord, 6u>::data()@plt>
    0x2a5293c: mov    r14,rax
    0x2a5293f: mov    rdi,rbx
    0x2a52942: call   1e64db0 <GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6u, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2a52947: mov    rdi,rbx
    0x2a5294a: mov    rsi,r14
    0x2a5294d: mov    edx,eax
    0x2a5294f: call   1f6a220 <GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6u, Types::LinearAlloc::Default<1u, 0u> >::Destroy(GameCore::Pathfinder::PackedCoord*, unsigned int)@plt>
    0x2a52954: xor    esi,esi
    0x2a52956: mov    rdi,rbx
    0x2a52959: add    rsp,0x8
    0x2a5295d: pop    rbx
    0x2a5295e: pop    r14
    0x2a52960: jmp    1fa91b0 <Types::LinearAlloc::InlinedLinearBlock<GameCore::Pathfinder::PackedCoord, 6u>::set_size(unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2a52930";
}
// XP2 pending 0x2a52590
GameCore::Pathfinder::PackedCoord & GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >::operator[](size_t i) {
    /* XP2 assembly
    0x2a52590: push   rbx
    0x2a52591: mov    rbx,rsi
    0x2a52594: call   1efa950 <Types::LinearAlloc::InlinedLinearBlock<GameCore::Pathfinder::PackedCoord, 6u>::data()@plt>
    0x2a52599: lea    rax,[rax+rbx*2]
    0x2a5259d: pop    rbx
    0x2a5259e: ret
    */
    throw "TODO: reconstruct 0x2a52590";
}
// XP2 pending 0x2a52580
unsigned int GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >::size() const {
    /* XP2 assembly
    0x2a52580: jmp    1ed3330 <Types::LinearAlloc::InlinedLinearBlock<GameCore::Pathfinder::PackedCoord, 6u>::size() const@plt>
    */
    throw "TODO: reconstruct 0x2a52580";
}
// XP2 pending 0x2a52b50
void GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >::RequestLinearBlock(unsigned int nRequested, bool bExactAmount) {
    /* XP2 assembly
    0x2a52b50: push   rbp
    0x2a52b51: push   r15
    0x2a52b53: push   r14
    0x2a52b55: push   r12
    0x2a52b57: push   rbx
    0x2a52b58: sub    rsp,0x20
    0x2a52b5c: mov    r14d,edx
    0x2a52b5f: mov    r15d,esi
    0x2a52b62: mov    r12,rdi
    0x2a52b65: mov    esi,r15d
    0x2a52b68: call   1f08c90 <Types::LinearAlloc::InlinedLinearBlock<GameCore::Pathfinder::PackedCoord, 6u>::needs_external_allocation(unsigned long) const@plt>
    0x2a52b6d: mov    ebx,eax
    0x2a52b6f: mov    rdi,r12
    0x2a52b72: call   1e3ae80 <Types::LinearAlloc::InlinedLinearBlock<GameCore::Pathfinder::PackedCoord, 6u>::has_external_allocation() const@plt>
    0x2a52b77: test   bl,bl
    0x2a52b79: je     2a52c53
    0x2a52b7f: test   al,al
    0x2a52b81: je     2a52d23
    0x2a52b87: mov    rdi,r12
    0x2a52b8a: call   1ecfa90 <Types::LinearAlloc::InlinedLinearBlock<GameCore::Pathfinder::PackedCoord, 6u>::get_external_allocation_block()@plt>
    0x2a52b8f: mov    QWORD PTR [rsp+0x10],rax
    0x2a52b94: mov    QWORD PTR [rsp+0x18],rdx
    0x2a52b99: movzx  ecx,r14b
    0x2a52b9d: lea    rbx,[rsp+0x10]
    0x2a52ba2: mov    rdi,r12
    0x2a52ba5: mov    rsi,rbx
    0x2a52ba8: mov    edx,r15d
    0x2a52bab: call   1eb3300 <Types::LinearAlloc::LinearBlock<GameCore::Pathfinder::PackedCoord> Types::LinearAlloc::DefaultStatic<Platform::StaticHeapAllocator<1, 0> >::AllocLinearBlock<Types::LinearAlloc::LinearBlock<GameCore::Pathfinder::PackedCoord> >(Types::LinearAlloc::LinearBlock<GameCore::Pathfinder::PackedCoord> const&, unsigned int, bool)@plt>
    0x2a52bb0: mov    QWORD PTR [rsp],rax
    0x2a52bb4: mov    QWORD PTR [rsp+0x8],rdx
    0x2a52bb9: mov    rdi,rbx
    0x2a52bbc: call   1f849d0 <Types::ptr64<GameCore::Pathfinder::PackedCoord>::operator GameCore::Pathfinder::PackedCoord*() const@plt>
    0x2a52bc1: mov    rbx,rax
    0x2a52bc4: mov    rdi,rsp
    0x2a52bc7: call   1f849d0 <Types::ptr64<GameCore::Pathfinder::PackedCoord>::operator GameCore::Pathfinder::PackedCoord*() const@plt>
    0x2a52bcc: cmp    rbx,rax
    0x2a52bcf: je     2a52ddf
    0x2a52bd5: mov    rdi,r12
    0x2a52bd8: call   1e64db0 <GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6u, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2a52bdd: test   eax,eax
    0x2a52bdf: je     2a52c1e
    0x2a52be1: xor    ebp,ebp
    0x2a52be3: mov    r14,rsp
    0x2a52be6: lea    r15,[rsp+0x10]
    0x2a52beb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2a52bf0: mov    rdi,r14
    0x2a52bf3: call   1f849d0 <Types::ptr64<GameCore::Pathfinder::PackedCoord>::operator GameCore::Pathfinder::PackedCoord*() const@plt>
    0x2a52bf8: mov    rbx,rax
    0x2a52bfb: mov    rdi,r15
    0x2a52bfe: call   1f849d0 <Types::ptr64<GameCore::Pathfinder::PackedCoord>::operator GameCore::Pathfinder::PackedCoord*() const@plt>
    0x2a52c03: movzx  eax,WORD PTR [rax+rbp*2]
    0x2a52c07: mov    WORD PTR [rbx+rbp*2],ax
    0x2a52c0b: add    rbp,0x1
    0x2a52c0f: mov    rdi,r12
    0x2a52c12: call   1e64db0 <GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6u, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2a52c17: mov    eax,eax
    0x2a52c19: cmp    rbp,rax
    0x2a52c1c: jb     2a52bf0
    0x2a52c1e: lea    r14,[rsp+0x10]
    0x2a52c23: mov    rdi,r14
    0x2a52c26: call   1f849d0 <Types::ptr64<GameCore::Pathfinder::PackedCoord>::operator GameCore::Pathfinder::PackedCoord*() const@plt>
    0x2a52c2b: mov    rbx,rax
    0x2a52c2e: mov    rdi,r12
    0x2a52c31: call   1e64db0 <GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6u, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2a52c36: mov    rdi,r12
    0x2a52c39: mov    rsi,rbx
    0x2a52c3c: mov    edx,eax
    0x2a52c3e: call   1f6a220 <GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6u, Types::LinearAlloc::Default<1u, 0u> >::Destroy(GameCore::Pathfinder::PackedCoord*, unsigned int)@plt>
    0x2a52c43: mov    rdi,r12
    0x2a52c46: mov    rsi,r14
    0x2a52c49: call   1e22380 <void Types::LinearAlloc::DefaultStatic<Platform::StaticHeapAllocator<1, 0> >::FreeLinearBlock<Types::LinearAlloc::LinearBlock<GameCore::Pathfinder::PackedCoord> >(Types::LinearAlloc::LinearBlock<GameCore::Pathfinder::PackedCoord> const&)@plt>
    0x2a52c4e: jmp    2a52dce
    0x2a52c53: test   al,al
    0x2a52c55: je     2a52ddf
    0x2a52c5b: mov    rdi,r12
    0x2a52c5e: call   1ecfa90 <Types::LinearAlloc::InlinedLinearBlock<GameCore::Pathfinder::PackedCoord, 6u>::get_external_allocation_block()@plt>
    0x2a52c63: mov    QWORD PTR [rsp+0x10],rax
    0x2a52c68: mov    QWORD PTR [rsp+0x18],rdx
    0x2a52c6d: mov    rdi,r12
    0x2a52c70: call   1f41480 <Types::LinearAlloc::InlinedLinearBlock<GameCore::Pathfinder::PackedCoord, 6u>::release()@plt>
    0x2a52c75: mov    rdi,r12
    0x2a52c78: call   1f76f50 <Types::LinearAlloc::InlinedLinearBlock<GameCore::Pathfinder::PackedCoord, 6u>::get_internal_allocation_block()@plt>
    0x2a52c7d: mov    QWORD PTR [rsp],rax
    0x2a52c81: mov    QWORD PTR [rsp+0x8],rdx
    0x2a52c86: lea    rdi,[rsp+0x10]
    0x2a52c8b: call   1f849d0 <Types::ptr64<GameCore::Pathfinder::PackedCoord>::operator GameCore::Pathfinder::PackedCoord*() const@plt>
    0x2a52c90: mov    rbx,rax
    0x2a52c93: mov    rdi,rsp
    0x2a52c96: call   1f849d0 <Types::ptr64<GameCore::Pathfinder::PackedCoord>::operator GameCore::Pathfinder::PackedCoord*() const@plt>
    0x2a52c9b: cmp    rbx,rax
    0x2a52c9e: je     2a52ddf
    0x2a52ca4: mov    rdi,r12
    0x2a52ca7: call   1e64db0 <GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6u, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2a52cac: test   eax,eax
    0x2a52cae: je     2a52cee
    0x2a52cb0: xor    ebp,ebp
    0x2a52cb2: mov    r14,rsp
    0x2a52cb5: lea    r15,[rsp+0x10]
    0x2a52cba: nop    WORD PTR [rax+rax*1+0x0]
    0x2a52cc0: mov    rdi,r14
    0x2a52cc3: call   1f849d0 <Types::ptr64<GameCore::Pathfinder::PackedCoord>::operator GameCore::Pathfinder::PackedCoord*() const@plt>
    0x2a52cc8: mov    rbx,rax
    0x2a52ccb: mov    rdi,r15
    0x2a52cce: call   1f849d0 <Types::ptr64<GameCore::Pathfinder::PackedCoord>::operator GameCore::Pathfinder::PackedCoord*() const@plt>
    0x2a52cd3: movzx  eax,WORD PTR [rax+rbp*2]
    0x2a52cd7: mov    WORD PTR [rbx+rbp*2],ax
    0x2a52cdb: add    rbp,0x1
    0x2a52cdf: mov    rdi,r12
    0x2a52ce2: call   1e64db0 <GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6u, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2a52ce7: mov    eax,eax
    0x2a52ce9: cmp    rbp,rax
    0x2a52cec: jb     2a52cc0
    0x2a52cee: lea    r14,[rsp+0x10]
    0x2a52cf3: mov    rdi,r14
    0x2a52cf6: call   1f849d0 <Types::ptr64<GameCore::Pathfinder::PackedCoord>::operator GameCore::Pathfinder::PackedCoord*() const@plt>
    0x2a52cfb: mov    rbx,rax
    0x2a52cfe: mov    rdi,r12
    0x2a52d01: call   1e64db0 <GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6u, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2a52d06: mov    rdi,r12
    0x2a52d09: mov    rsi,rbx
    0x2a52d0c: mov    edx,eax
    0x2a52d0e: call   1f6a220 <GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6u, Types::LinearAlloc::Default<1u, 0u> >::Destroy(GameCore::Pathfinder::PackedCoord*, unsigned int)@plt>
    0x2a52d13: mov    rdi,r12
    0x2a52d16: mov    rsi,r14
    0x2a52d19: call   1e22380 <void Types::LinearAlloc::DefaultStatic<Platform::StaticHeapAllocator<1, 0> >::FreeLinearBlock<Types::LinearAlloc::LinearBlock<GameCore::Pathfinder::PackedCoord> >(Types::LinearAlloc::LinearBlock<GameCore::Pathfinder::PackedCoord> const&)@plt>
    0x2a52d1e: jmp    2a52ddf
    0x2a52d23: lea    rbx,[rsp+0x10]
    0x2a52d28: mov    rdi,rbx
    0x2a52d2b: call   1f40a80 <Types::LinearAlloc::LinearBlock<GameCore::Pathfinder::PackedCoord>::LinearBlock()@plt>
    0x2a52d30: movzx  ecx,r14b
    0x2a52d34: mov    rdi,r12
    0x2a52d37: mov    rsi,rbx
    0x2a52d3a: mov    edx,r15d
    0x2a52d3d: call   1eb3300 <Types::LinearAlloc::LinearBlock<GameCore::Pathfinder::PackedCoord> Types::LinearAlloc::DefaultStatic<Platform::StaticHeapAllocator<1, 0> >::AllocLinearBlock<Types::LinearAlloc::LinearBlock<GameCore::Pathfinder::PackedCoord> >(Types::LinearAlloc::LinearBlock<GameCore::Pathfinder::PackedCoord> const&, unsigned int, bool)@plt>
    0x2a52d42: mov    QWORD PTR [rsp],rax
    0x2a52d46: mov    QWORD PTR [rsp+0x8],rdx
    0x2a52d4b: mov    rdi,rbx
    0x2a52d4e: call   1f849d0 <Types::ptr64<GameCore::Pathfinder::PackedCoord>::operator GameCore::Pathfinder::PackedCoord*() const@plt>
    0x2a52d53: mov    rbx,rax
    0x2a52d56: mov    rdi,rsp
    0x2a52d59: call   1f849d0 <Types::ptr64<GameCore::Pathfinder::PackedCoord>::operator GameCore::Pathfinder::PackedCoord*() const@plt>
    0x2a52d5e: cmp    rbx,rax
    0x2a52d61: je     2a52ddf
    0x2a52d63: mov    rdi,r12
    0x2a52d66: call   1e64db0 <GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6u, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2a52d6b: test   eax,eax
    0x2a52d6d: je     2a52dae
    0x2a52d6f: xor    ebp,ebp
    0x2a52d71: mov    r14,rsp
    0x2a52d74: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2a52d80: mov    rdi,r14
    0x2a52d83: call   1f849d0 <Types::ptr64<GameCore::Pathfinder::PackedCoord>::operator GameCore::Pathfinder::PackedCoord*() const@plt>
    0x2a52d88: mov    rbx,rax
    0x2a52d8b: mov    rdi,r12
    0x2a52d8e: call   1efa950 <Types::LinearAlloc::InlinedLinearBlock<GameCore::Pathfinder::PackedCoord, 6u>::data()@plt>
    0x2a52d93: movzx  eax,WORD PTR [rax+rbp*2]
    0x2a52d97: mov    WORD PTR [rbx+rbp*2],ax
    0x2a52d9b: add    rbp,0x1
    0x2a52d9f: mov    rdi,r12
    0x2a52da2: call   1e64db0 <GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6u, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2a52da7: mov    eax,eax
    0x2a52da9: cmp    rbp,rax
    0x2a52dac: jb     2a52d80
    0x2a52dae: mov    rdi,r12
    0x2a52db1: call   1efa950 <Types::LinearAlloc::InlinedLinearBlock<GameCore::Pathfinder::PackedCoord, 6u>::data()@plt>
    0x2a52db6: mov    rbx,rax
    0x2a52db9: mov    rdi,r12
    0x2a52dbc: call   1e64db0 <GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6u, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2a52dc1: mov    rdi,r12
    0x2a52dc4: mov    rsi,rbx
    0x2a52dc7: mov    edx,eax
    0x2a52dc9: call   1f6a220 <GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6u, Types::LinearAlloc::Default<1u, 0u> >::Destroy(GameCore::Pathfinder::PackedCoord*, unsigned int)@plt>
    0x2a52dce: mov    rsi,QWORD PTR [rsp]
    0x2a52dd2: mov    rdx,QWORD PTR [rsp+0x8]
    0x2a52dd7: mov    rdi,r12
    0x2a52dda: call   1eb25b0 <Types::LinearAlloc::InlinedLinearBlock<GameCore::Pathfinder::PackedCoord, 6u>::set_external_allocation(Types::LinearAlloc::LinearBlock<GameCore::Pathfinder::PackedCoord>)@plt>
    0x2a52ddf: add    rsp,0x20
    0x2a52de3: pop    rbx
    0x2a52de4: pop    r12
    0x2a52de6: pop    r14
    0x2a52de8: pop    r15
    0x2a52dea: pop    rbp
    0x2a52deb: ret
    */
    throw "TODO: reconstruct 0x2a52b50";
}
// XP2 pending 0x2a52810
void GameCore::Pathfinder::NodeVector<GameCore::Pathfinder::PackedCoord, 6, Types::LinearAlloc::Default<1, 0> >::Destroy(GameCore::Pathfinder::PackedCoord * pElements, unsigned int nElements) {
    /* XP2 assembly
    0x2a52810: ret
    */
    throw "TODO: reconstruct 0x2a52810";
}
#endif // XP2 scaffold
