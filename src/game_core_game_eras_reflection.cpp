
#if 0 // XP2 scaffold
// GameCore::GameEras::Reflection::PlayerChoices1
// XP2 pending 0x274c4a0
GameCore::GameEras::Reflection::PlayerChoices1::PlayerChoices1() {
    /* XP2 assembly
    0x274c4a0: push   r15
    0x274c4a2: push   r14
    0x274c4a4: push   rbx
    0x274c4a5: mov    rbx,rdi
    0x274c4a8: call   1ed3c10 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::vector()@plt>
    0x274c4ad: lea    r14,[rbx+0x20]
    0x274c4b1: mov    rdi,r14
    0x274c4b4: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x274c4b9: lea    rdi,[rbx+0x40]
    0x274c4bd: call   1ed3c10 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::vector()@plt>
    0x274c4c2: pop    rbx
    0x274c4c3: pop    r14
    0x274c4c5: pop    r15
    0x274c4c7: ret
    0x274c4c8: mov    r15,rax
    0x274c4cb: mov    rdi,r14
    0x274c4ce: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x274c4d3: jmp    274c4d8
    0x274c4d5: mov    r15,rax
    0x274c4d8: mov    rdi,rbx
    0x274c4db: call   1e87fd0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::~vector()@plt>
    0x274c4e0: mov    rdi,r15
    0x274c4e3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x274c4a0";
}
// XP2 pending 0x274c510
GameCore::GameEras::Reflection::PlayerChoices1 & GameCore::GameEras::Reflection::PlayerChoices1::operator=(const GameCore::GameEras::Reflection::PlayerChoices1 &) {
    /* XP2 assembly
    0x274c510: push   r14
    0x274c512: push   rbx
    0x274c513: push   rax
    0x274c514: mov    r14,rsi
    0x274c517: mov    rbx,rdi
    0x274c51a: call   1ef39d0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::operator=(eastl::vector<GameCore::CommemorationTypes, eastl::allocator> const&)@plt>
    0x274c51f: lea    rdi,[rbx+0x20]
    0x274c523: lea    rsi,[r14+0x20]
    0x274c527: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x274c52c: lea    rdi,[rbx+0x40]
    0x274c530: lea    rsi,[r14+0x40]
    0x274c534: call   1ef39d0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::operator=(eastl::vector<GameCore::CommemorationTypes, eastl::allocator> const&)@plt>
    0x274c539: mov    eax,DWORD PTR [r14+0x60]
    0x274c53d: mov    DWORD PTR [rbx+0x60],eax
    0x274c540: mov    rax,rbx
    0x274c543: add    rsp,0x8
    0x274c547: pop    rbx
    0x274c548: pop    r14
    0x274c54a: ret
    */
    throw "TODO: reconstruct 0x274c510";
}
// XP2 pending 0x274c550
GameCore::GameEras::Reflection::PlayerChoices1::~PlayerChoices1() {
    /* XP2 assembly
    0x274c550: push   rbx
    0x274c551: mov    rbx,rdi
    0x274c554: lea    rdi,[rbx+0x40]
    0x274c558: call   1e87fd0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::~vector()@plt>
    0x274c55d: lea    rdi,[rbx+0x20]
    0x274c561: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x274c566: mov    rdi,rbx
    0x274c569: pop    rbx
    0x274c56a: jmp    1e87fd0 <eastl::vector<GameCore::CommemorationTypes, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x274c550";
}
// XP2 pending 0x274c7a0
bool GameCore::GameEras::Reflection::PlayerChoices1::operator==(const GameCore::GameEras::Reflection::PlayerChoices1 & rhs) const {
    /* XP2 assembly
    0x274c7a0: push   r14
    0x274c7a2: push   rbx
    0x274c7a3: push   rax
    0x274c7a4: mov    r14,rsi
    0x274c7a7: mov    rbx,rdi
    0x274c7aa: call   1ec98e0 <bool eastl::operator==<GameCore::CommemorationTypes, eastl::allocator>(eastl::vector<GameCore::CommemorationTypes, eastl::allocator> const&, eastl::vector<GameCore::CommemorationTypes, eastl::allocator> const&)@plt>
    0x274c7af: test   al,al
    0x274c7b1: je     274c7e1
    0x274c7b3: lea    rdi,[rbx+0x20]
    0x274c7b7: lea    rsi,[r14+0x20]
    0x274c7bb: call   1f872d0 <bool eastl::operator==<int, eastl::allocator>(eastl::vector<int, eastl::allocator> const&, eastl::vector<int, eastl::allocator> const&)@plt>
    0x274c7c0: test   al,al
    0x274c7c2: je     274c7e1
    0x274c7c4: lea    rdi,[rbx+0x40]
    0x274c7c8: lea    rsi,[r14+0x40]
    0x274c7cc: call   1ec98e0 <bool eastl::operator==<GameCore::CommemorationTypes, eastl::allocator>(eastl::vector<GameCore::CommemorationTypes, eastl::allocator> const&, eastl::vector<GameCore::CommemorationTypes, eastl::allocator> const&)@plt>
    0x274c7d1: test   al,al
    0x274c7d3: je     274c7e1
    0x274c7d5: mov    eax,DWORD PTR [rbx+0x60]
    0x274c7d8: cmp    eax,DWORD PTR [r14+0x60]
    0x274c7dc: sete   al
    0x274c7df: jmp    274c7e3
    0x274c7e1: xor    eax,eax
    0x274c7e3: add    rsp,0x8
    0x274c7e7: pop    rbx
    0x274c7e8: pop    r14
    0x274c7ea: ret
    */
    throw "TODO: reconstruct 0x274c7a0";
}
// XP2 pending 0x274c610
bool GameCore::GameEras::Reflection::PlayerChoices1::operator!=(const GameCore::GameEras::Reflection::PlayerChoices1 & rhs) const {
    /* XP2 assembly
    0x274c610: push   rax
    0x274c611: call   1ee15c0 <GameCore::GameEras::Reflection::PlayerChoices1::operator==(GameCore::GameEras::Reflection::PlayerChoices1 const&) const@plt>
    0x274c616: xor    al,0x1
    0x274c618: pop    rcx
    0x274c619: ret
    */
    throw "TODO: reconstruct 0x274c610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameEras::Reflection::PlayerScores1
// XP2 pending 0x274c3f0
GameCore::GameEras::Reflection::PlayerScores1::PlayerScores1() {
    /* XP2 assembly
    0x274c3f0: jmp    1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    */
    throw "TODO: reconstruct 0x274c3f0";
}
// XP2 pending 0x274c420
GameCore::GameEras::Reflection::PlayerScores1 & GameCore::GameEras::Reflection::PlayerScores1::operator=(const GameCore::GameEras::Reflection::PlayerScores1 &) {
    /* XP2 assembly
    0x274c420: push   r14
    0x274c422: push   rbx
    0x274c423: push   rax
    0x274c424: mov    r14,rsi
    0x274c427: mov    rbx,rdi
    0x274c42a: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x274c42f: movups xmm0,XMMWORD PTR [r14+0x20]
    0x274c434: movups xmm1,XMMWORD PTR [r14+0x30]
    0x274c439: movups xmm2,XMMWORD PTR [r14+0x40]
    0x274c43e: movups xmm3,XMMWORD PTR [r14+0x50]
    0x274c443: movups XMMWORD PTR [rbx+0x20],xmm0
    0x274c447: movups XMMWORD PTR [rbx+0x30],xmm1
    0x274c44b: movups XMMWORD PTR [rbx+0x40],xmm2
    0x274c44f: movups XMMWORD PTR [rbx+0x50],xmm3
    0x274c453: movups xmm0,XMMWORD PTR [r14+0x60]
    0x274c458: movups XMMWORD PTR [rbx+0x60],xmm0
    0x274c45c: mov    eax,DWORD PTR [r14+0x70]
    0x274c460: mov    DWORD PTR [rbx+0x70],eax
    0x274c463: mov    rax,rbx
    0x274c466: add    rsp,0x8
    0x274c46a: pop    rbx
    0x274c46b: pop    r14
    0x274c46d: ret
    */
    throw "TODO: reconstruct 0x274c420";
}
// XP2 pending 0x274c470
GameCore::GameEras::Reflection::PlayerScores1::~PlayerScores1() {
    /* XP2 assembly
    0x274c470: jmp    1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x274c470";
}
// XP2 pending 0x274c630
bool GameCore::GameEras::Reflection::PlayerScores1::operator==(const GameCore::GameEras::Reflection::PlayerScores1 & rhs) const {
    /* XP2 assembly
    0x274c630: push   rbp
    0x274c631: push   r15
    0x274c633: push   r14
    0x274c635: push   rbx
    0x274c636: push   rax
    0x274c637: mov    r14,rsi
    0x274c63a: mov    r15,rdi
    0x274c63d: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x274c642: mov    ebp,eax
    0x274c644: mov    rdi,r14
    0x274c647: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x274c64c: cmp    ebp,eax
    0x274c64e: jne    274c792
    0x274c654: mov    rdi,r15
    0x274c657: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x274c65c: test   eax,eax
    0x274c65e: je     274c69d
    0x274c660: xor    ebp,ebp
    0x274c662: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x274c670: mov    rdi,r15
    0x274c673: mov    esi,ebp
    0x274c675: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x274c67a: mov    ebx,DWORD PTR [rax]
    0x274c67c: mov    rdi,r14
    0x274c67f: mov    esi,ebp
    0x274c681: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x274c686: cmp    ebx,DWORD PTR [rax]
    0x274c688: jne    274c792
    0x274c68e: add    ebp,0x1
    0x274c691: mov    rdi,r15
    0x274c694: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x274c699: cmp    ebp,eax
    0x274c69b: jb     274c670
    0x274c69d: mov    eax,DWORD PTR [r15+0x20]
    0x274c6a1: cmp    eax,DWORD PTR [r14+0x20]
    0x274c6a5: jne    274c792
    0x274c6ab: mov    eax,DWORD PTR [r15+0x24]
    0x274c6af: cmp    eax,DWORD PTR [r14+0x24]
    0x274c6b3: jne    274c792
    0x274c6b9: mov    eax,DWORD PTR [r15+0x30]
    0x274c6bd: cmp    eax,DWORD PTR [r14+0x30]
    0x274c6c1: jne    274c792
    0x274c6c7: mov    eax,DWORD PTR [r15+0x34]
    0x274c6cb: cmp    eax,DWORD PTR [r14+0x34]
    0x274c6cf: jne    274c792
    0x274c6d5: mov    eax,DWORD PTR [r15+0x38]
    0x274c6d9: cmp    eax,DWORD PTR [r14+0x38]
    0x274c6dd: jne    274c792
    0x274c6e3: mov    eax,DWORD PTR [r15+0x3c]
    0x274c6e7: cmp    eax,DWORD PTR [r14+0x3c]
    0x274c6eb: jne    274c792
    0x274c6f1: mov    eax,DWORD PTR [r15+0x40]
    0x274c6f5: cmp    eax,DWORD PTR [r14+0x40]
    0x274c6f9: jne    274c792
    0x274c6ff: mov    eax,DWORD PTR [r15+0x44]
    0x274c703: cmp    eax,DWORD PTR [r14+0x44]
    0x274c707: jne    274c792
    0x274c70d: mov    eax,DWORD PTR [r15+0x48]
    0x274c711: cmp    eax,DWORD PTR [r14+0x48]
    0x274c715: jne    274c792
    0x274c717: mov    eax,DWORD PTR [r15+0x4c]
    0x274c71b: cmp    eax,DWORD PTR [r14+0x4c]
    0x274c71f: jne    274c792
    0x274c721: mov    eax,DWORD PTR [r15+0x50]
    0x274c725: cmp    eax,DWORD PTR [r14+0x50]
    0x274c729: jne    274c792
    0x274c72b: mov    eax,DWORD PTR [r15+0x54]
    0x274c72f: cmp    eax,DWORD PTR [r14+0x54]
    0x274c733: jne    274c792
    0x274c735: mov    eax,DWORD PTR [r15+0x58]
    0x274c739: cmp    eax,DWORD PTR [r14+0x58]
    0x274c73d: jne    274c792
    0x274c73f: mov    eax,DWORD PTR [r15+0x5c]
    0x274c743: cmp    eax,DWORD PTR [r14+0x5c]
    0x274c747: jne    274c792
    0x274c749: mov    eax,DWORD PTR [r15+0x60]
    0x274c74d: cmp    eax,DWORD PTR [r14+0x60]
    0x274c751: jne    274c792
    0x274c753: mov    eax,DWORD PTR [r15+0x64]
    0x274c757: cmp    eax,DWORD PTR [r14+0x64]
    0x274c75b: jne    274c792
    0x274c75d: mov    eax,DWORD PTR [r15+0x68]
    0x274c761: cmp    eax,DWORD PTR [r14+0x68]
    0x274c765: jne    274c792
    0x274c767: mov    eax,DWORD PTR [r15+0x6c]
    0x274c76b: cmp    eax,DWORD PTR [r14+0x6c]
    0x274c76f: jne    274c792
    0x274c771: mov    eax,DWORD PTR [r15+0x28]
    0x274c775: cmp    eax,DWORD PTR [r14+0x28]
    0x274c779: jne    274c792
    0x274c77b: mov    eax,DWORD PTR [r15+0x2c]
    0x274c77f: cmp    eax,DWORD PTR [r14+0x2c]
    0x274c783: jne    274c792
    0x274c785: mov    eax,DWORD PTR [r15+0x70]
    0x274c789: cmp    eax,DWORD PTR [r14+0x70]
    0x274c78d: sete   al
    0x274c790: jmp    274c794
    0x274c792: xor    eax,eax
    0x274c794: add    rsp,0x8
    0x274c798: pop    rbx
    0x274c799: pop    r14
    0x274c79b: pop    r15
    0x274c79d: pop    rbp
    0x274c79e: ret
    */
    throw "TODO: reconstruct 0x274c630";
}
// XP2 pending 0x274c600
bool GameCore::GameEras::Reflection::PlayerScores1::operator!=(const GameCore::GameEras::Reflection::PlayerScores1 & rhs) const {
    /* XP2 assembly
    0x274c600: push   rax
    0x274c601: call   1f90fd0 <GameCore::GameEras::Reflection::PlayerScores1::operator==(GameCore::GameEras::Reflection::PlayerScores1 const&) const@plt>
    0x274c606: xor    al,0x1
    0x274c608: pop    rcx
    0x274c609: ret
    */
    throw "TODO: reconstruct 0x274c600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameEras::Reflection::PlayerThresholds1
// XP2 pending 0x274c590
GameCore::GameEras::Reflection::PlayerThresholds1::PlayerThresholds1() {
    /* XP2 assembly
    0x274c590: add    rdi,0x18
    0x274c594: jmp    1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    */
    throw "TODO: reconstruct 0x274c590";
}
// XP2 pending 0x274c5c0
GameCore::GameEras::Reflection::PlayerThresholds1 & GameCore::GameEras::Reflection::PlayerThresholds1::operator=(const GameCore::GameEras::Reflection::PlayerThresholds1 &) {
    /* XP2 assembly
    0x274c5c0: push   rbx
    0x274c5c1: mov    rbx,rdi
    0x274c5c4: mov    eax,DWORD PTR [rsi+0x10]
    0x274c5c7: mov    DWORD PTR [rbx+0x10],eax
    0x274c5ca: movups xmm0,XMMWORD PTR [rsi]
    0x274c5cd: movups XMMWORD PTR [rbx],xmm0
    0x274c5d0: lea    rdi,[rbx+0x18]
    0x274c5d4: add    rsi,0x18
    0x274c5d8: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x274c5dd: mov    rax,rbx
    0x274c5e0: pop    rbx
    0x274c5e1: ret
    */
    throw "TODO: reconstruct 0x274c5c0";
}
// XP2 pending 0x274c5f0
GameCore::GameEras::Reflection::PlayerThresholds1::~PlayerThresholds1() {
    /* XP2 assembly
    0x274c5f0: add    rdi,0x18
    0x274c5f4: jmp    1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x274c5f0";
}
// XP2 pending 0x274c940
bool GameCore::GameEras::Reflection::PlayerThresholds1::operator==(const GameCore::GameEras::Reflection::PlayerThresholds1 & rhs) const {
    /* XP2 assembly
    0x274c940: push   rbp
    0x274c941: push   r15
    0x274c943: push   r14
    0x274c945: push   r13
    0x274c947: push   r12
    0x274c949: push   rbx
    0x274c94a: push   rax
    0x274c94b: mov    r14,rsi
    0x274c94e: mov    r15,rdi
    0x274c951: lea    r13,[r15+0x18]
    0x274c955: mov    rdi,r13
    0x274c958: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x274c95d: mov    ebp,eax
    0x274c95f: lea    r12,[r14+0x18]
    0x274c963: mov    rdi,r12
    0x274c966: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x274c96b: cmp    ebp,eax
    0x274c96d: jne    274c9dc
    0x274c96f: mov    rdi,r13
    0x274c972: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x274c977: test   eax,eax
    0x274c979: je     274c9a9
    0x274c97b: xor    ebp,ebp
    0x274c97d: nop    DWORD PTR [rax]
    0x274c980: mov    rdi,r13
    0x274c983: mov    esi,ebp
    0x274c985: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x274c98a: mov    ebx,DWORD PTR [rax]
    0x274c98c: mov    rdi,r12
    0x274c98f: mov    esi,ebp
    0x274c991: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x274c996: cmp    ebx,DWORD PTR [rax]
    0x274c998: jne    274c9dc
    0x274c99a: add    ebp,0x1
    0x274c99d: mov    rdi,r13
    0x274c9a0: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x274c9a5: cmp    ebp,eax
    0x274c9a7: jb     274c980
    0x274c9a9: mov    eax,DWORD PTR [r15]
    0x274c9ac: cmp    eax,DWORD PTR [r14]
    0x274c9af: jne    274c9dc
    0x274c9b1: mov    eax,DWORD PTR [r15+0x4]
    0x274c9b5: cmp    eax,DWORD PTR [r14+0x4]
    0x274c9b9: jne    274c9dc
    0x274c9bb: mov    eax,DWORD PTR [r15+0x8]
    0x274c9bf: cmp    eax,DWORD PTR [r14+0x8]
    0x274c9c3: jne    274c9dc
    0x274c9c5: mov    eax,DWORD PTR [r15+0xc]
    0x274c9c9: cmp    eax,DWORD PTR [r14+0xc]
    0x274c9cd: jne    274c9dc
    0x274c9cf: mov    eax,DWORD PTR [r15+0x10]
    0x274c9d3: cmp    eax,DWORD PTR [r14+0x10]
    0x274c9d7: sete   al
    0x274c9da: jmp    274c9de
    0x274c9dc: xor    eax,eax
    0x274c9de: add    rsp,0x8
    0x274c9e2: pop    rbx
    0x274c9e3: pop    r12
    0x274c9e5: pop    r13
    0x274c9e7: pop    r14
    0x274c9e9: pop    r15
    0x274c9eb: pop    rbp
    0x274c9ec: ret
    */
    throw "TODO: reconstruct 0x274c940";
}
// XP2 pending 0x274c620
bool GameCore::GameEras::Reflection::PlayerThresholds1::operator!=(const GameCore::GameEras::Reflection::PlayerThresholds1 & rhs) const {
    /* XP2 assembly
    0x274c620: push   rax
    0x274c621: call   1f32b30 <GameCore::GameEras::Reflection::PlayerThresholds1::operator==(GameCore::GameEras::Reflection::PlayerThresholds1 const&) const@plt>
    0x274c626: xor    al,0x1
    0x274c628: pop    rcx
    0x274c629: ret
    */
    throw "TODO: reconstruct 0x274c620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameEras::Reflection::Variants1
// XP2 pending 0x274c9f0
GameCore::GameEras::Reflection::Variants1::Variants1() {
    /* XP2 assembly
    0x274c9f0: push   rbp
    0x274c9f1: push   r15
    0x274c9f3: push   r14
    0x274c9f5: push   r13
    0x274c9f7: push   r12
    0x274c9f9: push   rbx
    0x274c9fa: push   rax
    0x274c9fb: mov    rbx,rdi
    0x274c9fe: lea    r14,[rbx+0x120]
    0x274ca05: mov    rdi,r14
    0x274ca08: call   1e83d60 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::StaticArray()@plt>
    0x274ca0d: lea    r15,[rbx+0x1f20]
    0x274ca14: mov    rdi,r15
    0x274ca17: call   1e83d60 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::StaticArray()@plt>
    0x274ca1c: lea    r13,[rbx+0x3d20]
    0x274ca23: mov    rdi,r13
    0x274ca26: call   1e83d60 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::StaticArray()@plt>
    0x274ca2b: lea    rbp,[rbx+0x5b20]
    0x274ca32: mov    rdi,rbp
    0x274ca35: call   1e1caa0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::StaticArray()@plt>
    0x274ca3a: lea    r12,[rbx+0x7520]
    0x274ca41: mov    rdi,r12
    0x274ca44: call   1e56340 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::StaticArray()@plt>
    0x274ca49: add    rbx,0x8320
    0x274ca50: mov    rdi,rbx
    0x274ca53: call   1e56340 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::StaticArray()@plt>
    0x274ca58: add    rsp,0x8
    0x274ca5c: pop    rbx
    0x274ca5d: pop    r12
    0x274ca5f: pop    r13
    0x274ca61: pop    r14
    0x274ca63: pop    r15
    0x274ca65: pop    rbp
    0x274ca66: ret
    0x274ca67: mov    rbx,rax
    0x274ca6a: mov    rdi,r12
    0x274ca6d: call   1e1b7d0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::~StaticArray()@plt>
    0x274ca72: jmp    274ca77
    0x274ca74: mov    rbx,rax
    0x274ca77: mov    rdi,rbp
    0x274ca7a: call   1e136a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::~StaticArray()@plt>
    0x274ca7f: jmp    274ca84
    0x274ca81: mov    rbx,rax
    0x274ca84: mov    rdi,r13
    0x274ca87: call   1ea7280 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::~StaticArray()@plt>
    0x274ca8c: jmp    274ca91
    0x274ca8e: mov    rbx,rax
    0x274ca91: mov    rdi,r15
    0x274ca94: call   1ea7280 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::~StaticArray()@plt>
    0x274ca99: jmp    274ca9e
    0x274ca9b: mov    rbx,rax
    0x274ca9e: mov    rdi,r14
    0x274caa1: call   1ea7280 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::~StaticArray()@plt>
    0x274caa6: mov    rdi,rbx
    0x274caa9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x274c9f0";
}
// XP2 pending 0x274cc90
GameCore::GameEras::Reflection::Variants1::~Variants1() {
    /* XP2 assembly
    0x274cc90: push   rbx
    0x274cc91: mov    rbx,rdi
    0x274cc94: lea    rdi,[rbx+0x8320]
    0x274cc9b: call   1e1b7d0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::~StaticArray()@plt>
    0x274cca0: lea    rdi,[rbx+0x7520]
    0x274cca7: call   1e1b7d0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::~StaticArray()@plt>
    0x274ccac: lea    rdi,[rbx+0x5b20]
    0x274ccb3: call   1e136a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::~StaticArray()@plt>
    0x274ccb8: lea    rdi,[rbx+0x3d20]
    0x274ccbf: call   1ea7280 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::~StaticArray()@plt>
    0x274ccc4: lea    rdi,[rbx+0x1f20]
    0x274cccb: call   1ea7280 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::~StaticArray()@plt>
    0x274ccd0: add    rbx,0x120
    0x274ccd7: mov    rdi,rbx
    0x274ccda: pop    rbx
    0x274ccdb: jmp    1ea7280 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::~StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x274cc90";
}
// XP2 pending 0x274cce0
GameCore::GameEras::Reflection::Variants1 & GameCore::GameEras::Reflection::Variants1::operator=(const GameCore::GameEras::Reflection::Variants1 &) {
    /* XP2 assembly
    0x274cce0: push   r14
    0x274cce2: push   rbx
    0x274cce3: push   rax
    0x274cce4: mov    rbx,rsi
    0x274cce7: mov    r14,rdi
    0x274ccea: mov    edx,0x120
    0x274ccef: call   1e25e30 <memcpy@plt>
    0x274ccf4: lea    rdi,[r14+0x120]
    0x274ccfb: lea    rsi,[rbx+0x120]
    0x274cd02: call   1ecbde0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator=(Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul> const&)@plt>
    0x274cd07: lea    rdi,[r14+0x1f20]
    0x274cd0e: lea    rsi,[rbx+0x1f20]
    0x274cd15: call   1ecbde0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator=(Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul> const&)@plt>
    0x274cd1a: lea    rdi,[r14+0x3d20]
    0x274cd21: lea    rsi,[rbx+0x3d20]
    0x274cd28: call   1ecbde0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator=(Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul> const&)@plt>
    0x274cd2d: lea    rdi,[r14+0x5b20]
    0x274cd34: lea    rsi,[rbx+0x5b20]
    0x274cd3b: call   1e5c990 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::operator=(Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul> const&)@plt>
    0x274cd40: lea    rdi,[r14+0x7520]
    0x274cd47: lea    rsi,[rbx+0x7520]
    0x274cd4e: call   1e475c0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::operator=(Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul> const&)@plt>
    0x274cd53: lea    rdi,[r14+0x8320]
    0x274cd5a: add    rbx,0x8320
    0x274cd61: mov    rsi,rbx
    0x274cd64: call   1e475c0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::operator=(Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul> const&)@plt>
    0x274cd69: mov    rax,r14
    0x274cd6c: add    rsp,0x8
    0x274cd70: pop    rbx
    0x274cd71: pop    r14
    0x274cd73: ret
    */
    throw "TODO: reconstruct 0x274cce0";
}
// XP2 pending 0x274bc90
bool GameCore::GameEras::Reflection::Variants1::operator==(const GameCore::GameEras::Reflection::Variants1 & rhs) const {
    /* XP2 assembly
    0x274bc90: push   rbp
    0x274bc91: push   r15
    0x274bc93: push   r14
    0x274bc95: push   r13
    0x274bc97: push   r12
    0x274bc99: push   rbx
    0x274bc9a: sub    rsp,0x88
    0x274bca1: mov    r14,rsi
    0x274bca4: mov    rbx,rdi
    0x274bca7: mov    eax,DWORD PTR [rbx]
    0x274bca9: cmp    eax,DWORD PTR [r14]
    0x274bcac: jne    274c1f8
    0x274bcb2: mov    eax,DWORD PTR [rbx+0x4]
    0x274bcb5: cmp    eax,DWORD PTR [r14+0x4]
    0x274bcb9: jne    274c1f8
    0x274bcbf: mov    eax,DWORD PTR [rbx+0x8]
    0x274bcc2: cmp    eax,DWORD PTR [r14+0x8]
    0x274bcc6: jne    274c1f8
    0x274bccc: mov    eax,DWORD PTR [rbx+0xc]
    0x274bccf: cmp    eax,DWORD PTR [r14+0xc]
    0x274bcd3: jne    274c1f8
    0x274bcd9: mov    eax,DWORD PTR [rbx+0x10]
    0x274bcdc: cmp    eax,DWORD PTR [r14+0x10]
    0x274bce0: jne    274c1f8
    0x274bce6: mov    eax,DWORD PTR [rbx+0x14]
    0x274bce9: cmp    eax,DWORD PTR [r14+0x14]
    0x274bced: jne    274c1f8
    0x274bcf3: mov    eax,DWORD PTR [rbx+0x18]
    0x274bcf6: cmp    eax,DWORD PTR [r14+0x18]
    0x274bcfa: jne    274c1f8
    0x274bd00: mov    eax,DWORD PTR [rbx+0x1c]
    0x274bd03: cmp    eax,DWORD PTR [r14+0x1c]
    0x274bd07: jne    274c1f8
    0x274bd0d: lea    r12,[rbx+0x20]
    0x274bd11: mov    rdi,r12
    0x274bd14: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bd19: mov    ebp,eax
    0x274bd1b: lea    r15,[r14+0x20]
    0x274bd1f: mov    rdi,r15
    0x274bd22: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bd27: cmp    ebp,eax
    0x274bd29: jne    274c1f8
    0x274bd2f: lea    rbp,[rbx+0x60]
    0x274bd33: mov    rdi,rbp
    0x274bd36: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bd3b: mov    r13d,eax
    0x274bd3e: lea    rdi,[r14+0x60]
    0x274bd42: mov    QWORD PTR [rsp+0x80],rdi
    0x274bd4a: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bd4f: cmp    r13d,eax
    0x274bd52: jne    274c1f8
    0x274bd58: mov    QWORD PTR [rsp+0x40],rbp
    0x274bd5d: lea    rbp,[rbx+0xa0]
    0x274bd64: mov    rdi,rbp
    0x274bd67: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bd6c: mov    r13d,eax
    0x274bd6f: lea    rdi,[r14+0xa0]
    0x274bd76: mov    QWORD PTR [rsp+0x78],rdi
    0x274bd7b: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bd80: cmp    r13d,eax
    0x274bd83: jne    274c1f8
    0x274bd89: mov    QWORD PTR [rsp+0x38],rbp
    0x274bd8e: lea    rbp,[rbx+0xe0]
    0x274bd95: mov    rdi,rbp
    0x274bd98: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bd9d: mov    r13d,eax
    0x274bda0: lea    rdi,[r14+0xe0]
    0x274bda7: mov    QWORD PTR [rsp+0x70],rdi
    0x274bdac: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bdb1: cmp    r13d,eax
    0x274bdb4: jne    274c1f8
    0x274bdba: mov    QWORD PTR [rsp+0x30],rbp
    0x274bdbf: lea    rbp,[rbx+0x120]
    0x274bdc6: mov    rdi,rbp
    0x274bdc9: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274bdce: mov    r13d,eax
    0x274bdd1: lea    rdi,[r14+0x120]
    0x274bdd8: mov    QWORD PTR [rsp+0x68],rdi
    0x274bddd: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274bde2: cmp    r13d,eax
    0x274bde5: jne    274c1f8
    0x274bdeb: mov    QWORD PTR [rsp+0x28],rbp
    0x274bdf0: lea    rdi,[rbx+0x1f20]
    0x274bdf7: mov    QWORD PTR [rsp+0x20],rdi
    0x274bdfc: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274be01: mov    ebp,eax
    0x274be03: lea    rdi,[r14+0x1f20]
    0x274be0a: mov    QWORD PTR [rsp+0x60],rdi
    0x274be0f: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274be14: cmp    ebp,eax
    0x274be16: jne    274c1f8
    0x274be1c: lea    rdi,[rbx+0x3d20]
    0x274be23: mov    QWORD PTR [rsp+0x18],rdi
    0x274be28: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274be2d: mov    ebp,eax
    0x274be2f: lea    rdi,[r14+0x3d20]
    0x274be36: mov    QWORD PTR [rsp+0x58],rdi
    0x274be3b: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274be40: cmp    ebp,eax
    0x274be42: jne    274c1f8
    0x274be48: lea    rdi,[rbx+0x5b20]
    0x274be4f: mov    QWORD PTR [rsp+0x10],rdi
    0x274be54: call   1e47130 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::size() const@plt>
    0x274be59: mov    ebp,eax
    0x274be5b: lea    rdi,[r14+0x5b20]
    0x274be62: mov    QWORD PTR [rsp+0x50],rdi
    0x274be67: call   1e47130 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::size() const@plt>
    0x274be6c: cmp    ebp,eax
    0x274be6e: jne    274c1f8
    0x274be74: lea    rdi,[rbx+0x7520]
    0x274be7b: mov    QWORD PTR [rsp+0x8],rdi
    0x274be80: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274be85: mov    ebp,eax
    0x274be87: lea    rdi,[r14+0x7520]
    0x274be8e: mov    QWORD PTR [rsp+0x48],rdi
    0x274be93: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274be98: cmp    ebp,eax
    0x274be9a: jne    274c1f8
    0x274bea0: add    rbx,0x8320
    0x274bea7: mov    rdi,rbx
    0x274beaa: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274beaf: mov    ebp,eax
    0x274beb1: add    r14,0x8320
    0x274beb8: mov    rdi,r14
    0x274bebb: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274bec0: cmp    ebp,eax
    0x274bec2: jne    274c1f8
    0x274bec8: mov    rdi,r12
    0x274becb: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bed0: test   eax,eax
    0x274bed2: je     274bf1d
    0x274bed4: xor    r13d,r13d
    0x274bed7: mov    rdi,r12
    0x274beda: mov    rbp,r13
    0x274bedd: mov    rsi,rbp
    0x274bee0: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x274bee5: movzx  eax,BYTE PTR [rax]
    0x274bee8: mov    BYTE PTR [rsp+0x7],al
    0x274beec: mov    rdi,r15
    0x274beef: mov    rsi,rbp
    0x274bef2: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x274bef7: movzx  ecx,BYTE PTR [rsp+0x7]
    0x274befc: cmp    cl,BYTE PTR [rax]
    0x274befe: jne    274c1f8
    0x274bf04: mov    rbp,r13
    0x274bf07: add    rbp,0x1
    0x274bf0b: mov    rdi,r12
    0x274bf0e: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bf13: mov    eax,eax
    0x274bf15: mov    r13,rbp
    0x274bf18: cmp    rbp,rax
    0x274bf1b: jb     274bed7
    0x274bf1d: mov    rdi,QWORD PTR [rsp+0x40]
    0x274bf22: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bf27: test   eax,eax
    0x274bf29: je     274bf6c
    0x274bf2b: xor    r15d,r15d
    0x274bf2e: mov    rdi,QWORD PTR [rsp+0x40]
    0x274bf33: mov    rsi,r15
    0x274bf36: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x274bf3b: movzx  ebp,BYTE PTR [rax]
    0x274bf3e: mov    rdi,QWORD PTR [rsp+0x80]
    0x274bf46: mov    rsi,r15
    0x274bf49: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x274bf4e: cmp    bpl,BYTE PTR [rax]
    0x274bf51: jne    274c1f8
    0x274bf57: add    r15,0x1
    0x274bf5b: mov    rdi,QWORD PTR [rsp+0x40]
    0x274bf60: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bf65: mov    eax,eax
    0x274bf67: cmp    r15,rax
    0x274bf6a: jb     274bf2e
    0x274bf6c: mov    rdi,QWORD PTR [rsp+0x38]
    0x274bf71: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bf76: test   eax,eax
    0x274bf78: je     274bfb8
    0x274bf7a: xor    ebp,ebp
    0x274bf7c: mov    rdi,QWORD PTR [rsp+0x38]
    0x274bf81: mov    rsi,rbp
    0x274bf84: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x274bf89: movzx  r15d,BYTE PTR [rax]
    0x274bf8d: mov    rdi,QWORD PTR [rsp+0x78]
    0x274bf92: mov    rsi,rbp
    0x274bf95: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x274bf9a: cmp    r15b,BYTE PTR [rax]
    0x274bf9d: jne    274c1f8
    0x274bfa3: add    rbp,0x1
    0x274bfa7: mov    rdi,QWORD PTR [rsp+0x38]
    0x274bfac: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bfb1: mov    eax,eax
    0x274bfb3: cmp    rbp,rax
    0x274bfb6: jb     274bf7c
    0x274bfb8: mov    rdi,QWORD PTR [rsp+0x30]
    0x274bfbd: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bfc2: test   eax,eax
    0x274bfc4: je     274c004
    0x274bfc6: xor    ebp,ebp
    0x274bfc8: mov    rdi,QWORD PTR [rsp+0x30]
    0x274bfcd: mov    rsi,rbp
    0x274bfd0: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x274bfd5: movzx  r15d,BYTE PTR [rax]
    0x274bfd9: mov    rdi,QWORD PTR [rsp+0x70]
    0x274bfde: mov    rsi,rbp
    0x274bfe1: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x274bfe6: cmp    r15b,BYTE PTR [rax]
    0x274bfe9: jne    274c1f8
    0x274bfef: add    rbp,0x1
    0x274bff3: mov    rdi,QWORD PTR [rsp+0x30]
    0x274bff8: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bffd: mov    eax,eax
    0x274bfff: cmp    rbp,rax
    0x274c002: jb     274bfc8
    0x274c004: mov    rdi,QWORD PTR [rsp+0x28]
    0x274c009: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274c00e: test   eax,eax
    0x274c010: je     274c059
    0x274c012: xor    ebp,ebp
    0x274c014: mov    rdi,QWORD PTR [rsp+0x28]
    0x274c019: mov    rsi,rbp
    0x274c01c: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274c021: mov    r15,rax
    0x274c024: mov    rdi,QWORD PTR [rsp+0x68]
    0x274c029: mov    rsi,rbp
    0x274c02c: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274c031: mov    rdi,r15
    0x274c034: mov    rsi,rax
    0x274c037: call   1f98b40 <GameCore::GameEras::Reflection::PlayerScores1::operator!=(GameCore::GameEras::Reflection::PlayerScores1 const&) const@plt>
    0x274c03c: test   al,al
    0x274c03e: jne    274c1f8
    0x274c044: add    rbp,0x1
    0x274c048: mov    rdi,QWORD PTR [rsp+0x28]
    0x274c04d: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274c052: mov    eax,eax
    0x274c054: cmp    rbp,rax
    0x274c057: jb     274c014
    0x274c059: mov    rdi,QWORD PTR [rsp+0x20]
    0x274c05e: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274c063: test   eax,eax
    0x274c065: je     274c0ae
    0x274c067: xor    ebp,ebp
    0x274c069: mov    rdi,QWORD PTR [rsp+0x20]
    0x274c06e: mov    rsi,rbp
    0x274c071: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274c076: mov    r15,rax
    0x274c079: mov    rdi,QWORD PTR [rsp+0x60]
    0x274c07e: mov    rsi,rbp
    0x274c081: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274c086: mov    rdi,r15
    0x274c089: mov    rsi,rax
    0x274c08c: call   1f98b40 <GameCore::GameEras::Reflection::PlayerScores1::operator!=(GameCore::GameEras::Reflection::PlayerScores1 const&) const@plt>
    0x274c091: test   al,al
    0x274c093: jne    274c1f8
    0x274c099: add    rbp,0x1
    0x274c09d: mov    rdi,QWORD PTR [rsp+0x20]
    0x274c0a2: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274c0a7: mov    eax,eax
    0x274c0a9: cmp    rbp,rax
    0x274c0ac: jb     274c069
    0x274c0ae: mov    rdi,QWORD PTR [rsp+0x18]
    0x274c0b3: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274c0b8: test   eax,eax
    0x274c0ba: je     274c103
    0x274c0bc: xor    ebp,ebp
    0x274c0be: mov    rdi,QWORD PTR [rsp+0x18]
    0x274c0c3: mov    rsi,rbp
    0x274c0c6: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274c0cb: mov    r15,rax
    0x274c0ce: mov    rdi,QWORD PTR [rsp+0x58]
    0x274c0d3: mov    rsi,rbp
    0x274c0d6: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274c0db: mov    rdi,r15
    0x274c0de: mov    rsi,rax
    0x274c0e1: call   1f98b40 <GameCore::GameEras::Reflection::PlayerScores1::operator!=(GameCore::GameEras::Reflection::PlayerScores1 const&) const@plt>
    0x274c0e6: test   al,al
    0x274c0e8: jne    274c1f8
    0x274c0ee: add    rbp,0x1
    0x274c0f2: mov    rdi,QWORD PTR [rsp+0x18]
    0x274c0f7: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274c0fc: mov    eax,eax
    0x274c0fe: cmp    rbp,rax
    0x274c101: jb     274c0be
    0x274c103: mov    rdi,QWORD PTR [rsp+0x10]
    0x274c108: call   1e47130 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::size() const@plt>
    0x274c10d: test   eax,eax
    0x274c10f: je     274c158
    0x274c111: xor    ebp,ebp
    0x274c113: mov    rdi,QWORD PTR [rsp+0x10]
    0x274c118: mov    rsi,rbp
    0x274c11b: call   1f8b940 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::operator[](unsigned long) const@plt>
    0x274c120: mov    r15,rax
    0x274c123: mov    rdi,QWORD PTR [rsp+0x50]
    0x274c128: mov    rsi,rbp
    0x274c12b: call   1f8b940 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::operator[](unsigned long) const@plt>
    0x274c130: mov    rdi,r15
    0x274c133: mov    rsi,rax
    0x274c136: call   1ed7b20 <GameCore::GameEras::Reflection::PlayerChoices1::operator!=(GameCore::GameEras::Reflection::PlayerChoices1 const&) const@plt>
    0x274c13b: test   al,al
    0x274c13d: jne    274c1f8
    0x274c143: add    rbp,0x1
    0x274c147: mov    rdi,QWORD PTR [rsp+0x10]
    0x274c14c: call   1e47130 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::size() const@plt>
    0x274c151: mov    eax,eax
    0x274c153: cmp    rbp,rax
    0x274c156: jb     274c113
    0x274c158: mov    rdi,QWORD PTR [rsp+0x8]
    0x274c15d: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274c162: test   eax,eax
    0x274c164: je     274c1a9
    0x274c166: xor    ebp,ebp
    0x274c168: mov    rdi,QWORD PTR [rsp+0x8]
    0x274c16d: mov    rsi,rbp
    0x274c170: call   1ed9520 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::operator[](unsigned long) const@plt>
    0x274c175: mov    r15,rax
    0x274c178: mov    rdi,QWORD PTR [rsp+0x48]
    0x274c17d: mov    rsi,rbp
    0x274c180: call   1ed9520 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::operator[](unsigned long) const@plt>
    0x274c185: mov    rdi,r15
    0x274c188: mov    rsi,rax
    0x274c18b: call   1f663c0 <GameCore::GameEras::Reflection::PlayerThresholds1::operator!=(GameCore::GameEras::Reflection::PlayerThresholds1 const&) const@plt>
    0x274c190: test   al,al
    0x274c192: jne    274c1f8
    0x274c194: add    rbp,0x1
    0x274c198: mov    rdi,QWORD PTR [rsp+0x8]
    0x274c19d: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274c1a2: mov    eax,eax
    0x274c1a4: cmp    rbp,rax
    0x274c1a7: jb     274c168
    0x274c1a9: mov    rdi,rbx
    0x274c1ac: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274c1b1: mov    bpl,0x1
    0x274c1b4: test   eax,eax
    0x274c1b6: je     274c1fa
    0x274c1b8: xor    r15d,r15d
    0x274c1bb: mov    rdi,rbx
    0x274c1be: mov    rsi,r15
    0x274c1c1: call   1ed9520 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::operator[](unsigned long) const@plt>
    0x274c1c6: mov    r12,rax
    0x274c1c9: mov    rdi,r14
    0x274c1cc: mov    rsi,r15
    0x274c1cf: call   1ed9520 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::operator[](unsigned long) const@plt>
    0x274c1d4: mov    rdi,r12
    0x274c1d7: mov    rsi,rax
    0x274c1da: call   1f663c0 <GameCore::GameEras::Reflection::PlayerThresholds1::operator!=(GameCore::GameEras::Reflection::PlayerThresholds1 const&) const@plt>
    0x274c1df: test   al,al
    0x274c1e1: jne    274c1f8
    0x274c1e3: add    r15,0x1
    0x274c1e7: mov    rdi,rbx
    0x274c1ea: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274c1ef: mov    eax,eax
    0x274c1f1: cmp    r15,rax
    0x274c1f4: jb     274c1bb
    0x274c1f6: jmp    274c1fa
    0x274c1f8: xor    ebp,ebp
    0x274c1fa: mov    eax,ebp
    0x274c1fc: add    rsp,0x88
    0x274c203: pop    rbx
    0x274c204: pop    r12
    0x274c206: pop    r13
    0x274c208: pop    r14
    0x274c20a: pop    r15
    0x274c20c: pop    rbp
    0x274c20d: ret
    */
    throw "TODO: reconstruct 0x274bc90";
}
#endif // XP2 scaffold
