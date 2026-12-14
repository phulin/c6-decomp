
#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>
// XP2 pending 0x2247160
GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::DefinitionCollection() {
    /* XP2 assembly
    0x2247160: xorps  xmm0,xmm0
    0x2247163: movups XMMWORD PTR [rdi],xmm0
    0x2247166: mov    QWORD PTR [rdi+0x10],0x0
    0x224716e: ret
    */
    throw "TODO: reconstruct 0x2247160";
}
// XP2 pending 0x2248550
GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248550: push   rbx
    0x2248551: mov    rbx,rdi
    0x2248554: call   1f95ca0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::clear()@plt>
    0x2248559: mov    rdi,rbx
    0x224855c: pop    rbx
    0x224855d: jmp    1e4fe30 <std::__1::__vector_base<GameCore::Definition::ProjectPrereq*, std::__1::allocator<GameCore::Definition::ProjectPrereq*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248550";
}
// XP2 pending 0x22a3930
void GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::clear() {
    /* XP2 assembly
    0x22a3930: push   r15
    0x22a3932: push   r14
    0x22a3934: push   rbx
    0x22a3935: mov    r14,rdi
    0x22a3938: mov    rbx,QWORD PTR [r14]
    0x22a393b: mov    r15,QWORD PTR [r14+0x8]
    0x22a393f: cmp    rbx,r15
    0x22a3942: je     22a3967
    0x22a3944: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3950: mov    rdi,QWORD PTR [rbx]
    0x22a3953: test   rdi,rdi
    0x22a3956: je     22a395e
    0x22a3958: mov    rax,QWORD PTR [rdi]
    0x22a395b: call   QWORD PTR [rax+0x8]
    0x22a395e: add    rbx,0x8
    0x22a3962: cmp    r15,rbx
    0x22a3965: jne    22a3950
    0x22a3967: mov    rax,QWORD PTR [r14]
    0x22a396a: mov    QWORD PTR [r14+0x8],rax
    0x22a396e: pop    rbx
    0x22a396f: pop    r14
    0x22a3971: pop    r15
    0x22a3973: ret
    */
    throw "TODO: reconstruct 0x22a3930";
}
// XP2 pending 0x22f3da0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f3da0: mov    esi,esi
    0x22f3da2: jmp    1e03990 <std::__1::vector<GameCore::Definition::ProjectPrereq*, std::__1::allocator<GameCore::Definition::ProjectPrereq*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f3da0";
}
// XP2 pending 0x22f3dd0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::push_back(GameCore::Definition::ProjectPrereq * value) {
    /* XP2 assembly
    0x22f3dd0: push   rax
    0x22f3dd1: mov    QWORD PTR [rsp],rsi
    0x22f3dd5: mov    rax,QWORD PTR [rdi+0x8]
    0x22f3dd9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f3ddd: jae    22f3ded
    0x22f3ddf: mov    rcx,QWORD PTR [rsp]
    0x22f3de3: mov    QWORD PTR [rax],rcx
    0x22f3de6: add    QWORD PTR [rdi+0x8],0x8
    0x22f3deb: pop    rax
    0x22f3dec: ret
    0x22f3ded: mov    rsi,rsp
    0x22f3df0: call   1eb55e0 <void std::__1::vector<GameCore::Definition::ProjectPrereq*, std::__1::allocator<GameCore::Definition::ProjectPrereq*> >::__emplace_back_slow_path<GameCore::Definition::ProjectPrereq*>(GameCore::Definition::ProjectPrereq*&&)@plt>
    0x22f3df5: pop    rax
    0x22f3df6: ret
    */
    throw "TODO: reconstruct 0x22f3dd0";
}
// XP2 pending 0x229b7e0
GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::begin() {
    /* XP2 assembly
    0x229b7e0: mov    rax,QWORD PTR [rdi]
    0x229b7e3: ret
    */
    throw "TODO: reconstruct 0x229b7e0";
}
// XP2 pending 0x229b7f0
GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::end() {
    /* XP2 assembly
    0x229b7f0: mov    rax,QWORD PTR [rdi+0x8]
    0x229b7f4: ret
    */
    throw "TODO: reconstruct 0x229b7f0";
}
// XP2 pending 0x229ac10
const GameCore::Definition::ProjectPrereq * GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229ac10: push   rbp
    0x229ac11: push   r15
    0x229ac13: push   r14
    0x229ac15: push   rbx
    0x229ac16: push   rax
    0x229ac17: mov    r14d,esi
    0x229ac1a: mov    rbp,QWORD PTR [rdi]
    0x229ac1d: mov    r15,QWORD PTR [rdi+0x8]
    0x229ac21: cmp    rbp,r15
    0x229ac24: je     229ac4a
    0x229ac26: cs nop WORD PTR [rax+rax*1+0x0]
    0x229ac30: mov    rbx,QWORD PTR [rbp+0x0]
    0x229ac34: mov    rdi,rbx
    0x229ac37: call   1ed6770 <GameCore::Definition::ProjectPrereq::GetDatabaseRowId() const@plt>
    0x229ac3c: cmp    eax,r14d
    0x229ac3f: je     229ac4c
    0x229ac41: add    rbp,0x8
    0x229ac45: cmp    r15,rbp
    0x229ac48: jne    229ac30
    0x229ac4a: xor    ebx,ebx
    0x229ac4c: mov    rax,rbx
    0x229ac4f: add    rsp,0x8
    0x229ac53: pop    rbx
    0x229ac54: pop    r14
    0x229ac56: pop    r15
    0x229ac58: pop    rbp
    0x229ac59: ret
    */
    throw "TODO: reconstruct 0x229ac10";
}
// XP2 pending 0x22f3dc0
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::ProjectPrereq>::size() const {
    /* XP2 assembly
    0x22f3dc0: mov    rax,QWORD PTR [rdi+0x8]
    0x22f3dc4: sub    rax,QWORD PTR [rdi]
    0x22f3dc7: shr    rax,0x3
    0x22f3dcb: ret
    */
    throw "TODO: reconstruct 0x22f3dc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>
// XP2 pending 0x2247100
GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::DefinitionCollection() {
    /* XP2 assembly
    0x2247100: xorps  xmm0,xmm0
    0x2247103: movups XMMWORD PTR [rdi],xmm0
    0x2247106: mov    QWORD PTR [rdi+0x10],0x0
    0x224710e: ret
    */
    throw "TODO: reconstruct 0x2247100";
}
// XP2 pending 0x2248610
GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248610: push   rbx
    0x2248611: mov    rbx,rdi
    0x2248614: call   1e41430 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::clear()@plt>
    0x2248619: mov    rdi,rbx
    0x224861c: pop    rbx
    0x224861d: jmp    1fa3c60 <std::__1::__vector_base<GameCore::Definition::Project_GreatPersonPoint*, std::__1::allocator<GameCore::Definition::Project_GreatPersonPoint*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248610";
}
// XP2 pending 0x22a3690
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::clear() {
    /* XP2 assembly
    0x22a3690: push   r15
    0x22a3692: push   r14
    0x22a3694: push   rbx
    0x22a3695: mov    r14,rdi
    0x22a3698: mov    rbx,QWORD PTR [r14]
    0x22a369b: mov    r15,QWORD PTR [r14+0x8]
    0x22a369f: cmp    rbx,r15
    0x22a36a2: je     22a36c7
    0x22a36a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a36b0: mov    rdi,QWORD PTR [rbx]
    0x22a36b3: test   rdi,rdi
    0x22a36b6: je     22a36be
    0x22a36b8: mov    rax,QWORD PTR [rdi]
    0x22a36bb: call   QWORD PTR [rax+0x8]
    0x22a36be: add    rbx,0x8
    0x22a36c2: cmp    r15,rbx
    0x22a36c5: jne    22a36b0
    0x22a36c7: mov    rax,QWORD PTR [r14]
    0x22a36ca: mov    QWORD PTR [r14+0x8],rax
    0x22a36ce: pop    rbx
    0x22a36cf: pop    r14
    0x22a36d1: pop    r15
    0x22a36d3: ret
    */
    throw "TODO: reconstruct 0x22a3690";
}
// XP2 pending 0x22f1c30
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f1c30: mov    esi,esi
    0x22f1c32: jmp    1e421b0 <std::__1::vector<GameCore::Definition::Project_GreatPersonPoint*, std::__1::allocator<GameCore::Definition::Project_GreatPersonPoint*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f1c30";
}
// XP2 pending 0x22f1c60
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::push_back(GameCore::Definition::Project_GreatPersonPoint * value) {
    /* XP2 assembly
    0x22f1c60: push   rax
    0x22f1c61: mov    QWORD PTR [rsp],rsi
    0x22f1c65: mov    rax,QWORD PTR [rdi+0x8]
    0x22f1c69: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f1c6d: jae    22f1c7d
    0x22f1c6f: mov    rcx,QWORD PTR [rsp]
    0x22f1c73: mov    QWORD PTR [rax],rcx
    0x22f1c76: add    QWORD PTR [rdi+0x8],0x8
    0x22f1c7b: pop    rax
    0x22f1c7c: ret
    0x22f1c7d: mov    rsi,rsp
    0x22f1c80: call   1f846f0 <void std::__1::vector<GameCore::Definition::Project_GreatPersonPoint*, std::__1::allocator<GameCore::Definition::Project_GreatPersonPoint*> >::__emplace_back_slow_path<GameCore::Definition::Project_GreatPersonPoint*>(GameCore::Definition::Project_GreatPersonPoint*&&)@plt>
    0x22f1c85: pop    rax
    0x22f1c86: ret
    */
    throw "TODO: reconstruct 0x22f1c60";
}
// XP2 pending 0x229b8f0
GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::begin() {
    /* XP2 assembly
    0x229b8f0: mov    rax,QWORD PTR [rdi]
    0x229b8f3: ret
    */
    throw "TODO: reconstruct 0x229b8f0";
}
// XP2 pending 0x229b900
GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::end() {
    /* XP2 assembly
    0x229b900: mov    rax,QWORD PTR [rdi+0x8]
    0x229b904: ret
    */
    throw "TODO: reconstruct 0x229b900";
}
// XP2 pending 0x229af90
const GameCore::Definition::Project_GreatPersonPoint * GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229af90: push   rbp
    0x229af91: push   r15
    0x229af93: push   r14
    0x229af95: push   rbx
    0x229af96: push   rax
    0x229af97: mov    r14d,esi
    0x229af9a: mov    rbp,QWORD PTR [rdi]
    0x229af9d: mov    r15,QWORD PTR [rdi+0x8]
    0x229afa1: cmp    rbp,r15
    0x229afa4: je     229afca
    0x229afa6: cs nop WORD PTR [rax+rax*1+0x0]
    0x229afb0: mov    rbx,QWORD PTR [rbp+0x0]
    0x229afb4: mov    rdi,rbx
    0x229afb7: call   1eab4f0 <GameCore::Definition::Project_GreatPersonPoint::GetDatabaseRowId() const@plt>
    0x229afbc: cmp    eax,r14d
    0x229afbf: je     229afcc
    0x229afc1: add    rbp,0x8
    0x229afc5: cmp    r15,rbp
    0x229afc8: jne    229afb0
    0x229afca: xor    ebx,ebx
    0x229afcc: mov    rax,rbx
    0x229afcf: add    rsp,0x8
    0x229afd3: pop    rbx
    0x229afd4: pop    r14
    0x229afd6: pop    r15
    0x229afd8: pop    rbp
    0x229afd9: ret
    */
    throw "TODO: reconstruct 0x229af90";
}
// XP2 pending 0x22f1c50
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_GreatPersonPoint>::size() const {
    /* XP2 assembly
    0x22f1c50: mov    rax,QWORD PTR [rdi+0x8]
    0x22f1c54: sub    rax,QWORD PTR [rdi]
    0x22f1c57: shr    rax,0x3
    0x22f1c5b: ret
    */
    throw "TODO: reconstruct 0x22f1c50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>
// XP2 pending 0x2247120
GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::DefinitionCollection() {
    /* XP2 assembly
    0x2247120: xorps  xmm0,xmm0
    0x2247123: movups XMMWORD PTR [rdi],xmm0
    0x2247126: mov    QWORD PTR [rdi+0x10],0x0
    0x224712e: ret
    */
    throw "TODO: reconstruct 0x2247120";
}
// XP2 pending 0x22485d0
GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::~DefinitionCollection() {
    /* XP2 assembly
    0x22485d0: push   rbx
    0x22485d1: mov    rbx,rdi
    0x22485d4: call   1f2a7a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::clear()@plt>
    0x22485d9: mov    rdi,rbx
    0x22485dc: pop    rbx
    0x22485dd: jmp    1ed9f40 <std::__1::__vector_base<GameCore::Definition::Project_ResourceCost*, std::__1::allocator<GameCore::Definition::Project_ResourceCost*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22485d0";
}
// XP2 pending 0x22a3770
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::clear() {
    /* XP2 assembly
    0x22a3770: push   r15
    0x22a3772: push   r14
    0x22a3774: push   rbx
    0x22a3775: mov    r14,rdi
    0x22a3778: mov    rbx,QWORD PTR [r14]
    0x22a377b: mov    r15,QWORD PTR [r14+0x8]
    0x22a377f: cmp    rbx,r15
    0x22a3782: je     22a37a7
    0x22a3784: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3790: mov    rdi,QWORD PTR [rbx]
    0x22a3793: test   rdi,rdi
    0x22a3796: je     22a379e
    0x22a3798: mov    rax,QWORD PTR [rdi]
    0x22a379b: call   QWORD PTR [rax+0x8]
    0x22a379e: add    rbx,0x8
    0x22a37a2: cmp    r15,rbx
    0x22a37a5: jne    22a3790
    0x22a37a7: mov    rax,QWORD PTR [r14]
    0x22a37aa: mov    QWORD PTR [r14+0x8],rax
    0x22a37ae: pop    rbx
    0x22a37af: pop    r14
    0x22a37b1: pop    r15
    0x22a37b3: ret
    */
    throw "TODO: reconstruct 0x22a3770";
}
// XP2 pending 0x22f2760
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f2760: mov    esi,esi
    0x22f2762: jmp    1e60670 <std::__1::vector<GameCore::Definition::Project_ResourceCost*, std::__1::allocator<GameCore::Definition::Project_ResourceCost*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f2760";
}
// XP2 pending 0x22f2790
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::push_back(GameCore::Definition::Project_ResourceCost * value) {
    /* XP2 assembly
    0x22f2790: push   rax
    0x22f2791: mov    QWORD PTR [rsp],rsi
    0x22f2795: mov    rax,QWORD PTR [rdi+0x8]
    0x22f2799: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f279d: jae    22f27ad
    0x22f279f: mov    rcx,QWORD PTR [rsp]
    0x22f27a3: mov    QWORD PTR [rax],rcx
    0x22f27a6: add    QWORD PTR [rdi+0x8],0x8
    0x22f27ab: pop    rax
    0x22f27ac: ret
    0x22f27ad: mov    rsi,rsp
    0x22f27b0: call   1e01b60 <void std::__1::vector<GameCore::Definition::Project_ResourceCost*, std::__1::allocator<GameCore::Definition::Project_ResourceCost*> >::__emplace_back_slow_path<GameCore::Definition::Project_ResourceCost*>(GameCore::Definition::Project_ResourceCost*&&)@plt>
    0x22f27b5: pop    rax
    0x22f27b6: ret
    */
    throw "TODO: reconstruct 0x22f2790";
}
// XP2 pending 0x229b970
GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::begin() {
    /* XP2 assembly
    0x229b970: mov    rax,QWORD PTR [rdi]
    0x229b973: ret
    */
    throw "TODO: reconstruct 0x229b970";
}
// XP2 pending 0x285f670
GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::begin() const {
    /* XP2 assembly
    0x285f670: mov    rax,QWORD PTR [rdi]
    0x285f673: ret
    */
    throw "TODO: reconstruct 0x285f670";
}
// XP2 pending 0x229b980
GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::end() {
    /* XP2 assembly
    0x229b980: mov    rax,QWORD PTR [rdi+0x8]
    0x229b984: ret
    */
    throw "TODO: reconstruct 0x229b980";
}
// XP2 pending 0x285f680
GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::end() const {
    /* XP2 assembly
    0x285f680: mov    rax,QWORD PTR [rdi+0x8]
    0x285f684: ret
    */
    throw "TODO: reconstruct 0x285f680";
}
// XP2 pending 0x22f2780
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_ResourceCost>::size() const {
    /* XP2 assembly
    0x22f2780: mov    rax,QWORD PTR [rdi+0x8]
    0x22f2784: sub    rax,QWORD PTR [rdi]
    0x22f2787: shr    rax,0x3
    0x22f278b: ret
    */
    throw "TODO: reconstruct 0x22f2780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>
// XP2 pending 0x2247150
GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::DefinitionCollection() {
    /* XP2 assembly
    0x2247150: xorps  xmm0,xmm0
    0x2247153: movups XMMWORD PTR [rdi],xmm0
    0x2247156: mov    QWORD PTR [rdi+0x10],0x0
    0x224715e: ret
    */
    throw "TODO: reconstruct 0x2247150";
}
// XP2 pending 0x2248570
GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248570: push   rbx
    0x2248571: mov    rbx,rdi
    0x2248574: call   1fa49f0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::clear()@plt>
    0x2248579: mov    rdi,rbx
    0x224857c: pop    rbx
    0x224857d: jmp    1e2f9c0 <std::__1::__vector_base<GameCore::Definition::Project_YieldConversion*, std::__1::allocator<GameCore::Definition::Project_YieldConversion*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248570";
}
// XP2 pending 0x22a38c0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::clear() {
    /* XP2 assembly
    0x22a38c0: push   r15
    0x22a38c2: push   r14
    0x22a38c4: push   rbx
    0x22a38c5: mov    r14,rdi
    0x22a38c8: mov    rbx,QWORD PTR [r14]
    0x22a38cb: mov    r15,QWORD PTR [r14+0x8]
    0x22a38cf: cmp    rbx,r15
    0x22a38d2: je     22a38f7
    0x22a38d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a38e0: mov    rdi,QWORD PTR [rbx]
    0x22a38e3: test   rdi,rdi
    0x22a38e6: je     22a38ee
    0x22a38e8: mov    rax,QWORD PTR [rdi]
    0x22a38eb: call   QWORD PTR [rax+0x8]
    0x22a38ee: add    rbx,0x8
    0x22a38f2: cmp    r15,rbx
    0x22a38f5: jne    22a38e0
    0x22a38f7: mov    rax,QWORD PTR [r14]
    0x22a38fa: mov    QWORD PTR [r14+0x8],rax
    0x22a38fe: pop    rbx
    0x22a38ff: pop    r14
    0x22a3901: pop    r15
    0x22a3903: ret
    */
    throw "TODO: reconstruct 0x22a38c0";
}
// XP2 pending 0x22f3aa0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f3aa0: mov    esi,esi
    0x22f3aa2: jmp    1f41d80 <std::__1::vector<GameCore::Definition::Project_YieldConversion*, std::__1::allocator<GameCore::Definition::Project_YieldConversion*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f3aa0";
}
// XP2 pending 0x22f3ad0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::push_back(GameCore::Definition::Project_YieldConversion * value) {
    /* XP2 assembly
    0x22f3ad0: push   rax
    0x22f3ad1: mov    QWORD PTR [rsp],rsi
    0x22f3ad5: mov    rax,QWORD PTR [rdi+0x8]
    0x22f3ad9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f3add: jae    22f3aed
    0x22f3adf: mov    rcx,QWORD PTR [rsp]
    0x22f3ae3: mov    QWORD PTR [rax],rcx
    0x22f3ae6: add    QWORD PTR [rdi+0x8],0x8
    0x22f3aeb: pop    rax
    0x22f3aec: ret
    0x22f3aed: mov    rsi,rsp
    0x22f3af0: call   1f09860 <void std::__1::vector<GameCore::Definition::Project_YieldConversion*, std::__1::allocator<GameCore::Definition::Project_YieldConversion*> >::__emplace_back_slow_path<GameCore::Definition::Project_YieldConversion*>(GameCore::Definition::Project_YieldConversion*&&)@plt>
    0x22f3af5: pop    rax
    0x22f3af6: ret
    */
    throw "TODO: reconstruct 0x22f3ad0";
}
// XP2 pending 0x229be30
GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::begin() {
    /* XP2 assembly
    0x229be30: mov    rax,QWORD PTR [rdi]
    0x229be33: ret
    */
    throw "TODO: reconstruct 0x229be30";
}
// XP2 pending 0x229be40
GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::end() {
    /* XP2 assembly
    0x229be40: mov    rax,QWORD PTR [rdi+0x8]
    0x229be44: ret
    */
    throw "TODO: reconstruct 0x229be40";
}
// XP2 pending 0x229b460
const GameCore::Definition::Project_YieldConversion * GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229b460: push   rbp
    0x229b461: push   r15
    0x229b463: push   r14
    0x229b465: push   rbx
    0x229b466: push   rax
    0x229b467: mov    r14d,esi
    0x229b46a: mov    rbp,QWORD PTR [rdi]
    0x229b46d: mov    r15,QWORD PTR [rdi+0x8]
    0x229b471: cmp    rbp,r15
    0x229b474: je     229b49a
    0x229b476: cs nop WORD PTR [rax+rax*1+0x0]
    0x229b480: mov    rbx,QWORD PTR [rbp+0x0]
    0x229b484: mov    rdi,rbx
    0x229b487: call   1e36bc0 <GameCore::Definition::Project_YieldConversion::GetDatabaseRowId() const@plt>
    0x229b48c: cmp    eax,r14d
    0x229b48f: je     229b49c
    0x229b491: add    rbp,0x8
    0x229b495: cmp    r15,rbp
    0x229b498: jne    229b480
    0x229b49a: xor    ebx,ebx
    0x229b49c: mov    rax,rbx
    0x229b49f: add    rsp,0x8
    0x229b4a3: pop    rbx
    0x229b4a4: pop    r14
    0x229b4a6: pop    r15
    0x229b4a8: pop    rbp
    0x229b4a9: ret
    */
    throw "TODO: reconstruct 0x229b460";
}
// XP2 pending 0x22f3ac0
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::Project_YieldConversion>::size() const {
    /* XP2 assembly
    0x22f3ac0: mov    rax,QWORD PTR [rdi+0x8]
    0x22f3ac4: sub    rax,QWORD PTR [rdi]
    0x22f3ac7: shr    rax,0x3
    0x22f3acb: ret
    */
    throw "TODO: reconstruct 0x22f3ac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>
// XP2 pending 0x22471d0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>::DefinitionCollection() {
    /* XP2 assembly
    0x22471d0: xorps  xmm0,xmm0
    0x22471d3: movups XMMWORD PTR [rdi],xmm0
    0x22471d6: mov    QWORD PTR [rdi+0x10],0x0
    0x22471de: ret
    */
    throw "TODO: reconstruct 0x22471d0";
}
// XP2 pending 0x2248470
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248470: push   rbx
    0x2248471: mov    rbx,rdi
    0x2248474: call   1ea1fd0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>::clear()@plt>
    0x2248479: mov    rdi,rbx
    0x224847c: pop    rbx
    0x224847d: jmp    1e18a80 <std::__1::__vector_base<GameCore::Definition::RandomAgendaCivicTag*, std::__1::allocator<GameCore::Definition::RandomAgendaCivicTag*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248470";
}
// XP2 pending 0x22a3c40
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>::clear() {
    /* XP2 assembly
    0x22a3c40: push   r15
    0x22a3c42: push   r14
    0x22a3c44: push   rbx
    0x22a3c45: mov    r14,rdi
    0x22a3c48: mov    rbx,QWORD PTR [r14]
    0x22a3c4b: mov    r15,QWORD PTR [r14+0x8]
    0x22a3c4f: cmp    rbx,r15
    0x22a3c52: je     22a3c77
    0x22a3c54: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3c60: mov    rdi,QWORD PTR [rbx]
    0x22a3c63: test   rdi,rdi
    0x22a3c66: je     22a3c6e
    0x22a3c68: mov    rax,QWORD PTR [rdi]
    0x22a3c6b: call   QWORD PTR [rax+0x8]
    0x22a3c6e: add    rbx,0x8
    0x22a3c72: cmp    r15,rbx
    0x22a3c75: jne    22a3c60
    0x22a3c77: mov    rax,QWORD PTR [r14]
    0x22a3c7a: mov    QWORD PTR [r14+0x8],rax
    0x22a3c7e: pop    rbx
    0x22a3c7f: pop    r14
    0x22a3c81: pop    r15
    0x22a3c83: ret
    */
    throw "TODO: reconstruct 0x22a3c40";
}
// XP2 pending 0x22f71a0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f71a0: mov    esi,esi
    0x22f71a2: jmp    1f153a0 <std::__1::vector<GameCore::Definition::RandomAgendaCivicTag*, std::__1::allocator<GameCore::Definition::RandomAgendaCivicTag*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f71a0";
}
// XP2 pending 0x22f71d0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>::push_back(GameCore::Definition::RandomAgendaCivicTag * value) {
    /* XP2 assembly
    0x22f71d0: push   rax
    0x22f71d1: mov    QWORD PTR [rsp],rsi
    0x22f71d5: mov    rax,QWORD PTR [rdi+0x8]
    0x22f71d9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f71dd: jae    22f71ed
    0x22f71df: mov    rcx,QWORD PTR [rsp]
    0x22f71e3: mov    QWORD PTR [rax],rcx
    0x22f71e6: add    QWORD PTR [rdi+0x8],0x8
    0x22f71eb: pop    rax
    0x22f71ec: ret
    0x22f71ed: mov    rsi,rsp
    0x22f71f0: call   1e7b4d0 <void std::__1::vector<GameCore::Definition::RandomAgendaCivicTag*, std::__1::allocator<GameCore::Definition::RandomAgendaCivicTag*> >::__emplace_back_slow_path<GameCore::Definition::RandomAgendaCivicTag*>(GameCore::Definition::RandomAgendaCivicTag*&&)@plt>
    0x22f71f5: pop    rax
    0x22f71f6: ret
    */
    throw "TODO: reconstruct 0x22f71d0";
}
// XP2 pending 0x231d900
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>::begin() {
    /* XP2 assembly
    0x231d900: mov    rax,QWORD PTR [rdi]
    0x231d903: ret
    */
    throw "TODO: reconstruct 0x231d900";
}
// XP2 pending 0x231d910
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>::end() {
    /* XP2 assembly
    0x231d910: mov    rax,QWORD PTR [rdi+0x8]
    0x231d914: ret
    */
    throw "TODO: reconstruct 0x231d910";
}
// XP2 pending 0x22f71c0
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaCivicTag>::size() const {
    /* XP2 assembly
    0x22f71c0: mov    rax,QWORD PTR [rdi+0x8]
    0x22f71c4: sub    rax,QWORD PTR [rdi]
    0x22f71c7: shr    rax,0x3
    0x22f71cb: ret
    */
    throw "TODO: reconstruct 0x22f71c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>
// XP2 pending 0x22471e0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>::DefinitionCollection() {
    /* XP2 assembly
    0x22471e0: xorps  xmm0,xmm0
    0x22471e3: movups XMMWORD PTR [rdi],xmm0
    0x22471e6: mov    QWORD PTR [rdi+0x10],0x0
    0x22471ee: ret
    */
    throw "TODO: reconstruct 0x22471e0";
}
// XP2 pending 0x2248450
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248450: push   rbx
    0x2248451: mov    rbx,rdi
    0x2248454: call   1f67080 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>::clear()@plt>
    0x2248459: mov    rdi,rbx
    0x224845c: pop    rbx
    0x224845d: jmp    1f734c0 <std::__1::__vector_base<GameCore::Definition::RandomAgendaEraTag*, std::__1::allocator<GameCore::Definition::RandomAgendaEraTag*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248450";
}
// XP2 pending 0x22a3cb0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>::clear() {
    /* XP2 assembly
    0x22a3cb0: push   r15
    0x22a3cb2: push   r14
    0x22a3cb4: push   rbx
    0x22a3cb5: mov    r14,rdi
    0x22a3cb8: mov    rbx,QWORD PTR [r14]
    0x22a3cbb: mov    r15,QWORD PTR [r14+0x8]
    0x22a3cbf: cmp    rbx,r15
    0x22a3cc2: je     22a3ce7
    0x22a3cc4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3cd0: mov    rdi,QWORD PTR [rbx]
    0x22a3cd3: test   rdi,rdi
    0x22a3cd6: je     22a3cde
    0x22a3cd8: mov    rax,QWORD PTR [rdi]
    0x22a3cdb: call   QWORD PTR [rax+0x8]
    0x22a3cde: add    rbx,0x8
    0x22a3ce2: cmp    r15,rbx
    0x22a3ce5: jne    22a3cd0
    0x22a3ce7: mov    rax,QWORD PTR [r14]
    0x22a3cea: mov    QWORD PTR [r14+0x8],rax
    0x22a3cee: pop    rbx
    0x22a3cef: pop    r14
    0x22a3cf1: pop    r15
    0x22a3cf3: ret
    */
    throw "TODO: reconstruct 0x22a3cb0";
}
// XP2 pending 0x22f74a0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f74a0: mov    esi,esi
    0x22f74a2: jmp    1fb4610 <std::__1::vector<GameCore::Definition::RandomAgendaEraTag*, std::__1::allocator<GameCore::Definition::RandomAgendaEraTag*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f74a0";
}
// XP2 pending 0x22f74d0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>::push_back(GameCore::Definition::RandomAgendaEraTag * value) {
    /* XP2 assembly
    0x22f74d0: push   rax
    0x22f74d1: mov    QWORD PTR [rsp],rsi
    0x22f74d5: mov    rax,QWORD PTR [rdi+0x8]
    0x22f74d9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f74dd: jae    22f74ed
    0x22f74df: mov    rcx,QWORD PTR [rsp]
    0x22f74e3: mov    QWORD PTR [rax],rcx
    0x22f74e6: add    QWORD PTR [rdi+0x8],0x8
    0x22f74eb: pop    rax
    0x22f74ec: ret
    0x22f74ed: mov    rsi,rsp
    0x22f74f0: call   1f56570 <void std::__1::vector<GameCore::Definition::RandomAgendaEraTag*, std::__1::allocator<GameCore::Definition::RandomAgendaEraTag*> >::__emplace_back_slow_path<GameCore::Definition::RandomAgendaEraTag*>(GameCore::Definition::RandomAgendaEraTag*&&)@plt>
    0x22f74f5: pop    rax
    0x22f74f6: ret
    */
    throw "TODO: reconstruct 0x22f74d0";
}
// XP2 pending 0x231d930
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>::begin() {
    /* XP2 assembly
    0x231d930: mov    rax,QWORD PTR [rdi]
    0x231d933: ret
    */
    throw "TODO: reconstruct 0x231d930";
}
// XP2 pending 0x231d940
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>::end() {
    /* XP2 assembly
    0x231d940: mov    rax,QWORD PTR [rdi+0x8]
    0x231d944: ret
    */
    throw "TODO: reconstruct 0x231d940";
}
// XP2 pending 0x22f74c0
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomAgendaEraTag>::size() const {
    /* XP2 assembly
    0x22f74c0: mov    rax,QWORD PTR [rdi+0x8]
    0x22f74c4: sub    rax,QWORD PTR [rdi]
    0x22f74c7: shr    rax,0x3
    0x22f74cb: ret
    */
    throw "TODO: reconstruct 0x22f74c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>
// XP2 pending 0x2247220
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::DefinitionCollection() {
    /* XP2 assembly
    0x2247220: xorps  xmm0,xmm0
    0x2247223: movups XMMWORD PTR [rdi],xmm0
    0x2247226: mov    QWORD PTR [rdi+0x10],0x0
    0x224722e: ret
    */
    throw "TODO: reconstruct 0x2247220";
}
// XP2 pending 0x22483d0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::~DefinitionCollection() {
    /* XP2 assembly
    0x22483d0: push   rbx
    0x22483d1: mov    rbx,rdi
    0x22483d4: call   1f54410 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::clear()@plt>
    0x22483d9: mov    rdi,rbx
    0x22483dc: pop    rbx
    0x22483dd: jmp    1f5ac40 <std::__1::__vector_base<GameCore::Definition::RandomEvent_Damage*, std::__1::allocator<GameCore::Definition::RandomEvent_Damage*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22483d0";
}
// XP2 pending 0x22a3e70
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::clear() {
    /* XP2 assembly
    0x22a3e70: push   r15
    0x22a3e72: push   r14
    0x22a3e74: push   rbx
    0x22a3e75: mov    r14,rdi
    0x22a3e78: mov    rbx,QWORD PTR [r14]
    0x22a3e7b: mov    r15,QWORD PTR [r14+0x8]
    0x22a3e7f: cmp    rbx,r15
    0x22a3e82: je     22a3ea7
    0x22a3e84: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3e90: mov    rdi,QWORD PTR [rbx]
    0x22a3e93: test   rdi,rdi
    0x22a3e96: je     22a3e9e
    0x22a3e98: mov    rax,QWORD PTR [rdi]
    0x22a3e9b: call   QWORD PTR [rax+0x8]
    0x22a3e9e: add    rbx,0x8
    0x22a3ea2: cmp    r15,rbx
    0x22a3ea5: jne    22a3e90
    0x22a3ea7: mov    rax,QWORD PTR [r14]
    0x22a3eaa: mov    QWORD PTR [r14+0x8],rax
    0x22a3eae: pop    rbx
    0x22a3eaf: pop    r14
    0x22a3eb1: pop    r15
    0x22a3eb3: ret
    */
    throw "TODO: reconstruct 0x22a3e70";
}
// XP2 pending 0x22f9030
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f9030: mov    esi,esi
    0x22f9032: jmp    1f71b40 <std::__1::vector<GameCore::Definition::RandomEvent_Damage*, std::__1::allocator<GameCore::Definition::RandomEvent_Damage*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f9030";
}
// XP2 pending 0x22f9060
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::push_back(GameCore::Definition::RandomEvent_Damage * value) {
    /* XP2 assembly
    0x22f9060: push   rax
    0x22f9061: mov    QWORD PTR [rsp],rsi
    0x22f9065: mov    rax,QWORD PTR [rdi+0x8]
    0x22f9069: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f906d: jae    22f907d
    0x22f906f: mov    rcx,QWORD PTR [rsp]
    0x22f9073: mov    QWORD PTR [rax],rcx
    0x22f9076: add    QWORD PTR [rdi+0x8],0x8
    0x22f907b: pop    rax
    0x22f907c: ret
    0x22f907d: mov    rsi,rsp
    0x22f9080: call   1faf580 <void std::__1::vector<GameCore::Definition::RandomEvent_Damage*, std::__1::allocator<GameCore::Definition::RandomEvent_Damage*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_Damage*>(GameCore::Definition::RandomEvent_Damage*&&)@plt>
    0x22f9085: pop    rax
    0x22f9086: ret
    */
    throw "TODO: reconstruct 0x22f9060";
}
// XP2 pending 0x229d9b0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::begin() {
    /* XP2 assembly
    0x229d9b0: mov    rax,QWORD PTR [rdi]
    0x229d9b3: ret
    */
    throw "TODO: reconstruct 0x229d9b0";
}
// XP2 pending 0x229d9c0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::end() {
    /* XP2 assembly
    0x229d9c0: mov    rax,QWORD PTR [rdi+0x8]
    0x229d9c4: ret
    */
    throw "TODO: reconstruct 0x229d9c0";
}
// XP2 pending 0x229c800
const GameCore::Definition::RandomEvent_Damage * GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229c800: push   rbp
    0x229c801: push   r15
    0x229c803: push   r14
    0x229c805: push   rbx
    0x229c806: push   rax
    0x229c807: mov    r14d,esi
    0x229c80a: mov    rbp,QWORD PTR [rdi]
    0x229c80d: mov    r15,QWORD PTR [rdi+0x8]
    0x229c811: cmp    rbp,r15
    0x229c814: je     229c83a
    0x229c816: cs nop WORD PTR [rax+rax*1+0x0]
    0x229c820: mov    rbx,QWORD PTR [rbp+0x0]
    0x229c824: mov    rdi,rbx
    0x229c827: call   1ebee90 <GameCore::Definition::RandomEvent_Damage::GetDatabaseRowId() const@plt>
    0x229c82c: cmp    eax,r14d
    0x229c82f: je     229c83c
    0x229c831: add    rbp,0x8
    0x229c835: cmp    r15,rbp
    0x229c838: jne    229c820
    0x229c83a: xor    ebx,ebx
    0x229c83c: mov    rax,rbx
    0x229c83f: add    rsp,0x8
    0x229c843: pop    rbx
    0x229c844: pop    r14
    0x229c846: pop    r15
    0x229c848: pop    rbp
    0x229c849: ret
    */
    throw "TODO: reconstruct 0x229c800";
}
// XP2 pending 0x22f9050
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Damage>::size() const {
    /* XP2 assembly
    0x22f9050: mov    rax,QWORD PTR [rdi+0x8]
    0x22f9054: sub    rax,QWORD PTR [rdi]
    0x22f9057: shr    rax,0x3
    0x22f905b: ret
    */
    throw "TODO: reconstruct 0x22f9050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>
// XP2 pending 0x2247230
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::DefinitionCollection() {
    /* XP2 assembly
    0x2247230: xorps  xmm0,xmm0
    0x2247233: movups XMMWORD PTR [rdi],xmm0
    0x2247236: mov    QWORD PTR [rdi+0x10],0x0
    0x224723e: ret
    */
    throw "TODO: reconstruct 0x2247230";
}
// XP2 pending 0x22483b0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::~DefinitionCollection() {
    /* XP2 assembly
    0x22483b0: push   rbx
    0x22483b1: mov    rbx,rdi
    0x22483b4: call   1ec4a70 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::clear()@plt>
    0x22483b9: mov    rdi,rbx
    0x22483bc: pop    rbx
    0x22483bd: jmp    1ec2fa0 <std::__1::__vector_base<GameCore::Definition::RandomEvent_DamagedUnit*, std::__1::allocator<GameCore::Definition::RandomEvent_DamagedUnit*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22483b0";
}
// XP2 pending 0x22a3ee0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::clear() {
    /* XP2 assembly
    0x22a3ee0: push   r15
    0x22a3ee2: push   r14
    0x22a3ee4: push   rbx
    0x22a3ee5: mov    r14,rdi
    0x22a3ee8: mov    rbx,QWORD PTR [r14]
    0x22a3eeb: mov    r15,QWORD PTR [r14+0x8]
    0x22a3eef: cmp    rbx,r15
    0x22a3ef2: je     22a3f17
    0x22a3ef4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3f00: mov    rdi,QWORD PTR [rbx]
    0x22a3f03: test   rdi,rdi
    0x22a3f06: je     22a3f0e
    0x22a3f08: mov    rax,QWORD PTR [rdi]
    0x22a3f0b: call   QWORD PTR [rax+0x8]
    0x22a3f0e: add    rbx,0x8
    0x22a3f12: cmp    r15,rbx
    0x22a3f15: jne    22a3f00
    0x22a3f17: mov    rax,QWORD PTR [r14]
    0x22a3f1a: mov    QWORD PTR [r14+0x8],rax
    0x22a3f1e: pop    rbx
    0x22a3f1f: pop    r14
    0x22a3f21: pop    r15
    0x22a3f23: ret
    */
    throw "TODO: reconstruct 0x22a3ee0";
}
// XP2 pending 0x22f9330
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f9330: mov    esi,esi
    0x22f9332: jmp    1e2b4d0 <std::__1::vector<GameCore::Definition::RandomEvent_DamagedUnit*, std::__1::allocator<GameCore::Definition::RandomEvent_DamagedUnit*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f9330";
}
// XP2 pending 0x22f9360
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::push_back(GameCore::Definition::RandomEvent_DamagedUnit * value) {
    /* XP2 assembly
    0x22f9360: push   rax
    0x22f9361: mov    QWORD PTR [rsp],rsi
    0x22f9365: mov    rax,QWORD PTR [rdi+0x8]
    0x22f9369: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f936d: jae    22f937d
    0x22f936f: mov    rcx,QWORD PTR [rsp]
    0x22f9373: mov    QWORD PTR [rax],rcx
    0x22f9376: add    QWORD PTR [rdi+0x8],0x8
    0x22f937b: pop    rax
    0x22f937c: ret
    0x22f937d: mov    rsi,rsp
    0x22f9380: call   1f806a0 <void std::__1::vector<GameCore::Definition::RandomEvent_DamagedUnit*, std::__1::allocator<GameCore::Definition::RandomEvent_DamagedUnit*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_DamagedUnit*>(GameCore::Definition::RandomEvent_DamagedUnit*&&)@plt>
    0x22f9385: pop    rax
    0x22f9386: ret
    */
    throw "TODO: reconstruct 0x22f9360";
}
// XP2 pending 0x231da30
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::begin() {
    /* XP2 assembly
    0x231da30: mov    rax,QWORD PTR [rdi]
    0x231da33: ret
    */
    throw "TODO: reconstruct 0x231da30";
}
// XP2 pending 0x2a13930
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::begin() const {
    /* XP2 assembly
    0x2a13930: mov    rax,QWORD PTR [rdi]
    0x2a13933: ret
    */
    throw "TODO: reconstruct 0x2a13930";
}
// XP2 pending 0x231da40
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::end() {
    /* XP2 assembly
    0x231da40: mov    rax,QWORD PTR [rdi+0x8]
    0x231da44: ret
    */
    throw "TODO: reconstruct 0x231da40";
}
// XP2 pending 0x2a13940
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::end() const {
    /* XP2 assembly
    0x2a13940: mov    rax,QWORD PTR [rdi+0x8]
    0x2a13944: ret
    */
    throw "TODO: reconstruct 0x2a13940";
}
// XP2 pending 0x22f9350
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_DamagedUnit>::size() const {
    /* XP2 assembly
    0x22f9350: mov    rax,QWORD PTR [rdi+0x8]
    0x22f9354: sub    rax,QWORD PTR [rdi]
    0x22f9357: shr    rax,0x3
    0x22f935b: ret
    */
    throw "TODO: reconstruct 0x22f9350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>
// XP2 pending 0x2247240
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::DefinitionCollection() {
    /* XP2 assembly
    0x2247240: xorps  xmm0,xmm0
    0x2247243: movups XMMWORD PTR [rdi],xmm0
    0x2247246: mov    QWORD PTR [rdi+0x10],0x0
    0x224724e: ret
    */
    throw "TODO: reconstruct 0x2247240";
}
// XP2 pending 0x2248390
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248390: push   rbx
    0x2248391: mov    rbx,rdi
    0x2248394: call   1e82180 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::clear()@plt>
    0x2248399: mov    rdi,rbx
    0x224839c: pop    rbx
    0x224839d: jmp    1e27d20 <std::__1::__vector_base<GameCore::Definition::RandomEvent_Feature*, std::__1::allocator<GameCore::Definition::RandomEvent_Feature*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248390";
}
// XP2 pending 0x22a3f50
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::clear() {
    /* XP2 assembly
    0x22a3f50: push   r15
    0x22a3f52: push   r14
    0x22a3f54: push   rbx
    0x22a3f55: mov    r14,rdi
    0x22a3f58: mov    rbx,QWORD PTR [r14]
    0x22a3f5b: mov    r15,QWORD PTR [r14+0x8]
    0x22a3f5f: cmp    rbx,r15
    0x22a3f62: je     22a3f87
    0x22a3f64: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3f70: mov    rdi,QWORD PTR [rbx]
    0x22a3f73: test   rdi,rdi
    0x22a3f76: je     22a3f7e
    0x22a3f78: mov    rax,QWORD PTR [rdi]
    0x22a3f7b: call   QWORD PTR [rax+0x8]
    0x22a3f7e: add    rbx,0x8
    0x22a3f82: cmp    r15,rbx
    0x22a3f85: jne    22a3f70
    0x22a3f87: mov    rax,QWORD PTR [r14]
    0x22a3f8a: mov    QWORD PTR [r14+0x8],rax
    0x22a3f8e: pop    rbx
    0x22a3f8f: pop    r14
    0x22a3f91: pop    r15
    0x22a3f93: ret
    */
    throw "TODO: reconstruct 0x22a3f50";
}
// XP2 pending 0x22f9630
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f9630: mov    esi,esi
    0x22f9632: jmp    1f317f0 <std::__1::vector<GameCore::Definition::RandomEvent_Feature*, std::__1::allocator<GameCore::Definition::RandomEvent_Feature*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f9630";
}
// XP2 pending 0x22f9660
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::push_back(GameCore::Definition::RandomEvent_Feature * value) {
    /* XP2 assembly
    0x22f9660: push   rax
    0x22f9661: mov    QWORD PTR [rsp],rsi
    0x22f9665: mov    rax,QWORD PTR [rdi+0x8]
    0x22f9669: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f966d: jae    22f967d
    0x22f966f: mov    rcx,QWORD PTR [rsp]
    0x22f9673: mov    QWORD PTR [rax],rcx
    0x22f9676: add    QWORD PTR [rdi+0x8],0x8
    0x22f967b: pop    rax
    0x22f967c: ret
    0x22f967d: mov    rsi,rsp
    0x22f9680: call   1e8adc0 <void std::__1::vector<GameCore::Definition::RandomEvent_Feature*, std::__1::allocator<GameCore::Definition::RandomEvent_Feature*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_Feature*>(GameCore::Definition::RandomEvent_Feature*&&)@plt>
    0x22f9685: pop    rax
    0x22f9686: ret
    */
    throw "TODO: reconstruct 0x22f9660";
}
// XP2 pending 0x231da60
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::begin() {
    /* XP2 assembly
    0x231da60: mov    rax,QWORD PTR [rdi]
    0x231da63: ret
    */
    throw "TODO: reconstruct 0x231da60";
}
// XP2 pending 0x29749b0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::begin() const {
    /* XP2 assembly
    0x29749b0: mov    rax,QWORD PTR [rdi]
    0x29749b3: ret
    */
    throw "TODO: reconstruct 0x29749b0";
}
// XP2 pending 0x231da70
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::end() {
    /* XP2 assembly
    0x231da70: mov    rax,QWORD PTR [rdi+0x8]
    0x231da74: ret
    */
    throw "TODO: reconstruct 0x231da70";
}
// XP2 pending 0x29749c0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::end() const {
    /* XP2 assembly
    0x29749c0: mov    rax,QWORD PTR [rdi+0x8]
    0x29749c4: ret
    */
    throw "TODO: reconstruct 0x29749c0";
}
// XP2 pending 0x22f9650
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Feature>::size() const {
    /* XP2 assembly
    0x22f9650: mov    rax,QWORD PTR [rdi+0x8]
    0x22f9654: sub    rax,QWORD PTR [rdi]
    0x22f9657: shr    rax,0x3
    0x22f965b: ret
    */
    throw "TODO: reconstruct 0x22f9650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>
// XP2 pending 0x2247250
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>::DefinitionCollection() {
    /* XP2 assembly
    0x2247250: xorps  xmm0,xmm0
    0x2247253: movups XMMWORD PTR [rdi],xmm0
    0x2247256: mov    QWORD PTR [rdi+0x10],0x0
    0x224725e: ret
    */
    throw "TODO: reconstruct 0x2247250";
}
// XP2 pending 0x2248370
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248370: push   rbx
    0x2248371: mov    rbx,rdi
    0x2248374: call   1f18ae0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>::clear()@plt>
    0x2248379: mov    rdi,rbx
    0x224837c: pop    rbx
    0x224837d: jmp    1e3f990 <std::__1::__vector_base<GameCore::Definition::RandomEvent_Frequency*, std::__1::allocator<GameCore::Definition::RandomEvent_Frequency*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248370";
}
// XP2 pending 0x22a3fc0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>::clear() {
    /* XP2 assembly
    0x22a3fc0: push   r15
    0x22a3fc2: push   r14
    0x22a3fc4: push   rbx
    0x22a3fc5: mov    r14,rdi
    0x22a3fc8: mov    rbx,QWORD PTR [r14]
    0x22a3fcb: mov    r15,QWORD PTR [r14+0x8]
    0x22a3fcf: cmp    rbx,r15
    0x22a3fd2: je     22a3ff7
    0x22a3fd4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3fe0: mov    rdi,QWORD PTR [rbx]
    0x22a3fe3: test   rdi,rdi
    0x22a3fe6: je     22a3fee
    0x22a3fe8: mov    rax,QWORD PTR [rdi]
    0x22a3feb: call   QWORD PTR [rax+0x8]
    0x22a3fee: add    rbx,0x8
    0x22a3ff2: cmp    r15,rbx
    0x22a3ff5: jne    22a3fe0
    0x22a3ff7: mov    rax,QWORD PTR [r14]
    0x22a3ffa: mov    QWORD PTR [r14+0x8],rax
    0x22a3ffe: pop    rbx
    0x22a3fff: pop    r14
    0x22a4001: pop    r15
    0x22a4003: ret
    */
    throw "TODO: reconstruct 0x22a3fc0";
}
// XP2 pending 0x22f9930
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f9930: mov    esi,esi
    0x22f9932: jmp    1f47890 <std::__1::vector<GameCore::Definition::RandomEvent_Frequency*, std::__1::allocator<GameCore::Definition::RandomEvent_Frequency*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f9930";
}
// XP2 pending 0x22f9960
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>::push_back(GameCore::Definition::RandomEvent_Frequency * value) {
    /* XP2 assembly
    0x22f9960: push   rax
    0x22f9961: mov    QWORD PTR [rsp],rsi
    0x22f9965: mov    rax,QWORD PTR [rdi+0x8]
    0x22f9969: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f996d: jae    22f997d
    0x22f996f: mov    rcx,QWORD PTR [rsp]
    0x22f9973: mov    QWORD PTR [rax],rcx
    0x22f9976: add    QWORD PTR [rdi+0x8],0x8
    0x22f997b: pop    rax
    0x22f997c: ret
    0x22f997d: mov    rsi,rsp
    0x22f9980: call   1f4e750 <void std::__1::vector<GameCore::Definition::RandomEvent_Frequency*, std::__1::allocator<GameCore::Definition::RandomEvent_Frequency*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_Frequency*>(GameCore::Definition::RandomEvent_Frequency*&&)@plt>
    0x22f9985: pop    rax
    0x22f9986: ret
    */
    throw "TODO: reconstruct 0x22f9960";
}
// XP2 pending 0x231da90
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>::begin() {
    /* XP2 assembly
    0x231da90: mov    rax,QWORD PTR [rdi]
    0x231da93: ret
    */
    throw "TODO: reconstruct 0x231da90";
}
// XP2 pending 0x231daa0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>::end() {
    /* XP2 assembly
    0x231daa0: mov    rax,QWORD PTR [rdi+0x8]
    0x231daa4: ret
    */
    throw "TODO: reconstruct 0x231daa0";
}
// XP2 pending 0x229cb80
const GameCore::Definition::RandomEvent_Frequency * GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229cb80: push   rbp
    0x229cb81: push   r15
    0x229cb83: push   r14
    0x229cb85: push   rbx
    0x229cb86: push   rax
    0x229cb87: mov    r14d,esi
    0x229cb8a: mov    rbp,QWORD PTR [rdi]
    0x229cb8d: mov    r15,QWORD PTR [rdi+0x8]
    0x229cb91: cmp    rbp,r15
    0x229cb94: je     229cbba
    0x229cb96: cs nop WORD PTR [rax+rax*1+0x0]
    0x229cba0: mov    rbx,QWORD PTR [rbp+0x0]
    0x229cba4: mov    rdi,rbx
    0x229cba7: call   1e34870 <GameCore::Definition::RandomEvent_Frequency::GetDatabaseRowId() const@plt>
    0x229cbac: cmp    eax,r14d
    0x229cbaf: je     229cbbc
    0x229cbb1: add    rbp,0x8
    0x229cbb5: cmp    r15,rbp
    0x229cbb8: jne    229cba0
    0x229cbba: xor    ebx,ebx
    0x229cbbc: mov    rax,rbx
    0x229cbbf: add    rsp,0x8
    0x229cbc3: pop    rbx
    0x229cbc4: pop    r14
    0x229cbc6: pop    r15
    0x229cbc8: pop    rbp
    0x229cbc9: ret
    */
    throw "TODO: reconstruct 0x229cb80";
}
// XP2 pending 0x22f9950
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Frequency>::size() const {
    /* XP2 assembly
    0x22f9950: mov    rax,QWORD PTR [rdi+0x8]
    0x22f9954: sub    rax,QWORD PTR [rdi]
    0x22f9957: shr    rax,0x3
    0x22f995b: ret
    */
    throw "TODO: reconstruct 0x22f9950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>
// XP2 pending 0x2247260
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::DefinitionCollection() {
    /* XP2 assembly
    0x2247260: xorps  xmm0,xmm0
    0x2247263: movups XMMWORD PTR [rdi],xmm0
    0x2247266: mov    QWORD PTR [rdi+0x10],0x0
    0x224726e: ret
    */
    throw "TODO: reconstruct 0x2247260";
}
// XP2 pending 0x2248350
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248350: push   rbx
    0x2248351: mov    rbx,rdi
    0x2248354: call   1fa5540 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::clear()@plt>
    0x2248359: mov    rdi,rbx
    0x224835c: pop    rbx
    0x224835d: jmp    1f66a20 <std::__1::__vector_base<GameCore::Definition::RandomEvent_ImprovementPlacement*, std::__1::allocator<GameCore::Definition::RandomEvent_ImprovementPlacement*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248350";
}
// XP2 pending 0x22a4030
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::clear() {
    /* XP2 assembly
    0x22a4030: push   r15
    0x22a4032: push   r14
    0x22a4034: push   rbx
    0x22a4035: mov    r14,rdi
    0x22a4038: mov    rbx,QWORD PTR [r14]
    0x22a403b: mov    r15,QWORD PTR [r14+0x8]
    0x22a403f: cmp    rbx,r15
    0x22a4042: je     22a4067
    0x22a4044: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4050: mov    rdi,QWORD PTR [rbx]
    0x22a4053: test   rdi,rdi
    0x22a4056: je     22a405e
    0x22a4058: mov    rax,QWORD PTR [rdi]
    0x22a405b: call   QWORD PTR [rax+0x8]
    0x22a405e: add    rbx,0x8
    0x22a4062: cmp    r15,rbx
    0x22a4065: jne    22a4050
    0x22a4067: mov    rax,QWORD PTR [r14]
    0x22a406a: mov    QWORD PTR [r14+0x8],rax
    0x22a406e: pop    rbx
    0x22a406f: pop    r14
    0x22a4071: pop    r15
    0x22a4073: ret
    */
    throw "TODO: reconstruct 0x22a4030";
}
// XP2 pending 0x22f9c30
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f9c30: mov    esi,esi
    0x22f9c32: jmp    1f81580 <std::__1::vector<GameCore::Definition::RandomEvent_ImprovementPlacement*, std::__1::allocator<GameCore::Definition::RandomEvent_ImprovementPlacement*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f9c30";
}
// XP2 pending 0x22f9c60
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::push_back(GameCore::Definition::RandomEvent_ImprovementPlacement * value) {
    /* XP2 assembly
    0x22f9c60: push   rax
    0x22f9c61: mov    QWORD PTR [rsp],rsi
    0x22f9c65: mov    rax,QWORD PTR [rdi+0x8]
    0x22f9c69: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f9c6d: jae    22f9c7d
    0x22f9c6f: mov    rcx,QWORD PTR [rsp]
    0x22f9c73: mov    QWORD PTR [rax],rcx
    0x22f9c76: add    QWORD PTR [rdi+0x8],0x8
    0x22f9c7b: pop    rax
    0x22f9c7c: ret
    0x22f9c7d: mov    rsi,rsp
    0x22f9c80: call   1fb6ea0 <void std::__1::vector<GameCore::Definition::RandomEvent_ImprovementPlacement*, std::__1::allocator<GameCore::Definition::RandomEvent_ImprovementPlacement*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_ImprovementPlacement*>(GameCore::Definition::RandomEvent_ImprovementPlacement*&&)@plt>
    0x22f9c85: pop    rax
    0x22f9c86: ret
    */
    throw "TODO: reconstruct 0x22f9c60";
}
// XP2 pending 0x231dac0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::begin() {
    /* XP2 assembly
    0x231dac0: mov    rax,QWORD PTR [rdi]
    0x231dac3: ret
    */
    throw "TODO: reconstruct 0x231dac0";
}
// XP2 pending 0x2974e20
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::begin() const {
    /* XP2 assembly
    0x2974e20: mov    rax,QWORD PTR [rdi]
    0x2974e23: ret
    */
    throw "TODO: reconstruct 0x2974e20";
}
// XP2 pending 0x231dad0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::end() {
    /* XP2 assembly
    0x231dad0: mov    rax,QWORD PTR [rdi+0x8]
    0x231dad4: ret
    */
    throw "TODO: reconstruct 0x231dad0";
}
// XP2 pending 0x2974e30
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::end() const {
    /* XP2 assembly
    0x2974e30: mov    rax,QWORD PTR [rdi+0x8]
    0x2974e34: ret
    */
    throw "TODO: reconstruct 0x2974e30";
}
// XP2 pending 0x22f9c50
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_ImprovementPlacement>::size() const {
    /* XP2 assembly
    0x22f9c50: mov    rax,QWORD PTR [rdi+0x8]
    0x22f9c54: sub    rax,QWORD PTR [rdi]
    0x22f9c57: shr    rax,0x3
    0x22f9c5b: ret
    */
    throw "TODO: reconstruct 0x22f9c50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>
// XP2 pending 0x2247270
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::DefinitionCollection() {
    /* XP2 assembly
    0x2247270: xorps  xmm0,xmm0
    0x2247273: movups XMMWORD PTR [rdi],xmm0
    0x2247276: mov    QWORD PTR [rdi+0x10],0x0
    0x224727e: ret
    */
    throw "TODO: reconstruct 0x2247270";
}
// XP2 pending 0x2248330
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248330: push   rbx
    0x2248331: mov    rbx,rdi
    0x2248334: call   1e11640 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::clear()@plt>
    0x2248339: mov    rdi,rbx
    0x224833c: pop    rbx
    0x224833d: jmp    1ede500 <std::__1::__vector_base<GameCore::Definition::RandomEvent_Notification*, std::__1::allocator<GameCore::Definition::RandomEvent_Notification*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248330";
}
// XP2 pending 0x22a40a0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::clear() {
    /* XP2 assembly
    0x22a40a0: push   r15
    0x22a40a2: push   r14
    0x22a40a4: push   rbx
    0x22a40a5: mov    r14,rdi
    0x22a40a8: mov    rbx,QWORD PTR [r14]
    0x22a40ab: mov    r15,QWORD PTR [r14+0x8]
    0x22a40af: cmp    rbx,r15
    0x22a40b2: je     22a40d7
    0x22a40b4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a40c0: mov    rdi,QWORD PTR [rbx]
    0x22a40c3: test   rdi,rdi
    0x22a40c6: je     22a40ce
    0x22a40c8: mov    rax,QWORD PTR [rdi]
    0x22a40cb: call   QWORD PTR [rax+0x8]
    0x22a40ce: add    rbx,0x8
    0x22a40d2: cmp    r15,rbx
    0x22a40d5: jne    22a40c0
    0x22a40d7: mov    rax,QWORD PTR [r14]
    0x22a40da: mov    QWORD PTR [r14+0x8],rax
    0x22a40de: pop    rbx
    0x22a40df: pop    r14
    0x22a40e1: pop    r15
    0x22a40e3: ret
    */
    throw "TODO: reconstruct 0x22a40a0";
}
// XP2 pending 0x22f9f30
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f9f30: mov    esi,esi
    0x22f9f32: jmp    1f38080 <std::__1::vector<GameCore::Definition::RandomEvent_Notification*, std::__1::allocator<GameCore::Definition::RandomEvent_Notification*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f9f30";
}
// XP2 pending 0x22f9f60
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::push_back(GameCore::Definition::RandomEvent_Notification * value) {
    /* XP2 assembly
    0x22f9f60: push   rax
    0x22f9f61: mov    QWORD PTR [rsp],rsi
    0x22f9f65: mov    rax,QWORD PTR [rdi+0x8]
    0x22f9f69: cmp    rax,QWORD PTR [rdi+0x10]
    0x22f9f6d: jae    22f9f7d
    0x22f9f6f: mov    rcx,QWORD PTR [rsp]
    0x22f9f73: mov    QWORD PTR [rax],rcx
    0x22f9f76: add    QWORD PTR [rdi+0x8],0x8
    0x22f9f7b: pop    rax
    0x22f9f7c: ret
    0x22f9f7d: mov    rsi,rsp
    0x22f9f80: call   1e81090 <void std::__1::vector<GameCore::Definition::RandomEvent_Notification*, std::__1::allocator<GameCore::Definition::RandomEvent_Notification*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_Notification*>(GameCore::Definition::RandomEvent_Notification*&&)@plt>
    0x22f9f85: pop    rax
    0x22f9f86: ret
    */
    throw "TODO: reconstruct 0x22f9f60";
}
// XP2 pending 0x231daf0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::begin() {
    /* XP2 assembly
    0x231daf0: mov    rax,QWORD PTR [rdi]
    0x231daf3: ret
    */
    throw "TODO: reconstruct 0x231daf0";
}
// XP2 pending 0x2974c60
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::begin() const {
    /* XP2 assembly
    0x2974c60: mov    rax,QWORD PTR [rdi]
    0x2974c63: ret
    */
    throw "TODO: reconstruct 0x2974c60";
}
// XP2 pending 0x231db00
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::end() {
    /* XP2 assembly
    0x231db00: mov    rax,QWORD PTR [rdi+0x8]
    0x231db04: ret
    */
    throw "TODO: reconstruct 0x231db00";
}
// XP2 pending 0x2974c70
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::end() const {
    /* XP2 assembly
    0x2974c70: mov    rax,QWORD PTR [rdi+0x8]
    0x2974c74: ret
    */
    throw "TODO: reconstruct 0x2974c70";
}
// XP2 pending 0x22f9f50
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Notification>::size() const {
    /* XP2 assembly
    0x22f9f50: mov    rax,QWORD PTR [rdi+0x8]
    0x22f9f54: sub    rax,QWORD PTR [rdi]
    0x22f9f57: shr    rax,0x3
    0x22f9f5b: ret
    */
    throw "TODO: reconstruct 0x22f9f50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>
// XP2 pending 0x2247280
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::DefinitionCollection() {
    /* XP2 assembly
    0x2247280: xorps  xmm0,xmm0
    0x2247283: movups XMMWORD PTR [rdi],xmm0
    0x2247286: mov    QWORD PTR [rdi+0x10],0x0
    0x224728e: ret
    */
    throw "TODO: reconstruct 0x2247280";
}
// XP2 pending 0x2248310
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248310: push   rbx
    0x2248311: mov    rbx,rdi
    0x2248314: call   1f19a90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::clear()@plt>
    0x2248319: mov    rdi,rbx
    0x224831c: pop    rbx
    0x224831d: jmp    1f00dd0 <std::__1::__vector_base<GameCore::Definition::RandomEvent_PillagedBuilding*, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedBuilding*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248310";
}
// XP2 pending 0x22a4110
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::clear() {
    /* XP2 assembly
    0x22a4110: push   r15
    0x22a4112: push   r14
    0x22a4114: push   rbx
    0x22a4115: mov    r14,rdi
    0x22a4118: mov    rbx,QWORD PTR [r14]
    0x22a411b: mov    r15,QWORD PTR [r14+0x8]
    0x22a411f: cmp    rbx,r15
    0x22a4122: je     22a4147
    0x22a4124: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4130: mov    rdi,QWORD PTR [rbx]
    0x22a4133: test   rdi,rdi
    0x22a4136: je     22a413e
    0x22a4138: mov    rax,QWORD PTR [rdi]
    0x22a413b: call   QWORD PTR [rax+0x8]
    0x22a413e: add    rbx,0x8
    0x22a4142: cmp    r15,rbx
    0x22a4145: jne    22a4130
    0x22a4147: mov    rax,QWORD PTR [r14]
    0x22a414a: mov    QWORD PTR [r14+0x8],rax
    0x22a414e: pop    rbx
    0x22a414f: pop    r14
    0x22a4151: pop    r15
    0x22a4153: ret
    */
    throw "TODO: reconstruct 0x22a4110";
}
// XP2 pending 0x22fa230
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22fa230: mov    esi,esi
    0x22fa232: jmp    1f40c80 <std::__1::vector<GameCore::Definition::RandomEvent_PillagedBuilding*, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedBuilding*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22fa230";
}
// XP2 pending 0x22fa260
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::push_back(GameCore::Definition::RandomEvent_PillagedBuilding * value) {
    /* XP2 assembly
    0x22fa260: push   rax
    0x22fa261: mov    QWORD PTR [rsp],rsi
    0x22fa265: mov    rax,QWORD PTR [rdi+0x8]
    0x22fa269: cmp    rax,QWORD PTR [rdi+0x10]
    0x22fa26d: jae    22fa27d
    0x22fa26f: mov    rcx,QWORD PTR [rsp]
    0x22fa273: mov    QWORD PTR [rax],rcx
    0x22fa276: add    QWORD PTR [rdi+0x8],0x8
    0x22fa27b: pop    rax
    0x22fa27c: ret
    0x22fa27d: mov    rsi,rsp
    0x22fa280: call   1f8edc0 <void std::__1::vector<GameCore::Definition::RandomEvent_PillagedBuilding*, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedBuilding*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_PillagedBuilding*>(GameCore::Definition::RandomEvent_PillagedBuilding*&&)@plt>
    0x22fa285: pop    rax
    0x22fa286: ret
    */
    throw "TODO: reconstruct 0x22fa260";
}
// XP2 pending 0x231db20
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::begin() {
    /* XP2 assembly
    0x231db20: mov    rax,QWORD PTR [rdi]
    0x231db23: ret
    */
    throw "TODO: reconstruct 0x231db20";
}
// XP2 pending 0x2a138f0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::begin() const {
    /* XP2 assembly
    0x2a138f0: mov    rax,QWORD PTR [rdi]
    0x2a138f3: ret
    */
    throw "TODO: reconstruct 0x2a138f0";
}
// XP2 pending 0x231db30
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::end() {
    /* XP2 assembly
    0x231db30: mov    rax,QWORD PTR [rdi+0x8]
    0x231db34: ret
    */
    throw "TODO: reconstruct 0x231db30";
}
// XP2 pending 0x2a13900
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::end() const {
    /* XP2 assembly
    0x2a13900: mov    rax,QWORD PTR [rdi+0x8]
    0x2a13904: ret
    */
    throw "TODO: reconstruct 0x2a13900";
}
// XP2 pending 0x22fa250
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedBuilding>::size() const {
    /* XP2 assembly
    0x22fa250: mov    rax,QWORD PTR [rdi+0x8]
    0x22fa254: sub    rax,QWORD PTR [rdi]
    0x22fa257: shr    rax,0x3
    0x22fa25b: ret
    */
    throw "TODO: reconstruct 0x22fa250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>
// XP2 pending 0x2247290
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::DefinitionCollection() {
    /* XP2 assembly
    0x2247290: xorps  xmm0,xmm0
    0x2247293: movups XMMWORD PTR [rdi],xmm0
    0x2247296: mov    QWORD PTR [rdi+0x10],0x0
    0x224729e: ret
    */
    throw "TODO: reconstruct 0x2247290";
}
// XP2 pending 0x22482f0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::~DefinitionCollection() {
    /* XP2 assembly
    0x22482f0: push   rbx
    0x22482f1: mov    rbx,rdi
    0x22482f4: call   1e10be0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::clear()@plt>
    0x22482f9: mov    rdi,rbx
    0x22482fc: pop    rbx
    0x22482fd: jmp    1f7e7a0 <std::__1::__vector_base<GameCore::Definition::RandomEvent_PillagedDistrict*, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedDistrict*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22482f0";
}
// XP2 pending 0x22a4180
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::clear() {
    /* XP2 assembly
    0x22a4180: push   r15
    0x22a4182: push   r14
    0x22a4184: push   rbx
    0x22a4185: mov    r14,rdi
    0x22a4188: mov    rbx,QWORD PTR [r14]
    0x22a418b: mov    r15,QWORD PTR [r14+0x8]
    0x22a418f: cmp    rbx,r15
    0x22a4192: je     22a41b7
    0x22a4194: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a41a0: mov    rdi,QWORD PTR [rbx]
    0x22a41a3: test   rdi,rdi
    0x22a41a6: je     22a41ae
    0x22a41a8: mov    rax,QWORD PTR [rdi]
    0x22a41ab: call   QWORD PTR [rax+0x8]
    0x22a41ae: add    rbx,0x8
    0x22a41b2: cmp    r15,rbx
    0x22a41b5: jne    22a41a0
    0x22a41b7: mov    rax,QWORD PTR [r14]
    0x22a41ba: mov    QWORD PTR [r14+0x8],rax
    0x22a41be: pop    rbx
    0x22a41bf: pop    r14
    0x22a41c1: pop    r15
    0x22a41c3: ret
    */
    throw "TODO: reconstruct 0x22a4180";
}
// XP2 pending 0x22fa530
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22fa530: mov    esi,esi
    0x22fa532: jmp    1ea4040 <std::__1::vector<GameCore::Definition::RandomEvent_PillagedDistrict*, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedDistrict*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22fa530";
}
// XP2 pending 0x22fa560
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::push_back(GameCore::Definition::RandomEvent_PillagedDistrict * value) {
    /* XP2 assembly
    0x22fa560: push   rax
    0x22fa561: mov    QWORD PTR [rsp],rsi
    0x22fa565: mov    rax,QWORD PTR [rdi+0x8]
    0x22fa569: cmp    rax,QWORD PTR [rdi+0x10]
    0x22fa56d: jae    22fa57d
    0x22fa56f: mov    rcx,QWORD PTR [rsp]
    0x22fa573: mov    QWORD PTR [rax],rcx
    0x22fa576: add    QWORD PTR [rdi+0x8],0x8
    0x22fa57b: pop    rax
    0x22fa57c: ret
    0x22fa57d: mov    rsi,rsp
    0x22fa580: call   1f5f050 <void std::__1::vector<GameCore::Definition::RandomEvent_PillagedDistrict*, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedDistrict*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_PillagedDistrict*>(GameCore::Definition::RandomEvent_PillagedDistrict*&&)@plt>
    0x22fa585: pop    rax
    0x22fa586: ret
    */
    throw "TODO: reconstruct 0x22fa560";
}
// XP2 pending 0x231db50
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::begin() {
    /* XP2 assembly
    0x231db50: mov    rax,QWORD PTR [rdi]
    0x231db53: ret
    */
    throw "TODO: reconstruct 0x231db50";
}
// XP2 pending 0x2a138b0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::begin() const {
    /* XP2 assembly
    0x2a138b0: mov    rax,QWORD PTR [rdi]
    0x2a138b3: ret
    */
    throw "TODO: reconstruct 0x2a138b0";
}
// XP2 pending 0x231db60
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::end() {
    /* XP2 assembly
    0x231db60: mov    rax,QWORD PTR [rdi+0x8]
    0x231db64: ret
    */
    throw "TODO: reconstruct 0x231db60";
}
// XP2 pending 0x2a138c0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::end() const {
    /* XP2 assembly
    0x2a138c0: mov    rax,QWORD PTR [rdi+0x8]
    0x2a138c4: ret
    */
    throw "TODO: reconstruct 0x2a138c0";
}
// XP2 pending 0x22fa550
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedDistrict>::size() const {
    /* XP2 assembly
    0x22fa550: mov    rax,QWORD PTR [rdi+0x8]
    0x22fa554: sub    rax,QWORD PTR [rdi]
    0x22fa557: shr    rax,0x3
    0x22fa55b: ret
    */
    throw "TODO: reconstruct 0x22fa550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>
// XP2 pending 0x22472a0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::DefinitionCollection() {
    /* XP2 assembly
    0x22472a0: xorps  xmm0,xmm0
    0x22472a3: movups XMMWORD PTR [rdi],xmm0
    0x22472a6: mov    QWORD PTR [rdi+0x10],0x0
    0x22472ae: ret
    */
    throw "TODO: reconstruct 0x22472a0";
}
// XP2 pending 0x22482d0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::~DefinitionCollection() {
    /* XP2 assembly
    0x22482d0: push   rbx
    0x22482d1: mov    rbx,rdi
    0x22482d4: call   1e5b870 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::clear()@plt>
    0x22482d9: mov    rdi,rbx
    0x22482dc: pop    rbx
    0x22482dd: jmp    1ea29e0 <std::__1::__vector_base<GameCore::Definition::RandomEvent_PillagedImprovement*, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedImprovement*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22482d0";
}
// XP2 pending 0x22a41f0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::clear() {
    /* XP2 assembly
    0x22a41f0: push   r15
    0x22a41f2: push   r14
    0x22a41f4: push   rbx
    0x22a41f5: mov    r14,rdi
    0x22a41f8: mov    rbx,QWORD PTR [r14]
    0x22a41fb: mov    r15,QWORD PTR [r14+0x8]
    0x22a41ff: cmp    rbx,r15
    0x22a4202: je     22a4227
    0x22a4204: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4210: mov    rdi,QWORD PTR [rbx]
    0x22a4213: test   rdi,rdi
    0x22a4216: je     22a421e
    0x22a4218: mov    rax,QWORD PTR [rdi]
    0x22a421b: call   QWORD PTR [rax+0x8]
    0x22a421e: add    rbx,0x8
    0x22a4222: cmp    r15,rbx
    0x22a4225: jne    22a4210
    0x22a4227: mov    rax,QWORD PTR [r14]
    0x22a422a: mov    QWORD PTR [r14+0x8],rax
    0x22a422e: pop    rbx
    0x22a422f: pop    r14
    0x22a4231: pop    r15
    0x22a4233: ret
    */
    throw "TODO: reconstruct 0x22a41f0";
}
// XP2 pending 0x22fa830
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22fa830: mov    esi,esi
    0x22fa832: jmp    1e55480 <std::__1::vector<GameCore::Definition::RandomEvent_PillagedImprovement*, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedImprovement*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22fa830";
}
// XP2 pending 0x22fa860
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::push_back(GameCore::Definition::RandomEvent_PillagedImprovement * value) {
    /* XP2 assembly
    0x22fa860: push   rax
    0x22fa861: mov    QWORD PTR [rsp],rsi
    0x22fa865: mov    rax,QWORD PTR [rdi+0x8]
    0x22fa869: cmp    rax,QWORD PTR [rdi+0x10]
    0x22fa86d: jae    22fa87d
    0x22fa86f: mov    rcx,QWORD PTR [rsp]
    0x22fa873: mov    QWORD PTR [rax],rcx
    0x22fa876: add    QWORD PTR [rdi+0x8],0x8
    0x22fa87b: pop    rax
    0x22fa87c: ret
    0x22fa87d: mov    rsi,rsp
    0x22fa880: call   1f7c2b0 <void std::__1::vector<GameCore::Definition::RandomEvent_PillagedImprovement*, std::__1::allocator<GameCore::Definition::RandomEvent_PillagedImprovement*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_PillagedImprovement*>(GameCore::Definition::RandomEvent_PillagedImprovement*&&)@plt>
    0x22fa885: pop    rax
    0x22fa886: ret
    */
    throw "TODO: reconstruct 0x22fa860";
}
// XP2 pending 0x231db80
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::begin() {
    /* XP2 assembly
    0x231db80: mov    rax,QWORD PTR [rdi]
    0x231db83: ret
    */
    throw "TODO: reconstruct 0x231db80";
}
// XP2 pending 0x231db90
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::end() {
    /* XP2 assembly
    0x231db90: mov    rax,QWORD PTR [rdi+0x8]
    0x231db94: ret
    */
    throw "TODO: reconstruct 0x231db90";
}
// XP2 pending 0x229cf30
const GameCore::Definition::RandomEvent_PillagedImprovement * GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229cf30: push   rbp
    0x229cf31: push   r15
    0x229cf33: push   r14
    0x229cf35: push   rbx
    0x229cf36: push   rax
    0x229cf37: mov    r14d,esi
    0x229cf3a: mov    rbp,QWORD PTR [rdi]
    0x229cf3d: mov    r15,QWORD PTR [rdi+0x8]
    0x229cf41: cmp    rbp,r15
    0x229cf44: je     229cf6a
    0x229cf46: cs nop WORD PTR [rax+rax*1+0x0]
    0x229cf50: mov    rbx,QWORD PTR [rbp+0x0]
    0x229cf54: mov    rdi,rbx
    0x229cf57: call   1e3e510 <GameCore::Definition::RandomEvent_PillagedImprovement::GetDatabaseRowId() const@plt>
    0x229cf5c: cmp    eax,r14d
    0x229cf5f: je     229cf6c
    0x229cf61: add    rbp,0x8
    0x229cf65: cmp    r15,rbp
    0x229cf68: jne    229cf50
    0x229cf6a: xor    ebx,ebx
    0x229cf6c: mov    rax,rbx
    0x229cf6f: add    rsp,0x8
    0x229cf73: pop    rbx
    0x229cf74: pop    r14
    0x229cf76: pop    r15
    0x229cf78: pop    rbp
    0x229cf79: ret
    */
    throw "TODO: reconstruct 0x229cf30";
}
// XP2 pending 0x22fa850
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_PillagedImprovement>::size() const {
    /* XP2 assembly
    0x22fa850: mov    rax,QWORD PTR [rdi+0x8]
    0x22fa854: sub    rax,QWORD PTR [rdi]
    0x22fa857: shr    rax,0x3
    0x22fa85b: ret
    */
    throw "TODO: reconstruct 0x22fa850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>
// XP2 pending 0x22472b0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>::DefinitionCollection() {
    /* XP2 assembly
    0x22472b0: xorps  xmm0,xmm0
    0x22472b3: movups XMMWORD PTR [rdi],xmm0
    0x22472b6: mov    QWORD PTR [rdi+0x10],0x0
    0x22472be: ret
    */
    throw "TODO: reconstruct 0x22472b0";
}
// XP2 pending 0x22482b0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>::~DefinitionCollection() {
    /* XP2 assembly
    0x22482b0: push   rbx
    0x22482b1: mov    rbx,rdi
    0x22482b4: call   1e0d300 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>::clear()@plt>
    0x22482b9: mov    rdi,rbx
    0x22482bc: pop    rbx
    0x22482bd: jmp    1ef0380 <std::__1::__vector_base<GameCore::Definition::RandomEvent_Terrain*, std::__1::allocator<GameCore::Definition::RandomEvent_Terrain*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22482b0";
}
// XP2 pending 0x22a4260
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>::clear() {
    /* XP2 assembly
    0x22a4260: push   r15
    0x22a4262: push   r14
    0x22a4264: push   rbx
    0x22a4265: mov    r14,rdi
    0x22a4268: mov    rbx,QWORD PTR [r14]
    0x22a426b: mov    r15,QWORD PTR [r14+0x8]
    0x22a426f: cmp    rbx,r15
    0x22a4272: je     22a4297
    0x22a4274: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4280: mov    rdi,QWORD PTR [rbx]
    0x22a4283: test   rdi,rdi
    0x22a4286: je     22a428e
    0x22a4288: mov    rax,QWORD PTR [rdi]
    0x22a428b: call   QWORD PTR [rax+0x8]
    0x22a428e: add    rbx,0x8
    0x22a4292: cmp    r15,rbx
    0x22a4295: jne    22a4280
    0x22a4297: mov    rax,QWORD PTR [r14]
    0x22a429a: mov    QWORD PTR [r14+0x8],rax
    0x22a429e: pop    rbx
    0x22a429f: pop    r14
    0x22a42a1: pop    r15
    0x22a42a3: ret
    */
    throw "TODO: reconstruct 0x22a4260";
}
// XP2 pending 0x22fab30
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22fab30: mov    esi,esi
    0x22fab32: jmp    1f6b790 <std::__1::vector<GameCore::Definition::RandomEvent_Terrain*, std::__1::allocator<GameCore::Definition::RandomEvent_Terrain*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22fab30";
}
// XP2 pending 0x22fab60
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>::push_back(GameCore::Definition::RandomEvent_Terrain * value) {
    /* XP2 assembly
    0x22fab60: push   rax
    0x22fab61: mov    QWORD PTR [rsp],rsi
    0x22fab65: mov    rax,QWORD PTR [rdi+0x8]
    0x22fab69: cmp    rax,QWORD PTR [rdi+0x10]
    0x22fab6d: jae    22fab7d
    0x22fab6f: mov    rcx,QWORD PTR [rsp]
    0x22fab73: mov    QWORD PTR [rax],rcx
    0x22fab76: add    QWORD PTR [rdi+0x8],0x8
    0x22fab7b: pop    rax
    0x22fab7c: ret
    0x22fab7d: mov    rsi,rsp
    0x22fab80: call   1e96510 <void std::__1::vector<GameCore::Definition::RandomEvent_Terrain*, std::__1::allocator<GameCore::Definition::RandomEvent_Terrain*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_Terrain*>(GameCore::Definition::RandomEvent_Terrain*&&)@plt>
    0x22fab85: pop    rax
    0x22fab86: ret
    */
    throw "TODO: reconstruct 0x22fab60";
}
// XP2 pending 0x231dbb0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>::begin() {
    /* XP2 assembly
    0x231dbb0: mov    rax,QWORD PTR [rdi]
    0x231dbb3: ret
    */
    throw "TODO: reconstruct 0x231dbb0";
}
// XP2 pending 0x231dbc0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>::end() {
    /* XP2 assembly
    0x231dbc0: mov    rax,QWORD PTR [rdi+0x8]
    0x231dbc4: ret
    */
    throw "TODO: reconstruct 0x231dbc0";
}
// XP2 pending 0x229d2b0
const GameCore::Definition::RandomEvent_Terrain * GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229d2b0: push   rbp
    0x229d2b1: push   r15
    0x229d2b3: push   r14
    0x229d2b5: push   rbx
    0x229d2b6: push   rax
    0x229d2b7: mov    r14d,esi
    0x229d2ba: mov    rbp,QWORD PTR [rdi]
    0x229d2bd: mov    r15,QWORD PTR [rdi+0x8]
    0x229d2c1: cmp    rbp,r15
    0x229d2c4: je     229d2ea
    0x229d2c6: cs nop WORD PTR [rax+rax*1+0x0]
    0x229d2d0: mov    rbx,QWORD PTR [rbp+0x0]
    0x229d2d4: mov    rdi,rbx
    0x229d2d7: call   1eae400 <GameCore::Definition::RandomEvent_Terrain::GetDatabaseRowId() const@plt>
    0x229d2dc: cmp    eax,r14d
    0x229d2df: je     229d2ec
    0x229d2e1: add    rbp,0x8
    0x229d2e5: cmp    r15,rbp
    0x229d2e8: jne    229d2d0
    0x229d2ea: xor    ebx,ebx
    0x229d2ec: mov    rax,rbx
    0x229d2ef: add    rsp,0x8
    0x229d2f3: pop    rbx
    0x229d2f4: pop    r14
    0x229d2f6: pop    r15
    0x229d2f8: pop    rbp
    0x229d2f9: ret
    */
    throw "TODO: reconstruct 0x229d2b0";
}
// XP2 pending 0x22fab50
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>::size() const {
    /* XP2 assembly
    0x22fab50: mov    rax,QWORD PTR [rdi+0x8]
    0x22fab54: sub    rax,QWORD PTR [rdi]
    0x22fab57: shr    rax,0x3
    0x22fab5b: ret
    */
    throw "TODO: reconstruct 0x22fab50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>
// XP2 pending 0x22472c0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>::DefinitionCollection() {
    /* XP2 assembly
    0x22472c0: xorps  xmm0,xmm0
    0x22472c3: movups XMMWORD PTR [rdi],xmm0
    0x22472c6: mov    QWORD PTR [rdi+0x10],0x0
    0x22472ce: ret
    */
    throw "TODO: reconstruct 0x22472c0";
}
// XP2 pending 0x2248290
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248290: push   rbx
    0x2248291: mov    rbx,rdi
    0x2248294: call   1e26e00 <GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>::clear()@plt>
    0x2248299: mov    rdi,rbx
    0x224829c: pop    rbx
    0x224829d: jmp    1ec5b10 <std::__1::__vector_base<GameCore::Definition::RandomEvent_Yield*, std::__1::allocator<GameCore::Definition::RandomEvent_Yield*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248290";
}
// XP2 pending 0x22a42d0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>::clear() {
    /* XP2 assembly
    0x22a42d0: push   r15
    0x22a42d2: push   r14
    0x22a42d4: push   rbx
    0x22a42d5: mov    r14,rdi
    0x22a42d8: mov    rbx,QWORD PTR [r14]
    0x22a42db: mov    r15,QWORD PTR [r14+0x8]
    0x22a42df: cmp    rbx,r15
    0x22a42e2: je     22a4307
    0x22a42e4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a42f0: mov    rdi,QWORD PTR [rbx]
    0x22a42f3: test   rdi,rdi
    0x22a42f6: je     22a42fe
    0x22a42f8: mov    rax,QWORD PTR [rdi]
    0x22a42fb: call   QWORD PTR [rax+0x8]
    0x22a42fe: add    rbx,0x8
    0x22a4302: cmp    r15,rbx
    0x22a4305: jne    22a42f0
    0x22a4307: mov    rax,QWORD PTR [r14]
    0x22a430a: mov    QWORD PTR [r14+0x8],rax
    0x22a430e: pop    rbx
    0x22a430f: pop    r14
    0x22a4311: pop    r15
    0x22a4313: ret
    */
    throw "TODO: reconstruct 0x22a42d0";
}
// XP2 pending 0x22fae30
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22fae30: mov    esi,esi
    0x22fae32: jmp    1f03c40 <std::__1::vector<GameCore::Definition::RandomEvent_Yield*, std::__1::allocator<GameCore::Definition::RandomEvent_Yield*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22fae30";
}
// XP2 pending 0x22fae60
void GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>::push_back(GameCore::Definition::RandomEvent_Yield * value) {
    /* XP2 assembly
    0x22fae60: push   rax
    0x22fae61: mov    QWORD PTR [rsp],rsi
    0x22fae65: mov    rax,QWORD PTR [rdi+0x8]
    0x22fae69: cmp    rax,QWORD PTR [rdi+0x10]
    0x22fae6d: jae    22fae7d
    0x22fae6f: mov    rcx,QWORD PTR [rsp]
    0x22fae73: mov    QWORD PTR [rax],rcx
    0x22fae76: add    QWORD PTR [rdi+0x8],0x8
    0x22fae7b: pop    rax
    0x22fae7c: ret
    0x22fae7d: mov    rsi,rsp
    0x22fae80: call   1e03e00 <void std::__1::vector<GameCore::Definition::RandomEvent_Yield*, std::__1::allocator<GameCore::Definition::RandomEvent_Yield*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent_Yield*>(GameCore::Definition::RandomEvent_Yield*&&)@plt>
    0x22fae85: pop    rax
    0x22fae86: ret
    */
    throw "TODO: reconstruct 0x22fae60";
}
// XP2 pending 0x231dbe0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>::begin() {
    /* XP2 assembly
    0x231dbe0: mov    rax,QWORD PTR [rdi]
    0x231dbe3: ret
    */
    throw "TODO: reconstruct 0x231dbe0";
}
// XP2 pending 0x231dbf0
GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>::end() {
    /* XP2 assembly
    0x231dbf0: mov    rax,QWORD PTR [rdi+0x8]
    0x231dbf4: ret
    */
    throw "TODO: reconstruct 0x231dbf0";
}
// XP2 pending 0x229d630
const GameCore::Definition::RandomEvent_Yield * GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229d630: push   rbp
    0x229d631: push   r15
    0x229d633: push   r14
    0x229d635: push   rbx
    0x229d636: push   rax
    0x229d637: mov    r14d,esi
    0x229d63a: mov    rbp,QWORD PTR [rdi]
    0x229d63d: mov    r15,QWORD PTR [rdi+0x8]
    0x229d641: cmp    rbp,r15
    0x229d644: je     229d66a
    0x229d646: cs nop WORD PTR [rax+rax*1+0x0]
    0x229d650: mov    rbx,QWORD PTR [rbp+0x0]
    0x229d654: mov    rdi,rbx
    0x229d657: call   1f54080 <GameCore::Definition::RandomEvent_Yield::GetDatabaseRowId() const@plt>
    0x229d65c: cmp    eax,r14d
    0x229d65f: je     229d66c
    0x229d661: add    rbp,0x8
    0x229d665: cmp    r15,rbp
    0x229d668: jne    229d650
    0x229d66a: xor    ebx,ebx
    0x229d66c: mov    rax,rbx
    0x229d66f: add    rsp,0x8
    0x229d673: pop    rbx
    0x229d674: pop    r14
    0x229d676: pop    r15
    0x229d678: pop    rbp
    0x229d679: ret
    */
    throw "TODO: reconstruct 0x229d630";
}
// XP2 pending 0x22fae50
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>::size() const {
    /* XP2 assembly
    0x22fae50: mov    rax,QWORD PTR [rdi+0x8]
    0x22fae54: sub    rax,QWORD PTR [rdi]
    0x22fae57: shr    rax,0x3
    0x22fae5b: ret
    */
    throw "TODO: reconstruct 0x22fae50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>
// XP2 pending 0x2247300
GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>::DefinitionCollection() {
    /* XP2 assembly
    0x2247300: xorps  xmm0,xmm0
    0x2247303: movups XMMWORD PTR [rdi],xmm0
    0x2247306: mov    QWORD PTR [rdi+0x10],0x0
    0x224730e: ret
    */
    throw "TODO: reconstruct 0x2247300";
}
// XP2 pending 0x2248210
GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248210: push   rbx
    0x2248211: mov    rbx,rdi
    0x2248214: call   1e4b700 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>::clear()@plt>
    0x2248219: mov    rdi,rbx
    0x224821c: pop    rbx
    0x224821d: jmp    1e20080 <std::__1::__vector_base<GameCore::Definition::ResolutionEffect*, std::__1::allocator<GameCore::Definition::ResolutionEffect*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248210";
}
// XP2 pending 0x22a4490
void GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>::clear() {
    /* XP2 assembly
    0x22a4490: push   r15
    0x22a4492: push   r14
    0x22a4494: push   rbx
    0x22a4495: mov    r14,rdi
    0x22a4498: mov    rbx,QWORD PTR [r14]
    0x22a449b: mov    r15,QWORD PTR [r14+0x8]
    0x22a449f: cmp    rbx,r15
    0x22a44a2: je     22a44c7
    0x22a44a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a44b0: mov    rdi,QWORD PTR [rbx]
    0x22a44b3: test   rdi,rdi
    0x22a44b6: je     22a44be
    0x22a44b8: mov    rax,QWORD PTR [rdi]
    0x22a44bb: call   QWORD PTR [rax+0x8]
    0x22a44be: add    rbx,0x8
    0x22a44c2: cmp    r15,rbx
    0x22a44c5: jne    22a44b0
    0x22a44c7: mov    rax,QWORD PTR [r14]
    0x22a44ca: mov    QWORD PTR [r14+0x8],rax
    0x22a44ce: pop    rbx
    0x22a44cf: pop    r14
    0x22a44d1: pop    r15
    0x22a44d3: ret
    */
    throw "TODO: reconstruct 0x22a4490";
}
// XP2 pending 0x22fc980
void GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22fc980: mov    esi,esi
    0x22fc982: jmp    1e373e0 <std::__1::vector<GameCore::Definition::ResolutionEffect*, std::__1::allocator<GameCore::Definition::ResolutionEffect*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22fc980";
}
// XP2 pending 0x22fc9b0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>::push_back(GameCore::Definition::ResolutionEffect * value) {
    /* XP2 assembly
    0x22fc9b0: push   rax
    0x22fc9b1: mov    QWORD PTR [rsp],rsi
    0x22fc9b5: mov    rax,QWORD PTR [rdi+0x8]
    0x22fc9b9: cmp    rax,QWORD PTR [rdi+0x10]
    0x22fc9bd: jae    22fc9cd
    0x22fc9bf: mov    rcx,QWORD PTR [rsp]
    0x22fc9c3: mov    QWORD PTR [rax],rcx
    0x22fc9c6: add    QWORD PTR [rdi+0x8],0x8
    0x22fc9cb: pop    rax
    0x22fc9cc: ret
    0x22fc9cd: mov    rsi,rsp
    0x22fc9d0: call   1e4a6e0 <void std::__1::vector<GameCore::Definition::ResolutionEffect*, std::__1::allocator<GameCore::Definition::ResolutionEffect*> >::__emplace_back_slow_path<GameCore::Definition::ResolutionEffect*>(GameCore::Definition::ResolutionEffect*&&)@plt>
    0x22fc9d5: pop    rax
    0x22fc9d6: ret
    */
    throw "TODO: reconstruct 0x22fc9b0";
}
// XP2 pending 0x231dd30
GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>::begin() {
    /* XP2 assembly
    0x231dd30: mov    rax,QWORD PTR [rdi]
    0x231dd33: ret
    */
    throw "TODO: reconstruct 0x231dd30";
}
// XP2 pending 0x231dd40
GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>::end() {
    /* XP2 assembly
    0x231dd40: mov    rax,QWORD PTR [rdi+0x8]
    0x231dd44: ret
    */
    throw "TODO: reconstruct 0x231dd40";
}
// XP2 pending 0x231f500
const GameCore::Definition::ResolutionEffect * GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x231f500: push   rbp
    0x231f501: push   r15
    0x231f503: push   r14
    0x231f505: push   rbx
    0x231f506: push   rax
    0x231f507: mov    r14d,esi
    0x231f50a: mov    rbp,QWORD PTR [rdi]
    0x231f50d: mov    r15,QWORD PTR [rdi+0x8]
    0x231f511: cmp    rbp,r15
    0x231f514: je     231f53a
    0x231f516: cs nop WORD PTR [rax+rax*1+0x0]
    0x231f520: mov    rbx,QWORD PTR [rbp+0x0]
    0x231f524: mov    rdi,rbx
    0x231f527: call   1e3d370 <GameCore::Definition::ResolutionEffect::GetDatabaseRowId() const@plt>
    0x231f52c: cmp    eax,r14d
    0x231f52f: je     231f53c
    0x231f531: add    rbp,0x8
    0x231f535: cmp    r15,rbp
    0x231f538: jne    231f520
    0x231f53a: xor    ebx,ebx
    0x231f53c: mov    rax,rbx
    0x231f53f: add    rsp,0x8
    0x231f543: pop    rbx
    0x231f544: pop    r14
    0x231f546: pop    r15
    0x231f548: pop    rbp
    0x231f549: ret
    */
    throw "TODO: reconstruct 0x231f500";
}
// XP2 pending 0x22fc9a0
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::ResolutionEffect>::size() const {
    /* XP2 assembly
    0x22fc9a0: mov    rax,QWORD PTR [rdi+0x8]
    0x22fc9a4: sub    rax,QWORD PTR [rdi]
    0x22fc9a7: shr    rax,0x3
    0x22fc9ab: ret
    */
    throw "TODO: reconstruct 0x22fc9a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>
// XP2 pending 0x2247340
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>::DefinitionCollection() {
    /* XP2 assembly
    0x2247340: xorps  xmm0,xmm0
    0x2247343: movups XMMWORD PTR [rdi],xmm0
    0x2247346: mov    QWORD PTR [rdi+0x10],0x0
    0x224734e: ret
    */
    throw "TODO: reconstruct 0x2247340";
}
// XP2 pending 0x2248190
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248190: push   rbx
    0x2248191: mov    rbx,rdi
    0x2248194: call   1e549d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>::clear()@plt>
    0x2248199: mov    rdi,rbx
    0x224819c: pop    rbx
    0x224819d: jmp    1efc850 <std::__1::__vector_base<GameCore::Definition::Resource_Distribution*, std::__1::allocator<GameCore::Definition::Resource_Distribution*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248190";
}
// XP2 pending 0x22a4650
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>::clear() {
    /* XP2 assembly
    0x22a4650: push   r15
    0x22a4652: push   r14
    0x22a4654: push   rbx
    0x22a4655: mov    r14,rdi
    0x22a4658: mov    rbx,QWORD PTR [r14]
    0x22a465b: mov    r15,QWORD PTR [r14+0x8]
    0x22a465f: cmp    rbx,r15
    0x22a4662: je     22a4687
    0x22a4664: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4670: mov    rdi,QWORD PTR [rbx]
    0x22a4673: test   rdi,rdi
    0x22a4676: je     22a467e
    0x22a4678: mov    rax,QWORD PTR [rdi]
    0x22a467b: call   QWORD PTR [rax+0x8]
    0x22a467e: add    rbx,0x8
    0x22a4682: cmp    r15,rbx
    0x22a4685: jne    22a4670
    0x22a4687: mov    rax,QWORD PTR [r14]
    0x22a468a: mov    QWORD PTR [r14+0x8],rax
    0x22a468e: pop    rbx
    0x22a468f: pop    r14
    0x22a4691: pop    r15
    0x22a4693: ret
    */
    throw "TODO: reconstruct 0x22a4650";
}
// XP2 pending 0x22fe4e0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22fe4e0: mov    esi,esi
    0x22fe4e2: jmp    1f2df00 <std::__1::vector<GameCore::Definition::Resource_Distribution*, std::__1::allocator<GameCore::Definition::Resource_Distribution*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22fe4e0";
}
// XP2 pending 0x22fe510
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>::push_back(GameCore::Definition::Resource_Distribution * value) {
    /* XP2 assembly
    0x22fe510: push   rax
    0x22fe511: mov    QWORD PTR [rsp],rsi
    0x22fe515: mov    rax,QWORD PTR [rdi+0x8]
    0x22fe519: cmp    rax,QWORD PTR [rdi+0x10]
    0x22fe51d: jae    22fe52d
    0x22fe51f: mov    rcx,QWORD PTR [rsp]
    0x22fe523: mov    QWORD PTR [rax],rcx
    0x22fe526: add    QWORD PTR [rdi+0x8],0x8
    0x22fe52b: pop    rax
    0x22fe52c: ret
    0x22fe52d: mov    rsi,rsp
    0x22fe530: call   1f16a80 <void std::__1::vector<GameCore::Definition::Resource_Distribution*, std::__1::allocator<GameCore::Definition::Resource_Distribution*> >::__emplace_back_slow_path<GameCore::Definition::Resource_Distribution*>(GameCore::Definition::Resource_Distribution*&&)@plt>
    0x22fe535: pop    rax
    0x22fe536: ret
    */
    throw "TODO: reconstruct 0x22fe510";
}
// XP2 pending 0x231de70
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>::begin() {
    /* XP2 assembly
    0x231de70: mov    rax,QWORD PTR [rdi]
    0x231de73: ret
    */
    throw "TODO: reconstruct 0x231de70";
}
// XP2 pending 0x231de80
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>::end() {
    /* XP2 assembly
    0x231de80: mov    rax,QWORD PTR [rdi+0x8]
    0x231de84: ret
    */
    throw "TODO: reconstruct 0x231de80";
}
// XP2 pending 0x22fe500
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Distribution>::size() const {
    /* XP2 assembly
    0x22fe500: mov    rax,QWORD PTR [rdi+0x8]
    0x22fe504: sub    rax,QWORD PTR [rdi]
    0x22fe507: shr    rax,0x3
    0x22fe50b: ret
    */
    throw "TODO: reconstruct 0x22fe500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>
// XP2 pending 0x2247350
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::DefinitionCollection() {
    /* XP2 assembly
    0x2247350: xorps  xmm0,xmm0
    0x2247353: movups XMMWORD PTR [rdi],xmm0
    0x2247356: mov    QWORD PTR [rdi+0x10],0x0
    0x224735e: ret
    */
    throw "TODO: reconstruct 0x2247350";
}
// XP2 pending 0x2248170
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248170: push   rbx
    0x2248171: mov    rbx,rdi
    0x2248174: call   1eff300 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::clear()@plt>
    0x2248179: mov    rdi,rbx
    0x224817c: pop    rbx
    0x224817d: jmp    1f346f0 <std::__1::__vector_base<GameCore::Definition::Resource_Harvest*, std::__1::allocator<GameCore::Definition::Resource_Harvest*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248170";
}
// XP2 pending 0x22a46c0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::clear() {
    /* XP2 assembly
    0x22a46c0: push   r15
    0x22a46c2: push   r14
    0x22a46c4: push   rbx
    0x22a46c5: mov    r14,rdi
    0x22a46c8: mov    rbx,QWORD PTR [r14]
    0x22a46cb: mov    r15,QWORD PTR [r14+0x8]
    0x22a46cf: cmp    rbx,r15
    0x22a46d2: je     22a46f7
    0x22a46d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a46e0: mov    rdi,QWORD PTR [rbx]
    0x22a46e3: test   rdi,rdi
    0x22a46e6: je     22a46ee
    0x22a46e8: mov    rax,QWORD PTR [rdi]
    0x22a46eb: call   QWORD PTR [rax+0x8]
    0x22a46ee: add    rbx,0x8
    0x22a46f2: cmp    r15,rbx
    0x22a46f5: jne    22a46e0
    0x22a46f7: mov    rax,QWORD PTR [r14]
    0x22a46fa: mov    QWORD PTR [r14+0x8],rax
    0x22a46fe: pop    rbx
    0x22a46ff: pop    r14
    0x22a4701: pop    r15
    0x22a4703: ret
    */
    throw "TODO: reconstruct 0x22a46c0";
}
// XP2 pending 0x22fe7e0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22fe7e0: mov    esi,esi
    0x22fe7e2: jmp    1faf970 <std::__1::vector<GameCore::Definition::Resource_Harvest*, std::__1::allocator<GameCore::Definition::Resource_Harvest*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22fe7e0";
}
// XP2 pending 0x22fe810
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::push_back(GameCore::Definition::Resource_Harvest * value) {
    /* XP2 assembly
    0x22fe810: push   rax
    0x22fe811: mov    QWORD PTR [rsp],rsi
    0x22fe815: mov    rax,QWORD PTR [rdi+0x8]
    0x22fe819: cmp    rax,QWORD PTR [rdi+0x10]
    0x22fe81d: jae    22fe82d
    0x22fe81f: mov    rcx,QWORD PTR [rsp]
    0x22fe823: mov    QWORD PTR [rax],rcx
    0x22fe826: add    QWORD PTR [rdi+0x8],0x8
    0x22fe82b: pop    rax
    0x22fe82c: ret
    0x22fe82d: mov    rsi,rsp
    0x22fe830: call   1f3cb40 <void std::__1::vector<GameCore::Definition::Resource_Harvest*, std::__1::allocator<GameCore::Definition::Resource_Harvest*> >::__emplace_back_slow_path<GameCore::Definition::Resource_Harvest*>(GameCore::Definition::Resource_Harvest*&&)@plt>
    0x22fe835: pop    rax
    0x22fe836: ret
    */
    throw "TODO: reconstruct 0x22fe810";
}
// XP2 pending 0x231dea0
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::begin() {
    /* XP2 assembly
    0x231dea0: mov    rax,QWORD PTR [rdi]
    0x231dea3: ret
    */
    throw "TODO: reconstruct 0x231dea0";
}
// XP2 pending 0x231deb0
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::end() {
    /* XP2 assembly
    0x231deb0: mov    rax,QWORD PTR [rdi+0x8]
    0x231deb4: ret
    */
    throw "TODO: reconstruct 0x231deb0";
}
// XP2 pending 0x231f880
const GameCore::Definition::Resource_Harvest * GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x231f880: push   rbp
    0x231f881: push   r15
    0x231f883: push   r14
    0x231f885: push   rbx
    0x231f886: push   rax
    0x231f887: mov    r14d,esi
    0x231f88a: mov    rbp,QWORD PTR [rdi]
    0x231f88d: mov    r15,QWORD PTR [rdi+0x8]
    0x231f891: cmp    rbp,r15
    0x231f894: je     231f8ba
    0x231f896: cs nop WORD PTR [rax+rax*1+0x0]
    0x231f8a0: mov    rbx,QWORD PTR [rbp+0x0]
    0x231f8a4: mov    rdi,rbx
    0x231f8a7: call   1e62500 <GameCore::Definition::Resource_Harvest::GetDatabaseRowId() const@plt>
    0x231f8ac: cmp    eax,r14d
    0x231f8af: je     231f8bc
    0x231f8b1: add    rbp,0x8
    0x231f8b5: cmp    r15,rbp
    0x231f8b8: jne    231f8a0
    0x231f8ba: xor    ebx,ebx
    0x231f8bc: mov    rax,rbx
    0x231f8bf: add    rsp,0x8
    0x231f8c3: pop    rbx
    0x231f8c4: pop    r14
    0x231f8c6: pop    r15
    0x231f8c8: pop    rbp
    0x231f8c9: ret
    */
    throw "TODO: reconstruct 0x231f880";
}
// XP2 pending 0x22fe800
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_Harvest>::size() const {
    /* XP2 assembly
    0x22fe800: mov    rax,QWORD PTR [rdi+0x8]
    0x22fe804: sub    rax,QWORD PTR [rdi]
    0x22fe807: shr    rax,0x3
    0x22fe80b: ret
    */
    throw "TODO: reconstruct 0x22fe800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>
// XP2 pending 0x2247360
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>::DefinitionCollection() {
    /* XP2 assembly
    0x2247360: xorps  xmm0,xmm0
    0x2247363: movups XMMWORD PTR [rdi],xmm0
    0x2247366: mov    QWORD PTR [rdi+0x10],0x0
    0x224736e: ret
    */
    throw "TODO: reconstruct 0x2247360";
}
// XP2 pending 0x2248150
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248150: push   rbx
    0x2248151: mov    rbx,rdi
    0x2248154: call   1f96480 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>::clear()@plt>
    0x2248159: mov    rdi,rbx
    0x224815c: pop    rbx
    0x224815d: jmp    1e8fb50 <std::__1::__vector_base<GameCore::Definition::Resource_SeaLuxury*, std::__1::allocator<GameCore::Definition::Resource_SeaLuxury*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248150";
}
// XP2 pending 0x22a4730
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>::clear() {
    /* XP2 assembly
    0x22a4730: push   r15
    0x22a4732: push   r14
    0x22a4734: push   rbx
    0x22a4735: mov    r14,rdi
    0x22a4738: mov    rbx,QWORD PTR [r14]
    0x22a473b: mov    r15,QWORD PTR [r14+0x8]
    0x22a473f: cmp    rbx,r15
    0x22a4742: je     22a4767
    0x22a4744: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4750: mov    rdi,QWORD PTR [rbx]
    0x22a4753: test   rdi,rdi
    0x22a4756: je     22a475e
    0x22a4758: mov    rax,QWORD PTR [rdi]
    0x22a475b: call   QWORD PTR [rax+0x8]
    0x22a475e: add    rbx,0x8
    0x22a4762: cmp    r15,rbx
    0x22a4765: jne    22a4750
    0x22a4767: mov    rax,QWORD PTR [r14]
    0x22a476a: mov    QWORD PTR [r14+0x8],rax
    0x22a476e: pop    rbx
    0x22a476f: pop    r14
    0x22a4771: pop    r15
    0x22a4773: ret
    */
    throw "TODO: reconstruct 0x22a4730";
}
// XP2 pending 0x22feae0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22feae0: mov    esi,esi
    0x22feae2: jmp    1e2c430 <std::__1::vector<GameCore::Definition::Resource_SeaLuxury*, std::__1::allocator<GameCore::Definition::Resource_SeaLuxury*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22feae0";
}
// XP2 pending 0x22feb10
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>::push_back(GameCore::Definition::Resource_SeaLuxury * value) {
    /* XP2 assembly
    0x22feb10: push   rax
    0x22feb11: mov    QWORD PTR [rsp],rsi
    0x22feb15: mov    rax,QWORD PTR [rdi+0x8]
    0x22feb19: cmp    rax,QWORD PTR [rdi+0x10]
    0x22feb1d: jae    22feb2d
    0x22feb1f: mov    rcx,QWORD PTR [rsp]
    0x22feb23: mov    QWORD PTR [rax],rcx
    0x22feb26: add    QWORD PTR [rdi+0x8],0x8
    0x22feb2b: pop    rax
    0x22feb2c: ret
    0x22feb2d: mov    rsi,rsp
    0x22feb30: call   1e5b150 <void std::__1::vector<GameCore::Definition::Resource_SeaLuxury*, std::__1::allocator<GameCore::Definition::Resource_SeaLuxury*> >::__emplace_back_slow_path<GameCore::Definition::Resource_SeaLuxury*>(GameCore::Definition::Resource_SeaLuxury*&&)@plt>
    0x22feb35: pop    rax
    0x22feb36: ret
    */
    throw "TODO: reconstruct 0x22feb10";
}
// XP2 pending 0x231ded0
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>::begin() {
    /* XP2 assembly
    0x231ded0: mov    rax,QWORD PTR [rdi]
    0x231ded3: ret
    */
    throw "TODO: reconstruct 0x231ded0";
}
// XP2 pending 0x231dee0
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>::end() {
    /* XP2 assembly
    0x231dee0: mov    rax,QWORD PTR [rdi+0x8]
    0x231dee4: ret
    */
    throw "TODO: reconstruct 0x231dee0";
}
// XP2 pending 0x22feb00
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaLuxury>::size() const {
    /* XP2 assembly
    0x22feb00: mov    rax,QWORD PTR [rdi+0x8]
    0x22feb04: sub    rax,QWORD PTR [rdi]
    0x22feb07: shr    rax,0x3
    0x22feb0b: ret
    */
    throw "TODO: reconstruct 0x22feb00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>
// XP2 pending 0x2247370
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>::DefinitionCollection() {
    /* XP2 assembly
    0x2247370: xorps  xmm0,xmm0
    0x2247373: movups XMMWORD PTR [rdi],xmm0
    0x2247376: mov    QWORD PTR [rdi+0x10],0x0
    0x224737e: ret
    */
    throw "TODO: reconstruct 0x2247370";
}
// XP2 pending 0x2248130
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248130: push   rbx
    0x2248131: mov    rbx,rdi
    0x2248134: call   1f6e200 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>::clear()@plt>
    0x2248139: mov    rdi,rbx
    0x224813c: pop    rbx
    0x224813d: jmp    1e0d800 <std::__1::__vector_base<GameCore::Definition::Resource_SeaStrategic*, std::__1::allocator<GameCore::Definition::Resource_SeaStrategic*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248130";
}
// XP2 pending 0x22a47a0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>::clear() {
    /* XP2 assembly
    0x22a47a0: push   r15
    0x22a47a2: push   r14
    0x22a47a4: push   rbx
    0x22a47a5: mov    r14,rdi
    0x22a47a8: mov    rbx,QWORD PTR [r14]
    0x22a47ab: mov    r15,QWORD PTR [r14+0x8]
    0x22a47af: cmp    rbx,r15
    0x22a47b2: je     22a47d7
    0x22a47b4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a47c0: mov    rdi,QWORD PTR [rbx]
    0x22a47c3: test   rdi,rdi
    0x22a47c6: je     22a47ce
    0x22a47c8: mov    rax,QWORD PTR [rdi]
    0x22a47cb: call   QWORD PTR [rax+0x8]
    0x22a47ce: add    rbx,0x8
    0x22a47d2: cmp    r15,rbx
    0x22a47d5: jne    22a47c0
    0x22a47d7: mov    rax,QWORD PTR [r14]
    0x22a47da: mov    QWORD PTR [r14+0x8],rax
    0x22a47de: pop    rbx
    0x22a47df: pop    r14
    0x22a47e1: pop    r15
    0x22a47e3: ret
    */
    throw "TODO: reconstruct 0x22a47a0";
}
// XP2 pending 0x22fede0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22fede0: mov    esi,esi
    0x22fede2: jmp    1f747b0 <std::__1::vector<GameCore::Definition::Resource_SeaStrategic*, std::__1::allocator<GameCore::Definition::Resource_SeaStrategic*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22fede0";
}
// XP2 pending 0x22fee10
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>::push_back(GameCore::Definition::Resource_SeaStrategic * value) {
    /* XP2 assembly
    0x22fee10: push   rax
    0x22fee11: mov    QWORD PTR [rsp],rsi
    0x22fee15: mov    rax,QWORD PTR [rdi+0x8]
    0x22fee19: cmp    rax,QWORD PTR [rdi+0x10]
    0x22fee1d: jae    22fee2d
    0x22fee1f: mov    rcx,QWORD PTR [rsp]
    0x22fee23: mov    QWORD PTR [rax],rcx
    0x22fee26: add    QWORD PTR [rdi+0x8],0x8
    0x22fee2b: pop    rax
    0x22fee2c: ret
    0x22fee2d: mov    rsi,rsp
    0x22fee30: call   1e79830 <void std::__1::vector<GameCore::Definition::Resource_SeaStrategic*, std::__1::allocator<GameCore::Definition::Resource_SeaStrategic*> >::__emplace_back_slow_path<GameCore::Definition::Resource_SeaStrategic*>(GameCore::Definition::Resource_SeaStrategic*&&)@plt>
    0x22fee35: pop    rax
    0x22fee36: ret
    */
    throw "TODO: reconstruct 0x22fee10";
}
// XP2 pending 0x231df00
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>::begin() {
    /* XP2 assembly
    0x231df00: mov    rax,QWORD PTR [rdi]
    0x231df03: ret
    */
    throw "TODO: reconstruct 0x231df00";
}
// XP2 pending 0x231df10
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>::end() {
    /* XP2 assembly
    0x231df10: mov    rax,QWORD PTR [rdi+0x8]
    0x231df14: ret
    */
    throw "TODO: reconstruct 0x231df10";
}
// XP2 pending 0x22fee00
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_SeaStrategic>::size() const {
    /* XP2 assembly
    0x22fee00: mov    rax,QWORD PTR [rdi+0x8]
    0x22fee04: sub    rax,QWORD PTR [rdi]
    0x22fee07: shr    rax,0x3
    0x22fee0b: ret
    */
    throw "TODO: reconstruct 0x22fee00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>
// XP2 pending 0x2247380
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>::DefinitionCollection() {
    /* XP2 assembly
    0x2247380: xorps  xmm0,xmm0
    0x2247383: movups XMMWORD PTR [rdi],xmm0
    0x2247386: mov    QWORD PTR [rdi+0x10],0x0
    0x224738e: ret
    */
    throw "TODO: reconstruct 0x2247380";
}
// XP2 pending 0x2248110
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248110: push   rbx
    0x2248111: mov    rbx,rdi
    0x2248114: call   1e1bf90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>::clear()@plt>
    0x2248119: mov    rdi,rbx
    0x224811c: pop    rbx
    0x224811d: jmp    1f47650 <std::__1::__vector_base<GameCore::Definition::Resource_TradeRouteYield*, std::__1::allocator<GameCore::Definition::Resource_TradeRouteYield*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248110";
}
// XP2 pending 0x22a4810
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>::clear() {
    /* XP2 assembly
    0x22a4810: push   r15
    0x22a4812: push   r14
    0x22a4814: push   rbx
    0x22a4815: mov    r14,rdi
    0x22a4818: mov    rbx,QWORD PTR [r14]
    0x22a481b: mov    r15,QWORD PTR [r14+0x8]
    0x22a481f: cmp    rbx,r15
    0x22a4822: je     22a4847
    0x22a4824: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4830: mov    rdi,QWORD PTR [rbx]
    0x22a4833: test   rdi,rdi
    0x22a4836: je     22a483e
    0x22a4838: mov    rax,QWORD PTR [rdi]
    0x22a483b: call   QWORD PTR [rax+0x8]
    0x22a483e: add    rbx,0x8
    0x22a4842: cmp    r15,rbx
    0x22a4845: jne    22a4830
    0x22a4847: mov    rax,QWORD PTR [r14]
    0x22a484a: mov    QWORD PTR [r14+0x8],rax
    0x22a484e: pop    rbx
    0x22a484f: pop    r14
    0x22a4851: pop    r15
    0x22a4853: ret
    */
    throw "TODO: reconstruct 0x22a4810";
}
// XP2 pending 0x22ff0e0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ff0e0: mov    esi,esi
    0x22ff0e2: jmp    1fa6e20 <std::__1::vector<GameCore::Definition::Resource_TradeRouteYield*, std::__1::allocator<GameCore::Definition::Resource_TradeRouteYield*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22ff0e0";
}
// XP2 pending 0x22ff110
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>::push_back(GameCore::Definition::Resource_TradeRouteYield * value) {
    /* XP2 assembly
    0x22ff110: push   rax
    0x22ff111: mov    QWORD PTR [rsp],rsi
    0x22ff115: mov    rax,QWORD PTR [rdi+0x8]
    0x22ff119: cmp    rax,QWORD PTR [rdi+0x10]
    0x22ff11d: jae    22ff12d
    0x22ff11f: mov    rcx,QWORD PTR [rsp]
    0x22ff123: mov    QWORD PTR [rax],rcx
    0x22ff126: add    QWORD PTR [rdi+0x8],0x8
    0x22ff12b: pop    rax
    0x22ff12c: ret
    0x22ff12d: mov    rsi,rsp
    0x22ff130: call   1f817c0 <void std::__1::vector<GameCore::Definition::Resource_TradeRouteYield*, std::__1::allocator<GameCore::Definition::Resource_TradeRouteYield*> >::__emplace_back_slow_path<GameCore::Definition::Resource_TradeRouteYield*>(GameCore::Definition::Resource_TradeRouteYield*&&)@plt>
    0x22ff135: pop    rax
    0x22ff136: ret
    */
    throw "TODO: reconstruct 0x22ff110";
}
// XP2 pending 0x231df30
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>::begin() {
    /* XP2 assembly
    0x231df30: mov    rax,QWORD PTR [rdi]
    0x231df33: ret
    */
    throw "TODO: reconstruct 0x231df30";
}
// XP2 pending 0x231df40
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>::end() {
    /* XP2 assembly
    0x231df40: mov    rax,QWORD PTR [rdi+0x8]
    0x231df44: ret
    */
    throw "TODO: reconstruct 0x231df40";
}
// XP2 pending 0x231fd50
const GameCore::Definition::Resource_TradeRouteYield * GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x231fd50: push   rbp
    0x231fd51: push   r15
    0x231fd53: push   r14
    0x231fd55: push   rbx
    0x231fd56: push   rax
    0x231fd57: mov    r14d,esi
    0x231fd5a: mov    rbp,QWORD PTR [rdi]
    0x231fd5d: mov    r15,QWORD PTR [rdi+0x8]
    0x231fd61: cmp    rbp,r15
    0x231fd64: je     231fd8a
    0x231fd66: cs nop WORD PTR [rax+rax*1+0x0]
    0x231fd70: mov    rbx,QWORD PTR [rbp+0x0]
    0x231fd74: mov    rdi,rbx
    0x231fd77: call   1f61000 <GameCore::Definition::Resource_TradeRouteYield::GetDatabaseRowId() const@plt>
    0x231fd7c: cmp    eax,r14d
    0x231fd7f: je     231fd8c
    0x231fd81: add    rbp,0x8
    0x231fd85: cmp    r15,rbp
    0x231fd88: jne    231fd70
    0x231fd8a: xor    ebx,ebx
    0x231fd8c: mov    rax,rbx
    0x231fd8f: add    rsp,0x8
    0x231fd93: pop    rbx
    0x231fd94: pop    r14
    0x231fd96: pop    r15
    0x231fd98: pop    rbp
    0x231fd99: ret
    */
    throw "TODO: reconstruct 0x231fd50";
}
// XP2 pending 0x22ff100
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_TradeRouteYield>::size() const {
    /* XP2 assembly
    0x22ff100: mov    rax,QWORD PTR [rdi+0x8]
    0x22ff104: sub    rax,QWORD PTR [rdi]
    0x22ff107: shr    rax,0x3
    0x22ff10b: ret
    */
    throw "TODO: reconstruct 0x22ff100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>
// XP2 pending 0x2247390
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::DefinitionCollection() {
    /* XP2 assembly
    0x2247390: xorps  xmm0,xmm0
    0x2247393: movups XMMWORD PTR [rdi],xmm0
    0x2247396: mov    QWORD PTR [rdi+0x10],0x0
    0x224739e: ret
    */
    throw "TODO: reconstruct 0x2247390";
}
// XP2 pending 0x22480f0
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::~DefinitionCollection() {
    /* XP2 assembly
    0x22480f0: push   rbx
    0x22480f1: mov    rbx,rdi
    0x22480f4: call   1f81850 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::clear()@plt>
    0x22480f9: mov    rdi,rbx
    0x22480fc: pop    rbx
    0x22480fd: jmp    1f1eb50 <std::__1::__vector_base<GameCore::Definition::Resource_ValidFeature*, std::__1::allocator<GameCore::Definition::Resource_ValidFeature*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22480f0";
}
// XP2 pending 0x22a4880
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::clear() {
    /* XP2 assembly
    0x22a4880: push   r15
    0x22a4882: push   r14
    0x22a4884: push   rbx
    0x22a4885: mov    r14,rdi
    0x22a4888: mov    rbx,QWORD PTR [r14]
    0x22a488b: mov    r15,QWORD PTR [r14+0x8]
    0x22a488f: cmp    rbx,r15
    0x22a4892: je     22a48b7
    0x22a4894: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a48a0: mov    rdi,QWORD PTR [rbx]
    0x22a48a3: test   rdi,rdi
    0x22a48a6: je     22a48ae
    0x22a48a8: mov    rax,QWORD PTR [rdi]
    0x22a48ab: call   QWORD PTR [rax+0x8]
    0x22a48ae: add    rbx,0x8
    0x22a48b2: cmp    r15,rbx
    0x22a48b5: jne    22a48a0
    0x22a48b7: mov    rax,QWORD PTR [r14]
    0x22a48ba: mov    QWORD PTR [r14+0x8],rax
    0x22a48be: pop    rbx
    0x22a48bf: pop    r14
    0x22a48c1: pop    r15
    0x22a48c3: ret
    */
    throw "TODO: reconstruct 0x22a4880";
}
// XP2 pending 0x22ff3e0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ff3e0: mov    esi,esi
    0x22ff3e2: jmp    1eee3e0 <std::__1::vector<GameCore::Definition::Resource_ValidFeature*, std::__1::allocator<GameCore::Definition::Resource_ValidFeature*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22ff3e0";
}
// XP2 pending 0x22ff410
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::push_back(GameCore::Definition::Resource_ValidFeature * value) {
    /* XP2 assembly
    0x22ff410: push   rax
    0x22ff411: mov    QWORD PTR [rsp],rsi
    0x22ff415: mov    rax,QWORD PTR [rdi+0x8]
    0x22ff419: cmp    rax,QWORD PTR [rdi+0x10]
    0x22ff41d: jae    22ff42d
    0x22ff41f: mov    rcx,QWORD PTR [rsp]
    0x22ff423: mov    QWORD PTR [rax],rcx
    0x22ff426: add    QWORD PTR [rdi+0x8],0x8
    0x22ff42b: pop    rax
    0x22ff42c: ret
    0x22ff42d: mov    rsi,rsp
    0x22ff430: call   1e8f1b0 <void std::__1::vector<GameCore::Definition::Resource_ValidFeature*, std::__1::allocator<GameCore::Definition::Resource_ValidFeature*> >::__emplace_back_slow_path<GameCore::Definition::Resource_ValidFeature*>(GameCore::Definition::Resource_ValidFeature*&&)@plt>
    0x22ff435: pop    rax
    0x22ff436: ret
    */
    throw "TODO: reconstruct 0x22ff410";
}
// XP2 pending 0x231df60
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::begin() {
    /* XP2 assembly
    0x231df60: mov    rax,QWORD PTR [rdi]
    0x231df63: ret
    */
    throw "TODO: reconstruct 0x231df60";
}
// XP2 pending 0x2d0cc40
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::begin() const {
    /* XP2 assembly
    0x2d0cc40: mov    rax,QWORD PTR [rdi]
    0x2d0cc43: ret
    */
    throw "TODO: reconstruct 0x2d0cc40";
}
// XP2 pending 0x231df70
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::end() {
    /* XP2 assembly
    0x231df70: mov    rax,QWORD PTR [rdi+0x8]
    0x231df74: ret
    */
    throw "TODO: reconstruct 0x231df70";
}
// XP2 pending 0x2d0cc50
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::end() const {
    /* XP2 assembly
    0x2d0cc50: mov    rax,QWORD PTR [rdi+0x8]
    0x2d0cc54: ret
    */
    throw "TODO: reconstruct 0x2d0cc50";
}
// XP2 pending 0x22ff400
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_ValidFeature>::size() const {
    /* XP2 assembly
    0x22ff400: mov    rax,QWORD PTR [rdi+0x8]
    0x22ff404: sub    rax,QWORD PTR [rdi]
    0x22ff407: shr    rax,0x3
    0x22ff40b: ret
    */
    throw "TODO: reconstruct 0x22ff400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>
// XP2 pending 0x22473a0
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::DefinitionCollection() {
    /* XP2 assembly
    0x22473a0: xorps  xmm0,xmm0
    0x22473a3: movups XMMWORD PTR [rdi],xmm0
    0x22473a6: mov    QWORD PTR [rdi+0x10],0x0
    0x22473ae: ret
    */
    throw "TODO: reconstruct 0x22473a0";
}
// XP2 pending 0x22480d0
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::~DefinitionCollection() {
    /* XP2 assembly
    0x22480d0: push   rbx
    0x22480d1: mov    rbx,rdi
    0x22480d4: call   1f217a0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::clear()@plt>
    0x22480d9: mov    rdi,rbx
    0x22480dc: pop    rbx
    0x22480dd: jmp    1e54310 <std::__1::__vector_base<GameCore::Definition::Resource_YieldChange*, std::__1::allocator<GameCore::Definition::Resource_YieldChange*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22480d0";
}
// XP2 pending 0x22a48f0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::clear() {
    /* XP2 assembly
    0x22a48f0: push   r15
    0x22a48f2: push   r14
    0x22a48f4: push   rbx
    0x22a48f5: mov    r14,rdi
    0x22a48f8: mov    rbx,QWORD PTR [r14]
    0x22a48fb: mov    r15,QWORD PTR [r14+0x8]
    0x22a48ff: cmp    rbx,r15
    0x22a4902: je     22a4927
    0x22a4904: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4910: mov    rdi,QWORD PTR [rbx]
    0x22a4913: test   rdi,rdi
    0x22a4916: je     22a491e
    0x22a4918: mov    rax,QWORD PTR [rdi]
    0x22a491b: call   QWORD PTR [rax+0x8]
    0x22a491e: add    rbx,0x8
    0x22a4922: cmp    r15,rbx
    0x22a4925: jne    22a4910
    0x22a4927: mov    rax,QWORD PTR [r14]
    0x22a492a: mov    QWORD PTR [r14+0x8],rax
    0x22a492e: pop    rbx
    0x22a492f: pop    r14
    0x22a4931: pop    r15
    0x22a4933: ret
    */
    throw "TODO: reconstruct 0x22a48f0";
}
// XP2 pending 0x22ff6e0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ff6e0: mov    esi,esi
    0x22ff6e2: jmp    1e9c5b0 <std::__1::vector<GameCore::Definition::Resource_YieldChange*, std::__1::allocator<GameCore::Definition::Resource_YieldChange*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22ff6e0";
}
// XP2 pending 0x22ff710
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::push_back(GameCore::Definition::Resource_YieldChange * value) {
    /* XP2 assembly
    0x22ff710: push   rax
    0x22ff711: mov    QWORD PTR [rsp],rsi
    0x22ff715: mov    rax,QWORD PTR [rdi+0x8]
    0x22ff719: cmp    rax,QWORD PTR [rdi+0x10]
    0x22ff71d: jae    22ff72d
    0x22ff71f: mov    rcx,QWORD PTR [rsp]
    0x22ff723: mov    QWORD PTR [rax],rcx
    0x22ff726: add    QWORD PTR [rdi+0x8],0x8
    0x22ff72b: pop    rax
    0x22ff72c: ret
    0x22ff72d: mov    rsi,rsp
    0x22ff730: call   1e89340 <void std::__1::vector<GameCore::Definition::Resource_YieldChange*, std::__1::allocator<GameCore::Definition::Resource_YieldChange*> >::__emplace_back_slow_path<GameCore::Definition::Resource_YieldChange*>(GameCore::Definition::Resource_YieldChange*&&)@plt>
    0x22ff735: pop    rax
    0x22ff736: ret
    */
    throw "TODO: reconstruct 0x22ff710";
}
// XP2 pending 0x231df90
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::begin() {
    /* XP2 assembly
    0x231df90: mov    rax,QWORD PTR [rdi]
    0x231df93: ret
    */
    throw "TODO: reconstruct 0x231df90";
}
// XP2 pending 0x231dfa0
GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::end() {
    /* XP2 assembly
    0x231dfa0: mov    rax,QWORD PTR [rdi+0x8]
    0x231dfa4: ret
    */
    throw "TODO: reconstruct 0x231dfa0";
}
// XP2 pending 0x2320100
const GameCore::Definition::Resource_YieldChange * GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2320100: push   rbp
    0x2320101: push   r15
    0x2320103: push   r14
    0x2320105: push   rbx
    0x2320106: push   rax
    0x2320107: mov    r14d,esi
    0x232010a: mov    rbp,QWORD PTR [rdi]
    0x232010d: mov    r15,QWORD PTR [rdi+0x8]
    0x2320111: cmp    rbp,r15
    0x2320114: je     232013a
    0x2320116: cs nop WORD PTR [rax+rax*1+0x0]
    0x2320120: mov    rbx,QWORD PTR [rbp+0x0]
    0x2320124: mov    rdi,rbx
    0x2320127: call   1eedb40 <GameCore::Definition::Resource_YieldChange::GetDatabaseRowId() const@plt>
    0x232012c: cmp    eax,r14d
    0x232012f: je     232013c
    0x2320131: add    rbp,0x8
    0x2320135: cmp    r15,rbp
    0x2320138: jne    2320120
    0x232013a: xor    ebx,ebx
    0x232013c: mov    rax,rbx
    0x232013f: add    rsp,0x8
    0x2320143: pop    rbx
    0x2320144: pop    r14
    0x2320146: pop    r15
    0x2320148: pop    rbp
    0x2320149: ret
    */
    throw "TODO: reconstruct 0x2320100";
}
// XP2 pending 0x22ff700
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::Resource_YieldChange>::size() const {
    /* XP2 assembly
    0x22ff700: mov    rax,QWORD PTR [rdi+0x8]
    0x22ff704: sub    rax,QWORD PTR [rdi]
    0x22ff707: shr    rax,0x3
    0x22ff70b: ret
    */
    throw "TODO: reconstruct 0x22ff700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>
// XP2 pending 0x22473e0
GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::DefinitionCollection() {
    /* XP2 assembly
    0x22473e0: xorps  xmm0,xmm0
    0x22473e3: movups XMMWORD PTR [rdi],xmm0
    0x22473e6: mov    QWORD PTR [rdi+0x10],0x0
    0x22473ee: ret
    */
    throw "TODO: reconstruct 0x22473e0";
}
// XP2 pending 0x2248050
GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248050: push   rbx
    0x2248051: mov    rbx,rdi
    0x2248054: call   1eeaba0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::clear()@plt>
    0x2248059: mov    rdi,rbx
    0x224805c: pop    rbx
    0x224805d: jmp    1f5b280 <std::__1::__vector_base<GameCore::Definition::Route_ResourceCost*, std::__1::allocator<GameCore::Definition::Route_ResourceCost*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248050";
}
// XP2 pending 0x22a4ab0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::clear() {
    /* XP2 assembly
    0x22a4ab0: push   r15
    0x22a4ab2: push   r14
    0x22a4ab4: push   rbx
    0x22a4ab5: mov    r14,rdi
    0x22a4ab8: mov    rbx,QWORD PTR [r14]
    0x22a4abb: mov    r15,QWORD PTR [r14+0x8]
    0x22a4abf: cmp    rbx,r15
    0x22a4ac2: je     22a4ae7
    0x22a4ac4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4ad0: mov    rdi,QWORD PTR [rbx]
    0x22a4ad3: test   rdi,rdi
    0x22a4ad6: je     22a4ade
    0x22a4ad8: mov    rax,QWORD PTR [rdi]
    0x22a4adb: call   QWORD PTR [rax+0x8]
    0x22a4ade: add    rbx,0x8
    0x22a4ae2: cmp    r15,rbx
    0x22a4ae5: jne    22a4ad0
    0x22a4ae7: mov    rax,QWORD PTR [r14]
    0x22a4aea: mov    QWORD PTR [r14+0x8],rax
    0x22a4aee: pop    rbx
    0x22a4aef: pop    r14
    0x22a4af1: pop    r15
    0x22a4af3: ret
    */
    throw "TODO: reconstruct 0x22a4ab0";
}
// XP2 pending 0x2301270
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2301270: mov    esi,esi
    0x2301272: jmp    1ebe480 <std::__1::vector<GameCore::Definition::Route_ResourceCost*, std::__1::allocator<GameCore::Definition::Route_ResourceCost*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2301270";
}
// XP2 pending 0x23012a0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::push_back(GameCore::Definition::Route_ResourceCost * value) {
    /* XP2 assembly
    0x23012a0: push   rax
    0x23012a1: mov    QWORD PTR [rsp],rsi
    0x23012a5: mov    rax,QWORD PTR [rdi+0x8]
    0x23012a9: cmp    rax,QWORD PTR [rdi+0x10]
    0x23012ad: jae    23012bd
    0x23012af: mov    rcx,QWORD PTR [rsp]
    0x23012b3: mov    QWORD PTR [rax],rcx
    0x23012b6: add    QWORD PTR [rdi+0x8],0x8
    0x23012bb: pop    rax
    0x23012bc: ret
    0x23012bd: mov    rsi,rsp
    0x23012c0: call   1e7f6f0 <void std::__1::vector<GameCore::Definition::Route_ResourceCost*, std::__1::allocator<GameCore::Definition::Route_ResourceCost*> >::__emplace_back_slow_path<GameCore::Definition::Route_ResourceCost*>(GameCore::Definition::Route_ResourceCost*&&)@plt>
    0x23012c5: pop    rax
    0x23012c6: ret
    */
    throw "TODO: reconstruct 0x23012a0";
}
// XP2 pending 0x231e0e0
GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::begin() {
    /* XP2 assembly
    0x231e0e0: mov    rax,QWORD PTR [rdi]
    0x231e0e3: ret
    */
    throw "TODO: reconstruct 0x231e0e0";
}
// XP2 pending 0x2dc5d50
GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::begin() const {
    /* XP2 assembly
    0x2dc5d50: mov    rax,QWORD PTR [rdi]
    0x2dc5d53: ret
    */
    throw "TODO: reconstruct 0x2dc5d50";
}
// XP2 pending 0x231e0f0
GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::end() {
    /* XP2 assembly
    0x231e0f0: mov    rax,QWORD PTR [rdi+0x8]
    0x231e0f4: ret
    */
    throw "TODO: reconstruct 0x231e0f0";
}
// XP2 pending 0x2dc5d60
GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::end() const {
    /* XP2 assembly
    0x2dc5d60: mov    rax,QWORD PTR [rdi+0x8]
    0x2dc5d64: ret
    */
    throw "TODO: reconstruct 0x2dc5d60";
}
// XP2 pending 0x2301290
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ResourceCost>::size() const {
    /* XP2 assembly
    0x2301290: mov    rax,QWORD PTR [rdi+0x8]
    0x2301294: sub    rax,QWORD PTR [rdi]
    0x2301297: shr    rax,0x3
    0x230129b: ret
    */
    throw "TODO: reconstruct 0x2301290";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>
// XP2 pending 0x22473f0
GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::DefinitionCollection() {
    /* XP2 assembly
    0x22473f0: xorps  xmm0,xmm0
    0x22473f3: movups XMMWORD PTR [rdi],xmm0
    0x22473f6: mov    QWORD PTR [rdi+0x10],0x0
    0x22473fe: ret
    */
    throw "TODO: reconstruct 0x22473f0";
}
// XP2 pending 0x2248030
GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::~DefinitionCollection() {
    /* XP2 assembly
    0x2248030: push   rbx
    0x2248031: mov    rbx,rdi
    0x2248034: call   1f6cc30 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::clear()@plt>
    0x2248039: mov    rdi,rbx
    0x224803c: pop    rbx
    0x224803d: jmp    1f76410 <std::__1::__vector_base<GameCore::Definition::Route_ValidBuildUnit*, std::__1::allocator<GameCore::Definition::Route_ValidBuildUnit*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248030";
}
// XP2 pending 0x22a4b20
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::clear() {
    /* XP2 assembly
    0x22a4b20: push   r15
    0x22a4b22: push   r14
    0x22a4b24: push   rbx
    0x22a4b25: mov    r14,rdi
    0x22a4b28: mov    rbx,QWORD PTR [r14]
    0x22a4b2b: mov    r15,QWORD PTR [r14+0x8]
    0x22a4b2f: cmp    rbx,r15
    0x22a4b32: je     22a4b57
    0x22a4b34: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4b40: mov    rdi,QWORD PTR [rbx]
    0x22a4b43: test   rdi,rdi
    0x22a4b46: je     22a4b4e
    0x22a4b48: mov    rax,QWORD PTR [rdi]
    0x22a4b4b: call   QWORD PTR [rax+0x8]
    0x22a4b4e: add    rbx,0x8
    0x22a4b52: cmp    r15,rbx
    0x22a4b55: jne    22a4b40
    0x22a4b57: mov    rax,QWORD PTR [r14]
    0x22a4b5a: mov    QWORD PTR [r14+0x8],rax
    0x22a4b5e: pop    rbx
    0x22a4b5f: pop    r14
    0x22a4b61: pop    r15
    0x22a4b63: ret
    */
    throw "TODO: reconstruct 0x22a4b20";
}
// XP2 pending 0x2301570
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2301570: mov    esi,esi
    0x2301572: jmp    1f51140 <std::__1::vector<GameCore::Definition::Route_ValidBuildUnit*, std::__1::allocator<GameCore::Definition::Route_ValidBuildUnit*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2301570";
}
// XP2 pending 0x23015a0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::push_back(GameCore::Definition::Route_ValidBuildUnit * value) {
    /* XP2 assembly
    0x23015a0: push   rax
    0x23015a1: mov    QWORD PTR [rsp],rsi
    0x23015a5: mov    rax,QWORD PTR [rdi+0x8]
    0x23015a9: cmp    rax,QWORD PTR [rdi+0x10]
    0x23015ad: jae    23015bd
    0x23015af: mov    rcx,QWORD PTR [rsp]
    0x23015b3: mov    QWORD PTR [rax],rcx
    0x23015b6: add    QWORD PTR [rdi+0x8],0x8
    0x23015bb: pop    rax
    0x23015bc: ret
    0x23015bd: mov    rsi,rsp
    0x23015c0: call   1fa3fb0 <void std::__1::vector<GameCore::Definition::Route_ValidBuildUnit*, std::__1::allocator<GameCore::Definition::Route_ValidBuildUnit*> >::__emplace_back_slow_path<GameCore::Definition::Route_ValidBuildUnit*>(GameCore::Definition::Route_ValidBuildUnit*&&)@plt>
    0x23015c5: pop    rax
    0x23015c6: ret
    */
    throw "TODO: reconstruct 0x23015a0";
}
// XP2 pending 0x231e110
GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::begin() {
    /* XP2 assembly
    0x231e110: mov    rax,QWORD PTR [rdi]
    0x231e113: ret
    */
    throw "TODO: reconstruct 0x231e110";
}
// XP2 pending 0x2d99290
GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::begin() const {
    /* XP2 assembly
    0x2d99290: mov    rax,QWORD PTR [rdi]
    0x2d99293: ret
    */
    throw "TODO: reconstruct 0x2d99290";
}
// XP2 pending 0x231e120
GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::end() {
    /* XP2 assembly
    0x231e120: mov    rax,QWORD PTR [rdi+0x8]
    0x231e124: ret
    */
    throw "TODO: reconstruct 0x231e120";
}
// XP2 pending 0x2d992a0
GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::end() const {
    /* XP2 assembly
    0x2d992a0: mov    rax,QWORD PTR [rdi+0x8]
    0x2d992a4: ret
    */
    throw "TODO: reconstruct 0x2d992a0";
}
// XP2 pending 0x2320630
const GameCore::Definition::Route_ValidBuildUnit * GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2320630: push   rbp
    0x2320631: push   r15
    0x2320633: push   r14
    0x2320635: push   rbx
    0x2320636: push   rax
    0x2320637: mov    r14d,esi
    0x232063a: mov    rbp,QWORD PTR [rdi]
    0x232063d: mov    r15,QWORD PTR [rdi+0x8]
    0x2320641: cmp    rbp,r15
    0x2320644: je     232066a
    0x2320646: cs nop WORD PTR [rax+rax*1+0x0]
    0x2320650: mov    rbx,QWORD PTR [rbp+0x0]
    0x2320654: mov    rdi,rbx
    0x2320657: call   1f28bc0 <GameCore::Definition::Route_ValidBuildUnit::GetDatabaseRowId() const@plt>
    0x232065c: cmp    eax,r14d
    0x232065f: je     232066c
    0x2320661: add    rbp,0x8
    0x2320665: cmp    r15,rbp
    0x2320668: jne    2320650
    0x232066a: xor    ebx,ebx
    0x232066c: mov    rax,rbx
    0x232066f: add    rsp,0x8
    0x2320673: pop    rbx
    0x2320674: pop    r14
    0x2320676: pop    r15
    0x2320678: pop    rbp
    0x2320679: ret
    */
    throw "TODO: reconstruct 0x2320630";
}
// XP2 pending 0x2301590
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::Route_ValidBuildUnit>::size() const {
    /* XP2 assembly
    0x2301590: mov    rax,QWORD PTR [rdi+0x8]
    0x2301594: sub    rax,QWORD PTR [rdi]
    0x2301597: shr    rax,0x3
    0x230159b: ret
    */
    throw "TODO: reconstruct 0x2301590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>
// XP2 pending 0x2247420
GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>::DefinitionCollection() {
    /* XP2 assembly
    0x2247420: xorps  xmm0,xmm0
    0x2247423: movups XMMWORD PTR [rdi],xmm0
    0x2247426: mov    QWORD PTR [rdi+0x10],0x0
    0x224742e: ret
    */
    throw "TODO: reconstruct 0x2247420";
}
// XP2 pending 0x2247fd0
GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247fd0: push   rbx
    0x2247fd1: mov    rbx,rdi
    0x2247fd4: call   1e0f380 <GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>::clear()@plt>
    0x2247fd9: mov    rdi,rbx
    0x2247fdc: pop    rbx
    0x2247fdd: jmp    1e4f850 <std::__1::__vector_base<GameCore::Definition::ScenarioSpecificCommand*, std::__1::allocator<GameCore::Definition::ScenarioSpecificCommand*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247fd0";
}
// XP2 pending 0x22a4c70
void GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>::clear() {
    /* XP2 assembly
    0x22a4c70: push   r15
    0x22a4c72: push   r14
    0x22a4c74: push   rbx
    0x22a4c75: mov    r14,rdi
    0x22a4c78: mov    rbx,QWORD PTR [r14]
    0x22a4c7b: mov    r15,QWORD PTR [r14+0x8]
    0x22a4c7f: cmp    rbx,r15
    0x22a4c82: je     22a4ca7
    0x22a4c84: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4c90: mov    rdi,QWORD PTR [rbx]
    0x22a4c93: test   rdi,rdi
    0x22a4c96: je     22a4c9e
    0x22a4c98: mov    rax,QWORD PTR [rdi]
    0x22a4c9b: call   QWORD PTR [rax+0x8]
    0x22a4c9e: add    rbx,0x8
    0x22a4ca2: cmp    r15,rbx
    0x22a4ca5: jne    22a4c90
    0x22a4ca7: mov    rax,QWORD PTR [r14]
    0x22a4caa: mov    QWORD PTR [r14+0x8],rax
    0x22a4cae: pop    rbx
    0x22a4caf: pop    r14
    0x22a4cb1: pop    r15
    0x22a4cb3: ret
    */
    throw "TODO: reconstruct 0x22a4c70";
}
// XP2 pending 0x23028c0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>::reserve(uint32_t count) {
    /* XP2 assembly
    0x23028c0: mov    esi,esi
    0x23028c2: jmp    1e758e0 <std::__1::vector<GameCore::Definition::ScenarioSpecificCommand*, std::__1::allocator<GameCore::Definition::ScenarioSpecificCommand*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x23028c0";
}
// XP2 pending 0x23028f0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>::push_back(GameCore::Definition::ScenarioSpecificCommand * value) {
    /* XP2 assembly
    0x23028f0: push   rax
    0x23028f1: mov    QWORD PTR [rsp],rsi
    0x23028f5: mov    rax,QWORD PTR [rdi+0x8]
    0x23028f9: cmp    rax,QWORD PTR [rdi+0x10]
    0x23028fd: jae    230290d
    0x23028ff: mov    rcx,QWORD PTR [rsp]
    0x2302903: mov    QWORD PTR [rax],rcx
    0x2302906: add    QWORD PTR [rdi+0x8],0x8
    0x230290b: pop    rax
    0x230290c: ret
    0x230290d: mov    rsi,rsp
    0x2302910: call   1e266f0 <void std::__1::vector<GameCore::Definition::ScenarioSpecificCommand*, std::__1::allocator<GameCore::Definition::ScenarioSpecificCommand*> >::__emplace_back_slow_path<GameCore::Definition::ScenarioSpecificCommand*>(GameCore::Definition::ScenarioSpecificCommand*&&)@plt>
    0x2302915: pop    rax
    0x2302916: ret
    */
    throw "TODO: reconstruct 0x23028f0";
}
// XP2 pending 0x231e200
GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>::begin() {
    /* XP2 assembly
    0x231e200: mov    rax,QWORD PTR [rdi]
    0x231e203: ret
    */
    throw "TODO: reconstruct 0x231e200";
}
// XP2 pending 0x231e210
GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>::end() {
    /* XP2 assembly
    0x231e210: mov    rax,QWORD PTR [rdi+0x8]
    0x231e214: ret
    */
    throw "TODO: reconstruct 0x231e210";
}
// XP2 pending 0x23028e0
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::ScenarioSpecificCommand>::size() const {
    /* XP2 assembly
    0x23028e0: mov    rax,QWORD PTR [rdi+0x8]
    0x23028e4: sub    rax,QWORD PTR [rdi]
    0x23028e7: shr    rax,0x3
    0x23028eb: ret
    */
    throw "TODO: reconstruct 0x23028e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>
// XP2 pending 0x2247480
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::DefinitionCollection() {
    /* XP2 assembly
    0x2247480: xorps  xmm0,xmm0
    0x2247483: movups XMMWORD PTR [rdi],xmm0
    0x2247486: mov    QWORD PTR [rdi+0x10],0x0
    0x224748e: ret
    */
    throw "TODO: reconstruct 0x2247480";
}
// XP2 pending 0x2247f10
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247f10: push   rbx
    0x2247f11: mov    rbx,rdi
    0x2247f14: call   1ed5bc0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::clear()@plt>
    0x2247f19: mov    rdi,rbx
    0x2247f1c: pop    rbx
    0x2247f1d: jmp    1f9a160 <std::__1::__vector_base<GameCore::Definition::StartBiasFeature*, std::__1::allocator<GameCore::Definition::StartBiasFeature*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247f10";
}
// XP2 pending 0x22a4f10
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::clear() {
    /* XP2 assembly
    0x22a4f10: push   r15
    0x22a4f12: push   r14
    0x22a4f14: push   rbx
    0x22a4f15: mov    r14,rdi
    0x22a4f18: mov    rbx,QWORD PTR [r14]
    0x22a4f1b: mov    r15,QWORD PTR [r14+0x8]
    0x22a4f1f: cmp    rbx,r15
    0x22a4f22: je     22a4f47
    0x22a4f24: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4f30: mov    rdi,QWORD PTR [rbx]
    0x22a4f33: test   rdi,rdi
    0x22a4f36: je     22a4f3e
    0x22a4f38: mov    rax,QWORD PTR [rdi]
    0x22a4f3b: call   QWORD PTR [rax+0x8]
    0x22a4f3e: add    rbx,0x8
    0x22a4f42: cmp    r15,rbx
    0x22a4f45: jne    22a4f30
    0x22a4f47: mov    rax,QWORD PTR [r14]
    0x22a4f4a: mov    QWORD PTR [r14+0x8],rax
    0x22a4f4e: pop    rbx
    0x22a4f4f: pop    r14
    0x22a4f51: pop    r15
    0x22a4f53: ret
    */
    throw "TODO: reconstruct 0x22a4f10";
}
// XP2 pending 0x2305490
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2305490: mov    esi,esi
    0x2305492: jmp    1e50220 <std::__1::vector<GameCore::Definition::StartBiasFeature*, std::__1::allocator<GameCore::Definition::StartBiasFeature*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2305490";
}
// XP2 pending 0x23054c0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::push_back(GameCore::Definition::StartBiasFeature * value) {
    /* XP2 assembly
    0x23054c0: push   rax
    0x23054c1: mov    QWORD PTR [rsp],rsi
    0x23054c5: mov    rax,QWORD PTR [rdi+0x8]
    0x23054c9: cmp    rax,QWORD PTR [rdi+0x10]
    0x23054cd: jae    23054dd
    0x23054cf: mov    rcx,QWORD PTR [rsp]
    0x23054d3: mov    QWORD PTR [rax],rcx
    0x23054d6: add    QWORD PTR [rdi+0x8],0x8
    0x23054db: pop    rax
    0x23054dc: ret
    0x23054dd: mov    rsi,rsp
    0x23054e0: call   1f9db50 <void std::__1::vector<GameCore::Definition::StartBiasFeature*, std::__1::allocator<GameCore::Definition::StartBiasFeature*> >::__emplace_back_slow_path<GameCore::Definition::StartBiasFeature*>(GameCore::Definition::StartBiasFeature*&&)@plt>
    0x23054e5: pop    rax
    0x23054e6: ret
    */
    throw "TODO: reconstruct 0x23054c0";
}
// XP2 pending 0x231e430
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::begin() {
    /* XP2 assembly
    0x231e430: mov    rax,QWORD PTR [rdi]
    0x231e433: ret
    */
    throw "TODO: reconstruct 0x231e430";
}
// XP2 pending 0x231e440
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::end() {
    /* XP2 assembly
    0x231e440: mov    rax,QWORD PTR [rdi+0x8]
    0x231e444: ret
    */
    throw "TODO: reconstruct 0x231e440";
}
// XP2 pending 0x228a190
const GameCore::Definition::StartBiasFeature * GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228a190: push   rbp
    0x228a191: push   r15
    0x228a193: push   r14
    0x228a195: push   rbx
    0x228a196: push   rax
    0x228a197: mov    r14d,esi
    0x228a19a: mov    rbp,QWORD PTR [rdi]
    0x228a19d: mov    r15,QWORD PTR [rdi+0x8]
    0x228a1a1: cmp    rbp,r15
    0x228a1a4: je     228a1ca
    0x228a1a6: cs nop WORD PTR [rax+rax*1+0x0]
    0x228a1b0: mov    rbx,QWORD PTR [rbp+0x0]
    0x228a1b4: mov    rdi,rbx
    0x228a1b7: call   1f62ab0 <GameCore::Definition::StartBiasFeature::GetDatabaseRowId() const@plt>
    0x228a1bc: cmp    eax,r14d
    0x228a1bf: je     228a1cc
    0x228a1c1: add    rbp,0x8
    0x228a1c5: cmp    r15,rbp
    0x228a1c8: jne    228a1b0
    0x228a1ca: xor    ebx,ebx
    0x228a1cc: mov    rax,rbx
    0x228a1cf: add    rsp,0x8
    0x228a1d3: pop    rbx
    0x228a1d4: pop    r14
    0x228a1d6: pop    r15
    0x228a1d8: pop    rbp
    0x228a1d9: ret
    */
    throw "TODO: reconstruct 0x228a190";
}
// XP2 pending 0x23054b0
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasFeature>::size() const {
    /* XP2 assembly
    0x23054b0: mov    rax,QWORD PTR [rdi+0x8]
    0x23054b4: sub    rax,QWORD PTR [rdi]
    0x23054b7: shr    rax,0x3
    0x23054bb: ret
    */
    throw "TODO: reconstruct 0x23054b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>
// XP2 pending 0x2247490
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::DefinitionCollection() {
    /* XP2 assembly
    0x2247490: xorps  xmm0,xmm0
    0x2247493: movups XMMWORD PTR [rdi],xmm0
    0x2247496: mov    QWORD PTR [rdi+0x10],0x0
    0x224749e: ret
    */
    throw "TODO: reconstruct 0x2247490";
}
// XP2 pending 0x2247ef0
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247ef0: push   rbx
    0x2247ef1: mov    rbx,rdi
    0x2247ef4: call   1e2e440 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::clear()@plt>
    0x2247ef9: mov    rdi,rbx
    0x2247efc: pop    rbx
    0x2247efd: jmp    1eb2810 <std::__1::__vector_base<GameCore::Definition::StartBiasResource*, std::__1::allocator<GameCore::Definition::StartBiasResource*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247ef0";
}
// XP2 pending 0x22a4f80
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::clear() {
    /* XP2 assembly
    0x22a4f80: push   r15
    0x22a4f82: push   r14
    0x22a4f84: push   rbx
    0x22a4f85: mov    r14,rdi
    0x22a4f88: mov    rbx,QWORD PTR [r14]
    0x22a4f8b: mov    r15,QWORD PTR [r14+0x8]
    0x22a4f8f: cmp    rbx,r15
    0x22a4f92: je     22a4fb7
    0x22a4f94: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4fa0: mov    rdi,QWORD PTR [rbx]
    0x22a4fa3: test   rdi,rdi
    0x22a4fa6: je     22a4fae
    0x22a4fa8: mov    rax,QWORD PTR [rdi]
    0x22a4fab: call   QWORD PTR [rax+0x8]
    0x22a4fae: add    rbx,0x8
    0x22a4fb2: cmp    r15,rbx
    0x22a4fb5: jne    22a4fa0
    0x22a4fb7: mov    rax,QWORD PTR [r14]
    0x22a4fba: mov    QWORD PTR [r14+0x8],rax
    0x22a4fbe: pop    rbx
    0x22a4fbf: pop    r14
    0x22a4fc1: pop    r15
    0x22a4fc3: ret
    */
    throw "TODO: reconstruct 0x22a4f80";
}
// XP2 pending 0x2305790
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2305790: mov    esi,esi
    0x2305792: jmp    1f51000 <std::__1::vector<GameCore::Definition::StartBiasResource*, std::__1::allocator<GameCore::Definition::StartBiasResource*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2305790";
}
// XP2 pending 0x23057c0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::push_back(GameCore::Definition::StartBiasResource * value) {
    /* XP2 assembly
    0x23057c0: push   rax
    0x23057c1: mov    QWORD PTR [rsp],rsi
    0x23057c5: mov    rax,QWORD PTR [rdi+0x8]
    0x23057c9: cmp    rax,QWORD PTR [rdi+0x10]
    0x23057cd: jae    23057dd
    0x23057cf: mov    rcx,QWORD PTR [rsp]
    0x23057d3: mov    QWORD PTR [rax],rcx
    0x23057d6: add    QWORD PTR [rdi+0x8],0x8
    0x23057db: pop    rax
    0x23057dc: ret
    0x23057dd: mov    rsi,rsp
    0x23057e0: call   1eb1370 <void std::__1::vector<GameCore::Definition::StartBiasResource*, std::__1::allocator<GameCore::Definition::StartBiasResource*> >::__emplace_back_slow_path<GameCore::Definition::StartBiasResource*>(GameCore::Definition::StartBiasResource*&&)@plt>
    0x23057e5: pop    rax
    0x23057e6: ret
    */
    throw "TODO: reconstruct 0x23057c0";
}
// XP2 pending 0x231e460
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::begin() {
    /* XP2 assembly
    0x231e460: mov    rax,QWORD PTR [rdi]
    0x231e463: ret
    */
    throw "TODO: reconstruct 0x231e460";
}
// XP2 pending 0x231e470
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::end() {
    /* XP2 assembly
    0x231e470: mov    rax,QWORD PTR [rdi+0x8]
    0x231e474: ret
    */
    throw "TODO: reconstruct 0x231e470";
}
// XP2 pending 0x228a510
const GameCore::Definition::StartBiasResource * GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228a510: push   rbp
    0x228a511: push   r15
    0x228a513: push   r14
    0x228a515: push   rbx
    0x228a516: push   rax
    0x228a517: mov    r14d,esi
    0x228a51a: mov    rbp,QWORD PTR [rdi]
    0x228a51d: mov    r15,QWORD PTR [rdi+0x8]
    0x228a521: cmp    rbp,r15
    0x228a524: je     228a54a
    0x228a526: cs nop WORD PTR [rax+rax*1+0x0]
    0x228a530: mov    rbx,QWORD PTR [rbp+0x0]
    0x228a534: mov    rdi,rbx
    0x228a537: call   1e531f0 <GameCore::Definition::StartBiasResource::GetDatabaseRowId() const@plt>
    0x228a53c: cmp    eax,r14d
    0x228a53f: je     228a54c
    0x228a541: add    rbp,0x8
    0x228a545: cmp    r15,rbp
    0x228a548: jne    228a530
    0x228a54a: xor    ebx,ebx
    0x228a54c: mov    rax,rbx
    0x228a54f: add    rsp,0x8
    0x228a553: pop    rbx
    0x228a554: pop    r14
    0x228a556: pop    r15
    0x228a558: pop    rbp
    0x228a559: ret
    */
    throw "TODO: reconstruct 0x228a510";
}
// XP2 pending 0x23057b0
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasResource>::size() const {
    /* XP2 assembly
    0x23057b0: mov    rax,QWORD PTR [rdi+0x8]
    0x23057b4: sub    rax,QWORD PTR [rdi]
    0x23057b7: shr    rax,0x3
    0x23057bb: ret
    */
    throw "TODO: reconstruct 0x23057b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>
// XP2 pending 0x22474b0
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::DefinitionCollection() {
    /* XP2 assembly
    0x22474b0: xorps  xmm0,xmm0
    0x22474b3: movups XMMWORD PTR [rdi],xmm0
    0x22474b6: mov    QWORD PTR [rdi+0x10],0x0
    0x22474be: ret
    */
    throw "TODO: reconstruct 0x22474b0";
}
// XP2 pending 0x2247eb0
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247eb0: push   rbx
    0x2247eb1: mov    rbx,rdi
    0x2247eb4: call   1e1cf90 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::clear()@plt>
    0x2247eb9: mov    rdi,rbx
    0x2247ebc: pop    rbx
    0x2247ebd: jmp    1eb89d0 <std::__1::__vector_base<GameCore::Definition::StartBiasTerrain*, std::__1::allocator<GameCore::Definition::StartBiasTerrain*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247eb0";
}
// XP2 pending 0x22a5060
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::clear() {
    /* XP2 assembly
    0x22a5060: push   r15
    0x22a5062: push   r14
    0x22a5064: push   rbx
    0x22a5065: mov    r14,rdi
    0x22a5068: mov    rbx,QWORD PTR [r14]
    0x22a506b: mov    r15,QWORD PTR [r14+0x8]
    0x22a506f: cmp    rbx,r15
    0x22a5072: je     22a5097
    0x22a5074: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5080: mov    rdi,QWORD PTR [rbx]
    0x22a5083: test   rdi,rdi
    0x22a5086: je     22a508e
    0x22a5088: mov    rax,QWORD PTR [rdi]
    0x22a508b: call   QWORD PTR [rax+0x8]
    0x22a508e: add    rbx,0x8
    0x22a5092: cmp    r15,rbx
    0x22a5095: jne    22a5080
    0x22a5097: mov    rax,QWORD PTR [r14]
    0x22a509a: mov    QWORD PTR [r14+0x8],rax
    0x22a509e: pop    rbx
    0x22a509f: pop    r14
    0x22a50a1: pop    r15
    0x22a50a3: ret
    */
    throw "TODO: reconstruct 0x22a5060";
}
// XP2 pending 0x23062c0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::reserve(uint32_t count) {
    /* XP2 assembly
    0x23062c0: mov    esi,esi
    0x23062c2: jmp    1e6b450 <std::__1::vector<GameCore::Definition::StartBiasTerrain*, std::__1::allocator<GameCore::Definition::StartBiasTerrain*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x23062c0";
}
// XP2 pending 0x23062f0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::push_back(GameCore::Definition::StartBiasTerrain * value) {
    /* XP2 assembly
    0x23062f0: push   rax
    0x23062f1: mov    QWORD PTR [rsp],rsi
    0x23062f5: mov    rax,QWORD PTR [rdi+0x8]
    0x23062f9: cmp    rax,QWORD PTR [rdi+0x10]
    0x23062fd: jae    230630d
    0x23062ff: mov    rcx,QWORD PTR [rsp]
    0x2306303: mov    QWORD PTR [rax],rcx
    0x2306306: add    QWORD PTR [rdi+0x8],0x8
    0x230630b: pop    rax
    0x230630c: ret
    0x230630d: mov    rsi,rsp
    0x2306310: call   1ed5cb0 <void std::__1::vector<GameCore::Definition::StartBiasTerrain*, std::__1::allocator<GameCore::Definition::StartBiasTerrain*> >::__emplace_back_slow_path<GameCore::Definition::StartBiasTerrain*>(GameCore::Definition::StartBiasTerrain*&&)@plt>
    0x2306315: pop    rax
    0x2306316: ret
    */
    throw "TODO: reconstruct 0x23062f0";
}
// XP2 pending 0x231e4f0
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::begin() {
    /* XP2 assembly
    0x231e4f0: mov    rax,QWORD PTR [rdi]
    0x231e4f3: ret
    */
    throw "TODO: reconstruct 0x231e4f0";
}
// XP2 pending 0x231e500
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::end() {
    /* XP2 assembly
    0x231e500: mov    rax,QWORD PTR [rdi+0x8]
    0x231e504: ret
    */
    throw "TODO: reconstruct 0x231e500";
}
// XP2 pending 0x228ac10
const GameCore::Definition::StartBiasTerrain * GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228ac10: push   rbp
    0x228ac11: push   r15
    0x228ac13: push   r14
    0x228ac15: push   rbx
    0x228ac16: push   rax
    0x228ac17: mov    r14d,esi
    0x228ac1a: mov    rbp,QWORD PTR [rdi]
    0x228ac1d: mov    r15,QWORD PTR [rdi+0x8]
    0x228ac21: cmp    rbp,r15
    0x228ac24: je     228ac4a
    0x228ac26: cs nop WORD PTR [rax+rax*1+0x0]
    0x228ac30: mov    rbx,QWORD PTR [rbp+0x0]
    0x228ac34: mov    rdi,rbx
    0x228ac37: call   1f07f90 <GameCore::Definition::StartBiasTerrain::GetDatabaseRowId() const@plt>
    0x228ac3c: cmp    eax,r14d
    0x228ac3f: je     228ac4c
    0x228ac41: add    rbp,0x8
    0x228ac45: cmp    r15,rbp
    0x228ac48: jne    228ac30
    0x228ac4a: xor    ebx,ebx
    0x228ac4c: mov    rax,rbx
    0x228ac4f: add    rsp,0x8
    0x228ac53: pop    rbx
    0x228ac54: pop    r14
    0x228ac56: pop    r15
    0x228ac58: pop    rbp
    0x228ac59: ret
    */
    throw "TODO: reconstruct 0x228ac10";
}
// XP2 pending 0x23062e0
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::StartBiasTerrain>::size() const {
    /* XP2 assembly
    0x23062e0: mov    rax,QWORD PTR [rdi+0x8]
    0x23062e4: sub    rax,QWORD PTR [rdi]
    0x23062e7: shr    rax,0x3
    0x23062eb: ret
    */
    throw "TODO: reconstruct 0x23062e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>
// XP2 pending 0x22474e0
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::DefinitionCollection() {
    /* XP2 assembly
    0x22474e0: xorps  xmm0,xmm0
    0x22474e3: movups XMMWORD PTR [rdi],xmm0
    0x22474e6: mov    QWORD PTR [rdi+0x10],0x0
    0x22474ee: ret
    */
    throw "TODO: reconstruct 0x22474e0";
}
// XP2 pending 0x2247e50
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247e50: push   rbx
    0x2247e51: mov    rbx,rdi
    0x2247e54: call   1f9f470 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::clear()@plt>
    0x2247e59: mov    rdi,rbx
    0x2247e5c: pop    rbx
    0x2247e5d: jmp    1e55d20 <std::__1::__vector_base<GameCore::Definition::StartingBoostedCivic*, std::__1::allocator<GameCore::Definition::StartingBoostedCivic*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247e50";
}
// XP2 pending 0x22a51b0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::clear() {
    /* XP2 assembly
    0x22a51b0: push   r15
    0x22a51b2: push   r14
    0x22a51b4: push   rbx
    0x22a51b5: mov    r14,rdi
    0x22a51b8: mov    rbx,QWORD PTR [r14]
    0x22a51bb: mov    r15,QWORD PTR [r14+0x8]
    0x22a51bf: cmp    rbx,r15
    0x22a51c2: je     22a51e7
    0x22a51c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a51d0: mov    rdi,QWORD PTR [rbx]
    0x22a51d3: test   rdi,rdi
    0x22a51d6: je     22a51de
    0x22a51d8: mov    rax,QWORD PTR [rdi]
    0x22a51db: call   QWORD PTR [rax+0x8]
    0x22a51de: add    rbx,0x8
    0x22a51e2: cmp    r15,rbx
    0x22a51e5: jne    22a51d0
    0x22a51e7: mov    rax,QWORD PTR [r14]
    0x22a51ea: mov    QWORD PTR [r14+0x8],rax
    0x22a51ee: pop    rbx
    0x22a51ef: pop    r14
    0x22a51f1: pop    r15
    0x22a51f3: ret
    */
    throw "TODO: reconstruct 0x22a51b0";
}
// XP2 pending 0x2307620
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2307620: mov    esi,esi
    0x2307622: jmp    1e08630 <std::__1::vector<GameCore::Definition::StartingBoostedCivic*, std::__1::allocator<GameCore::Definition::StartingBoostedCivic*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2307620";
}
// XP2 pending 0x2307650
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::push_back(GameCore::Definition::StartingBoostedCivic * value) {
    /* XP2 assembly
    0x2307650: push   rax
    0x2307651: mov    QWORD PTR [rsp],rsi
    0x2307655: mov    rax,QWORD PTR [rdi+0x8]
    0x2307659: cmp    rax,QWORD PTR [rdi+0x10]
    0x230765d: jae    230766d
    0x230765f: mov    rcx,QWORD PTR [rsp]
    0x2307663: mov    QWORD PTR [rax],rcx
    0x2307666: add    QWORD PTR [rdi+0x8],0x8
    0x230766b: pop    rax
    0x230766c: ret
    0x230766d: mov    rsi,rsp
    0x2307670: call   1e9d600 <void std::__1::vector<GameCore::Definition::StartingBoostedCivic*, std::__1::allocator<GameCore::Definition::StartingBoostedCivic*> >::__emplace_back_slow_path<GameCore::Definition::StartingBoostedCivic*>(GameCore::Definition::StartingBoostedCivic*&&)@plt>
    0x2307675: pop    rax
    0x2307676: ret
    */
    throw "TODO: reconstruct 0x2307650";
}
// XP2 pending 0x231e600
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::begin() {
    /* XP2 assembly
    0x231e600: mov    rax,QWORD PTR [rdi]
    0x231e603: ret
    */
    throw "TODO: reconstruct 0x231e600";
}
// XP2 pending 0x231e610
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::end() {
    /* XP2 assembly
    0x231e610: mov    rax,QWORD PTR [rdi+0x8]
    0x231e614: ret
    */
    throw "TODO: reconstruct 0x231e610";
}
// XP2 pending 0x22916b0
const GameCore::Definition::StartingBoostedCivic * GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x22916b0: push   rbp
    0x22916b1: push   r15
    0x22916b3: push   r14
    0x22916b5: push   rbx
    0x22916b6: push   rax
    0x22916b7: mov    r14d,esi
    0x22916ba: mov    rbp,QWORD PTR [rdi]
    0x22916bd: mov    r15,QWORD PTR [rdi+0x8]
    0x22916c1: cmp    rbp,r15
    0x22916c4: je     22916ea
    0x22916c6: cs nop WORD PTR [rax+rax*1+0x0]
    0x22916d0: mov    rbx,QWORD PTR [rbp+0x0]
    0x22916d4: mov    rdi,rbx
    0x22916d7: call   1ee5f70 <GameCore::Definition::StartingBoostedCivic::GetDatabaseRowId() const@plt>
    0x22916dc: cmp    eax,r14d
    0x22916df: je     22916ec
    0x22916e1: add    rbp,0x8
    0x22916e5: cmp    r15,rbp
    0x22916e8: jne    22916d0
    0x22916ea: xor    ebx,ebx
    0x22916ec: mov    rax,rbx
    0x22916ef: add    rsp,0x8
    0x22916f3: pop    rbx
    0x22916f4: pop    r14
    0x22916f6: pop    r15
    0x22916f8: pop    rbp
    0x22916f9: ret
    */
    throw "TODO: reconstruct 0x22916b0";
}
// XP2 pending 0x2307640
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedCivic>::size() const {
    /* XP2 assembly
    0x2307640: mov    rax,QWORD PTR [rdi+0x8]
    0x2307644: sub    rax,QWORD PTR [rdi]
    0x2307647: shr    rax,0x3
    0x230764b: ret
    */
    throw "TODO: reconstruct 0x2307640";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>
// XP2 pending 0x22474f0
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::DefinitionCollection() {
    /* XP2 assembly
    0x22474f0: xorps  xmm0,xmm0
    0x22474f3: movups XMMWORD PTR [rdi],xmm0
    0x22474f6: mov    QWORD PTR [rdi+0x10],0x0
    0x22474fe: ret
    */
    throw "TODO: reconstruct 0x22474f0";
}
// XP2 pending 0x2247e30
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247e30: push   rbx
    0x2247e31: mov    rbx,rdi
    0x2247e34: call   1e66310 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::clear()@plt>
    0x2247e39: mov    rdi,rbx
    0x2247e3c: pop    rbx
    0x2247e3d: jmp    1f06530 <std::__1::__vector_base<GameCore::Definition::StartingBoostedTechnology*, std::__1::allocator<GameCore::Definition::StartingBoostedTechnology*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247e30";
}
// XP2 pending 0x22a5220
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::clear() {
    /* XP2 assembly
    0x22a5220: push   r15
    0x22a5222: push   r14
    0x22a5224: push   rbx
    0x22a5225: mov    r14,rdi
    0x22a5228: mov    rbx,QWORD PTR [r14]
    0x22a522b: mov    r15,QWORD PTR [r14+0x8]
    0x22a522f: cmp    rbx,r15
    0x22a5232: je     22a5257
    0x22a5234: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5240: mov    rdi,QWORD PTR [rbx]
    0x22a5243: test   rdi,rdi
    0x22a5246: je     22a524e
    0x22a5248: mov    rax,QWORD PTR [rdi]
    0x22a524b: call   QWORD PTR [rax+0x8]
    0x22a524e: add    rbx,0x8
    0x22a5252: cmp    r15,rbx
    0x22a5255: jne    22a5240
    0x22a5257: mov    rax,QWORD PTR [r14]
    0x22a525a: mov    QWORD PTR [r14+0x8],rax
    0x22a525e: pop    rbx
    0x22a525f: pop    r14
    0x22a5261: pop    r15
    0x22a5263: ret
    */
    throw "TODO: reconstruct 0x22a5220";
}
// XP2 pending 0x2307920
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2307920: mov    esi,esi
    0x2307922: jmp    1e23360 <std::__1::vector<GameCore::Definition::StartingBoostedTechnology*, std::__1::allocator<GameCore::Definition::StartingBoostedTechnology*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2307920";
}
// XP2 pending 0x2307950
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::push_back(GameCore::Definition::StartingBoostedTechnology * value) {
    /* XP2 assembly
    0x2307950: push   rax
    0x2307951: mov    QWORD PTR [rsp],rsi
    0x2307955: mov    rax,QWORD PTR [rdi+0x8]
    0x2307959: cmp    rax,QWORD PTR [rdi+0x10]
    0x230795d: jae    230796d
    0x230795f: mov    rcx,QWORD PTR [rsp]
    0x2307963: mov    QWORD PTR [rax],rcx
    0x2307966: add    QWORD PTR [rdi+0x8],0x8
    0x230796b: pop    rax
    0x230796c: ret
    0x230796d: mov    rsi,rsp
    0x2307970: call   1ede250 <void std::__1::vector<GameCore::Definition::StartingBoostedTechnology*, std::__1::allocator<GameCore::Definition::StartingBoostedTechnology*> >::__emplace_back_slow_path<GameCore::Definition::StartingBoostedTechnology*>(GameCore::Definition::StartingBoostedTechnology*&&)@plt>
    0x2307975: pop    rax
    0x2307976: ret
    */
    throw "TODO: reconstruct 0x2307950";
}
// XP2 pending 0x231e630
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::begin() {
    /* XP2 assembly
    0x231e630: mov    rax,QWORD PTR [rdi]
    0x231e633: ret
    */
    throw "TODO: reconstruct 0x231e630";
}
// XP2 pending 0x231e640
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::end() {
    /* XP2 assembly
    0x231e640: mov    rax,QWORD PTR [rdi+0x8]
    0x231e644: ret
    */
    throw "TODO: reconstruct 0x231e640";
}
// XP2 pending 0x2292160
const GameCore::Definition::StartingBoostedTechnology * GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2292160: push   rbp
    0x2292161: push   r15
    0x2292163: push   r14
    0x2292165: push   rbx
    0x2292166: push   rax
    0x2292167: mov    r14d,esi
    0x229216a: mov    rbp,QWORD PTR [rdi]
    0x229216d: mov    r15,QWORD PTR [rdi+0x8]
    0x2292171: cmp    rbp,r15
    0x2292174: je     229219a
    0x2292176: cs nop WORD PTR [rax+rax*1+0x0]
    0x2292180: mov    rbx,QWORD PTR [rbp+0x0]
    0x2292184: mov    rdi,rbx
    0x2292187: call   1f1efb0 <GameCore::Definition::StartingBoostedTechnology::GetDatabaseRowId() const@plt>
    0x229218c: cmp    eax,r14d
    0x229218f: je     229219c
    0x2292191: add    rbp,0x8
    0x2292195: cmp    r15,rbp
    0x2292198: jne    2292180
    0x229219a: xor    ebx,ebx
    0x229219c: mov    rax,rbx
    0x229219f: add    rsp,0x8
    0x22921a3: pop    rbx
    0x22921a4: pop    r14
    0x22921a6: pop    r15
    0x22921a8: pop    rbp
    0x22921a9: ret
    */
    throw "TODO: reconstruct 0x2292160";
}
// XP2 pending 0x2307940
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBoostedTechnology>::size() const {
    /* XP2 assembly
    0x2307940: mov    rax,QWORD PTR [rdi+0x8]
    0x2307944: sub    rax,QWORD PTR [rdi]
    0x2307947: shr    rax,0x3
    0x230794b: ret
    */
    throw "TODO: reconstruct 0x2307940";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>
// XP2 pending 0x2247500
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::DefinitionCollection() {
    /* XP2 assembly
    0x2247500: xorps  xmm0,xmm0
    0x2247503: movups XMMWORD PTR [rdi],xmm0
    0x2247506: mov    QWORD PTR [rdi+0x10],0x0
    0x224750e: ret
    */
    throw "TODO: reconstruct 0x2247500";
}
// XP2 pending 0x2247e10
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247e10: push   rbx
    0x2247e11: mov    rbx,rdi
    0x2247e14: call   1ef17e0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::clear()@plt>
    0x2247e19: mov    rdi,rbx
    0x2247e1c: pop    rbx
    0x2247e1d: jmp    1f0a030 <std::__1::__vector_base<GameCore::Definition::StartingBuilding*, std::__1::allocator<GameCore::Definition::StartingBuilding*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247e10";
}
// XP2 pending 0x22a5290
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::clear() {
    /* XP2 assembly
    0x22a5290: push   r15
    0x22a5292: push   r14
    0x22a5294: push   rbx
    0x22a5295: mov    r14,rdi
    0x22a5298: mov    rbx,QWORD PTR [r14]
    0x22a529b: mov    r15,QWORD PTR [r14+0x8]
    0x22a529f: cmp    rbx,r15
    0x22a52a2: je     22a52c7
    0x22a52a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a52b0: mov    rdi,QWORD PTR [rbx]
    0x22a52b3: test   rdi,rdi
    0x22a52b6: je     22a52be
    0x22a52b8: mov    rax,QWORD PTR [rdi]
    0x22a52bb: call   QWORD PTR [rax+0x8]
    0x22a52be: add    rbx,0x8
    0x22a52c2: cmp    r15,rbx
    0x22a52c5: jne    22a52b0
    0x22a52c7: mov    rax,QWORD PTR [r14]
    0x22a52ca: mov    QWORD PTR [r14+0x8],rax
    0x22a52ce: pop    rbx
    0x22a52cf: pop    r14
    0x22a52d1: pop    r15
    0x22a52d3: ret
    */
    throw "TODO: reconstruct 0x22a5290";
}
// XP2 pending 0x2307c20
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2307c20: mov    esi,esi
    0x2307c22: jmp    1f1c530 <std::__1::vector<GameCore::Definition::StartingBuilding*, std::__1::allocator<GameCore::Definition::StartingBuilding*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2307c20";
}
// XP2 pending 0x2307c50
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::push_back(GameCore::Definition::StartingBuilding * value) {
    /* XP2 assembly
    0x2307c50: push   rax
    0x2307c51: mov    QWORD PTR [rsp],rsi
    0x2307c55: mov    rax,QWORD PTR [rdi+0x8]
    0x2307c59: cmp    rax,QWORD PTR [rdi+0x10]
    0x2307c5d: jae    2307c6d
    0x2307c5f: mov    rcx,QWORD PTR [rsp]
    0x2307c63: mov    QWORD PTR [rax],rcx
    0x2307c66: add    QWORD PTR [rdi+0x8],0x8
    0x2307c6b: pop    rax
    0x2307c6c: ret
    0x2307c6d: mov    rsi,rsp
    0x2307c70: call   1f6ab10 <void std::__1::vector<GameCore::Definition::StartingBuilding*, std::__1::allocator<GameCore::Definition::StartingBuilding*> >::__emplace_back_slow_path<GameCore::Definition::StartingBuilding*>(GameCore::Definition::StartingBuilding*&&)@plt>
    0x2307c75: pop    rax
    0x2307c76: ret
    */
    throw "TODO: reconstruct 0x2307c50";
}
// XP2 pending 0x231e660
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::begin() {
    /* XP2 assembly
    0x231e660: mov    rax,QWORD PTR [rdi]
    0x231e663: ret
    */
    throw "TODO: reconstruct 0x231e660";
}
// XP2 pending 0x231e670
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::end() {
    /* XP2 assembly
    0x231e670: mov    rax,QWORD PTR [rdi+0x8]
    0x231e674: ret
    */
    throw "TODO: reconstruct 0x231e670";
}
// XP2 pending 0x2285f80
const GameCore::Definition::StartingBuilding * GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2285f80: push   rbp
    0x2285f81: push   r15
    0x2285f83: push   r14
    0x2285f85: push   rbx
    0x2285f86: push   rax
    0x2285f87: mov    r14d,esi
    0x2285f8a: mov    rbp,QWORD PTR [rdi]
    0x2285f8d: mov    r15,QWORD PTR [rdi+0x8]
    0x2285f91: cmp    rbp,r15
    0x2285f94: je     2285fba
    0x2285f96: cs nop WORD PTR [rax+rax*1+0x0]
    0x2285fa0: mov    rbx,QWORD PTR [rbp+0x0]
    0x2285fa4: mov    rdi,rbx
    0x2285fa7: call   1f6e370 <GameCore::Definition::StartingBuilding::GetDatabaseRowId() const@plt>
    0x2285fac: cmp    eax,r14d
    0x2285faf: je     2285fbc
    0x2285fb1: add    rbp,0x8
    0x2285fb5: cmp    r15,rbp
    0x2285fb8: jne    2285fa0
    0x2285fba: xor    ebx,ebx
    0x2285fbc: mov    rax,rbx
    0x2285fbf: add    rsp,0x8
    0x2285fc3: pop    rbx
    0x2285fc4: pop    r14
    0x2285fc6: pop    r15
    0x2285fc8: pop    rbp
    0x2285fc9: ret
    */
    throw "TODO: reconstruct 0x2285f80";
}
// XP2 pending 0x2307c40
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>::size() const {
    /* XP2 assembly
    0x2307c40: mov    rax,QWORD PTR [rdi+0x8]
    0x2307c44: sub    rax,QWORD PTR [rdi]
    0x2307c47: shr    rax,0x3
    0x2307c4b: ret
    */
    throw "TODO: reconstruct 0x2307c40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>
// XP2 pending 0x2247510
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::DefinitionCollection() {
    /* XP2 assembly
    0x2247510: xorps  xmm0,xmm0
    0x2247513: movups XMMWORD PTR [rdi],xmm0
    0x2247516: mov    QWORD PTR [rdi+0x10],0x0
    0x224751e: ret
    */
    throw "TODO: reconstruct 0x2247510";
}
// XP2 pending 0x2247df0
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247df0: push   rbx
    0x2247df1: mov    rbx,rdi
    0x2247df4: call   1e07df0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::clear()@plt>
    0x2247df9: mov    rdi,rbx
    0x2247dfc: pop    rbx
    0x2247dfd: jmp    1e27ae0 <std::__1::__vector_base<GameCore::Definition::StartingCivic*, std::__1::allocator<GameCore::Definition::StartingCivic*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247df0";
}
// XP2 pending 0x22a5300
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::clear() {
    /* XP2 assembly
    0x22a5300: push   r15
    0x22a5302: push   r14
    0x22a5304: push   rbx
    0x22a5305: mov    r14,rdi
    0x22a5308: mov    rbx,QWORD PTR [r14]
    0x22a530b: mov    r15,QWORD PTR [r14+0x8]
    0x22a530f: cmp    rbx,r15
    0x22a5312: je     22a5337
    0x22a5314: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5320: mov    rdi,QWORD PTR [rbx]
    0x22a5323: test   rdi,rdi
    0x22a5326: je     22a532e
    0x22a5328: mov    rax,QWORD PTR [rdi]
    0x22a532b: call   QWORD PTR [rax+0x8]
    0x22a532e: add    rbx,0x8
    0x22a5332: cmp    r15,rbx
    0x22a5335: jne    22a5320
    0x22a5337: mov    rax,QWORD PTR [r14]
    0x22a533a: mov    QWORD PTR [r14+0x8],rax
    0x22a533e: pop    rbx
    0x22a533f: pop    r14
    0x22a5341: pop    r15
    0x22a5343: ret
    */
    throw "TODO: reconstruct 0x22a5300";
}
// XP2 pending 0x2307f20
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2307f20: mov    esi,esi
    0x2307f22: jmp    1f9add0 <std::__1::vector<GameCore::Definition::StartingCivic*, std::__1::allocator<GameCore::Definition::StartingCivic*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2307f20";
}
// XP2 pending 0x2307f50
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::push_back(GameCore::Definition::StartingCivic * value) {
    /* XP2 assembly
    0x2307f50: push   rax
    0x2307f51: mov    QWORD PTR [rsp],rsi
    0x2307f55: mov    rax,QWORD PTR [rdi+0x8]
    0x2307f59: cmp    rax,QWORD PTR [rdi+0x10]
    0x2307f5d: jae    2307f6d
    0x2307f5f: mov    rcx,QWORD PTR [rsp]
    0x2307f63: mov    QWORD PTR [rax],rcx
    0x2307f66: add    QWORD PTR [rdi+0x8],0x8
    0x2307f6b: pop    rax
    0x2307f6c: ret
    0x2307f6d: mov    rsi,rsp
    0x2307f70: call   1eabf20 <void std::__1::vector<GameCore::Definition::StartingCivic*, std::__1::allocator<GameCore::Definition::StartingCivic*> >::__emplace_back_slow_path<GameCore::Definition::StartingCivic*>(GameCore::Definition::StartingCivic*&&)@plt>
    0x2307f75: pop    rax
    0x2307f76: ret
    */
    throw "TODO: reconstruct 0x2307f50";
}
// XP2 pending 0x231e690
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::begin() {
    /* XP2 assembly
    0x231e690: mov    rax,QWORD PTR [rdi]
    0x231e693: ret
    */
    throw "TODO: reconstruct 0x231e690";
}
// XP2 pending 0x231e6a0
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::end() {
    /* XP2 assembly
    0x231e6a0: mov    rax,QWORD PTR [rdi+0x8]
    0x231e6a4: ret
    */
    throw "TODO: reconstruct 0x231e6a0";
}
// XP2 pending 0x2289250
const GameCore::Definition::StartingCivic * GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2289250: push   rbp
    0x2289251: push   r15
    0x2289253: push   r14
    0x2289255: push   rbx
    0x2289256: push   rax
    0x2289257: mov    r14d,esi
    0x228925a: mov    rbp,QWORD PTR [rdi]
    0x228925d: mov    r15,QWORD PTR [rdi+0x8]
    0x2289261: cmp    rbp,r15
    0x2289264: je     228928a
    0x2289266: cs nop WORD PTR [rax+rax*1+0x0]
    0x2289270: mov    rbx,QWORD PTR [rbp+0x0]
    0x2289274: mov    rdi,rbx
    0x2289277: call   1e25430 <GameCore::Definition::StartingCivic::GetDatabaseRowId() const@plt>
    0x228927c: cmp    eax,r14d
    0x228927f: je     228928c
    0x2289281: add    rbp,0x8
    0x2289285: cmp    r15,rbp
    0x2289288: jne    2289270
    0x228928a: xor    ebx,ebx
    0x228928c: mov    rax,rbx
    0x228928f: add    rsp,0x8
    0x2289293: pop    rbx
    0x2289294: pop    r14
    0x2289296: pop    r15
    0x2289298: pop    rbp
    0x2289299: ret
    */
    throw "TODO: reconstruct 0x2289250";
}
// XP2 pending 0x2307f40
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingCivic>::size() const {
    /* XP2 assembly
    0x2307f40: mov    rax,QWORD PTR [rdi+0x8]
    0x2307f44: sub    rax,QWORD PTR [rdi]
    0x2307f47: shr    rax,0x3
    0x2307f4b: ret
    */
    throw "TODO: reconstruct 0x2307f40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>
// XP2 pending 0x2247520
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::DefinitionCollection() {
    /* XP2 assembly
    0x2247520: xorps  xmm0,xmm0
    0x2247523: movups XMMWORD PTR [rdi],xmm0
    0x2247526: mov    QWORD PTR [rdi+0x10],0x0
    0x224752e: ret
    */
    throw "TODO: reconstruct 0x2247520";
}
// XP2 pending 0x2247dd0
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247dd0: push   rbx
    0x2247dd1: mov    rbx,rdi
    0x2247dd4: call   1e20e30 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::clear()@plt>
    0x2247dd9: mov    rdi,rbx
    0x2247ddc: pop    rbx
    0x2247ddd: jmp    1f8d310 <std::__1::__vector_base<GameCore::Definition::StartingGovernment*, std::__1::allocator<GameCore::Definition::StartingGovernment*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247dd0";
}
// XP2 pending 0x22a5370
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::clear() {
    /* XP2 assembly
    0x22a5370: push   r15
    0x22a5372: push   r14
    0x22a5374: push   rbx
    0x22a5375: mov    r14,rdi
    0x22a5378: mov    rbx,QWORD PTR [r14]
    0x22a537b: mov    r15,QWORD PTR [r14+0x8]
    0x22a537f: cmp    rbx,r15
    0x22a5382: je     22a53a7
    0x22a5384: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5390: mov    rdi,QWORD PTR [rbx]
    0x22a5393: test   rdi,rdi
    0x22a5396: je     22a539e
    0x22a5398: mov    rax,QWORD PTR [rdi]
    0x22a539b: call   QWORD PTR [rax+0x8]
    0x22a539e: add    rbx,0x8
    0x22a53a2: cmp    r15,rbx
    0x22a53a5: jne    22a5390
    0x22a53a7: mov    rax,QWORD PTR [r14]
    0x22a53aa: mov    QWORD PTR [r14+0x8],rax
    0x22a53ae: pop    rbx
    0x22a53af: pop    r14
    0x22a53b1: pop    r15
    0x22a53b3: ret
    */
    throw "TODO: reconstruct 0x22a5370";
}
// XP2 pending 0x2308220
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2308220: mov    esi,esi
    0x2308222: jmp    1eb16f0 <std::__1::vector<GameCore::Definition::StartingGovernment*, std::__1::allocator<GameCore::Definition::StartingGovernment*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2308220";
}
// XP2 pending 0x2308250
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::push_back(GameCore::Definition::StartingGovernment * value) {
    /* XP2 assembly
    0x2308250: push   rax
    0x2308251: mov    QWORD PTR [rsp],rsi
    0x2308255: mov    rax,QWORD PTR [rdi+0x8]
    0x2308259: cmp    rax,QWORD PTR [rdi+0x10]
    0x230825d: jae    230826d
    0x230825f: mov    rcx,QWORD PTR [rsp]
    0x2308263: mov    QWORD PTR [rax],rcx
    0x2308266: add    QWORD PTR [rdi+0x8],0x8
    0x230826b: pop    rax
    0x230826c: ret
    0x230826d: mov    rsi,rsp
    0x2308270: call   1f8db00 <void std::__1::vector<GameCore::Definition::StartingGovernment*, std::__1::allocator<GameCore::Definition::StartingGovernment*> >::__emplace_back_slow_path<GameCore::Definition::StartingGovernment*>(GameCore::Definition::StartingGovernment*&&)@plt>
    0x2308275: pop    rax
    0x2308276: ret
    */
    throw "TODO: reconstruct 0x2308250";
}
// XP2 pending 0x231e6c0
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::begin() {
    /* XP2 assembly
    0x231e6c0: mov    rax,QWORD PTR [rdi]
    0x231e6c3: ret
    */
    throw "TODO: reconstruct 0x231e6c0";
}
// XP2 pending 0x231e6d0
GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::end() {
    /* XP2 assembly
    0x231e6d0: mov    rax,QWORD PTR [rdi+0x8]
    0x231e6d4: ret
    */
    throw "TODO: reconstruct 0x231e6d0";
}
// XP2 pending 0x2291de0
const GameCore::Definition::StartingGovernment * GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2291de0: push   rbp
    0x2291de1: push   r15
    0x2291de3: push   r14
    0x2291de5: push   rbx
    0x2291de6: push   rax
    0x2291de7: mov    r14d,esi
    0x2291dea: mov    rbp,QWORD PTR [rdi]
    0x2291ded: mov    r15,QWORD PTR [rdi+0x8]
    0x2291df1: cmp    rbp,r15
    0x2291df4: je     2291e1a
    0x2291df6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2291e00: mov    rbx,QWORD PTR [rbp+0x0]
    0x2291e04: mov    rdi,rbx
    0x2291e07: call   1e6d5c0 <GameCore::Definition::StartingGovernment::GetDatabaseRowId() const@plt>
    0x2291e0c: cmp    eax,r14d
    0x2291e0f: je     2291e1c
    0x2291e11: add    rbp,0x8
    0x2291e15: cmp    r15,rbp
    0x2291e18: jne    2291e00
    0x2291e1a: xor    ebx,ebx
    0x2291e1c: mov    rax,rbx
    0x2291e1f: add    rsp,0x8
    0x2291e23: pop    rbx
    0x2291e24: pop    r14
    0x2291e26: pop    r15
    0x2291e28: pop    rbp
    0x2291e29: ret
    */
    throw "TODO: reconstruct 0x2291de0";
}
// XP2 pending 0x2308240
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingGovernment>::size() const {
    /* XP2 assembly
    0x2308240: mov    rax,QWORD PTR [rdi+0x8]
    0x2308244: sub    rax,QWORD PTR [rdi]
    0x2308247: shr    rax,0x3
    0x230824b: ret
    */
    throw "TODO: reconstruct 0x2308240";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>
// XP2 pending 0x2247560
GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>::DefinitionCollection() {
    /* XP2 assembly
    0x2247560: xorps  xmm0,xmm0
    0x2247563: movups XMMWORD PTR [rdi],xmm0
    0x2247566: mov    QWORD PTR [rdi+0x10],0x0
    0x224756e: ret
    */
    throw "TODO: reconstruct 0x2247560";
}
// XP2 pending 0x2247d50
GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247d50: push   rbx
    0x2247d51: mov    rbx,rdi
    0x2247d54: call   1ec19c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>::clear()@plt>
    0x2247d59: mov    rdi,rbx
    0x2247d5c: pop    rbx
    0x2247d5d: jmp    1ed6ba0 <std::__1::__vector_base<GameCore::Definition::StrategyCondition*, std::__1::allocator<GameCore::Definition::StrategyCondition*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247d50";
}
// XP2 pending 0x22a5530
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>::clear() {
    /* XP2 assembly
    0x22a5530: push   r15
    0x22a5532: push   r14
    0x22a5534: push   rbx
    0x22a5535: mov    r14,rdi
    0x22a5538: mov    rbx,QWORD PTR [r14]
    0x22a553b: mov    r15,QWORD PTR [r14+0x8]
    0x22a553f: cmp    rbx,r15
    0x22a5542: je     22a5567
    0x22a5544: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5550: mov    rdi,QWORD PTR [rbx]
    0x22a5553: test   rdi,rdi
    0x22a5556: je     22a555e
    0x22a5558: mov    rax,QWORD PTR [rdi]
    0x22a555b: call   QWORD PTR [rax+0x8]
    0x22a555e: add    rbx,0x8
    0x22a5562: cmp    r15,rbx
    0x22a5565: jne    22a5550
    0x22a5567: mov    rax,QWORD PTR [r14]
    0x22a556a: mov    QWORD PTR [r14+0x8],rax
    0x22a556e: pop    rbx
    0x22a556f: pop    r14
    0x22a5571: pop    r15
    0x22a5573: ret
    */
    throw "TODO: reconstruct 0x22a5530";
}
// XP2 pending 0x2309330
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2309330: mov    esi,esi
    0x2309332: jmp    1e55ef0 <std::__1::vector<GameCore::Definition::StrategyCondition*, std::__1::allocator<GameCore::Definition::StrategyCondition*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2309330";
}
// XP2 pending 0x2309360
void GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>::push_back(GameCore::Definition::StrategyCondition * value) {
    /* XP2 assembly
    0x2309360: push   rax
    0x2309361: mov    QWORD PTR [rsp],rsi
    0x2309365: mov    rax,QWORD PTR [rdi+0x8]
    0x2309369: cmp    rax,QWORD PTR [rdi+0x10]
    0x230936d: jae    230937d
    0x230936f: mov    rcx,QWORD PTR [rsp]
    0x2309373: mov    QWORD PTR [rax],rcx
    0x2309376: add    QWORD PTR [rdi+0x8],0x8
    0x230937b: pop    rax
    0x230937c: ret
    0x230937d: mov    rsi,rsp
    0x2309380: call   1e48170 <void std::__1::vector<GameCore::Definition::StrategyCondition*, std::__1::allocator<GameCore::Definition::StrategyCondition*> >::__emplace_back_slow_path<GameCore::Definition::StrategyCondition*>(GameCore::Definition::StrategyCondition*&&)@plt>
    0x2309385: pop    rax
    0x2309386: ret
    */
    throw "TODO: reconstruct 0x2309360";
}
// XP2 pending 0x231e7b0
GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>::begin() {
    /* XP2 assembly
    0x231e7b0: mov    rax,QWORD PTR [rdi]
    0x231e7b3: ret
    */
    throw "TODO: reconstruct 0x231e7b0";
}
// XP2 pending 0x231e7c0
GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>::end() {
    /* XP2 assembly
    0x231e7c0: mov    rax,QWORD PTR [rdi+0x8]
    0x231e7c4: ret
    */
    throw "TODO: reconstruct 0x231e7c0";
}
// XP2 pending 0x2321340
const GameCore::Definition::StrategyCondition * GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2321340: push   rbp
    0x2321341: push   r15
    0x2321343: push   r14
    0x2321345: push   rbx
    0x2321346: push   rax
    0x2321347: mov    r14d,esi
    0x232134a: mov    rbp,QWORD PTR [rdi]
    0x232134d: mov    r15,QWORD PTR [rdi+0x8]
    0x2321351: cmp    rbp,r15
    0x2321354: je     232137a
    0x2321356: cs nop WORD PTR [rax+rax*1+0x0]
    0x2321360: mov    rbx,QWORD PTR [rbp+0x0]
    0x2321364: mov    rdi,rbx
    0x2321367: call   1ed7410 <GameCore::Definition::StrategyCondition::GetDatabaseRowId() const@plt>
    0x232136c: cmp    eax,r14d
    0x232136f: je     232137c
    0x2321371: add    rbp,0x8
    0x2321375: cmp    r15,rbp
    0x2321378: jne    2321360
    0x232137a: xor    ebx,ebx
    0x232137c: mov    rax,rbx
    0x232137f: add    rsp,0x8
    0x2321383: pop    rbx
    0x2321384: pop    r14
    0x2321386: pop    r15
    0x2321388: pop    rbp
    0x2321389: ret
    */
    throw "TODO: reconstruct 0x2321340";
}
// XP2 pending 0x2309350
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>::size() const {
    /* XP2 assembly
    0x2309350: mov    rax,QWORD PTR [rdi+0x8]
    0x2309354: sub    rax,QWORD PTR [rdi]
    0x2309357: shr    rax,0x3
    0x230935b: ret
    */
    throw "TODO: reconstruct 0x2309350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>
// XP2 pending 0x2247540
GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>::DefinitionCollection() {
    /* XP2 assembly
    0x2247540: xorps  xmm0,xmm0
    0x2247543: movups XMMWORD PTR [rdi],xmm0
    0x2247546: mov    QWORD PTR [rdi+0x10],0x0
    0x224754e: ret
    */
    throw "TODO: reconstruct 0x2247540";
}
// XP2 pending 0x2247d90
GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247d90: push   rbx
    0x2247d91: mov    rbx,rdi
    0x2247d94: call   1e4ebe0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>::clear()@plt>
    0x2247d99: mov    rdi,rbx
    0x2247d9c: pop    rbx
    0x2247d9d: jmp    1f4dbb0 <std::__1::__vector_base<GameCore::Definition::Strategy_Priority*, std::__1::allocator<GameCore::Definition::Strategy_Priority*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247d90";
}
// XP2 pending 0x22a5450
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>::clear() {
    /* XP2 assembly
    0x22a5450: push   r15
    0x22a5452: push   r14
    0x22a5454: push   rbx
    0x22a5455: mov    r14,rdi
    0x22a5458: mov    rbx,QWORD PTR [r14]
    0x22a545b: mov    r15,QWORD PTR [r14+0x8]
    0x22a545f: cmp    rbx,r15
    0x22a5462: je     22a5487
    0x22a5464: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5470: mov    rdi,QWORD PTR [rbx]
    0x22a5473: test   rdi,rdi
    0x22a5476: je     22a547e
    0x22a5478: mov    rax,QWORD PTR [rdi]
    0x22a547b: call   QWORD PTR [rax+0x8]
    0x22a547e: add    rbx,0x8
    0x22a5482: cmp    r15,rbx
    0x22a5485: jne    22a5470
    0x22a5487: mov    rax,QWORD PTR [r14]
    0x22a548a: mov    QWORD PTR [r14+0x8],rax
    0x22a548e: pop    rbx
    0x22a548f: pop    r14
    0x22a5491: pop    r15
    0x22a5493: ret
    */
    throw "TODO: reconstruct 0x22a5450";
}
// XP2 pending 0x2308d30
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2308d30: mov    esi,esi
    0x2308d32: jmp    1e04b00 <std::__1::vector<GameCore::Definition::Strategy_Priority*, std::__1::allocator<GameCore::Definition::Strategy_Priority*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2308d30";
}
// XP2 pending 0x2308d60
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>::push_back(GameCore::Definition::Strategy_Priority * value) {
    /* XP2 assembly
    0x2308d60: push   rax
    0x2308d61: mov    QWORD PTR [rsp],rsi
    0x2308d65: mov    rax,QWORD PTR [rdi+0x8]
    0x2308d69: cmp    rax,QWORD PTR [rdi+0x10]
    0x2308d6d: jae    2308d7d
    0x2308d6f: mov    rcx,QWORD PTR [rsp]
    0x2308d73: mov    QWORD PTR [rax],rcx
    0x2308d76: add    QWORD PTR [rdi+0x8],0x8
    0x2308d7b: pop    rax
    0x2308d7c: ret
    0x2308d7d: mov    rsi,rsp
    0x2308d80: call   1fa3eb0 <void std::__1::vector<GameCore::Definition::Strategy_Priority*, std::__1::allocator<GameCore::Definition::Strategy_Priority*> >::__emplace_back_slow_path<GameCore::Definition::Strategy_Priority*>(GameCore::Definition::Strategy_Priority*&&)@plt>
    0x2308d85: pop    rax
    0x2308d86: ret
    */
    throw "TODO: reconstruct 0x2308d60";
}
// XP2 pending 0x231e750
GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>::begin() {
    /* XP2 assembly
    0x231e750: mov    rax,QWORD PTR [rdi]
    0x231e753: ret
    */
    throw "TODO: reconstruct 0x231e750";
}
// XP2 pending 0x231e760
GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>::end() {
    /* XP2 assembly
    0x231e760: mov    rax,QWORD PTR [rdi+0x8]
    0x231e764: ret
    */
    throw "TODO: reconstruct 0x231e760";
}
// XP2 pending 0x23216c0
const GameCore::Definition::Strategy_Priority * GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x23216c0: push   rbp
    0x23216c1: push   r15
    0x23216c3: push   r14
    0x23216c5: push   rbx
    0x23216c6: push   rax
    0x23216c7: mov    r14d,esi
    0x23216ca: mov    rbp,QWORD PTR [rdi]
    0x23216cd: mov    r15,QWORD PTR [rdi+0x8]
    0x23216d1: cmp    rbp,r15
    0x23216d4: je     23216fa
    0x23216d6: cs nop WORD PTR [rax+rax*1+0x0]
    0x23216e0: mov    rbx,QWORD PTR [rbp+0x0]
    0x23216e4: mov    rdi,rbx
    0x23216e7: call   1e7b180 <GameCore::Definition::Strategy_Priority::GetDatabaseRowId() const@plt>
    0x23216ec: cmp    eax,r14d
    0x23216ef: je     23216fc
    0x23216f1: add    rbp,0x8
    0x23216f5: cmp    r15,rbp
    0x23216f8: jne    23216e0
    0x23216fa: xor    ebx,ebx
    0x23216fc: mov    rax,rbx
    0x23216ff: add    rsp,0x8
    0x2321703: pop    rbx
    0x2321704: pop    r14
    0x2321706: pop    r15
    0x2321708: pop    rbp
    0x2321709: ret
    */
    throw "TODO: reconstruct 0x23216c0";
}
// XP2 pending 0x2308d50
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_Priority>::size() const {
    /* XP2 assembly
    0x2308d50: mov    rax,QWORD PTR [rdi+0x8]
    0x2308d54: sub    rax,QWORD PTR [rdi]
    0x2308d57: shr    rax,0x3
    0x2308d5b: ret
    */
    throw "TODO: reconstruct 0x2308d50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>
// XP2 pending 0x2247550
GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::DefinitionCollection() {
    /* XP2 assembly
    0x2247550: xorps  xmm0,xmm0
    0x2247553: movups XMMWORD PTR [rdi],xmm0
    0x2247556: mov    QWORD PTR [rdi+0x10],0x0
    0x224755e: ret
    */
    throw "TODO: reconstruct 0x2247550";
}
// XP2 pending 0x2247d70
GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247d70: push   rbx
    0x2247d71: mov    rbx,rdi
    0x2247d74: call   1e550d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::clear()@plt>
    0x2247d79: mov    rdi,rbx
    0x2247d7c: pop    rbx
    0x2247d7d: jmp    1f95080 <std::__1::__vector_base<GameCore::Definition::Strategy_YieldPriority*, std::__1::allocator<GameCore::Definition::Strategy_YieldPriority*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247d70";
}
// XP2 pending 0x22a54c0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::clear() {
    /* XP2 assembly
    0x22a54c0: push   r15
    0x22a54c2: push   r14
    0x22a54c4: push   rbx
    0x22a54c5: mov    r14,rdi
    0x22a54c8: mov    rbx,QWORD PTR [r14]
    0x22a54cb: mov    r15,QWORD PTR [r14+0x8]
    0x22a54cf: cmp    rbx,r15
    0x22a54d2: je     22a54f7
    0x22a54d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a54e0: mov    rdi,QWORD PTR [rbx]
    0x22a54e3: test   rdi,rdi
    0x22a54e6: je     22a54ee
    0x22a54e8: mov    rax,QWORD PTR [rdi]
    0x22a54eb: call   QWORD PTR [rax+0x8]
    0x22a54ee: add    rbx,0x8
    0x22a54f2: cmp    r15,rbx
    0x22a54f5: jne    22a54e0
    0x22a54f7: mov    rax,QWORD PTR [r14]
    0x22a54fa: mov    QWORD PTR [r14+0x8],rax
    0x22a54fe: pop    rbx
    0x22a54ff: pop    r14
    0x22a5501: pop    r15
    0x22a5503: ret
    */
    throw "TODO: reconstruct 0x22a54c0";
}
// XP2 pending 0x2309030
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2309030: mov    esi,esi
    0x2309032: jmp    1e4a2e0 <std::__1::vector<GameCore::Definition::Strategy_YieldPriority*, std::__1::allocator<GameCore::Definition::Strategy_YieldPriority*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2309030";
}
// XP2 pending 0x2309060
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::push_back(GameCore::Definition::Strategy_YieldPriority * value) {
    /* XP2 assembly
    0x2309060: push   rax
    0x2309061: mov    QWORD PTR [rsp],rsi
    0x2309065: mov    rax,QWORD PTR [rdi+0x8]
    0x2309069: cmp    rax,QWORD PTR [rdi+0x10]
    0x230906d: jae    230907d
    0x230906f: mov    rcx,QWORD PTR [rsp]
    0x2309073: mov    QWORD PTR [rax],rcx
    0x2309076: add    QWORD PTR [rdi+0x8],0x8
    0x230907b: pop    rax
    0x230907c: ret
    0x230907d: mov    rsi,rsp
    0x2309080: call   1eac500 <void std::__1::vector<GameCore::Definition::Strategy_YieldPriority*, std::__1::allocator<GameCore::Definition::Strategy_YieldPriority*> >::__emplace_back_slow_path<GameCore::Definition::Strategy_YieldPriority*>(GameCore::Definition::Strategy_YieldPriority*&&)@plt>
    0x2309085: pop    rax
    0x2309086: ret
    */
    throw "TODO: reconstruct 0x2309060";
}
// XP2 pending 0x231e780
GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::begin() {
    /* XP2 assembly
    0x231e780: mov    rax,QWORD PTR [rdi]
    0x231e783: ret
    */
    throw "TODO: reconstruct 0x231e780";
}
// XP2 pending 0x231e790
GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::end() {
    /* XP2 assembly
    0x231e790: mov    rax,QWORD PTR [rdi+0x8]
    0x231e794: ret
    */
    throw "TODO: reconstruct 0x231e790";
}
// XP2 pending 0x2321ad0
const GameCore::Definition::Strategy_YieldPriority * GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2321ad0: push   rbp
    0x2321ad1: push   r15
    0x2321ad3: push   r14
    0x2321ad5: push   rbx
    0x2321ad6: push   rax
    0x2321ad7: mov    r14d,esi
    0x2321ada: mov    rbp,QWORD PTR [rdi]
    0x2321add: mov    r15,QWORD PTR [rdi+0x8]
    0x2321ae1: cmp    rbp,r15
    0x2321ae4: je     2321b0a
    0x2321ae6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2321af0: mov    rbx,QWORD PTR [rbp+0x0]
    0x2321af4: mov    rdi,rbx
    0x2321af7: call   1e41b80 <GameCore::Definition::Strategy_YieldPriority::GetDatabaseRowId() const@plt>
    0x2321afc: cmp    eax,r14d
    0x2321aff: je     2321b0c
    0x2321b01: add    rbp,0x8
    0x2321b05: cmp    r15,rbp
    0x2321b08: jne    2321af0
    0x2321b0a: xor    ebx,ebx
    0x2321b0c: mov    rax,rbx
    0x2321b0f: add    rsp,0x8
    0x2321b13: pop    rbx
    0x2321b14: pop    r14
    0x2321b16: pop    r15
    0x2321b18: pop    rbp
    0x2321b19: ret
    */
    throw "TODO: reconstruct 0x2321ad0";
}
// XP2 pending 0x2309050
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::Strategy_YieldPriority>::size() const {
    /* XP2 assembly
    0x2309050: mov    rax,QWORD PTR [rdi+0x8]
    0x2309054: sub    rax,QWORD PTR [rdi]
    0x2309057: shr    rax,0x3
    0x230905b: ret
    */
    throw "TODO: reconstruct 0x2309050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>
// XP2 pending 0x22475a0
GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::DefinitionCollection() {
    /* XP2 assembly
    0x22475a0: xorps  xmm0,xmm0
    0x22475a3: movups XMMWORD PTR [rdi],xmm0
    0x22475a6: mov    QWORD PTR [rdi+0x10],0x0
    0x22475ae: ret
    */
    throw "TODO: reconstruct 0x22475a0";
}
// XP2 pending 0x2247cd0
GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247cd0: push   rbx
    0x2247cd1: mov    rbx,rdi
    0x2247cd4: call   1e216d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::clear()@plt>
    0x2247cd9: mov    rdi,rbx
    0x2247cdc: pop    rbx
    0x2247cdd: jmp    1f261a0 <std::__1::__vector_base<GameCore::Definition::TechnologyPrereq*, std::__1::allocator<GameCore::Definition::TechnologyPrereq*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247cd0";
}
// XP2 pending 0x22a56f0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::clear() {
    /* XP2 assembly
    0x22a56f0: push   r15
    0x22a56f2: push   r14
    0x22a56f4: push   rbx
    0x22a56f5: mov    r14,rdi
    0x22a56f8: mov    rbx,QWORD PTR [r14]
    0x22a56fb: mov    r15,QWORD PTR [r14+0x8]
    0x22a56ff: cmp    rbx,r15
    0x22a5702: je     22a5727
    0x22a5704: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5710: mov    rdi,QWORD PTR [rbx]
    0x22a5713: test   rdi,rdi
    0x22a5716: je     22a571e
    0x22a5718: mov    rax,QWORD PTR [rdi]
    0x22a571b: call   QWORD PTR [rax+0x8]
    0x22a571e: add    rbx,0x8
    0x22a5722: cmp    r15,rbx
    0x22a5725: jne    22a5710
    0x22a5727: mov    rax,QWORD PTR [r14]
    0x22a572a: mov    QWORD PTR [r14+0x8],rax
    0x22a572e: pop    rbx
    0x22a572f: pop    r14
    0x22a5731: pop    r15
    0x22a5733: ret
    */
    throw "TODO: reconstruct 0x22a56f0";
}
// XP2 pending 0x230ae80
void GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::reserve(uint32_t count) {
    /* XP2 assembly
    0x230ae80: mov    esi,esi
    0x230ae82: jmp    1eb9550 <std::__1::vector<GameCore::Definition::TechnologyPrereq*, std::__1::allocator<GameCore::Definition::TechnologyPrereq*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x230ae80";
}
// XP2 pending 0x230aeb0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::push_back(GameCore::Definition::TechnologyPrereq * value) {
    /* XP2 assembly
    0x230aeb0: push   rax
    0x230aeb1: mov    QWORD PTR [rsp],rsi
    0x230aeb5: mov    rax,QWORD PTR [rdi+0x8]
    0x230aeb9: cmp    rax,QWORD PTR [rdi+0x10]
    0x230aebd: jae    230aecd
    0x230aebf: mov    rcx,QWORD PTR [rsp]
    0x230aec3: mov    QWORD PTR [rax],rcx
    0x230aec6: add    QWORD PTR [rdi+0x8],0x8
    0x230aecb: pop    rax
    0x230aecc: ret
    0x230aecd: mov    rsi,rsp
    0x230aed0: call   1f2bb10 <void std::__1::vector<GameCore::Definition::TechnologyPrereq*, std::__1::allocator<GameCore::Definition::TechnologyPrereq*> >::__emplace_back_slow_path<GameCore::Definition::TechnologyPrereq*>(GameCore::Definition::TechnologyPrereq*&&)@plt>
    0x230aed5: pop    rax
    0x230aed6: ret
    */
    throw "TODO: reconstruct 0x230aeb0";
}
// XP2 pending 0x231e900
GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::begin() {
    /* XP2 assembly
    0x231e900: mov    rax,QWORD PTR [rdi]
    0x231e903: ret
    */
    throw "TODO: reconstruct 0x231e900";
}
// XP2 pending 0x231e910
GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::end() {
    /* XP2 assembly
    0x231e910: mov    rax,QWORD PTR [rdi+0x8]
    0x231e914: ret
    */
    throw "TODO: reconstruct 0x231e910";
}
// XP2 pending 0x23223b0
const GameCore::Definition::TechnologyPrereq * GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x23223b0: push   rbp
    0x23223b1: push   r15
    0x23223b3: push   r14
    0x23223b5: push   rbx
    0x23223b6: push   rax
    0x23223b7: mov    r14d,esi
    0x23223ba: mov    rbp,QWORD PTR [rdi]
    0x23223bd: mov    r15,QWORD PTR [rdi+0x8]
    0x23223c1: cmp    rbp,r15
    0x23223c4: je     23223ea
    0x23223c6: cs nop WORD PTR [rax+rax*1+0x0]
    0x23223d0: mov    rbx,QWORD PTR [rbp+0x0]
    0x23223d4: mov    rdi,rbx
    0x23223d7: call   1f23e10 <GameCore::Definition::TechnologyPrereq::GetDatabaseRowId() const@plt>
    0x23223dc: cmp    eax,r14d
    0x23223df: je     23223ec
    0x23223e1: add    rbp,0x8
    0x23223e5: cmp    r15,rbp
    0x23223e8: jne    23223d0
    0x23223ea: xor    ebx,ebx
    0x23223ec: mov    rax,rbx
    0x23223ef: add    rsp,0x8
    0x23223f3: pop    rbx
    0x23223f4: pop    r14
    0x23223f6: pop    r15
    0x23223f8: pop    rbp
    0x23223f9: ret
    */
    throw "TODO: reconstruct 0x23223b0";
}
// XP2 pending 0x230aea0
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyPrereq>::size() const {
    /* XP2 assembly
    0x230aea0: mov    rax,QWORD PTR [rdi+0x8]
    0x230aea4: sub    rax,QWORD PTR [rdi]
    0x230aea7: shr    rax,0x3
    0x230aeab: ret
    */
    throw "TODO: reconstruct 0x230aea0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>
// XP2 pending 0x22475b0
GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::DefinitionCollection() {
    /* XP2 assembly
    0x22475b0: xorps  xmm0,xmm0
    0x22475b3: movups XMMWORD PTR [rdi],xmm0
    0x22475b6: mov    QWORD PTR [rdi+0x10],0x0
    0x22475be: ret
    */
    throw "TODO: reconstruct 0x22475b0";
}
// XP2 pending 0x2247cb0
GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247cb0: push   rbx
    0x2247cb1: mov    rbx,rdi
    0x2247cb4: call   1e24c60 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::clear()@plt>
    0x2247cb9: mov    rdi,rbx
    0x2247cbc: pop    rbx
    0x2247cbd: jmp    1f97690 <std::__1::__vector_base<GameCore::Definition::TechnologyRandomCost*, std::__1::allocator<GameCore::Definition::TechnologyRandomCost*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247cb0";
}
// XP2 pending 0x22a5760
void GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::clear() {
    /* XP2 assembly
    0x22a5760: push   r15
    0x22a5762: push   r14
    0x22a5764: push   rbx
    0x22a5765: mov    r14,rdi
    0x22a5768: mov    rbx,QWORD PTR [r14]
    0x22a576b: mov    r15,QWORD PTR [r14+0x8]
    0x22a576f: cmp    rbx,r15
    0x22a5772: je     22a5797
    0x22a5774: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5780: mov    rdi,QWORD PTR [rbx]
    0x22a5783: test   rdi,rdi
    0x22a5786: je     22a578e
    0x22a5788: mov    rax,QWORD PTR [rdi]
    0x22a578b: call   QWORD PTR [rax+0x8]
    0x22a578e: add    rbx,0x8
    0x22a5792: cmp    r15,rbx
    0x22a5795: jne    22a5780
    0x22a5797: mov    rax,QWORD PTR [r14]
    0x22a579a: mov    QWORD PTR [r14+0x8],rax
    0x22a579e: pop    rbx
    0x22a579f: pop    r14
    0x22a57a1: pop    r15
    0x22a57a3: ret
    */
    throw "TODO: reconstruct 0x22a5760";
}
// XP2 pending 0x230b180
void GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::reserve(uint32_t count) {
    /* XP2 assembly
    0x230b180: mov    esi,esi
    0x230b182: jmp    1f2db40 <std::__1::vector<GameCore::Definition::TechnologyRandomCost*, std::__1::allocator<GameCore::Definition::TechnologyRandomCost*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x230b180";
}
// XP2 pending 0x230b1b0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::push_back(GameCore::Definition::TechnologyRandomCost * value) {
    /* XP2 assembly
    0x230b1b0: push   rax
    0x230b1b1: mov    QWORD PTR [rsp],rsi
    0x230b1b5: mov    rax,QWORD PTR [rdi+0x8]
    0x230b1b9: cmp    rax,QWORD PTR [rdi+0x10]
    0x230b1bd: jae    230b1cd
    0x230b1bf: mov    rcx,QWORD PTR [rsp]
    0x230b1c3: mov    QWORD PTR [rax],rcx
    0x230b1c6: add    QWORD PTR [rdi+0x8],0x8
    0x230b1cb: pop    rax
    0x230b1cc: ret
    0x230b1cd: mov    rsi,rsp
    0x230b1d0: call   1f3d290 <void std::__1::vector<GameCore::Definition::TechnologyRandomCost*, std::__1::allocator<GameCore::Definition::TechnologyRandomCost*> >::__emplace_back_slow_path<GameCore::Definition::TechnologyRandomCost*>(GameCore::Definition::TechnologyRandomCost*&&)@plt>
    0x230b1d5: pop    rax
    0x230b1d6: ret
    */
    throw "TODO: reconstruct 0x230b1b0";
}
// XP2 pending 0x231e930
GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::begin() {
    /* XP2 assembly
    0x231e930: mov    rax,QWORD PTR [rdi]
    0x231e933: ret
    */
    throw "TODO: reconstruct 0x231e930";
}
// XP2 pending 0x2a2e530
GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::begin() const {
    /* XP2 assembly
    0x2a2e530: mov    rax,QWORD PTR [rdi]
    0x2a2e533: ret
    */
    throw "TODO: reconstruct 0x2a2e530";
}
// XP2 pending 0x231e940
GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::end() {
    /* XP2 assembly
    0x231e940: mov    rax,QWORD PTR [rdi+0x8]
    0x231e944: ret
    */
    throw "TODO: reconstruct 0x231e940";
}
// XP2 pending 0x2a2e540
GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::end() const {
    /* XP2 assembly
    0x2a2e540: mov    rax,QWORD PTR [rdi+0x8]
    0x2a2e544: ret
    */
    throw "TODO: reconstruct 0x2a2e540";
}
// XP2 pending 0x230b1a0
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::TechnologyRandomCost>::size() const {
    /* XP2 assembly
    0x230b1a0: mov    rax,QWORD PTR [rdi+0x8]
    0x230b1a4: sub    rax,QWORD PTR [rdi]
    0x230b1a7: shr    rax,0x3
    0x230b1ab: ret
    */
    throw "TODO: reconstruct 0x230b1a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>
// XP2 pending 0x22475d0
GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::DefinitionCollection() {
    /* XP2 assembly
    0x22475d0: xorps  xmm0,xmm0
    0x22475d3: movups XMMWORD PTR [rdi],xmm0
    0x22475d6: mov    QWORD PTR [rdi+0x10],0x0
    0x22475de: ret
    */
    throw "TODO: reconstruct 0x22475d0";
}
// XP2 pending 0x2247c70
GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247c70: push   rbx
    0x2247c71: mov    rbx,rdi
    0x2247c74: call   1eeb750 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::clear()@plt>
    0x2247c79: mov    rdi,rbx
    0x2247c7c: pop    rbx
    0x2247c7d: jmp    1edee80 <std::__1::__vector_base<GameCore::Definition::Terrain_YieldChange*, std::__1::allocator<GameCore::Definition::Terrain_YieldChange*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247c70";
}
// XP2 pending 0x22a5840
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::clear() {
    /* XP2 assembly
    0x22a5840: push   r15
    0x22a5842: push   r14
    0x22a5844: push   rbx
    0x22a5845: mov    r14,rdi
    0x22a5848: mov    rbx,QWORD PTR [r14]
    0x22a584b: mov    r15,QWORD PTR [r14+0x8]
    0x22a584f: cmp    rbx,r15
    0x22a5852: je     22a5877
    0x22a5854: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5860: mov    rdi,QWORD PTR [rbx]
    0x22a5863: test   rdi,rdi
    0x22a5866: je     22a586e
    0x22a5868: mov    rax,QWORD PTR [rdi]
    0x22a586b: call   QWORD PTR [rax+0x8]
    0x22a586e: add    rbx,0x8
    0x22a5872: cmp    r15,rbx
    0x22a5875: jne    22a5860
    0x22a5877: mov    rax,QWORD PTR [r14]
    0x22a587a: mov    QWORD PTR [r14+0x8],rax
    0x22a587e: pop    rbx
    0x22a587f: pop    r14
    0x22a5881: pop    r15
    0x22a5883: ret
    */
    throw "TODO: reconstruct 0x22a5840";
}
// XP2 pending 0x230bc90
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::reserve(uint32_t count) {
    /* XP2 assembly
    0x230bc90: mov    esi,esi
    0x230bc92: jmp    1ea9820 <std::__1::vector<GameCore::Definition::Terrain_YieldChange*, std::__1::allocator<GameCore::Definition::Terrain_YieldChange*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x230bc90";
}
// XP2 pending 0x230bcc0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::push_back(GameCore::Definition::Terrain_YieldChange * value) {
    /* XP2 assembly
    0x230bcc0: push   rax
    0x230bcc1: mov    QWORD PTR [rsp],rsi
    0x230bcc5: mov    rax,QWORD PTR [rdi+0x8]
    0x230bcc9: cmp    rax,QWORD PTR [rdi+0x10]
    0x230bccd: jae    230bcdd
    0x230bccf: mov    rcx,QWORD PTR [rsp]
    0x230bcd3: mov    QWORD PTR [rax],rcx
    0x230bcd6: add    QWORD PTR [rdi+0x8],0x8
    0x230bcdb: pop    rax
    0x230bcdc: ret
    0x230bcdd: mov    rsi,rsp
    0x230bce0: call   1ec2550 <void std::__1::vector<GameCore::Definition::Terrain_YieldChange*, std::__1::allocator<GameCore::Definition::Terrain_YieldChange*> >::__emplace_back_slow_path<GameCore::Definition::Terrain_YieldChange*>(GameCore::Definition::Terrain_YieldChange*&&)@plt>
    0x230bce5: pop    rax
    0x230bce6: ret
    */
    throw "TODO: reconstruct 0x230bcc0";
}
// XP2 pending 0x231e9b0
GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::begin() {
    /* XP2 assembly
    0x231e9b0: mov    rax,QWORD PTR [rdi]
    0x231e9b3: ret
    */
    throw "TODO: reconstruct 0x231e9b0";
}
// XP2 pending 0x2bf69b0
GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::begin() const {
    /* XP2 assembly
    0x2bf69b0: mov    rax,QWORD PTR [rdi]
    0x2bf69b3: ret
    */
    throw "TODO: reconstruct 0x2bf69b0";
}
// XP2 pending 0x231e9c0
GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::end() {
    /* XP2 assembly
    0x231e9c0: mov    rax,QWORD PTR [rdi+0x8]
    0x231e9c4: ret
    */
    throw "TODO: reconstruct 0x231e9c0";
}
// XP2 pending 0x2bf69c0
GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::end() const {
    /* XP2 assembly
    0x2bf69c0: mov    rax,QWORD PTR [rdi+0x8]
    0x2bf69c4: ret
    */
    throw "TODO: reconstruct 0x2bf69c0";
}
// XP2 pending 0x23258b0
const GameCore::Definition::Terrain_YieldChange * GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x23258b0: push   rbp
    0x23258b1: push   r15
    0x23258b3: push   r14
    0x23258b5: push   rbx
    0x23258b6: push   rax
    0x23258b7: mov    r14d,esi
    0x23258ba: mov    rbp,QWORD PTR [rdi]
    0x23258bd: mov    r15,QWORD PTR [rdi+0x8]
    0x23258c1: cmp    rbp,r15
    0x23258c4: je     23258ea
    0x23258c6: cs nop WORD PTR [rax+rax*1+0x0]
    0x23258d0: mov    rbx,QWORD PTR [rbp+0x0]
    0x23258d4: mov    rdi,rbx
    0x23258d7: call   1e352c0 <GameCore::Definition::Terrain_YieldChange::GetDatabaseRowId() const@plt>
    0x23258dc: cmp    eax,r14d
    0x23258df: je     23258ec
    0x23258e1: add    rbp,0x8
    0x23258e5: cmp    r15,rbp
    0x23258e8: jne    23258d0
    0x23258ea: xor    ebx,ebx
    0x23258ec: mov    rax,rbx
    0x23258ef: add    rsp,0x8
    0x23258f3: pop    rbx
    0x23258f4: pop    r14
    0x23258f6: pop    r15
    0x23258f8: pop    rbp
    0x23258f9: ret
    */
    throw "TODO: reconstruct 0x23258b0";
}
// XP2 pending 0x230bcb0
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange>::size() const {
    /* XP2 assembly
    0x230bcb0: mov    rax,QWORD PTR [rdi+0x8]
    0x230bcb4: sub    rax,QWORD PTR [rdi]
    0x230bcb7: shr    rax,0x3
    0x230bcbb: ret
    */
    throw "TODO: reconstruct 0x230bcb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>
// XP2 pending 0x2247600
GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>::DefinitionCollection() {
    /* XP2 assembly
    0x2247600: xorps  xmm0,xmm0
    0x2247603: movups XMMWORD PTR [rdi],xmm0
    0x2247606: mov    QWORD PTR [rdi+0x10],0x0
    0x224760e: ret
    */
    throw "TODO: reconstruct 0x2247600";
}
// XP2 pending 0x2247c10
GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247c10: push   rbx
    0x2247c11: mov    rbx,rdi
    0x2247c14: call   1e1e7d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>::clear()@plt>
    0x2247c19: mov    rdi,rbx
    0x2247c1c: pop    rbx
    0x2247c1d: jmp    1e1bb60 <std::__1::__vector_base<GameCore::Definition::TraitModifier*, std::__1::allocator<GameCore::Definition::TraitModifier*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247c10";
}
// XP2 pending 0x22a5990
void GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>::clear() {
    /* XP2 assembly
    0x22a5990: push   r15
    0x22a5992: push   r14
    0x22a5994: push   rbx
    0x22a5995: mov    r14,rdi
    0x22a5998: mov    rbx,QWORD PTR [r14]
    0x22a599b: mov    r15,QWORD PTR [r14+0x8]
    0x22a599f: cmp    rbx,r15
    0x22a59a2: je     22a59c7
    0x22a59a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a59b0: mov    rdi,QWORD PTR [rbx]
    0x22a59b3: test   rdi,rdi
    0x22a59b6: je     22a59be
    0x22a59b8: mov    rax,QWORD PTR [rdi]
    0x22a59bb: call   QWORD PTR [rax+0x8]
    0x22a59be: add    rbx,0x8
    0x22a59c2: cmp    r15,rbx
    0x22a59c5: jne    22a59b0
    0x22a59c7: mov    rax,QWORD PTR [r14]
    0x22a59ca: mov    QWORD PTR [r14+0x8],rax
    0x22a59ce: pop    rbx
    0x22a59cf: pop    r14
    0x22a59d1: pop    r15
    0x22a59d3: ret
    */
    throw "TODO: reconstruct 0x22a5990";
}
// XP2 pending 0x230cff0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>::reserve(uint32_t count) {
    /* XP2 assembly
    0x230cff0: mov    esi,esi
    0x230cff2: jmp    1e69b10 <std::__1::vector<GameCore::Definition::TraitModifier*, std::__1::allocator<GameCore::Definition::TraitModifier*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x230cff0";
}
// XP2 pending 0x230d020
void GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>::push_back(GameCore::Definition::TraitModifier * value) {
    /* XP2 assembly
    0x230d020: push   rax
    0x230d021: mov    QWORD PTR [rsp],rsi
    0x230d025: mov    rax,QWORD PTR [rdi+0x8]
    0x230d029: cmp    rax,QWORD PTR [rdi+0x10]
    0x230d02d: jae    230d03d
    0x230d02f: mov    rcx,QWORD PTR [rsp]
    0x230d033: mov    QWORD PTR [rax],rcx
    0x230d036: add    QWORD PTR [rdi+0x8],0x8
    0x230d03b: pop    rax
    0x230d03c: ret
    0x230d03d: mov    rsi,rsp
    0x230d040: call   1ef24b0 <void std::__1::vector<GameCore::Definition::TraitModifier*, std::__1::allocator<GameCore::Definition::TraitModifier*> >::__emplace_back_slow_path<GameCore::Definition::TraitModifier*>(GameCore::Definition::TraitModifier*&&)@plt>
    0x230d045: pop    rax
    0x230d046: ret
    */
    throw "TODO: reconstruct 0x230d020";
}
// XP2 pending 0x231eaa0
GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>::begin() {
    /* XP2 assembly
    0x231eaa0: mov    rax,QWORD PTR [rdi]
    0x231eaa3: ret
    */
    throw "TODO: reconstruct 0x231eaa0";
}
// XP2 pending 0x231eab0
GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>::end() {
    /* XP2 assembly
    0x231eab0: mov    rax,QWORD PTR [rdi+0x8]
    0x231eab4: ret
    */
    throw "TODO: reconstruct 0x231eab0";
}
// XP2 pending 0x2323310
const GameCore::Definition::TraitModifier * GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2323310: push   rbp
    0x2323311: push   r15
    0x2323313: push   r14
    0x2323315: push   rbx
    0x2323316: push   rax
    0x2323317: mov    r14d,esi
    0x232331a: mov    rbp,QWORD PTR [rdi]
    0x232331d: mov    r15,QWORD PTR [rdi+0x8]
    0x2323321: cmp    rbp,r15
    0x2323324: je     232334a
    0x2323326: cs nop WORD PTR [rax+rax*1+0x0]
    0x2323330: mov    rbx,QWORD PTR [rbp+0x0]
    0x2323334: mov    rdi,rbx
    0x2323337: call   1e03410 <GameCore::Definition::TraitModifier::GetDatabaseRowId() const@plt>
    0x232333c: cmp    eax,r14d
    0x232333f: je     232334c
    0x2323341: add    rbp,0x8
    0x2323345: cmp    r15,rbp
    0x2323348: jne    2323330
    0x232334a: xor    ebx,ebx
    0x232334c: mov    rax,rbx
    0x232334f: add    rsp,0x8
    0x2323353: pop    rbx
    0x2323354: pop    r14
    0x2323356: pop    r15
    0x2323358: pop    rbp
    0x2323359: ret
    */
    throw "TODO: reconstruct 0x2323310";
}
// XP2 pending 0x230d010
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::TraitModifier>::size() const {
    /* XP2 assembly
    0x230d010: mov    rax,QWORD PTR [rdi+0x8]
    0x230d014: sub    rax,QWORD PTR [rdi]
    0x230d017: shr    rax,0x3
    0x230d01b: ret
    */
    throw "TODO: reconstruct 0x230d010";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>
// XP2 pending 0x2247620
GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::DefinitionCollection() {
    /* XP2 assembly
    0x2247620: xorps  xmm0,xmm0
    0x2247623: movups XMMWORD PTR [rdi],xmm0
    0x2247626: mov    QWORD PTR [rdi+0x10],0x0
    0x224762e: ret
    */
    throw "TODO: reconstruct 0x2247620";
}
// XP2 pending 0x2247bd0
GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247bd0: push   rbx
    0x2247bd1: mov    rbx,rdi
    0x2247bd4: call   1e25ca0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::clear()@plt>
    0x2247bd9: mov    rdi,rbx
    0x2247bdc: pop    rbx
    0x2247bdd: jmp    1f22520 <std::__1::__vector_base<GameCore::Definition::TurnPhase*, std::__1::allocator<GameCore::Definition::TurnPhase*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247bd0";
}
// XP2 pending 0x22a5a70
void GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::clear() {
    /* XP2 assembly
    0x22a5a70: push   r15
    0x22a5a72: push   r14
    0x22a5a74: push   rbx
    0x22a5a75: mov    r14,rdi
    0x22a5a78: mov    rbx,QWORD PTR [r14]
    0x22a5a7b: mov    r15,QWORD PTR [r14+0x8]
    0x22a5a7f: cmp    rbx,r15
    0x22a5a82: je     22a5aa7
    0x22a5a84: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5a90: mov    rdi,QWORD PTR [rbx]
    0x22a5a93: test   rdi,rdi
    0x22a5a96: je     22a5a9e
    0x22a5a98: mov    rax,QWORD PTR [rdi]
    0x22a5a9b: call   QWORD PTR [rax+0x8]
    0x22a5a9e: add    rbx,0x8
    0x22a5aa2: cmp    r15,rbx
    0x22a5aa5: jne    22a5a90
    0x22a5aa7: mov    rax,QWORD PTR [r14]
    0x22a5aaa: mov    QWORD PTR [r14+0x8],rax
    0x22a5aae: pop    rbx
    0x22a5aaf: pop    r14
    0x22a5ab1: pop    r15
    0x22a5ab3: ret
    */
    throw "TODO: reconstruct 0x22a5a70";
}
// XP2 pending 0x230db20
void GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::reserve(uint32_t count) {
    /* XP2 assembly
    0x230db20: mov    esi,esi
    0x230db22: jmp    1e05610 <std::__1::vector<GameCore::Definition::TurnPhase*, std::__1::allocator<GameCore::Definition::TurnPhase*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x230db20";
}
// XP2 pending 0x230db50
void GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::push_back(GameCore::Definition::TurnPhase * value) {
    /* XP2 assembly
    0x230db50: push   rax
    0x230db51: mov    QWORD PTR [rsp],rsi
    0x230db55: mov    rax,QWORD PTR [rdi+0x8]
    0x230db59: cmp    rax,QWORD PTR [rdi+0x10]
    0x230db5d: jae    230db6d
    0x230db5f: mov    rcx,QWORD PTR [rsp]
    0x230db63: mov    QWORD PTR [rax],rcx
    0x230db66: add    QWORD PTR [rdi+0x8],0x8
    0x230db6b: pop    rax
    0x230db6c: ret
    0x230db6d: mov    rsi,rsp
    0x230db70: call   1ece5e0 <void std::__1::vector<GameCore::Definition::TurnPhase*, std::__1::allocator<GameCore::Definition::TurnPhase*> >::__emplace_back_slow_path<GameCore::Definition::TurnPhase*>(GameCore::Definition::TurnPhase*&&)@plt>
    0x230db75: pop    rax
    0x230db76: ret
    */
    throw "TODO: reconstruct 0x230db50";
}
// XP2 pending 0x231eb30
GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::begin() {
    /* XP2 assembly
    0x231eb30: mov    rax,QWORD PTR [rdi]
    0x231eb33: ret
    */
    throw "TODO: reconstruct 0x231eb30";
}
// XP2 pending 0x2a55cd0
GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::begin() const {
    /* XP2 assembly
    0x2a55cd0: mov    rax,QWORD PTR [rdi]
    0x2a55cd3: ret
    */
    throw "TODO: reconstruct 0x2a55cd0";
}
// XP2 pending 0x231eb40
GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::end() {
    /* XP2 assembly
    0x231eb40: mov    rax,QWORD PTR [rdi+0x8]
    0x231eb44: ret
    */
    throw "TODO: reconstruct 0x231eb40";
}
// XP2 pending 0x2a55ce0
GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::end() const {
    /* XP2 assembly
    0x2a55ce0: mov    rax,QWORD PTR [rdi+0x8]
    0x2a55ce4: ret
    */
    throw "TODO: reconstruct 0x2a55ce0";
}
// XP2 pending 0x230db40
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::TurnPhase>::size() const {
    /* XP2 assembly
    0x230db40: mov    rax,QWORD PTR [rdi+0x8]
    0x230db44: sub    rax,QWORD PTR [rdi]
    0x230db47: shr    rax,0x3
    0x230db4b: ret
    */
    throw "TODO: reconstruct 0x230db40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>
// XP2 pending 0x22476d0
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>::DefinitionCollection() {
    /* XP2 assembly
    0x22476d0: xorps  xmm0,xmm0
    0x22476d3: movups XMMWORD PTR [rdi],xmm0
    0x22476d6: mov    QWORD PTR [rdi+0x10],0x0
    0x22476de: ret
    */
    throw "TODO: reconstruct 0x22476d0";
}
// XP2 pending 0x2247a70
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247a70: push   rbx
    0x2247a71: mov    rbx,rdi
    0x2247a74: call   1e41df0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>::clear()@plt>
    0x2247a79: mov    rdi,rbx
    0x2247a7c: pop    rbx
    0x2247a7d: jmp    1eefdd0 <std::__1::__vector_base<GameCore::Definition::UnitAbilityModifier*, std::__1::allocator<GameCore::Definition::UnitAbilityModifier*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247a70";
}
// XP2 pending 0x22a5f40
void GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>::clear() {
    /* XP2 assembly
    0x22a5f40: push   r15
    0x22a5f42: push   r14
    0x22a5f44: push   rbx
    0x22a5f45: mov    r14,rdi
    0x22a5f48: mov    rbx,QWORD PTR [r14]
    0x22a5f4b: mov    r15,QWORD PTR [r14+0x8]
    0x22a5f4f: cmp    rbx,r15
    0x22a5f52: je     22a5f77
    0x22a5f54: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5f60: mov    rdi,QWORD PTR [rbx]
    0x22a5f63: test   rdi,rdi
    0x22a5f66: je     22a5f6e
    0x22a5f68: mov    rax,QWORD PTR [rdi]
    0x22a5f6b: call   QWORD PTR [rax+0x8]
    0x22a5f6e: add    rbx,0x8
    0x22a5f72: cmp    r15,rbx
    0x22a5f75: jne    22a5f60
    0x22a5f77: mov    rax,QWORD PTR [r14]
    0x22a5f7a: mov    QWORD PTR [r14+0x8],rax
    0x22a5f7e: pop    rbx
    0x22a5f7f: pop    r14
    0x22a5f81: pop    r15
    0x22a5f83: ret
    */
    throw "TODO: reconstruct 0x22a5f40";
}
// XP2 pending 0x2312560
void GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2312560: mov    esi,esi
    0x2312562: jmp    1f81c70 <std::__1::vector<GameCore::Definition::UnitAbilityModifier*, std::__1::allocator<GameCore::Definition::UnitAbilityModifier*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2312560";
}
// XP2 pending 0x2312590
void GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>::push_back(GameCore::Definition::UnitAbilityModifier * value) {
    /* XP2 assembly
    0x2312590: push   rax
    0x2312591: mov    QWORD PTR [rsp],rsi
    0x2312595: mov    rax,QWORD PTR [rdi+0x8]
    0x2312599: cmp    rax,QWORD PTR [rdi+0x10]
    0x231259d: jae    23125ad
    0x231259f: mov    rcx,QWORD PTR [rsp]
    0x23125a3: mov    QWORD PTR [rax],rcx
    0x23125a6: add    QWORD PTR [rdi+0x8],0x8
    0x23125ab: pop    rax
    0x23125ac: ret
    0x23125ad: mov    rsi,rsp
    0x23125b0: call   1e96cb0 <void std::__1::vector<GameCore::Definition::UnitAbilityModifier*, std::__1::allocator<GameCore::Definition::UnitAbilityModifier*> >::__emplace_back_slow_path<GameCore::Definition::UnitAbilityModifier*>(GameCore::Definition::UnitAbilityModifier*&&)@plt>
    0x23125b5: pop    rax
    0x23125b6: ret
    */
    throw "TODO: reconstruct 0x2312590";
}
// XP2 pending 0x231eea0
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>::begin() {
    /* XP2 assembly
    0x231eea0: mov    rax,QWORD PTR [rdi]
    0x231eea3: ret
    */
    throw "TODO: reconstruct 0x231eea0";
}
// XP2 pending 0x231eeb0
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>::end() {
    /* XP2 assembly
    0x231eeb0: mov    rax,QWORD PTR [rdi+0x8]
    0x231eeb4: ret
    */
    throw "TODO: reconstruct 0x231eeb0";
}
// XP2 pending 0x23249b0
const GameCore::Definition::UnitAbilityModifier * GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x23249b0: push   rbp
    0x23249b1: push   r15
    0x23249b3: push   r14
    0x23249b5: push   rbx
    0x23249b6: push   rax
    0x23249b7: mov    r14d,esi
    0x23249ba: mov    rbp,QWORD PTR [rdi]
    0x23249bd: mov    r15,QWORD PTR [rdi+0x8]
    0x23249c1: cmp    rbp,r15
    0x23249c4: je     23249ea
    0x23249c6: cs nop WORD PTR [rax+rax*1+0x0]
    0x23249d0: mov    rbx,QWORD PTR [rbp+0x0]
    0x23249d4: mov    rdi,rbx
    0x23249d7: call   1e71e80 <GameCore::Definition::UnitAbilityModifier::GetDatabaseRowId() const@plt>
    0x23249dc: cmp    eax,r14d
    0x23249df: je     23249ec
    0x23249e1: add    rbp,0x8
    0x23249e5: cmp    r15,rbp
    0x23249e8: jne    23249d0
    0x23249ea: xor    ebx,ebx
    0x23249ec: mov    rax,rbx
    0x23249ef: add    rsp,0x8
    0x23249f3: pop    rbx
    0x23249f4: pop    r14
    0x23249f6: pop    r15
    0x23249f8: pop    rbp
    0x23249f9: ret
    */
    throw "TODO: reconstruct 0x23249b0";
}
// XP2 pending 0x2312580
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAbilityModifier>::size() const {
    /* XP2 assembly
    0x2312580: mov    rax,QWORD PTR [rdi+0x8]
    0x2312584: sub    rax,QWORD PTR [rdi]
    0x2312587: shr    rax,0x3
    0x231258b: ret
    */
    throw "TODO: reconstruct 0x2312580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>
// XP2 pending 0x22476e0
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::DefinitionCollection() {
    /* XP2 assembly
    0x22476e0: xorps  xmm0,xmm0
    0x22476e3: movups XMMWORD PTR [rdi],xmm0
    0x22476e6: mov    QWORD PTR [rdi+0x10],0x0
    0x22476ee: ret
    */
    throw "TODO: reconstruct 0x22476e0";
}
// XP2 pending 0x2247a50
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247a50: push   rbx
    0x2247a51: mov    rbx,rdi
    0x2247a54: call   1f4ec20 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::clear()@plt>
    0x2247a59: mov    rdi,rbx
    0x2247a5c: pop    rbx
    0x2247a5d: jmp    1f39e60 <std::__1::__vector_base<GameCore::Definition::UnitAiInfo*, std::__1::allocator<GameCore::Definition::UnitAiInfo*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247a50";
}
// XP2 pending 0x22a5fb0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::clear() {
    /* XP2 assembly
    0x22a5fb0: push   r15
    0x22a5fb2: push   r14
    0x22a5fb4: push   rbx
    0x22a5fb5: mov    r14,rdi
    0x22a5fb8: mov    rbx,QWORD PTR [r14]
    0x22a5fbb: mov    r15,QWORD PTR [r14+0x8]
    0x22a5fbf: cmp    rbx,r15
    0x22a5fc2: je     22a5fe7
    0x22a5fc4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5fd0: mov    rdi,QWORD PTR [rbx]
    0x22a5fd3: test   rdi,rdi
    0x22a5fd6: je     22a5fde
    0x22a5fd8: mov    rax,QWORD PTR [rdi]
    0x22a5fdb: call   QWORD PTR [rax+0x8]
    0x22a5fde: add    rbx,0x8
    0x22a5fe2: cmp    r15,rbx
    0x22a5fe5: jne    22a5fd0
    0x22a5fe7: mov    rax,QWORD PTR [r14]
    0x22a5fea: mov    QWORD PTR [r14+0x8],rax
    0x22a5fee: pop    rbx
    0x22a5fef: pop    r14
    0x22a5ff1: pop    r15
    0x22a5ff3: ret
    */
    throw "TODO: reconstruct 0x22a5fb0";
}
// XP2 pending 0x2312860
void GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2312860: mov    esi,esi
    0x2312862: jmp    1e71f20 <std::__1::vector<GameCore::Definition::UnitAiInfo*, std::__1::allocator<GameCore::Definition::UnitAiInfo*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2312860";
}
// XP2 pending 0x2312880
void GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::push_back(GameCore::Definition::UnitAiInfo * value) {
    /* XP2 assembly
    0x2312880: push   rax
    0x2312881: mov    QWORD PTR [rsp],rsi
    0x2312885: mov    rax,QWORD PTR [rdi+0x8]
    0x2312889: cmp    rax,QWORD PTR [rdi+0x10]
    0x231288d: jae    231289d
    0x231288f: mov    rcx,QWORD PTR [rsp]
    0x2312893: mov    QWORD PTR [rax],rcx
    0x2312896: add    QWORD PTR [rdi+0x8],0x8
    0x231289b: pop    rax
    0x231289c: ret
    0x231289d: mov    rsi,rsp
    0x23128a0: call   1f10ba0 <void std::__1::vector<GameCore::Definition::UnitAiInfo*, std::__1::allocator<GameCore::Definition::UnitAiInfo*> >::__emplace_back_slow_path<GameCore::Definition::UnitAiInfo*>(GameCore::Definition::UnitAiInfo*&&)@plt>
    0x23128a5: pop    rax
    0x23128a6: ret
    */
    throw "TODO: reconstruct 0x2312880";
}
// XP2 pending 0x231eed0
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::begin() {
    /* XP2 assembly
    0x231eed0: mov    rax,QWORD PTR [rdi]
    0x231eed3: ret
    */
    throw "TODO: reconstruct 0x231eed0";
}
// XP2 pending 0x231eee0
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::end() {
    /* XP2 assembly
    0x231eee0: mov    rax,QWORD PTR [rdi+0x8]
    0x231eee4: ret
    */
    throw "TODO: reconstruct 0x231eee0";
}
// XP2 pending 0x2702bc0
const GameCore::Definition::UnitAiInfo * GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::At(uint32_t index) const {
    /* XP2 assembly
    0x2702bc0: mov    eax,esi
    0x2702bc2: mov    rcx,QWORD PTR [rdi+0x8]
    0x2702bc6: sub    rcx,QWORD PTR [rdi]
    0x2702bc9: sar    rcx,0x3
    0x2702bcd: cmp    rcx,rax
    0x2702bd0: jbe    2702bda
    0x2702bd2: mov    rcx,QWORD PTR [rdi]
    0x2702bd5: mov    rax,QWORD PTR [rcx+rax*8]
    0x2702bd9: ret
    0x2702bda: xor    eax,eax
    0x2702bdc: ret
    */
    throw "TODO: reconstruct 0x2702bc0";
}
// XP2 pending 0x2323870
const GameCore::Definition::UnitAiInfo * GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2323870: push   rbp
    0x2323871: push   r15
    0x2323873: push   r14
    0x2323875: push   rbx
    0x2323876: push   rax
    0x2323877: mov    r14d,esi
    0x232387a: mov    rbp,QWORD PTR [rdi]
    0x232387d: mov    r15,QWORD PTR [rdi+0x8]
    0x2323881: cmp    rbp,r15
    0x2323884: je     23238aa
    0x2323886: cs nop WORD PTR [rax+rax*1+0x0]
    0x2323890: mov    rbx,QWORD PTR [rbp+0x0]
    0x2323894: mov    rdi,rbx
    0x2323897: call   1f36440 <GameCore::Definition::UnitAiInfo::GetDatabaseRowId() const@plt>
    0x232389c: cmp    eax,r14d
    0x232389f: je     23238ac
    0x23238a1: add    rbp,0x8
    0x23238a5: cmp    r15,rbp
    0x23238a8: jne    2323890
    0x23238aa: xor    ebx,ebx
    0x23238ac: mov    rax,rbx
    0x23238af: add    rsp,0x8
    0x23238b3: pop    rbx
    0x23238b4: pop    r14
    0x23238b6: pop    r15
    0x23238b8: pop    rbp
    0x23238b9: ret
    */
    throw "TODO: reconstruct 0x2323870";
}
// XP2 pending 0x21c1520
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::size() const {
    /* XP2 assembly
    0x21c1520: mov    rax,QWORD PTR [rdi+0x8]
    0x21c1524: sub    rax,QWORD PTR [rdi]
    0x21c1527: shr    rax,0x3
    0x21c152b: ret
    */
    throw "TODO: reconstruct 0x21c1520";
}
// XP2 pending 0x21c0f60
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::GetCount() const {
    /* XP2 assembly
    0x21c0f60: jmp    1e02c00 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitAiInfo>::size() const@plt>
    */
    throw "TODO: reconstruct 0x21c0f60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>
// XP2 pending 0x2247700
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>::DefinitionCollection() {
    /* XP2 assembly
    0x2247700: xorps  xmm0,xmm0
    0x2247703: movups XMMWORD PTR [rdi],xmm0
    0x2247706: mov    QWORD PTR [rdi+0x10],0x0
    0x224770e: ret
    */
    throw "TODO: reconstruct 0x2247700";
}
// XP2 pending 0x2247a10
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247a10: push   rbx
    0x2247a11: mov    rbx,rdi
    0x2247a14: call   1ec3890 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>::clear()@plt>
    0x2247a19: mov    rdi,rbx
    0x2247a1c: pop    rbx
    0x2247a1d: jmp    1f1b140 <std::__1::__vector_base<GameCore::Definition::UnitCapture*, std::__1::allocator<GameCore::Definition::UnitCapture*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247a10";
}
// XP2 pending 0x22a6090
void GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>::clear() {
    /* XP2 assembly
    0x22a6090: push   r15
    0x22a6092: push   r14
    0x22a6094: push   rbx
    0x22a6095: mov    r14,rdi
    0x22a6098: mov    rbx,QWORD PTR [r14]
    0x22a609b: mov    r15,QWORD PTR [r14+0x8]
    0x22a609f: cmp    rbx,r15
    0x22a60a2: je     22a60c7
    0x22a60a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a60b0: mov    rdi,QWORD PTR [rbx]
    0x22a60b3: test   rdi,rdi
    0x22a60b6: je     22a60be
    0x22a60b8: mov    rax,QWORD PTR [rdi]
    0x22a60bb: call   QWORD PTR [rax+0x8]
    0x22a60be: add    rbx,0x8
    0x22a60c2: cmp    r15,rbx
    0x22a60c5: jne    22a60b0
    0x22a60c7: mov    rax,QWORD PTR [r14]
    0x22a60ca: mov    QWORD PTR [r14+0x8],rax
    0x22a60ce: pop    rbx
    0x22a60cf: pop    r14
    0x22a60d1: pop    r15
    0x22a60d3: ret
    */
    throw "TODO: reconstruct 0x22a6090";
}
// XP2 pending 0x2313370
void GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2313370: mov    esi,esi
    0x2313372: jmp    1f3bed0 <std::__1::vector<GameCore::Definition::UnitCapture*, std::__1::allocator<GameCore::Definition::UnitCapture*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2313370";
}
// XP2 pending 0x23133a0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>::push_back(GameCore::Definition::UnitCapture * value) {
    /* XP2 assembly
    0x23133a0: push   rax
    0x23133a1: mov    QWORD PTR [rsp],rsi
    0x23133a5: mov    rax,QWORD PTR [rdi+0x8]
    0x23133a9: cmp    rax,QWORD PTR [rdi+0x10]
    0x23133ad: jae    23133bd
    0x23133af: mov    rcx,QWORD PTR [rsp]
    0x23133b3: mov    QWORD PTR [rax],rcx
    0x23133b6: add    QWORD PTR [rdi+0x8],0x8
    0x23133bb: pop    rax
    0x23133bc: ret
    0x23133bd: mov    rsi,rsp
    0x23133c0: call   1f65150 <void std::__1::vector<GameCore::Definition::UnitCapture*, std::__1::allocator<GameCore::Definition::UnitCapture*> >::__emplace_back_slow_path<GameCore::Definition::UnitCapture*>(GameCore::Definition::UnitCapture*&&)@plt>
    0x23133c5: pop    rax
    0x23133c6: ret
    */
    throw "TODO: reconstruct 0x23133a0";
}
// XP2 pending 0x231ef60
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>::begin() {
    /* XP2 assembly
    0x231ef60: mov    rax,QWORD PTR [rdi]
    0x231ef63: ret
    */
    throw "TODO: reconstruct 0x231ef60";
}
// XP2 pending 0x231ef70
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>::end() {
    /* XP2 assembly
    0x231ef70: mov    rax,QWORD PTR [rdi+0x8]
    0x231ef74: ret
    */
    throw "TODO: reconstruct 0x231ef70";
}
// XP2 pending 0x2323fa0
const GameCore::Definition::UnitCapture * GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2323fa0: push   rbp
    0x2323fa1: push   r15
    0x2323fa3: push   r14
    0x2323fa5: push   rbx
    0x2323fa6: push   rax
    0x2323fa7: mov    r14d,esi
    0x2323faa: mov    rbp,QWORD PTR [rdi]
    0x2323fad: mov    r15,QWORD PTR [rdi+0x8]
    0x2323fb1: cmp    rbp,r15
    0x2323fb4: je     2323fda
    0x2323fb6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2323fc0: mov    rbx,QWORD PTR [rbp+0x0]
    0x2323fc4: mov    rdi,rbx
    0x2323fc7: call   1e756b0 <GameCore::Definition::UnitCapture::GetDatabaseRowId() const@plt>
    0x2323fcc: cmp    eax,r14d
    0x2323fcf: je     2323fdc
    0x2323fd1: add    rbp,0x8
    0x2323fd5: cmp    r15,rbp
    0x2323fd8: jne    2323fc0
    0x2323fda: xor    ebx,ebx
    0x2323fdc: mov    rax,rbx
    0x2323fdf: add    rsp,0x8
    0x2323fe3: pop    rbx
    0x2323fe4: pop    r14
    0x2323fe6: pop    r15
    0x2323fe8: pop    rbp
    0x2323fe9: ret
    */
    throw "TODO: reconstruct 0x2323fa0";
}
// XP2 pending 0x2313390
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitCapture>::size() const {
    /* XP2 assembly
    0x2313390: mov    rax,QWORD PTR [rdi+0x8]
    0x2313394: sub    rax,QWORD PTR [rdi]
    0x2313397: shr    rax,0x3
    0x231339b: ret
    */
    throw "TODO: reconstruct 0x2313390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>
// XP2 pending 0x2247760
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::DefinitionCollection() {
    /* XP2 assembly
    0x2247760: xorps  xmm0,xmm0
    0x2247763: movups XMMWORD PTR [rdi],xmm0
    0x2247766: mov    QWORD PTR [rdi+0x10],0x0
    0x224776e: ret
    */
    throw "TODO: reconstruct 0x2247760";
}
// XP2 pending 0x2247950
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247950: push   rbx
    0x2247951: mov    rbx,rdi
    0x2247954: call   1e036c0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::clear()@plt>
    0x2247959: mov    rdi,rbx
    0x224795c: pop    rbx
    0x224795d: jmp    1faa050 <std::__1::__vector_base<GameCore::Definition::UnitPromotionPrereq*, std::__1::allocator<GameCore::Definition::UnitPromotionPrereq*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247950";
}
// XP2 pending 0x22a6330
void GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::clear() {
    /* XP2 assembly
    0x22a6330: push   r15
    0x22a6332: push   r14
    0x22a6334: push   rbx
    0x22a6335: mov    r14,rdi
    0x22a6338: mov    rbx,QWORD PTR [r14]
    0x22a633b: mov    r15,QWORD PTR [r14+0x8]
    0x22a633f: cmp    rbx,r15
    0x22a6342: je     22a6367
    0x22a6344: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a6350: mov    rdi,QWORD PTR [rbx]
    0x22a6353: test   rdi,rdi
    0x22a6356: je     22a635e
    0x22a6358: mov    rax,QWORD PTR [rdi]
    0x22a635b: call   QWORD PTR [rax+0x8]
    0x22a635e: add    rbx,0x8
    0x22a6362: cmp    r15,rbx
    0x22a6365: jne    22a6350
    0x22a6367: mov    rax,QWORD PTR [r14]
    0x22a636a: mov    QWORD PTR [r14+0x8],rax
    0x22a636e: pop    rbx
    0x22a636f: pop    r14
    0x22a6371: pop    r15
    0x22a6373: ret
    */
    throw "TODO: reconstruct 0x22a6330";
}
// XP2 pending 0x2315f20
void GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2315f20: mov    esi,esi
    0x2315f22: jmp    1ec93a0 <std::__1::vector<GameCore::Definition::UnitPromotionPrereq*, std::__1::allocator<GameCore::Definition::UnitPromotionPrereq*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2315f20";
}
// XP2 pending 0x2315f50
void GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::push_back(GameCore::Definition::UnitPromotionPrereq * value) {
    /* XP2 assembly
    0x2315f50: push   rax
    0x2315f51: mov    QWORD PTR [rsp],rsi
    0x2315f55: mov    rax,QWORD PTR [rdi+0x8]
    0x2315f59: cmp    rax,QWORD PTR [rdi+0x10]
    0x2315f5d: jae    2315f6d
    0x2315f5f: mov    rcx,QWORD PTR [rsp]
    0x2315f63: mov    QWORD PTR [rax],rcx
    0x2315f66: add    QWORD PTR [rdi+0x8],0x8
    0x2315f6b: pop    rax
    0x2315f6c: ret
    0x2315f6d: mov    rsi,rsp
    0x2315f70: call   1f53dc0 <void std::__1::vector<GameCore::Definition::UnitPromotionPrereq*, std::__1::allocator<GameCore::Definition::UnitPromotionPrereq*> >::__emplace_back_slow_path<GameCore::Definition::UnitPromotionPrereq*>(GameCore::Definition::UnitPromotionPrereq*&&)@plt>
    0x2315f75: pop    rax
    0x2315f76: ret
    */
    throw "TODO: reconstruct 0x2315f50";
}
// XP2 pending 0x231f150
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::begin() {
    /* XP2 assembly
    0x231f150: mov    rax,QWORD PTR [rdi]
    0x231f153: ret
    */
    throw "TODO: reconstruct 0x231f150";
}
// XP2 pending 0x231f160
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::end() {
    /* XP2 assembly
    0x231f160: mov    rax,QWORD PTR [rdi+0x8]
    0x231f164: ret
    */
    throw "TODO: reconstruct 0x231f160";
}
// XP2 pending 0x2324f00
const GameCore::Definition::UnitPromotionPrereq * GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2324f00: push   rbp
    0x2324f01: push   r15
    0x2324f03: push   r14
    0x2324f05: push   rbx
    0x2324f06: push   rax
    0x2324f07: mov    r14d,esi
    0x2324f0a: mov    rbp,QWORD PTR [rdi]
    0x2324f0d: mov    r15,QWORD PTR [rdi+0x8]
    0x2324f11: cmp    rbp,r15
    0x2324f14: je     2324f3a
    0x2324f16: cs nop WORD PTR [rax+rax*1+0x0]
    0x2324f20: mov    rbx,QWORD PTR [rbp+0x0]
    0x2324f24: mov    rdi,rbx
    0x2324f27: call   1fa6fb0 <GameCore::Definition::UnitPromotionPrereq::GetDatabaseRowId() const@plt>
    0x2324f2c: cmp    eax,r14d
    0x2324f2f: je     2324f3c
    0x2324f31: add    rbp,0x8
    0x2324f35: cmp    r15,rbp
    0x2324f38: jne    2324f20
    0x2324f3a: xor    ebx,ebx
    0x2324f3c: mov    rax,rbx
    0x2324f3f: add    rsp,0x8
    0x2324f43: pop    rbx
    0x2324f44: pop    r14
    0x2324f46: pop    r15
    0x2324f48: pop    rbp
    0x2324f49: ret
    */
    throw "TODO: reconstruct 0x2324f00";
}
// XP2 pending 0x2315f40
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitPromotionPrereq>::size() const {
    /* XP2 assembly
    0x2315f40: mov    rax,QWORD PTR [rdi+0x8]
    0x2315f44: sub    rax,QWORD PTR [rdi]
    0x2315f47: shr    rax,0x3
    0x2315f4b: ret
    */
    throw "TODO: reconstruct 0x2315f40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>
// XP2 pending 0x2247780
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::DefinitionCollection() {
    /* XP2 assembly
    0x2247780: xorps  xmm0,xmm0
    0x2247783: movups XMMWORD PTR [rdi],xmm0
    0x2247786: mov    QWORD PTR [rdi+0x10],0x0
    0x224778e: ret
    */
    throw "TODO: reconstruct 0x2247780";
}
// XP2 pending 0x2247910
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247910: push   rbx
    0x2247911: mov    rbx,rdi
    0x2247914: call   1f7b640 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::clear()@plt>
    0x2247919: mov    rdi,rbx
    0x224791c: pop    rbx
    0x224791d: jmp    1eb2f50 <std::__1::__vector_base<GameCore::Definition::UnitRetreat_XP1*, std::__1::allocator<GameCore::Definition::UnitRetreat_XP1*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247910";
}
// XP2 pending 0x22a6410
void GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::clear() {
    /* XP2 assembly
    0x22a6410: push   r15
    0x22a6412: push   r14
    0x22a6414: push   rbx
    0x22a6415: mov    r14,rdi
    0x22a6418: mov    rbx,QWORD PTR [r14]
    0x22a641b: mov    r15,QWORD PTR [r14+0x8]
    0x22a641f: cmp    rbx,r15
    0x22a6422: je     22a6447
    0x22a6424: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a6430: mov    rdi,QWORD PTR [rbx]
    0x22a6433: test   rdi,rdi
    0x22a6436: je     22a643e
    0x22a6438: mov    rax,QWORD PTR [rdi]
    0x22a643b: call   QWORD PTR [rax+0x8]
    0x22a643e: add    rbx,0x8
    0x22a6442: cmp    r15,rbx
    0x22a6445: jne    22a6430
    0x22a6447: mov    rax,QWORD PTR [r14]
    0x22a644a: mov    QWORD PTR [r14+0x8],rax
    0x22a644e: pop    rbx
    0x22a644f: pop    r14
    0x22a6451: pop    r15
    0x22a6453: ret
    */
    throw "TODO: reconstruct 0x22a6410";
}
// XP2 pending 0x2316a50
void GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2316a50: mov    esi,esi
    0x2316a52: jmp    1e49750 <std::__1::vector<GameCore::Definition::UnitRetreat_XP1*, std::__1::allocator<GameCore::Definition::UnitRetreat_XP1*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2316a50";
}
// XP2 pending 0x2316a80
void GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::push_back(GameCore::Definition::UnitRetreat_XP1 * value) {
    /* XP2 assembly
    0x2316a80: push   rax
    0x2316a81: mov    QWORD PTR [rsp],rsi
    0x2316a85: mov    rax,QWORD PTR [rdi+0x8]
    0x2316a89: cmp    rax,QWORD PTR [rdi+0x10]
    0x2316a8d: jae    2316a9d
    0x2316a8f: mov    rcx,QWORD PTR [rsp]
    0x2316a93: mov    QWORD PTR [rax],rcx
    0x2316a96: add    QWORD PTR [rdi+0x8],0x8
    0x2316a9b: pop    rax
    0x2316a9c: ret
    0x2316a9d: mov    rsi,rsp
    0x2316aa0: call   1eedc30 <void std::__1::vector<GameCore::Definition::UnitRetreat_XP1*, std::__1::allocator<GameCore::Definition::UnitRetreat_XP1*> >::__emplace_back_slow_path<GameCore::Definition::UnitRetreat_XP1*>(GameCore::Definition::UnitRetreat_XP1*&&)@plt>
    0x2316aa5: pop    rax
    0x2316aa6: ret
    */
    throw "TODO: reconstruct 0x2316a80";
}
// XP2 pending 0x231f1e0
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::begin() {
    /* XP2 assembly
    0x231f1e0: mov    rax,QWORD PTR [rdi]
    0x231f1e3: ret
    */
    throw "TODO: reconstruct 0x231f1e0";
}
// XP2 pending 0x28e0580
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::begin() const {
    /* XP2 assembly
    0x28e0580: mov    rax,QWORD PTR [rdi]
    0x28e0583: ret
    */
    throw "TODO: reconstruct 0x28e0580";
}
// XP2 pending 0x231f1f0
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::end() {
    /* XP2 assembly
    0x231f1f0: mov    rax,QWORD PTR [rdi+0x8]
    0x231f1f4: ret
    */
    throw "TODO: reconstruct 0x231f1f0";
}
// XP2 pending 0x28e0590
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::end() const {
    /* XP2 assembly
    0x28e0590: mov    rax,QWORD PTR [rdi+0x8]
    0x28e0594: ret
    */
    throw "TODO: reconstruct 0x28e0590";
}
// XP2 pending 0x2316a70
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitRetreat_XP1>::size() const {
    /* XP2 assembly
    0x2316a70: mov    rax,QWORD PTR [rdi+0x8]
    0x2316a74: sub    rax,QWORD PTR [rdi]
    0x2316a77: shr    rax,0x3
    0x2316a7b: ret
    */
    throw "TODO: reconstruct 0x2316a70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>
// XP2 pending 0x2247790
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::DefinitionCollection() {
    /* XP2 assembly
    0x2247790: xorps  xmm0,xmm0
    0x2247793: movups XMMWORD PTR [rdi],xmm0
    0x2247796: mov    QWORD PTR [rdi+0x10],0x0
    0x224779e: ret
    */
    throw "TODO: reconstruct 0x2247790";
}
// XP2 pending 0x22478f0
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::~DefinitionCollection() {
    /* XP2 assembly
    0x22478f0: push   rbx
    0x22478f1: mov    rbx,rdi
    0x22478f4: call   1f795d0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::clear()@plt>
    0x22478f9: mov    rdi,rbx
    0x22478fc: pop    rbx
    0x22478fd: jmp    1f40da0 <std::__1::__vector_base<GameCore::Definition::UnitUpgrade*, std::__1::allocator<GameCore::Definition::UnitUpgrade*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22478f0";
}
// XP2 pending 0x22a6480
void GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::clear() {
    /* XP2 assembly
    0x22a6480: push   r15
    0x22a6482: push   r14
    0x22a6484: push   rbx
    0x22a6485: mov    r14,rdi
    0x22a6488: mov    rbx,QWORD PTR [r14]
    0x22a648b: mov    r15,QWORD PTR [r14+0x8]
    0x22a648f: cmp    rbx,r15
    0x22a6492: je     22a64b7
    0x22a6494: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a64a0: mov    rdi,QWORD PTR [rbx]
    0x22a64a3: test   rdi,rdi
    0x22a64a6: je     22a64ae
    0x22a64a8: mov    rax,QWORD PTR [rdi]
    0x22a64ab: call   QWORD PTR [rax+0x8]
    0x22a64ae: add    rbx,0x8
    0x22a64b2: cmp    r15,rbx
    0x22a64b5: jne    22a64a0
    0x22a64b7: mov    rax,QWORD PTR [r14]
    0x22a64ba: mov    QWORD PTR [r14+0x8],rax
    0x22a64be: pop    rbx
    0x22a64bf: pop    r14
    0x22a64c1: pop    r15
    0x22a64c3: ret
    */
    throw "TODO: reconstruct 0x22a6480";
}
// XP2 pending 0x2316d50
void GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2316d50: mov    esi,esi
    0x2316d52: jmp    1f02610 <std::__1::vector<GameCore::Definition::UnitUpgrade*, std::__1::allocator<GameCore::Definition::UnitUpgrade*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2316d50";
}
// XP2 pending 0x2316d80
void GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::push_back(GameCore::Definition::UnitUpgrade * value) {
    /* XP2 assembly
    0x2316d80: push   rax
    0x2316d81: mov    QWORD PTR [rsp],rsi
    0x2316d85: mov    rax,QWORD PTR [rdi+0x8]
    0x2316d89: cmp    rax,QWORD PTR [rdi+0x10]
    0x2316d8d: jae    2316d9d
    0x2316d8f: mov    rcx,QWORD PTR [rsp]
    0x2316d93: mov    QWORD PTR [rax],rcx
    0x2316d96: add    QWORD PTR [rdi+0x8],0x8
    0x2316d9b: pop    rax
    0x2316d9c: ret
    0x2316d9d: mov    rsi,rsp
    0x2316da0: call   1f20030 <void std::__1::vector<GameCore::Definition::UnitUpgrade*, std::__1::allocator<GameCore::Definition::UnitUpgrade*> >::__emplace_back_slow_path<GameCore::Definition::UnitUpgrade*>(GameCore::Definition::UnitUpgrade*&&)@plt>
    0x2316da5: pop    rax
    0x2316da6: ret
    */
    throw "TODO: reconstruct 0x2316d80";
}
// XP2 pending 0x231f210
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::begin() {
    /* XP2 assembly
    0x231f210: mov    rax,QWORD PTR [rdi]
    0x231f213: ret
    */
    throw "TODO: reconstruct 0x231f210";
}
// XP2 pending 0x231f220
GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::end() {
    /* XP2 assembly
    0x231f220: mov    rax,QWORD PTR [rdi+0x8]
    0x231f224: ret
    */
    throw "TODO: reconstruct 0x231f220";
}
// XP2 pending 0x2323bf0
const GameCore::Definition::UnitUpgrade * GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2323bf0: push   rbp
    0x2323bf1: push   r15
    0x2323bf3: push   r14
    0x2323bf5: push   rbx
    0x2323bf6: push   rax
    0x2323bf7: mov    r14d,esi
    0x2323bfa: mov    rbp,QWORD PTR [rdi]
    0x2323bfd: mov    r15,QWORD PTR [rdi+0x8]
    0x2323c01: cmp    rbp,r15
    0x2323c04: je     2323c2a
    0x2323c06: cs nop WORD PTR [rax+rax*1+0x0]
    0x2323c10: mov    rbx,QWORD PTR [rbp+0x0]
    0x2323c14: mov    rdi,rbx
    0x2323c17: call   1f17150 <GameCore::Definition::UnitUpgrade::GetDatabaseRowId() const@plt>
    0x2323c1c: cmp    eax,r14d
    0x2323c1f: je     2323c2c
    0x2323c21: add    rbp,0x8
    0x2323c25: cmp    r15,rbp
    0x2323c28: jne    2323c10
    0x2323c2a: xor    ebx,ebx
    0x2323c2c: mov    rax,rbx
    0x2323c2f: add    rsp,0x8
    0x2323c33: pop    rbx
    0x2323c34: pop    r14
    0x2323c36: pop    r15
    0x2323c38: pop    rbp
    0x2323c39: ret
    */
    throw "TODO: reconstruct 0x2323bf0";
}
// XP2 pending 0x2316d70
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::UnitUpgrade>::size() const {
    /* XP2 assembly
    0x2316d70: mov    rax,QWORD PTR [rdi+0x8]
    0x2316d74: sub    rax,QWORD PTR [rdi]
    0x2316d77: shr    rax,0x3
    0x2316d7b: ret
    */
    throw "TODO: reconstruct 0x2316d70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>
// XP2 pending 0x2247670
GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::DefinitionCollection() {
    /* XP2 assembly
    0x2247670: xorps  xmm0,xmm0
    0x2247673: movups XMMWORD PTR [rdi],xmm0
    0x2247676: mov    QWORD PTR [rdi+0x10],0x0
    0x224767e: ret
    */
    throw "TODO: reconstruct 0x2247670";
}
// XP2 pending 0x2247b30
GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247b30: push   rbx
    0x2247b31: mov    rbx,rdi
    0x2247b34: call   1f33aa0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::clear()@plt>
    0x2247b39: mov    rdi,rbx
    0x2247b3c: pop    rbx
    0x2247b3d: jmp    1e42a20 <std::__1::__vector_base<GameCore::Definition::Unit_BuildingPrereq*, std::__1::allocator<GameCore::Definition::Unit_BuildingPrereq*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247b30";
}
// XP2 pending 0x22a5ca0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::clear() {
    /* XP2 assembly
    0x22a5ca0: push   r15
    0x22a5ca2: push   r14
    0x22a5ca4: push   rbx
    0x22a5ca5: mov    r14,rdi
    0x22a5ca8: mov    rbx,QWORD PTR [r14]
    0x22a5cab: mov    r15,QWORD PTR [r14+0x8]
    0x22a5caf: cmp    rbx,r15
    0x22a5cb2: je     22a5cd7
    0x22a5cb4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5cc0: mov    rdi,QWORD PTR [rbx]
    0x22a5cc3: test   rdi,rdi
    0x22a5cc6: je     22a5cce
    0x22a5cc8: mov    rax,QWORD PTR [rdi]
    0x22a5ccb: call   QWORD PTR [rax+0x8]
    0x22a5cce: add    rbx,0x8
    0x22a5cd2: cmp    r15,rbx
    0x22a5cd5: jne    22a5cc0
    0x22a5cd7: mov    rax,QWORD PTR [r14]
    0x22a5cda: mov    QWORD PTR [r14+0x8],rax
    0x22a5cde: pop    rbx
    0x22a5cdf: pop    r14
    0x22a5ce1: pop    r15
    0x22a5ce3: ret
    */
    throw "TODO: reconstruct 0x22a5ca0";
}
// XP2 pending 0x230fec0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::reserve(uint32_t count) {
    /* XP2 assembly
    0x230fec0: mov    esi,esi
    0x230fec2: jmp    1f4a160 <std::__1::vector<GameCore::Definition::Unit_BuildingPrereq*, std::__1::allocator<GameCore::Definition::Unit_BuildingPrereq*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x230fec0";
}
// XP2 pending 0x230fef0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::push_back(GameCore::Definition::Unit_BuildingPrereq * value) {
    /* XP2 assembly
    0x230fef0: push   rax
    0x230fef1: mov    QWORD PTR [rsp],rsi
    0x230fef5: mov    rax,QWORD PTR [rdi+0x8]
    0x230fef9: cmp    rax,QWORD PTR [rdi+0x10]
    0x230fefd: jae    230ff0d
    0x230feff: mov    rcx,QWORD PTR [rsp]
    0x230ff03: mov    QWORD PTR [rax],rcx
    0x230ff06: add    QWORD PTR [rdi+0x8],0x8
    0x230ff0b: pop    rax
    0x230ff0c: ret
    0x230ff0d: mov    rsi,rsp
    0x230ff10: call   1f2be40 <void std::__1::vector<GameCore::Definition::Unit_BuildingPrereq*, std::__1::allocator<GameCore::Definition::Unit_BuildingPrereq*> >::__emplace_back_slow_path<GameCore::Definition::Unit_BuildingPrereq*>(GameCore::Definition::Unit_BuildingPrereq*&&)@plt>
    0x230ff15: pop    rax
    0x230ff16: ret
    */
    throw "TODO: reconstruct 0x230fef0";
}
// XP2 pending 0x231ecd0
GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::begin() {
    /* XP2 assembly
    0x231ecd0: mov    rax,QWORD PTR [rdi]
    0x231ecd3: ret
    */
    throw "TODO: reconstruct 0x231ecd0";
}
// XP2 pending 0x2869250
GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::begin() const {
    /* XP2 assembly
    0x2869250: mov    rax,QWORD PTR [rdi]
    0x2869253: ret
    */
    throw "TODO: reconstruct 0x2869250";
}
// XP2 pending 0x231ece0
GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::end() {
    /* XP2 assembly
    0x231ece0: mov    rax,QWORD PTR [rdi+0x8]
    0x231ece4: ret
    */
    throw "TODO: reconstruct 0x231ece0";
}
// XP2 pending 0x2869260
GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::end() const {
    /* XP2 assembly
    0x2869260: mov    rax,QWORD PTR [rdi+0x8]
    0x2869264: ret
    */
    throw "TODO: reconstruct 0x2869260";
}
// XP2 pending 0x230fee0
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_BuildingPrereq>::size() const {
    /* XP2 assembly
    0x230fee0: mov    rax,QWORD PTR [rdi+0x8]
    0x230fee4: sub    rax,QWORD PTR [rdi]
    0x230fee7: shr    rax,0x3
    0x230feeb: ret
    */
    throw "TODO: reconstruct 0x230fee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>
// XP2 pending 0x2247690
GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::DefinitionCollection() {
    /* XP2 assembly
    0x2247690: xorps  xmm0,xmm0
    0x2247693: movups XMMWORD PTR [rdi],xmm0
    0x2247696: mov    QWORD PTR [rdi+0x10],0x0
    0x224769e: ret
    */
    throw "TODO: reconstruct 0x2247690";
}
// XP2 pending 0x2247af0
GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::~DefinitionCollection() {
    /* XP2 assembly
    0x2247af0: push   rbx
    0x2247af1: mov    rbx,rdi
    0x2247af4: call   1e2edc0 <GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::clear()@plt>
    0x2247af9: mov    rdi,rbx
    0x2247afc: pop    rbx
    0x2247afd: jmp    1f93aa0 <std::__1::__vector_base<GameCore::Definition::Unit_RebellionTag*, std::__1::allocator<GameCore::Definition::Unit_RebellionTag*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247af0";
}
// XP2 pending 0x22a5d80
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::clear() {
    /* XP2 assembly
    0x22a5d80: push   r15
    0x22a5d82: push   r14
    0x22a5d84: push   rbx
    0x22a5d85: mov    r14,rdi
    0x22a5d88: mov    rbx,QWORD PTR [r14]
    0x22a5d8b: mov    r15,QWORD PTR [r14+0x8]
    0x22a5d8f: cmp    rbx,r15
    0x22a5d92: je     22a5db7
    0x22a5d94: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5da0: mov    rdi,QWORD PTR [rbx]
    0x22a5da3: test   rdi,rdi
    0x22a5da6: je     22a5dae
    0x22a5da8: mov    rax,QWORD PTR [rdi]
    0x22a5dab: call   QWORD PTR [rax+0x8]
    0x22a5dae: add    rbx,0x8
    0x22a5db2: cmp    r15,rbx
    0x22a5db5: jne    22a5da0
    0x22a5db7: mov    rax,QWORD PTR [r14]
    0x22a5dba: mov    QWORD PTR [r14+0x8],rax
    0x22a5dbe: pop    rbx
    0x22a5dbf: pop    r14
    0x22a5dc1: pop    r15
    0x22a5dc3: ret
    */
    throw "TODO: reconstruct 0x22a5d80";
}
// XP2 pending 0x23109e0
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::reserve(uint32_t count) {
    /* XP2 assembly
    0x23109e0: mov    esi,esi
    0x23109e2: jmp    1f2e1d0 <std::__1::vector<GameCore::Definition::Unit_RebellionTag*, std::__1::allocator<GameCore::Definition::Unit_RebellionTag*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x23109e0";
}
// XP2 pending 0x2310a10
void GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::push_back(GameCore::Definition::Unit_RebellionTag * value) {
    /* XP2 assembly
    0x2310a10: push   rax
    0x2310a11: mov    QWORD PTR [rsp],rsi
    0x2310a15: mov    rax,QWORD PTR [rdi+0x8]
    0x2310a19: cmp    rax,QWORD PTR [rdi+0x10]
    0x2310a1d: jae    2310a2d
    0x2310a1f: mov    rcx,QWORD PTR [rsp]
    0x2310a23: mov    QWORD PTR [rax],rcx
    0x2310a26: add    QWORD PTR [rdi+0x8],0x8
    0x2310a2b: pop    rax
    0x2310a2c: ret
    0x2310a2d: mov    rsi,rsp
    0x2310a30: call   1ea5100 <void std::__1::vector<GameCore::Definition::Unit_RebellionTag*, std::__1::allocator<GameCore::Definition::Unit_RebellionTag*> >::__emplace_back_slow_path<GameCore::Definition::Unit_RebellionTag*>(GameCore::Definition::Unit_RebellionTag*&&)@plt>
    0x2310a35: pop    rax
    0x2310a36: ret
    */
    throw "TODO: reconstruct 0x2310a10";
}
// XP2 pending 0x231ed60
GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::begin() {
    /* XP2 assembly
    0x231ed60: mov    rax,QWORD PTR [rdi]
    0x231ed63: ret
    */
    throw "TODO: reconstruct 0x231ed60";
}
// XP2 pending 0x2879330
GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::begin() const {
    /* XP2 assembly
    0x2879330: mov    rax,QWORD PTR [rdi]
    0x2879333: ret
    */
    throw "TODO: reconstruct 0x2879330";
}
// XP2 pending 0x231ed70
GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::end() {
    /* XP2 assembly
    0x231ed70: mov    rax,QWORD PTR [rdi+0x8]
    0x231ed74: ret
    */
    throw "TODO: reconstruct 0x231ed70";
}
// XP2 pending 0x2879340
GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::const_iterator GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::end() const {
    /* XP2 assembly
    0x2879340: mov    rax,QWORD PTR [rdi+0x8]
    0x2879344: ret
    */
    throw "TODO: reconstruct 0x2879340";
}
// XP2 pending 0x2310a00
uint32_t GameCore::Definition::DefinitionCollection<GameCore::Definition::Unit_RebellionTag>::size() const {
    /* XP2 assembly
    0x2310a00: mov    rax,QWORD PTR [rdi+0x8]
    0x2310a04: sub    rax,QWORD PTR [rdi]
    0x2310a07: shr    rax,0x3
    0x2310a0b: ret
    */
    throw "TODO: reconstruct 0x2310a00";
}
#endif // XP2 scaffold
