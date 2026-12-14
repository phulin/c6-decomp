
#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>
// XP2 pending 0x22470b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22470b0: xorps  xmm0,xmm0
    0x22470b3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22470b7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22470bb: movups XMMWORD PTR [rdi],xmm0
    0x22470be: ret
    */
    throw "TODO: reconstruct 0x22470b0";
}
// XP2 pending 0x22486b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22486b0: push   rbx
    0x22486b1: mov    rbx,rdi
    0x22486b4: call   1ed0eb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::clear()@plt>
    0x22486b9: lea    rdi,[rbx+0x18]
    0x22486bd: call   1e57cc0 <std::__1::__vector_base<GameCore::Definition::Policy_XP1*, std::__1::allocator<GameCore::Definition::Policy_XP1*> >::~__vector_base()@plt>
    0x22486c2: mov    rdi,rbx
    0x22486c5: pop    rbx
    0x22486c6: jmp    1e57cc0 <std::__1::__vector_base<GameCore::Definition::Policy_XP1*, std::__1::allocator<GameCore::Definition::Policy_XP1*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22486b0";
}
// XP2 pending 0x22a3460
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::clear() {
    /* XP2 assembly
    0x22a3460: push   r15
    0x22a3462: push   r14
    0x22a3464: push   rbx
    0x22a3465: mov    r14,rdi
    0x22a3468: mov    rbx,QWORD PTR [r14]
    0x22a346b: mov    r15,QWORD PTR [r14+0x8]
    0x22a346f: cmp    rbx,r15
    0x22a3472: je     22a3497
    0x22a3474: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3480: mov    rdi,QWORD PTR [rbx]
    0x22a3483: test   rdi,rdi
    0x22a3486: je     22a348e
    0x22a3488: mov    rax,QWORD PTR [rdi]
    0x22a348b: call   QWORD PTR [rax+0x8]
    0x22a348e: add    rbx,0x8
    0x22a3492: cmp    r15,rbx
    0x22a3495: jne    22a3480
    0x22a3497: mov    rax,QWORD PTR [r14]
    0x22a349a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a349e: mov    QWORD PTR [r14+0x8],rax
    0x22a34a2: mov    QWORD PTR [r14+0x20],rcx
    0x22a34a6: pop    rbx
    0x22a34a7: pop    r14
    0x22a34a9: pop    r15
    0x22a34ab: ret
    */
    throw "TODO: reconstruct 0x22a3460";
}
// XP2 pending 0x22f0300
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f0300: push   r14
    0x22f0302: push   rbx
    0x22f0303: push   rax
    0x22f0304: mov    rbx,rdi
    0x22f0307: mov    r14d,esi
    0x22f030a: mov    rsi,r14
    0x22f030d: call   1e97bb0 <std::__1::vector<GameCore::Definition::Policy_XP1*, std::__1::allocator<GameCore::Definition::Policy_XP1*> >::reserve(unsigned long)@plt>
    0x22f0312: add    rbx,0x18
    0x22f0316: mov    rdi,rbx
    0x22f0319: mov    rsi,r14
    0x22f031c: add    rsp,0x8
    0x22f0320: pop    rbx
    0x22f0321: pop    r14
    0x22f0323: jmp    1e97bb0 <std::__1::vector<GameCore::Definition::Policy_XP1*, std::__1::allocator<GameCore::Definition::Policy_XP1*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f0300";
}
// XP2 pending 0x22f0350
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::push_back(GameCore::Definition::Policy_XP1 * value) {
    /* XP2 assembly
    0x22f0350: push   r14
    0x22f0352: push   rbx
    0x22f0353: push   rax
    0x22f0354: mov    rbx,rdi
    0x22f0357: mov    QWORD PTR [rsp],rsi
    0x22f035b: test   rsi,rsi
    0x22f035e: je     22f03a8
    0x22f0360: mov    rax,QWORD PTR [rbx+0x8]
    0x22f0364: cmp    rax,QWORD PTR [rbx+0x10]
    0x22f0368: jae    22f0378
    0x22f036a: mov    rcx,QWORD PTR [rsp]
    0x22f036e: mov    QWORD PTR [rax],rcx
    0x22f0371: add    QWORD PTR [rbx+0x8],0x8
    0x22f0376: jmp    22f0383
    0x22f0378: mov    rsi,rsp
    0x22f037b: mov    rdi,rbx
    0x22f037e: call   1f0c450 <void std::__1::vector<GameCore::Definition::Policy_XP1*, std::__1::allocator<GameCore::Definition::Policy_XP1*> >::__emplace_back_slow_path<GameCore::Definition::Policy_XP1*&>(GameCore::Definition::Policy_XP1*&)@plt>
    0x22f0383: mov    rdi,QWORD PTR [rbx+0x18]
    0x22f0387: mov    rsi,QWORD PTR [rbx+0x20]
    0x22f038b: lea    rbx,[rbx+0x18]
    0x22f038f: mov    r14,rsp
    0x22f0392: mov    rdx,r14
    0x22f0395: call   1f35ca0 <std::__1::__wrap_iter<GameCore::Definition::Policy_XP1**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Policy_XP1**>, GameCore::Definition::Policy_XP1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::push_back(GameCore::Definition::Policy_XP1*)::{lambda(GameCore::Definition::Policy_XP1 const*, GameCore::Definition::Policy_XP1 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Policy_XP1**>, std::__1::__wrap_iter<GameCore::Definition::Policy_XP1**>, GameCore::Definition::Policy_XP1* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::push_back(GameCore::Definition::Policy_XP1*)::{lambda(GameCore::Definition::Policy_XP1 const*, GameCore::Definition::Policy_XP1 const*)#1})@plt>
    0x22f039a: mov    rdi,rbx
    0x22f039d: mov    rsi,rax
    0x22f03a0: mov    rdx,r14
    0x22f03a3: call   1e66bd0 <std::__1::__wrap_iter<GameCore::Definition::Policy_XP1**> std::__1::vector<GameCore::Definition::Policy_XP1*, std::__1::allocator<GameCore::Definition::Policy_XP1*> >::emplace<GameCore::Definition::Policy_XP1*&>(std::__1::__wrap_iter<GameCore::Definition::Policy_XP1* const*>, GameCore::Definition::Policy_XP1*&)@plt>
    0x22f03a8: add    rsp,0x8
    0x22f03ac: pop    rbx
    0x22f03ad: pop    r14
    0x22f03af: ret
    */
    throw "TODO: reconstruct 0x22f0350";
}
// XP2 pending 0x229ab60
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::begin() {
    /* XP2 assembly
    0x229ab60: mov    rax,QWORD PTR [rdi]
    0x229ab63: ret
    */
    throw "TODO: reconstruct 0x229ab60";
}
// XP2 pending 0x229ab70
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::end() {
    /* XP2 assembly
    0x229ab70: mov    rax,QWORD PTR [rdi+0x8]
    0x229ab74: ret
    */
    throw "TODO: reconstruct 0x229ab70";
}
// XP2 pending 0x22f0340
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::size() const {
    /* XP2 assembly
    0x22f0340: mov    rax,QWORD PTR [rdi+0x8]
    0x22f0344: sub    rax,QWORD PTR [rdi]
    0x22f0347: shr    rax,0x3
    0x22f034b: ret
    */
    throw "TODO: reconstruct 0x22f0340";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>
// XP2 pending 0x2247110
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247110: xorps  xmm0,xmm0
    0x2247113: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247117: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224711b: movups XMMWORD PTR [rdi],xmm0
    0x224711e: ret
    */
    throw "TODO: reconstruct 0x2247110";
}
// XP2 pending 0x22485f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22485f0: push   rbx
    0x22485f1: mov    rbx,rdi
    0x22485f4: call   1e28b80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::clear()@plt>
    0x22485f9: lea    rdi,[rbx+0x18]
    0x22485fd: call   1e9b990 <std::__1::__vector_base<GameCore::Definition::Project_MODE*, std::__1::allocator<GameCore::Definition::Project_MODE*> >::~__vector_base()@plt>
    0x2248602: mov    rdi,rbx
    0x2248605: pop    rbx
    0x2248606: jmp    1e9b990 <std::__1::__vector_base<GameCore::Definition::Project_MODE*, std::__1::allocator<GameCore::Definition::Project_MODE*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22485f0";
}
// XP2 pending 0x22a3700
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::clear() {
    /* XP2 assembly
    0x22a3700: push   r15
    0x22a3702: push   r14
    0x22a3704: push   rbx
    0x22a3705: mov    r14,rdi
    0x22a3708: mov    rbx,QWORD PTR [r14]
    0x22a370b: mov    r15,QWORD PTR [r14+0x8]
    0x22a370f: cmp    rbx,r15
    0x22a3712: je     22a3737
    0x22a3714: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3720: mov    rdi,QWORD PTR [rbx]
    0x22a3723: test   rdi,rdi
    0x22a3726: je     22a372e
    0x22a3728: mov    rax,QWORD PTR [rdi]
    0x22a372b: call   QWORD PTR [rax+0x8]
    0x22a372e: add    rbx,0x8
    0x22a3732: cmp    r15,rbx
    0x22a3735: jne    22a3720
    0x22a3737: mov    rax,QWORD PTR [r14]
    0x22a373a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a373e: mov    QWORD PTR [r14+0x8],rax
    0x22a3742: mov    QWORD PTR [r14+0x20],rcx
    0x22a3746: pop    rbx
    0x22a3747: pop    r14
    0x22a3749: pop    r15
    0x22a374b: ret
    */
    throw "TODO: reconstruct 0x22a3700";
}
// XP2 pending 0x22f1f30
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f1f30: push   r14
    0x22f1f32: push   rbx
    0x22f1f33: push   rax
    0x22f1f34: mov    rbx,rdi
    0x22f1f37: mov    r14d,esi
    0x22f1f3a: mov    rsi,r14
    0x22f1f3d: call   1f49c90 <std::__1::vector<GameCore::Definition::Project_MODE*, std::__1::allocator<GameCore::Definition::Project_MODE*> >::reserve(unsigned long)@plt>
    0x22f1f42: add    rbx,0x18
    0x22f1f46: mov    rdi,rbx
    0x22f1f49: mov    rsi,r14
    0x22f1f4c: add    rsp,0x8
    0x22f1f50: pop    rbx
    0x22f1f51: pop    r14
    0x22f1f53: jmp    1f49c90 <std::__1::vector<GameCore::Definition::Project_MODE*, std::__1::allocator<GameCore::Definition::Project_MODE*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f1f30";
}
// XP2 pending 0x22f1f80
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::push_back(GameCore::Definition::Project_MODE * value) {
    /* XP2 assembly
    0x22f1f80: push   r14
    0x22f1f82: push   rbx
    0x22f1f83: push   rax
    0x22f1f84: mov    rbx,rdi
    0x22f1f87: mov    QWORD PTR [rsp],rsi
    0x22f1f8b: test   rsi,rsi
    0x22f1f8e: je     22f1fd8
    0x22f1f90: mov    rax,QWORD PTR [rbx+0x8]
    0x22f1f94: cmp    rax,QWORD PTR [rbx+0x10]
    0x22f1f98: jae    22f1fa8
    0x22f1f9a: mov    rcx,QWORD PTR [rsp]
    0x22f1f9e: mov    QWORD PTR [rax],rcx
    0x22f1fa1: add    QWORD PTR [rbx+0x8],0x8
    0x22f1fa6: jmp    22f1fb3
    0x22f1fa8: mov    rsi,rsp
    0x22f1fab: mov    rdi,rbx
    0x22f1fae: call   1eb0560 <void std::__1::vector<GameCore::Definition::Project_MODE*, std::__1::allocator<GameCore::Definition::Project_MODE*> >::__emplace_back_slow_path<GameCore::Definition::Project_MODE*&>(GameCore::Definition::Project_MODE*&)@plt>
    0x22f1fb3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22f1fb7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22f1fbb: lea    rbx,[rbx+0x18]
    0x22f1fbf: mov    r14,rsp
    0x22f1fc2: mov    rdx,r14
    0x22f1fc5: call   1f1bf80 <std::__1::__wrap_iter<GameCore::Definition::Project_MODE**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Project_MODE**>, GameCore::Definition::Project_MODE*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::push_back(GameCore::Definition::Project_MODE*)::{lambda(GameCore::Definition::Project_MODE const*, GameCore::Definition::Project_MODE const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Project_MODE**>, std::__1::__wrap_iter<GameCore::Definition::Project_MODE**>, GameCore::Definition::Project_MODE* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::push_back(GameCore::Definition::Project_MODE*)::{lambda(GameCore::Definition::Project_MODE const*, GameCore::Definition::Project_MODE const*)#1})@plt>
    0x22f1fca: mov    rdi,rbx
    0x22f1fcd: mov    rsi,rax
    0x22f1fd0: mov    rdx,r14
    0x22f1fd3: call   1e320b0 <std::__1::__wrap_iter<GameCore::Definition::Project_MODE**> std::__1::vector<GameCore::Definition::Project_MODE*, std::__1::allocator<GameCore::Definition::Project_MODE*> >::emplace<GameCore::Definition::Project_MODE*&>(std::__1::__wrap_iter<GameCore::Definition::Project_MODE* const*>, GameCore::Definition::Project_MODE*&)@plt>
    0x22f1fd8: add    rsp,0x8
    0x22f1fdc: pop    rbx
    0x22f1fdd: pop    r14
    0x22f1fdf: ret
    */
    throw "TODO: reconstruct 0x22f1f80";
}
// XP2 pending 0x231d5b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::begin() {
    /* XP2 assembly
    0x231d5b0: mov    rax,QWORD PTR [rdi]
    0x231d5b3: ret
    */
    throw "TODO: reconstruct 0x231d5b0";
}
// XP2 pending 0x231d5c0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::end() {
    /* XP2 assembly
    0x231d5c0: mov    rax,QWORD PTR [rdi+0x8]
    0x231d5c4: ret
    */
    throw "TODO: reconstruct 0x231d5c0";
}
// XP2 pending 0x22f1f70
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_MODE>::size() const {
    /* XP2 assembly
    0x22f1f70: mov    rax,QWORD PTR [rdi+0x8]
    0x22f1f74: sub    rax,QWORD PTR [rdi]
    0x22f1f77: shr    rax,0x3
    0x22f1f7b: ret
    */
    throw "TODO: reconstruct 0x22f1f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>
// XP2 pending 0x2247130
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247130: xorps  xmm0,xmm0
    0x2247133: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247137: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224713b: movups XMMWORD PTR [rdi],xmm0
    0x224713e: ret
    */
    throw "TODO: reconstruct 0x2247130";
}
// XP2 pending 0x22485b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22485b0: push   rbx
    0x22485b1: mov    rbx,rdi
    0x22485b4: call   1f60170 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::clear()@plt>
    0x22485b9: lea    rdi,[rbx+0x18]
    0x22485bd: call   1e2d420 <std::__1::__vector_base<GameCore::Definition::Project_XP1*, std::__1::allocator<GameCore::Definition::Project_XP1*> >::~__vector_base()@plt>
    0x22485c2: mov    rdi,rbx
    0x22485c5: pop    rbx
    0x22485c6: jmp    1e2d420 <std::__1::__vector_base<GameCore::Definition::Project_XP1*, std::__1::allocator<GameCore::Definition::Project_XP1*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22485b0";
}
// XP2 pending 0x22a37e0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::clear() {
    /* XP2 assembly
    0x22a37e0: push   r15
    0x22a37e2: push   r14
    0x22a37e4: push   rbx
    0x22a37e5: mov    r14,rdi
    0x22a37e8: mov    rbx,QWORD PTR [r14]
    0x22a37eb: mov    r15,QWORD PTR [r14+0x8]
    0x22a37ef: cmp    rbx,r15
    0x22a37f2: je     22a3817
    0x22a37f4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3800: mov    rdi,QWORD PTR [rbx]
    0x22a3803: test   rdi,rdi
    0x22a3806: je     22a380e
    0x22a3808: mov    rax,QWORD PTR [rdi]
    0x22a380b: call   QWORD PTR [rax+0x8]
    0x22a380e: add    rbx,0x8
    0x22a3812: cmp    r15,rbx
    0x22a3815: jne    22a3800
    0x22a3817: mov    rax,QWORD PTR [r14]
    0x22a381a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a381e: mov    QWORD PTR [r14+0x8],rax
    0x22a3822: mov    QWORD PTR [r14+0x20],rcx
    0x22a3826: pop    rbx
    0x22a3827: pop    r14
    0x22a3829: pop    r15
    0x22a382b: ret
    */
    throw "TODO: reconstruct 0x22a37e0";
}
// XP2 pending 0x22f2a60
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f2a60: push   r14
    0x22f2a62: push   rbx
    0x22f2a63: push   rax
    0x22f2a64: mov    rbx,rdi
    0x22f2a67: mov    r14d,esi
    0x22f2a6a: mov    rsi,r14
    0x22f2a6d: call   1e9c050 <std::__1::vector<GameCore::Definition::Project_XP1*, std::__1::allocator<GameCore::Definition::Project_XP1*> >::reserve(unsigned long)@plt>
    0x22f2a72: add    rbx,0x18
    0x22f2a76: mov    rdi,rbx
    0x22f2a79: mov    rsi,r14
    0x22f2a7c: add    rsp,0x8
    0x22f2a80: pop    rbx
    0x22f2a81: pop    r14
    0x22f2a83: jmp    1e9c050 <std::__1::vector<GameCore::Definition::Project_XP1*, std::__1::allocator<GameCore::Definition::Project_XP1*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f2a60";
}
// XP2 pending 0x22f2ab0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::push_back(GameCore::Definition::Project_XP1 * value) {
    /* XP2 assembly
    0x22f2ab0: push   r14
    0x22f2ab2: push   rbx
    0x22f2ab3: push   rax
    0x22f2ab4: mov    rbx,rdi
    0x22f2ab7: mov    QWORD PTR [rsp],rsi
    0x22f2abb: test   rsi,rsi
    0x22f2abe: je     22f2b08
    0x22f2ac0: mov    rax,QWORD PTR [rbx+0x8]
    0x22f2ac4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22f2ac8: jae    22f2ad8
    0x22f2aca: mov    rcx,QWORD PTR [rsp]
    0x22f2ace: mov    QWORD PTR [rax],rcx
    0x22f2ad1: add    QWORD PTR [rbx+0x8],0x8
    0x22f2ad6: jmp    22f2ae3
    0x22f2ad8: mov    rsi,rsp
    0x22f2adb: mov    rdi,rbx
    0x22f2ade: call   1eb1d50 <void std::__1::vector<GameCore::Definition::Project_XP1*, std::__1::allocator<GameCore::Definition::Project_XP1*> >::__emplace_back_slow_path<GameCore::Definition::Project_XP1*&>(GameCore::Definition::Project_XP1*&)@plt>
    0x22f2ae3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22f2ae7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22f2aeb: lea    rbx,[rbx+0x18]
    0x22f2aef: mov    r14,rsp
    0x22f2af2: mov    rdx,r14
    0x22f2af5: call   1e2d700 <std::__1::__wrap_iter<GameCore::Definition::Project_XP1**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Project_XP1**>, GameCore::Definition::Project_XP1*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::push_back(GameCore::Definition::Project_XP1*)::{lambda(GameCore::Definition::Project_XP1 const*, GameCore::Definition::Project_XP1 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Project_XP1**>, std::__1::__wrap_iter<GameCore::Definition::Project_XP1**>, GameCore::Definition::Project_XP1* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::push_back(GameCore::Definition::Project_XP1*)::{lambda(GameCore::Definition::Project_XP1 const*, GameCore::Definition::Project_XP1 const*)#1})@plt>
    0x22f2afa: mov    rdi,rbx
    0x22f2afd: mov    rsi,rax
    0x22f2b00: mov    rdx,r14
    0x22f2b03: call   1ed9410 <std::__1::__wrap_iter<GameCore::Definition::Project_XP1**> std::__1::vector<GameCore::Definition::Project_XP1*, std::__1::allocator<GameCore::Definition::Project_XP1*> >::emplace<GameCore::Definition::Project_XP1*&>(std::__1::__wrap_iter<GameCore::Definition::Project_XP1* const*>, GameCore::Definition::Project_XP1*&)@plt>
    0x22f2b08: add    rsp,0x8
    0x22f2b0c: pop    rbx
    0x22f2b0d: pop    r14
    0x22f2b0f: ret
    */
    throw "TODO: reconstruct 0x22f2ab0";
}
// XP2 pending 0x231d620
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::begin() {
    /* XP2 assembly
    0x231d620: mov    rax,QWORD PTR [rdi]
    0x231d623: ret
    */
    throw "TODO: reconstruct 0x231d620";
}
// XP2 pending 0x231d630
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::end() {
    /* XP2 assembly
    0x231d630: mov    rax,QWORD PTR [rdi+0x8]
    0x231d634: ret
    */
    throw "TODO: reconstruct 0x231d630";
}
// XP2 pending 0x22f2aa0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP1>::size() const {
    /* XP2 assembly
    0x22f2aa0: mov    rax,QWORD PTR [rdi+0x8]
    0x22f2aa4: sub    rax,QWORD PTR [rdi]
    0x22f2aa7: shr    rax,0x3
    0x22f2aab: ret
    */
    throw "TODO: reconstruct 0x22f2aa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>
// XP2 pending 0x2247140
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247140: xorps  xmm0,xmm0
    0x2247143: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247147: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224714b: movups XMMWORD PTR [rdi],xmm0
    0x224714e: ret
    */
    throw "TODO: reconstruct 0x2247140";
}
// XP2 pending 0x2248590
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248590: push   rbx
    0x2248591: mov    rbx,rdi
    0x2248594: call   1f28c30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::clear()@plt>
    0x2248599: lea    rdi,[rbx+0x18]
    0x224859d: call   1ee1690 <std::__1::__vector_base<GameCore::Definition::Project_XP2*, std::__1::allocator<GameCore::Definition::Project_XP2*> >::~__vector_base()@plt>
    0x22485a2: mov    rdi,rbx
    0x22485a5: pop    rbx
    0x22485a6: jmp    1ee1690 <std::__1::__vector_base<GameCore::Definition::Project_XP2*, std::__1::allocator<GameCore::Definition::Project_XP2*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248590";
}
// XP2 pending 0x22a3850
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::clear() {
    /* XP2 assembly
    0x22a3850: push   r15
    0x22a3852: push   r14
    0x22a3854: push   rbx
    0x22a3855: mov    r14,rdi
    0x22a3858: mov    rbx,QWORD PTR [r14]
    0x22a385b: mov    r15,QWORD PTR [r14+0x8]
    0x22a385f: cmp    rbx,r15
    0x22a3862: je     22a3887
    0x22a3864: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3870: mov    rdi,QWORD PTR [rbx]
    0x22a3873: test   rdi,rdi
    0x22a3876: je     22a387e
    0x22a3878: mov    rax,QWORD PTR [rdi]
    0x22a387b: call   QWORD PTR [rax+0x8]
    0x22a387e: add    rbx,0x8
    0x22a3882: cmp    r15,rbx
    0x22a3885: jne    22a3870
    0x22a3887: mov    rax,QWORD PTR [r14]
    0x22a388a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a388e: mov    QWORD PTR [r14+0x8],rax
    0x22a3892: mov    QWORD PTR [r14+0x20],rcx
    0x22a3896: pop    rbx
    0x22a3897: pop    r14
    0x22a3899: pop    r15
    0x22a389b: ret
    */
    throw "TODO: reconstruct 0x22a3850";
}
// XP2 pending 0x22f3280
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f3280: push   r14
    0x22f3282: push   rbx
    0x22f3283: push   rax
    0x22f3284: mov    rbx,rdi
    0x22f3287: mov    r14d,esi
    0x22f328a: mov    rsi,r14
    0x22f328d: call   1e5f170 <std::__1::vector<GameCore::Definition::Project_XP2*, std::__1::allocator<GameCore::Definition::Project_XP2*> >::reserve(unsigned long)@plt>
    0x22f3292: add    rbx,0x18
    0x22f3296: mov    rdi,rbx
    0x22f3299: mov    rsi,r14
    0x22f329c: add    rsp,0x8
    0x22f32a0: pop    rbx
    0x22f32a1: pop    r14
    0x22f32a3: jmp    1e5f170 <std::__1::vector<GameCore::Definition::Project_XP2*, std::__1::allocator<GameCore::Definition::Project_XP2*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f3280";
}
// XP2 pending 0x22f32d0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::push_back(GameCore::Definition::Project_XP2 * value) {
    /* XP2 assembly
    0x22f32d0: push   r14
    0x22f32d2: push   rbx
    0x22f32d3: push   rax
    0x22f32d4: mov    rbx,rdi
    0x22f32d7: mov    QWORD PTR [rsp],rsi
    0x22f32db: test   rsi,rsi
    0x22f32de: je     22f3328
    0x22f32e0: mov    rax,QWORD PTR [rbx+0x8]
    0x22f32e4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22f32e8: jae    22f32f8
    0x22f32ea: mov    rcx,QWORD PTR [rsp]
    0x22f32ee: mov    QWORD PTR [rax],rcx
    0x22f32f1: add    QWORD PTR [rbx+0x8],0x8
    0x22f32f6: jmp    22f3303
    0x22f32f8: mov    rsi,rsp
    0x22f32fb: mov    rdi,rbx
    0x22f32fe: call   1e5ea90 <void std::__1::vector<GameCore::Definition::Project_XP2*, std::__1::allocator<GameCore::Definition::Project_XP2*> >::__emplace_back_slow_path<GameCore::Definition::Project_XP2*&>(GameCore::Definition::Project_XP2*&)@plt>
    0x22f3303: mov    rdi,QWORD PTR [rbx+0x18]
    0x22f3307: mov    rsi,QWORD PTR [rbx+0x20]
    0x22f330b: lea    rbx,[rbx+0x18]
    0x22f330f: mov    r14,rsp
    0x22f3312: mov    rdx,r14
    0x22f3315: call   1f21590 <std::__1::__wrap_iter<GameCore::Definition::Project_XP2**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Project_XP2**>, GameCore::Definition::Project_XP2*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::push_back(GameCore::Definition::Project_XP2*)::{lambda(GameCore::Definition::Project_XP2 const*, GameCore::Definition::Project_XP2 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Project_XP2**>, std::__1::__wrap_iter<GameCore::Definition::Project_XP2**>, GameCore::Definition::Project_XP2* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::push_back(GameCore::Definition::Project_XP2*)::{lambda(GameCore::Definition::Project_XP2 const*, GameCore::Definition::Project_XP2 const*)#1})@plt>
    0x22f331a: mov    rdi,rbx
    0x22f331d: mov    rsi,rax
    0x22f3320: mov    rdx,r14
    0x22f3323: call   1f8a1d0 <std::__1::__wrap_iter<GameCore::Definition::Project_XP2**> std::__1::vector<GameCore::Definition::Project_XP2*, std::__1::allocator<GameCore::Definition::Project_XP2*> >::emplace<GameCore::Definition::Project_XP2*&>(std::__1::__wrap_iter<GameCore::Definition::Project_XP2* const*>, GameCore::Definition::Project_XP2*&)@plt>
    0x22f3328: add    rsp,0x8
    0x22f332c: pop    rbx
    0x22f332d: pop    r14
    0x22f332f: ret
    */
    throw "TODO: reconstruct 0x22f32d0";
}
// XP2 pending 0x229ba00
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::begin() {
    /* XP2 assembly
    0x229ba00: mov    rax,QWORD PTR [rdi]
    0x229ba03: ret
    */
    throw "TODO: reconstruct 0x229ba00";
}
// XP2 pending 0x229ba10
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::end() {
    /* XP2 assembly
    0x229ba10: mov    rax,QWORD PTR [rdi+0x8]
    0x229ba14: ret
    */
    throw "TODO: reconstruct 0x229ba10";
}
// XP2 pending 0x22f32c0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project_XP2>::size() const {
    /* XP2 assembly
    0x22f32c0: mov    rax,QWORD PTR [rdi+0x8]
    0x22f32c4: sub    rax,QWORD PTR [rdi]
    0x22f32c7: shr    rax,0x3
    0x22f32cb: ret
    */
    throw "TODO: reconstruct 0x22f32c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>
// XP2 pending 0x2247170
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247170: xorps  xmm0,xmm0
    0x2247173: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247177: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224717b: movups XMMWORD PTR [rdi],xmm0
    0x224717e: ret
    */
    throw "TODO: reconstruct 0x2247170";
}
// XP2 pending 0x2248530
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248530: push   rbx
    0x2248531: mov    rbx,rdi
    0x2248534: call   1ea7b90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::clear()@plt>
    0x2248539: lea    rdi,[rbx+0x18]
    0x224853d: call   1ee35f0 <std::__1::__vector_base<GameCore::Definition::ProposalBlocker*, std::__1::allocator<GameCore::Definition::ProposalBlocker*> >::~__vector_base()@plt>
    0x2248542: mov    rdi,rbx
    0x2248545: pop    rbx
    0x2248546: jmp    1ee35f0 <std::__1::__vector_base<GameCore::Definition::ProposalBlocker*, std::__1::allocator<GameCore::Definition::ProposalBlocker*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248530";
}
// XP2 pending 0x22a39a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::clear() {
    /* XP2 assembly
    0x22a39a0: push   r15
    0x22a39a2: push   r14
    0x22a39a4: push   rbx
    0x22a39a5: mov    r14,rdi
    0x22a39a8: mov    rbx,QWORD PTR [r14]
    0x22a39ab: mov    r15,QWORD PTR [r14+0x8]
    0x22a39af: cmp    rbx,r15
    0x22a39b2: je     22a39d7
    0x22a39b4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a39c0: mov    rdi,QWORD PTR [rbx]
    0x22a39c3: test   rdi,rdi
    0x22a39c6: je     22a39ce
    0x22a39c8: mov    rax,QWORD PTR [rdi]
    0x22a39cb: call   QWORD PTR [rax+0x8]
    0x22a39ce: add    rbx,0x8
    0x22a39d2: cmp    r15,rbx
    0x22a39d5: jne    22a39c0
    0x22a39d7: mov    rax,QWORD PTR [r14]
    0x22a39da: mov    rcx,QWORD PTR [r14+0x18]
    0x22a39de: mov    QWORD PTR [r14+0x8],rax
    0x22a39e2: mov    QWORD PTR [r14+0x20],rcx
    0x22a39e6: pop    rbx
    0x22a39e7: pop    r14
    0x22a39e9: pop    r15
    0x22a39eb: ret
    */
    throw "TODO: reconstruct 0x22a39a0";
}
// XP2 pending 0x22f40a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f40a0: push   r14
    0x22f40a2: push   rbx
    0x22f40a3: push   rax
    0x22f40a4: mov    rbx,rdi
    0x22f40a7: mov    r14d,esi
    0x22f40aa: mov    rsi,r14
    0x22f40ad: call   1f21830 <std::__1::vector<GameCore::Definition::ProposalBlocker*, std::__1::allocator<GameCore::Definition::ProposalBlocker*> >::reserve(unsigned long)@plt>
    0x22f40b2: add    rbx,0x18
    0x22f40b6: mov    rdi,rbx
    0x22f40b9: mov    rsi,r14
    0x22f40bc: add    rsp,0x8
    0x22f40c0: pop    rbx
    0x22f40c1: pop    r14
    0x22f40c3: jmp    1f21830 <std::__1::vector<GameCore::Definition::ProposalBlocker*, std::__1::allocator<GameCore::Definition::ProposalBlocker*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f40a0";
}
// XP2 pending 0x22f40f0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::push_back(GameCore::Definition::ProposalBlocker * value) {
    /* XP2 assembly
    0x22f40f0: push   r14
    0x22f40f2: push   rbx
    0x22f40f3: push   rax
    0x22f40f4: mov    rbx,rdi
    0x22f40f7: mov    QWORD PTR [rsp],rsi
    0x22f40fb: test   rsi,rsi
    0x22f40fe: je     22f4148
    0x22f4100: mov    rax,QWORD PTR [rbx+0x8]
    0x22f4104: cmp    rax,QWORD PTR [rbx+0x10]
    0x22f4108: jae    22f4118
    0x22f410a: mov    rcx,QWORD PTR [rsp]
    0x22f410e: mov    QWORD PTR [rax],rcx
    0x22f4111: add    QWORD PTR [rbx+0x8],0x8
    0x22f4116: jmp    22f4123
    0x22f4118: mov    rsi,rsp
    0x22f411b: mov    rdi,rbx
    0x22f411e: call   1f6d430 <void std::__1::vector<GameCore::Definition::ProposalBlocker*, std::__1::allocator<GameCore::Definition::ProposalBlocker*> >::__emplace_back_slow_path<GameCore::Definition::ProposalBlocker*&>(GameCore::Definition::ProposalBlocker*&)@plt>
    0x22f4123: mov    rdi,QWORD PTR [rbx+0x18]
    0x22f4127: mov    rsi,QWORD PTR [rbx+0x20]
    0x22f412b: lea    rbx,[rbx+0x18]
    0x22f412f: mov    r14,rsp
    0x22f4132: mov    rdx,r14
    0x22f4135: call   1f0a280 <std::__1::__wrap_iter<GameCore::Definition::ProposalBlocker**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::ProposalBlocker**>, GameCore::Definition::ProposalBlocker*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::push_back(GameCore::Definition::ProposalBlocker*)::{lambda(GameCore::Definition::ProposalBlocker const*, GameCore::Definition::ProposalBlocker const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::ProposalBlocker**>, std::__1::__wrap_iter<GameCore::Definition::ProposalBlocker**>, GameCore::Definition::ProposalBlocker* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::push_back(GameCore::Definition::ProposalBlocker*)::{lambda(GameCore::Definition::ProposalBlocker const*, GameCore::Definition::ProposalBlocker const*)#1})@plt>
    0x22f413a: mov    rdi,rbx
    0x22f413d: mov    rsi,rax
    0x22f4140: mov    rdx,r14
    0x22f4143: call   1e9c5d0 <std::__1::__wrap_iter<GameCore::Definition::ProposalBlocker**> std::__1::vector<GameCore::Definition::ProposalBlocker*, std::__1::allocator<GameCore::Definition::ProposalBlocker*> >::emplace<GameCore::Definition::ProposalBlocker*&>(std::__1::__wrap_iter<GameCore::Definition::ProposalBlocker* const*>, GameCore::Definition::ProposalBlocker*&)@plt>
    0x22f4148: add    rsp,0x8
    0x22f414c: pop    rbx
    0x22f414d: pop    r14
    0x22f414f: ret
    */
    throw "TODO: reconstruct 0x22f40f0";
}
// XP2 pending 0x231d6e0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::begin() {
    /* XP2 assembly
    0x231d6e0: mov    rax,QWORD PTR [rdi]
    0x231d6e3: ret
    */
    throw "TODO: reconstruct 0x231d6e0";
}
// XP2 pending 0x231d6f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::end() {
    /* XP2 assembly
    0x231d6f0: mov    rax,QWORD PTR [rdi+0x8]
    0x231d6f4: ret
    */
    throw "TODO: reconstruct 0x231d6f0";
}
// XP2 pending 0x22f40e0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>::size() const {
    /* XP2 assembly
    0x22f40e0: mov    rax,QWORD PTR [rdi+0x8]
    0x22f40e4: sub    rax,QWORD PTR [rdi]
    0x22f40e7: shr    rax,0x3
    0x22f40eb: ret
    */
    throw "TODO: reconstruct 0x22f40e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>
// XP2 pending 0x2247180
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247180: xorps  xmm0,xmm0
    0x2247183: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247187: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224718b: movups XMMWORD PTR [rdi],xmm0
    0x224718e: ret
    */
    throw "TODO: reconstruct 0x2247180";
}
// XP2 pending 0x2248510
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248510: push   rbx
    0x2248511: mov    rbx,rdi
    0x2248514: call   1e3a930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::clear()@plt>
    0x2248519: lea    rdi,[rbx+0x18]
    0x224851d: call   1fa49b0 <std::__1::__vector_base<GameCore::Definition::ProposalType*, std::__1::allocator<GameCore::Definition::ProposalType*> >::~__vector_base()@plt>
    0x2248522: mov    rdi,rbx
    0x2248525: pop    rbx
    0x2248526: jmp    1fa49b0 <std::__1::__vector_base<GameCore::Definition::ProposalType*, std::__1::allocator<GameCore::Definition::ProposalType*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248510";
}
// XP2 pending 0x22a3a10
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::clear() {
    /* XP2 assembly
    0x22a3a10: push   r15
    0x22a3a12: push   r14
    0x22a3a14: push   rbx
    0x22a3a15: mov    r14,rdi
    0x22a3a18: mov    rbx,QWORD PTR [r14]
    0x22a3a1b: mov    r15,QWORD PTR [r14+0x8]
    0x22a3a1f: cmp    rbx,r15
    0x22a3a22: je     22a3a47
    0x22a3a24: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3a30: mov    rdi,QWORD PTR [rbx]
    0x22a3a33: test   rdi,rdi
    0x22a3a36: je     22a3a3e
    0x22a3a38: mov    rax,QWORD PTR [rdi]
    0x22a3a3b: call   QWORD PTR [rax+0x8]
    0x22a3a3e: add    rbx,0x8
    0x22a3a42: cmp    r15,rbx
    0x22a3a45: jne    22a3a30
    0x22a3a47: mov    rax,QWORD PTR [r14]
    0x22a3a4a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a3a4e: mov    QWORD PTR [r14+0x8],rax
    0x22a3a52: mov    QWORD PTR [r14+0x20],rcx
    0x22a3a56: pop    rbx
    0x22a3a57: pop    r14
    0x22a3a59: pop    r15
    0x22a3a5b: ret
    */
    throw "TODO: reconstruct 0x22a3a10";
}
// XP2 pending 0x22f48d0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f48d0: push   r14
    0x22f48d2: push   rbx
    0x22f48d3: push   rax
    0x22f48d4: mov    rbx,rdi
    0x22f48d7: mov    r14d,esi
    0x22f48da: mov    rsi,r14
    0x22f48dd: call   1fb1f10 <std::__1::vector<GameCore::Definition::ProposalType*, std::__1::allocator<GameCore::Definition::ProposalType*> >::reserve(unsigned long)@plt>
    0x22f48e2: add    rbx,0x18
    0x22f48e6: mov    rdi,rbx
    0x22f48e9: mov    rsi,r14
    0x22f48ec: add    rsp,0x8
    0x22f48f0: pop    rbx
    0x22f48f1: pop    r14
    0x22f48f3: jmp    1fb1f10 <std::__1::vector<GameCore::Definition::ProposalType*, std::__1::allocator<GameCore::Definition::ProposalType*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f48d0";
}
// XP2 pending 0x22f4920
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::push_back(GameCore::Definition::ProposalType * value) {
    /* XP2 assembly
    0x22f4920: push   r14
    0x22f4922: push   rbx
    0x22f4923: push   rax
    0x22f4924: mov    rbx,rdi
    0x22f4927: mov    QWORD PTR [rsp],rsi
    0x22f492b: test   rsi,rsi
    0x22f492e: je     22f4978
    0x22f4930: mov    rax,QWORD PTR [rbx+0x8]
    0x22f4934: cmp    rax,QWORD PTR [rbx+0x10]
    0x22f4938: jae    22f4948
    0x22f493a: mov    rcx,QWORD PTR [rsp]
    0x22f493e: mov    QWORD PTR [rax],rcx
    0x22f4941: add    QWORD PTR [rbx+0x8],0x8
    0x22f4946: jmp    22f4953
    0x22f4948: mov    rsi,rsp
    0x22f494b: mov    rdi,rbx
    0x22f494e: call   1f6d9e0 <void std::__1::vector<GameCore::Definition::ProposalType*, std::__1::allocator<GameCore::Definition::ProposalType*> >::__emplace_back_slow_path<GameCore::Definition::ProposalType*&>(GameCore::Definition::ProposalType*&)@plt>
    0x22f4953: mov    rdi,QWORD PTR [rbx+0x18]
    0x22f4957: mov    rsi,QWORD PTR [rbx+0x20]
    0x22f495b: lea    rbx,[rbx+0x18]
    0x22f495f: mov    r14,rsp
    0x22f4962: mov    rdx,r14
    0x22f4965: call   1efddd0 <std::__1::__wrap_iter<GameCore::Definition::ProposalType**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::ProposalType**>, GameCore::Definition::ProposalType*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::push_back(GameCore::Definition::ProposalType*)::{lambda(GameCore::Definition::ProposalType const*, GameCore::Definition::ProposalType const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::ProposalType**>, std::__1::__wrap_iter<GameCore::Definition::ProposalType**>, GameCore::Definition::ProposalType* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::push_back(GameCore::Definition::ProposalType*)::{lambda(GameCore::Definition::ProposalType const*, GameCore::Definition::ProposalType const*)#1})@plt>
    0x22f496a: mov    rdi,rbx
    0x22f496d: mov    rsi,rax
    0x22f4970: mov    rdx,r14
    0x22f4973: call   1f83f50 <std::__1::__wrap_iter<GameCore::Definition::ProposalType**> std::__1::vector<GameCore::Definition::ProposalType*, std::__1::allocator<GameCore::Definition::ProposalType*> >::emplace<GameCore::Definition::ProposalType*&>(std::__1::__wrap_iter<GameCore::Definition::ProposalType* const*>, GameCore::Definition::ProposalType*&)@plt>
    0x22f4978: add    rsp,0x8
    0x22f497c: pop    rbx
    0x22f497d: pop    r14
    0x22f497f: ret
    */
    throw "TODO: reconstruct 0x22f4920";
}
// XP2 pending 0x231d740
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::begin() {
    /* XP2 assembly
    0x231d740: mov    rax,QWORD PTR [rdi]
    0x231d743: ret
    */
    throw "TODO: reconstruct 0x231d740";
}
// XP2 pending 0x27ba840
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::begin() const {
    /* XP2 assembly
    0x27ba840: mov    rax,QWORD PTR [rdi]
    0x27ba843: ret
    */
    throw "TODO: reconstruct 0x27ba840";
}
// XP2 pending 0x231d750
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::end() {
    /* XP2 assembly
    0x231d750: mov    rax,QWORD PTR [rdi+0x8]
    0x231d754: ret
    */
    throw "TODO: reconstruct 0x231d750";
}
// XP2 pending 0x27ba850
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::end() const {
    /* XP2 assembly
    0x27ba850: mov    rax,QWORD PTR [rdi+0x8]
    0x27ba854: ret
    */
    throw "TODO: reconstruct 0x27ba850";
}
// XP2 pending 0x22f4910
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>::size() const {
    /* XP2 assembly
    0x22f4910: mov    rax,QWORD PTR [rdi+0x8]
    0x22f4914: sub    rax,QWORD PTR [rdi]
    0x22f4917: shr    rax,0x3
    0x22f491b: ret
    */
    throw "TODO: reconstruct 0x22f4910";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>
// XP2 pending 0x2247190
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247190: xorps  xmm0,xmm0
    0x2247193: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247197: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224719b: movups XMMWORD PTR [rdi],xmm0
    0x224719e: ret
    */
    throw "TODO: reconstruct 0x2247190";
}
// XP2 pending 0x22484f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22484f0: push   rbx
    0x22484f1: mov    rbx,rdi
    0x22484f4: call   1e2aac0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::clear()@plt>
    0x22484f9: lea    rdi,[rbx+0x18]
    0x22484fd: call   1e9a4e0 <std::__1::__vector_base<GameCore::Definition::PseudoYield*, std::__1::allocator<GameCore::Definition::PseudoYield*> >::~__vector_base()@plt>
    0x2248502: mov    rdi,rbx
    0x2248505: pop    rbx
    0x2248506: jmp    1e9a4e0 <std::__1::__vector_base<GameCore::Definition::PseudoYield*, std::__1::allocator<GameCore::Definition::PseudoYield*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22484f0";
}
// XP2 pending 0x22a3a80
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::clear() {
    /* XP2 assembly
    0x22a3a80: push   r15
    0x22a3a82: push   r14
    0x22a3a84: push   rbx
    0x22a3a85: mov    r14,rdi
    0x22a3a88: mov    rbx,QWORD PTR [r14]
    0x22a3a8b: mov    r15,QWORD PTR [r14+0x8]
    0x22a3a8f: cmp    rbx,r15
    0x22a3a92: je     22a3ab7
    0x22a3a94: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3aa0: mov    rdi,QWORD PTR [rbx]
    0x22a3aa3: test   rdi,rdi
    0x22a3aa6: je     22a3aae
    0x22a3aa8: mov    rax,QWORD PTR [rdi]
    0x22a3aab: call   QWORD PTR [rax+0x8]
    0x22a3aae: add    rbx,0x8
    0x22a3ab2: cmp    r15,rbx
    0x22a3ab5: jne    22a3aa0
    0x22a3ab7: mov    rax,QWORD PTR [r14]
    0x22a3aba: mov    rcx,QWORD PTR [r14+0x18]
    0x22a3abe: mov    QWORD PTR [r14+0x8],rax
    0x22a3ac2: mov    QWORD PTR [r14+0x20],rcx
    0x22a3ac6: pop    rbx
    0x22a3ac7: pop    r14
    0x22a3ac9: pop    r15
    0x22a3acb: ret
    */
    throw "TODO: reconstruct 0x22a3a80";
}
// XP2 pending 0x22f5100
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f5100: push   r14
    0x22f5102: push   rbx
    0x22f5103: push   rax
    0x22f5104: mov    rbx,rdi
    0x22f5107: mov    r14d,esi
    0x22f510a: mov    rsi,r14
    0x22f510d: call   1edc110 <std::__1::vector<GameCore::Definition::PseudoYield*, std::__1::allocator<GameCore::Definition::PseudoYield*> >::reserve(unsigned long)@plt>
    0x22f5112: add    rbx,0x18
    0x22f5116: mov    rdi,rbx
    0x22f5119: mov    rsi,r14
    0x22f511c: add    rsp,0x8
    0x22f5120: pop    rbx
    0x22f5121: pop    r14
    0x22f5123: jmp    1edc110 <std::__1::vector<GameCore::Definition::PseudoYield*, std::__1::allocator<GameCore::Definition::PseudoYield*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f5100";
}
// XP2 pending 0x22f5140
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::push_back(GameCore::Definition::PseudoYield * value) {
    /* XP2 assembly
    0x22f5140: push   r14
    0x22f5142: push   rbx
    0x22f5143: push   rax
    0x22f5144: mov    rbx,rdi
    0x22f5147: mov    QWORD PTR [rsp],rsi
    0x22f514b: test   rsi,rsi
    0x22f514e: je     22f5198
    0x22f5150: mov    rax,QWORD PTR [rbx+0x8]
    0x22f5154: cmp    rax,QWORD PTR [rbx+0x10]
    0x22f5158: jae    22f5168
    0x22f515a: mov    rcx,QWORD PTR [rsp]
    0x22f515e: mov    QWORD PTR [rax],rcx
    0x22f5161: add    QWORD PTR [rbx+0x8],0x8
    0x22f5166: jmp    22f5173
    0x22f5168: mov    rsi,rsp
    0x22f516b: mov    rdi,rbx
    0x22f516e: call   1f4fe50 <void std::__1::vector<GameCore::Definition::PseudoYield*, std::__1::allocator<GameCore::Definition::PseudoYield*> >::__emplace_back_slow_path<GameCore::Definition::PseudoYield*&>(GameCore::Definition::PseudoYield*&)@plt>
    0x22f5173: mov    rdi,QWORD PTR [rbx+0x18]
    0x22f5177: mov    rsi,QWORD PTR [rbx+0x20]
    0x22f517b: lea    rbx,[rbx+0x18]
    0x22f517f: mov    r14,rsp
    0x22f5182: mov    rdx,r14
    0x22f5185: call   1f21010 <std::__1::__wrap_iter<GameCore::Definition::PseudoYield**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::PseudoYield**>, GameCore::Definition::PseudoYield*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::push_back(GameCore::Definition::PseudoYield*)::{lambda(GameCore::Definition::PseudoYield const*, GameCore::Definition::PseudoYield const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::PseudoYield**>, std::__1::__wrap_iter<GameCore::Definition::PseudoYield**>, GameCore::Definition::PseudoYield* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::push_back(GameCore::Definition::PseudoYield*)::{lambda(GameCore::Definition::PseudoYield const*, GameCore::Definition::PseudoYield const*)#1})@plt>
    0x22f518a: mov    rdi,rbx
    0x22f518d: mov    rsi,rax
    0x22f5190: mov    rdx,r14
    0x22f5193: call   1ec2280 <std::__1::__wrap_iter<GameCore::Definition::PseudoYield**> std::__1::vector<GameCore::Definition::PseudoYield*, std::__1::allocator<GameCore::Definition::PseudoYield*> >::emplace<GameCore::Definition::PseudoYield*&>(std::__1::__wrap_iter<GameCore::Definition::PseudoYield* const*>, GameCore::Definition::PseudoYield*&)@plt>
    0x22f5198: add    rsp,0x8
    0x22f519c: pop    rbx
    0x22f519d: pop    r14
    0x22f519f: ret
    */
    throw "TODO: reconstruct 0x22f5140";
}
// XP2 pending 0x231d7c0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::begin() {
    /* XP2 assembly
    0x231d7c0: mov    rax,QWORD PTR [rdi]
    0x231d7c3: ret
    */
    throw "TODO: reconstruct 0x231d7c0";
}
// XP2 pending 0x203c770
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::begin() const {
    /* XP2 assembly
    0x203c770: mov    rax,QWORD PTR [rdi]
    0x203c773: ret
    */
    throw "TODO: reconstruct 0x203c770";
}
// XP2 pending 0x231d7d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::end() {
    /* XP2 assembly
    0x231d7d0: mov    rax,QWORD PTR [rdi+0x8]
    0x231d7d4: ret
    */
    throw "TODO: reconstruct 0x231d7d0";
}
// XP2 pending 0x203c780
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::end() const {
    /* XP2 assembly
    0x203c780: mov    rax,QWORD PTR [rdi+0x8]
    0x203c784: ret
    */
    throw "TODO: reconstruct 0x203c780";
}
// XP2 pending 0x210f040
const GameCore::Definition::PseudoYield * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x210f040: push   rbp
    0x210f041: push   r15
    0x210f043: push   r14
    0x210f045: push   rbx
    0x210f046: push   rax
    0x210f047: mov    r15d,esi
    0x210f04a: mov    rbx,QWORD PTR [rdi]
    0x210f04d: mov    rbp,QWORD PTR [rdi+0x8]
    0x210f051: xor    r14d,r14d
    0x210f054: cmp    rbx,rbp
    0x210f057: je     210f07b
    0x210f059: nop    DWORD PTR [rax+0x0]
    0x210f060: mov    rdi,QWORD PTR [rbx]
    0x210f063: call   1e51070 <GameCore::Definition::PseudoYield::GetDatabaseRowId() const@plt>
    0x210f068: cmp    eax,r15d
    0x210f06b: je     210f078
    0x210f06d: add    rbx,0x8
    0x210f071: cmp    rbp,rbx
    0x210f074: jne    210f060
    0x210f076: jmp    210f07b
    0x210f078: mov    r14,QWORD PTR [rbx]
    0x210f07b: mov    rax,r14
    0x210f07e: add    rsp,0x8
    0x210f082: pop    rbx
    0x210f083: pop    r14
    0x210f085: pop    r15
    0x210f087: pop    rbp
    0x210f088: ret
    */
    throw "TODO: reconstruct 0x210f040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>
// XP2 pending 0x22471b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22471b0: xorps  xmm0,xmm0
    0x22471b3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22471b7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22471bb: movups XMMWORD PTR [rdi],xmm0
    0x22471be: ret
    */
    throw "TODO: reconstruct 0x22471b0";
}
// XP2 pending 0x22484b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22484b0: push   rbx
    0x22484b1: mov    rbx,rdi
    0x22484b4: call   1f75b80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::clear()@plt>
    0x22484b9: lea    rdi,[rbx+0x18]
    0x22484bd: call   1f5ac50 <std::__1::__vector_base<GameCore::Definition::RandomAgenda*, std::__1::allocator<GameCore::Definition::RandomAgenda*> >::~__vector_base()@plt>
    0x22484c2: mov    rdi,rbx
    0x22484c5: pop    rbx
    0x22484c6: jmp    1f5ac50 <std::__1::__vector_base<GameCore::Definition::RandomAgenda*, std::__1::allocator<GameCore::Definition::RandomAgenda*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22484b0";
}
// XP2 pending 0x22a3b60
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::clear() {
    /* XP2 assembly
    0x22a3b60: push   r15
    0x22a3b62: push   r14
    0x22a3b64: push   rbx
    0x22a3b65: mov    r14,rdi
    0x22a3b68: mov    rbx,QWORD PTR [r14]
    0x22a3b6b: mov    r15,QWORD PTR [r14+0x8]
    0x22a3b6f: cmp    rbx,r15
    0x22a3b72: je     22a3b97
    0x22a3b74: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3b80: mov    rdi,QWORD PTR [rbx]
    0x22a3b83: test   rdi,rdi
    0x22a3b86: je     22a3b8e
    0x22a3b88: mov    rax,QWORD PTR [rdi]
    0x22a3b8b: call   QWORD PTR [rax+0x8]
    0x22a3b8e: add    rbx,0x8
    0x22a3b92: cmp    r15,rbx
    0x22a3b95: jne    22a3b80
    0x22a3b97: mov    rax,QWORD PTR [r14]
    0x22a3b9a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a3b9e: mov    QWORD PTR [r14+0x8],rax
    0x22a3ba2: mov    QWORD PTR [r14+0x20],rcx
    0x22a3ba6: pop    rbx
    0x22a3ba7: pop    r14
    0x22a3ba9: pop    r15
    0x22a3bab: ret
    */
    throw "TODO: reconstruct 0x22a3b60";
}
// XP2 pending 0x22f6140
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f6140: push   r14
    0x22f6142: push   rbx
    0x22f6143: push   rax
    0x22f6144: mov    rbx,rdi
    0x22f6147: mov    r14d,esi
    0x22f614a: mov    rsi,r14
    0x22f614d: call   1f4e360 <std::__1::vector<GameCore::Definition::RandomAgenda*, std::__1::allocator<GameCore::Definition::RandomAgenda*> >::reserve(unsigned long)@plt>
    0x22f6152: add    rbx,0x18
    0x22f6156: mov    rdi,rbx
    0x22f6159: mov    rsi,r14
    0x22f615c: add    rsp,0x8
    0x22f6160: pop    rbx
    0x22f6161: pop    r14
    0x22f6163: jmp    1f4e360 <std::__1::vector<GameCore::Definition::RandomAgenda*, std::__1::allocator<GameCore::Definition::RandomAgenda*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f6140";
}
// XP2 pending 0x22f6190
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::push_back(GameCore::Definition::RandomAgenda * value) {
    /* XP2 assembly
    0x22f6190: push   r14
    0x22f6192: push   rbx
    0x22f6193: push   rax
    0x22f6194: mov    rbx,rdi
    0x22f6197: mov    QWORD PTR [rsp],rsi
    0x22f619b: test   rsi,rsi
    0x22f619e: je     22f61e8
    0x22f61a0: mov    rax,QWORD PTR [rbx+0x8]
    0x22f61a4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22f61a8: jae    22f61b8
    0x22f61aa: mov    rcx,QWORD PTR [rsp]
    0x22f61ae: mov    QWORD PTR [rax],rcx
    0x22f61b1: add    QWORD PTR [rbx+0x8],0x8
    0x22f61b6: jmp    22f61c3
    0x22f61b8: mov    rsi,rsp
    0x22f61bb: mov    rdi,rbx
    0x22f61be: call   1e72b00 <void std::__1::vector<GameCore::Definition::RandomAgenda*, std::__1::allocator<GameCore::Definition::RandomAgenda*> >::__emplace_back_slow_path<GameCore::Definition::RandomAgenda*&>(GameCore::Definition::RandomAgenda*&)@plt>
    0x22f61c3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22f61c7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22f61cb: lea    rbx,[rbx+0x18]
    0x22f61cf: mov    r14,rsp
    0x22f61d2: mov    rdx,r14
    0x22f61d5: call   1faf4c0 <std::__1::__wrap_iter<GameCore::Definition::RandomAgenda**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::RandomAgenda**>, GameCore::Definition::RandomAgenda*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::push_back(GameCore::Definition::RandomAgenda*)::{lambda(GameCore::Definition::RandomAgenda const*, GameCore::Definition::RandomAgenda const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::RandomAgenda**>, std::__1::__wrap_iter<GameCore::Definition::RandomAgenda**>, GameCore::Definition::RandomAgenda* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::push_back(GameCore::Definition::RandomAgenda*)::{lambda(GameCore::Definition::RandomAgenda const*, GameCore::Definition::RandomAgenda const*)#1})@plt>
    0x22f61da: mov    rdi,rbx
    0x22f61dd: mov    rsi,rax
    0x22f61e0: mov    rdx,r14
    0x22f61e3: call   1e1f700 <std::__1::__wrap_iter<GameCore::Definition::RandomAgenda**> std::__1::vector<GameCore::Definition::RandomAgenda*, std::__1::allocator<GameCore::Definition::RandomAgenda*> >::emplace<GameCore::Definition::RandomAgenda*&>(std::__1::__wrap_iter<GameCore::Definition::RandomAgenda* const*>, GameCore::Definition::RandomAgenda*&)@plt>
    0x22f61e8: add    rsp,0x8
    0x22f61ec: pop    rbx
    0x22f61ed: pop    r14
    0x22f61ef: ret
    */
    throw "TODO: reconstruct 0x22f6190";
}
// XP2 pending 0x229beb0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::begin() {
    /* XP2 assembly
    0x229beb0: mov    rax,QWORD PTR [rdi]
    0x229beb3: ret
    */
    throw "TODO: reconstruct 0x229beb0";
}
// XP2 pending 0x229bec0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::end() {
    /* XP2 assembly
    0x229bec0: mov    rax,QWORD PTR [rdi+0x8]
    0x229bec4: ret
    */
    throw "TODO: reconstruct 0x229bec0";
}
// XP2 pending 0x22825c0
const GameCore::Definition::RandomAgenda * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x22825c0: push   rbp
    0x22825c1: push   r15
    0x22825c3: push   r14
    0x22825c5: push   rbx
    0x22825c6: push   rax
    0x22825c7: mov    r15d,esi
    0x22825ca: mov    rbx,QWORD PTR [rdi]
    0x22825cd: mov    rbp,QWORD PTR [rdi+0x8]
    0x22825d1: xor    r14d,r14d
    0x22825d4: cmp    rbx,rbp
    0x22825d7: je     22825fb
    0x22825d9: nop    DWORD PTR [rax+0x0]
    0x22825e0: mov    rdi,QWORD PTR [rbx]
    0x22825e3: call   1f05dd0 <GameCore::Definition::RandomAgenda::GetDatabaseRowId() const@plt>
    0x22825e8: cmp    eax,r15d
    0x22825eb: je     22825f8
    0x22825ed: add    rbx,0x8
    0x22825f1: cmp    rbp,rbx
    0x22825f4: jne    22825e0
    0x22825f6: jmp    22825fb
    0x22825f8: mov    r14,QWORD PTR [rbx]
    0x22825fb: mov    rax,r14
    0x22825fe: add    rsp,0x8
    0x2282602: pop    rbx
    0x2282603: pop    r14
    0x2282605: pop    r15
    0x2282607: pop    rbp
    0x2282608: ret
    */
    throw "TODO: reconstruct 0x22825c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>
// XP2 pending 0x22471f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22471f0: xorps  xmm0,xmm0
    0x22471f3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22471f7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22471fb: movups XMMWORD PTR [rdi],xmm0
    0x22471fe: ret
    */
    throw "TODO: reconstruct 0x22471f0";
}
// XP2 pending 0x2248430
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248430: push   rbx
    0x2248431: mov    rbx,rdi
    0x2248434: call   1f0d5b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::clear()@plt>
    0x2248439: lea    rdi,[rbx+0x18]
    0x224843d: call   1f6afe0 <std::__1::__vector_base<GameCore::Definition::RandomAgendaForCivic*, std::__1::allocator<GameCore::Definition::RandomAgendaForCivic*> >::~__vector_base()@plt>
    0x2248442: mov    rdi,rbx
    0x2248445: pop    rbx
    0x2248446: jmp    1f6afe0 <std::__1::__vector_base<GameCore::Definition::RandomAgendaForCivic*, std::__1::allocator<GameCore::Definition::RandomAgendaForCivic*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248430";
}
// XP2 pending 0x22a3d20
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::clear() {
    /* XP2 assembly
    0x22a3d20: push   r15
    0x22a3d22: push   r14
    0x22a3d24: push   rbx
    0x22a3d25: mov    r14,rdi
    0x22a3d28: mov    rbx,QWORD PTR [r14]
    0x22a3d2b: mov    r15,QWORD PTR [r14+0x8]
    0x22a3d2f: cmp    rbx,r15
    0x22a3d32: je     22a3d57
    0x22a3d34: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3d40: mov    rdi,QWORD PTR [rbx]
    0x22a3d43: test   rdi,rdi
    0x22a3d46: je     22a3d4e
    0x22a3d48: mov    rax,QWORD PTR [rdi]
    0x22a3d4b: call   QWORD PTR [rax+0x8]
    0x22a3d4e: add    rbx,0x8
    0x22a3d52: cmp    r15,rbx
    0x22a3d55: jne    22a3d40
    0x22a3d57: mov    rax,QWORD PTR [r14]
    0x22a3d5a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a3d5e: mov    QWORD PTR [r14+0x8],rax
    0x22a3d62: mov    QWORD PTR [r14+0x20],rcx
    0x22a3d66: pop    rbx
    0x22a3d67: pop    r14
    0x22a3d69: pop    r15
    0x22a3d6b: ret
    */
    throw "TODO: reconstruct 0x22a3d20";
}
// XP2 pending 0x22f77a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f77a0: push   r14
    0x22f77a2: push   rbx
    0x22f77a3: push   rax
    0x22f77a4: mov    rbx,rdi
    0x22f77a7: mov    r14d,esi
    0x22f77aa: mov    rsi,r14
    0x22f77ad: call   1f4cd00 <std::__1::vector<GameCore::Definition::RandomAgendaForCivic*, std::__1::allocator<GameCore::Definition::RandomAgendaForCivic*> >::reserve(unsigned long)@plt>
    0x22f77b2: add    rbx,0x18
    0x22f77b6: mov    rdi,rbx
    0x22f77b9: mov    rsi,r14
    0x22f77bc: add    rsp,0x8
    0x22f77c0: pop    rbx
    0x22f77c1: pop    r14
    0x22f77c3: jmp    1f4cd00 <std::__1::vector<GameCore::Definition::RandomAgendaForCivic*, std::__1::allocator<GameCore::Definition::RandomAgendaForCivic*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f77a0";
}
// XP2 pending 0x22f77f0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::push_back(GameCore::Definition::RandomAgendaForCivic * value) {
    /* XP2 assembly
    0x22f77f0: push   r14
    0x22f77f2: push   rbx
    0x22f77f3: push   rax
    0x22f77f4: mov    rbx,rdi
    0x22f77f7: mov    QWORD PTR [rsp],rsi
    0x22f77fb: test   rsi,rsi
    0x22f77fe: je     22f7848
    0x22f7800: mov    rax,QWORD PTR [rbx+0x8]
    0x22f7804: cmp    rax,QWORD PTR [rbx+0x10]
    0x22f7808: jae    22f7818
    0x22f780a: mov    rcx,QWORD PTR [rsp]
    0x22f780e: mov    QWORD PTR [rax],rcx
    0x22f7811: add    QWORD PTR [rbx+0x8],0x8
    0x22f7816: jmp    22f7823
    0x22f7818: mov    rsi,rsp
    0x22f781b: mov    rdi,rbx
    0x22f781e: call   1e0b750 <void std::__1::vector<GameCore::Definition::RandomAgendaForCivic*, std::__1::allocator<GameCore::Definition::RandomAgendaForCivic*> >::__emplace_back_slow_path<GameCore::Definition::RandomAgendaForCivic*&>(GameCore::Definition::RandomAgendaForCivic*&)@plt>
    0x22f7823: mov    rdi,QWORD PTR [rbx+0x18]
    0x22f7827: mov    rsi,QWORD PTR [rbx+0x20]
    0x22f782b: lea    rbx,[rbx+0x18]
    0x22f782f: mov    r14,rsp
    0x22f7832: mov    rdx,r14
    0x22f7835: call   1f87200 <std::__1::__wrap_iter<GameCore::Definition::RandomAgendaForCivic**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::RandomAgendaForCivic**>, GameCore::Definition::RandomAgendaForCivic*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::push_back(GameCore::Definition::RandomAgendaForCivic*)::{lambda(GameCore::Definition::RandomAgendaForCivic const*, GameCore::Definition::RandomAgendaForCivic const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::RandomAgendaForCivic**>, std::__1::__wrap_iter<GameCore::Definition::RandomAgendaForCivic**>, GameCore::Definition::RandomAgendaForCivic* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::push_back(GameCore::Definition::RandomAgendaForCivic*)::{lambda(GameCore::Definition::RandomAgendaForCivic const*, GameCore::Definition::RandomAgendaForCivic const*)#1})@plt>
    0x22f783a: mov    rdi,rbx
    0x22f783d: mov    rsi,rax
    0x22f7840: mov    rdx,r14
    0x22f7843: call   1f0ae40 <std::__1::__wrap_iter<GameCore::Definition::RandomAgendaForCivic**> std::__1::vector<GameCore::Definition::RandomAgendaForCivic*, std::__1::allocator<GameCore::Definition::RandomAgendaForCivic*> >::emplace<GameCore::Definition::RandomAgendaForCivic*&>(std::__1::__wrap_iter<GameCore::Definition::RandomAgendaForCivic* const*>, GameCore::Definition::RandomAgendaForCivic*&)@plt>
    0x22f7848: add    rsp,0x8
    0x22f784c: pop    rbx
    0x22f784d: pop    r14
    0x22f784f: ret
    */
    throw "TODO: reconstruct 0x22f77f0";
}
// XP2 pending 0x229c220
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::begin() {
    /* XP2 assembly
    0x229c220: mov    rax,QWORD PTR [rdi]
    0x229c223: ret
    */
    throw "TODO: reconstruct 0x229c220";
}
// XP2 pending 0x2b02740
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::begin() const {
    /* XP2 assembly
    0x2b02740: mov    rax,QWORD PTR [rdi]
    0x2b02743: ret
    */
    throw "TODO: reconstruct 0x2b02740";
}
// XP2 pending 0x229c230
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::end() {
    /* XP2 assembly
    0x229c230: mov    rax,QWORD PTR [rdi+0x8]
    0x229c234: ret
    */
    throw "TODO: reconstruct 0x229c230";
}
// XP2 pending 0x2b02750
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::end() const {
    /* XP2 assembly
    0x2b02750: mov    rax,QWORD PTR [rdi+0x8]
    0x2b02754: ret
    */
    throw "TODO: reconstruct 0x2b02750";
}
// XP2 pending 0x22f77e0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaForCivic>::size() const {
    /* XP2 assembly
    0x22f77e0: mov    rax,QWORD PTR [rdi+0x8]
    0x22f77e4: sub    rax,QWORD PTR [rdi]
    0x22f77e7: shr    rax,0x3
    0x22f77eb: ret
    */
    throw "TODO: reconstruct 0x22f77e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>
// XP2 pending 0x2247200
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247200: xorps  xmm0,xmm0
    0x2247203: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247207: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224720b: movups XMMWORD PTR [rdi],xmm0
    0x224720e: ret
    */
    throw "TODO: reconstruct 0x2247200";
}
// XP2 pending 0x2248410
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248410: push   rbx
    0x2248411: mov    rbx,rdi
    0x2248414: call   1f6eca0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::clear()@plt>
    0x2248419: lea    rdi,[rbx+0x18]
    0x224841d: call   1efb890 <std::__1::__vector_base<GameCore::Definition::RandomAgendaInEra*, std::__1::allocator<GameCore::Definition::RandomAgendaInEra*> >::~__vector_base()@plt>
    0x2248422: mov    rdi,rbx
    0x2248425: pop    rbx
    0x2248426: jmp    1efb890 <std::__1::__vector_base<GameCore::Definition::RandomAgendaInEra*, std::__1::allocator<GameCore::Definition::RandomAgendaInEra*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248410";
}
// XP2 pending 0x22a3d90
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::clear() {
    /* XP2 assembly
    0x22a3d90: push   r15
    0x22a3d92: push   r14
    0x22a3d94: push   rbx
    0x22a3d95: mov    r14,rdi
    0x22a3d98: mov    rbx,QWORD PTR [r14]
    0x22a3d9b: mov    r15,QWORD PTR [r14+0x8]
    0x22a3d9f: cmp    rbx,r15
    0x22a3da2: je     22a3dc7
    0x22a3da4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3db0: mov    rdi,QWORD PTR [rbx]
    0x22a3db3: test   rdi,rdi
    0x22a3db6: je     22a3dbe
    0x22a3db8: mov    rax,QWORD PTR [rdi]
    0x22a3dbb: call   QWORD PTR [rax+0x8]
    0x22a3dbe: add    rbx,0x8
    0x22a3dc2: cmp    r15,rbx
    0x22a3dc5: jne    22a3db0
    0x22a3dc7: mov    rax,QWORD PTR [r14]
    0x22a3dca: mov    rcx,QWORD PTR [r14+0x18]
    0x22a3dce: mov    QWORD PTR [r14+0x8],rax
    0x22a3dd2: mov    QWORD PTR [r14+0x20],rcx
    0x22a3dd6: pop    rbx
    0x22a3dd7: pop    r14
    0x22a3dd9: pop    r15
    0x22a3ddb: ret
    */
    throw "TODO: reconstruct 0x22a3d90";
}
// XP2 pending 0x22f7fd0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f7fd0: push   r14
    0x22f7fd2: push   rbx
    0x22f7fd3: push   rax
    0x22f7fd4: mov    rbx,rdi
    0x22f7fd7: mov    r14d,esi
    0x22f7fda: mov    rsi,r14
    0x22f7fdd: call   1f1abd0 <std::__1::vector<GameCore::Definition::RandomAgendaInEra*, std::__1::allocator<GameCore::Definition::RandomAgendaInEra*> >::reserve(unsigned long)@plt>
    0x22f7fe2: add    rbx,0x18
    0x22f7fe6: mov    rdi,rbx
    0x22f7fe9: mov    rsi,r14
    0x22f7fec: add    rsp,0x8
    0x22f7ff0: pop    rbx
    0x22f7ff1: pop    r14
    0x22f7ff3: jmp    1f1abd0 <std::__1::vector<GameCore::Definition::RandomAgendaInEra*, std::__1::allocator<GameCore::Definition::RandomAgendaInEra*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f7fd0";
}
// XP2 pending 0x22f8020
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::push_back(GameCore::Definition::RandomAgendaInEra * value) {
    /* XP2 assembly
    0x22f8020: push   r14
    0x22f8022: push   rbx
    0x22f8023: push   rax
    0x22f8024: mov    rbx,rdi
    0x22f8027: mov    QWORD PTR [rsp],rsi
    0x22f802b: test   rsi,rsi
    0x22f802e: je     22f8078
    0x22f8030: mov    rax,QWORD PTR [rbx+0x8]
    0x22f8034: cmp    rax,QWORD PTR [rbx+0x10]
    0x22f8038: jae    22f8048
    0x22f803a: mov    rcx,QWORD PTR [rsp]
    0x22f803e: mov    QWORD PTR [rax],rcx
    0x22f8041: add    QWORD PTR [rbx+0x8],0x8
    0x22f8046: jmp    22f8053
    0x22f8048: mov    rsi,rsp
    0x22f804b: mov    rdi,rbx
    0x22f804e: call   1e36130 <void std::__1::vector<GameCore::Definition::RandomAgendaInEra*, std::__1::allocator<GameCore::Definition::RandomAgendaInEra*> >::__emplace_back_slow_path<GameCore::Definition::RandomAgendaInEra*&>(GameCore::Definition::RandomAgendaInEra*&)@plt>
    0x22f8053: mov    rdi,QWORD PTR [rbx+0x18]
    0x22f8057: mov    rsi,QWORD PTR [rbx+0x20]
    0x22f805b: lea    rbx,[rbx+0x18]
    0x22f805f: mov    r14,rsp
    0x22f8062: mov    rdx,r14
    0x22f8065: call   1e8d2d0 <std::__1::__wrap_iter<GameCore::Definition::RandomAgendaInEra**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::RandomAgendaInEra**>, GameCore::Definition::RandomAgendaInEra*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::push_back(GameCore::Definition::RandomAgendaInEra*)::{lambda(GameCore::Definition::RandomAgendaInEra const*, GameCore::Definition::RandomAgendaInEra const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::RandomAgendaInEra**>, std::__1::__wrap_iter<GameCore::Definition::RandomAgendaInEra**>, GameCore::Definition::RandomAgendaInEra* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::push_back(GameCore::Definition::RandomAgendaInEra*)::{lambda(GameCore::Definition::RandomAgendaInEra const*, GameCore::Definition::RandomAgendaInEra const*)#1})@plt>
    0x22f806a: mov    rdi,rbx
    0x22f806d: mov    rsi,rax
    0x22f8070: mov    rdx,r14
    0x22f8073: call   1f5eab0 <std::__1::__wrap_iter<GameCore::Definition::RandomAgendaInEra**> std::__1::vector<GameCore::Definition::RandomAgendaInEra*, std::__1::allocator<GameCore::Definition::RandomAgendaInEra*> >::emplace<GameCore::Definition::RandomAgendaInEra*&>(std::__1::__wrap_iter<GameCore::Definition::RandomAgendaInEra* const*>, GameCore::Definition::RandomAgendaInEra*&)@plt>
    0x22f8078: add    rsp,0x8
    0x22f807c: pop    rbx
    0x22f807d: pop    r14
    0x22f807f: ret
    */
    throw "TODO: reconstruct 0x22f8020";
}
// XP2 pending 0x229c680
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::begin() {
    /* XP2 assembly
    0x229c680: mov    rax,QWORD PTR [rdi]
    0x229c683: ret
    */
    throw "TODO: reconstruct 0x229c680";
}
// XP2 pending 0x29fb9f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::begin() const {
    /* XP2 assembly
    0x29fb9f0: mov    rax,QWORD PTR [rdi]
    0x29fb9f3: ret
    */
    throw "TODO: reconstruct 0x29fb9f0";
}
// XP2 pending 0x229c690
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::end() {
    /* XP2 assembly
    0x229c690: mov    rax,QWORD PTR [rdi+0x8]
    0x229c694: ret
    */
    throw "TODO: reconstruct 0x229c690";
}
// XP2 pending 0x29fba00
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::end() const {
    /* XP2 assembly
    0x29fba00: mov    rax,QWORD PTR [rdi+0x8]
    0x29fba04: ret
    */
    throw "TODO: reconstruct 0x29fba00";
}
// XP2 pending 0x22f8010
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgendaInEra>::size() const {
    /* XP2 assembly
    0x22f8010: mov    rax,QWORD PTR [rdi+0x8]
    0x22f8014: sub    rax,QWORD PTR [rdi]
    0x22f8017: shr    rax,0x3
    0x22f801b: ret
    */
    throw "TODO: reconstruct 0x22f8010";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>
// XP2 pending 0x22471c0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22471c0: xorps  xmm0,xmm0
    0x22471c3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22471c7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22471cb: movups XMMWORD PTR [rdi],xmm0
    0x22471ce: ret
    */
    throw "TODO: reconstruct 0x22471c0";
}
// XP2 pending 0x2248490
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248490: push   rbx
    0x2248491: mov    rbx,rdi
    0x2248494: call   1f97730 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::clear()@plt>
    0x2248499: lea    rdi,[rbx+0x18]
    0x224849d: call   1ef2b30 <std::__1::__vector_base<GameCore::Definition::RandomAgenda_XP2*, std::__1::allocator<GameCore::Definition::RandomAgenda_XP2*> >::~__vector_base()@plt>
    0x22484a2: mov    rdi,rbx
    0x22484a5: pop    rbx
    0x22484a6: jmp    1ef2b30 <std::__1::__vector_base<GameCore::Definition::RandomAgenda_XP2*, std::__1::allocator<GameCore::Definition::RandomAgenda_XP2*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248490";
}
// XP2 pending 0x22a3bd0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::clear() {
    /* XP2 assembly
    0x22a3bd0: push   r15
    0x22a3bd2: push   r14
    0x22a3bd4: push   rbx
    0x22a3bd5: mov    r14,rdi
    0x22a3bd8: mov    rbx,QWORD PTR [r14]
    0x22a3bdb: mov    r15,QWORD PTR [r14+0x8]
    0x22a3bdf: cmp    rbx,r15
    0x22a3be2: je     22a3c07
    0x22a3be4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3bf0: mov    rdi,QWORD PTR [rbx]
    0x22a3bf3: test   rdi,rdi
    0x22a3bf6: je     22a3bfe
    0x22a3bf8: mov    rax,QWORD PTR [rdi]
    0x22a3bfb: call   QWORD PTR [rax+0x8]
    0x22a3bfe: add    rbx,0x8
    0x22a3c02: cmp    r15,rbx
    0x22a3c05: jne    22a3bf0
    0x22a3c07: mov    rax,QWORD PTR [r14]
    0x22a3c0a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a3c0e: mov    QWORD PTR [r14+0x8],rax
    0x22a3c12: mov    QWORD PTR [r14+0x20],rcx
    0x22a3c16: pop    rbx
    0x22a3c17: pop    r14
    0x22a3c19: pop    r15
    0x22a3c1b: ret
    */
    throw "TODO: reconstruct 0x22a3bd0";
}
// XP2 pending 0x22f6970
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f6970: push   r14
    0x22f6972: push   rbx
    0x22f6973: push   rax
    0x22f6974: mov    rbx,rdi
    0x22f6977: mov    r14d,esi
    0x22f697a: mov    rsi,r14
    0x22f697d: call   1e1cb10 <std::__1::vector<GameCore::Definition::RandomAgenda_XP2*, std::__1::allocator<GameCore::Definition::RandomAgenda_XP2*> >::reserve(unsigned long)@plt>
    0x22f6982: add    rbx,0x18
    0x22f6986: mov    rdi,rbx
    0x22f6989: mov    rsi,r14
    0x22f698c: add    rsp,0x8
    0x22f6990: pop    rbx
    0x22f6991: pop    r14
    0x22f6993: jmp    1e1cb10 <std::__1::vector<GameCore::Definition::RandomAgenda_XP2*, std::__1::allocator<GameCore::Definition::RandomAgenda_XP2*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f6970";
}
// XP2 pending 0x22f69c0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::push_back(GameCore::Definition::RandomAgenda_XP2 * value) {
    /* XP2 assembly
    0x22f69c0: push   r14
    0x22f69c2: push   rbx
    0x22f69c3: push   rax
    0x22f69c4: mov    rbx,rdi
    0x22f69c7: mov    QWORD PTR [rsp],rsi
    0x22f69cb: test   rsi,rsi
    0x22f69ce: je     22f6a18
    0x22f69d0: mov    rax,QWORD PTR [rbx+0x8]
    0x22f69d4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22f69d8: jae    22f69e8
    0x22f69da: mov    rcx,QWORD PTR [rsp]
    0x22f69de: mov    QWORD PTR [rax],rcx
    0x22f69e1: add    QWORD PTR [rbx+0x8],0x8
    0x22f69e6: jmp    22f69f3
    0x22f69e8: mov    rsi,rsp
    0x22f69eb: mov    rdi,rbx
    0x22f69ee: call   1e8ce80 <void std::__1::vector<GameCore::Definition::RandomAgenda_XP2*, std::__1::allocator<GameCore::Definition::RandomAgenda_XP2*> >::__emplace_back_slow_path<GameCore::Definition::RandomAgenda_XP2*&>(GameCore::Definition::RandomAgenda_XP2*&)@plt>
    0x22f69f3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22f69f7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22f69fb: lea    rbx,[rbx+0x18]
    0x22f69ff: mov    r14,rsp
    0x22f6a02: mov    rdx,r14
    0x22f6a05: call   1f5b480 <std::__1::__wrap_iter<GameCore::Definition::RandomAgenda_XP2**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::RandomAgenda_XP2**>, GameCore::Definition::RandomAgenda_XP2*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::push_back(GameCore::Definition::RandomAgenda_XP2*)::{lambda(GameCore::Definition::RandomAgenda_XP2 const*, GameCore::Definition::RandomAgenda_XP2 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::RandomAgenda_XP2**>, std::__1::__wrap_iter<GameCore::Definition::RandomAgenda_XP2**>, GameCore::Definition::RandomAgenda_XP2* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::push_back(GameCore::Definition::RandomAgenda_XP2*)::{lambda(GameCore::Definition::RandomAgenda_XP2 const*, GameCore::Definition::RandomAgenda_XP2 const*)#1})@plt>
    0x22f6a0a: mov    rdi,rbx
    0x22f6a0d: mov    rsi,rax
    0x22f6a10: mov    rdx,r14
    0x22f6a13: call   1e08c00 <std::__1::__wrap_iter<GameCore::Definition::RandomAgenda_XP2**> std::__1::vector<GameCore::Definition::RandomAgenda_XP2*, std::__1::allocator<GameCore::Definition::RandomAgenda_XP2*> >::emplace<GameCore::Definition::RandomAgenda_XP2*&>(std::__1::__wrap_iter<GameCore::Definition::RandomAgenda_XP2* const*>, GameCore::Definition::RandomAgenda_XP2*&)@plt>
    0x22f6a18: add    rsp,0x8
    0x22f6a1c: pop    rbx
    0x22f6a1d: pop    r14
    0x22f6a1f: ret
    */
    throw "TODO: reconstruct 0x22f69c0";
}
// XP2 pending 0x229c740
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::begin() {
    /* XP2 assembly
    0x229c740: mov    rax,QWORD PTR [rdi]
    0x229c743: ret
    */
    throw "TODO: reconstruct 0x229c740";
}
// XP2 pending 0x229c750
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::end() {
    /* XP2 assembly
    0x229c750: mov    rax,QWORD PTR [rdi+0x8]
    0x229c754: ret
    */
    throw "TODO: reconstruct 0x229c750";
}
// XP2 pending 0x22f69b0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomAgenda_XP2>::size() const {
    /* XP2 assembly
    0x22f69b0: mov    rax,QWORD PTR [rdi+0x8]
    0x22f69b4: sub    rax,QWORD PTR [rdi]
    0x22f69b7: shr    rax,0x3
    0x22f69bb: ret
    */
    throw "TODO: reconstruct 0x22f69b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>
// XP2 pending 0x2247210
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247210: xorps  xmm0,xmm0
    0x2247213: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247217: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224721b: movups XMMWORD PTR [rdi],xmm0
    0x224721e: ret
    */
    throw "TODO: reconstruct 0x2247210";
}
// XP2 pending 0x22483f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22483f0: push   rbx
    0x22483f1: mov    rbx,rdi
    0x22483f4: call   1f369d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::clear()@plt>
    0x22483f9: lea    rdi,[rbx+0x18]
    0x22483fd: call   1eb11a0 <std::__1::__vector_base<GameCore::Definition::RandomEvent*, std::__1::allocator<GameCore::Definition::RandomEvent*> >::~__vector_base()@plt>
    0x2248402: mov    rdi,rbx
    0x2248405: pop    rbx
    0x2248406: jmp    1eb11a0 <std::__1::__vector_base<GameCore::Definition::RandomEvent*, std::__1::allocator<GameCore::Definition::RandomEvent*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22483f0";
}
// XP2 pending 0x22a3e00
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::clear() {
    /* XP2 assembly
    0x22a3e00: push   r15
    0x22a3e02: push   r14
    0x22a3e04: push   rbx
    0x22a3e05: mov    r14,rdi
    0x22a3e08: mov    rbx,QWORD PTR [r14]
    0x22a3e0b: mov    r15,QWORD PTR [r14+0x8]
    0x22a3e0f: cmp    rbx,r15
    0x22a3e12: je     22a3e37
    0x22a3e14: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a3e20: mov    rdi,QWORD PTR [rbx]
    0x22a3e23: test   rdi,rdi
    0x22a3e26: je     22a3e2e
    0x22a3e28: mov    rax,QWORD PTR [rdi]
    0x22a3e2b: call   QWORD PTR [rax+0x8]
    0x22a3e2e: add    rbx,0x8
    0x22a3e32: cmp    r15,rbx
    0x22a3e35: jne    22a3e20
    0x22a3e37: mov    rax,QWORD PTR [r14]
    0x22a3e3a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a3e3e: mov    QWORD PTR [r14+0x8],rax
    0x22a3e42: mov    QWORD PTR [r14+0x20],rcx
    0x22a3e46: pop    rbx
    0x22a3e47: pop    r14
    0x22a3e49: pop    r15
    0x22a3e4b: ret
    */
    throw "TODO: reconstruct 0x22a3e00";
}
// XP2 pending 0x22f8800
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22f8800: push   r14
    0x22f8802: push   rbx
    0x22f8803: push   rax
    0x22f8804: mov    rbx,rdi
    0x22f8807: mov    r14d,esi
    0x22f880a: mov    rsi,r14
    0x22f880d: call   1ebf970 <std::__1::vector<GameCore::Definition::RandomEvent*, std::__1::allocator<GameCore::Definition::RandomEvent*> >::reserve(unsigned long)@plt>
    0x22f8812: add    rbx,0x18
    0x22f8816: mov    rdi,rbx
    0x22f8819: mov    rsi,r14
    0x22f881c: add    rsp,0x8
    0x22f8820: pop    rbx
    0x22f8821: pop    r14
    0x22f8823: jmp    1ebf970 <std::__1::vector<GameCore::Definition::RandomEvent*, std::__1::allocator<GameCore::Definition::RandomEvent*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22f8800";
}
// XP2 pending 0x22f8850
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::push_back(GameCore::Definition::RandomEvent * value) {
    /* XP2 assembly
    0x22f8850: push   r14
    0x22f8852: push   rbx
    0x22f8853: push   rax
    0x22f8854: mov    rbx,rdi
    0x22f8857: mov    QWORD PTR [rsp],rsi
    0x22f885b: test   rsi,rsi
    0x22f885e: je     22f88a8
    0x22f8860: mov    rax,QWORD PTR [rbx+0x8]
    0x22f8864: cmp    rax,QWORD PTR [rbx+0x10]
    0x22f8868: jae    22f8878
    0x22f886a: mov    rcx,QWORD PTR [rsp]
    0x22f886e: mov    QWORD PTR [rax],rcx
    0x22f8871: add    QWORD PTR [rbx+0x8],0x8
    0x22f8876: jmp    22f8883
    0x22f8878: mov    rsi,rsp
    0x22f887b: mov    rdi,rbx
    0x22f887e: call   1f4c0f0 <void std::__1::vector<GameCore::Definition::RandomEvent*, std::__1::allocator<GameCore::Definition::RandomEvent*> >::__emplace_back_slow_path<GameCore::Definition::RandomEvent*&>(GameCore::Definition::RandomEvent*&)@plt>
    0x22f8883: mov    rdi,QWORD PTR [rbx+0x18]
    0x22f8887: mov    rsi,QWORD PTR [rbx+0x20]
    0x22f888b: lea    rbx,[rbx+0x18]
    0x22f888f: mov    r14,rsp
    0x22f8892: mov    rdx,r14
    0x22f8895: call   1f10bc0 <std::__1::__wrap_iter<GameCore::Definition::RandomEvent**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::RandomEvent**>, GameCore::Definition::RandomEvent*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::push_back(GameCore::Definition::RandomEvent*)::{lambda(GameCore::Definition::RandomEvent const*, GameCore::Definition::RandomEvent const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::RandomEvent**>, std::__1::__wrap_iter<GameCore::Definition::RandomEvent**>, GameCore::Definition::RandomEvent* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::push_back(GameCore::Definition::RandomEvent*)::{lambda(GameCore::Definition::RandomEvent const*, GameCore::Definition::RandomEvent const*)#1})@plt>
    0x22f889a: mov    rdi,rbx
    0x22f889d: mov    rsi,rax
    0x22f88a0: mov    rdx,r14
    0x22f88a3: call   1e81990 <std::__1::__wrap_iter<GameCore::Definition::RandomEvent**> std::__1::vector<GameCore::Definition::RandomEvent*, std::__1::allocator<GameCore::Definition::RandomEvent*> >::emplace<GameCore::Definition::RandomEvent*&>(std::__1::__wrap_iter<GameCore::Definition::RandomEvent* const*>, GameCore::Definition::RandomEvent*&)@plt>
    0x22f88a8: add    rsp,0x8
    0x22f88ac: pop    rbx
    0x22f88ad: pop    r14
    0x22f88af: ret
    */
    throw "TODO: reconstruct 0x22f8850";
}
// XP2 pending 0x229c7d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::begin() {
    /* XP2 assembly
    0x229c7d0: mov    rax,QWORD PTR [rdi]
    0x229c7d3: ret
    */
    throw "TODO: reconstruct 0x229c7d0";
}
// XP2 pending 0x2602630
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::begin() const {
    /* XP2 assembly
    0x2602630: mov    rax,QWORD PTR [rdi]
    0x2602633: ret
    */
    throw "TODO: reconstruct 0x2602630";
}
// XP2 pending 0x229c7e0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::end() {
    /* XP2 assembly
    0x229c7e0: mov    rax,QWORD PTR [rdi+0x8]
    0x229c7e4: ret
    */
    throw "TODO: reconstruct 0x229c7e0";
}
// XP2 pending 0x2602640
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::end() const {
    /* XP2 assembly
    0x2602640: mov    rax,QWORD PTR [rdi+0x8]
    0x2602644: ret
    */
    throw "TODO: reconstruct 0x2602640";
}
// XP2 pending 0x229d9d0
const GameCore::Definition::RandomEvent * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229d9d0: push   rbp
    0x229d9d1: push   r15
    0x229d9d3: push   r14
    0x229d9d5: push   rbx
    0x229d9d6: push   rax
    0x229d9d7: mov    r15d,esi
    0x229d9da: mov    rbx,QWORD PTR [rdi]
    0x229d9dd: mov    rbp,QWORD PTR [rdi+0x8]
    0x229d9e1: xor    r14d,r14d
    0x229d9e4: cmp    rbx,rbp
    0x229d9e7: je     229da0b
    0x229d9e9: nop    DWORD PTR [rax+0x0]
    0x229d9f0: mov    rdi,QWORD PTR [rbx]
    0x229d9f3: call   1f0e580 <GameCore::Definition::RandomEvent::GetDatabaseRowId() const@plt>
    0x229d9f8: cmp    eax,r15d
    0x229d9fb: je     229da08
    0x229d9fd: add    rbx,0x8
    0x229da01: cmp    rbp,rbx
    0x229da04: jne    229d9f0
    0x229da06: jmp    229da0b
    0x229da08: mov    r14,QWORD PTR [rbx]
    0x229da0b: mov    rax,r14
    0x229da0e: add    rsp,0x8
    0x229da12: pop    rbx
    0x229da13: pop    r14
    0x229da15: pop    r15
    0x229da17: pop    rbp
    0x229da18: ret
    */
    throw "TODO: reconstruct 0x229d9d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>
// XP2 pending 0x22472d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22472d0: xorps  xmm0,xmm0
    0x22472d3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22472d7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22472db: movups XMMWORD PTR [rdi],xmm0
    0x22472de: ret
    */
    throw "TODO: reconstruct 0x22472d0";
}
// XP2 pending 0x2248270
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248270: push   rbx
    0x2248271: mov    rbx,rdi
    0x2248274: call   1ec51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::clear()@plt>
    0x2248279: lea    rdi,[rbx+0x18]
    0x224827d: call   1f1ee80 <std::__1::__vector_base<GameCore::Definition::RealismSetting*, std::__1::allocator<GameCore::Definition::RealismSetting*> >::~__vector_base()@plt>
    0x2248282: mov    rdi,rbx
    0x2248285: pop    rbx
    0x2248286: jmp    1f1ee80 <std::__1::__vector_base<GameCore::Definition::RealismSetting*, std::__1::allocator<GameCore::Definition::RealismSetting*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248270";
}
// XP2 pending 0x22a4340
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::clear() {
    /* XP2 assembly
    0x22a4340: push   r15
    0x22a4342: push   r14
    0x22a4344: push   rbx
    0x22a4345: mov    r14,rdi
    0x22a4348: mov    rbx,QWORD PTR [r14]
    0x22a434b: mov    r15,QWORD PTR [r14+0x8]
    0x22a434f: cmp    rbx,r15
    0x22a4352: je     22a4377
    0x22a4354: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4360: mov    rdi,QWORD PTR [rbx]
    0x22a4363: test   rdi,rdi
    0x22a4366: je     22a436e
    0x22a4368: mov    rax,QWORD PTR [rdi]
    0x22a436b: call   QWORD PTR [rax+0x8]
    0x22a436e: add    rbx,0x8
    0x22a4372: cmp    r15,rbx
    0x22a4375: jne    22a4360
    0x22a4377: mov    rax,QWORD PTR [r14]
    0x22a437a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a437e: mov    QWORD PTR [r14+0x8],rax
    0x22a4382: mov    QWORD PTR [r14+0x20],rcx
    0x22a4386: pop    rbx
    0x22a4387: pop    r14
    0x22a4389: pop    r15
    0x22a438b: ret
    */
    throw "TODO: reconstruct 0x22a4340";
}
// XP2 pending 0x22fb130
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22fb130: push   r14
    0x22fb132: push   rbx
    0x22fb133: push   rax
    0x22fb134: mov    rbx,rdi
    0x22fb137: mov    r14d,esi
    0x22fb13a: mov    rsi,r14
    0x22fb13d: call   1e73a40 <std::__1::vector<GameCore::Definition::RealismSetting*, std::__1::allocator<GameCore::Definition::RealismSetting*> >::reserve(unsigned long)@plt>
    0x22fb142: add    rbx,0x18
    0x22fb146: mov    rdi,rbx
    0x22fb149: mov    rsi,r14
    0x22fb14c: add    rsp,0x8
    0x22fb150: pop    rbx
    0x22fb151: pop    r14
    0x22fb153: jmp    1e73a40 <std::__1::vector<GameCore::Definition::RealismSetting*, std::__1::allocator<GameCore::Definition::RealismSetting*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22fb130";
}
// XP2 pending 0x22fb180
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::push_back(GameCore::Definition::RealismSetting * value) {
    /* XP2 assembly
    0x22fb180: push   r14
    0x22fb182: push   rbx
    0x22fb183: push   rax
    0x22fb184: mov    rbx,rdi
    0x22fb187: mov    QWORD PTR [rsp],rsi
    0x22fb18b: test   rsi,rsi
    0x22fb18e: je     22fb1d8
    0x22fb190: mov    rax,QWORD PTR [rbx+0x8]
    0x22fb194: cmp    rax,QWORD PTR [rbx+0x10]
    0x22fb198: jae    22fb1a8
    0x22fb19a: mov    rcx,QWORD PTR [rsp]
    0x22fb19e: mov    QWORD PTR [rax],rcx
    0x22fb1a1: add    QWORD PTR [rbx+0x8],0x8
    0x22fb1a6: jmp    22fb1b3
    0x22fb1a8: mov    rsi,rsp
    0x22fb1ab: mov    rdi,rbx
    0x22fb1ae: call   1e88850 <void std::__1::vector<GameCore::Definition::RealismSetting*, std::__1::allocator<GameCore::Definition::RealismSetting*> >::__emplace_back_slow_path<GameCore::Definition::RealismSetting*&>(GameCore::Definition::RealismSetting*&)@plt>
    0x22fb1b3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22fb1b7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22fb1bb: lea    rbx,[rbx+0x18]
    0x22fb1bf: mov    r14,rsp
    0x22fb1c2: mov    rdx,r14
    0x22fb1c5: call   1fa84b0 <std::__1::__wrap_iter<GameCore::Definition::RealismSetting**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::RealismSetting**>, GameCore::Definition::RealismSetting*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::push_back(GameCore::Definition::RealismSetting*)::{lambda(GameCore::Definition::RealismSetting const*, GameCore::Definition::RealismSetting const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::RealismSetting**>, std::__1::__wrap_iter<GameCore::Definition::RealismSetting**>, GameCore::Definition::RealismSetting* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::push_back(GameCore::Definition::RealismSetting*)::{lambda(GameCore::Definition::RealismSetting const*, GameCore::Definition::RealismSetting const*)#1})@plt>
    0x22fb1ca: mov    rdi,rbx
    0x22fb1cd: mov    rsi,rax
    0x22fb1d0: mov    rdx,r14
    0x22fb1d3: call   1ee7de0 <std::__1::__wrap_iter<GameCore::Definition::RealismSetting**> std::__1::vector<GameCore::Definition::RealismSetting*, std::__1::allocator<GameCore::Definition::RealismSetting*> >::emplace<GameCore::Definition::RealismSetting*&>(std::__1::__wrap_iter<GameCore::Definition::RealismSetting* const*>, GameCore::Definition::RealismSetting*&)@plt>
    0x22fb1d8: add    rsp,0x8
    0x22fb1dc: pop    rbx
    0x22fb1dd: pop    r14
    0x22fb1df: ret
    */
    throw "TODO: reconstruct 0x22fb180";
}
// XP2 pending 0x231dc10
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::begin() {
    /* XP2 assembly
    0x231dc10: mov    rax,QWORD PTR [rdi]
    0x231dc13: ret
    */
    throw "TODO: reconstruct 0x231dc10";
}
// XP2 pending 0x25f2b60
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::begin() const {
    /* XP2 assembly
    0x25f2b60: mov    rax,QWORD PTR [rdi]
    0x25f2b63: ret
    */
    throw "TODO: reconstruct 0x25f2b60";
}
// XP2 pending 0x231dc20
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::end() {
    /* XP2 assembly
    0x231dc20: mov    rax,QWORD PTR [rdi+0x8]
    0x231dc24: ret
    */
    throw "TODO: reconstruct 0x231dc20";
}
// XP2 pending 0x25f2b70
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::end() const {
    /* XP2 assembly
    0x25f2b70: mov    rax,QWORD PTR [rdi+0x8]
    0x25f2b74: ret
    */
    throw "TODO: reconstruct 0x25f2b70";
}
// XP2 pending 0x22fb170
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::size() const {
    /* XP2 assembly
    0x22fb170: mov    rax,QWORD PTR [rdi+0x8]
    0x22fb174: sub    rax,QWORD PTR [rdi]
    0x22fb177: shr    rax,0x3
    0x22fb17b: ret
    */
    throw "TODO: reconstruct 0x22fb170";
}
// XP2 pending 0x295def0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::GetCount() const {
    /* XP2 assembly
    0x295def0: jmp    1fb2400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting>::size() const@plt>
    */
    throw "TODO: reconstruct 0x295def0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>
// XP2 pending 0x22473b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22473b0: xorps  xmm0,xmm0
    0x22473b3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22473b7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22473bb: movups XMMWORD PTR [rdi],xmm0
    0x22473be: ret
    */
    throw "TODO: reconstruct 0x22473b0";
}
// XP2 pending 0x22480b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22480b0: push   rbx
    0x22480b1: mov    rbx,rdi
    0x22480b4: call   1ed0060 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::clear()@plt>
    0x22480b9: lea    rdi,[rbx+0x18]
    0x22480bd: call   1e97b80 <std::__1::__vector_base<GameCore::Definition::ResourceCorporation*, std::__1::allocator<GameCore::Definition::ResourceCorporation*> >::~__vector_base()@plt>
    0x22480c2: mov    rdi,rbx
    0x22480c5: pop    rbx
    0x22480c6: jmp    1e97b80 <std::__1::__vector_base<GameCore::Definition::ResourceCorporation*, std::__1::allocator<GameCore::Definition::ResourceCorporation*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22480b0";
}
// XP2 pending 0x22a4960
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::clear() {
    /* XP2 assembly
    0x22a4960: push   r15
    0x22a4962: push   r14
    0x22a4964: push   rbx
    0x22a4965: mov    r14,rdi
    0x22a4968: mov    rbx,QWORD PTR [r14]
    0x22a496b: mov    r15,QWORD PTR [r14+0x8]
    0x22a496f: cmp    rbx,r15
    0x22a4972: je     22a4997
    0x22a4974: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4980: mov    rdi,QWORD PTR [rbx]
    0x22a4983: test   rdi,rdi
    0x22a4986: je     22a498e
    0x22a4988: mov    rax,QWORD PTR [rdi]
    0x22a498b: call   QWORD PTR [rax+0x8]
    0x22a498e: add    rbx,0x8
    0x22a4992: cmp    r15,rbx
    0x22a4995: jne    22a4980
    0x22a4997: mov    rax,QWORD PTR [r14]
    0x22a499a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a499e: mov    QWORD PTR [r14+0x8],rax
    0x22a49a2: mov    QWORD PTR [r14+0x20],rcx
    0x22a49a6: pop    rbx
    0x22a49a7: pop    r14
    0x22a49a9: pop    r15
    0x22a49ab: ret
    */
    throw "TODO: reconstruct 0x22a4960";
}
// XP2 pending 0x22ff9e0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22ff9e0: push   r14
    0x22ff9e2: push   rbx
    0x22ff9e3: push   rax
    0x22ff9e4: mov    rbx,rdi
    0x22ff9e7: mov    r14d,esi
    0x22ff9ea: mov    rsi,r14
    0x22ff9ed: call   1f63a60 <std::__1::vector<GameCore::Definition::ResourceCorporation*, std::__1::allocator<GameCore::Definition::ResourceCorporation*> >::reserve(unsigned long)@plt>
    0x22ff9f2: add    rbx,0x18
    0x22ff9f6: mov    rdi,rbx
    0x22ff9f9: mov    rsi,r14
    0x22ff9fc: add    rsp,0x8
    0x22ffa00: pop    rbx
    0x22ffa01: pop    r14
    0x22ffa03: jmp    1f63a60 <std::__1::vector<GameCore::Definition::ResourceCorporation*, std::__1::allocator<GameCore::Definition::ResourceCorporation*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22ff9e0";
}
// XP2 pending 0x22ffa30
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::push_back(GameCore::Definition::ResourceCorporation * value) {
    /* XP2 assembly
    0x22ffa30: push   r14
    0x22ffa32: push   rbx
    0x22ffa33: push   rax
    0x22ffa34: mov    rbx,rdi
    0x22ffa37: mov    QWORD PTR [rsp],rsi
    0x22ffa3b: test   rsi,rsi
    0x22ffa3e: je     22ffa88
    0x22ffa40: mov    rax,QWORD PTR [rbx+0x8]
    0x22ffa44: cmp    rax,QWORD PTR [rbx+0x10]
    0x22ffa48: jae    22ffa58
    0x22ffa4a: mov    rcx,QWORD PTR [rsp]
    0x22ffa4e: mov    QWORD PTR [rax],rcx
    0x22ffa51: add    QWORD PTR [rbx+0x8],0x8
    0x22ffa56: jmp    22ffa63
    0x22ffa58: mov    rsi,rsp
    0x22ffa5b: mov    rdi,rbx
    0x22ffa5e: call   1e7ea20 <void std::__1::vector<GameCore::Definition::ResourceCorporation*, std::__1::allocator<GameCore::Definition::ResourceCorporation*> >::__emplace_back_slow_path<GameCore::Definition::ResourceCorporation*&>(GameCore::Definition::ResourceCorporation*&)@plt>
    0x22ffa63: mov    rdi,QWORD PTR [rbx+0x18]
    0x22ffa67: mov    rsi,QWORD PTR [rbx+0x20]
    0x22ffa6b: lea    rbx,[rbx+0x18]
    0x22ffa6f: mov    r14,rsp
    0x22ffa72: mov    rdx,r14
    0x22ffa75: call   1f6c2b0 <std::__1::__wrap_iter<GameCore::Definition::ResourceCorporation**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::ResourceCorporation**>, GameCore::Definition::ResourceCorporation*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::push_back(GameCore::Definition::ResourceCorporation*)::{lambda(GameCore::Definition::ResourceCorporation const*, GameCore::Definition::ResourceCorporation const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::ResourceCorporation**>, std::__1::__wrap_iter<GameCore::Definition::ResourceCorporation**>, GameCore::Definition::ResourceCorporation* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::push_back(GameCore::Definition::ResourceCorporation*)::{lambda(GameCore::Definition::ResourceCorporation const*, GameCore::Definition::ResourceCorporation const*)#1})@plt>
    0x22ffa7a: mov    rdi,rbx
    0x22ffa7d: mov    rsi,rax
    0x22ffa80: mov    rdx,r14
    0x22ffa83: call   1e3cb70 <std::__1::__wrap_iter<GameCore::Definition::ResourceCorporation**> std::__1::vector<GameCore::Definition::ResourceCorporation*, std::__1::allocator<GameCore::Definition::ResourceCorporation*> >::emplace<GameCore::Definition::ResourceCorporation*&>(std::__1::__wrap_iter<GameCore::Definition::ResourceCorporation* const*>, GameCore::Definition::ResourceCorporation*&)@plt>
    0x22ffa88: add    rsp,0x8
    0x22ffa8c: pop    rbx
    0x22ffa8d: pop    r14
    0x22ffa8f: ret
    */
    throw "TODO: reconstruct 0x22ffa30";
}
// XP2 pending 0x231dfc0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::begin() {
    /* XP2 assembly
    0x231dfc0: mov    rax,QWORD PTR [rdi]
    0x231dfc3: ret
    */
    throw "TODO: reconstruct 0x231dfc0";
}
// XP2 pending 0x231dfd0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::end() {
    /* XP2 assembly
    0x231dfd0: mov    rax,QWORD PTR [rdi+0x8]
    0x231dfd4: ret
    */
    throw "TODO: reconstruct 0x231dfd0";
}
// XP2 pending 0x2d987d0
const GameCore::Definition::ResourceCorporation * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::Find(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x2d987d0: push   r15
    0x2d987d2: push   r14
    0x2d987d4: push   rbx
    0x2d987d5: sub    rsp,0x10
    0x2d987d9: mov    r14,rdi
    0x2d987dc: mov    DWORD PTR [rsp+0xc],esi
    0x2d987e0: mov    ebx,esi
    0x2d987e2: mov    rax,QWORD PTR [r14+0x8]
    0x2d987e6: sub    rax,QWORD PTR [r14]
    0x2d987e9: sar    rax,0x3
    0x2d987ed: cmp    rax,rbx
    0x2d987f0: jbe    2d987fb
    0x2d987f2: shl    rbx,0x3
    0x2d987f6: add    rbx,QWORD PTR [r14]
    0x2d987f9: jmp    2d9882c
    0x2d987fb: mov    rdi,QWORD PTR [r14+0x18]
    0x2d987ff: mov    rsi,QWORD PTR [r14+0x20]
    0x2d98803: lea    r15,[rsp+0xc]
    0x2d98808: mov    rdx,r15
    0x2d9880b: call   1fa68e0 <std::__1::__wrap_iter<GameCore::Definition::ResourceCorporation* const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::ResourceCorporation* const*>, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::Find(unsigned int) const::{lambda(GameCore::Definition::ResourceCorporation const*, unsigned int)#1}>(std::__1::__wrap_iter<GameCore::Definition::ResourceCorporation* const*>, std::__1::__wrap_iter<GameCore::Definition::ResourceCorporation* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::Find(unsigned int) const::{lambda(GameCore::Definition::ResourceCorporation const*, unsigned int)#1})@plt>
    0x2d98810: mov    rbx,rax
    0x2d98813: mov    rsi,QWORD PTR [r14+0x20]
    0x2d98817: lea    rcx,[rsp+0x8]
    0x2d9881c: mov    rdi,rbx
    0x2d9881f: mov    rdx,r15
    0x2d98822: call   1f31520 <std::__1::__wrap_iter<GameCore::Definition::ResourceCorporation* const*> std::__1::__upper_bound<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::ResourceCorporation const*)#1}&, std::__1::__wrap_iter<GameCore::Definition::ResourceCorporation* const*>, unsigned int>(std::__1::__wrap_iter<GameCore::Definition::ResourceCorporation* const*>, std::__1::__wrap_iter<GameCore::Definition::ResourceCorporation* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::ResourceCorporation const*)#1}&)@plt>
    0x2d98827: cmp    rbx,rax
    0x2d9882a: je     2d98831
    0x2d9882c: mov    rax,QWORD PTR [rbx]
    0x2d9882f: jmp    2d98833
    0x2d98831: xor    eax,eax
    0x2d98833: add    rsp,0x10
    0x2d98837: pop    rbx
    0x2d98838: pop    r14
    0x2d9883a: pop    r15
    0x2d9883c: ret
    */
    throw "TODO: reconstruct 0x2d987d0";
}
// XP2 pending 0x22ffa20
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceCorporation>::size() const {
    /* XP2 assembly
    0x22ffa20: mov    rax,QWORD PTR [rdi+0x8]
    0x22ffa24: sub    rax,QWORD PTR [rdi]
    0x22ffa27: shr    rax,0x3
    0x22ffa2b: ret
    */
    throw "TODO: reconstruct 0x22ffa20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>
// XP2 pending 0x22473c0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22473c0: xorps  xmm0,xmm0
    0x22473c3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22473c7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22473cb: movups XMMWORD PTR [rdi],xmm0
    0x22473ce: ret
    */
    throw "TODO: reconstruct 0x22473c0";
}
// XP2 pending 0x2248090
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248090: push   rbx
    0x2248091: mov    rbx,rdi
    0x2248094: call   1f4b870 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::clear()@plt>
    0x2248099: lea    rdi,[rbx+0x18]
    0x224809d: call   1e63d00 <std::__1::__vector_base<GameCore::Definition::ResourceIndustry*, std::__1::allocator<GameCore::Definition::ResourceIndustry*> >::~__vector_base()@plt>
    0x22480a2: mov    rdi,rbx
    0x22480a5: pop    rbx
    0x22480a6: jmp    1e63d00 <std::__1::__vector_base<GameCore::Definition::ResourceIndustry*, std::__1::allocator<GameCore::Definition::ResourceIndustry*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248090";
}
// XP2 pending 0x22a49d0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::clear() {
    /* XP2 assembly
    0x22a49d0: push   r15
    0x22a49d2: push   r14
    0x22a49d4: push   rbx
    0x22a49d5: mov    r14,rdi
    0x22a49d8: mov    rbx,QWORD PTR [r14]
    0x22a49db: mov    r15,QWORD PTR [r14+0x8]
    0x22a49df: cmp    rbx,r15
    0x22a49e2: je     22a4a07
    0x22a49e4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a49f0: mov    rdi,QWORD PTR [rbx]
    0x22a49f3: test   rdi,rdi
    0x22a49f6: je     22a49fe
    0x22a49f8: mov    rax,QWORD PTR [rdi]
    0x22a49fb: call   QWORD PTR [rax+0x8]
    0x22a49fe: add    rbx,0x8
    0x22a4a02: cmp    r15,rbx
    0x22a4a05: jne    22a49f0
    0x22a4a07: mov    rax,QWORD PTR [r14]
    0x22a4a0a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a4a0e: mov    QWORD PTR [r14+0x8],rax
    0x22a4a12: mov    QWORD PTR [r14+0x20],rcx
    0x22a4a16: pop    rbx
    0x22a4a17: pop    r14
    0x22a4a19: pop    r15
    0x22a4a1b: ret
    */
    throw "TODO: reconstruct 0x22a49d0";
}
// XP2 pending 0x2300210
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2300210: push   r14
    0x2300212: push   rbx
    0x2300213: push   rax
    0x2300214: mov    rbx,rdi
    0x2300217: mov    r14d,esi
    0x230021a: mov    rsi,r14
    0x230021d: call   1e90bc0 <std::__1::vector<GameCore::Definition::ResourceIndustry*, std::__1::allocator<GameCore::Definition::ResourceIndustry*> >::reserve(unsigned long)@plt>
    0x2300222: add    rbx,0x18
    0x2300226: mov    rdi,rbx
    0x2300229: mov    rsi,r14
    0x230022c: add    rsp,0x8
    0x2300230: pop    rbx
    0x2300231: pop    r14
    0x2300233: jmp    1e90bc0 <std::__1::vector<GameCore::Definition::ResourceIndustry*, std::__1::allocator<GameCore::Definition::ResourceIndustry*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2300210";
}
// XP2 pending 0x2300260
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::push_back(GameCore::Definition::ResourceIndustry * value) {
    /* XP2 assembly
    0x2300260: push   r14
    0x2300262: push   rbx
    0x2300263: push   rax
    0x2300264: mov    rbx,rdi
    0x2300267: mov    QWORD PTR [rsp],rsi
    0x230026b: test   rsi,rsi
    0x230026e: je     23002b8
    0x2300270: mov    rax,QWORD PTR [rbx+0x8]
    0x2300274: cmp    rax,QWORD PTR [rbx+0x10]
    0x2300278: jae    2300288
    0x230027a: mov    rcx,QWORD PTR [rsp]
    0x230027e: mov    QWORD PTR [rax],rcx
    0x2300281: add    QWORD PTR [rbx+0x8],0x8
    0x2300286: jmp    2300293
    0x2300288: mov    rsi,rsp
    0x230028b: mov    rdi,rbx
    0x230028e: call   1ede190 <void std::__1::vector<GameCore::Definition::ResourceIndustry*, std::__1::allocator<GameCore::Definition::ResourceIndustry*> >::__emplace_back_slow_path<GameCore::Definition::ResourceIndustry*&>(GameCore::Definition::ResourceIndustry*&)@plt>
    0x2300293: mov    rdi,QWORD PTR [rbx+0x18]
    0x2300297: mov    rsi,QWORD PTR [rbx+0x20]
    0x230029b: lea    rbx,[rbx+0x18]
    0x230029f: mov    r14,rsp
    0x23002a2: mov    rdx,r14
    0x23002a5: call   1f36c00 <std::__1::__wrap_iter<GameCore::Definition::ResourceIndustry**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::ResourceIndustry**>, GameCore::Definition::ResourceIndustry*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::push_back(GameCore::Definition::ResourceIndustry*)::{lambda(GameCore::Definition::ResourceIndustry const*, GameCore::Definition::ResourceIndustry const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::ResourceIndustry**>, std::__1::__wrap_iter<GameCore::Definition::ResourceIndustry**>, GameCore::Definition::ResourceIndustry* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::push_back(GameCore::Definition::ResourceIndustry*)::{lambda(GameCore::Definition::ResourceIndustry const*, GameCore::Definition::ResourceIndustry const*)#1})@plt>
    0x23002aa: mov    rdi,rbx
    0x23002ad: mov    rsi,rax
    0x23002b0: mov    rdx,r14
    0x23002b3: call   1e4db40 <std::__1::__wrap_iter<GameCore::Definition::ResourceIndustry**> std::__1::vector<GameCore::Definition::ResourceIndustry*, std::__1::allocator<GameCore::Definition::ResourceIndustry*> >::emplace<GameCore::Definition::ResourceIndustry*&>(std::__1::__wrap_iter<GameCore::Definition::ResourceIndustry* const*>, GameCore::Definition::ResourceIndustry*&)@plt>
    0x23002b8: add    rsp,0x8
    0x23002bc: pop    rbx
    0x23002bd: pop    r14
    0x23002bf: ret
    */
    throw "TODO: reconstruct 0x2300260";
}
// XP2 pending 0x231e020
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::begin() {
    /* XP2 assembly
    0x231e020: mov    rax,QWORD PTR [rdi]
    0x231e023: ret
    */
    throw "TODO: reconstruct 0x231e020";
}
// XP2 pending 0x231e030
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::end() {
    /* XP2 assembly
    0x231e030: mov    rax,QWORD PTR [rdi+0x8]
    0x231e034: ret
    */
    throw "TODO: reconstruct 0x231e030";
}
// XP2 pending 0x2300250
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ResourceIndustry>::size() const {
    /* XP2 assembly
    0x2300250: mov    rax,QWORD PTR [rdi+0x8]
    0x2300254: sub    rax,QWORD PTR [rdi]
    0x2300257: shr    rax,0x3
    0x230025b: ret
    */
    throw "TODO: reconstruct 0x2300250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>
// XP2 pending 0x2247320
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247320: xorps  xmm0,xmm0
    0x2247323: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247327: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224732b: movups XMMWORD PTR [rdi],xmm0
    0x224732e: ret
    */
    throw "TODO: reconstruct 0x2247320";
}
// XP2 pending 0x22481d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22481d0: push   rbx
    0x22481d1: mov    rbx,rdi
    0x22481d4: call   1e45f40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::clear()@plt>
    0x22481d9: lea    rdi,[rbx+0x18]
    0x22481dd: call   1ef4d70 <std::__1::__vector_base<GameCore::Definition::Resource_Condition*, std::__1::allocator<GameCore::Definition::Resource_Condition*> >::~__vector_base()@plt>
    0x22481e2: mov    rdi,rbx
    0x22481e5: pop    rbx
    0x22481e6: jmp    1ef4d70 <std::__1::__vector_base<GameCore::Definition::Resource_Condition*, std::__1::allocator<GameCore::Definition::Resource_Condition*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22481d0";
}
// XP2 pending 0x22a4570
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::clear() {
    /* XP2 assembly
    0x22a4570: push   r15
    0x22a4572: push   r14
    0x22a4574: push   rbx
    0x22a4575: mov    r14,rdi
    0x22a4578: mov    rbx,QWORD PTR [r14]
    0x22a457b: mov    r15,QWORD PTR [r14+0x8]
    0x22a457f: cmp    rbx,r15
    0x22a4582: je     22a45a7
    0x22a4584: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4590: mov    rdi,QWORD PTR [rbx]
    0x22a4593: test   rdi,rdi
    0x22a4596: je     22a459e
    0x22a4598: mov    rax,QWORD PTR [rdi]
    0x22a459b: call   QWORD PTR [rax+0x8]
    0x22a459e: add    rbx,0x8
    0x22a45a2: cmp    r15,rbx
    0x22a45a5: jne    22a4590
    0x22a45a7: mov    rax,QWORD PTR [r14]
    0x22a45aa: mov    rcx,QWORD PTR [r14+0x18]
    0x22a45ae: mov    QWORD PTR [r14+0x8],rax
    0x22a45b2: mov    QWORD PTR [r14+0x20],rcx
    0x22a45b6: pop    rbx
    0x22a45b7: pop    r14
    0x22a45b9: pop    r15
    0x22a45bb: ret
    */
    throw "TODO: reconstruct 0x22a4570";
}
// XP2 pending 0x22fd490
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22fd490: push   r14
    0x22fd492: push   rbx
    0x22fd493: push   rax
    0x22fd494: mov    rbx,rdi
    0x22fd497: mov    r14d,esi
    0x22fd49a: mov    rsi,r14
    0x22fd49d: call   1e5d3b0 <std::__1::vector<GameCore::Definition::Resource_Condition*, std::__1::allocator<GameCore::Definition::Resource_Condition*> >::reserve(unsigned long)@plt>
    0x22fd4a2: add    rbx,0x18
    0x22fd4a6: mov    rdi,rbx
    0x22fd4a9: mov    rsi,r14
    0x22fd4ac: add    rsp,0x8
    0x22fd4b0: pop    rbx
    0x22fd4b1: pop    r14
    0x22fd4b3: jmp    1e5d3b0 <std::__1::vector<GameCore::Definition::Resource_Condition*, std::__1::allocator<GameCore::Definition::Resource_Condition*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22fd490";
}
// XP2 pending 0x22fd4e0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::push_back(GameCore::Definition::Resource_Condition * value) {
    /* XP2 assembly
    0x22fd4e0: push   r14
    0x22fd4e2: push   rbx
    0x22fd4e3: push   rax
    0x22fd4e4: mov    rbx,rdi
    0x22fd4e7: mov    QWORD PTR [rsp],rsi
    0x22fd4eb: test   rsi,rsi
    0x22fd4ee: je     22fd538
    0x22fd4f0: mov    rax,QWORD PTR [rbx+0x8]
    0x22fd4f4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22fd4f8: jae    22fd508
    0x22fd4fa: mov    rcx,QWORD PTR [rsp]
    0x22fd4fe: mov    QWORD PTR [rax],rcx
    0x22fd501: add    QWORD PTR [rbx+0x8],0x8
    0x22fd506: jmp    22fd513
    0x22fd508: mov    rsi,rsp
    0x22fd50b: mov    rdi,rbx
    0x22fd50e: call   1ed9f30 <void std::__1::vector<GameCore::Definition::Resource_Condition*, std::__1::allocator<GameCore::Definition::Resource_Condition*> >::__emplace_back_slow_path<GameCore::Definition::Resource_Condition*&>(GameCore::Definition::Resource_Condition*&)@plt>
    0x22fd513: mov    rdi,QWORD PTR [rbx+0x18]
    0x22fd517: mov    rsi,QWORD PTR [rbx+0x20]
    0x22fd51b: lea    rbx,[rbx+0x18]
    0x22fd51f: mov    r14,rsp
    0x22fd522: mov    rdx,r14
    0x22fd525: call   1f8ef70 <std::__1::__wrap_iter<GameCore::Definition::Resource_Condition**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Resource_Condition**>, GameCore::Definition::Resource_Condition*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::push_back(GameCore::Definition::Resource_Condition*)::{lambda(GameCore::Definition::Resource_Condition const*, GameCore::Definition::Resource_Condition const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Resource_Condition**>, std::__1::__wrap_iter<GameCore::Definition::Resource_Condition**>, GameCore::Definition::Resource_Condition* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::push_back(GameCore::Definition::Resource_Condition*)::{lambda(GameCore::Definition::Resource_Condition const*, GameCore::Definition::Resource_Condition const*)#1})@plt>
    0x22fd52a: mov    rdi,rbx
    0x22fd52d: mov    rsi,rax
    0x22fd530: mov    rdx,r14
    0x22fd533: call   1e7c830 <std::__1::__wrap_iter<GameCore::Definition::Resource_Condition**> std::__1::vector<GameCore::Definition::Resource_Condition*, std::__1::allocator<GameCore::Definition::Resource_Condition*> >::emplace<GameCore::Definition::Resource_Condition*&>(std::__1::__wrap_iter<GameCore::Definition::Resource_Condition* const*>, GameCore::Definition::Resource_Condition*&)@plt>
    0x22fd538: add    rsp,0x8
    0x22fd53c: pop    rbx
    0x22fd53d: pop    r14
    0x22fd53f: ret
    */
    throw "TODO: reconstruct 0x22fd4e0";
}
// XP2 pending 0x231ddb0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::begin() {
    /* XP2 assembly
    0x231ddb0: mov    rax,QWORD PTR [rdi]
    0x231ddb3: ret
    */
    throw "TODO: reconstruct 0x231ddb0";
}
// XP2 pending 0x2b74820
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::begin() const {
    /* XP2 assembly
    0x2b74820: mov    rax,QWORD PTR [rdi]
    0x2b74823: ret
    */
    throw "TODO: reconstruct 0x2b74820";
}
// XP2 pending 0x231ddc0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::end() {
    /* XP2 assembly
    0x231ddc0: mov    rax,QWORD PTR [rdi+0x8]
    0x231ddc4: ret
    */
    throw "TODO: reconstruct 0x231ddc0";
}
// XP2 pending 0x2b74830
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::end() const {
    /* XP2 assembly
    0x2b74830: mov    rax,QWORD PTR [rdi+0x8]
    0x2b74834: ret
    */
    throw "TODO: reconstruct 0x2b74830";
}
// XP2 pending 0x22fd4d0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>::size() const {
    /* XP2 assembly
    0x22fd4d0: mov    rax,QWORD PTR [rdi+0x8]
    0x22fd4d4: sub    rax,QWORD PTR [rdi]
    0x22fd4d7: shr    rax,0x3
    0x22fd4db: ret
    */
    throw "TODO: reconstruct 0x22fd4d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>
// XP2 pending 0x2247330
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247330: xorps  xmm0,xmm0
    0x2247333: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247337: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224733b: movups XMMWORD PTR [rdi],xmm0
    0x224733e: ret
    */
    throw "TODO: reconstruct 0x2247330";
}
// XP2 pending 0x22481b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22481b0: push   rbx
    0x22481b1: mov    rbx,rdi
    0x22481b4: call   1e35400 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::clear()@plt>
    0x22481b9: lea    rdi,[rbx+0x18]
    0x22481bd: call   1ec9ba0 <std::__1::__vector_base<GameCore::Definition::Resource_Consumption*, std::__1::allocator<GameCore::Definition::Resource_Consumption*> >::~__vector_base()@plt>
    0x22481c2: mov    rdi,rbx
    0x22481c5: pop    rbx
    0x22481c6: jmp    1ec9ba0 <std::__1::__vector_base<GameCore::Definition::Resource_Consumption*, std::__1::allocator<GameCore::Definition::Resource_Consumption*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22481b0";
}
// XP2 pending 0x22a45e0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::clear() {
    /* XP2 assembly
    0x22a45e0: push   r15
    0x22a45e2: push   r14
    0x22a45e4: push   rbx
    0x22a45e5: mov    r14,rdi
    0x22a45e8: mov    rbx,QWORD PTR [r14]
    0x22a45eb: mov    r15,QWORD PTR [r14+0x8]
    0x22a45ef: cmp    rbx,r15
    0x22a45f2: je     22a4617
    0x22a45f4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4600: mov    rdi,QWORD PTR [rbx]
    0x22a4603: test   rdi,rdi
    0x22a4606: je     22a460e
    0x22a4608: mov    rax,QWORD PTR [rdi]
    0x22a460b: call   QWORD PTR [rax+0x8]
    0x22a460e: add    rbx,0x8
    0x22a4612: cmp    r15,rbx
    0x22a4615: jne    22a4600
    0x22a4617: mov    rax,QWORD PTR [r14]
    0x22a461a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a461e: mov    QWORD PTR [r14+0x8],rax
    0x22a4622: mov    QWORD PTR [r14+0x20],rcx
    0x22a4626: pop    rbx
    0x22a4627: pop    r14
    0x22a4629: pop    r15
    0x22a462b: ret
    */
    throw "TODO: reconstruct 0x22a45e0";
}
// XP2 pending 0x22fdcc0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::reserve(uint32_t count) {
    /* XP2 assembly
    0x22fdcc0: push   r14
    0x22fdcc2: push   rbx
    0x22fdcc3: push   rax
    0x22fdcc4: mov    rbx,rdi
    0x22fdcc7: mov    r14d,esi
    0x22fdcca: mov    rsi,r14
    0x22fdccd: call   1e3fa90 <std::__1::vector<GameCore::Definition::Resource_Consumption*, std::__1::allocator<GameCore::Definition::Resource_Consumption*> >::reserve(unsigned long)@plt>
    0x22fdcd2: add    rbx,0x18
    0x22fdcd6: mov    rdi,rbx
    0x22fdcd9: mov    rsi,r14
    0x22fdcdc: add    rsp,0x8
    0x22fdce0: pop    rbx
    0x22fdce1: pop    r14
    0x22fdce3: jmp    1e3fa90 <std::__1::vector<GameCore::Definition::Resource_Consumption*, std::__1::allocator<GameCore::Definition::Resource_Consumption*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22fdcc0";
}
// XP2 pending 0x22fdd10
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::push_back(GameCore::Definition::Resource_Consumption * value) {
    /* XP2 assembly
    0x22fdd10: push   r14
    0x22fdd12: push   rbx
    0x22fdd13: push   rax
    0x22fdd14: mov    rbx,rdi
    0x22fdd17: mov    QWORD PTR [rsp],rsi
    0x22fdd1b: test   rsi,rsi
    0x22fdd1e: je     22fdd68
    0x22fdd20: mov    rax,QWORD PTR [rbx+0x8]
    0x22fdd24: cmp    rax,QWORD PTR [rbx+0x10]
    0x22fdd28: jae    22fdd38
    0x22fdd2a: mov    rcx,QWORD PTR [rsp]
    0x22fdd2e: mov    QWORD PTR [rax],rcx
    0x22fdd31: add    QWORD PTR [rbx+0x8],0x8
    0x22fdd36: jmp    22fdd43
    0x22fdd38: mov    rsi,rsp
    0x22fdd3b: mov    rdi,rbx
    0x22fdd3e: call   1ea3690 <void std::__1::vector<GameCore::Definition::Resource_Consumption*, std::__1::allocator<GameCore::Definition::Resource_Consumption*> >::__emplace_back_slow_path<GameCore::Definition::Resource_Consumption*&>(GameCore::Definition::Resource_Consumption*&)@plt>
    0x22fdd43: mov    rdi,QWORD PTR [rbx+0x18]
    0x22fdd47: mov    rsi,QWORD PTR [rbx+0x20]
    0x22fdd4b: lea    rbx,[rbx+0x18]
    0x22fdd4f: mov    r14,rsp
    0x22fdd52: mov    rdx,r14
    0x22fdd55: call   1f007d0 <std::__1::__wrap_iter<GameCore::Definition::Resource_Consumption**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Resource_Consumption**>, GameCore::Definition::Resource_Consumption*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::push_back(GameCore::Definition::Resource_Consumption*)::{lambda(GameCore::Definition::Resource_Consumption const*, GameCore::Definition::Resource_Consumption const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Resource_Consumption**>, std::__1::__wrap_iter<GameCore::Definition::Resource_Consumption**>, GameCore::Definition::Resource_Consumption* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::push_back(GameCore::Definition::Resource_Consumption*)::{lambda(GameCore::Definition::Resource_Consumption const*, GameCore::Definition::Resource_Consumption const*)#1})@plt>
    0x22fdd5a: mov    rdi,rbx
    0x22fdd5d: mov    rsi,rax
    0x22fdd60: mov    rdx,r14
    0x22fdd63: call   1f96a50 <std::__1::__wrap_iter<GameCore::Definition::Resource_Consumption**> std::__1::vector<GameCore::Definition::Resource_Consumption*, std::__1::allocator<GameCore::Definition::Resource_Consumption*> >::emplace<GameCore::Definition::Resource_Consumption*&>(std::__1::__wrap_iter<GameCore::Definition::Resource_Consumption* const*>, GameCore::Definition::Resource_Consumption*&)@plt>
    0x22fdd68: add    rsp,0x8
    0x22fdd6c: pop    rbx
    0x22fdd6d: pop    r14
    0x22fdd6f: ret
    */
    throw "TODO: reconstruct 0x22fdd10";
}
// XP2 pending 0x231de10
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::begin() {
    /* XP2 assembly
    0x231de10: mov    rax,QWORD PTR [rdi]
    0x231de13: ret
    */
    throw "TODO: reconstruct 0x231de10";
}
// XP2 pending 0x20ded20
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::begin() const {
    /* XP2 assembly
    0x20ded20: mov    rax,QWORD PTR [rdi]
    0x20ded23: ret
    */
    throw "TODO: reconstruct 0x20ded20";
}
// XP2 pending 0x231de20
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::end() {
    /* XP2 assembly
    0x231de20: mov    rax,QWORD PTR [rdi+0x8]
    0x231de24: ret
    */
    throw "TODO: reconstruct 0x231de20";
}
// XP2 pending 0x20ded30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::end() const {
    /* XP2 assembly
    0x20ded30: mov    rax,QWORD PTR [rdi+0x8]
    0x20ded34: ret
    */
    throw "TODO: reconstruct 0x20ded30";
}
// XP2 pending 0x22fdd00
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Consumption>::size() const {
    /* XP2 assembly
    0x22fdd00: mov    rax,QWORD PTR [rdi+0x8]
    0x22fdd04: sub    rax,QWORD PTR [rdi]
    0x22fdd07: shr    rax,0x3
    0x22fdd0b: ret
    */
    throw "TODO: reconstruct 0x22fdd00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>
// XP2 pending 0x22473d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22473d0: xorps  xmm0,xmm0
    0x22473d3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22473d7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22473db: movups XMMWORD PTR [rdi],xmm0
    0x22473de: ret
    */
    throw "TODO: reconstruct 0x22473d0";
}
// XP2 pending 0x2248070
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248070: push   rbx
    0x2248071: mov    rbx,rdi
    0x2248074: call   1e52140 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::clear()@plt>
    0x2248079: lea    rdi,[rbx+0x18]
    0x224807d: call   1f774c0 <std::__1::__vector_base<GameCore::Definition::Route*, std::__1::allocator<GameCore::Definition::Route*> >::~__vector_base()@plt>
    0x2248082: mov    rdi,rbx
    0x2248085: pop    rbx
    0x2248086: jmp    1f774c0 <std::__1::__vector_base<GameCore::Definition::Route*, std::__1::allocator<GameCore::Definition::Route*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248070";
}
// XP2 pending 0x22a4a40
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::clear() {
    /* XP2 assembly
    0x22a4a40: push   r15
    0x22a4a42: push   r14
    0x22a4a44: push   rbx
    0x22a4a45: mov    r14,rdi
    0x22a4a48: mov    rbx,QWORD PTR [r14]
    0x22a4a4b: mov    r15,QWORD PTR [r14+0x8]
    0x22a4a4f: cmp    rbx,r15
    0x22a4a52: je     22a4a77
    0x22a4a54: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4a60: mov    rdi,QWORD PTR [rbx]
    0x22a4a63: test   rdi,rdi
    0x22a4a66: je     22a4a6e
    0x22a4a68: mov    rax,QWORD PTR [rdi]
    0x22a4a6b: call   QWORD PTR [rax+0x8]
    0x22a4a6e: add    rbx,0x8
    0x22a4a72: cmp    r15,rbx
    0x22a4a75: jne    22a4a60
    0x22a4a77: mov    rax,QWORD PTR [r14]
    0x22a4a7a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a4a7e: mov    QWORD PTR [r14+0x8],rax
    0x22a4a82: mov    QWORD PTR [r14+0x20],rcx
    0x22a4a86: pop    rbx
    0x22a4a87: pop    r14
    0x22a4a89: pop    r15
    0x22a4a8b: ret
    */
    throw "TODO: reconstruct 0x22a4a40";
}
// XP2 pending 0x2300a40
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2300a40: push   r14
    0x2300a42: push   rbx
    0x2300a43: push   rax
    0x2300a44: mov    rbx,rdi
    0x2300a47: mov    r14d,esi
    0x2300a4a: mov    rsi,r14
    0x2300a4d: call   1ec4c50 <std::__1::vector<GameCore::Definition::Route*, std::__1::allocator<GameCore::Definition::Route*> >::reserve(unsigned long)@plt>
    0x2300a52: add    rbx,0x18
    0x2300a56: mov    rdi,rbx
    0x2300a59: mov    rsi,r14
    0x2300a5c: add    rsp,0x8
    0x2300a60: pop    rbx
    0x2300a61: pop    r14
    0x2300a63: jmp    1ec4c50 <std::__1::vector<GameCore::Definition::Route*, std::__1::allocator<GameCore::Definition::Route*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2300a40";
}
// XP2 pending 0x2300a90
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::push_back(GameCore::Definition::Route * value) {
    /* XP2 assembly
    0x2300a90: push   r14
    0x2300a92: push   rbx
    0x2300a93: push   rax
    0x2300a94: mov    rbx,rdi
    0x2300a97: mov    QWORD PTR [rsp],rsi
    0x2300a9b: test   rsi,rsi
    0x2300a9e: je     2300ae8
    0x2300aa0: mov    rax,QWORD PTR [rbx+0x8]
    0x2300aa4: cmp    rax,QWORD PTR [rbx+0x10]
    0x2300aa8: jae    2300ab8
    0x2300aaa: mov    rcx,QWORD PTR [rsp]
    0x2300aae: mov    QWORD PTR [rax],rcx
    0x2300ab1: add    QWORD PTR [rbx+0x8],0x8
    0x2300ab6: jmp    2300ac3
    0x2300ab8: mov    rsi,rsp
    0x2300abb: mov    rdi,rbx
    0x2300abe: call   1f8aca0 <void std::__1::vector<GameCore::Definition::Route*, std::__1::allocator<GameCore::Definition::Route*> >::__emplace_back_slow_path<GameCore::Definition::Route*&>(GameCore::Definition::Route*&)@plt>
    0x2300ac3: mov    rdi,QWORD PTR [rbx+0x18]
    0x2300ac7: mov    rsi,QWORD PTR [rbx+0x20]
    0x2300acb: lea    rbx,[rbx+0x18]
    0x2300acf: mov    r14,rsp
    0x2300ad2: mov    rdx,r14
    0x2300ad5: call   1e77b80 <std::__1::__wrap_iter<GameCore::Definition::Route**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Route**>, GameCore::Definition::Route*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::push_back(GameCore::Definition::Route*)::{lambda(GameCore::Definition::Route const*, GameCore::Definition::Route const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Route**>, std::__1::__wrap_iter<GameCore::Definition::Route**>, GameCore::Definition::Route* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::push_back(GameCore::Definition::Route*)::{lambda(GameCore::Definition::Route const*, GameCore::Definition::Route const*)#1})@plt>
    0x2300ada: mov    rdi,rbx
    0x2300add: mov    rsi,rax
    0x2300ae0: mov    rdx,r14
    0x2300ae3: call   1ed0bd0 <std::__1::__wrap_iter<GameCore::Definition::Route**> std::__1::vector<GameCore::Definition::Route*, std::__1::allocator<GameCore::Definition::Route*> >::emplace<GameCore::Definition::Route*&>(std::__1::__wrap_iter<GameCore::Definition::Route* const*>, GameCore::Definition::Route*&)@plt>
    0x2300ae8: add    rsp,0x8
    0x2300aec: pop    rbx
    0x2300aed: pop    r14
    0x2300aef: ret
    */
    throw "TODO: reconstruct 0x2300a90";
}
// XP2 pending 0x231e080
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::begin() {
    /* XP2 assembly
    0x231e080: mov    rax,QWORD PTR [rdi]
    0x231e083: ret
    */
    throw "TODO: reconstruct 0x231e080";
}
// XP2 pending 0x261fae0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::begin() const {
    /* XP2 assembly
    0x261fae0: mov    rax,QWORD PTR [rdi]
    0x261fae3: ret
    */
    throw "TODO: reconstruct 0x261fae0";
}
// XP2 pending 0x231e090
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::end() {
    /* XP2 assembly
    0x231e090: mov    rax,QWORD PTR [rdi+0x8]
    0x231e094: ret
    */
    throw "TODO: reconstruct 0x231e090";
}
// XP2 pending 0x261faf0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::end() const {
    /* XP2 assembly
    0x261faf0: mov    rax,QWORD PTR [rdi+0x8]
    0x261faf4: ret
    */
    throw "TODO: reconstruct 0x261faf0";
}
// XP2 pending 0x23209f0
const GameCore::Definition::Route * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x23209f0: push   rbp
    0x23209f1: push   r15
    0x23209f3: push   r14
    0x23209f5: push   rbx
    0x23209f6: push   rax
    0x23209f7: mov    r15d,esi
    0x23209fa: mov    rbx,QWORD PTR [rdi]
    0x23209fd: mov    rbp,QWORD PTR [rdi+0x8]
    0x2320a01: xor    r14d,r14d
    0x2320a04: cmp    rbx,rbp
    0x2320a07: je     2320a2b
    0x2320a09: nop    DWORD PTR [rax+0x0]
    0x2320a10: mov    rdi,QWORD PTR [rbx]
    0x2320a13: call   1e2a6c0 <GameCore::Definition::Route::GetDatabaseRowId() const@plt>
    0x2320a18: cmp    eax,r15d
    0x2320a1b: je     2320a28
    0x2320a1d: add    rbx,0x8
    0x2320a21: cmp    rbp,rbx
    0x2320a24: jne    2320a10
    0x2320a26: jmp    2320a2b
    0x2320a28: mov    r14,QWORD PTR [rbx]
    0x2320a2b: mov    rax,r14
    0x2320a2e: add    rsp,0x8
    0x2320a32: pop    rbx
    0x2320a33: pop    r14
    0x2320a35: pop    r15
    0x2320a37: pop    rbp
    0x2320a38: ret
    */
    throw "TODO: reconstruct 0x23209f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>
// XP2 pending 0x2247400
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247400: xorps  xmm0,xmm0
    0x2247403: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247407: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224740b: movups XMMWORD PTR [rdi],xmm0
    0x224740e: ret
    */
    throw "TODO: reconstruct 0x2247400";
}
// XP2 pending 0x2248010
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248010: push   rbx
    0x2248011: mov    rbx,rdi
    0x2248014: call   1f90e20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::clear()@plt>
    0x2248019: lea    rdi,[rbx+0x18]
    0x224801d: call   1fb6e60 <std::__1::__vector_base<GameCore::Definition::Route_XP2*, std::__1::allocator<GameCore::Definition::Route_XP2*> >::~__vector_base()@plt>
    0x2248022: mov    rdi,rbx
    0x2248025: pop    rbx
    0x2248026: jmp    1fb6e60 <std::__1::__vector_base<GameCore::Definition::Route_XP2*, std::__1::allocator<GameCore::Definition::Route_XP2*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248010";
}
// XP2 pending 0x22a4b90
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::clear() {
    /* XP2 assembly
    0x22a4b90: push   r15
    0x22a4b92: push   r14
    0x22a4b94: push   rbx
    0x22a4b95: mov    r14,rdi
    0x22a4b98: mov    rbx,QWORD PTR [r14]
    0x22a4b9b: mov    r15,QWORD PTR [r14+0x8]
    0x22a4b9f: cmp    rbx,r15
    0x22a4ba2: je     22a4bc7
    0x22a4ba4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4bb0: mov    rdi,QWORD PTR [rbx]
    0x22a4bb3: test   rdi,rdi
    0x22a4bb6: je     22a4bbe
    0x22a4bb8: mov    rax,QWORD PTR [rdi]
    0x22a4bbb: call   QWORD PTR [rax+0x8]
    0x22a4bbe: add    rbx,0x8
    0x22a4bc2: cmp    r15,rbx
    0x22a4bc5: jne    22a4bb0
    0x22a4bc7: mov    rax,QWORD PTR [r14]
    0x22a4bca: mov    rcx,QWORD PTR [r14+0x18]
    0x22a4bce: mov    QWORD PTR [r14+0x8],rax
    0x22a4bd2: mov    QWORD PTR [r14+0x20],rcx
    0x22a4bd6: pop    rbx
    0x22a4bd7: pop    r14
    0x22a4bd9: pop    r15
    0x22a4bdb: ret
    */
    throw "TODO: reconstruct 0x22a4b90";
}
// XP2 pending 0x2301870
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2301870: push   r14
    0x2301872: push   rbx
    0x2301873: push   rax
    0x2301874: mov    rbx,rdi
    0x2301877: mov    r14d,esi
    0x230187a: mov    rsi,r14
    0x230187d: call   1fb1db0 <std::__1::vector<GameCore::Definition::Route_XP2*, std::__1::allocator<GameCore::Definition::Route_XP2*> >::reserve(unsigned long)@plt>
    0x2301882: add    rbx,0x18
    0x2301886: mov    rdi,rbx
    0x2301889: mov    rsi,r14
    0x230188c: add    rsp,0x8
    0x2301890: pop    rbx
    0x2301891: pop    r14
    0x2301893: jmp    1fb1db0 <std::__1::vector<GameCore::Definition::Route_XP2*, std::__1::allocator<GameCore::Definition::Route_XP2*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2301870";
}
// XP2 pending 0x23018c0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::push_back(GameCore::Definition::Route_XP2 * value) {
    /* XP2 assembly
    0x23018c0: push   r14
    0x23018c2: push   rbx
    0x23018c3: push   rax
    0x23018c4: mov    rbx,rdi
    0x23018c7: mov    QWORD PTR [rsp],rsi
    0x23018cb: test   rsi,rsi
    0x23018ce: je     2301918
    0x23018d0: mov    rax,QWORD PTR [rbx+0x8]
    0x23018d4: cmp    rax,QWORD PTR [rbx+0x10]
    0x23018d8: jae    23018e8
    0x23018da: mov    rcx,QWORD PTR [rsp]
    0x23018de: mov    QWORD PTR [rax],rcx
    0x23018e1: add    QWORD PTR [rbx+0x8],0x8
    0x23018e6: jmp    23018f3
    0x23018e8: mov    rsi,rsp
    0x23018eb: mov    rdi,rbx
    0x23018ee: call   1fabb50 <void std::__1::vector<GameCore::Definition::Route_XP2*, std::__1::allocator<GameCore::Definition::Route_XP2*> >::__emplace_back_slow_path<GameCore::Definition::Route_XP2*&>(GameCore::Definition::Route_XP2*&)@plt>
    0x23018f3: mov    rdi,QWORD PTR [rbx+0x18]
    0x23018f7: mov    rsi,QWORD PTR [rbx+0x20]
    0x23018fb: lea    rbx,[rbx+0x18]
    0x23018ff: mov    r14,rsp
    0x2301902: mov    rdx,r14
    0x2301905: call   1e7f170 <std::__1::__wrap_iter<GameCore::Definition::Route_XP2**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Route_XP2**>, GameCore::Definition::Route_XP2*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::push_back(GameCore::Definition::Route_XP2*)::{lambda(GameCore::Definition::Route_XP2 const*, GameCore::Definition::Route_XP2 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Route_XP2**>, std::__1::__wrap_iter<GameCore::Definition::Route_XP2**>, GameCore::Definition::Route_XP2* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::push_back(GameCore::Definition::Route_XP2*)::{lambda(GameCore::Definition::Route_XP2 const*, GameCore::Definition::Route_XP2 const*)#1})@plt>
    0x230190a: mov    rdi,rbx
    0x230190d: mov    rsi,rax
    0x2301910: mov    rdx,r14
    0x2301913: call   1e073d0 <std::__1::__wrap_iter<GameCore::Definition::Route_XP2**> std::__1::vector<GameCore::Definition::Route_XP2*, std::__1::allocator<GameCore::Definition::Route_XP2*> >::emplace<GameCore::Definition::Route_XP2*&>(std::__1::__wrap_iter<GameCore::Definition::Route_XP2* const*>, GameCore::Definition::Route_XP2*&)@plt>
    0x2301918: add    rsp,0x8
    0x230191c: pop    rbx
    0x230191d: pop    r14
    0x230191f: ret
    */
    throw "TODO: reconstruct 0x23018c0";
}
// XP2 pending 0x231e140
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::begin() {
    /* XP2 assembly
    0x231e140: mov    rax,QWORD PTR [rdi]
    0x231e143: ret
    */
    throw "TODO: reconstruct 0x231e140";
}
// XP2 pending 0x2189e30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::begin() const {
    /* XP2 assembly
    0x2189e30: mov    rax,QWORD PTR [rdi]
    0x2189e33: ret
    */
    throw "TODO: reconstruct 0x2189e30";
}
// XP2 pending 0x231e150
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::end() {
    /* XP2 assembly
    0x231e150: mov    rax,QWORD PTR [rdi+0x8]
    0x231e154: ret
    */
    throw "TODO: reconstruct 0x231e150";
}
// XP2 pending 0x2189e40
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::end() const {
    /* XP2 assembly
    0x2189e40: mov    rax,QWORD PTR [rdi+0x8]
    0x2189e44: ret
    */
    throw "TODO: reconstruct 0x2189e40";
}
// XP2 pending 0x23018b0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Route_XP2>::size() const {
    /* XP2 assembly
    0x23018b0: mov    rax,QWORD PTR [rdi+0x8]
    0x23018b4: sub    rax,QWORD PTR [rdi]
    0x23018b7: shr    rax,0x3
    0x23018bb: ret
    */
    throw "TODO: reconstruct 0x23018b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>
// XP2 pending 0x2247410
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247410: xorps  xmm0,xmm0
    0x2247413: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247417: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224741b: movups XMMWORD PTR [rdi],xmm0
    0x224741e: ret
    */
    throw "TODO: reconstruct 0x2247410";
}
// XP2 pending 0x2247ff0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247ff0: push   rbx
    0x2247ff1: mov    rbx,rdi
    0x2247ff4: call   1ebbdb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::clear()@plt>
    0x2247ff9: lea    rdi,[rbx+0x18]
    0x2247ffd: call   1f8a0f0 <std::__1::__vector_base<GameCore::Definition::SavingType*, std::__1::allocator<GameCore::Definition::SavingType*> >::~__vector_base()@plt>
    0x2248002: mov    rdi,rbx
    0x2248005: pop    rbx
    0x2248006: jmp    1f8a0f0 <std::__1::__vector_base<GameCore::Definition::SavingType*, std::__1::allocator<GameCore::Definition::SavingType*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247ff0";
}
// XP2 pending 0x22a4c00
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::clear() {
    /* XP2 assembly
    0x22a4c00: push   r15
    0x22a4c02: push   r14
    0x22a4c04: push   rbx
    0x22a4c05: mov    r14,rdi
    0x22a4c08: mov    rbx,QWORD PTR [r14]
    0x22a4c0b: mov    r15,QWORD PTR [r14+0x8]
    0x22a4c0f: cmp    rbx,r15
    0x22a4c12: je     22a4c37
    0x22a4c14: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4c20: mov    rdi,QWORD PTR [rbx]
    0x22a4c23: test   rdi,rdi
    0x22a4c26: je     22a4c2e
    0x22a4c28: mov    rax,QWORD PTR [rdi]
    0x22a4c2b: call   QWORD PTR [rax+0x8]
    0x22a4c2e: add    rbx,0x8
    0x22a4c32: cmp    r15,rbx
    0x22a4c35: jne    22a4c20
    0x22a4c37: mov    rax,QWORD PTR [r14]
    0x22a4c3a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a4c3e: mov    QWORD PTR [r14+0x8],rax
    0x22a4c42: mov    QWORD PTR [r14+0x20],rcx
    0x22a4c46: pop    rbx
    0x22a4c47: pop    r14
    0x22a4c49: pop    r15
    0x22a4c4b: ret
    */
    throw "TODO: reconstruct 0x22a4c00";
}
// XP2 pending 0x23020a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::reserve(uint32_t count) {
    /* XP2 assembly
    0x23020a0: push   r14
    0x23020a2: push   rbx
    0x23020a3: push   rax
    0x23020a4: mov    rbx,rdi
    0x23020a7: mov    r14d,esi
    0x23020aa: mov    rsi,r14
    0x23020ad: call   1f9ff50 <std::__1::vector<GameCore::Definition::SavingType*, std::__1::allocator<GameCore::Definition::SavingType*> >::reserve(unsigned long)@plt>
    0x23020b2: add    rbx,0x18
    0x23020b6: mov    rdi,rbx
    0x23020b9: mov    rsi,r14
    0x23020bc: add    rsp,0x8
    0x23020c0: pop    rbx
    0x23020c1: pop    r14
    0x23020c3: jmp    1f9ff50 <std::__1::vector<GameCore::Definition::SavingType*, std::__1::allocator<GameCore::Definition::SavingType*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x23020a0";
}
// XP2 pending 0x23020e0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::push_back(GameCore::Definition::SavingType * value) {
    /* XP2 assembly
    0x23020e0: push   r14
    0x23020e2: push   rbx
    0x23020e3: push   rax
    0x23020e4: mov    rbx,rdi
    0x23020e7: mov    QWORD PTR [rsp],rsi
    0x23020eb: test   rsi,rsi
    0x23020ee: je     2302138
    0x23020f0: mov    rax,QWORD PTR [rbx+0x8]
    0x23020f4: cmp    rax,QWORD PTR [rbx+0x10]
    0x23020f8: jae    2302108
    0x23020fa: mov    rcx,QWORD PTR [rsp]
    0x23020fe: mov    QWORD PTR [rax],rcx
    0x2302101: add    QWORD PTR [rbx+0x8],0x8
    0x2302106: jmp    2302113
    0x2302108: mov    rsi,rsp
    0x230210b: mov    rdi,rbx
    0x230210e: call   1f15550 <void std::__1::vector<GameCore::Definition::SavingType*, std::__1::allocator<GameCore::Definition::SavingType*> >::__emplace_back_slow_path<GameCore::Definition::SavingType*&>(GameCore::Definition::SavingType*&)@plt>
    0x2302113: mov    rdi,QWORD PTR [rbx+0x18]
    0x2302117: mov    rsi,QWORD PTR [rbx+0x20]
    0x230211b: lea    rbx,[rbx+0x18]
    0x230211f: mov    r14,rsp
    0x2302122: mov    rdx,r14
    0x2302125: call   1f31a30 <std::__1::__wrap_iter<GameCore::Definition::SavingType**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::SavingType**>, GameCore::Definition::SavingType*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::push_back(GameCore::Definition::SavingType*)::{lambda(GameCore::Definition::SavingType const*, GameCore::Definition::SavingType const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::SavingType**>, std::__1::__wrap_iter<GameCore::Definition::SavingType**>, GameCore::Definition::SavingType* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::push_back(GameCore::Definition::SavingType*)::{lambda(GameCore::Definition::SavingType const*, GameCore::Definition::SavingType const*)#1})@plt>
    0x230212a: mov    rdi,rbx
    0x230212d: mov    rsi,rax
    0x2302130: mov    rdx,r14
    0x2302133: call   1f8f230 <std::__1::__wrap_iter<GameCore::Definition::SavingType**> std::__1::vector<GameCore::Definition::SavingType*, std::__1::allocator<GameCore::Definition::SavingType*> >::emplace<GameCore::Definition::SavingType*&>(std::__1::__wrap_iter<GameCore::Definition::SavingType* const*>, GameCore::Definition::SavingType*&)@plt>
    0x2302138: add    rsp,0x8
    0x230213c: pop    rbx
    0x230213d: pop    r14
    0x230213f: ret
    */
    throw "TODO: reconstruct 0x23020e0";
}
// XP2 pending 0x231e1a0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::begin() {
    /* XP2 assembly
    0x231e1a0: mov    rax,QWORD PTR [rdi]
    0x231e1a3: ret
    */
    throw "TODO: reconstruct 0x231e1a0";
}
// XP2 pending 0x231e1b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::end() {
    /* XP2 assembly
    0x231e1b0: mov    rax,QWORD PTR [rdi+0x8]
    0x231e1b4: ret
    */
    throw "TODO: reconstruct 0x231e1b0";
}
// XP2 pending 0x210d500
const GameCore::Definition::SavingType * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x210d500: push   rbp
    0x210d501: push   r15
    0x210d503: push   r14
    0x210d505: push   rbx
    0x210d506: push   rax
    0x210d507: mov    r15d,esi
    0x210d50a: mov    rbx,QWORD PTR [rdi]
    0x210d50d: mov    rbp,QWORD PTR [rdi+0x8]
    0x210d511: xor    r14d,r14d
    0x210d514: cmp    rbx,rbp
    0x210d517: je     210d53b
    0x210d519: nop    DWORD PTR [rax+0x0]
    0x210d520: mov    rdi,QWORD PTR [rbx]
    0x210d523: call   1ea39e0 <GameCore::Definition::SavingType::GetDatabaseRowId() const@plt>
    0x210d528: cmp    eax,r15d
    0x210d52b: je     210d538
    0x210d52d: add    rbx,0x8
    0x210d531: cmp    rbp,rbx
    0x210d534: jne    210d520
    0x210d536: jmp    210d53b
    0x210d538: mov    r14,QWORD PTR [rbx]
    0x210d53b: mov    rax,r14
    0x210d53e: add    rsp,0x8
    0x210d542: pop    rbx
    0x210d543: pop    r14
    0x210d545: pop    r15
    0x210d547: pop    rbp
    0x210d548: ret
    */
    throw "TODO: reconstruct 0x210d500";
}
// XP2 pending 0x210d3e0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::size() const {
    /* XP2 assembly
    0x210d3e0: mov    rax,QWORD PTR [rdi+0x8]
    0x210d3e4: sub    rax,QWORD PTR [rdi]
    0x210d3e7: shr    rax,0x3
    0x210d3eb: ret
    */
    throw "TODO: reconstruct 0x210d3e0";
}
// XP2 pending 0x210d3d0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::GetCount() const {
    /* XP2 assembly
    0x210d3d0: jmp    1f277e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SavingType>::size() const@plt>
    */
    throw "TODO: reconstruct 0x210d3d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>
// XP2 pending 0x2247430
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247430: xorps  xmm0,xmm0
    0x2247433: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247437: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224743b: movups XMMWORD PTR [rdi],xmm0
    0x224743e: ret
    */
    throw "TODO: reconstruct 0x2247430";
}
// XP2 pending 0x2247fb0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247fb0: push   rbx
    0x2247fb1: mov    rbx,rdi
    0x2247fb4: call   1ef96e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::clear()@plt>
    0x2247fb9: lea    rdi,[rbx+0x18]
    0x2247fbd: call   1f0eaa0 <std::__1::__vector_base<GameCore::Definition::ScoringCategory*, std::__1::allocator<GameCore::Definition::ScoringCategory*> >::~__vector_base()@plt>
    0x2247fc2: mov    rdi,rbx
    0x2247fc5: pop    rbx
    0x2247fc6: jmp    1f0eaa0 <std::__1::__vector_base<GameCore::Definition::ScoringCategory*, std::__1::allocator<GameCore::Definition::ScoringCategory*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247fb0";
}
// XP2 pending 0x22a4ce0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::clear() {
    /* XP2 assembly
    0x22a4ce0: push   r15
    0x22a4ce2: push   r14
    0x22a4ce4: push   rbx
    0x22a4ce5: mov    r14,rdi
    0x22a4ce8: mov    rbx,QWORD PTR [r14]
    0x22a4ceb: mov    r15,QWORD PTR [r14+0x8]
    0x22a4cef: cmp    rbx,r15
    0x22a4cf2: je     22a4d17
    0x22a4cf4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4d00: mov    rdi,QWORD PTR [rbx]
    0x22a4d03: test   rdi,rdi
    0x22a4d06: je     22a4d0e
    0x22a4d08: mov    rax,QWORD PTR [rdi]
    0x22a4d0b: call   QWORD PTR [rax+0x8]
    0x22a4d0e: add    rbx,0x8
    0x22a4d12: cmp    r15,rbx
    0x22a4d15: jne    22a4d00
    0x22a4d17: mov    rax,QWORD PTR [r14]
    0x22a4d1a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a4d1e: mov    QWORD PTR [r14+0x8],rax
    0x22a4d22: mov    QWORD PTR [r14+0x20],rcx
    0x22a4d26: pop    rbx
    0x22a4d27: pop    r14
    0x22a4d29: pop    r15
    0x22a4d2b: ret
    */
    throw "TODO: reconstruct 0x22a4ce0";
}
// XP2 pending 0x2302bc0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2302bc0: push   r14
    0x2302bc2: push   rbx
    0x2302bc3: push   rax
    0x2302bc4: mov    rbx,rdi
    0x2302bc7: mov    r14d,esi
    0x2302bca: mov    rsi,r14
    0x2302bcd: call   1e37200 <std::__1::vector<GameCore::Definition::ScoringCategory*, std::__1::allocator<GameCore::Definition::ScoringCategory*> >::reserve(unsigned long)@plt>
    0x2302bd2: add    rbx,0x18
    0x2302bd6: mov    rdi,rbx
    0x2302bd9: mov    rsi,r14
    0x2302bdc: add    rsp,0x8
    0x2302be0: pop    rbx
    0x2302be1: pop    r14
    0x2302be3: jmp    1e37200 <std::__1::vector<GameCore::Definition::ScoringCategory*, std::__1::allocator<GameCore::Definition::ScoringCategory*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2302bc0";
}
// XP2 pending 0x2302c10
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::push_back(GameCore::Definition::ScoringCategory * value) {
    /* XP2 assembly
    0x2302c10: push   r14
    0x2302c12: push   rbx
    0x2302c13: push   rax
    0x2302c14: mov    rbx,rdi
    0x2302c17: mov    QWORD PTR [rsp],rsi
    0x2302c1b: test   rsi,rsi
    0x2302c1e: je     2302c68
    0x2302c20: mov    rax,QWORD PTR [rbx+0x8]
    0x2302c24: cmp    rax,QWORD PTR [rbx+0x10]
    0x2302c28: jae    2302c38
    0x2302c2a: mov    rcx,QWORD PTR [rsp]
    0x2302c2e: mov    QWORD PTR [rax],rcx
    0x2302c31: add    QWORD PTR [rbx+0x8],0x8
    0x2302c36: jmp    2302c43
    0x2302c38: mov    rsi,rsp
    0x2302c3b: mov    rdi,rbx
    0x2302c3e: call   1e1c400 <void std::__1::vector<GameCore::Definition::ScoringCategory*, std::__1::allocator<GameCore::Definition::ScoringCategory*> >::__emplace_back_slow_path<GameCore::Definition::ScoringCategory*&>(GameCore::Definition::ScoringCategory*&)@plt>
    0x2302c43: mov    rdi,QWORD PTR [rbx+0x18]
    0x2302c47: mov    rsi,QWORD PTR [rbx+0x20]
    0x2302c4b: lea    rbx,[rbx+0x18]
    0x2302c4f: mov    r14,rsp
    0x2302c52: mov    rdx,r14
    0x2302c55: call   1e88700 <std::__1::__wrap_iter<GameCore::Definition::ScoringCategory**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::ScoringCategory**>, GameCore::Definition::ScoringCategory*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::push_back(GameCore::Definition::ScoringCategory*)::{lambda(GameCore::Definition::ScoringCategory const*, GameCore::Definition::ScoringCategory const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::ScoringCategory**>, std::__1::__wrap_iter<GameCore::Definition::ScoringCategory**>, GameCore::Definition::ScoringCategory* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::push_back(GameCore::Definition::ScoringCategory*)::{lambda(GameCore::Definition::ScoringCategory const*, GameCore::Definition::ScoringCategory const*)#1})@plt>
    0x2302c5a: mov    rdi,rbx
    0x2302c5d: mov    rsi,rax
    0x2302c60: mov    rdx,r14
    0x2302c63: call   1f705a0 <std::__1::__wrap_iter<GameCore::Definition::ScoringCategory**> std::__1::vector<GameCore::Definition::ScoringCategory*, std::__1::allocator<GameCore::Definition::ScoringCategory*> >::emplace<GameCore::Definition::ScoringCategory*&>(std::__1::__wrap_iter<GameCore::Definition::ScoringCategory* const*>, GameCore::Definition::ScoringCategory*&)@plt>
    0x2302c68: add    rsp,0x8
    0x2302c6c: pop    rbx
    0x2302c6d: pop    r14
    0x2302c6f: ret
    */
    throw "TODO: reconstruct 0x2302c10";
}
// XP2 pending 0x231e230
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::begin() {
    /* XP2 assembly
    0x231e230: mov    rax,QWORD PTR [rdi]
    0x231e233: ret
    */
    throw "TODO: reconstruct 0x231e230";
}
// XP2 pending 0x2b7c540
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::begin() const {
    /* XP2 assembly
    0x2b7c540: mov    rax,QWORD PTR [rdi]
    0x2b7c543: ret
    */
    throw "TODO: reconstruct 0x2b7c540";
}
// XP2 pending 0x231e240
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::end() {
    /* XP2 assembly
    0x231e240: mov    rax,QWORD PTR [rdi+0x8]
    0x231e244: ret
    */
    throw "TODO: reconstruct 0x231e240";
}
// XP2 pending 0x2b7c550
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::end() const {
    /* XP2 assembly
    0x2b7c550: mov    rax,QWORD PTR [rdi+0x8]
    0x2b7c554: ret
    */
    throw "TODO: reconstruct 0x2b7c550";
}
// XP2 pending 0x2320ed0
const GameCore::Definition::ScoringCategory * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2320ed0: push   rbp
    0x2320ed1: push   r15
    0x2320ed3: push   r14
    0x2320ed5: push   rbx
    0x2320ed6: push   rax
    0x2320ed7: mov    r15d,esi
    0x2320eda: mov    rbx,QWORD PTR [rdi]
    0x2320edd: mov    rbp,QWORD PTR [rdi+0x8]
    0x2320ee1: xor    r14d,r14d
    0x2320ee4: cmp    rbx,rbp
    0x2320ee7: je     2320f0b
    0x2320ee9: nop    DWORD PTR [rax+0x0]
    0x2320ef0: mov    rdi,QWORD PTR [rbx]
    0x2320ef3: call   1f21540 <GameCore::Definition::ScoringCategory::GetDatabaseRowId() const@plt>
    0x2320ef8: cmp    eax,r15d
    0x2320efb: je     2320f08
    0x2320efd: add    rbx,0x8
    0x2320f01: cmp    rbp,rbx
    0x2320f04: jne    2320ef0
    0x2320f06: jmp    2320f0b
    0x2320f08: mov    r14,QWORD PTR [rbx]
    0x2320f0b: mov    rax,r14
    0x2320f0e: add    rsp,0x8
    0x2320f12: pop    rbx
    0x2320f13: pop    r14
    0x2320f15: pop    r15
    0x2320f17: pop    rbp
    0x2320f18: ret
    */
    throw "TODO: reconstruct 0x2320ed0";
}
// XP2 pending 0x2302c00
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::size() const {
    /* XP2 assembly
    0x2302c00: mov    rax,QWORD PTR [rdi+0x8]
    0x2302c04: sub    rax,QWORD PTR [rdi]
    0x2302c07: shr    rax,0x3
    0x2302c0b: ret
    */
    throw "TODO: reconstruct 0x2302c00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>
// XP2 pending 0x2247440
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247440: xorps  xmm0,xmm0
    0x2247443: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247447: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224744b: movups XMMWORD PTR [rdi],xmm0
    0x224744e: ret
    */
    throw "TODO: reconstruct 0x2247440";
}
// XP2 pending 0x2247f90
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247f90: push   rbx
    0x2247f91: mov    rbx,rdi
    0x2247f94: call   1ec6a50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::clear()@plt>
    0x2247f99: lea    rdi,[rbx+0x18]
    0x2247f9d: call   1ed4d40 <std::__1::__vector_base<GameCore::Definition::ScoringLineItem*, std::__1::allocator<GameCore::Definition::ScoringLineItem*> >::~__vector_base()@plt>
    0x2247fa2: mov    rdi,rbx
    0x2247fa5: pop    rbx
    0x2247fa6: jmp    1ed4d40 <std::__1::__vector_base<GameCore::Definition::ScoringLineItem*, std::__1::allocator<GameCore::Definition::ScoringLineItem*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247f90";
}
// XP2 pending 0x22a4d50
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::clear() {
    /* XP2 assembly
    0x22a4d50: push   r15
    0x22a4d52: push   r14
    0x22a4d54: push   rbx
    0x22a4d55: mov    r14,rdi
    0x22a4d58: mov    rbx,QWORD PTR [r14]
    0x22a4d5b: mov    r15,QWORD PTR [r14+0x8]
    0x22a4d5f: cmp    rbx,r15
    0x22a4d62: je     22a4d87
    0x22a4d64: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4d70: mov    rdi,QWORD PTR [rbx]
    0x22a4d73: test   rdi,rdi
    0x22a4d76: je     22a4d7e
    0x22a4d78: mov    rax,QWORD PTR [rdi]
    0x22a4d7b: call   QWORD PTR [rax+0x8]
    0x22a4d7e: add    rbx,0x8
    0x22a4d82: cmp    r15,rbx
    0x22a4d85: jne    22a4d70
    0x22a4d87: mov    rax,QWORD PTR [r14]
    0x22a4d8a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a4d8e: mov    QWORD PTR [r14+0x8],rax
    0x22a4d92: mov    QWORD PTR [r14+0x20],rcx
    0x22a4d96: pop    rbx
    0x22a4d97: pop    r14
    0x22a4d99: pop    r15
    0x22a4d9b: ret
    */
    throw "TODO: reconstruct 0x22a4d50";
}
// XP2 pending 0x23033f0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::reserve(uint32_t count) {
    /* XP2 assembly
    0x23033f0: push   r14
    0x23033f2: push   rbx
    0x23033f3: push   rax
    0x23033f4: mov    rbx,rdi
    0x23033f7: mov    r14d,esi
    0x23033fa: mov    rsi,r14
    0x23033fd: call   1e315d0 <std::__1::vector<GameCore::Definition::ScoringLineItem*, std::__1::allocator<GameCore::Definition::ScoringLineItem*> >::reserve(unsigned long)@plt>
    0x2303402: add    rbx,0x18
    0x2303406: mov    rdi,rbx
    0x2303409: mov    rsi,r14
    0x230340c: add    rsp,0x8
    0x2303410: pop    rbx
    0x2303411: pop    r14
    0x2303413: jmp    1e315d0 <std::__1::vector<GameCore::Definition::ScoringLineItem*, std::__1::allocator<GameCore::Definition::ScoringLineItem*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x23033f0";
}
// XP2 pending 0x2303440
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::push_back(GameCore::Definition::ScoringLineItem * value) {
    /* XP2 assembly
    0x2303440: push   r14
    0x2303442: push   rbx
    0x2303443: push   rax
    0x2303444: mov    rbx,rdi
    0x2303447: mov    QWORD PTR [rsp],rsi
    0x230344b: test   rsi,rsi
    0x230344e: je     2303498
    0x2303450: mov    rax,QWORD PTR [rbx+0x8]
    0x2303454: cmp    rax,QWORD PTR [rbx+0x10]
    0x2303458: jae    2303468
    0x230345a: mov    rcx,QWORD PTR [rsp]
    0x230345e: mov    QWORD PTR [rax],rcx
    0x2303461: add    QWORD PTR [rbx+0x8],0x8
    0x2303466: jmp    2303473
    0x2303468: mov    rsi,rsp
    0x230346b: mov    rdi,rbx
    0x230346e: call   1f0a4d0 <void std::__1::vector<GameCore::Definition::ScoringLineItem*, std::__1::allocator<GameCore::Definition::ScoringLineItem*> >::__emplace_back_slow_path<GameCore::Definition::ScoringLineItem*&>(GameCore::Definition::ScoringLineItem*&)@plt>
    0x2303473: mov    rdi,QWORD PTR [rbx+0x18]
    0x2303477: mov    rsi,QWORD PTR [rbx+0x20]
    0x230347b: lea    rbx,[rbx+0x18]
    0x230347f: mov    r14,rsp
    0x2303482: mov    rdx,r14
    0x2303485: call   1e23f20 <std::__1::__wrap_iter<GameCore::Definition::ScoringLineItem**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::ScoringLineItem**>, GameCore::Definition::ScoringLineItem*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::push_back(GameCore::Definition::ScoringLineItem*)::{lambda(GameCore::Definition::ScoringLineItem const*, GameCore::Definition::ScoringLineItem const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::ScoringLineItem**>, std::__1::__wrap_iter<GameCore::Definition::ScoringLineItem**>, GameCore::Definition::ScoringLineItem* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::push_back(GameCore::Definition::ScoringLineItem*)::{lambda(GameCore::Definition::ScoringLineItem const*, GameCore::Definition::ScoringLineItem const*)#1})@plt>
    0x230348a: mov    rdi,rbx
    0x230348d: mov    rsi,rax
    0x2303490: mov    rdx,r14
    0x2303493: call   1ea9d80 <std::__1::__wrap_iter<GameCore::Definition::ScoringLineItem**> std::__1::vector<GameCore::Definition::ScoringLineItem*, std::__1::allocator<GameCore::Definition::ScoringLineItem*> >::emplace<GameCore::Definition::ScoringLineItem*&>(std::__1::__wrap_iter<GameCore::Definition::ScoringLineItem* const*>, GameCore::Definition::ScoringLineItem*&)@plt>
    0x2303498: add    rsp,0x8
    0x230349c: pop    rbx
    0x230349d: pop    r14
    0x230349f: ret
    */
    throw "TODO: reconstruct 0x2303440";
}
// XP2 pending 0x231e290
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::begin() {
    /* XP2 assembly
    0x231e290: mov    rax,QWORD PTR [rdi]
    0x231e293: ret
    */
    throw "TODO: reconstruct 0x231e290";
}
// XP2 pending 0x2425dc0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::begin() const {
    /* XP2 assembly
    0x2425dc0: mov    rax,QWORD PTR [rdi]
    0x2425dc3: ret
    */
    throw "TODO: reconstruct 0x2425dc0";
}
// XP2 pending 0x231e2a0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::end() {
    /* XP2 assembly
    0x231e2a0: mov    rax,QWORD PTR [rdi+0x8]
    0x231e2a4: ret
    */
    throw "TODO: reconstruct 0x231e2a0";
}
// XP2 pending 0x2425dd0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::end() const {
    /* XP2 assembly
    0x2425dd0: mov    rax,QWORD PTR [rdi+0x8]
    0x2425dd4: ret
    */
    throw "TODO: reconstruct 0x2425dd0";
}
// XP2 pending 0x2320b50
const GameCore::Definition::ScoringLineItem * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2320b50: push   rbp
    0x2320b51: push   r15
    0x2320b53: push   r14
    0x2320b55: push   rbx
    0x2320b56: push   rax
    0x2320b57: mov    r15d,esi
    0x2320b5a: mov    rbx,QWORD PTR [rdi]
    0x2320b5d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2320b61: xor    r14d,r14d
    0x2320b64: cmp    rbx,rbp
    0x2320b67: je     2320b8b
    0x2320b69: nop    DWORD PTR [rax+0x0]
    0x2320b70: mov    rdi,QWORD PTR [rbx]
    0x2320b73: call   1f756a0 <GameCore::Definition::ScoringLineItem::GetDatabaseRowId() const@plt>
    0x2320b78: cmp    eax,r15d
    0x2320b7b: je     2320b88
    0x2320b7d: add    rbx,0x8
    0x2320b81: cmp    rbp,rbx
    0x2320b84: jne    2320b70
    0x2320b86: jmp    2320b8b
    0x2320b88: mov    r14,QWORD PTR [rbx]
    0x2320b8b: mov    rax,r14
    0x2320b8e: add    rsp,0x8
    0x2320b92: pop    rbx
    0x2320b93: pop    r14
    0x2320b95: pop    r15
    0x2320b97: pop    rbp
    0x2320b98: ret
    */
    throw "TODO: reconstruct 0x2320b50";
}
// XP2 pending 0x2303430
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringLineItem>::size() const {
    /* XP2 assembly
    0x2303430: mov    rax,QWORD PTR [rdi+0x8]
    0x2303434: sub    rax,QWORD PTR [rdi]
    0x2303437: shr    rax,0x3
    0x230343b: ret
    */
    throw "TODO: reconstruct 0x2303430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>
// XP2 pending 0x2247450
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247450: xorps  xmm0,xmm0
    0x2247453: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247457: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224745b: movups XMMWORD PTR [rdi],xmm0
    0x224745e: ret
    */
    throw "TODO: reconstruct 0x2247450";
}
// XP2 pending 0x2247f70
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247f70: push   rbx
    0x2247f71: mov    rbx,rdi
    0x2247f74: call   1f94c70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::clear()@plt>
    0x2247f79: lea    rdi,[rbx+0x18]
    0x2247f7d: call   1eb9c80 <std::__1::__vector_base<GameCore::Definition::Season*, std::__1::allocator<GameCore::Definition::Season*> >::~__vector_base()@plt>
    0x2247f82: mov    rdi,rbx
    0x2247f85: pop    rbx
    0x2247f86: jmp    1eb9c80 <std::__1::__vector_base<GameCore::Definition::Season*, std::__1::allocator<GameCore::Definition::Season*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247f70";
}
// XP2 pending 0x22a4dc0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::clear() {
    /* XP2 assembly
    0x22a4dc0: push   r15
    0x22a4dc2: push   r14
    0x22a4dc4: push   rbx
    0x22a4dc5: mov    r14,rdi
    0x22a4dc8: mov    rbx,QWORD PTR [r14]
    0x22a4dcb: mov    r15,QWORD PTR [r14+0x8]
    0x22a4dcf: cmp    rbx,r15
    0x22a4dd2: je     22a4df7
    0x22a4dd4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4de0: mov    rdi,QWORD PTR [rbx]
    0x22a4de3: test   rdi,rdi
    0x22a4de6: je     22a4dee
    0x22a4de8: mov    rax,QWORD PTR [rdi]
    0x22a4deb: call   QWORD PTR [rax+0x8]
    0x22a4dee: add    rbx,0x8
    0x22a4df2: cmp    r15,rbx
    0x22a4df5: jne    22a4de0
    0x22a4df7: mov    rax,QWORD PTR [r14]
    0x22a4dfa: mov    rcx,QWORD PTR [r14+0x18]
    0x22a4dfe: mov    QWORD PTR [r14+0x8],rax
    0x22a4e02: mov    QWORD PTR [r14+0x20],rcx
    0x22a4e06: pop    rbx
    0x22a4e07: pop    r14
    0x22a4e09: pop    r15
    0x22a4e0b: ret
    */
    throw "TODO: reconstruct 0x22a4dc0";
}
// XP2 pending 0x2303c20
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2303c20: push   r14
    0x2303c22: push   rbx
    0x2303c23: push   rax
    0x2303c24: mov    rbx,rdi
    0x2303c27: mov    r14d,esi
    0x2303c2a: mov    rsi,r14
    0x2303c2d: call   1e2ea60 <std::__1::vector<GameCore::Definition::Season*, std::__1::allocator<GameCore::Definition::Season*> >::reserve(unsigned long)@plt>
    0x2303c32: add    rbx,0x18
    0x2303c36: mov    rdi,rbx
    0x2303c39: mov    rsi,r14
    0x2303c3c: add    rsp,0x8
    0x2303c40: pop    rbx
    0x2303c41: pop    r14
    0x2303c43: jmp    1e2ea60 <std::__1::vector<GameCore::Definition::Season*, std::__1::allocator<GameCore::Definition::Season*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2303c20";
}
// XP2 pending 0x2303c70
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::push_back(GameCore::Definition::Season * value) {
    /* XP2 assembly
    0x2303c70: push   r14
    0x2303c72: push   rbx
    0x2303c73: push   rax
    0x2303c74: mov    rbx,rdi
    0x2303c77: mov    QWORD PTR [rsp],rsi
    0x2303c7b: test   rsi,rsi
    0x2303c7e: je     2303cc8
    0x2303c80: mov    rax,QWORD PTR [rbx+0x8]
    0x2303c84: cmp    rax,QWORD PTR [rbx+0x10]
    0x2303c88: jae    2303c98
    0x2303c8a: mov    rcx,QWORD PTR [rsp]
    0x2303c8e: mov    QWORD PTR [rax],rcx
    0x2303c91: add    QWORD PTR [rbx+0x8],0x8
    0x2303c96: jmp    2303ca3
    0x2303c98: mov    rsi,rsp
    0x2303c9b: mov    rdi,rbx
    0x2303c9e: call   1e6d4b0 <void std::__1::vector<GameCore::Definition::Season*, std::__1::allocator<GameCore::Definition::Season*> >::__emplace_back_slow_path<GameCore::Definition::Season*&>(GameCore::Definition::Season*&)@plt>
    0x2303ca3: mov    rdi,QWORD PTR [rbx+0x18]
    0x2303ca7: mov    rsi,QWORD PTR [rbx+0x20]
    0x2303cab: lea    rbx,[rbx+0x18]
    0x2303caf: mov    r14,rsp
    0x2303cb2: mov    rdx,r14
    0x2303cb5: call   1e11b70 <std::__1::__wrap_iter<GameCore::Definition::Season**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Season**>, GameCore::Definition::Season*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::push_back(GameCore::Definition::Season*)::{lambda(GameCore::Definition::Season const*, GameCore::Definition::Season const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Season**>, std::__1::__wrap_iter<GameCore::Definition::Season**>, GameCore::Definition::Season* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::push_back(GameCore::Definition::Season*)::{lambda(GameCore::Definition::Season const*, GameCore::Definition::Season const*)#1})@plt>
    0x2303cba: mov    rdi,rbx
    0x2303cbd: mov    rsi,rax
    0x2303cc0: mov    rdx,r14
    0x2303cc3: call   1e418f0 <std::__1::__wrap_iter<GameCore::Definition::Season**> std::__1::vector<GameCore::Definition::Season*, std::__1::allocator<GameCore::Definition::Season*> >::emplace<GameCore::Definition::Season*&>(std::__1::__wrap_iter<GameCore::Definition::Season* const*>, GameCore::Definition::Season*&)@plt>
    0x2303cc8: add    rsp,0x8
    0x2303ccc: pop    rbx
    0x2303ccd: pop    r14
    0x2303ccf: ret
    */
    throw "TODO: reconstruct 0x2303c70";
}
// XP2 pending 0x231e2f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::begin() {
    /* XP2 assembly
    0x231e2f0: mov    rax,QWORD PTR [rdi]
    0x231e2f3: ret
    */
    throw "TODO: reconstruct 0x231e2f0";
}
// XP2 pending 0x231e300
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::end() {
    /* XP2 assembly
    0x231e300: mov    rax,QWORD PTR [rdi+0x8]
    0x231e304: ret
    */
    throw "TODO: reconstruct 0x231e300";
}
// XP2 pending 0x29651d0
const GameCore::Definition::Season * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>::At(uint32_t index) const {
    /* XP2 assembly
    0x29651d0: mov    eax,esi
    0x29651d2: mov    rcx,QWORD PTR [rdi+0x8]
    0x29651d6: sub    rcx,QWORD PTR [rdi]
    0x29651d9: sar    rcx,0x3
    0x29651dd: cmp    rcx,rax
    0x29651e0: jbe    29651ea
    0x29651e2: mov    rcx,QWORD PTR [rdi]
    0x29651e5: mov    rax,QWORD PTR [rcx+rax*8]
    0x29651e9: ret
    0x29651ea: xor    eax,eax
    0x29651ec: ret
    */
    throw "TODO: reconstruct 0x29651d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>
// XP2 pending 0x2247460
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247460: xorps  xmm0,xmm0
    0x2247463: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247467: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224746b: movups XMMWORD PTR [rdi],xmm0
    0x224746e: ret
    */
    throw "TODO: reconstruct 0x2247460";
}
// XP2 pending 0x2247f50
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247f50: push   rbx
    0x2247f51: mov    rbx,rdi
    0x2247f54: call   1ed21b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::clear()@plt>
    0x2247f59: lea    rdi,[rbx+0x18]
    0x2247f5d: call   1e878c0 <std::__1::__vector_base<GameCore::Definition::SecretSociety*, std::__1::allocator<GameCore::Definition::SecretSociety*> >::~__vector_base()@plt>
    0x2247f62: mov    rdi,rbx
    0x2247f65: pop    rbx
    0x2247f66: jmp    1e878c0 <std::__1::__vector_base<GameCore::Definition::SecretSociety*, std::__1::allocator<GameCore::Definition::SecretSociety*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247f50";
}
// XP2 pending 0x22a4e30
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::clear() {
    /* XP2 assembly
    0x22a4e30: push   r15
    0x22a4e32: push   r14
    0x22a4e34: push   rbx
    0x22a4e35: mov    r14,rdi
    0x22a4e38: mov    rbx,QWORD PTR [r14]
    0x22a4e3b: mov    r15,QWORD PTR [r14+0x8]
    0x22a4e3f: cmp    rbx,r15
    0x22a4e42: je     22a4e67
    0x22a4e44: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4e50: mov    rdi,QWORD PTR [rbx]
    0x22a4e53: test   rdi,rdi
    0x22a4e56: je     22a4e5e
    0x22a4e58: mov    rax,QWORD PTR [rdi]
    0x22a4e5b: call   QWORD PTR [rax+0x8]
    0x22a4e5e: add    rbx,0x8
    0x22a4e62: cmp    r15,rbx
    0x22a4e65: jne    22a4e50
    0x22a4e67: mov    rax,QWORD PTR [r14]
    0x22a4e6a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a4e6e: mov    QWORD PTR [r14+0x8],rax
    0x22a4e72: mov    QWORD PTR [r14+0x20],rcx
    0x22a4e76: pop    rbx
    0x22a4e77: pop    r14
    0x22a4e79: pop    r15
    0x22a4e7b: ret
    */
    throw "TODO: reconstruct 0x22a4e30";
}
// XP2 pending 0x2304450
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2304450: push   r14
    0x2304452: push   rbx
    0x2304453: push   rax
    0x2304454: mov    rbx,rdi
    0x2304457: mov    r14d,esi
    0x230445a: mov    rsi,r14
    0x230445d: call   1f55f90 <std::__1::vector<GameCore::Definition::SecretSociety*, std::__1::allocator<GameCore::Definition::SecretSociety*> >::reserve(unsigned long)@plt>
    0x2304462: add    rbx,0x18
    0x2304466: mov    rdi,rbx
    0x2304469: mov    rsi,r14
    0x230446c: add    rsp,0x8
    0x2304470: pop    rbx
    0x2304471: pop    r14
    0x2304473: jmp    1f55f90 <std::__1::vector<GameCore::Definition::SecretSociety*, std::__1::allocator<GameCore::Definition::SecretSociety*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2304450";
}
// XP2 pending 0x2304490
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::push_back(GameCore::Definition::SecretSociety * value) {
    /* XP2 assembly
    0x2304490: push   r14
    0x2304492: push   rbx
    0x2304493: push   rax
    0x2304494: mov    rbx,rdi
    0x2304497: mov    QWORD PTR [rsp],rsi
    0x230449b: test   rsi,rsi
    0x230449e: je     23044e8
    0x23044a0: mov    rax,QWORD PTR [rbx+0x8]
    0x23044a4: cmp    rax,QWORD PTR [rbx+0x10]
    0x23044a8: jae    23044b8
    0x23044aa: mov    rcx,QWORD PTR [rsp]
    0x23044ae: mov    QWORD PTR [rax],rcx
    0x23044b1: add    QWORD PTR [rbx+0x8],0x8
    0x23044b6: jmp    23044c3
    0x23044b8: mov    rsi,rsp
    0x23044bb: mov    rdi,rbx
    0x23044be: call   1f5f070 <void std::__1::vector<GameCore::Definition::SecretSociety*, std::__1::allocator<GameCore::Definition::SecretSociety*> >::__emplace_back_slow_path<GameCore::Definition::SecretSociety*&>(GameCore::Definition::SecretSociety*&)@plt>
    0x23044c3: mov    rdi,QWORD PTR [rbx+0x18]
    0x23044c7: mov    rsi,QWORD PTR [rbx+0x20]
    0x23044cb: lea    rbx,[rbx+0x18]
    0x23044cf: mov    r14,rsp
    0x23044d2: mov    rdx,r14
    0x23044d5: call   1e57710 <std::__1::__wrap_iter<GameCore::Definition::SecretSociety**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::SecretSociety**>, GameCore::Definition::SecretSociety*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::push_back(GameCore::Definition::SecretSociety*)::{lambda(GameCore::Definition::SecretSociety const*, GameCore::Definition::SecretSociety const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::SecretSociety**>, std::__1::__wrap_iter<GameCore::Definition::SecretSociety**>, GameCore::Definition::SecretSociety* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::push_back(GameCore::Definition::SecretSociety*)::{lambda(GameCore::Definition::SecretSociety const*, GameCore::Definition::SecretSociety const*)#1})@plt>
    0x23044da: mov    rdi,rbx
    0x23044dd: mov    rsi,rax
    0x23044e0: mov    rdx,r14
    0x23044e3: call   1ebb310 <std::__1::__wrap_iter<GameCore::Definition::SecretSociety**> std::__1::vector<GameCore::Definition::SecretSociety*, std::__1::allocator<GameCore::Definition::SecretSociety*> >::emplace<GameCore::Definition::SecretSociety*&>(std::__1::__wrap_iter<GameCore::Definition::SecretSociety* const*>, GameCore::Definition::SecretSociety*&)@plt>
    0x23044e8: add    rsp,0x8
    0x23044ec: pop    rbx
    0x23044ed: pop    r14
    0x23044ef: ret
    */
    throw "TODO: reconstruct 0x2304490";
}
// XP2 pending 0x231e350
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::begin() {
    /* XP2 assembly
    0x231e350: mov    rax,QWORD PTR [rdi]
    0x231e353: ret
    */
    throw "TODO: reconstruct 0x231e350";
}
// XP2 pending 0x2dceb80
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::begin() const {
    /* XP2 assembly
    0x2dceb80: mov    rax,QWORD PTR [rdi]
    0x2dceb83: ret
    */
    throw "TODO: reconstruct 0x2dceb80";
}
// XP2 pending 0x231e360
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::end() {
    /* XP2 assembly
    0x231e360: mov    rax,QWORD PTR [rdi+0x8]
    0x231e364: ret
    */
    throw "TODO: reconstruct 0x231e360";
}
// XP2 pending 0x2dceb90
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::end() const {
    /* XP2 assembly
    0x2dceb90: mov    rax,QWORD PTR [rdi+0x8]
    0x2dceb94: ret
    */
    throw "TODO: reconstruct 0x2dceb90";
}
// XP2 pending 0x295d610
const GameCore::Definition::SecretSociety * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::At(uint32_t index) const {
    /* XP2 assembly
    0x295d610: mov    eax,esi
    0x295d612: mov    rcx,QWORD PTR [rdi+0x8]
    0x295d616: sub    rcx,QWORD PTR [rdi]
    0x295d619: sar    rcx,0x3
    0x295d61d: cmp    rcx,rax
    0x295d620: jbe    295d62a
    0x295d622: mov    rcx,QWORD PTR [rdi]
    0x295d625: mov    rax,QWORD PTR [rcx+rax*8]
    0x295d629: ret
    0x295d62a: xor    eax,eax
    0x295d62c: ret
    */
    throw "TODO: reconstruct 0x295d610";
}
// XP2 pending 0x22952c0
const GameCore::Definition::SecretSociety * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x22952c0: push   rbp
    0x22952c1: push   r15
    0x22952c3: push   r14
    0x22952c5: push   rbx
    0x22952c6: push   rax
    0x22952c7: mov    r15d,esi
    0x22952ca: mov    rbx,QWORD PTR [rdi]
    0x22952cd: mov    rbp,QWORD PTR [rdi+0x8]
    0x22952d1: xor    r14d,r14d
    0x22952d4: cmp    rbx,rbp
    0x22952d7: je     22952fb
    0x22952d9: nop    DWORD PTR [rax+0x0]
    0x22952e0: mov    rdi,QWORD PTR [rbx]
    0x22952e3: call   1e3dab0 <GameCore::Definition::SecretSociety::GetDatabaseRowId() const@plt>
    0x22952e8: cmp    eax,r15d
    0x22952eb: je     22952f8
    0x22952ed: add    rbx,0x8
    0x22952f1: cmp    rbp,rbx
    0x22952f4: jne    22952e0
    0x22952f6: jmp    22952fb
    0x22952f8: mov    r14,QWORD PTR [rbx]
    0x22952fb: mov    rax,r14
    0x22952fe: add    rsp,0x8
    0x2295302: pop    rbx
    0x2295303: pop    r14
    0x2295305: pop    r15
    0x2295307: pop    rbp
    0x2295308: ret
    */
    throw "TODO: reconstruct 0x22952c0";
}
// XP2 pending 0x295d630
const GameCore::Definition::SecretSociety * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::Find(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x295d630: push   r15
    0x295d632: push   r14
    0x295d634: push   rbx
    0x295d635: sub    rsp,0x10
    0x295d639: mov    r14,rdi
    0x295d63c: mov    DWORD PTR [rsp+0xc],esi
    0x295d640: mov    ebx,esi
    0x295d642: mov    rax,QWORD PTR [r14+0x8]
    0x295d646: sub    rax,QWORD PTR [r14]
    0x295d649: sar    rax,0x3
    0x295d64d: cmp    rax,rbx
    0x295d650: jbe    295d65b
    0x295d652: shl    rbx,0x3
    0x295d656: add    rbx,QWORD PTR [r14]
    0x295d659: jmp    295d68c
    0x295d65b: mov    rdi,QWORD PTR [r14+0x18]
    0x295d65f: mov    rsi,QWORD PTR [r14+0x20]
    0x295d663: lea    r15,[rsp+0xc]
    0x295d668: mov    rdx,r15
    0x295d66b: call   1ef9ca0 <std::__1::__wrap_iter<GameCore::Definition::SecretSociety* const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::SecretSociety* const*>, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::Find(unsigned int) const::{lambda(GameCore::Definition::SecretSociety const*, unsigned int)#1}>(std::__1::__wrap_iter<GameCore::Definition::SecretSociety* const*>, std::__1::__wrap_iter<GameCore::Definition::SecretSociety* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::Find(unsigned int) const::{lambda(GameCore::Definition::SecretSociety const*, unsigned int)#1})@plt>
    0x295d670: mov    rbx,rax
    0x295d673: mov    rsi,QWORD PTR [r14+0x20]
    0x295d677: lea    rcx,[rsp+0x8]
    0x295d67c: mov    rdi,rbx
    0x295d67f: mov    rdx,r15
    0x295d682: call   1e61700 <std::__1::__wrap_iter<GameCore::Definition::SecretSociety* const*> std::__1::__upper_bound<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::SecretSociety const*)#1}&, std::__1::__wrap_iter<GameCore::Definition::SecretSociety* const*>, unsigned int>(std::__1::__wrap_iter<GameCore::Definition::SecretSociety* const*>, std::__1::__wrap_iter<GameCore::Definition::SecretSociety* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::SecretSociety const*)#1}&)@plt>
    0x295d687: cmp    rbx,rax
    0x295d68a: je     295d691
    0x295d68c: mov    rax,QWORD PTR [rbx]
    0x295d68f: jmp    295d693
    0x295d691: xor    eax,eax
    0x295d693: add    rsp,0x10
    0x295d697: pop    rbx
    0x295d698: pop    r14
    0x295d69a: pop    r15
    0x295d69c: ret
    */
    throw "TODO: reconstruct 0x295d630";
}
// XP2 pending 0x211aa00
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::size() const {
    /* XP2 assembly
    0x211aa00: mov    rax,QWORD PTR [rdi+0x8]
    0x211aa04: sub    rax,QWORD PTR [rdi]
    0x211aa07: shr    rax,0x3
    0x211aa0b: ret
    */
    throw "TODO: reconstruct 0x211aa00";
}
// XP2 pending 0x2118f00
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::GetCount() const {
    /* XP2 assembly
    0x2118f00: jmp    1e3d210 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::size() const@plt>
    */
    throw "TODO: reconstruct 0x2118f00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>
// XP2 pending 0x2247470
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247470: xorps  xmm0,xmm0
    0x2247473: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247477: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224747b: movups XMMWORD PTR [rdi],xmm0
    0x224747e: ret
    */
    throw "TODO: reconstruct 0x2247470";
}
// XP2 pending 0x2247f30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247f30: push   rbx
    0x2247f31: mov    rbx,rdi
    0x2247f34: call   1ecc6c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::clear()@plt>
    0x2247f39: lea    rdi,[rbx+0x18]
    0x2247f3d: call   1e1ad30 <std::__1::__vector_base<GameCore::Definition::SettlementPreference*, std::__1::allocator<GameCore::Definition::SettlementPreference*> >::~__vector_base()@plt>
    0x2247f42: mov    rdi,rbx
    0x2247f45: pop    rbx
    0x2247f46: jmp    1e1ad30 <std::__1::__vector_base<GameCore::Definition::SettlementPreference*, std::__1::allocator<GameCore::Definition::SettlementPreference*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247f30";
}
// XP2 pending 0x22a4ea0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::clear() {
    /* XP2 assembly
    0x22a4ea0: push   r15
    0x22a4ea2: push   r14
    0x22a4ea4: push   rbx
    0x22a4ea5: mov    r14,rdi
    0x22a4ea8: mov    rbx,QWORD PTR [r14]
    0x22a4eab: mov    r15,QWORD PTR [r14+0x8]
    0x22a4eaf: cmp    rbx,r15
    0x22a4eb2: je     22a4ed7
    0x22a4eb4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4ec0: mov    rdi,QWORD PTR [rbx]
    0x22a4ec3: test   rdi,rdi
    0x22a4ec6: je     22a4ece
    0x22a4ec8: mov    rax,QWORD PTR [rdi]
    0x22a4ecb: call   QWORD PTR [rax+0x8]
    0x22a4ece: add    rbx,0x8
    0x22a4ed2: cmp    r15,rbx
    0x22a4ed5: jne    22a4ec0
    0x22a4ed7: mov    rax,QWORD PTR [r14]
    0x22a4eda: mov    rcx,QWORD PTR [r14+0x18]
    0x22a4ede: mov    QWORD PTR [r14+0x8],rax
    0x22a4ee2: mov    QWORD PTR [r14+0x20],rcx
    0x22a4ee6: pop    rbx
    0x22a4ee7: pop    r14
    0x22a4ee9: pop    r15
    0x22a4eeb: ret
    */
    throw "TODO: reconstruct 0x22a4ea0";
}
// XP2 pending 0x2304c70
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2304c70: push   r14
    0x2304c72: push   rbx
    0x2304c73: push   rax
    0x2304c74: mov    rbx,rdi
    0x2304c77: mov    r14d,esi
    0x2304c7a: mov    rsi,r14
    0x2304c7d: call   1e088f0 <std::__1::vector<GameCore::Definition::SettlementPreference*, std::__1::allocator<GameCore::Definition::SettlementPreference*> >::reserve(unsigned long)@plt>
    0x2304c82: add    rbx,0x18
    0x2304c86: mov    rdi,rbx
    0x2304c89: mov    rsi,r14
    0x2304c8c: add    rsp,0x8
    0x2304c90: pop    rbx
    0x2304c91: pop    r14
    0x2304c93: jmp    1e088f0 <std::__1::vector<GameCore::Definition::SettlementPreference*, std::__1::allocator<GameCore::Definition::SettlementPreference*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2304c70";
}
// XP2 pending 0x2304cb0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::push_back(GameCore::Definition::SettlementPreference * value) {
    /* XP2 assembly
    0x2304cb0: push   r14
    0x2304cb2: push   rbx
    0x2304cb3: push   rax
    0x2304cb4: mov    rbx,rdi
    0x2304cb7: mov    QWORD PTR [rsp],rsi
    0x2304cbb: test   rsi,rsi
    0x2304cbe: je     2304d08
    0x2304cc0: mov    rax,QWORD PTR [rbx+0x8]
    0x2304cc4: cmp    rax,QWORD PTR [rbx+0x10]
    0x2304cc8: jae    2304cd8
    0x2304cca: mov    rcx,QWORD PTR [rsp]
    0x2304cce: mov    QWORD PTR [rax],rcx
    0x2304cd1: add    QWORD PTR [rbx+0x8],0x8
    0x2304cd6: jmp    2304ce3
    0x2304cd8: mov    rsi,rsp
    0x2304cdb: mov    rdi,rbx
    0x2304cde: call   1fb2df0 <void std::__1::vector<GameCore::Definition::SettlementPreference*, std::__1::allocator<GameCore::Definition::SettlementPreference*> >::__emplace_back_slow_path<GameCore::Definition::SettlementPreference*&>(GameCore::Definition::SettlementPreference*&)@plt>
    0x2304ce3: mov    rdi,QWORD PTR [rbx+0x18]
    0x2304ce7: mov    rsi,QWORD PTR [rbx+0x20]
    0x2304ceb: lea    rbx,[rbx+0x18]
    0x2304cef: mov    r14,rsp
    0x2304cf2: mov    rdx,r14
    0x2304cf5: call   1f95b60 <std::__1::__wrap_iter<GameCore::Definition::SettlementPreference**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::SettlementPreference**>, GameCore::Definition::SettlementPreference*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::push_back(GameCore::Definition::SettlementPreference*)::{lambda(GameCore::Definition::SettlementPreference const*, GameCore::Definition::SettlementPreference const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::SettlementPreference**>, std::__1::__wrap_iter<GameCore::Definition::SettlementPreference**>, GameCore::Definition::SettlementPreference* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::push_back(GameCore::Definition::SettlementPreference*)::{lambda(GameCore::Definition::SettlementPreference const*, GameCore::Definition::SettlementPreference const*)#1})@plt>
    0x2304cfa: mov    rdi,rbx
    0x2304cfd: mov    rsi,rax
    0x2304d00: mov    rdx,r14
    0x2304d03: call   1f00230 <std::__1::__wrap_iter<GameCore::Definition::SettlementPreference**> std::__1::vector<GameCore::Definition::SettlementPreference*, std::__1::allocator<GameCore::Definition::SettlementPreference*> >::emplace<GameCore::Definition::SettlementPreference*&>(std::__1::__wrap_iter<GameCore::Definition::SettlementPreference* const*>, GameCore::Definition::SettlementPreference*&)@plt>
    0x2304d08: add    rsp,0x8
    0x2304d0c: pop    rbx
    0x2304d0d: pop    r14
    0x2304d0f: ret
    */
    throw "TODO: reconstruct 0x2304cb0";
}
// XP2 pending 0x231e3b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::begin() {
    /* XP2 assembly
    0x231e3b0: mov    rax,QWORD PTR [rdi]
    0x231e3b3: ret
    */
    throw "TODO: reconstruct 0x231e3b0";
}
// XP2 pending 0x231e3c0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::end() {
    /* XP2 assembly
    0x231e3c0: mov    rax,QWORD PTR [rdi+0x8]
    0x231e3c4: ret
    */
    throw "TODO: reconstruct 0x231e3c0";
}
// XP2 pending 0x295c460
const GameCore::Definition::SettlementPreference * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::At(uint32_t index) const {
    /* XP2 assembly
    0x295c460: mov    eax,esi
    0x295c462: mov    rcx,QWORD PTR [rdi+0x8]
    0x295c466: sub    rcx,QWORD PTR [rdi]
    0x295c469: sar    rcx,0x3
    0x295c46d: cmp    rcx,rax
    0x295c470: jbe    295c47a
    0x295c472: mov    rcx,QWORD PTR [rdi]
    0x295c475: mov    rax,QWORD PTR [rcx+rax*8]
    0x295c479: ret
    0x295c47a: xor    eax,eax
    0x295c47c: ret
    */
    throw "TODO: reconstruct 0x295c460";
}
// XP2 pending 0x210a440
const GameCore::Definition::SettlementPreference * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x210a440: push   rbp
    0x210a441: push   r15
    0x210a443: push   r14
    0x210a445: push   rbx
    0x210a446: push   rax
    0x210a447: mov    r15d,esi
    0x210a44a: mov    rbx,QWORD PTR [rdi]
    0x210a44d: mov    rbp,QWORD PTR [rdi+0x8]
    0x210a451: xor    r14d,r14d
    0x210a454: cmp    rbx,rbp
    0x210a457: je     210a47b
    0x210a459: nop    DWORD PTR [rax+0x0]
    0x210a460: mov    rdi,QWORD PTR [rbx]
    0x210a463: call   1f72110 <GameCore::Definition::SettlementPreference::GetDatabaseRowId() const@plt>
    0x210a468: cmp    eax,r15d
    0x210a46b: je     210a478
    0x210a46d: add    rbx,0x8
    0x210a471: cmp    rbp,rbx
    0x210a474: jne    210a460
    0x210a476: jmp    210a47b
    0x210a478: mov    r14,QWORD PTR [rbx]
    0x210a47b: mov    rax,r14
    0x210a47e: add    rsp,0x8
    0x210a482: pop    rbx
    0x210a483: pop    r14
    0x210a485: pop    r15
    0x210a487: pop    rbp
    0x210a488: ret
    */
    throw "TODO: reconstruct 0x210a440";
}
// XP2 pending 0x295c480
const GameCore::Definition::SettlementPreference * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::Find(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x295c480: push   r15
    0x295c482: push   r14
    0x295c484: push   rbx
    0x295c485: sub    rsp,0x10
    0x295c489: mov    r14,rdi
    0x295c48c: mov    DWORD PTR [rsp+0xc],esi
    0x295c490: mov    ebx,esi
    0x295c492: mov    rax,QWORD PTR [r14+0x8]
    0x295c496: sub    rax,QWORD PTR [r14]
    0x295c499: sar    rax,0x3
    0x295c49d: cmp    rax,rbx
    0x295c4a0: jbe    295c4ab
    0x295c4a2: shl    rbx,0x3
    0x295c4a6: add    rbx,QWORD PTR [r14]
    0x295c4a9: jmp    295c4dc
    0x295c4ab: mov    rdi,QWORD PTR [r14+0x18]
    0x295c4af: mov    rsi,QWORD PTR [r14+0x20]
    0x295c4b3: lea    r15,[rsp+0xc]
    0x295c4b8: mov    rdx,r15
    0x295c4bb: call   1f90470 <std::__1::__wrap_iter<GameCore::Definition::SettlementPreference* const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::SettlementPreference* const*>, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::Find(unsigned int) const::{lambda(GameCore::Definition::SettlementPreference const*, unsigned int)#1}>(std::__1::__wrap_iter<GameCore::Definition::SettlementPreference* const*>, std::__1::__wrap_iter<GameCore::Definition::SettlementPreference* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::Find(unsigned int) const::{lambda(GameCore::Definition::SettlementPreference const*, unsigned int)#1})@plt>
    0x295c4c0: mov    rbx,rax
    0x295c4c3: mov    rsi,QWORD PTR [r14+0x20]
    0x295c4c7: lea    rcx,[rsp+0x8]
    0x295c4cc: mov    rdi,rbx
    0x295c4cf: mov    rdx,r15
    0x295c4d2: call   1f5e5f0 <std::__1::__wrap_iter<GameCore::Definition::SettlementPreference* const*> std::__1::__upper_bound<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::SettlementPreference const*)#1}&, std::__1::__wrap_iter<GameCore::Definition::SettlementPreference* const*>, unsigned int>(std::__1::__wrap_iter<GameCore::Definition::SettlementPreference* const*>, std::__1::__wrap_iter<GameCore::Definition::SettlementPreference* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::SettlementPreference const*)#1}&)@plt>
    0x295c4d7: cmp    rbx,rax
    0x295c4da: je     295c4e1
    0x295c4dc: mov    rax,QWORD PTR [rbx]
    0x295c4df: jmp    295c4e3
    0x295c4e1: xor    eax,eax
    0x295c4e3: add    rsp,0x10
    0x295c4e7: pop    rbx
    0x295c4e8: pop    r14
    0x295c4ea: pop    r15
    0x295c4ec: ret
    */
    throw "TODO: reconstruct 0x295c480";
}
// XP2 pending 0x210a190
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::size() const {
    /* XP2 assembly
    0x210a190: mov    rax,QWORD PTR [rdi+0x8]
    0x210a194: sub    rax,QWORD PTR [rdi]
    0x210a197: shr    rax,0x3
    0x210a19b: ret
    */
    throw "TODO: reconstruct 0x210a190";
}
// XP2 pending 0x210a180
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::GetCount() const {
    /* XP2 assembly
    0x210a180: jmp    1e7d540 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SettlementPreference>::size() const@plt>
    */
    throw "TODO: reconstruct 0x210a180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>
// XP2 pending 0x22474a0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22474a0: xorps  xmm0,xmm0
    0x22474a3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22474a7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22474ab: movups XMMWORD PTR [rdi],xmm0
    0x22474ae: ret
    */
    throw "TODO: reconstruct 0x22474a0";
}
// XP2 pending 0x2247ed0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247ed0: push   rbx
    0x2247ed1: mov    rbx,rdi
    0x2247ed4: call   1fb1bf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::clear()@plt>
    0x2247ed9: lea    rdi,[rbx+0x18]
    0x2247edd: call   1e99d40 <std::__1::__vector_base<GameCore::Definition::StartBiasRiver*, std::__1::allocator<GameCore::Definition::StartBiasRiver*> >::~__vector_base()@plt>
    0x2247ee2: mov    rdi,rbx
    0x2247ee5: pop    rbx
    0x2247ee6: jmp    1e99d40 <std::__1::__vector_base<GameCore::Definition::StartBiasRiver*, std::__1::allocator<GameCore::Definition::StartBiasRiver*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247ed0";
}
// XP2 pending 0x22a4ff0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::clear() {
    /* XP2 assembly
    0x22a4ff0: push   r15
    0x22a4ff2: push   r14
    0x22a4ff4: push   rbx
    0x22a4ff5: mov    r14,rdi
    0x22a4ff8: mov    rbx,QWORD PTR [r14]
    0x22a4ffb: mov    r15,QWORD PTR [r14+0x8]
    0x22a4fff: cmp    rbx,r15
    0x22a5002: je     22a5027
    0x22a5004: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5010: mov    rdi,QWORD PTR [rbx]
    0x22a5013: test   rdi,rdi
    0x22a5016: je     22a501e
    0x22a5018: mov    rax,QWORD PTR [rdi]
    0x22a501b: call   QWORD PTR [rax+0x8]
    0x22a501e: add    rbx,0x8
    0x22a5022: cmp    r15,rbx
    0x22a5025: jne    22a5010
    0x22a5027: mov    rax,QWORD PTR [r14]
    0x22a502a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a502e: mov    QWORD PTR [r14+0x8],rax
    0x22a5032: mov    QWORD PTR [r14+0x20],rcx
    0x22a5036: pop    rbx
    0x22a5037: pop    r14
    0x22a5039: pop    r15
    0x22a503b: ret
    */
    throw "TODO: reconstruct 0x22a4ff0";
}
// XP2 pending 0x2305a90
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2305a90: push   r14
    0x2305a92: push   rbx
    0x2305a93: push   rax
    0x2305a94: mov    rbx,rdi
    0x2305a97: mov    r14d,esi
    0x2305a9a: mov    rsi,r14
    0x2305a9d: call   1f6aa20 <std::__1::vector<GameCore::Definition::StartBiasRiver*, std::__1::allocator<GameCore::Definition::StartBiasRiver*> >::reserve(unsigned long)@plt>
    0x2305aa2: add    rbx,0x18
    0x2305aa6: mov    rdi,rbx
    0x2305aa9: mov    rsi,r14
    0x2305aac: add    rsp,0x8
    0x2305ab0: pop    rbx
    0x2305ab1: pop    r14
    0x2305ab3: jmp    1f6aa20 <std::__1::vector<GameCore::Definition::StartBiasRiver*, std::__1::allocator<GameCore::Definition::StartBiasRiver*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2305a90";
}
// XP2 pending 0x2305ae0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::push_back(GameCore::Definition::StartBiasRiver * value) {
    /* XP2 assembly
    0x2305ae0: push   r14
    0x2305ae2: push   rbx
    0x2305ae3: push   rax
    0x2305ae4: mov    rbx,rdi
    0x2305ae7: mov    QWORD PTR [rsp],rsi
    0x2305aeb: test   rsi,rsi
    0x2305aee: je     2305b38
    0x2305af0: mov    rax,QWORD PTR [rbx+0x8]
    0x2305af4: cmp    rax,QWORD PTR [rbx+0x10]
    0x2305af8: jae    2305b08
    0x2305afa: mov    rcx,QWORD PTR [rsp]
    0x2305afe: mov    QWORD PTR [rax],rcx
    0x2305b01: add    QWORD PTR [rbx+0x8],0x8
    0x2305b06: jmp    2305b13
    0x2305b08: mov    rsi,rsp
    0x2305b0b: mov    rdi,rbx
    0x2305b0e: call   1e483e0 <void std::__1::vector<GameCore::Definition::StartBiasRiver*, std::__1::allocator<GameCore::Definition::StartBiasRiver*> >::__emplace_back_slow_path<GameCore::Definition::StartBiasRiver*&>(GameCore::Definition::StartBiasRiver*&)@plt>
    0x2305b13: mov    rdi,QWORD PTR [rbx+0x18]
    0x2305b17: mov    rsi,QWORD PTR [rbx+0x20]
    0x2305b1b: lea    rbx,[rbx+0x18]
    0x2305b1f: mov    r14,rsp
    0x2305b22: mov    rdx,r14
    0x2305b25: call   1ec1f90 <std::__1::__wrap_iter<GameCore::Definition::StartBiasRiver**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::StartBiasRiver**>, GameCore::Definition::StartBiasRiver*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::push_back(GameCore::Definition::StartBiasRiver*)::{lambda(GameCore::Definition::StartBiasRiver const*, GameCore::Definition::StartBiasRiver const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::StartBiasRiver**>, std::__1::__wrap_iter<GameCore::Definition::StartBiasRiver**>, GameCore::Definition::StartBiasRiver* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::push_back(GameCore::Definition::StartBiasRiver*)::{lambda(GameCore::Definition::StartBiasRiver const*, GameCore::Definition::StartBiasRiver const*)#1})@plt>
    0x2305b2a: mov    rdi,rbx
    0x2305b2d: mov    rsi,rax
    0x2305b30: mov    rdx,r14
    0x2305b33: call   1f4b540 <std::__1::__wrap_iter<GameCore::Definition::StartBiasRiver**> std::__1::vector<GameCore::Definition::StartBiasRiver*, std::__1::allocator<GameCore::Definition::StartBiasRiver*> >::emplace<GameCore::Definition::StartBiasRiver*&>(std::__1::__wrap_iter<GameCore::Definition::StartBiasRiver* const*>, GameCore::Definition::StartBiasRiver*&)@plt>
    0x2305b38: add    rsp,0x8
    0x2305b3c: pop    rbx
    0x2305b3d: pop    r14
    0x2305b3f: ret
    */
    throw "TODO: reconstruct 0x2305ae0";
}
// XP2 pending 0x231e490
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::begin() {
    /* XP2 assembly
    0x231e490: mov    rax,QWORD PTR [rdi]
    0x231e493: ret
    */
    throw "TODO: reconstruct 0x231e490";
}
// XP2 pending 0x231e4a0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::end() {
    /* XP2 assembly
    0x231e4a0: mov    rax,QWORD PTR [rdi+0x8]
    0x231e4a4: ret
    */
    throw "TODO: reconstruct 0x231e4a0";
}
// XP2 pending 0x228a890
const GameCore::Definition::StartBiasRiver * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x228a890: push   rbp
    0x228a891: push   r15
    0x228a893: push   r14
    0x228a895: push   rbx
    0x228a896: push   rax
    0x228a897: mov    r15d,esi
    0x228a89a: mov    rbx,QWORD PTR [rdi]
    0x228a89d: mov    rbp,QWORD PTR [rdi+0x8]
    0x228a8a1: xor    r14d,r14d
    0x228a8a4: cmp    rbx,rbp
    0x228a8a7: je     228a8cb
    0x228a8a9: nop    DWORD PTR [rax+0x0]
    0x228a8b0: mov    rdi,QWORD PTR [rbx]
    0x228a8b3: call   1ebf100 <GameCore::Definition::StartBiasRiver::GetDatabaseRowId() const@plt>
    0x228a8b8: cmp    eax,r15d
    0x228a8bb: je     228a8c8
    0x228a8bd: add    rbx,0x8
    0x228a8c1: cmp    rbp,rbx
    0x228a8c4: jne    228a8b0
    0x228a8c6: jmp    228a8cb
    0x228a8c8: mov    r14,QWORD PTR [rbx]
    0x228a8cb: mov    rax,r14
    0x228a8ce: add    rsp,0x8
    0x228a8d2: pop    rbx
    0x228a8d3: pop    r14
    0x228a8d5: pop    r15
    0x228a8d7: pop    rbp
    0x228a8d8: ret
    */
    throw "TODO: reconstruct 0x228a890";
}
// XP2 pending 0x2305ad0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartBiasRiver>::size() const {
    /* XP2 assembly
    0x2305ad0: mov    rax,QWORD PTR [rdi+0x8]
    0x2305ad4: sub    rax,QWORD PTR [rdi]
    0x2305ad7: shr    rax,0x3
    0x2305adb: ret
    */
    throw "TODO: reconstruct 0x2305ad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>
// XP2 pending 0x22474d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22474d0: xorps  xmm0,xmm0
    0x22474d3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22474d7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22474db: movups XMMWORD PTR [rdi],xmm0
    0x22474de: ret
    */
    throw "TODO: reconstruct 0x22474d0";
}
// XP2 pending 0x2247e70
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247e70: push   rbx
    0x2247e71: mov    rbx,rdi
    0x2247e74: call   1f825e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::clear()@plt>
    0x2247e79: lea    rdi,[rbx+0x18]
    0x2247e7d: call   1e49960 <std::__1::__vector_base<GameCore::Definition::StartEra_XP2*, std::__1::allocator<GameCore::Definition::StartEra_XP2*> >::~__vector_base()@plt>
    0x2247e82: mov    rdi,rbx
    0x2247e85: pop    rbx
    0x2247e86: jmp    1e49960 <std::__1::__vector_base<GameCore::Definition::StartEra_XP2*, std::__1::allocator<GameCore::Definition::StartEra_XP2*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247e70";
}
// XP2 pending 0x22a5140
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::clear() {
    /* XP2 assembly
    0x22a5140: push   r15
    0x22a5142: push   r14
    0x22a5144: push   rbx
    0x22a5145: mov    r14,rdi
    0x22a5148: mov    rbx,QWORD PTR [r14]
    0x22a514b: mov    r15,QWORD PTR [r14+0x8]
    0x22a514f: cmp    rbx,r15
    0x22a5152: je     22a5177
    0x22a5154: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5160: mov    rdi,QWORD PTR [rbx]
    0x22a5163: test   rdi,rdi
    0x22a5166: je     22a516e
    0x22a5168: mov    rax,QWORD PTR [rdi]
    0x22a516b: call   QWORD PTR [rax+0x8]
    0x22a516e: add    rbx,0x8
    0x22a5172: cmp    r15,rbx
    0x22a5175: jne    22a5160
    0x22a5177: mov    rax,QWORD PTR [r14]
    0x22a517a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a517e: mov    QWORD PTR [r14+0x8],rax
    0x22a5182: mov    QWORD PTR [r14+0x20],rcx
    0x22a5186: pop    rbx
    0x22a5187: pop    r14
    0x22a5189: pop    r15
    0x22a518b: ret
    */
    throw "TODO: reconstruct 0x22a5140";
}
// XP2 pending 0x2306df0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2306df0: push   r14
    0x2306df2: push   rbx
    0x2306df3: push   rax
    0x2306df4: mov    rbx,rdi
    0x2306df7: mov    r14d,esi
    0x2306dfa: mov    rsi,r14
    0x2306dfd: call   1fb54b0 <std::__1::vector<GameCore::Definition::StartEra_XP2*, std::__1::allocator<GameCore::Definition::StartEra_XP2*> >::reserve(unsigned long)@plt>
    0x2306e02: add    rbx,0x18
    0x2306e06: mov    rdi,rbx
    0x2306e09: mov    rsi,r14
    0x2306e0c: add    rsp,0x8
    0x2306e10: pop    rbx
    0x2306e11: pop    r14
    0x2306e13: jmp    1fb54b0 <std::__1::vector<GameCore::Definition::StartEra_XP2*, std::__1::allocator<GameCore::Definition::StartEra_XP2*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2306df0";
}
// XP2 pending 0x2306e40
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::push_back(GameCore::Definition::StartEra_XP2 * value) {
    /* XP2 assembly
    0x2306e40: push   r14
    0x2306e42: push   rbx
    0x2306e43: push   rax
    0x2306e44: mov    rbx,rdi
    0x2306e47: mov    QWORD PTR [rsp],rsi
    0x2306e4b: test   rsi,rsi
    0x2306e4e: je     2306e98
    0x2306e50: mov    rax,QWORD PTR [rbx+0x8]
    0x2306e54: cmp    rax,QWORD PTR [rbx+0x10]
    0x2306e58: jae    2306e68
    0x2306e5a: mov    rcx,QWORD PTR [rsp]
    0x2306e5e: mov    QWORD PTR [rax],rcx
    0x2306e61: add    QWORD PTR [rbx+0x8],0x8
    0x2306e66: jmp    2306e73
    0x2306e68: mov    rsi,rsp
    0x2306e6b: mov    rdi,rbx
    0x2306e6e: call   1ee12c0 <void std::__1::vector<GameCore::Definition::StartEra_XP2*, std::__1::allocator<GameCore::Definition::StartEra_XP2*> >::__emplace_back_slow_path<GameCore::Definition::StartEra_XP2*&>(GameCore::Definition::StartEra_XP2*&)@plt>
    0x2306e73: mov    rdi,QWORD PTR [rbx+0x18]
    0x2306e77: mov    rsi,QWORD PTR [rbx+0x20]
    0x2306e7b: lea    rbx,[rbx+0x18]
    0x2306e7f: mov    r14,rsp
    0x2306e82: mov    rdx,r14
    0x2306e85: call   1e65db0 <std::__1::__wrap_iter<GameCore::Definition::StartEra_XP2**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::StartEra_XP2**>, GameCore::Definition::StartEra_XP2*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::push_back(GameCore::Definition::StartEra_XP2*)::{lambda(GameCore::Definition::StartEra_XP2 const*, GameCore::Definition::StartEra_XP2 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::StartEra_XP2**>, std::__1::__wrap_iter<GameCore::Definition::StartEra_XP2**>, GameCore::Definition::StartEra_XP2* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::push_back(GameCore::Definition::StartEra_XP2*)::{lambda(GameCore::Definition::StartEra_XP2 const*, GameCore::Definition::StartEra_XP2 const*)#1})@plt>
    0x2306e8a: mov    rdi,rbx
    0x2306e8d: mov    rsi,rax
    0x2306e90: mov    rdx,r14
    0x2306e93: call   1f72430 <std::__1::__wrap_iter<GameCore::Definition::StartEra_XP2**> std::__1::vector<GameCore::Definition::StartEra_XP2*, std::__1::allocator<GameCore::Definition::StartEra_XP2*> >::emplace<GameCore::Definition::StartEra_XP2*&>(std::__1::__wrap_iter<GameCore::Definition::StartEra_XP2* const*>, GameCore::Definition::StartEra_XP2*&)@plt>
    0x2306e98: add    rsp,0x8
    0x2306e9c: pop    rbx
    0x2306e9d: pop    r14
    0x2306e9f: ret
    */
    throw "TODO: reconstruct 0x2306e40";
}
// XP2 pending 0x231e580
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::begin() {
    /* XP2 assembly
    0x231e580: mov    rax,QWORD PTR [rdi]
    0x231e583: ret
    */
    throw "TODO: reconstruct 0x231e580";
}
// XP2 pending 0x231e590
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::end() {
    /* XP2 assembly
    0x231e590: mov    rax,QWORD PTR [rdi+0x8]
    0x231e594: ret
    */
    throw "TODO: reconstruct 0x231e590";
}
// XP2 pending 0x2306e30
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::StartEra_XP2>::size() const {
    /* XP2 assembly
    0x2306e30: mov    rax,QWORD PTR [rdi+0x8]
    0x2306e34: sub    rax,QWORD PTR [rdi]
    0x2306e37: shr    rax,0x3
    0x2306e3b: ret
    */
    throw "TODO: reconstruct 0x2306e30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>
// XP2 pending 0x2247530
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247530: xorps  xmm0,xmm0
    0x2247533: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247537: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224753b: movups XMMWORD PTR [rdi],xmm0
    0x224753e: ret
    */
    throw "TODO: reconstruct 0x2247530";
}
// XP2 pending 0x2247db0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247db0: push   rbx
    0x2247db1: mov    rbx,rdi
    0x2247db4: call   1e3c220 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::clear()@plt>
    0x2247db9: lea    rdi,[rbx+0x18]
    0x2247dbd: call   1ee2cc0 <std::__1::__vector_base<GameCore::Definition::Strategy*, std::__1::allocator<GameCore::Definition::Strategy*> >::~__vector_base()@plt>
    0x2247dc2: mov    rdi,rbx
    0x2247dc5: pop    rbx
    0x2247dc6: jmp    1ee2cc0 <std::__1::__vector_base<GameCore::Definition::Strategy*, std::__1::allocator<GameCore::Definition::Strategy*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247db0";
}
// XP2 pending 0x22a53e0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::clear() {
    /* XP2 assembly
    0x22a53e0: push   r15
    0x22a53e2: push   r14
    0x22a53e4: push   rbx
    0x22a53e5: mov    r14,rdi
    0x22a53e8: mov    rbx,QWORD PTR [r14]
    0x22a53eb: mov    r15,QWORD PTR [r14+0x8]
    0x22a53ef: cmp    rbx,r15
    0x22a53f2: je     22a5417
    0x22a53f4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5400: mov    rdi,QWORD PTR [rbx]
    0x22a5403: test   rdi,rdi
    0x22a5406: je     22a540e
    0x22a5408: mov    rax,QWORD PTR [rdi]
    0x22a540b: call   QWORD PTR [rax+0x8]
    0x22a540e: add    rbx,0x8
    0x22a5412: cmp    r15,rbx
    0x22a5415: jne    22a5400
    0x22a5417: mov    rax,QWORD PTR [r14]
    0x22a541a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a541e: mov    QWORD PTR [r14+0x8],rax
    0x22a5422: mov    QWORD PTR [r14+0x20],rcx
    0x22a5426: pop    rbx
    0x22a5427: pop    r14
    0x22a5429: pop    r15
    0x22a542b: ret
    */
    throw "TODO: reconstruct 0x22a53e0";
}
// XP2 pending 0x2308520
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2308520: push   r14
    0x2308522: push   rbx
    0x2308523: push   rax
    0x2308524: mov    rbx,rdi
    0x2308527: mov    r14d,esi
    0x230852a: mov    rsi,r14
    0x230852d: call   1ec0e90 <std::__1::vector<GameCore::Definition::Strategy*, std::__1::allocator<GameCore::Definition::Strategy*> >::reserve(unsigned long)@plt>
    0x2308532: add    rbx,0x18
    0x2308536: mov    rdi,rbx
    0x2308539: mov    rsi,r14
    0x230853c: add    rsp,0x8
    0x2308540: pop    rbx
    0x2308541: pop    r14
    0x2308543: jmp    1ec0e90 <std::__1::vector<GameCore::Definition::Strategy*, std::__1::allocator<GameCore::Definition::Strategy*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2308520";
}
// XP2 pending 0x2308560
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::push_back(GameCore::Definition::Strategy * value) {
    /* XP2 assembly
    0x2308560: push   r14
    0x2308562: push   rbx
    0x2308563: push   rax
    0x2308564: mov    rbx,rdi
    0x2308567: mov    QWORD PTR [rsp],rsi
    0x230856b: test   rsi,rsi
    0x230856e: je     23085b8
    0x2308570: mov    rax,QWORD PTR [rbx+0x8]
    0x2308574: cmp    rax,QWORD PTR [rbx+0x10]
    0x2308578: jae    2308588
    0x230857a: mov    rcx,QWORD PTR [rsp]
    0x230857e: mov    QWORD PTR [rax],rcx
    0x2308581: add    QWORD PTR [rbx+0x8],0x8
    0x2308586: jmp    2308593
    0x2308588: mov    rsi,rsp
    0x230858b: mov    rdi,rbx
    0x230858e: call   1eb0650 <void std::__1::vector<GameCore::Definition::Strategy*, std::__1::allocator<GameCore::Definition::Strategy*> >::__emplace_back_slow_path<GameCore::Definition::Strategy*&>(GameCore::Definition::Strategy*&)@plt>
    0x2308593: mov    rdi,QWORD PTR [rbx+0x18]
    0x2308597: mov    rsi,QWORD PTR [rbx+0x20]
    0x230859b: lea    rbx,[rbx+0x18]
    0x230859f: mov    r14,rsp
    0x23085a2: mov    rdx,r14
    0x23085a5: call   1f47050 <std::__1::__wrap_iter<GameCore::Definition::Strategy**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Strategy**>, GameCore::Definition::Strategy*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::push_back(GameCore::Definition::Strategy*)::{lambda(GameCore::Definition::Strategy const*, GameCore::Definition::Strategy const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Strategy**>, std::__1::__wrap_iter<GameCore::Definition::Strategy**>, GameCore::Definition::Strategy* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::push_back(GameCore::Definition::Strategy*)::{lambda(GameCore::Definition::Strategy const*, GameCore::Definition::Strategy const*)#1})@plt>
    0x23085aa: mov    rdi,rbx
    0x23085ad: mov    rsi,rax
    0x23085b0: mov    rdx,r14
    0x23085b3: call   1f0e8d0 <std::__1::__wrap_iter<GameCore::Definition::Strategy**> std::__1::vector<GameCore::Definition::Strategy*, std::__1::allocator<GameCore::Definition::Strategy*> >::emplace<GameCore::Definition::Strategy*&>(std::__1::__wrap_iter<GameCore::Definition::Strategy* const*>, GameCore::Definition::Strategy*&)@plt>
    0x23085b8: add    rsp,0x8
    0x23085bc: pop    rbx
    0x23085bd: pop    r14
    0x23085bf: ret
    */
    throw "TODO: reconstruct 0x2308560";
}
// XP2 pending 0x231e6f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::begin() {
    /* XP2 assembly
    0x231e6f0: mov    rax,QWORD PTR [rdi]
    0x231e6f3: ret
    */
    throw "TODO: reconstruct 0x231e6f0";
}
// XP2 pending 0x20a0f30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::begin() const {
    /* XP2 assembly
    0x20a0f30: mov    rax,QWORD PTR [rdi]
    0x20a0f33: ret
    */
    throw "TODO: reconstruct 0x20a0f30";
}
// XP2 pending 0x231e700
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::end() {
    /* XP2 assembly
    0x231e700: mov    rax,QWORD PTR [rdi+0x8]
    0x231e704: ret
    */
    throw "TODO: reconstruct 0x231e700";
}
// XP2 pending 0x20a0f40
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::end() const {
    /* XP2 assembly
    0x20a0f40: mov    rax,QWORD PTR [rdi+0x8]
    0x20a0f44: ret
    */
    throw "TODO: reconstruct 0x20a0f40";
}
// XP2 pending 0x21dd430
const GameCore::Definition::Strategy * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::At(uint32_t index) const {
    /* XP2 assembly
    0x21dd430: mov    eax,esi
    0x21dd432: mov    rcx,QWORD PTR [rdi+0x8]
    0x21dd436: sub    rcx,QWORD PTR [rdi]
    0x21dd439: sar    rcx,0x3
    0x21dd43d: cmp    rcx,rax
    0x21dd440: jbe    21dd44a
    0x21dd442: mov    rcx,QWORD PTR [rdi]
    0x21dd445: mov    rax,QWORD PTR [rcx+rax*8]
    0x21dd449: ret
    0x21dd44a: xor    eax,eax
    0x21dd44c: ret
    */
    throw "TODO: reconstruct 0x21dd430";
}
// XP2 pending 0x21150b0
const GameCore::Definition::Strategy * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x21150b0: push   rbp
    0x21150b1: push   r15
    0x21150b3: push   r14
    0x21150b5: push   rbx
    0x21150b6: push   rax
    0x21150b7: mov    r15d,esi
    0x21150ba: mov    rbx,QWORD PTR [rdi]
    0x21150bd: mov    rbp,QWORD PTR [rdi+0x8]
    0x21150c1: xor    r14d,r14d
    0x21150c4: cmp    rbx,rbp
    0x21150c7: je     21150eb
    0x21150c9: nop    DWORD PTR [rax+0x0]
    0x21150d0: mov    rdi,QWORD PTR [rbx]
    0x21150d3: call   1f53a30 <GameCore::Definition::Strategy::GetDatabaseRowId() const@plt>
    0x21150d8: cmp    eax,r15d
    0x21150db: je     21150e8
    0x21150dd: add    rbx,0x8
    0x21150e1: cmp    rbp,rbx
    0x21150e4: jne    21150d0
    0x21150e6: jmp    21150eb
    0x21150e8: mov    r14,QWORD PTR [rbx]
    0x21150eb: mov    rax,r14
    0x21150ee: add    rsp,0x8
    0x21150f2: pop    rbx
    0x21150f3: pop    r14
    0x21150f5: pop    r15
    0x21150f7: pop    rbp
    0x21150f8: ret
    */
    throw "TODO: reconstruct 0x21150b0";
}
// XP2 pending 0x21de2e0
const GameCore::Definition::Strategy * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::Find(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x21de2e0: push   r15
    0x21de2e2: push   r14
    0x21de2e4: push   rbx
    0x21de2e5: sub    rsp,0x10
    0x21de2e9: mov    r14,rdi
    0x21de2ec: mov    DWORD PTR [rsp+0xc],esi
    0x21de2f0: mov    ebx,esi
    0x21de2f2: mov    rax,QWORD PTR [r14+0x8]
    0x21de2f6: sub    rax,QWORD PTR [r14]
    0x21de2f9: sar    rax,0x3
    0x21de2fd: cmp    rax,rbx
    0x21de300: jbe    21de30b
    0x21de302: shl    rbx,0x3
    0x21de306: add    rbx,QWORD PTR [r14]
    0x21de309: jmp    21de33c
    0x21de30b: mov    rdi,QWORD PTR [r14+0x18]
    0x21de30f: mov    rsi,QWORD PTR [r14+0x20]
    0x21de313: lea    r15,[rsp+0xc]
    0x21de318: mov    rdx,r15
    0x21de31b: call   1e45160 <std::__1::__wrap_iter<GameCore::Definition::Strategy* const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Strategy* const*>, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::Find(unsigned int) const::{lambda(GameCore::Definition::Strategy const*, unsigned int)#1}>(std::__1::__wrap_iter<GameCore::Definition::Strategy* const*>, std::__1::__wrap_iter<GameCore::Definition::Strategy* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::Find(unsigned int) const::{lambda(GameCore::Definition::Strategy const*, unsigned int)#1})@plt>
    0x21de320: mov    rbx,rax
    0x21de323: mov    rsi,QWORD PTR [r14+0x20]
    0x21de327: lea    rcx,[rsp+0x8]
    0x21de32c: mov    rdi,rbx
    0x21de32f: mov    rdx,r15
    0x21de332: call   1e9e780 <std::__1::__wrap_iter<GameCore::Definition::Strategy* const*> std::__1::__upper_bound<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::Strategy const*)#1}&, std::__1::__wrap_iter<GameCore::Definition::Strategy* const*>, unsigned int>(std::__1::__wrap_iter<GameCore::Definition::Strategy* const*>, std::__1::__wrap_iter<GameCore::Definition::Strategy* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::Strategy const*)#1}&)@plt>
    0x21de337: cmp    rbx,rax
    0x21de33a: je     21de341
    0x21de33c: mov    rax,QWORD PTR [rbx]
    0x21de33f: jmp    21de343
    0x21de341: xor    eax,eax
    0x21de343: add    rsp,0x10
    0x21de347: pop    rbx
    0x21de348: pop    r14
    0x21de34a: pop    r15
    0x21de34c: ret
    */
    throw "TODO: reconstruct 0x21de2e0";
}
// XP2 pending 0x2114f90
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::size() const {
    /* XP2 assembly
    0x2114f90: mov    rax,QWORD PTR [rdi+0x8]
    0x2114f94: sub    rax,QWORD PTR [rdi]
    0x2114f97: shr    rax,0x3
    0x2114f9b: ret
    */
    throw "TODO: reconstruct 0x2114f90";
}
// XP2 pending 0x2114f80
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::GetCount() const {
    /* XP2 assembly
    0x2114f80: jmp    1e5fa40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::size() const@plt>
    */
    throw "TODO: reconstruct 0x2114f80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>
// XP2 pending 0x2247570
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247570: xorps  xmm0,xmm0
    0x2247573: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247577: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224757b: movups XMMWORD PTR [rdi],xmm0
    0x224757e: ret
    */
    throw "TODO: reconstruct 0x2247570";
}
// XP2 pending 0x2247d30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247d30: push   rbx
    0x2247d31: mov    rbx,rdi
    0x2247d34: call   1e7e900 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::clear()@plt>
    0x2247d39: lea    rdi,[rbx+0x18]
    0x2247d3d: call   1fa9850 <std::__1::__vector_base<GameCore::Definition::TargetType*, std::__1::allocator<GameCore::Definition::TargetType*> >::~__vector_base()@plt>
    0x2247d42: mov    rdi,rbx
    0x2247d45: pop    rbx
    0x2247d46: jmp    1fa9850 <std::__1::__vector_base<GameCore::Definition::TargetType*, std::__1::allocator<GameCore::Definition::TargetType*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247d30";
}
// XP2 pending 0x22a55a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::clear() {
    /* XP2 assembly
    0x22a55a0: push   r15
    0x22a55a2: push   r14
    0x22a55a4: push   rbx
    0x22a55a5: mov    r14,rdi
    0x22a55a8: mov    rbx,QWORD PTR [r14]
    0x22a55ab: mov    r15,QWORD PTR [r14+0x8]
    0x22a55af: cmp    rbx,r15
    0x22a55b2: je     22a55d7
    0x22a55b4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a55c0: mov    rdi,QWORD PTR [rbx]
    0x22a55c3: test   rdi,rdi
    0x22a55c6: je     22a55ce
    0x22a55c8: mov    rax,QWORD PTR [rdi]
    0x22a55cb: call   QWORD PTR [rax+0x8]
    0x22a55ce: add    rbx,0x8
    0x22a55d2: cmp    r15,rbx
    0x22a55d5: jne    22a55c0
    0x22a55d7: mov    rax,QWORD PTR [r14]
    0x22a55da: mov    rcx,QWORD PTR [r14+0x18]
    0x22a55de: mov    QWORD PTR [r14+0x8],rax
    0x22a55e2: mov    QWORD PTR [r14+0x20],rcx
    0x22a55e6: pop    rbx
    0x22a55e7: pop    r14
    0x22a55e9: pop    r15
    0x22a55eb: ret
    */
    throw "TODO: reconstruct 0x22a55a0";
}
// XP2 pending 0x2309630
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2309630: push   r14
    0x2309632: push   rbx
    0x2309633: push   rax
    0x2309634: mov    rbx,rdi
    0x2309637: mov    r14d,esi
    0x230963a: mov    rsi,r14
    0x230963d: call   1e5c090 <std::__1::vector<GameCore::Definition::TargetType*, std::__1::allocator<GameCore::Definition::TargetType*> >::reserve(unsigned long)@plt>
    0x2309642: add    rbx,0x18
    0x2309646: mov    rdi,rbx
    0x2309649: mov    rsi,r14
    0x230964c: add    rsp,0x8
    0x2309650: pop    rbx
    0x2309651: pop    r14
    0x2309653: jmp    1e5c090 <std::__1::vector<GameCore::Definition::TargetType*, std::__1::allocator<GameCore::Definition::TargetType*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2309630";
}
// XP2 pending 0x2309670
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::push_back(GameCore::Definition::TargetType * value) {
    /* XP2 assembly
    0x2309670: push   r14
    0x2309672: push   rbx
    0x2309673: push   rax
    0x2309674: mov    rbx,rdi
    0x2309677: mov    QWORD PTR [rsp],rsi
    0x230967b: test   rsi,rsi
    0x230967e: je     23096c8
    0x2309680: mov    rax,QWORD PTR [rbx+0x8]
    0x2309684: cmp    rax,QWORD PTR [rbx+0x10]
    0x2309688: jae    2309698
    0x230968a: mov    rcx,QWORD PTR [rsp]
    0x230968e: mov    QWORD PTR [rax],rcx
    0x2309691: add    QWORD PTR [rbx+0x8],0x8
    0x2309696: jmp    23096a3
    0x2309698: mov    rsi,rsp
    0x230969b: mov    rdi,rbx
    0x230969e: call   1f70900 <void std::__1::vector<GameCore::Definition::TargetType*, std::__1::allocator<GameCore::Definition::TargetType*> >::__emplace_back_slow_path<GameCore::Definition::TargetType*&>(GameCore::Definition::TargetType*&)@plt>
    0x23096a3: mov    rdi,QWORD PTR [rbx+0x18]
    0x23096a7: mov    rsi,QWORD PTR [rbx+0x20]
    0x23096ab: lea    rbx,[rbx+0x18]
    0x23096af: mov    r14,rsp
    0x23096b2: mov    rdx,r14
    0x23096b5: call   1f61f60 <std::__1::__wrap_iter<GameCore::Definition::TargetType**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::TargetType**>, GameCore::Definition::TargetType*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::push_back(GameCore::Definition::TargetType*)::{lambda(GameCore::Definition::TargetType const*, GameCore::Definition::TargetType const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::TargetType**>, std::__1::__wrap_iter<GameCore::Definition::TargetType**>, GameCore::Definition::TargetType* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::push_back(GameCore::Definition::TargetType*)::{lambda(GameCore::Definition::TargetType const*, GameCore::Definition::TargetType const*)#1})@plt>
    0x23096ba: mov    rdi,rbx
    0x23096bd: mov    rsi,rax
    0x23096c0: mov    rdx,r14
    0x23096c3: call   1f76d80 <std::__1::__wrap_iter<GameCore::Definition::TargetType**> std::__1::vector<GameCore::Definition::TargetType*, std::__1::allocator<GameCore::Definition::TargetType*> >::emplace<GameCore::Definition::TargetType*&>(std::__1::__wrap_iter<GameCore::Definition::TargetType* const*>, GameCore::Definition::TargetType*&)@plt>
    0x23096c8: add    rsp,0x8
    0x23096cc: pop    rbx
    0x23096cd: pop    r14
    0x23096cf: ret
    */
    throw "TODO: reconstruct 0x2309670";
}
// XP2 pending 0x231e7e0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::begin() {
    /* XP2 assembly
    0x231e7e0: mov    rax,QWORD PTR [rdi]
    0x231e7e3: ret
    */
    throw "TODO: reconstruct 0x231e7e0";
}
// XP2 pending 0x231e7f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>::end() {
    /* XP2 assembly
    0x231e7f0: mov    rax,QWORD PTR [rdi+0x8]
    0x231e7f4: ret
    */
    throw "TODO: reconstruct 0x231e7f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>
// XP2 pending 0x2247590
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247590: xorps  xmm0,xmm0
    0x2247593: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247597: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224759b: movups XMMWORD PTR [rdi],xmm0
    0x224759e: ret
    */
    throw "TODO: reconstruct 0x2247590";
}
// XP2 pending 0x2247cf0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247cf0: push   rbx
    0x2247cf1: mov    rbx,rdi
    0x2247cf4: call   1e16270 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::clear()@plt>
    0x2247cf9: lea    rdi,[rbx+0x18]
    0x2247cfd: call   1e2e450 <std::__1::__vector_base<GameCore::Definition::Technology_XP2*, std::__1::allocator<GameCore::Definition::Technology_XP2*> >::~__vector_base()@plt>
    0x2247d02: mov    rdi,rbx
    0x2247d05: pop    rbx
    0x2247d06: jmp    1e2e450 <std::__1::__vector_base<GameCore::Definition::Technology_XP2*, std::__1::allocator<GameCore::Definition::Technology_XP2*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247cf0";
}
// XP2 pending 0x22a5680
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::clear() {
    /* XP2 assembly
    0x22a5680: push   r15
    0x22a5682: push   r14
    0x22a5684: push   rbx
    0x22a5685: mov    r14,rdi
    0x22a5688: mov    rbx,QWORD PTR [r14]
    0x22a568b: mov    r15,QWORD PTR [r14+0x8]
    0x22a568f: cmp    rbx,r15
    0x22a5692: je     22a56b7
    0x22a5694: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a56a0: mov    rdi,QWORD PTR [rbx]
    0x22a56a3: test   rdi,rdi
    0x22a56a6: je     22a56ae
    0x22a56a8: mov    rax,QWORD PTR [rdi]
    0x22a56ab: call   QWORD PTR [rax+0x8]
    0x22a56ae: add    rbx,0x8
    0x22a56b2: cmp    r15,rbx
    0x22a56b5: jne    22a56a0
    0x22a56b7: mov    rax,QWORD PTR [r14]
    0x22a56ba: mov    rcx,QWORD PTR [r14+0x18]
    0x22a56be: mov    QWORD PTR [r14+0x8],rax
    0x22a56c2: mov    QWORD PTR [r14+0x20],rcx
    0x22a56c6: pop    rbx
    0x22a56c7: pop    r14
    0x22a56c9: pop    r15
    0x22a56cb: ret
    */
    throw "TODO: reconstruct 0x22a5680";
}
// XP2 pending 0x230a650
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::reserve(uint32_t count) {
    /* XP2 assembly
    0x230a650: push   r14
    0x230a652: push   rbx
    0x230a653: push   rax
    0x230a654: mov    rbx,rdi
    0x230a657: mov    r14d,esi
    0x230a65a: mov    rsi,r14
    0x230a65d: call   1f6d990 <std::__1::vector<GameCore::Definition::Technology_XP2*, std::__1::allocator<GameCore::Definition::Technology_XP2*> >::reserve(unsigned long)@plt>
    0x230a662: add    rbx,0x18
    0x230a666: mov    rdi,rbx
    0x230a669: mov    rsi,r14
    0x230a66c: add    rsp,0x8
    0x230a670: pop    rbx
    0x230a671: pop    r14
    0x230a673: jmp    1f6d990 <std::__1::vector<GameCore::Definition::Technology_XP2*, std::__1::allocator<GameCore::Definition::Technology_XP2*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x230a650";
}
// XP2 pending 0x230a6a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::push_back(GameCore::Definition::Technology_XP2 * value) {
    /* XP2 assembly
    0x230a6a0: push   r14
    0x230a6a2: push   rbx
    0x230a6a3: push   rax
    0x230a6a4: mov    rbx,rdi
    0x230a6a7: mov    QWORD PTR [rsp],rsi
    0x230a6ab: test   rsi,rsi
    0x230a6ae: je     230a6f8
    0x230a6b0: mov    rax,QWORD PTR [rbx+0x8]
    0x230a6b4: cmp    rax,QWORD PTR [rbx+0x10]
    0x230a6b8: jae    230a6c8
    0x230a6ba: mov    rcx,QWORD PTR [rsp]
    0x230a6be: mov    QWORD PTR [rax],rcx
    0x230a6c1: add    QWORD PTR [rbx+0x8],0x8
    0x230a6c6: jmp    230a6d3
    0x230a6c8: mov    rsi,rsp
    0x230a6cb: mov    rdi,rbx
    0x230a6ce: call   1eda2b0 <void std::__1::vector<GameCore::Definition::Technology_XP2*, std::__1::allocator<GameCore::Definition::Technology_XP2*> >::__emplace_back_slow_path<GameCore::Definition::Technology_XP2*&>(GameCore::Definition::Technology_XP2*&)@plt>
    0x230a6d3: mov    rdi,QWORD PTR [rbx+0x18]
    0x230a6d7: mov    rsi,QWORD PTR [rbx+0x20]
    0x230a6db: lea    rbx,[rbx+0x18]
    0x230a6df: mov    r14,rsp
    0x230a6e2: mov    rdx,r14
    0x230a6e5: call   1e3f2a0 <std::__1::__wrap_iter<GameCore::Definition::Technology_XP2**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Technology_XP2**>, GameCore::Definition::Technology_XP2*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::push_back(GameCore::Definition::Technology_XP2*)::{lambda(GameCore::Definition::Technology_XP2 const*, GameCore::Definition::Technology_XP2 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Technology_XP2**>, std::__1::__wrap_iter<GameCore::Definition::Technology_XP2**>, GameCore::Definition::Technology_XP2* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::push_back(GameCore::Definition::Technology_XP2*)::{lambda(GameCore::Definition::Technology_XP2 const*, GameCore::Definition::Technology_XP2 const*)#1})@plt>
    0x230a6ea: mov    rdi,rbx
    0x230a6ed: mov    rsi,rax
    0x230a6f0: mov    rdx,r14
    0x230a6f3: call   1f84450 <std::__1::__wrap_iter<GameCore::Definition::Technology_XP2**> std::__1::vector<GameCore::Definition::Technology_XP2*, std::__1::allocator<GameCore::Definition::Technology_XP2*> >::emplace<GameCore::Definition::Technology_XP2*&>(std::__1::__wrap_iter<GameCore::Definition::Technology_XP2* const*>, GameCore::Definition::Technology_XP2*&)@plt>
    0x230a6f8: add    rsp,0x8
    0x230a6fc: pop    rbx
    0x230a6fd: pop    r14
    0x230a6ff: ret
    */
    throw "TODO: reconstruct 0x230a6a0";
}
// XP2 pending 0x231e8a0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::begin() {
    /* XP2 assembly
    0x231e8a0: mov    rax,QWORD PTR [rdi]
    0x231e8a3: ret
    */
    throw "TODO: reconstruct 0x231e8a0";
}
// XP2 pending 0x231e8b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::end() {
    /* XP2 assembly
    0x231e8b0: mov    rax,QWORD PTR [rdi+0x8]
    0x231e8b4: ret
    */
    throw "TODO: reconstruct 0x231e8b0";
}
// XP2 pending 0x230a690
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology_XP2>::size() const {
    /* XP2 assembly
    0x230a690: mov    rax,QWORD PTR [rdi+0x8]
    0x230a694: sub    rax,QWORD PTR [rdi]
    0x230a697: shr    rax,0x3
    0x230a69b: ret
    */
    throw "TODO: reconstruct 0x230a690";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>
// XP2 pending 0x22475c0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22475c0: xorps  xmm0,xmm0
    0x22475c3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22475c7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22475cb: movups XMMWORD PTR [rdi],xmm0
    0x22475ce: ret
    */
    throw "TODO: reconstruct 0x22475c0";
}
// XP2 pending 0x2247c90
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247c90: push   rbx
    0x2247c91: mov    rbx,rdi
    0x2247c94: call   1fa01c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::clear()@plt>
    0x2247c99: lea    rdi,[rbx+0x18]
    0x2247c9d: call   1e3f5b0 <std::__1::__vector_base<GameCore::Definition::Terrain*, std::__1::allocator<GameCore::Definition::Terrain*> >::~__vector_base()@plt>
    0x2247ca2: mov    rdi,rbx
    0x2247ca5: pop    rbx
    0x2247ca6: jmp    1e3f5b0 <std::__1::__vector_base<GameCore::Definition::Terrain*, std::__1::allocator<GameCore::Definition::Terrain*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247c90";
}
// XP2 pending 0x22a57d0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::clear() {
    /* XP2 assembly
    0x22a57d0: push   r15
    0x22a57d2: push   r14
    0x22a57d4: push   rbx
    0x22a57d5: mov    r14,rdi
    0x22a57d8: mov    rbx,QWORD PTR [r14]
    0x22a57db: mov    r15,QWORD PTR [r14+0x8]
    0x22a57df: cmp    rbx,r15
    0x22a57e2: je     22a5807
    0x22a57e4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a57f0: mov    rdi,QWORD PTR [rbx]
    0x22a57f3: test   rdi,rdi
    0x22a57f6: je     22a57fe
    0x22a57f8: mov    rax,QWORD PTR [rdi]
    0x22a57fb: call   QWORD PTR [rax+0x8]
    0x22a57fe: add    rbx,0x8
    0x22a5802: cmp    r15,rbx
    0x22a5805: jne    22a57f0
    0x22a5807: mov    rax,QWORD PTR [r14]
    0x22a580a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a580e: mov    QWORD PTR [r14+0x8],rax
    0x22a5812: mov    QWORD PTR [r14+0x20],rcx
    0x22a5816: pop    rbx
    0x22a5817: pop    r14
    0x22a5819: pop    r15
    0x22a581b: ret
    */
    throw "TODO: reconstruct 0x22a57d0";
}
// XP2 pending 0x230b480
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::reserve(uint32_t count) {
    /* XP2 assembly
    0x230b480: push   r14
    0x230b482: push   rbx
    0x230b483: push   rax
    0x230b484: mov    rbx,rdi
    0x230b487: mov    r14d,esi
    0x230b48a: mov    rsi,r14
    0x230b48d: call   1e45cd0 <std::__1::vector<GameCore::Definition::Terrain*, std::__1::allocator<GameCore::Definition::Terrain*> >::reserve(unsigned long)@plt>
    0x230b492: add    rbx,0x18
    0x230b496: mov    rdi,rbx
    0x230b499: mov    rsi,r14
    0x230b49c: add    rsp,0x8
    0x230b4a0: pop    rbx
    0x230b4a1: pop    r14
    0x230b4a3: jmp    1e45cd0 <std::__1::vector<GameCore::Definition::Terrain*, std::__1::allocator<GameCore::Definition::Terrain*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x230b480";
}
// XP2 pending 0x230b4c0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::push_back(GameCore::Definition::Terrain * value) {
    /* XP2 assembly
    0x230b4c0: push   r14
    0x230b4c2: push   rbx
    0x230b4c3: push   rax
    0x230b4c4: mov    rbx,rdi
    0x230b4c7: mov    QWORD PTR [rsp],rsi
    0x230b4cb: test   rsi,rsi
    0x230b4ce: je     230b518
    0x230b4d0: mov    rax,QWORD PTR [rbx+0x8]
    0x230b4d4: cmp    rax,QWORD PTR [rbx+0x10]
    0x230b4d8: jae    230b4e8
    0x230b4da: mov    rcx,QWORD PTR [rsp]
    0x230b4de: mov    QWORD PTR [rax],rcx
    0x230b4e1: add    QWORD PTR [rbx+0x8],0x8
    0x230b4e6: jmp    230b4f3
    0x230b4e8: mov    rsi,rsp
    0x230b4eb: mov    rdi,rbx
    0x230b4ee: call   1f9e820 <void std::__1::vector<GameCore::Definition::Terrain*, std::__1::allocator<GameCore::Definition::Terrain*> >::__emplace_back_slow_path<GameCore::Definition::Terrain*&>(GameCore::Definition::Terrain*&)@plt>
    0x230b4f3: mov    rdi,QWORD PTR [rbx+0x18]
    0x230b4f7: mov    rsi,QWORD PTR [rbx+0x20]
    0x230b4fb: lea    rbx,[rbx+0x18]
    0x230b4ff: mov    r14,rsp
    0x230b502: mov    rdx,r14
    0x230b505: call   1f10d70 <std::__1::__wrap_iter<GameCore::Definition::Terrain**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Terrain**>, GameCore::Definition::Terrain*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::push_back(GameCore::Definition::Terrain*)::{lambda(GameCore::Definition::Terrain const*, GameCore::Definition::Terrain const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Terrain**>, std::__1::__wrap_iter<GameCore::Definition::Terrain**>, GameCore::Definition::Terrain* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::push_back(GameCore::Definition::Terrain*)::{lambda(GameCore::Definition::Terrain const*, GameCore::Definition::Terrain const*)#1})@plt>
    0x230b50a: mov    rdi,rbx
    0x230b50d: mov    rsi,rax
    0x230b510: mov    rdx,r14
    0x230b513: call   1ed1bf0 <std::__1::__wrap_iter<GameCore::Definition::Terrain**> std::__1::vector<GameCore::Definition::Terrain*, std::__1::allocator<GameCore::Definition::Terrain*> >::emplace<GameCore::Definition::Terrain*&>(std::__1::__wrap_iter<GameCore::Definition::Terrain* const*>, GameCore::Definition::Terrain*&)@plt>
    0x230b518: add    rsp,0x8
    0x230b51c: pop    rbx
    0x230b51d: pop    r14
    0x230b51f: ret
    */
    throw "TODO: reconstruct 0x230b4c0";
}
// XP2 pending 0x231e960
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::begin() {
    /* XP2 assembly
    0x231e960: mov    rax,QWORD PTR [rdi]
    0x231e963: ret
    */
    throw "TODO: reconstruct 0x231e960";
}
// XP2 pending 0x20e3210
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::begin() const {
    /* XP2 assembly
    0x20e3210: mov    rax,QWORD PTR [rdi]
    0x20e3213: ret
    */
    throw "TODO: reconstruct 0x20e3210";
}
// XP2 pending 0x231e970
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::end() {
    /* XP2 assembly
    0x231e970: mov    rax,QWORD PTR [rdi+0x8]
    0x231e974: ret
    */
    throw "TODO: reconstruct 0x231e970";
}
// XP2 pending 0x20e3220
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::end() const {
    /* XP2 assembly
    0x20e3220: mov    rax,QWORD PTR [rdi+0x8]
    0x20e3224: ret
    */
    throw "TODO: reconstruct 0x20e3220";
}
// XP2 pending 0x2282160
const GameCore::Definition::Terrain * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2282160: push   rbp
    0x2282161: push   r15
    0x2282163: push   r14
    0x2282165: push   rbx
    0x2282166: push   rax
    0x2282167: mov    r15d,esi
    0x228216a: mov    rbx,QWORD PTR [rdi]
    0x228216d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2282171: xor    r14d,r14d
    0x2282174: cmp    rbx,rbp
    0x2282177: je     228219b
    0x2282179: nop    DWORD PTR [rax+0x0]
    0x2282180: mov    rdi,QWORD PTR [rbx]
    0x2282183: call   1faae80 <GameCore::Definition::Terrain::GetDatabaseRowId() const@plt>
    0x2282188: cmp    eax,r15d
    0x228218b: je     2282198
    0x228218d: add    rbx,0x8
    0x2282191: cmp    rbp,rbx
    0x2282194: jne    2282180
    0x2282196: jmp    228219b
    0x2282198: mov    r14,QWORD PTR [rbx]
    0x228219b: mov    rax,r14
    0x228219e: add    rsp,0x8
    0x22821a2: pop    rbx
    0x22821a3: pop    r14
    0x22821a5: pop    r15
    0x22821a7: pop    rbp
    0x22821a8: ret
    */
    throw "TODO: reconstruct 0x2282160";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>
// XP2 pending 0x22475e0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22475e0: xorps  xmm0,xmm0
    0x22475e3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22475e7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22475eb: movups XMMWORD PTR [rdi],xmm0
    0x22475ee: ret
    */
    throw "TODO: reconstruct 0x22475e0";
}
// XP2 pending 0x2247c50
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247c50: push   rbx
    0x2247c51: mov    rbx,rdi
    0x2247c54: call   1eed880 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::clear()@plt>
    0x2247c59: lea    rdi,[rbx+0x18]
    0x2247c5d: call   1e4e400 <std::__1::__vector_base<GameCore::Definition::TerrainClass*, std::__1::allocator<GameCore::Definition::TerrainClass*> >::~__vector_base()@plt>
    0x2247c62: mov    rdi,rbx
    0x2247c65: pop    rbx
    0x2247c66: jmp    1e4e400 <std::__1::__vector_base<GameCore::Definition::TerrainClass*, std::__1::allocator<GameCore::Definition::TerrainClass*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247c50";
}
// XP2 pending 0x22a58b0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::clear() {
    /* XP2 assembly
    0x22a58b0: push   r15
    0x22a58b2: push   r14
    0x22a58b4: push   rbx
    0x22a58b5: mov    r14,rdi
    0x22a58b8: mov    rbx,QWORD PTR [r14]
    0x22a58bb: mov    r15,QWORD PTR [r14+0x8]
    0x22a58bf: cmp    rbx,r15
    0x22a58c2: je     22a58e7
    0x22a58c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a58d0: mov    rdi,QWORD PTR [rbx]
    0x22a58d3: test   rdi,rdi
    0x22a58d6: je     22a58de
    0x22a58d8: mov    rax,QWORD PTR [rdi]
    0x22a58db: call   QWORD PTR [rax+0x8]
    0x22a58de: add    rbx,0x8
    0x22a58e2: cmp    r15,rbx
    0x22a58e5: jne    22a58d0
    0x22a58e7: mov    rax,QWORD PTR [r14]
    0x22a58ea: mov    rcx,QWORD PTR [r14+0x18]
    0x22a58ee: mov    QWORD PTR [r14+0x8],rax
    0x22a58f2: mov    QWORD PTR [r14+0x20],rcx
    0x22a58f6: pop    rbx
    0x22a58f7: pop    r14
    0x22a58f9: pop    r15
    0x22a58fb: ret
    */
    throw "TODO: reconstruct 0x22a58b0";
}
// XP2 pending 0x230bf90
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::reserve(uint32_t count) {
    /* XP2 assembly
    0x230bf90: push   r14
    0x230bf92: push   rbx
    0x230bf93: push   rax
    0x230bf94: mov    rbx,rdi
    0x230bf97: mov    r14d,esi
    0x230bf9a: mov    rsi,r14
    0x230bf9d: call   1e98a10 <std::__1::vector<GameCore::Definition::TerrainClass*, std::__1::allocator<GameCore::Definition::TerrainClass*> >::reserve(unsigned long)@plt>
    0x230bfa2: add    rbx,0x18
    0x230bfa6: mov    rdi,rbx
    0x230bfa9: mov    rsi,r14
    0x230bfac: add    rsp,0x8
    0x230bfb0: pop    rbx
    0x230bfb1: pop    r14
    0x230bfb3: jmp    1e98a10 <std::__1::vector<GameCore::Definition::TerrainClass*, std::__1::allocator<GameCore::Definition::TerrainClass*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x230bf90";
}
// XP2 pending 0x230bfe0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::push_back(GameCore::Definition::TerrainClass * value) {
    /* XP2 assembly
    0x230bfe0: push   r14
    0x230bfe2: push   rbx
    0x230bfe3: push   rax
    0x230bfe4: mov    rbx,rdi
    0x230bfe7: mov    QWORD PTR [rsp],rsi
    0x230bfeb: test   rsi,rsi
    0x230bfee: je     230c038
    0x230bff0: mov    rax,QWORD PTR [rbx+0x8]
    0x230bff4: cmp    rax,QWORD PTR [rbx+0x10]
    0x230bff8: jae    230c008
    0x230bffa: mov    rcx,QWORD PTR [rsp]
    0x230bffe: mov    QWORD PTR [rax],rcx
    0x230c001: add    QWORD PTR [rbx+0x8],0x8
    0x230c006: jmp    230c013
    0x230c008: mov    rsi,rsp
    0x230c00b: mov    rdi,rbx
    0x230c00e: call   1e92f30 <void std::__1::vector<GameCore::Definition::TerrainClass*, std::__1::allocator<GameCore::Definition::TerrainClass*> >::__emplace_back_slow_path<GameCore::Definition::TerrainClass*&>(GameCore::Definition::TerrainClass*&)@plt>
    0x230c013: mov    rdi,QWORD PTR [rbx+0x18]
    0x230c017: mov    rsi,QWORD PTR [rbx+0x20]
    0x230c01b: lea    rbx,[rbx+0x18]
    0x230c01f: mov    r14,rsp
    0x230c022: mov    rdx,r14
    0x230c025: call   1fb7500 <std::__1::__wrap_iter<GameCore::Definition::TerrainClass**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::TerrainClass**>, GameCore::Definition::TerrainClass*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::push_back(GameCore::Definition::TerrainClass*)::{lambda(GameCore::Definition::TerrainClass const*, GameCore::Definition::TerrainClass const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::TerrainClass**>, std::__1::__wrap_iter<GameCore::Definition::TerrainClass**>, GameCore::Definition::TerrainClass* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::push_back(GameCore::Definition::TerrainClass*)::{lambda(GameCore::Definition::TerrainClass const*, GameCore::Definition::TerrainClass const*)#1})@plt>
    0x230c02a: mov    rdi,rbx
    0x230c02d: mov    rsi,rax
    0x230c030: mov    rdx,r14
    0x230c033: call   1f43c50 <std::__1::__wrap_iter<GameCore::Definition::TerrainClass**> std::__1::vector<GameCore::Definition::TerrainClass*, std::__1::allocator<GameCore::Definition::TerrainClass*> >::emplace<GameCore::Definition::TerrainClass*&>(std::__1::__wrap_iter<GameCore::Definition::TerrainClass* const*>, GameCore::Definition::TerrainClass*&)@plt>
    0x230c038: add    rsp,0x8
    0x230c03c: pop    rbx
    0x230c03d: pop    r14
    0x230c03f: ret
    */
    throw "TODO: reconstruct 0x230bfe0";
}
// XP2 pending 0x231e9e0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::begin() {
    /* XP2 assembly
    0x231e9e0: mov    rax,QWORD PTR [rdi]
    0x231e9e3: ret
    */
    throw "TODO: reconstruct 0x231e9e0";
}
// XP2 pending 0x254bec0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::begin() const {
    /* XP2 assembly
    0x254bec0: mov    rax,QWORD PTR [rdi]
    0x254bec3: ret
    */
    throw "TODO: reconstruct 0x254bec0";
}
// XP2 pending 0x231e9f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::end() {
    /* XP2 assembly
    0x231e9f0: mov    rax,QWORD PTR [rdi+0x8]
    0x231e9f4: ret
    */
    throw "TODO: reconstruct 0x231e9f0";
}
// XP2 pending 0x254bed0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::end() const {
    /* XP2 assembly
    0x254bed0: mov    rax,QWORD PTR [rdi+0x8]
    0x254bed4: ret
    */
    throw "TODO: reconstruct 0x254bed0";
}
// XP2 pending 0x2322c00
const GameCore::Definition::TerrainClass * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2322c00: push   rbp
    0x2322c01: push   r15
    0x2322c03: push   r14
    0x2322c05: push   rbx
    0x2322c06: push   rax
    0x2322c07: mov    r15d,esi
    0x2322c0a: mov    rbx,QWORD PTR [rdi]
    0x2322c0d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2322c11: xor    r14d,r14d
    0x2322c14: cmp    rbx,rbp
    0x2322c17: je     2322c3b
    0x2322c19: nop    DWORD PTR [rax+0x0]
    0x2322c20: mov    rdi,QWORD PTR [rbx]
    0x2322c23: call   1ebd590 <GameCore::Definition::TerrainClass::GetDatabaseRowId() const@plt>
    0x2322c28: cmp    eax,r15d
    0x2322c2b: je     2322c38
    0x2322c2d: add    rbx,0x8
    0x2322c31: cmp    rbp,rbx
    0x2322c34: jne    2322c20
    0x2322c36: jmp    2322c3b
    0x2322c38: mov    r14,QWORD PTR [rbx]
    0x2322c3b: mov    rax,r14
    0x2322c3e: add    rsp,0x8
    0x2322c42: pop    rbx
    0x2322c43: pop    r14
    0x2322c45: pop    r15
    0x2322c47: pop    rbp
    0x2322c48: ret
    */
    throw "TODO: reconstruct 0x2322c00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>
// XP2 pending 0x22475f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22475f0: xorps  xmm0,xmm0
    0x22475f3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22475f7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22475fb: movups XMMWORD PTR [rdi],xmm0
    0x22475fe: ret
    */
    throw "TODO: reconstruct 0x22475f0";
}
// XP2 pending 0x2247c30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247c30: push   rbx
    0x2247c31: mov    rbx,rdi
    0x2247c34: call   1dfeb80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::clear()@plt>
    0x2247c39: lea    rdi,[rbx+0x18]
    0x2247c3d: call   1e13f80 <std::__1::__vector_base<GameCore::Definition::Trait*, std::__1::allocator<GameCore::Definition::Trait*> >::~__vector_base()@plt>
    0x2247c42: mov    rdi,rbx
    0x2247c45: pop    rbx
    0x2247c46: jmp    1e13f80 <std::__1::__vector_base<GameCore::Definition::Trait*, std::__1::allocator<GameCore::Definition::Trait*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247c30";
}
// XP2 pending 0x22a5920
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::clear() {
    /* XP2 assembly
    0x22a5920: push   r15
    0x22a5922: push   r14
    0x22a5924: push   rbx
    0x22a5925: mov    r14,rdi
    0x22a5928: mov    rbx,QWORD PTR [r14]
    0x22a592b: mov    r15,QWORD PTR [r14+0x8]
    0x22a592f: cmp    rbx,r15
    0x22a5932: je     22a5957
    0x22a5934: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5940: mov    rdi,QWORD PTR [rbx]
    0x22a5943: test   rdi,rdi
    0x22a5946: je     22a594e
    0x22a5948: mov    rax,QWORD PTR [rdi]
    0x22a594b: call   QWORD PTR [rax+0x8]
    0x22a594e: add    rbx,0x8
    0x22a5952: cmp    r15,rbx
    0x22a5955: jne    22a5940
    0x22a5957: mov    rax,QWORD PTR [r14]
    0x22a595a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a595e: mov    QWORD PTR [r14+0x8],rax
    0x22a5962: mov    QWORD PTR [r14+0x20],rcx
    0x22a5966: pop    rbx
    0x22a5967: pop    r14
    0x22a5969: pop    r15
    0x22a596b: ret
    */
    throw "TODO: reconstruct 0x22a5920";
}
// XP2 pending 0x230c7c0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::reserve(uint32_t count) {
    /* XP2 assembly
    0x230c7c0: push   r14
    0x230c7c2: push   rbx
    0x230c7c3: push   rax
    0x230c7c4: mov    rbx,rdi
    0x230c7c7: mov    r14d,esi
    0x230c7ca: mov    rsi,r14
    0x230c7cd: call   1e35410 <std::__1::vector<GameCore::Definition::Trait*, std::__1::allocator<GameCore::Definition::Trait*> >::reserve(unsigned long)@plt>
    0x230c7d2: add    rbx,0x18
    0x230c7d6: mov    rdi,rbx
    0x230c7d9: mov    rsi,r14
    0x230c7dc: add    rsp,0x8
    0x230c7e0: pop    rbx
    0x230c7e1: pop    r14
    0x230c7e3: jmp    1e35410 <std::__1::vector<GameCore::Definition::Trait*, std::__1::allocator<GameCore::Definition::Trait*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x230c7c0";
}
// XP2 pending 0x230c810
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::push_back(GameCore::Definition::Trait * value) {
    /* XP2 assembly
    0x230c810: push   r14
    0x230c812: push   rbx
    0x230c813: push   rax
    0x230c814: mov    rbx,rdi
    0x230c817: mov    QWORD PTR [rsp],rsi
    0x230c81b: test   rsi,rsi
    0x230c81e: je     230c868
    0x230c820: mov    rax,QWORD PTR [rbx+0x8]
    0x230c824: cmp    rax,QWORD PTR [rbx+0x10]
    0x230c828: jae    230c838
    0x230c82a: mov    rcx,QWORD PTR [rsp]
    0x230c82e: mov    QWORD PTR [rax],rcx
    0x230c831: add    QWORD PTR [rbx+0x8],0x8
    0x230c836: jmp    230c843
    0x230c838: mov    rsi,rsp
    0x230c83b: mov    rdi,rbx
    0x230c83e: call   1e5db40 <void std::__1::vector<GameCore::Definition::Trait*, std::__1::allocator<GameCore::Definition::Trait*> >::__emplace_back_slow_path<GameCore::Definition::Trait*&>(GameCore::Definition::Trait*&)@plt>
    0x230c843: mov    rdi,QWORD PTR [rbx+0x18]
    0x230c847: mov    rsi,QWORD PTR [rbx+0x20]
    0x230c84b: lea    rbx,[rbx+0x18]
    0x230c84f: mov    r14,rsp
    0x230c852: mov    rdx,r14
    0x230c855: call   1eb7250 <std::__1::__wrap_iter<GameCore::Definition::Trait**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Trait**>, GameCore::Definition::Trait*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::push_back(GameCore::Definition::Trait*)::{lambda(GameCore::Definition::Trait const*, GameCore::Definition::Trait const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Trait**>, std::__1::__wrap_iter<GameCore::Definition::Trait**>, GameCore::Definition::Trait* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::push_back(GameCore::Definition::Trait*)::{lambda(GameCore::Definition::Trait const*, GameCore::Definition::Trait const*)#1})@plt>
    0x230c85a: mov    rdi,rbx
    0x230c85d: mov    rsi,rax
    0x230c860: mov    rdx,r14
    0x230c863: call   1eb38e0 <std::__1::__wrap_iter<GameCore::Definition::Trait**> std::__1::vector<GameCore::Definition::Trait*, std::__1::allocator<GameCore::Definition::Trait*> >::emplace<GameCore::Definition::Trait*&>(std::__1::__wrap_iter<GameCore::Definition::Trait* const*>, GameCore::Definition::Trait*&)@plt>
    0x230c868: add    rsp,0x8
    0x230c86c: pop    rbx
    0x230c86d: pop    r14
    0x230c86f: ret
    */
    throw "TODO: reconstruct 0x230c810";
}
// XP2 pending 0x231ea40
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::begin() {
    /* XP2 assembly
    0x231ea40: mov    rax,QWORD PTR [rdi]
    0x231ea43: ret
    */
    throw "TODO: reconstruct 0x231ea40";
}
// XP2 pending 0x231ea50
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::end() {
    /* XP2 assembly
    0x231ea50: mov    rax,QWORD PTR [rdi+0x8]
    0x231ea54: ret
    */
    throw "TODO: reconstruct 0x231ea50";
}
// XP2 pending 0x2282970
const GameCore::Definition::Trait * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2282970: push   rbp
    0x2282971: push   r15
    0x2282973: push   r14
    0x2282975: push   rbx
    0x2282976: push   rax
    0x2282977: mov    r15d,esi
    0x228297a: mov    rbx,QWORD PTR [rdi]
    0x228297d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2282981: xor    r14d,r14d
    0x2282984: cmp    rbx,rbp
    0x2282987: je     22829ab
    0x2282989: nop    DWORD PTR [rax+0x0]
    0x2282990: mov    rdi,QWORD PTR [rbx]
    0x2282993: call   1e5e7c0 <GameCore::Definition::Trait::GetDatabaseRowId() const@plt>
    0x2282998: cmp    eax,r15d
    0x228299b: je     22829a8
    0x228299d: add    rbx,0x8
    0x22829a1: cmp    rbp,rbx
    0x22829a4: jne    2282990
    0x22829a6: jmp    22829ab
    0x22829a8: mov    r14,QWORD PTR [rbx]
    0x22829ab: mov    rax,r14
    0x22829ae: add    rsp,0x8
    0x22829b2: pop    rbx
    0x22829b3: pop    r14
    0x22829b5: pop    r15
    0x22829b7: pop    rbp
    0x22829b8: ret
    */
    throw "TODO: reconstruct 0x2282970";
}
// XP2 pending 0x230c800
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Trait>::size() const {
    /* XP2 assembly
    0x230c800: mov    rax,QWORD PTR [rdi+0x8]
    0x230c804: sub    rax,QWORD PTR [rdi]
    0x230c807: shr    rax,0x3
    0x230c80b: ret
    */
    throw "TODO: reconstruct 0x230c800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>
// XP2 pending 0x2247610
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247610: xorps  xmm0,xmm0
    0x2247613: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247617: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224761b: movups XMMWORD PTR [rdi],xmm0
    0x224761e: ret
    */
    throw "TODO: reconstruct 0x2247610";
}
// XP2 pending 0x2247bf0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247bf0: push   rbx
    0x2247bf1: mov    rbx,rdi
    0x2247bf4: call   1e0ceb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::clear()@plt>
    0x2247bf9: lea    rdi,[rbx+0x18]
    0x2247bfd: call   1e967d0 <std::__1::__vector_base<GameCore::Definition::TriggeredBehaviorTree*, std::__1::allocator<GameCore::Definition::TriggeredBehaviorTree*> >::~__vector_base()@plt>
    0x2247c02: mov    rdi,rbx
    0x2247c05: pop    rbx
    0x2247c06: jmp    1e967d0 <std::__1::__vector_base<GameCore::Definition::TriggeredBehaviorTree*, std::__1::allocator<GameCore::Definition::TriggeredBehaviorTree*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247bf0";
}
// XP2 pending 0x22a5a00
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::clear() {
    /* XP2 assembly
    0x22a5a00: push   r15
    0x22a5a02: push   r14
    0x22a5a04: push   rbx
    0x22a5a05: mov    r14,rdi
    0x22a5a08: mov    rbx,QWORD PTR [r14]
    0x22a5a0b: mov    r15,QWORD PTR [r14+0x8]
    0x22a5a0f: cmp    rbx,r15
    0x22a5a12: je     22a5a37
    0x22a5a14: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5a20: mov    rdi,QWORD PTR [rbx]
    0x22a5a23: test   rdi,rdi
    0x22a5a26: je     22a5a2e
    0x22a5a28: mov    rax,QWORD PTR [rdi]
    0x22a5a2b: call   QWORD PTR [rax+0x8]
    0x22a5a2e: add    rbx,0x8
    0x22a5a32: cmp    r15,rbx
    0x22a5a35: jne    22a5a20
    0x22a5a37: mov    rax,QWORD PTR [r14]
    0x22a5a3a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a5a3e: mov    QWORD PTR [r14+0x8],rax
    0x22a5a42: mov    QWORD PTR [r14+0x20],rcx
    0x22a5a46: pop    rbx
    0x22a5a47: pop    r14
    0x22a5a49: pop    r15
    0x22a5a4b: ret
    */
    throw "TODO: reconstruct 0x22a5a00";
}
// XP2 pending 0x230d2f0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::reserve(uint32_t count) {
    /* XP2 assembly
    0x230d2f0: push   r14
    0x230d2f2: push   rbx
    0x230d2f3: push   rax
    0x230d2f4: mov    rbx,rdi
    0x230d2f7: mov    r14d,esi
    0x230d2fa: mov    rsi,r14
    0x230d2fd: call   1f69a00 <std::__1::vector<GameCore::Definition::TriggeredBehaviorTree*, std::__1::allocator<GameCore::Definition::TriggeredBehaviorTree*> >::reserve(unsigned long)@plt>
    0x230d302: add    rbx,0x18
    0x230d306: mov    rdi,rbx
    0x230d309: mov    rsi,r14
    0x230d30c: add    rsp,0x8
    0x230d310: pop    rbx
    0x230d311: pop    r14
    0x230d313: jmp    1f69a00 <std::__1::vector<GameCore::Definition::TriggeredBehaviorTree*, std::__1::allocator<GameCore::Definition::TriggeredBehaviorTree*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x230d2f0";
}
// XP2 pending 0x230d340
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::push_back(GameCore::Definition::TriggeredBehaviorTree * value) {
    /* XP2 assembly
    0x230d340: push   r14
    0x230d342: push   rbx
    0x230d343: push   rax
    0x230d344: mov    rbx,rdi
    0x230d347: mov    QWORD PTR [rsp],rsi
    0x230d34b: test   rsi,rsi
    0x230d34e: je     230d398
    0x230d350: mov    rax,QWORD PTR [rbx+0x8]
    0x230d354: cmp    rax,QWORD PTR [rbx+0x10]
    0x230d358: jae    230d368
    0x230d35a: mov    rcx,QWORD PTR [rsp]
    0x230d35e: mov    QWORD PTR [rax],rcx
    0x230d361: add    QWORD PTR [rbx+0x8],0x8
    0x230d366: jmp    230d373
    0x230d368: mov    rsi,rsp
    0x230d36b: mov    rdi,rbx
    0x230d36e: call   1eb8400 <void std::__1::vector<GameCore::Definition::TriggeredBehaviorTree*, std::__1::allocator<GameCore::Definition::TriggeredBehaviorTree*> >::__emplace_back_slow_path<GameCore::Definition::TriggeredBehaviorTree*&>(GameCore::Definition::TriggeredBehaviorTree*&)@plt>
    0x230d373: mov    rdi,QWORD PTR [rbx+0x18]
    0x230d377: mov    rsi,QWORD PTR [rbx+0x20]
    0x230d37b: lea    rbx,[rbx+0x18]
    0x230d37f: mov    r14,rsp
    0x230d382: mov    rdx,r14
    0x230d385: call   1f56470 <std::__1::__wrap_iter<GameCore::Definition::TriggeredBehaviorTree**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::TriggeredBehaviorTree**>, GameCore::Definition::TriggeredBehaviorTree*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::push_back(GameCore::Definition::TriggeredBehaviorTree*)::{lambda(GameCore::Definition::TriggeredBehaviorTree const*, GameCore::Definition::TriggeredBehaviorTree const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::TriggeredBehaviorTree**>, std::__1::__wrap_iter<GameCore::Definition::TriggeredBehaviorTree**>, GameCore::Definition::TriggeredBehaviorTree* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::push_back(GameCore::Definition::TriggeredBehaviorTree*)::{lambda(GameCore::Definition::TriggeredBehaviorTree const*, GameCore::Definition::TriggeredBehaviorTree const*)#1})@plt>
    0x230d38a: mov    rdi,rbx
    0x230d38d: mov    rsi,rax
    0x230d390: mov    rdx,r14
    0x230d393: call   1f8a830 <std::__1::__wrap_iter<GameCore::Definition::TriggeredBehaviorTree**> std::__1::vector<GameCore::Definition::TriggeredBehaviorTree*, std::__1::allocator<GameCore::Definition::TriggeredBehaviorTree*> >::emplace<GameCore::Definition::TriggeredBehaviorTree*&>(std::__1::__wrap_iter<GameCore::Definition::TriggeredBehaviorTree* const*>, GameCore::Definition::TriggeredBehaviorTree*&)@plt>
    0x230d398: add    rsp,0x8
    0x230d39c: pop    rbx
    0x230d39d: pop    r14
    0x230d39f: ret
    */
    throw "TODO: reconstruct 0x230d340";
}
// XP2 pending 0x231ead0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::begin() {
    /* XP2 assembly
    0x231ead0: mov    rax,QWORD PTR [rdi]
    0x231ead3: ret
    */
    throw "TODO: reconstruct 0x231ead0";
}
// XP2 pending 0x231eae0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::end() {
    /* XP2 assembly
    0x231eae0: mov    rax,QWORD PTR [rdi+0x8]
    0x231eae4: ret
    */
    throw "TODO: reconstruct 0x231eae0";
}
// XP2 pending 0x21120f0
const GameCore::Definition::TriggeredBehaviorTree * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x21120f0: push   rbp
    0x21120f1: push   r15
    0x21120f3: push   r14
    0x21120f5: push   rbx
    0x21120f6: push   rax
    0x21120f7: mov    r15d,esi
    0x21120fa: mov    rbx,QWORD PTR [rdi]
    0x21120fd: mov    rbp,QWORD PTR [rdi+0x8]
    0x2112101: xor    r14d,r14d
    0x2112104: cmp    rbx,rbp
    0x2112107: je     211212b
    0x2112109: nop    DWORD PTR [rax+0x0]
    0x2112110: mov    rdi,QWORD PTR [rbx]
    0x2112113: call   1f32780 <GameCore::Definition::TriggeredBehaviorTree::GetDatabaseRowId() const@plt>
    0x2112118: cmp    eax,r15d
    0x211211b: je     2112128
    0x211211d: add    rbx,0x8
    0x2112121: cmp    rbp,rbx
    0x2112124: jne    2112110
    0x2112126: jmp    211212b
    0x2112128: mov    r14,QWORD PTR [rbx]
    0x211212b: mov    rax,r14
    0x211212e: add    rsp,0x8
    0x2112132: pop    rbx
    0x2112133: pop    r14
    0x2112135: pop    r15
    0x2112137: pop    rbp
    0x2112138: ret
    */
    throw "TODO: reconstruct 0x21120f0";
}
// XP2 pending 0x230d330
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>::size() const {
    /* XP2 assembly
    0x230d330: mov    rax,QWORD PTR [rdi+0x8]
    0x230d334: sub    rax,QWORD PTR [rdi]
    0x230d337: shr    rax,0x3
    0x230d33b: ret
    */
    throw "TODO: reconstruct 0x230d330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>
// XP2 pending 0x2247630
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247630: xorps  xmm0,xmm0
    0x2247633: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247637: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224763b: movups XMMWORD PTR [rdi],xmm0
    0x224763e: ret
    */
    throw "TODO: reconstruct 0x2247630";
}
// XP2 pending 0x2247bb0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247bb0: push   rbx
    0x2247bb1: mov    rbx,rdi
    0x2247bb4: call   1f2d6c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::clear()@plt>
    0x2247bb9: lea    rdi,[rbx+0x18]
    0x2247bbd: call   1e710f0 <std::__1::__vector_base<GameCore::Definition::TurnSegment*, std::__1::allocator<GameCore::Definition::TurnSegment*> >::~__vector_base()@plt>
    0x2247bc2: mov    rdi,rbx
    0x2247bc5: pop    rbx
    0x2247bc6: jmp    1e710f0 <std::__1::__vector_base<GameCore::Definition::TurnSegment*, std::__1::allocator<GameCore::Definition::TurnSegment*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247bb0";
}
// XP2 pending 0x22a5ae0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::clear() {
    /* XP2 assembly
    0x22a5ae0: push   r15
    0x22a5ae2: push   r14
    0x22a5ae4: push   rbx
    0x22a5ae5: mov    r14,rdi
    0x22a5ae8: mov    rbx,QWORD PTR [r14]
    0x22a5aeb: mov    r15,QWORD PTR [r14+0x8]
    0x22a5aef: cmp    rbx,r15
    0x22a5af2: je     22a5b17
    0x22a5af4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5b00: mov    rdi,QWORD PTR [rbx]
    0x22a5b03: test   rdi,rdi
    0x22a5b06: je     22a5b0e
    0x22a5b08: mov    rax,QWORD PTR [rdi]
    0x22a5b0b: call   QWORD PTR [rax+0x8]
    0x22a5b0e: add    rbx,0x8
    0x22a5b12: cmp    r15,rbx
    0x22a5b15: jne    22a5b00
    0x22a5b17: mov    rax,QWORD PTR [r14]
    0x22a5b1a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a5b1e: mov    QWORD PTR [r14+0x8],rax
    0x22a5b22: mov    QWORD PTR [r14+0x20],rcx
    0x22a5b26: pop    rbx
    0x22a5b27: pop    r14
    0x22a5b29: pop    r15
    0x22a5b2b: ret
    */
    throw "TODO: reconstruct 0x22a5ae0";
}
// XP2 pending 0x230de20
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::reserve(uint32_t count) {
    /* XP2 assembly
    0x230de20: push   r14
    0x230de22: push   rbx
    0x230de23: push   rax
    0x230de24: mov    rbx,rdi
    0x230de27: mov    r14d,esi
    0x230de2a: mov    rsi,r14
    0x230de2d: call   1eb2fd0 <std::__1::vector<GameCore::Definition::TurnSegment*, std::__1::allocator<GameCore::Definition::TurnSegment*> >::reserve(unsigned long)@plt>
    0x230de32: add    rbx,0x18
    0x230de36: mov    rdi,rbx
    0x230de39: mov    rsi,r14
    0x230de3c: add    rsp,0x8
    0x230de40: pop    rbx
    0x230de41: pop    r14
    0x230de43: jmp    1eb2fd0 <std::__1::vector<GameCore::Definition::TurnSegment*, std::__1::allocator<GameCore::Definition::TurnSegment*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x230de20";
}
// XP2 pending 0x230de70
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::push_back(GameCore::Definition::TurnSegment * value) {
    /* XP2 assembly
    0x230de70: push   r14
    0x230de72: push   rbx
    0x230de73: push   rax
    0x230de74: mov    rbx,rdi
    0x230de77: mov    QWORD PTR [rsp],rsi
    0x230de7b: test   rsi,rsi
    0x230de7e: je     230dec8
    0x230de80: mov    rax,QWORD PTR [rbx+0x8]
    0x230de84: cmp    rax,QWORD PTR [rbx+0x10]
    0x230de88: jae    230de98
    0x230de8a: mov    rcx,QWORD PTR [rsp]
    0x230de8e: mov    QWORD PTR [rax],rcx
    0x230de91: add    QWORD PTR [rbx+0x8],0x8
    0x230de96: jmp    230dea3
    0x230de98: mov    rsi,rsp
    0x230de9b: mov    rdi,rbx
    0x230de9e: call   1f05d20 <void std::__1::vector<GameCore::Definition::TurnSegment*, std::__1::allocator<GameCore::Definition::TurnSegment*> >::__emplace_back_slow_path<GameCore::Definition::TurnSegment*&>(GameCore::Definition::TurnSegment*&)@plt>
    0x230dea3: mov    rdi,QWORD PTR [rbx+0x18]
    0x230dea7: mov    rsi,QWORD PTR [rbx+0x20]
    0x230deab: lea    rbx,[rbx+0x18]
    0x230deaf: mov    r14,rsp
    0x230deb2: mov    rdx,r14
    0x230deb5: call   1f3b4b0 <std::__1::__wrap_iter<GameCore::Definition::TurnSegment**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::TurnSegment**>, GameCore::Definition::TurnSegment*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::push_back(GameCore::Definition::TurnSegment*)::{lambda(GameCore::Definition::TurnSegment const*, GameCore::Definition::TurnSegment const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::TurnSegment**>, std::__1::__wrap_iter<GameCore::Definition::TurnSegment**>, GameCore::Definition::TurnSegment* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::push_back(GameCore::Definition::TurnSegment*)::{lambda(GameCore::Definition::TurnSegment const*, GameCore::Definition::TurnSegment const*)#1})@plt>
    0x230deba: mov    rdi,rbx
    0x230debd: mov    rsi,rax
    0x230dec0: mov    rdx,r14
    0x230dec3: call   1f4f250 <std::__1::__wrap_iter<GameCore::Definition::TurnSegment**> std::__1::vector<GameCore::Definition::TurnSegment*, std::__1::allocator<GameCore::Definition::TurnSegment*> >::emplace<GameCore::Definition::TurnSegment*&>(std::__1::__wrap_iter<GameCore::Definition::TurnSegment* const*>, GameCore::Definition::TurnSegment*&)@plt>
    0x230dec8: add    rsp,0x8
    0x230decc: pop    rbx
    0x230decd: pop    r14
    0x230decf: ret
    */
    throw "TODO: reconstruct 0x230de70";
}
// XP2 pending 0x231eb60
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::begin() {
    /* XP2 assembly
    0x231eb60: mov    rax,QWORD PTR [rdi]
    0x231eb63: ret
    */
    throw "TODO: reconstruct 0x231eb60";
}
// XP2 pending 0x231eb70
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::end() {
    /* XP2 assembly
    0x231eb70: mov    rax,QWORD PTR [rdi+0x8]
    0x231eb74: ret
    */
    throw "TODO: reconstruct 0x231eb70";
}
// XP2 pending 0x23237b0
const GameCore::Definition::TurnSegment * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnSegment>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x23237b0: push   rbp
    0x23237b1: push   r15
    0x23237b3: push   r14
    0x23237b5: push   rbx
    0x23237b6: push   rax
    0x23237b7: mov    r15d,esi
    0x23237ba: mov    rbx,QWORD PTR [rdi]
    0x23237bd: mov    rbp,QWORD PTR [rdi+0x8]
    0x23237c1: xor    r14d,r14d
    0x23237c4: cmp    rbx,rbp
    0x23237c7: je     23237eb
    0x23237c9: nop    DWORD PTR [rax+0x0]
    0x23237d0: mov    rdi,QWORD PTR [rbx]
    0x23237d3: call   1ebd710 <GameCore::Definition::TurnSegment::GetDatabaseRowId() const@plt>
    0x23237d8: cmp    eax,r15d
    0x23237db: je     23237e8
    0x23237dd: add    rbx,0x8
    0x23237e1: cmp    rbp,rbx
    0x23237e4: jne    23237d0
    0x23237e6: jmp    23237eb
    0x23237e8: mov    r14,QWORD PTR [rbx]
    0x23237eb: mov    rax,r14
    0x23237ee: add    rsp,0x8
    0x23237f2: pop    rbx
    0x23237f3: pop    r14
    0x23237f5: pop    r15
    0x23237f7: pop    rbp
    0x23237f8: ret
    */
    throw "TODO: reconstruct 0x23237b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>
// XP2 pending 0x2247640
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247640: xorps  xmm0,xmm0
    0x2247643: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247647: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224764b: movups XMMWORD PTR [rdi],xmm0
    0x224764e: ret
    */
    throw "TODO: reconstruct 0x2247640";
}
// XP2 pending 0x2247b90
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247b90: push   rbx
    0x2247b91: mov    rbx,rdi
    0x2247b94: call   1f64f20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::clear()@plt>
    0x2247b99: lea    rdi,[rbx+0x18]
    0x2247b9d: call   1f57770 <std::__1::__vector_base<GameCore::Definition::TurnTimer*, std::__1::allocator<GameCore::Definition::TurnTimer*> >::~__vector_base()@plt>
    0x2247ba2: mov    rdi,rbx
    0x2247ba5: pop    rbx
    0x2247ba6: jmp    1f57770 <std::__1::__vector_base<GameCore::Definition::TurnTimer*, std::__1::allocator<GameCore::Definition::TurnTimer*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247b90";
}
// XP2 pending 0x22a5b50
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::clear() {
    /* XP2 assembly
    0x22a5b50: push   r15
    0x22a5b52: push   r14
    0x22a5b54: push   rbx
    0x22a5b55: mov    r14,rdi
    0x22a5b58: mov    rbx,QWORD PTR [r14]
    0x22a5b5b: mov    r15,QWORD PTR [r14+0x8]
    0x22a5b5f: cmp    rbx,r15
    0x22a5b62: je     22a5b87
    0x22a5b64: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5b70: mov    rdi,QWORD PTR [rbx]
    0x22a5b73: test   rdi,rdi
    0x22a5b76: je     22a5b7e
    0x22a5b78: mov    rax,QWORD PTR [rdi]
    0x22a5b7b: call   QWORD PTR [rax+0x8]
    0x22a5b7e: add    rbx,0x8
    0x22a5b82: cmp    r15,rbx
    0x22a5b85: jne    22a5b70
    0x22a5b87: mov    rax,QWORD PTR [r14]
    0x22a5b8a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a5b8e: mov    QWORD PTR [r14+0x8],rax
    0x22a5b92: mov    QWORD PTR [r14+0x20],rcx
    0x22a5b96: pop    rbx
    0x22a5b97: pop    r14
    0x22a5b99: pop    r15
    0x22a5b9b: ret
    */
    throw "TODO: reconstruct 0x22a5b50";
}
// XP2 pending 0x230e650
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::reserve(uint32_t count) {
    /* XP2 assembly
    0x230e650: push   r14
    0x230e652: push   rbx
    0x230e653: push   rax
    0x230e654: mov    rbx,rdi
    0x230e657: mov    r14d,esi
    0x230e65a: mov    rsi,r14
    0x230e65d: call   1e9bdf0 <std::__1::vector<GameCore::Definition::TurnTimer*, std::__1::allocator<GameCore::Definition::TurnTimer*> >::reserve(unsigned long)@plt>
    0x230e662: add    rbx,0x18
    0x230e666: mov    rdi,rbx
    0x230e669: mov    rsi,r14
    0x230e66c: add    rsp,0x8
    0x230e670: pop    rbx
    0x230e671: pop    r14
    0x230e673: jmp    1e9bdf0 <std::__1::vector<GameCore::Definition::TurnTimer*, std::__1::allocator<GameCore::Definition::TurnTimer*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x230e650";
}
// XP2 pending 0x230e6a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::push_back(GameCore::Definition::TurnTimer * value) {
    /* XP2 assembly
    0x230e6a0: push   r14
    0x230e6a2: push   rbx
    0x230e6a3: push   rax
    0x230e6a4: mov    rbx,rdi
    0x230e6a7: mov    QWORD PTR [rsp],rsi
    0x230e6ab: test   rsi,rsi
    0x230e6ae: je     230e6f8
    0x230e6b0: mov    rax,QWORD PTR [rbx+0x8]
    0x230e6b4: cmp    rax,QWORD PTR [rbx+0x10]
    0x230e6b8: jae    230e6c8
    0x230e6ba: mov    rcx,QWORD PTR [rsp]
    0x230e6be: mov    QWORD PTR [rax],rcx
    0x230e6c1: add    QWORD PTR [rbx+0x8],0x8
    0x230e6c6: jmp    230e6d3
    0x230e6c8: mov    rsi,rsp
    0x230e6cb: mov    rdi,rbx
    0x230e6ce: call   1f42bf0 <void std::__1::vector<GameCore::Definition::TurnTimer*, std::__1::allocator<GameCore::Definition::TurnTimer*> >::__emplace_back_slow_path<GameCore::Definition::TurnTimer*&>(GameCore::Definition::TurnTimer*&)@plt>
    0x230e6d3: mov    rdi,QWORD PTR [rbx+0x18]
    0x230e6d7: mov    rsi,QWORD PTR [rbx+0x20]
    0x230e6db: lea    rbx,[rbx+0x18]
    0x230e6df: mov    r14,rsp
    0x230e6e2: mov    rdx,r14
    0x230e6e5: call   1ee6b10 <std::__1::__wrap_iter<GameCore::Definition::TurnTimer**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::TurnTimer**>, GameCore::Definition::TurnTimer*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::push_back(GameCore::Definition::TurnTimer*)::{lambda(GameCore::Definition::TurnTimer const*, GameCore::Definition::TurnTimer const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::TurnTimer**>, std::__1::__wrap_iter<GameCore::Definition::TurnTimer**>, GameCore::Definition::TurnTimer* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::push_back(GameCore::Definition::TurnTimer*)::{lambda(GameCore::Definition::TurnTimer const*, GameCore::Definition::TurnTimer const*)#1})@plt>
    0x230e6ea: mov    rdi,rbx
    0x230e6ed: mov    rsi,rax
    0x230e6f0: mov    rdx,r14
    0x230e6f3: call   1e2ce00 <std::__1::__wrap_iter<GameCore::Definition::TurnTimer**> std::__1::vector<GameCore::Definition::TurnTimer*, std::__1::allocator<GameCore::Definition::TurnTimer*> >::emplace<GameCore::Definition::TurnTimer*&>(std::__1::__wrap_iter<GameCore::Definition::TurnTimer* const*>, GameCore::Definition::TurnTimer*&)@plt>
    0x230e6f8: add    rsp,0x8
    0x230e6fc: pop    rbx
    0x230e6fd: pop    r14
    0x230e6ff: ret
    */
    throw "TODO: reconstruct 0x230e6a0";
}
// XP2 pending 0x231ebc0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::begin() {
    /* XP2 assembly
    0x231ebc0: mov    rax,QWORD PTR [rdi]
    0x231ebc3: ret
    */
    throw "TODO: reconstruct 0x231ebc0";
}
// XP2 pending 0x231ebd0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::end() {
    /* XP2 assembly
    0x231ebd0: mov    rax,QWORD PTR [rdi+0x8]
    0x231ebd4: ret
    */
    throw "TODO: reconstruct 0x231ebd0";
}
// XP2 pending 0x2c85340
const GameCore::Definition::TurnTimer * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::At(uint32_t index) const {
    /* XP2 assembly
    0x2c85340: mov    eax,esi
    0x2c85342: mov    rcx,QWORD PTR [rdi+0x8]
    0x2c85346: sub    rcx,QWORD PTR [rdi]
    0x2c85349: sar    rcx,0x3
    0x2c8534d: cmp    rcx,rax
    0x2c85350: jbe    2c8535a
    0x2c85352: mov    rcx,QWORD PTR [rdi]
    0x2c85355: mov    rax,QWORD PTR [rcx+rax*8]
    0x2c85359: ret
    0x2c8535a: xor    eax,eax
    0x2c8535c: ret
    */
    throw "TODO: reconstruct 0x2c85340";
}
// XP2 pending 0x2c85360
const GameCore::Definition::TurnTimer * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::Find(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x2c85360: push   r15
    0x2c85362: push   r14
    0x2c85364: push   rbx
    0x2c85365: sub    rsp,0x10
    0x2c85369: mov    r14,rdi
    0x2c8536c: mov    DWORD PTR [rsp+0xc],esi
    0x2c85370: mov    ebx,esi
    0x2c85372: mov    rax,QWORD PTR [r14+0x8]
    0x2c85376: sub    rax,QWORD PTR [r14]
    0x2c85379: sar    rax,0x3
    0x2c8537d: cmp    rax,rbx
    0x2c85380: jbe    2c8538b
    0x2c85382: shl    rbx,0x3
    0x2c85386: add    rbx,QWORD PTR [r14]
    0x2c85389: jmp    2c853bc
    0x2c8538b: mov    rdi,QWORD PTR [r14+0x18]
    0x2c8538f: mov    rsi,QWORD PTR [r14+0x20]
    0x2c85393: lea    r15,[rsp+0xc]
    0x2c85398: mov    rdx,r15
    0x2c8539b: call   1ef4d90 <std::__1::__wrap_iter<GameCore::Definition::TurnTimer* const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::TurnTimer* const*>, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::Find(unsigned int) const::{lambda(GameCore::Definition::TurnTimer const*, unsigned int)#1}>(std::__1::__wrap_iter<GameCore::Definition::TurnTimer* const*>, std::__1::__wrap_iter<GameCore::Definition::TurnTimer* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::Find(unsigned int) const::{lambda(GameCore::Definition::TurnTimer const*, unsigned int)#1})@plt>
    0x2c853a0: mov    rbx,rax
    0x2c853a3: mov    rsi,QWORD PTR [r14+0x20]
    0x2c853a7: lea    rcx,[rsp+0x8]
    0x2c853ac: mov    rdi,rbx
    0x2c853af: mov    rdx,r15
    0x2c853b2: call   1f57b70 <std::__1::__wrap_iter<GameCore::Definition::TurnTimer* const*> std::__1::__upper_bound<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::TurnTimer const*)#1}&, std::__1::__wrap_iter<GameCore::Definition::TurnTimer* const*>, unsigned int>(std::__1::__wrap_iter<GameCore::Definition::TurnTimer* const*>, std::__1::__wrap_iter<GameCore::Definition::TurnTimer* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::TurnTimer const*)#1}&)@plt>
    0x2c853b7: cmp    rbx,rax
    0x2c853ba: je     2c853c1
    0x2c853bc: mov    rax,QWORD PTR [rbx]
    0x2c853bf: jmp    2c853c3
    0x2c853c1: xor    eax,eax
    0x2c853c3: add    rsp,0x10
    0x2c853c7: pop    rbx
    0x2c853c8: pop    r14
    0x2c853ca: pop    r15
    0x2c853cc: ret
    */
    throw "TODO: reconstruct 0x2c85360";
}
// XP2 pending 0x230e690
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::size() const {
    /* XP2 assembly
    0x230e690: mov    rax,QWORD PTR [rdi+0x8]
    0x230e694: sub    rax,QWORD PTR [rdi]
    0x230e697: shr    rax,0x3
    0x230e69b: ret
    */
    throw "TODO: reconstruct 0x230e690";
}
// XP2 pending 0x2c84d50
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::GetCount() const {
    /* XP2 assembly
    0x2c84d50: jmp    1f27340 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>::size() const@plt>
    */
    throw "TODO: reconstruct 0x2c84d50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>
// XP2 pending 0x2247650
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247650: xorps  xmm0,xmm0
    0x2247653: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247657: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224765b: movups XMMWORD PTR [rdi],xmm0
    0x224765e: ret
    */
    throw "TODO: reconstruct 0x2247650";
}
// XP2 pending 0x2247b70
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247b70: push   rbx
    0x2247b71: mov    rbx,rdi
    0x2247b74: call   1faa200 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::clear()@plt>
    0x2247b79: lea    rdi,[rbx+0x18]
    0x2247b7d: call   1e1f9c0 <std::__1::__vector_base<GameCore::Definition::Type*, std::__1::allocator<GameCore::Definition::Type*> >::~__vector_base()@plt>
    0x2247b82: mov    rdi,rbx
    0x2247b85: pop    rbx
    0x2247b86: jmp    1e1f9c0 <std::__1::__vector_base<GameCore::Definition::Type*, std::__1::allocator<GameCore::Definition::Type*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247b70";
}
// XP2 pending 0x22a5bc0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::clear() {
    /* XP2 assembly
    0x22a5bc0: push   r15
    0x22a5bc2: push   r14
    0x22a5bc4: push   rbx
    0x22a5bc5: mov    r14,rdi
    0x22a5bc8: mov    rbx,QWORD PTR [r14]
    0x22a5bcb: mov    r15,QWORD PTR [r14+0x8]
    0x22a5bcf: cmp    rbx,r15
    0x22a5bd2: je     22a5bf7
    0x22a5bd4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5be0: mov    rdi,QWORD PTR [rbx]
    0x22a5be3: test   rdi,rdi
    0x22a5be6: je     22a5bee
    0x22a5be8: mov    rax,QWORD PTR [rdi]
    0x22a5beb: call   QWORD PTR [rax+0x8]
    0x22a5bee: add    rbx,0x8
    0x22a5bf2: cmp    r15,rbx
    0x22a5bf5: jne    22a5be0
    0x22a5bf7: mov    rax,QWORD PTR [r14]
    0x22a5bfa: mov    rcx,QWORD PTR [r14+0x18]
    0x22a5bfe: mov    QWORD PTR [r14+0x8],rax
    0x22a5c02: mov    QWORD PTR [r14+0x20],rcx
    0x22a5c06: pop    rbx
    0x22a5c07: pop    r14
    0x22a5c09: pop    r15
    0x22a5c0b: ret
    */
    throw "TODO: reconstruct 0x22a5bc0";
}
// XP2 pending 0x230ee80
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::reserve(uint32_t count) {
    /* XP2 assembly
    0x230ee80: push   r14
    0x230ee82: push   rbx
    0x230ee83: push   rax
    0x230ee84: mov    rbx,rdi
    0x230ee87: mov    r14d,esi
    0x230ee8a: mov    rsi,r14
    0x230ee8d: call   1f62890 <std::__1::vector<GameCore::Definition::Type*, std::__1::allocator<GameCore::Definition::Type*> >::reserve(unsigned long)@plt>
    0x230ee92: add    rbx,0x18
    0x230ee96: mov    rdi,rbx
    0x230ee99: mov    rsi,r14
    0x230ee9c: add    rsp,0x8
    0x230eea0: pop    rbx
    0x230eea1: pop    r14
    0x230eea3: jmp    1f62890 <std::__1::vector<GameCore::Definition::Type*, std::__1::allocator<GameCore::Definition::Type*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x230ee80";
}
// XP2 pending 0x230eed0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::push_back(GameCore::Definition::Type * value) {
    /* XP2 assembly
    0x230eed0: push   r14
    0x230eed2: push   rbx
    0x230eed3: push   rax
    0x230eed4: mov    rbx,rdi
    0x230eed7: mov    QWORD PTR [rsp],rsi
    0x230eedb: test   rsi,rsi
    0x230eede: je     230ef28
    0x230eee0: mov    rax,QWORD PTR [rbx+0x8]
    0x230eee4: cmp    rax,QWORD PTR [rbx+0x10]
    0x230eee8: jae    230eef8
    0x230eeea: mov    rcx,QWORD PTR [rsp]
    0x230eeee: mov    QWORD PTR [rax],rcx
    0x230eef1: add    QWORD PTR [rbx+0x8],0x8
    0x230eef6: jmp    230ef03
    0x230eef8: mov    rsi,rsp
    0x230eefb: mov    rdi,rbx
    0x230eefe: call   1f1c270 <void std::__1::vector<GameCore::Definition::Type*, std::__1::allocator<GameCore::Definition::Type*> >::__emplace_back_slow_path<GameCore::Definition::Type*&>(GameCore::Definition::Type*&)@plt>
    0x230ef03: mov    rdi,QWORD PTR [rbx+0x18]
    0x230ef07: mov    rsi,QWORD PTR [rbx+0x20]
    0x230ef0b: lea    rbx,[rbx+0x18]
    0x230ef0f: mov    r14,rsp
    0x230ef12: mov    rdx,r14
    0x230ef15: call   1e80c20 <std::__1::__wrap_iter<GameCore::Definition::Type**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Type**>, GameCore::Definition::Type*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::push_back(GameCore::Definition::Type*)::{lambda(GameCore::Definition::Type const*, GameCore::Definition::Type const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Type**>, std::__1::__wrap_iter<GameCore::Definition::Type**>, GameCore::Definition::Type* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::push_back(GameCore::Definition::Type*)::{lambda(GameCore::Definition::Type const*, GameCore::Definition::Type const*)#1})@plt>
    0x230ef1a: mov    rdi,rbx
    0x230ef1d: mov    rsi,rax
    0x230ef20: mov    rdx,r14
    0x230ef23: call   1f85650 <std::__1::__wrap_iter<GameCore::Definition::Type**> std::__1::vector<GameCore::Definition::Type*, std::__1::allocator<GameCore::Definition::Type*> >::emplace<GameCore::Definition::Type*&>(std::__1::__wrap_iter<GameCore::Definition::Type* const*>, GameCore::Definition::Type*&)@plt>
    0x230ef28: add    rsp,0x8
    0x230ef2c: pop    rbx
    0x230ef2d: pop    r14
    0x230ef2f: ret
    */
    throw "TODO: reconstruct 0x230eed0";
}
// XP2 pending 0x231ec20
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::begin() {
    /* XP2 assembly
    0x231ec20: mov    rax,QWORD PTR [rdi]
    0x231ec23: ret
    */
    throw "TODO: reconstruct 0x231ec20";
}
// XP2 pending 0x231ec30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::end() {
    /* XP2 assembly
    0x231ec30: mov    rax,QWORD PTR [rdi+0x8]
    0x231ec34: ret
    */
    throw "TODO: reconstruct 0x231ec30";
}
// XP2 pending 0x230eec0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Type>::size() const {
    /* XP2 assembly
    0x230eec0: mov    rax,QWORD PTR [rdi+0x8]
    0x230eec4: sub    rax,QWORD PTR [rdi]
    0x230eec7: shr    rax,0x3
    0x230eecb: ret
    */
    throw "TODO: reconstruct 0x230eec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>
// XP2 pending 0x22476c0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22476c0: xorps  xmm0,xmm0
    0x22476c3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22476c7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22476cb: movups XMMWORD PTR [rdi],xmm0
    0x22476ce: ret
    */
    throw "TODO: reconstruct 0x22476c0";
}
// XP2 pending 0x2247a90
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247a90: push   rbx
    0x2247a91: mov    rbx,rdi
    0x2247a94: call   1e568f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::clear()@plt>
    0x2247a99: lea    rdi,[rbx+0x18]
    0x2247a9d: call   1f2aa60 <std::__1::__vector_base<GameCore::Definition::UnitAbility*, std::__1::allocator<GameCore::Definition::UnitAbility*> >::~__vector_base()@plt>
    0x2247aa2: mov    rdi,rbx
    0x2247aa5: pop    rbx
    0x2247aa6: jmp    1f2aa60 <std::__1::__vector_base<GameCore::Definition::UnitAbility*, std::__1::allocator<GameCore::Definition::UnitAbility*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247a90";
}
// XP2 pending 0x22a5ed0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::clear() {
    /* XP2 assembly
    0x22a5ed0: push   r15
    0x22a5ed2: push   r14
    0x22a5ed4: push   rbx
    0x22a5ed5: mov    r14,rdi
    0x22a5ed8: mov    rbx,QWORD PTR [r14]
    0x22a5edb: mov    r15,QWORD PTR [r14+0x8]
    0x22a5edf: cmp    rbx,r15
    0x22a5ee2: je     22a5f07
    0x22a5ee4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5ef0: mov    rdi,QWORD PTR [rbx]
    0x22a5ef3: test   rdi,rdi
    0x22a5ef6: je     22a5efe
    0x22a5ef8: mov    rax,QWORD PTR [rdi]
    0x22a5efb: call   QWORD PTR [rax+0x8]
    0x22a5efe: add    rbx,0x8
    0x22a5f02: cmp    r15,rbx
    0x22a5f05: jne    22a5ef0
    0x22a5f07: mov    rax,QWORD PTR [r14]
    0x22a5f0a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a5f0e: mov    QWORD PTR [r14+0x8],rax
    0x22a5f12: mov    QWORD PTR [r14+0x20],rcx
    0x22a5f16: pop    rbx
    0x22a5f17: pop    r14
    0x22a5f19: pop    r15
    0x22a5f1b: ret
    */
    throw "TODO: reconstruct 0x22a5ed0";
}
// XP2 pending 0x2311d30
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2311d30: push   r14
    0x2311d32: push   rbx
    0x2311d33: push   rax
    0x2311d34: mov    rbx,rdi
    0x2311d37: mov    r14d,esi
    0x2311d3a: mov    rsi,r14
    0x2311d3d: call   1f120a0 <std::__1::vector<GameCore::Definition::UnitAbility*, std::__1::allocator<GameCore::Definition::UnitAbility*> >::reserve(unsigned long)@plt>
    0x2311d42: add    rbx,0x18
    0x2311d46: mov    rdi,rbx
    0x2311d49: mov    rsi,r14
    0x2311d4c: add    rsp,0x8
    0x2311d50: pop    rbx
    0x2311d51: pop    r14
    0x2311d53: jmp    1f120a0 <std::__1::vector<GameCore::Definition::UnitAbility*, std::__1::allocator<GameCore::Definition::UnitAbility*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2311d30";
}
// XP2 pending 0x2311d80
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::push_back(GameCore::Definition::UnitAbility * value) {
    /* XP2 assembly
    0x2311d80: push   r14
    0x2311d82: push   rbx
    0x2311d83: push   rax
    0x2311d84: mov    rbx,rdi
    0x2311d87: mov    QWORD PTR [rsp],rsi
    0x2311d8b: test   rsi,rsi
    0x2311d8e: je     2311dd8
    0x2311d90: mov    rax,QWORD PTR [rbx+0x8]
    0x2311d94: cmp    rax,QWORD PTR [rbx+0x10]
    0x2311d98: jae    2311da8
    0x2311d9a: mov    rcx,QWORD PTR [rsp]
    0x2311d9e: mov    QWORD PTR [rax],rcx
    0x2311da1: add    QWORD PTR [rbx+0x8],0x8
    0x2311da6: jmp    2311db3
    0x2311da8: mov    rsi,rsp
    0x2311dab: mov    rdi,rbx
    0x2311dae: call   1e7cfc0 <void std::__1::vector<GameCore::Definition::UnitAbility*, std::__1::allocator<GameCore::Definition::UnitAbility*> >::__emplace_back_slow_path<GameCore::Definition::UnitAbility*&>(GameCore::Definition::UnitAbility*&)@plt>
    0x2311db3: mov    rdi,QWORD PTR [rbx+0x18]
    0x2311db7: mov    rsi,QWORD PTR [rbx+0x20]
    0x2311dbb: lea    rbx,[rbx+0x18]
    0x2311dbf: mov    r14,rsp
    0x2311dc2: mov    rdx,r14
    0x2311dc5: call   1e661e0 <std::__1::__wrap_iter<GameCore::Definition::UnitAbility**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::UnitAbility**>, GameCore::Definition::UnitAbility*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::push_back(GameCore::Definition::UnitAbility*)::{lambda(GameCore::Definition::UnitAbility const*, GameCore::Definition::UnitAbility const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::UnitAbility**>, std::__1::__wrap_iter<GameCore::Definition::UnitAbility**>, GameCore::Definition::UnitAbility* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::push_back(GameCore::Definition::UnitAbility*)::{lambda(GameCore::Definition::UnitAbility const*, GameCore::Definition::UnitAbility const*)#1})@plt>
    0x2311dca: mov    rdi,rbx
    0x2311dcd: mov    rsi,rax
    0x2311dd0: mov    rdx,r14
    0x2311dd3: call   1f54790 <std::__1::__wrap_iter<GameCore::Definition::UnitAbility**> std::__1::vector<GameCore::Definition::UnitAbility*, std::__1::allocator<GameCore::Definition::UnitAbility*> >::emplace<GameCore::Definition::UnitAbility*&>(std::__1::__wrap_iter<GameCore::Definition::UnitAbility* const*>, GameCore::Definition::UnitAbility*&)@plt>
    0x2311dd8: add    rsp,0x8
    0x2311ddc: pop    rbx
    0x2311ddd: pop    r14
    0x2311ddf: ret
    */
    throw "TODO: reconstruct 0x2311d80";
}
// XP2 pending 0x231ee50
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::begin() {
    /* XP2 assembly
    0x231ee50: mov    rax,QWORD PTR [rdi]
    0x231ee53: ret
    */
    throw "TODO: reconstruct 0x231ee50";
}
// XP2 pending 0x20e3310
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::begin() const {
    /* XP2 assembly
    0x20e3310: mov    rax,QWORD PTR [rdi]
    0x20e3313: ret
    */
    throw "TODO: reconstruct 0x20e3310";
}
// XP2 pending 0x231ee60
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::end() {
    /* XP2 assembly
    0x231ee60: mov    rax,QWORD PTR [rdi+0x8]
    0x231ee64: ret
    */
    throw "TODO: reconstruct 0x231ee60";
}
// XP2 pending 0x20e3320
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAbility>::end() const {
    /* XP2 assembly
    0x20e3320: mov    rax,QWORD PTR [rdi+0x8]
    0x20e3324: ret
    */
    throw "TODO: reconstruct 0x20e3320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>
// XP2 pending 0x22476f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22476f0: xorps  xmm0,xmm0
    0x22476f3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22476f7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22476fb: movups XMMWORD PTR [rdi],xmm0
    0x22476fe: ret
    */
    throw "TODO: reconstruct 0x22476f0";
}
// XP2 pending 0x2247a30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247a30: push   rbx
    0x2247a31: mov    rbx,rdi
    0x2247a34: call   1f76f60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::clear()@plt>
    0x2247a39: lea    rdi,[rbx+0x18]
    0x2247a3d: call   1fb0150 <std::__1::__vector_base<GameCore::Definition::UnitAiType*, std::__1::allocator<GameCore::Definition::UnitAiType*> >::~__vector_base()@plt>
    0x2247a42: mov    rdi,rbx
    0x2247a45: pop    rbx
    0x2247a46: jmp    1fb0150 <std::__1::__vector_base<GameCore::Definition::UnitAiType*, std::__1::allocator<GameCore::Definition::UnitAiType*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247a30";
}
// XP2 pending 0x22a6020
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::clear() {
    /* XP2 assembly
    0x22a6020: push   r15
    0x22a6022: push   r14
    0x22a6024: push   rbx
    0x22a6025: mov    r14,rdi
    0x22a6028: mov    rbx,QWORD PTR [r14]
    0x22a602b: mov    r15,QWORD PTR [r14+0x8]
    0x22a602f: cmp    rbx,r15
    0x22a6032: je     22a6057
    0x22a6034: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a6040: mov    rdi,QWORD PTR [rbx]
    0x22a6043: test   rdi,rdi
    0x22a6046: je     22a604e
    0x22a6048: mov    rax,QWORD PTR [rdi]
    0x22a604b: call   QWORD PTR [rax+0x8]
    0x22a604e: add    rbx,0x8
    0x22a6052: cmp    r15,rbx
    0x22a6055: jne    22a6040
    0x22a6057: mov    rax,QWORD PTR [r14]
    0x22a605a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a605e: mov    QWORD PTR [r14+0x8],rax
    0x22a6062: mov    QWORD PTR [r14+0x20],rcx
    0x22a6066: pop    rbx
    0x22a6067: pop    r14
    0x22a6069: pop    r15
    0x22a606b: ret
    */
    throw "TODO: reconstruct 0x22a6020";
}
// XP2 pending 0x2312b50
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2312b50: push   r14
    0x2312b52: push   rbx
    0x2312b53: push   rax
    0x2312b54: mov    rbx,rdi
    0x2312b57: mov    r14d,esi
    0x2312b5a: mov    rsi,r14
    0x2312b5d: call   1f60370 <std::__1::vector<GameCore::Definition::UnitAiType*, std::__1::allocator<GameCore::Definition::UnitAiType*> >::reserve(unsigned long)@plt>
    0x2312b62: add    rbx,0x18
    0x2312b66: mov    rdi,rbx
    0x2312b69: mov    rsi,r14
    0x2312b6c: add    rsp,0x8
    0x2312b70: pop    rbx
    0x2312b71: pop    r14
    0x2312b73: jmp    1f60370 <std::__1::vector<GameCore::Definition::UnitAiType*, std::__1::allocator<GameCore::Definition::UnitAiType*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2312b50";
}
// XP2 pending 0x2312ba0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::push_back(GameCore::Definition::UnitAiType * value) {
    /* XP2 assembly
    0x2312ba0: push   r14
    0x2312ba2: push   rbx
    0x2312ba3: push   rax
    0x2312ba4: mov    rbx,rdi
    0x2312ba7: mov    QWORD PTR [rsp],rsi
    0x2312bab: test   rsi,rsi
    0x2312bae: je     2312bf8
    0x2312bb0: mov    rax,QWORD PTR [rbx+0x8]
    0x2312bb4: cmp    rax,QWORD PTR [rbx+0x10]
    0x2312bb8: jae    2312bc8
    0x2312bba: mov    rcx,QWORD PTR [rsp]
    0x2312bbe: mov    QWORD PTR [rax],rcx
    0x2312bc1: add    QWORD PTR [rbx+0x8],0x8
    0x2312bc6: jmp    2312bd3
    0x2312bc8: mov    rsi,rsp
    0x2312bcb: mov    rdi,rbx
    0x2312bce: call   1e49fd0 <void std::__1::vector<GameCore::Definition::UnitAiType*, std::__1::allocator<GameCore::Definition::UnitAiType*> >::__emplace_back_slow_path<GameCore::Definition::UnitAiType*&>(GameCore::Definition::UnitAiType*&)@plt>
    0x2312bd3: mov    rdi,QWORD PTR [rbx+0x18]
    0x2312bd7: mov    rsi,QWORD PTR [rbx+0x20]
    0x2312bdb: lea    rbx,[rbx+0x18]
    0x2312bdf: mov    r14,rsp
    0x2312be2: mov    rdx,r14
    0x2312be5: call   1f92fe0 <std::__1::__wrap_iter<GameCore::Definition::UnitAiType**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::UnitAiType**>, GameCore::Definition::UnitAiType*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::push_back(GameCore::Definition::UnitAiType*)::{lambda(GameCore::Definition::UnitAiType const*, GameCore::Definition::UnitAiType const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::UnitAiType**>, std::__1::__wrap_iter<GameCore::Definition::UnitAiType**>, GameCore::Definition::UnitAiType* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::push_back(GameCore::Definition::UnitAiType*)::{lambda(GameCore::Definition::UnitAiType const*, GameCore::Definition::UnitAiType const*)#1})@plt>
    0x2312bea: mov    rdi,rbx
    0x2312bed: mov    rsi,rax
    0x2312bf0: mov    rdx,r14
    0x2312bf3: call   1f16340 <std::__1::__wrap_iter<GameCore::Definition::UnitAiType**> std::__1::vector<GameCore::Definition::UnitAiType*, std::__1::allocator<GameCore::Definition::UnitAiType*> >::emplace<GameCore::Definition::UnitAiType*&>(std::__1::__wrap_iter<GameCore::Definition::UnitAiType* const*>, GameCore::Definition::UnitAiType*&)@plt>
    0x2312bf8: add    rsp,0x8
    0x2312bfc: pop    rbx
    0x2312bfd: pop    r14
    0x2312bff: ret
    */
    throw "TODO: reconstruct 0x2312ba0";
}
// XP2 pending 0x231ef00
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::begin() {
    /* XP2 assembly
    0x231ef00: mov    rax,QWORD PTR [rdi]
    0x231ef03: ret
    */
    throw "TODO: reconstruct 0x231ef00";
}
// XP2 pending 0x214f200
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::begin() const {
    /* XP2 assembly
    0x214f200: mov    rax,QWORD PTR [rdi]
    0x214f203: ret
    */
    throw "TODO: reconstruct 0x214f200";
}
// XP2 pending 0x231ef10
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() {
    /* XP2 assembly
    0x231ef10: mov    rax,QWORD PTR [rdi+0x8]
    0x231ef14: ret
    */
    throw "TODO: reconstruct 0x231ef10";
}
// XP2 pending 0x214f210
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const {
    /* XP2 assembly
    0x214f210: mov    rax,QWORD PTR [rdi+0x8]
    0x214f214: ret
    */
    throw "TODO: reconstruct 0x214f210";
}
// XP2 pending 0x21c13f0
const GameCore::Definition::UnitAiType * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::At(uint32_t index) const {
    /* XP2 assembly
    0x21c13f0: mov    eax,esi
    0x21c13f2: mov    rcx,QWORD PTR [rdi+0x8]
    0x21c13f6: sub    rcx,QWORD PTR [rdi]
    0x21c13f9: sar    rcx,0x3
    0x21c13fd: cmp    rcx,rax
    0x21c1400: jbe    21c140a
    0x21c1402: mov    rcx,QWORD PTR [rdi]
    0x21c1405: mov    rax,QWORD PTR [rcx+rax*8]
    0x21c1409: ret
    0x21c140a: xor    eax,eax
    0x21c140c: ret
    */
    throw "TODO: reconstruct 0x21c13f0";
}
// XP2 pending 0x2324d30
const GameCore::Definition::UnitAiType * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2324d30: push   rbp
    0x2324d31: push   r15
    0x2324d33: push   r14
    0x2324d35: push   rbx
    0x2324d36: push   rax
    0x2324d37: mov    r15d,esi
    0x2324d3a: mov    rbx,QWORD PTR [rdi]
    0x2324d3d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2324d41: xor    r14d,r14d
    0x2324d44: cmp    rbx,rbp
    0x2324d47: je     2324d6b
    0x2324d49: nop    DWORD PTR [rax+0x0]
    0x2324d50: mov    rdi,QWORD PTR [rbx]
    0x2324d53: call   1f75d30 <GameCore::Definition::UnitAiType::GetDatabaseRowId() const@plt>
    0x2324d58: cmp    eax,r15d
    0x2324d5b: je     2324d68
    0x2324d5d: add    rbx,0x8
    0x2324d61: cmp    rbp,rbx
    0x2324d64: jne    2324d50
    0x2324d66: jmp    2324d6b
    0x2324d68: mov    r14,QWORD PTR [rbx]
    0x2324d6b: mov    rax,r14
    0x2324d6e: add    rsp,0x8
    0x2324d72: pop    rbx
    0x2324d73: pop    r14
    0x2324d75: pop    r15
    0x2324d77: pop    rbp
    0x2324d78: ret
    */
    throw "TODO: reconstruct 0x2324d30";
}
// XP2 pending 0x21a6150
const GameCore::Definition::UnitAiType * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::Find(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x21a6150: push   r15
    0x21a6152: push   r14
    0x21a6154: push   rbx
    0x21a6155: sub    rsp,0x10
    0x21a6159: mov    r14,rdi
    0x21a615c: mov    DWORD PTR [rsp+0xc],esi
    0x21a6160: mov    ebx,esi
    0x21a6162: mov    rax,QWORD PTR [r14+0x8]
    0x21a6166: sub    rax,QWORD PTR [r14]
    0x21a6169: sar    rax,0x3
    0x21a616d: cmp    rax,rbx
    0x21a6170: jbe    21a617b
    0x21a6172: shl    rbx,0x3
    0x21a6176: add    rbx,QWORD PTR [r14]
    0x21a6179: jmp    21a61ac
    0x21a617b: mov    rdi,QWORD PTR [r14+0x18]
    0x21a617f: mov    rsi,QWORD PTR [r14+0x20]
    0x21a6183: lea    r15,[rsp+0xc]
    0x21a6188: mov    rdx,r15
    0x21a618b: call   1e8b6a0 <std::__1::__wrap_iter<GameCore::Definition::UnitAiType* const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::UnitAiType* const*>, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::Find(unsigned int) const::{lambda(GameCore::Definition::UnitAiType const*, unsigned int)#1}>(std::__1::__wrap_iter<GameCore::Definition::UnitAiType* const*>, std::__1::__wrap_iter<GameCore::Definition::UnitAiType* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::Find(unsigned int) const::{lambda(GameCore::Definition::UnitAiType const*, unsigned int)#1})@plt>
    0x21a6190: mov    rbx,rax
    0x21a6193: mov    rsi,QWORD PTR [r14+0x20]
    0x21a6197: lea    rcx,[rsp+0x8]
    0x21a619c: mov    rdi,rbx
    0x21a619f: mov    rdx,r15
    0x21a61a2: call   1f375d0 <std::__1::__wrap_iter<GameCore::Definition::UnitAiType* const*> std::__1::__upper_bound<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::UnitAiType const*)#1}&, std::__1::__wrap_iter<GameCore::Definition::UnitAiType* const*>, unsigned int>(std::__1::__wrap_iter<GameCore::Definition::UnitAiType* const*>, std::__1::__wrap_iter<GameCore::Definition::UnitAiType* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::UnitAiType const*)#1}&)@plt>
    0x21a61a7: cmp    rbx,rax
    0x21a61aa: je     21a61b1
    0x21a61ac: mov    rax,QWORD PTR [rbx]
    0x21a61af: jmp    21a61b3
    0x21a61b1: xor    eax,eax
    0x21a61b3: add    rsp,0x10
    0x21a61b7: pop    rbx
    0x21a61b8: pop    r14
    0x21a61ba: pop    r15
    0x21a61bc: ret
    */
    throw "TODO: reconstruct 0x21a6150";
}
// XP2 pending 0x21a33a0
int32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::FindIndex(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x21a33a0: push   rax
    0x21a33a1: call   1f5bfa0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::Find(unsigned int) const@plt>
    0x21a33a6: test   rax,rax
    0x21a33a9: je     21a33b4
    0x21a33ab: mov    rdi,rax
    0x21a33ae: pop    rax
    0x21a33af: jmp    1e85010 <GameCore::Definition::UnitAiType::GetCollectionIndex() const@plt>
    0x21a33b4: mov    eax,0xffffffff
    0x21a33b9: pop    rcx
    0x21a33ba: ret
    */
    throw "TODO: reconstruct 0x21a33a0";
}
// XP2 pending 0x2312b90
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::size() const {
    /* XP2 assembly
    0x2312b90: mov    rax,QWORD PTR [rdi+0x8]
    0x2312b94: sub    rax,QWORD PTR [rdi]
    0x2312b97: shr    rax,0x3
    0x2312b9b: ret
    */
    throw "TODO: reconstruct 0x2312b90";
}
// XP2 pending 0x26efd40
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::GetCount() const {
    /* XP2 assembly
    0x26efd40: jmp    1e88ae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::size() const@plt>
    */
    throw "TODO: reconstruct 0x26efd40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>
// XP2 pending 0x2247710
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247710: xorps  xmm0,xmm0
    0x2247713: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247717: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224771b: movups XMMWORD PTR [rdi],xmm0
    0x224771e: ret
    */
    throw "TODO: reconstruct 0x2247710";
}
// XP2 pending 0x22479f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22479f0: push   rbx
    0x22479f1: mov    rbx,rdi
    0x22479f4: call   1eb9570 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::clear()@plt>
    0x22479f9: lea    rdi,[rbx+0x18]
    0x22479fd: call   1e348a0 <std::__1::__vector_base<GameCore::Definition::UnitCommand*, std::__1::allocator<GameCore::Definition::UnitCommand*> >::~__vector_base()@plt>
    0x2247a02: mov    rdi,rbx
    0x2247a05: pop    rbx
    0x2247a06: jmp    1e348a0 <std::__1::__vector_base<GameCore::Definition::UnitCommand*, std::__1::allocator<GameCore::Definition::UnitCommand*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22479f0";
}
// XP2 pending 0x22a6100
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::clear() {
    /* XP2 assembly
    0x22a6100: push   r15
    0x22a6102: push   r14
    0x22a6104: push   rbx
    0x22a6105: mov    r14,rdi
    0x22a6108: mov    rbx,QWORD PTR [r14]
    0x22a610b: mov    r15,QWORD PTR [r14+0x8]
    0x22a610f: cmp    rbx,r15
    0x22a6112: je     22a6137
    0x22a6114: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a6120: mov    rdi,QWORD PTR [rbx]
    0x22a6123: test   rdi,rdi
    0x22a6126: je     22a612e
    0x22a6128: mov    rax,QWORD PTR [rdi]
    0x22a612b: call   QWORD PTR [rax+0x8]
    0x22a612e: add    rbx,0x8
    0x22a6132: cmp    r15,rbx
    0x22a6135: jne    22a6120
    0x22a6137: mov    rax,QWORD PTR [r14]
    0x22a613a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a613e: mov    QWORD PTR [r14+0x8],rax
    0x22a6142: mov    QWORD PTR [r14+0x20],rcx
    0x22a6146: pop    rbx
    0x22a6147: pop    r14
    0x22a6149: pop    r15
    0x22a614b: ret
    */
    throw "TODO: reconstruct 0x22a6100";
}
// XP2 pending 0x2313670
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2313670: push   r14
    0x2313672: push   rbx
    0x2313673: push   rax
    0x2313674: mov    rbx,rdi
    0x2313677: mov    r14d,esi
    0x231367a: mov    rsi,r14
    0x231367d: call   1e59ac0 <std::__1::vector<GameCore::Definition::UnitCommand*, std::__1::allocator<GameCore::Definition::UnitCommand*> >::reserve(unsigned long)@plt>
    0x2313682: add    rbx,0x18
    0x2313686: mov    rdi,rbx
    0x2313689: mov    rsi,r14
    0x231368c: add    rsp,0x8
    0x2313690: pop    rbx
    0x2313691: pop    r14
    0x2313693: jmp    1e59ac0 <std::__1::vector<GameCore::Definition::UnitCommand*, std::__1::allocator<GameCore::Definition::UnitCommand*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2313670";
}
// XP2 pending 0x23136c0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::push_back(GameCore::Definition::UnitCommand * value) {
    /* XP2 assembly
    0x23136c0: push   r14
    0x23136c2: push   rbx
    0x23136c3: push   rax
    0x23136c4: mov    rbx,rdi
    0x23136c7: mov    QWORD PTR [rsp],rsi
    0x23136cb: test   rsi,rsi
    0x23136ce: je     2313718
    0x23136d0: mov    rax,QWORD PTR [rbx+0x8]
    0x23136d4: cmp    rax,QWORD PTR [rbx+0x10]
    0x23136d8: jae    23136e8
    0x23136da: mov    rcx,QWORD PTR [rsp]
    0x23136de: mov    QWORD PTR [rax],rcx
    0x23136e1: add    QWORD PTR [rbx+0x8],0x8
    0x23136e6: jmp    23136f3
    0x23136e8: mov    rsi,rsp
    0x23136eb: mov    rdi,rbx
    0x23136ee: call   1e343c0 <void std::__1::vector<GameCore::Definition::UnitCommand*, std::__1::allocator<GameCore::Definition::UnitCommand*> >::__emplace_back_slow_path<GameCore::Definition::UnitCommand*&>(GameCore::Definition::UnitCommand*&)@plt>
    0x23136f3: mov    rdi,QWORD PTR [rbx+0x18]
    0x23136f7: mov    rsi,QWORD PTR [rbx+0x20]
    0x23136fb: lea    rbx,[rbx+0x18]
    0x23136ff: mov    r14,rsp
    0x2313702: mov    rdx,r14
    0x2313705: call   1f690d0 <std::__1::__wrap_iter<GameCore::Definition::UnitCommand**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::UnitCommand**>, GameCore::Definition::UnitCommand*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::push_back(GameCore::Definition::UnitCommand*)::{lambda(GameCore::Definition::UnitCommand const*, GameCore::Definition::UnitCommand const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::UnitCommand**>, std::__1::__wrap_iter<GameCore::Definition::UnitCommand**>, GameCore::Definition::UnitCommand* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::push_back(GameCore::Definition::UnitCommand*)::{lambda(GameCore::Definition::UnitCommand const*, GameCore::Definition::UnitCommand const*)#1})@plt>
    0x231370a: mov    rdi,rbx
    0x231370d: mov    rsi,rax
    0x2313710: mov    rdx,r14
    0x2313713: call   1f7cb50 <std::__1::__wrap_iter<GameCore::Definition::UnitCommand**> std::__1::vector<GameCore::Definition::UnitCommand*, std::__1::allocator<GameCore::Definition::UnitCommand*> >::emplace<GameCore::Definition::UnitCommand*&>(std::__1::__wrap_iter<GameCore::Definition::UnitCommand* const*>, GameCore::Definition::UnitCommand*&)@plt>
    0x2313718: add    rsp,0x8
    0x231371c: pop    rbx
    0x231371d: pop    r14
    0x231371f: ret
    */
    throw "TODO: reconstruct 0x23136c0";
}
// XP2 pending 0x231ef90
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::begin() {
    /* XP2 assembly
    0x231ef90: mov    rax,QWORD PTR [rdi]
    0x231ef93: ret
    */
    throw "TODO: reconstruct 0x231ef90";
}
// XP2 pending 0x231efa0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::end() {
    /* XP2 assembly
    0x231efa0: mov    rax,QWORD PTR [rdi+0x8]
    0x231efa4: ret
    */
    throw "TODO: reconstruct 0x231efa0";
}
// XP2 pending 0x295cb40
const GameCore::Definition::UnitCommand * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::At(uint32_t index) const {
    /* XP2 assembly
    0x295cb40: mov    eax,esi
    0x295cb42: mov    rcx,QWORD PTR [rdi+0x8]
    0x295cb46: sub    rcx,QWORD PTR [rdi]
    0x295cb49: sar    rcx,0x3
    0x295cb4d: cmp    rcx,rax
    0x295cb50: jbe    295cb5a
    0x295cb52: mov    rcx,QWORD PTR [rdi]
    0x295cb55: mov    rax,QWORD PTR [rcx+rax*8]
    0x295cb59: ret
    0x295cb5a: xor    eax,eax
    0x295cb5c: ret
    */
    throw "TODO: reconstruct 0x295cb40";
}
// XP2 pending 0x2296bf0
const GameCore::Definition::UnitCommand * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2296bf0: push   rbp
    0x2296bf1: push   r15
    0x2296bf3: push   r14
    0x2296bf5: push   rbx
    0x2296bf6: push   rax
    0x2296bf7: mov    r15d,esi
    0x2296bfa: mov    rbx,QWORD PTR [rdi]
    0x2296bfd: mov    rbp,QWORD PTR [rdi+0x8]
    0x2296c01: xor    r14d,r14d
    0x2296c04: cmp    rbx,rbp
    0x2296c07: je     2296c2b
    0x2296c09: nop    DWORD PTR [rax+0x0]
    0x2296c10: mov    rdi,QWORD PTR [rbx]
    0x2296c13: call   1e5a890 <GameCore::Definition::UnitCommand::GetDatabaseRowId() const@plt>
    0x2296c18: cmp    eax,r15d
    0x2296c1b: je     2296c28
    0x2296c1d: add    rbx,0x8
    0x2296c21: cmp    rbp,rbx
    0x2296c24: jne    2296c10
    0x2296c26: jmp    2296c2b
    0x2296c28: mov    r14,QWORD PTR [rbx]
    0x2296c2b: mov    rax,r14
    0x2296c2e: add    rsp,0x8
    0x2296c32: pop    rbx
    0x2296c33: pop    r14
    0x2296c35: pop    r15
    0x2296c37: pop    rbp
    0x2296c38: ret
    */
    throw "TODO: reconstruct 0x2296bf0";
}
// XP2 pending 0x23136b0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::size() const {
    /* XP2 assembly
    0x23136b0: mov    rax,QWORD PTR [rdi+0x8]
    0x23136b4: sub    rax,QWORD PTR [rdi]
    0x23136b7: shr    rax,0x3
    0x23136bb: ret
    */
    throw "TODO: reconstruct 0x23136b0";
}
// XP2 pending 0x295cb30
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::GetCount() const {
    /* XP2 assembly
    0x295cb30: jmp    1ed8f80 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitCommand>::size() const@plt>
    */
    throw "TODO: reconstruct 0x295cb30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>
// XP2 pending 0x2247730
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247730: xorps  xmm0,xmm0
    0x2247733: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247737: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224773b: movups XMMWORD PTR [rdi],xmm0
    0x224773e: ret
    */
    throw "TODO: reconstruct 0x2247730";
}
// XP2 pending 0x22479b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22479b0: push   rbx
    0x22479b1: mov    rbx,rdi
    0x22479b4: call   1f13d50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::clear()@plt>
    0x22479b9: lea    rdi,[rbx+0x18]
    0x22479bd: call   1f35b30 <std::__1::__vector_base<GameCore::Definition::UnitOperation_XP2*, std::__1::allocator<GameCore::Definition::UnitOperation_XP2*> >::~__vector_base()@plt>
    0x22479c2: mov    rdi,rbx
    0x22479c5: pop    rbx
    0x22479c6: jmp    1f35b30 <std::__1::__vector_base<GameCore::Definition::UnitOperation_XP2*, std::__1::allocator<GameCore::Definition::UnitOperation_XP2*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22479b0";
}
// XP2 pending 0x22a61e0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::clear() {
    /* XP2 assembly
    0x22a61e0: push   r15
    0x22a61e2: push   r14
    0x22a61e4: push   rbx
    0x22a61e5: mov    r14,rdi
    0x22a61e8: mov    rbx,QWORD PTR [r14]
    0x22a61eb: mov    r15,QWORD PTR [r14+0x8]
    0x22a61ef: cmp    rbx,r15
    0x22a61f2: je     22a6217
    0x22a61f4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a6200: mov    rdi,QWORD PTR [rbx]
    0x22a6203: test   rdi,rdi
    0x22a6206: je     22a620e
    0x22a6208: mov    rax,QWORD PTR [rdi]
    0x22a620b: call   QWORD PTR [rax+0x8]
    0x22a620e: add    rbx,0x8
    0x22a6212: cmp    r15,rbx
    0x22a6215: jne    22a6200
    0x22a6217: mov    rax,QWORD PTR [r14]
    0x22a621a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a621e: mov    QWORD PTR [r14+0x8],rax
    0x22a6222: mov    QWORD PTR [r14+0x20],rcx
    0x22a6226: pop    rbx
    0x22a6227: pop    r14
    0x22a6229: pop    r15
    0x22a622b: ret
    */
    throw "TODO: reconstruct 0x22a61e0";
}
// XP2 pending 0x23146b0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::reserve(uint32_t count) {
    /* XP2 assembly
    0x23146b0: push   r14
    0x23146b2: push   rbx
    0x23146b3: push   rax
    0x23146b4: mov    rbx,rdi
    0x23146b7: mov    r14d,esi
    0x23146ba: mov    rsi,r14
    0x23146bd: call   1f01fe0 <std::__1::vector<GameCore::Definition::UnitOperation_XP2*, std::__1::allocator<GameCore::Definition::UnitOperation_XP2*> >::reserve(unsigned long)@plt>
    0x23146c2: add    rbx,0x18
    0x23146c6: mov    rdi,rbx
    0x23146c9: mov    rsi,r14
    0x23146cc: add    rsp,0x8
    0x23146d0: pop    rbx
    0x23146d1: pop    r14
    0x23146d3: jmp    1f01fe0 <std::__1::vector<GameCore::Definition::UnitOperation_XP2*, std::__1::allocator<GameCore::Definition::UnitOperation_XP2*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x23146b0";
}
// XP2 pending 0x2314700
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::push_back(GameCore::Definition::UnitOperation_XP2 * value) {
    /* XP2 assembly
    0x2314700: push   r14
    0x2314702: push   rbx
    0x2314703: push   rax
    0x2314704: mov    rbx,rdi
    0x2314707: mov    QWORD PTR [rsp],rsi
    0x231470b: test   rsi,rsi
    0x231470e: je     2314758
    0x2314710: mov    rax,QWORD PTR [rbx+0x8]
    0x2314714: cmp    rax,QWORD PTR [rbx+0x10]
    0x2314718: jae    2314728
    0x231471a: mov    rcx,QWORD PTR [rsp]
    0x231471e: mov    QWORD PTR [rax],rcx
    0x2314721: add    QWORD PTR [rbx+0x8],0x8
    0x2314726: jmp    2314733
    0x2314728: mov    rsi,rsp
    0x231472b: mov    rdi,rbx
    0x231472e: call   1e45c20 <void std::__1::vector<GameCore::Definition::UnitOperation_XP2*, std::__1::allocator<GameCore::Definition::UnitOperation_XP2*> >::__emplace_back_slow_path<GameCore::Definition::UnitOperation_XP2*&>(GameCore::Definition::UnitOperation_XP2*&)@plt>
    0x2314733: mov    rdi,QWORD PTR [rbx+0x18]
    0x2314737: mov    rsi,QWORD PTR [rbx+0x20]
    0x231473b: lea    rbx,[rbx+0x18]
    0x231473f: mov    r14,rsp
    0x2314742: mov    rdx,r14
    0x2314745: call   1fb5970 <std::__1::__wrap_iter<GameCore::Definition::UnitOperation_XP2**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::UnitOperation_XP2**>, GameCore::Definition::UnitOperation_XP2*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::push_back(GameCore::Definition::UnitOperation_XP2*)::{lambda(GameCore::Definition::UnitOperation_XP2 const*, GameCore::Definition::UnitOperation_XP2 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::UnitOperation_XP2**>, std::__1::__wrap_iter<GameCore::Definition::UnitOperation_XP2**>, GameCore::Definition::UnitOperation_XP2* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::push_back(GameCore::Definition::UnitOperation_XP2*)::{lambda(GameCore::Definition::UnitOperation_XP2 const*, GameCore::Definition::UnitOperation_XP2 const*)#1})@plt>
    0x231474a: mov    rdi,rbx
    0x231474d: mov    rsi,rax
    0x2314750: mov    rdx,r14
    0x2314753: call   1f147b0 <std::__1::__wrap_iter<GameCore::Definition::UnitOperation_XP2**> std::__1::vector<GameCore::Definition::UnitOperation_XP2*, std::__1::allocator<GameCore::Definition::UnitOperation_XP2*> >::emplace<GameCore::Definition::UnitOperation_XP2*&>(std::__1::__wrap_iter<GameCore::Definition::UnitOperation_XP2* const*>, GameCore::Definition::UnitOperation_XP2*&)@plt>
    0x2314758: add    rsp,0x8
    0x231475c: pop    rbx
    0x231475d: pop    r14
    0x231475f: ret
    */
    throw "TODO: reconstruct 0x2314700";
}
// XP2 pending 0x231f040
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::begin() {
    /* XP2 assembly
    0x231f040: mov    rax,QWORD PTR [rdi]
    0x231f043: ret
    */
    throw "TODO: reconstruct 0x231f040";
}
// XP2 pending 0x2c2c200
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::begin() const {
    /* XP2 assembly
    0x2c2c200: mov    rax,QWORD PTR [rdi]
    0x2c2c203: ret
    */
    throw "TODO: reconstruct 0x2c2c200";
}
// XP2 pending 0x231f050
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::end() {
    /* XP2 assembly
    0x231f050: mov    rax,QWORD PTR [rdi+0x8]
    0x231f054: ret
    */
    throw "TODO: reconstruct 0x231f050";
}
// XP2 pending 0x2c2c210
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::end() const {
    /* XP2 assembly
    0x2c2c210: mov    rax,QWORD PTR [rdi+0x8]
    0x2c2c214: ret
    */
    throw "TODO: reconstruct 0x2c2c210";
}
// XP2 pending 0x2d999c0
const GameCore::Definition::UnitOperation_XP2 * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::Find(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x2d999c0: push   r15
    0x2d999c2: push   r14
    0x2d999c4: push   rbx
    0x2d999c5: sub    rsp,0x10
    0x2d999c9: mov    r14,rdi
    0x2d999cc: mov    DWORD PTR [rsp+0xc],esi
    0x2d999d0: mov    ebx,esi
    0x2d999d2: mov    rax,QWORD PTR [r14+0x8]
    0x2d999d6: sub    rax,QWORD PTR [r14]
    0x2d999d9: sar    rax,0x3
    0x2d999dd: cmp    rax,rbx
    0x2d999e0: jbe    2d999eb
    0x2d999e2: shl    rbx,0x3
    0x2d999e6: add    rbx,QWORD PTR [r14]
    0x2d999e9: jmp    2d99a1c
    0x2d999eb: mov    rdi,QWORD PTR [r14+0x18]
    0x2d999ef: mov    rsi,QWORD PTR [r14+0x20]
    0x2d999f3: lea    r15,[rsp+0xc]
    0x2d999f8: mov    rdx,r15
    0x2d999fb: call   1e52280 <std::__1::__wrap_iter<GameCore::Definition::UnitOperation_XP2* const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::UnitOperation_XP2* const*>, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::Find(unsigned int) const::{lambda(GameCore::Definition::UnitOperation_XP2 const*, unsigned int)#1}>(std::__1::__wrap_iter<GameCore::Definition::UnitOperation_XP2* const*>, std::__1::__wrap_iter<GameCore::Definition::UnitOperation_XP2* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::Find(unsigned int) const::{lambda(GameCore::Definition::UnitOperation_XP2 const*, unsigned int)#1})@plt>
    0x2d99a00: mov    rbx,rax
    0x2d99a03: mov    rsi,QWORD PTR [r14+0x20]
    0x2d99a07: lea    rcx,[rsp+0x8]
    0x2d99a0c: mov    rdi,rbx
    0x2d99a0f: mov    rdx,r15
    0x2d99a12: call   1ec6640 <std::__1::__wrap_iter<GameCore::Definition::UnitOperation_XP2* const*> std::__1::__upper_bound<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::UnitOperation_XP2 const*)#1}&, std::__1::__wrap_iter<GameCore::Definition::UnitOperation_XP2* const*>, unsigned int>(std::__1::__wrap_iter<GameCore::Definition::UnitOperation_XP2* const*>, std::__1::__wrap_iter<GameCore::Definition::UnitOperation_XP2* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::UnitOperation_XP2 const*)#1}&)@plt>
    0x2d99a17: cmp    rbx,rax
    0x2d99a1a: je     2d99a21
    0x2d99a1c: mov    rax,QWORD PTR [rbx]
    0x2d99a1f: jmp    2d99a23
    0x2d99a21: xor    eax,eax
    0x2d99a23: add    rsp,0x10
    0x2d99a27: pop    rbx
    0x2d99a28: pop    r14
    0x2d99a2a: pop    r15
    0x2d99a2c: ret
    */
    throw "TODO: reconstruct 0x2d999c0";
}
// XP2 pending 0x23146f0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::size() const {
    /* XP2 assembly
    0x23146f0: mov    rax,QWORD PTR [rdi+0x8]
    0x23146f4: sub    rax,QWORD PTR [rdi]
    0x23146f7: shr    rax,0x3
    0x23146fb: ret
    */
    throw "TODO: reconstruct 0x23146f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>
// XP2 pending 0x2247740
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247740: xorps  xmm0,xmm0
    0x2247743: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247747: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224774b: movups XMMWORD PTR [rdi],xmm0
    0x224774e: ret
    */
    throw "TODO: reconstruct 0x2247740";
}
// XP2 pending 0x2247990
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247990: push   rbx
    0x2247991: mov    rbx,rdi
    0x2247994: call   1e13410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::clear()@plt>
    0x2247999: lea    rdi,[rbx+0x18]
    0x224799d: call   1f59b90 <std::__1::__vector_base<GameCore::Definition::UnitPromotion*, std::__1::allocator<GameCore::Definition::UnitPromotion*> >::~__vector_base()@plt>
    0x22479a2: mov    rdi,rbx
    0x22479a5: pop    rbx
    0x22479a6: jmp    1f59b90 <std::__1::__vector_base<GameCore::Definition::UnitPromotion*, std::__1::allocator<GameCore::Definition::UnitPromotion*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247990";
}
// XP2 pending 0x22a6250
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::clear() {
    /* XP2 assembly
    0x22a6250: push   r15
    0x22a6252: push   r14
    0x22a6254: push   rbx
    0x22a6255: mov    r14,rdi
    0x22a6258: mov    rbx,QWORD PTR [r14]
    0x22a625b: mov    r15,QWORD PTR [r14+0x8]
    0x22a625f: cmp    rbx,r15
    0x22a6262: je     22a6287
    0x22a6264: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a6270: mov    rdi,QWORD PTR [rbx]
    0x22a6273: test   rdi,rdi
    0x22a6276: je     22a627e
    0x22a6278: mov    rax,QWORD PTR [rdi]
    0x22a627b: call   QWORD PTR [rax+0x8]
    0x22a627e: add    rbx,0x8
    0x22a6282: cmp    r15,rbx
    0x22a6285: jne    22a6270
    0x22a6287: mov    rax,QWORD PTR [r14]
    0x22a628a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a628e: mov    QWORD PTR [r14+0x8],rax
    0x22a6292: mov    QWORD PTR [r14+0x20],rcx
    0x22a6296: pop    rbx
    0x22a6297: pop    r14
    0x22a6299: pop    r15
    0x22a629b: ret
    */
    throw "TODO: reconstruct 0x22a6250";
}
// XP2 pending 0x2314ee0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2314ee0: push   r14
    0x2314ee2: push   rbx
    0x2314ee3: push   rax
    0x2314ee4: mov    rbx,rdi
    0x2314ee7: mov    r14d,esi
    0x2314eea: mov    rsi,r14
    0x2314eed: call   1e7d360 <std::__1::vector<GameCore::Definition::UnitPromotion*, std::__1::allocator<GameCore::Definition::UnitPromotion*> >::reserve(unsigned long)@plt>
    0x2314ef2: add    rbx,0x18
    0x2314ef6: mov    rdi,rbx
    0x2314ef9: mov    rsi,r14
    0x2314efc: add    rsp,0x8
    0x2314f00: pop    rbx
    0x2314f01: pop    r14
    0x2314f03: jmp    1e7d360 <std::__1::vector<GameCore::Definition::UnitPromotion*, std::__1::allocator<GameCore::Definition::UnitPromotion*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2314ee0";
}
// XP2 pending 0x2314f30
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::push_back(GameCore::Definition::UnitPromotion * value) {
    /* XP2 assembly
    0x2314f30: push   r14
    0x2314f32: push   rbx
    0x2314f33: push   rax
    0x2314f34: mov    rbx,rdi
    0x2314f37: mov    QWORD PTR [rsp],rsi
    0x2314f3b: test   rsi,rsi
    0x2314f3e: je     2314f88
    0x2314f40: mov    rax,QWORD PTR [rbx+0x8]
    0x2314f44: cmp    rax,QWORD PTR [rbx+0x10]
    0x2314f48: jae    2314f58
    0x2314f4a: mov    rcx,QWORD PTR [rsp]
    0x2314f4e: mov    QWORD PTR [rax],rcx
    0x2314f51: add    QWORD PTR [rbx+0x8],0x8
    0x2314f56: jmp    2314f63
    0x2314f58: mov    rsi,rsp
    0x2314f5b: mov    rdi,rbx
    0x2314f5e: call   1e641d0 <void std::__1::vector<GameCore::Definition::UnitPromotion*, std::__1::allocator<GameCore::Definition::UnitPromotion*> >::__emplace_back_slow_path<GameCore::Definition::UnitPromotion*&>(GameCore::Definition::UnitPromotion*&)@plt>
    0x2314f63: mov    rdi,QWORD PTR [rbx+0x18]
    0x2314f67: mov    rsi,QWORD PTR [rbx+0x20]
    0x2314f6b: lea    rbx,[rbx+0x18]
    0x2314f6f: mov    r14,rsp
    0x2314f72: mov    rdx,r14
    0x2314f75: call   1f4fc80 <std::__1::__wrap_iter<GameCore::Definition::UnitPromotion**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::UnitPromotion**>, GameCore::Definition::UnitPromotion*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::push_back(GameCore::Definition::UnitPromotion*)::{lambda(GameCore::Definition::UnitPromotion const*, GameCore::Definition::UnitPromotion const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::UnitPromotion**>, std::__1::__wrap_iter<GameCore::Definition::UnitPromotion**>, GameCore::Definition::UnitPromotion* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::push_back(GameCore::Definition::UnitPromotion*)::{lambda(GameCore::Definition::UnitPromotion const*, GameCore::Definition::UnitPromotion const*)#1})@plt>
    0x2314f7a: mov    rdi,rbx
    0x2314f7d: mov    rsi,rax
    0x2314f80: mov    rdx,r14
    0x2314f83: call   1f70110 <std::__1::__wrap_iter<GameCore::Definition::UnitPromotion**> std::__1::vector<GameCore::Definition::UnitPromotion*, std::__1::allocator<GameCore::Definition::UnitPromotion*> >::emplace<GameCore::Definition::UnitPromotion*&>(std::__1::__wrap_iter<GameCore::Definition::UnitPromotion* const*>, GameCore::Definition::UnitPromotion*&)@plt>
    0x2314f88: add    rsp,0x8
    0x2314f8c: pop    rbx
    0x2314f8d: pop    r14
    0x2314f8f: ret
    */
    throw "TODO: reconstruct 0x2314f30";
}
// XP2 pending 0x231f0a0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::begin() {
    /* XP2 assembly
    0x231f0a0: mov    rax,QWORD PTR [rdi]
    0x231f0a3: ret
    */
    throw "TODO: reconstruct 0x231f0a0";
}
// XP2 pending 0x20b44a0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::begin() const {
    /* XP2 assembly
    0x20b44a0: mov    rax,QWORD PTR [rdi]
    0x20b44a3: ret
    */
    throw "TODO: reconstruct 0x20b44a0";
}
// XP2 pending 0x231f0b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::end() {
    /* XP2 assembly
    0x231f0b0: mov    rax,QWORD PTR [rdi+0x8]
    0x231f0b4: ret
    */
    throw "TODO: reconstruct 0x231f0b0";
}
// XP2 pending 0x20b44b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::end() const {
    /* XP2 assembly
    0x20b44b0: mov    rax,QWORD PTR [rdi+0x8]
    0x20b44b4: ret
    */
    throw "TODO: reconstruct 0x20b44b0";
}
// XP2 pending 0x23252b0
const GameCore::Definition::UnitPromotion * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x23252b0: push   rbp
    0x23252b1: push   r15
    0x23252b3: push   r14
    0x23252b5: push   rbx
    0x23252b6: push   rax
    0x23252b7: mov    r15d,esi
    0x23252ba: mov    rbx,QWORD PTR [rdi]
    0x23252bd: mov    rbp,QWORD PTR [rdi+0x8]
    0x23252c1: xor    r14d,r14d
    0x23252c4: cmp    rbx,rbp
    0x23252c7: je     23252eb
    0x23252c9: nop    DWORD PTR [rax+0x0]
    0x23252d0: mov    rdi,QWORD PTR [rbx]
    0x23252d3: call   1fa1d30 <GameCore::Definition::UnitPromotion::GetDatabaseRowId() const@plt>
    0x23252d8: cmp    eax,r15d
    0x23252db: je     23252e8
    0x23252dd: add    rbx,0x8
    0x23252e1: cmp    rbp,rbx
    0x23252e4: jne    23252d0
    0x23252e6: jmp    23252eb
    0x23252e8: mov    r14,QWORD PTR [rbx]
    0x23252eb: mov    rax,r14
    0x23252ee: add    rsp,0x8
    0x23252f2: pop    rbx
    0x23252f3: pop    r14
    0x23252f5: pop    r15
    0x23252f7: pop    rbp
    0x23252f8: ret
    */
    throw "TODO: reconstruct 0x23252b0";
}
// XP2 pending 0x29074f0
const GameCore::Definition::UnitPromotion * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::Find(const char * t) const {
    /* XP2 assembly
    0x29074f0: push   rbx
    0x29074f1: mov    rbx,rdi
    0x29074f4: mov    rdi,rsi
    0x29074f7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x29074fc: mov    rdi,rbx
    0x29074ff: mov    esi,eax
    0x2907501: pop    rbx
    0x2907502: jmp    1eaa830 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>::Find(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x29074f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>
// XP2 pending 0x2247770
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247770: xorps  xmm0,xmm0
    0x2247773: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247777: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224777b: movups XMMWORD PTR [rdi],xmm0
    0x224777e: ret
    */
    throw "TODO: reconstruct 0x2247770";
}
// XP2 pending 0x2247930
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247930: push   rbx
    0x2247931: mov    rbx,rdi
    0x2247934: call   1f573b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::clear()@plt>
    0x2247939: lea    rdi,[rbx+0x18]
    0x224793d: call   1f00110 <std::__1::__vector_base<GameCore::Definition::UnitReplace*, std::__1::allocator<GameCore::Definition::UnitReplace*> >::~__vector_base()@plt>
    0x2247942: mov    rdi,rbx
    0x2247945: pop    rbx
    0x2247946: jmp    1f00110 <std::__1::__vector_base<GameCore::Definition::UnitReplace*, std::__1::allocator<GameCore::Definition::UnitReplace*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247930";
}
// XP2 pending 0x22a63a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::clear() {
    /* XP2 assembly
    0x22a63a0: push   r15
    0x22a63a2: push   r14
    0x22a63a4: push   rbx
    0x22a63a5: mov    r14,rdi
    0x22a63a8: mov    rbx,QWORD PTR [r14]
    0x22a63ab: mov    r15,QWORD PTR [r14+0x8]
    0x22a63af: cmp    rbx,r15
    0x22a63b2: je     22a63d7
    0x22a63b4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a63c0: mov    rdi,QWORD PTR [rbx]
    0x22a63c3: test   rdi,rdi
    0x22a63c6: je     22a63ce
    0x22a63c8: mov    rax,QWORD PTR [rdi]
    0x22a63cb: call   QWORD PTR [rax+0x8]
    0x22a63ce: add    rbx,0x8
    0x22a63d2: cmp    r15,rbx
    0x22a63d5: jne    22a63c0
    0x22a63d7: mov    rax,QWORD PTR [r14]
    0x22a63da: mov    rcx,QWORD PTR [r14+0x18]
    0x22a63de: mov    QWORD PTR [r14+0x8],rax
    0x22a63e2: mov    QWORD PTR [r14+0x20],rcx
    0x22a63e6: pop    rbx
    0x22a63e7: pop    r14
    0x22a63e9: pop    r15
    0x22a63eb: ret
    */
    throw "TODO: reconstruct 0x22a63a0";
}
// XP2 pending 0x2316220
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2316220: push   r14
    0x2316222: push   rbx
    0x2316223: push   rax
    0x2316224: mov    rbx,rdi
    0x2316227: mov    r14d,esi
    0x231622a: mov    rsi,r14
    0x231622d: call   1f2eac0 <std::__1::vector<GameCore::Definition::UnitReplace*, std::__1::allocator<GameCore::Definition::UnitReplace*> >::reserve(unsigned long)@plt>
    0x2316232: add    rbx,0x18
    0x2316236: mov    rdi,rbx
    0x2316239: mov    rsi,r14
    0x231623c: add    rsp,0x8
    0x2316240: pop    rbx
    0x2316241: pop    r14
    0x2316243: jmp    1f2eac0 <std::__1::vector<GameCore::Definition::UnitReplace*, std::__1::allocator<GameCore::Definition::UnitReplace*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2316220";
}
// XP2 pending 0x2316270
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::push_back(GameCore::Definition::UnitReplace * value) {
    /* XP2 assembly
    0x2316270: push   r14
    0x2316272: push   rbx
    0x2316273: push   rax
    0x2316274: mov    rbx,rdi
    0x2316277: mov    QWORD PTR [rsp],rsi
    0x231627b: test   rsi,rsi
    0x231627e: je     23162c8
    0x2316280: mov    rax,QWORD PTR [rbx+0x8]
    0x2316284: cmp    rax,QWORD PTR [rbx+0x10]
    0x2316288: jae    2316298
    0x231628a: mov    rcx,QWORD PTR [rsp]
    0x231628e: mov    QWORD PTR [rax],rcx
    0x2316291: add    QWORD PTR [rbx+0x8],0x8
    0x2316296: jmp    23162a3
    0x2316298: mov    rsi,rsp
    0x231629b: mov    rdi,rbx
    0x231629e: call   1f3d820 <void std::__1::vector<GameCore::Definition::UnitReplace*, std::__1::allocator<GameCore::Definition::UnitReplace*> >::__emplace_back_slow_path<GameCore::Definition::UnitReplace*&>(GameCore::Definition::UnitReplace*&)@plt>
    0x23162a3: mov    rdi,QWORD PTR [rbx+0x18]
    0x23162a7: mov    rsi,QWORD PTR [rbx+0x20]
    0x23162ab: lea    rbx,[rbx+0x18]
    0x23162af: mov    r14,rsp
    0x23162b2: mov    rdx,r14
    0x23162b5: call   1f5df00 <std::__1::__wrap_iter<GameCore::Definition::UnitReplace**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::UnitReplace**>, GameCore::Definition::UnitReplace*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::push_back(GameCore::Definition::UnitReplace*)::{lambda(GameCore::Definition::UnitReplace const*, GameCore::Definition::UnitReplace const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::UnitReplace**>, std::__1::__wrap_iter<GameCore::Definition::UnitReplace**>, GameCore::Definition::UnitReplace* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::push_back(GameCore::Definition::UnitReplace*)::{lambda(GameCore::Definition::UnitReplace const*, GameCore::Definition::UnitReplace const*)#1})@plt>
    0x23162ba: mov    rdi,rbx
    0x23162bd: mov    rsi,rax
    0x23162c0: mov    rdx,r14
    0x23162c3: call   1eb5e70 <std::__1::__wrap_iter<GameCore::Definition::UnitReplace**> std::__1::vector<GameCore::Definition::UnitReplace*, std::__1::allocator<GameCore::Definition::UnitReplace*> >::emplace<GameCore::Definition::UnitReplace*&>(std::__1::__wrap_iter<GameCore::Definition::UnitReplace* const*>, GameCore::Definition::UnitReplace*&)@plt>
    0x23162c8: add    rsp,0x8
    0x23162cc: pop    rbx
    0x23162cd: pop    r14
    0x23162cf: ret
    */
    throw "TODO: reconstruct 0x2316270";
}
// XP2 pending 0x231f180
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::begin() {
    /* XP2 assembly
    0x231f180: mov    rax,QWORD PTR [rdi]
    0x231f183: ret
    */
    throw "TODO: reconstruct 0x231f180";
}
// XP2 pending 0x231f190
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::end() {
    /* XP2 assembly
    0x231f190: mov    rax,QWORD PTR [rdi+0x8]
    0x231f194: ret
    */
    throw "TODO: reconstruct 0x231f190";
}
// XP2 pending 0x2324530
const GameCore::Definition::UnitReplace * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2324530: push   rbp
    0x2324531: push   r15
    0x2324533: push   r14
    0x2324535: push   rbx
    0x2324536: push   rax
    0x2324537: mov    r15d,esi
    0x232453a: mov    rbx,QWORD PTR [rdi]
    0x232453d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2324541: xor    r14d,r14d
    0x2324544: cmp    rbx,rbp
    0x2324547: je     232456b
    0x2324549: nop    DWORD PTR [rax+0x0]
    0x2324550: mov    rdi,QWORD PTR [rbx]
    0x2324553: call   1f984b0 <GameCore::Definition::UnitReplace::GetDatabaseRowId() const@plt>
    0x2324558: cmp    eax,r15d
    0x232455b: je     2324568
    0x232455d: add    rbx,0x8
    0x2324561: cmp    rbp,rbx
    0x2324564: jne    2324550
    0x2324566: jmp    232456b
    0x2324568: mov    r14,QWORD PTR [rbx]
    0x232456b: mov    rax,r14
    0x232456e: add    rsp,0x8
    0x2324572: pop    rbx
    0x2324573: pop    r14
    0x2324575: pop    r15
    0x2324577: pop    rbp
    0x2324578: ret
    */
    throw "TODO: reconstruct 0x2324530";
}
// XP2 pending 0x2316260
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitReplace>::size() const {
    /* XP2 assembly
    0x2316260: mov    rax,QWORD PTR [rdi+0x8]
    0x2316264: sub    rax,QWORD PTR [rdi]
    0x2316267: shr    rax,0x3
    0x231626b: ret
    */
    throw "TODO: reconstruct 0x2316260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>
// XP2 pending 0x2247680
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247680: xorps  xmm0,xmm0
    0x2247683: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247687: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224768b: movups XMMWORD PTR [rdi],xmm0
    0x224768e: ret
    */
    throw "TODO: reconstruct 0x2247680";
}
// XP2 pending 0x2247b10
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247b10: push   rbx
    0x2247b11: mov    rbx,rdi
    0x2247b14: call   1fb28f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::clear()@plt>
    0x2247b19: lea    rdi,[rbx+0x18]
    0x2247b1d: call   1e0f2d0 <std::__1::__vector_base<GameCore::Definition::Unit_MODE*, std::__1::allocator<GameCore::Definition::Unit_MODE*> >::~__vector_base()@plt>
    0x2247b22: mov    rdi,rbx
    0x2247b25: pop    rbx
    0x2247b26: jmp    1e0f2d0 <std::__1::__vector_base<GameCore::Definition::Unit_MODE*, std::__1::allocator<GameCore::Definition::Unit_MODE*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247b10";
}
// XP2 pending 0x22a5d10
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::clear() {
    /* XP2 assembly
    0x22a5d10: push   r15
    0x22a5d12: push   r14
    0x22a5d14: push   rbx
    0x22a5d15: mov    r14,rdi
    0x22a5d18: mov    rbx,QWORD PTR [r14]
    0x22a5d1b: mov    r15,QWORD PTR [r14+0x8]
    0x22a5d1f: cmp    rbx,r15
    0x22a5d22: je     22a5d47
    0x22a5d24: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5d30: mov    rdi,QWORD PTR [rbx]
    0x22a5d33: test   rdi,rdi
    0x22a5d36: je     22a5d3e
    0x22a5d38: mov    rax,QWORD PTR [rdi]
    0x22a5d3b: call   QWORD PTR [rax+0x8]
    0x22a5d3e: add    rbx,0x8
    0x22a5d42: cmp    r15,rbx
    0x22a5d45: jne    22a5d30
    0x22a5d47: mov    rax,QWORD PTR [r14]
    0x22a5d4a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a5d4e: mov    QWORD PTR [r14+0x8],rax
    0x22a5d52: mov    QWORD PTR [r14+0x20],rcx
    0x22a5d56: pop    rbx
    0x22a5d57: pop    r14
    0x22a5d59: pop    r15
    0x22a5d5b: ret
    */
    throw "TODO: reconstruct 0x22a5d10";
}
// XP2 pending 0x23101c0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::reserve(uint32_t count) {
    /* XP2 assembly
    0x23101c0: push   r14
    0x23101c2: push   rbx
    0x23101c3: push   rax
    0x23101c4: mov    rbx,rdi
    0x23101c7: mov    r14d,esi
    0x23101ca: mov    rsi,r14
    0x23101cd: call   1eac730 <std::__1::vector<GameCore::Definition::Unit_MODE*, std::__1::allocator<GameCore::Definition::Unit_MODE*> >::reserve(unsigned long)@plt>
    0x23101d2: add    rbx,0x18
    0x23101d6: mov    rdi,rbx
    0x23101d9: mov    rsi,r14
    0x23101dc: add    rsp,0x8
    0x23101e0: pop    rbx
    0x23101e1: pop    r14
    0x23101e3: jmp    1eac730 <std::__1::vector<GameCore::Definition::Unit_MODE*, std::__1::allocator<GameCore::Definition::Unit_MODE*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x23101c0";
}
// XP2 pending 0x2310210
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::push_back(GameCore::Definition::Unit_MODE * value) {
    /* XP2 assembly
    0x2310210: push   r14
    0x2310212: push   rbx
    0x2310213: push   rax
    0x2310214: mov    rbx,rdi
    0x2310217: mov    QWORD PTR [rsp],rsi
    0x231021b: test   rsi,rsi
    0x231021e: je     2310268
    0x2310220: mov    rax,QWORD PTR [rbx+0x8]
    0x2310224: cmp    rax,QWORD PTR [rbx+0x10]
    0x2310228: jae    2310238
    0x231022a: mov    rcx,QWORD PTR [rsp]
    0x231022e: mov    QWORD PTR [rax],rcx
    0x2310231: add    QWORD PTR [rbx+0x8],0x8
    0x2310236: jmp    2310243
    0x2310238: mov    rsi,rsp
    0x231023b: mov    rdi,rbx
    0x231023e: call   1f6bb30 <void std::__1::vector<GameCore::Definition::Unit_MODE*, std::__1::allocator<GameCore::Definition::Unit_MODE*> >::__emplace_back_slow_path<GameCore::Definition::Unit_MODE*&>(GameCore::Definition::Unit_MODE*&)@plt>
    0x2310243: mov    rdi,QWORD PTR [rbx+0x18]
    0x2310247: mov    rsi,QWORD PTR [rbx+0x20]
    0x231024b: lea    rbx,[rbx+0x18]
    0x231024f: mov    r14,rsp
    0x2310252: mov    rdx,r14
    0x2310255: call   1f94870 <std::__1::__wrap_iter<GameCore::Definition::Unit_MODE**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Unit_MODE**>, GameCore::Definition::Unit_MODE*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::push_back(GameCore::Definition::Unit_MODE*)::{lambda(GameCore::Definition::Unit_MODE const*, GameCore::Definition::Unit_MODE const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Unit_MODE**>, std::__1::__wrap_iter<GameCore::Definition::Unit_MODE**>, GameCore::Definition::Unit_MODE* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::push_back(GameCore::Definition::Unit_MODE*)::{lambda(GameCore::Definition::Unit_MODE const*, GameCore::Definition::Unit_MODE const*)#1})@plt>
    0x231025a: mov    rdi,rbx
    0x231025d: mov    rsi,rax
    0x2310260: mov    rdx,r14
    0x2310263: call   1e1d640 <std::__1::__wrap_iter<GameCore::Definition::Unit_MODE**> std::__1::vector<GameCore::Definition::Unit_MODE*, std::__1::allocator<GameCore::Definition::Unit_MODE*> >::emplace<GameCore::Definition::Unit_MODE*&>(std::__1::__wrap_iter<GameCore::Definition::Unit_MODE* const*>, GameCore::Definition::Unit_MODE*&)@plt>
    0x2310268: add    rsp,0x8
    0x231026c: pop    rbx
    0x231026d: pop    r14
    0x231026f: ret
    */
    throw "TODO: reconstruct 0x2310210";
}
// XP2 pending 0x231ed00
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::begin() {
    /* XP2 assembly
    0x231ed00: mov    rax,QWORD PTR [rdi]
    0x231ed03: ret
    */
    throw "TODO: reconstruct 0x231ed00";
}
// XP2 pending 0x231ed10
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::end() {
    /* XP2 assembly
    0x231ed10: mov    rax,QWORD PTR [rdi+0x8]
    0x231ed14: ret
    */
    throw "TODO: reconstruct 0x231ed10";
}
// XP2 pending 0x2310200
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_MODE>::size() const {
    /* XP2 assembly
    0x2310200: mov    rax,QWORD PTR [rdi+0x8]
    0x2310204: sub    rax,QWORD PTR [rdi]
    0x2310207: shr    rax,0x3
    0x231020b: ret
    */
    throw "TODO: reconstruct 0x2310200";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>
// XP2 pending 0x22476a0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22476a0: xorps  xmm0,xmm0
    0x22476a3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22476a7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22476ab: movups XMMWORD PTR [rdi],xmm0
    0x22476ae: ret
    */
    throw "TODO: reconstruct 0x22476a0";
}
// XP2 pending 0x2247ad0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247ad0: push   rbx
    0x2247ad1: mov    rbx,rdi
    0x2247ad4: call   1f30c30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::clear()@plt>
    0x2247ad9: lea    rdi,[rbx+0x18]
    0x2247add: call   1e00770 <std::__1::__vector_base<GameCore::Definition::Unit_RockbandResult_XP2*, std::__1::allocator<GameCore::Definition::Unit_RockbandResult_XP2*> >::~__vector_base()@plt>
    0x2247ae2: mov    rdi,rbx
    0x2247ae5: pop    rbx
    0x2247ae6: jmp    1e00770 <std::__1::__vector_base<GameCore::Definition::Unit_RockbandResult_XP2*, std::__1::allocator<GameCore::Definition::Unit_RockbandResult_XP2*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247ad0";
}
// XP2 pending 0x22a5df0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::clear() {
    /* XP2 assembly
    0x22a5df0: push   r15
    0x22a5df2: push   r14
    0x22a5df4: push   rbx
    0x22a5df5: mov    r14,rdi
    0x22a5df8: mov    rbx,QWORD PTR [r14]
    0x22a5dfb: mov    r15,QWORD PTR [r14+0x8]
    0x22a5dff: cmp    rbx,r15
    0x22a5e02: je     22a5e27
    0x22a5e04: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5e10: mov    rdi,QWORD PTR [rbx]
    0x22a5e13: test   rdi,rdi
    0x22a5e16: je     22a5e1e
    0x22a5e18: mov    rax,QWORD PTR [rdi]
    0x22a5e1b: call   QWORD PTR [rax+0x8]
    0x22a5e1e: add    rbx,0x8
    0x22a5e22: cmp    r15,rbx
    0x22a5e25: jne    22a5e10
    0x22a5e27: mov    rax,QWORD PTR [r14]
    0x22a5e2a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a5e2e: mov    QWORD PTR [r14+0x8],rax
    0x22a5e32: mov    QWORD PTR [r14+0x20],rcx
    0x22a5e36: pop    rbx
    0x22a5e37: pop    r14
    0x22a5e39: pop    r15
    0x22a5e3b: ret
    */
    throw "TODO: reconstruct 0x22a5df0";
}
// XP2 pending 0x2310ce0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2310ce0: push   r14
    0x2310ce2: push   rbx
    0x2310ce3: push   rax
    0x2310ce4: mov    rbx,rdi
    0x2310ce7: mov    r14d,esi
    0x2310cea: mov    rsi,r14
    0x2310ced: call   1f2f240 <std::__1::vector<GameCore::Definition::Unit_RockbandResult_XP2*, std::__1::allocator<GameCore::Definition::Unit_RockbandResult_XP2*> >::reserve(unsigned long)@plt>
    0x2310cf2: add    rbx,0x18
    0x2310cf6: mov    rdi,rbx
    0x2310cf9: mov    rsi,r14
    0x2310cfc: add    rsp,0x8
    0x2310d00: pop    rbx
    0x2310d01: pop    r14
    0x2310d03: jmp    1f2f240 <std::__1::vector<GameCore::Definition::Unit_RockbandResult_XP2*, std::__1::allocator<GameCore::Definition::Unit_RockbandResult_XP2*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2310ce0";
}
// XP2 pending 0x2310d30
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::push_back(GameCore::Definition::Unit_RockbandResult_XP2 * value) {
    /* XP2 assembly
    0x2310d30: push   r14
    0x2310d32: push   rbx
    0x2310d33: push   rax
    0x2310d34: mov    rbx,rdi
    0x2310d37: mov    QWORD PTR [rsp],rsi
    0x2310d3b: test   rsi,rsi
    0x2310d3e: je     2310d88
    0x2310d40: mov    rax,QWORD PTR [rbx+0x8]
    0x2310d44: cmp    rax,QWORD PTR [rbx+0x10]
    0x2310d48: jae    2310d58
    0x2310d4a: mov    rcx,QWORD PTR [rsp]
    0x2310d4e: mov    QWORD PTR [rax],rcx
    0x2310d51: add    QWORD PTR [rbx+0x8],0x8
    0x2310d56: jmp    2310d63
    0x2310d58: mov    rsi,rsp
    0x2310d5b: mov    rdi,rbx
    0x2310d5e: call   1fb0380 <void std::__1::vector<GameCore::Definition::Unit_RockbandResult_XP2*, std::__1::allocator<GameCore::Definition::Unit_RockbandResult_XP2*> >::__emplace_back_slow_path<GameCore::Definition::Unit_RockbandResult_XP2*&>(GameCore::Definition::Unit_RockbandResult_XP2*&)@plt>
    0x2310d63: mov    rdi,QWORD PTR [rbx+0x18]
    0x2310d67: mov    rsi,QWORD PTR [rbx+0x20]
    0x2310d6b: lea    rbx,[rbx+0x18]
    0x2310d6f: mov    r14,rsp
    0x2310d72: mov    rdx,r14
    0x2310d75: call   1eeffe0 <std::__1::__wrap_iter<GameCore::Definition::Unit_RockbandResult_XP2**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Unit_RockbandResult_XP2**>, GameCore::Definition::Unit_RockbandResult_XP2*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::push_back(GameCore::Definition::Unit_RockbandResult_XP2*)::{lambda(GameCore::Definition::Unit_RockbandResult_XP2 const*, GameCore::Definition::Unit_RockbandResult_XP2 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Unit_RockbandResult_XP2**>, std::__1::__wrap_iter<GameCore::Definition::Unit_RockbandResult_XP2**>, GameCore::Definition::Unit_RockbandResult_XP2* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::push_back(GameCore::Definition::Unit_RockbandResult_XP2*)::{lambda(GameCore::Definition::Unit_RockbandResult_XP2 const*, GameCore::Definition::Unit_RockbandResult_XP2 const*)#1})@plt>
    0x2310d7a: mov    rdi,rbx
    0x2310d7d: mov    rsi,rax
    0x2310d80: mov    rdx,r14
    0x2310d83: call   1f96090 <std::__1::__wrap_iter<GameCore::Definition::Unit_RockbandResult_XP2**> std::__1::vector<GameCore::Definition::Unit_RockbandResult_XP2*, std::__1::allocator<GameCore::Definition::Unit_RockbandResult_XP2*> >::emplace<GameCore::Definition::Unit_RockbandResult_XP2*&>(std::__1::__wrap_iter<GameCore::Definition::Unit_RockbandResult_XP2* const*>, GameCore::Definition::Unit_RockbandResult_XP2*&)@plt>
    0x2310d88: add    rsp,0x8
    0x2310d8c: pop    rbx
    0x2310d8d: pop    r14
    0x2310d8f: ret
    */
    throw "TODO: reconstruct 0x2310d30";
}
// XP2 pending 0x231ed90
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::begin() {
    /* XP2 assembly
    0x231ed90: mov    rax,QWORD PTR [rdi]
    0x231ed93: ret
    */
    throw "TODO: reconstruct 0x231ed90";
}
// XP2 pending 0x2bf3d50
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::begin() const {
    /* XP2 assembly
    0x2bf3d50: mov    rax,QWORD PTR [rdi]
    0x2bf3d53: ret
    */
    throw "TODO: reconstruct 0x2bf3d50";
}
// XP2 pending 0x231eda0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::end() {
    /* XP2 assembly
    0x231eda0: mov    rax,QWORD PTR [rdi+0x8]
    0x231eda4: ret
    */
    throw "TODO: reconstruct 0x231eda0";
}
// XP2 pending 0x2bf3d60
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::end() const {
    /* XP2 assembly
    0x2bf3d60: mov    rax,QWORD PTR [rdi+0x8]
    0x2bf3d64: ret
    */
    throw "TODO: reconstruct 0x2bf3d60";
}
// XP2 pending 0x295e150
const GameCore::Definition::Unit_RockbandResult_XP2 * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::At(uint32_t index) const {
    /* XP2 assembly
    0x295e150: mov    eax,esi
    0x295e152: mov    rcx,QWORD PTR [rdi+0x8]
    0x295e156: sub    rcx,QWORD PTR [rdi]
    0x295e159: sar    rcx,0x3
    0x295e15d: cmp    rcx,rax
    0x295e160: jbe    295e16a
    0x295e162: mov    rcx,QWORD PTR [rdi]
    0x295e165: mov    rax,QWORD PTR [rcx+rax*8]
    0x295e169: ret
    0x295e16a: xor    eax,eax
    0x295e16c: ret
    */
    throw "TODO: reconstruct 0x295e150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>
// XP2 pending 0x22476b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22476b0: xorps  xmm0,xmm0
    0x22476b3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22476b7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22476bb: movups XMMWORD PTR [rdi],xmm0
    0x22476be: ret
    */
    throw "TODO: reconstruct 0x22476b0";
}
// XP2 pending 0x2247ab0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247ab0: push   rbx
    0x2247ab1: mov    rbx,rdi
    0x2247ab4: call   1ec6800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::clear()@plt>
    0x2247ab9: lea    rdi,[rbx+0x18]
    0x2247abd: call   1ea02d0 <std::__1::__vector_base<GameCore::Definition::Unit_XP2*, std::__1::allocator<GameCore::Definition::Unit_XP2*> >::~__vector_base()@plt>
    0x2247ac2: mov    rdi,rbx
    0x2247ac5: pop    rbx
    0x2247ac6: jmp    1ea02d0 <std::__1::__vector_base<GameCore::Definition::Unit_XP2*, std::__1::allocator<GameCore::Definition::Unit_XP2*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247ab0";
}
// XP2 pending 0x22a5e60
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::clear() {
    /* XP2 assembly
    0x22a5e60: push   r15
    0x22a5e62: push   r14
    0x22a5e64: push   rbx
    0x22a5e65: mov    r14,rdi
    0x22a5e68: mov    rbx,QWORD PTR [r14]
    0x22a5e6b: mov    r15,QWORD PTR [r14+0x8]
    0x22a5e6f: cmp    rbx,r15
    0x22a5e72: je     22a5e97
    0x22a5e74: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5e80: mov    rdi,QWORD PTR [rbx]
    0x22a5e83: test   rdi,rdi
    0x22a5e86: je     22a5e8e
    0x22a5e88: mov    rax,QWORD PTR [rdi]
    0x22a5e8b: call   QWORD PTR [rax+0x8]
    0x22a5e8e: add    rbx,0x8
    0x22a5e92: cmp    r15,rbx
    0x22a5e95: jne    22a5e80
    0x22a5e97: mov    rax,QWORD PTR [r14]
    0x22a5e9a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a5e9e: mov    QWORD PTR [r14+0x8],rax
    0x22a5ea2: mov    QWORD PTR [r14+0x20],rcx
    0x22a5ea6: pop    rbx
    0x22a5ea7: pop    r14
    0x22a5ea9: pop    r15
    0x22a5eab: ret
    */
    throw "TODO: reconstruct 0x22a5e60";
}
// XP2 pending 0x2311510
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2311510: push   r14
    0x2311512: push   rbx
    0x2311513: push   rax
    0x2311514: mov    rbx,rdi
    0x2311517: mov    r14d,esi
    0x231151a: mov    rsi,r14
    0x231151d: call   1e6f450 <std::__1::vector<GameCore::Definition::Unit_XP2*, std::__1::allocator<GameCore::Definition::Unit_XP2*> >::reserve(unsigned long)@plt>
    0x2311522: add    rbx,0x18
    0x2311526: mov    rdi,rbx
    0x2311529: mov    rsi,r14
    0x231152c: add    rsp,0x8
    0x2311530: pop    rbx
    0x2311531: pop    r14
    0x2311533: jmp    1e6f450 <std::__1::vector<GameCore::Definition::Unit_XP2*, std::__1::allocator<GameCore::Definition::Unit_XP2*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2311510";
}
// XP2 pending 0x2311560
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::push_back(GameCore::Definition::Unit_XP2 * value) {
    /* XP2 assembly
    0x2311560: push   r14
    0x2311562: push   rbx
    0x2311563: push   rax
    0x2311564: mov    rbx,rdi
    0x2311567: mov    QWORD PTR [rsp],rsi
    0x231156b: test   rsi,rsi
    0x231156e: je     23115b8
    0x2311570: mov    rax,QWORD PTR [rbx+0x8]
    0x2311574: cmp    rax,QWORD PTR [rbx+0x10]
    0x2311578: jae    2311588
    0x231157a: mov    rcx,QWORD PTR [rsp]
    0x231157e: mov    QWORD PTR [rax],rcx
    0x2311581: add    QWORD PTR [rbx+0x8],0x8
    0x2311586: jmp    2311593
    0x2311588: mov    rsi,rsp
    0x231158b: mov    rdi,rbx
    0x231158e: call   1f4e280 <void std::__1::vector<GameCore::Definition::Unit_XP2*, std::__1::allocator<GameCore::Definition::Unit_XP2*> >::__emplace_back_slow_path<GameCore::Definition::Unit_XP2*&>(GameCore::Definition::Unit_XP2*&)@plt>
    0x2311593: mov    rdi,QWORD PTR [rbx+0x18]
    0x2311597: mov    rsi,QWORD PTR [rbx+0x20]
    0x231159b: lea    rbx,[rbx+0x18]
    0x231159f: mov    r14,rsp
    0x23115a2: mov    rdx,r14
    0x23115a5: call   1e931e0 <std::__1::__wrap_iter<GameCore::Definition::Unit_XP2**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Unit_XP2**>, GameCore::Definition::Unit_XP2*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::push_back(GameCore::Definition::Unit_XP2*)::{lambda(GameCore::Definition::Unit_XP2 const*, GameCore::Definition::Unit_XP2 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Unit_XP2**>, std::__1::__wrap_iter<GameCore::Definition::Unit_XP2**>, GameCore::Definition::Unit_XP2* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::push_back(GameCore::Definition::Unit_XP2*)::{lambda(GameCore::Definition::Unit_XP2 const*, GameCore::Definition::Unit_XP2 const*)#1})@plt>
    0x23115aa: mov    rdi,rbx
    0x23115ad: mov    rsi,rax
    0x23115b0: mov    rdx,r14
    0x23115b3: call   1e8af00 <std::__1::__wrap_iter<GameCore::Definition::Unit_XP2**> std::__1::vector<GameCore::Definition::Unit_XP2*, std::__1::allocator<GameCore::Definition::Unit_XP2*> >::emplace<GameCore::Definition::Unit_XP2*&>(std::__1::__wrap_iter<GameCore::Definition::Unit_XP2* const*>, GameCore::Definition::Unit_XP2*&)@plt>
    0x23115b8: add    rsp,0x8
    0x23115bc: pop    rbx
    0x23115bd: pop    r14
    0x23115bf: ret
    */
    throw "TODO: reconstruct 0x2311560";
}
// XP2 pending 0x231edf0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::begin() {
    /* XP2 assembly
    0x231edf0: mov    rax,QWORD PTR [rdi]
    0x231edf3: ret
    */
    throw "TODO: reconstruct 0x231edf0";
}
// XP2 pending 0x231ee00
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::end() {
    /* XP2 assembly
    0x231ee00: mov    rax,QWORD PTR [rdi+0x8]
    0x231ee04: ret
    */
    throw "TODO: reconstruct 0x231ee00";
}
// XP2 pending 0x21d6370
const GameCore::Definition::Unit_XP2 * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::Find(const char * t) const {
    /* XP2 assembly
    0x21d6370: push   rbx
    0x21d6371: mov    rbx,rdi
    0x21d6374: mov    rdi,rsi
    0x21d6377: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21d637c: mov    rdi,rbx
    0x21d637f: mov    esi,eax
    0x21d6381: pop    rbx
    0x21d6382: jmp    1e53c00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::Find(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x21d6370";
}
// XP2 pending 0x2311550
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::size() const {
    /* XP2 assembly
    0x2311550: mov    rax,QWORD PTR [rdi+0x8]
    0x2311554: sub    rax,QWORD PTR [rdi]
    0x2311557: shr    rax,0x3
    0x231155b: ret
    */
    throw "TODO: reconstruct 0x2311550";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>
// XP2 pending 0x22477b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22477b0: xorps  xmm0,xmm0
    0x22477b3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22477b7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22477bb: movups XMMWORD PTR [rdi],xmm0
    0x22477be: ret
    */
    throw "TODO: reconstruct 0x22477b0";
}
// XP2 pending 0x22478b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22478b0: push   rbx
    0x22478b1: mov    rbx,rdi
    0x22478b4: call   1efaf50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::clear()@plt>
    0x22478b9: lea    rdi,[rbx+0x18]
    0x22478bd: call   1ea9ed0 <std::__1::__vector_base<GameCore::Definition::Visibility*, std::__1::allocator<GameCore::Definition::Visibility*> >::~__vector_base()@plt>
    0x22478c2: mov    rdi,rbx
    0x22478c5: pop    rbx
    0x22478c6: jmp    1ea9ed0 <std::__1::__vector_base<GameCore::Definition::Visibility*, std::__1::allocator<GameCore::Definition::Visibility*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22478b0";
}
// XP2 pending 0x22a6560
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::clear() {
    /* XP2 assembly
    0x22a6560: push   r15
    0x22a6562: push   r14
    0x22a6564: push   rbx
    0x22a6565: mov    r14,rdi
    0x22a6568: mov    rbx,QWORD PTR [r14]
    0x22a656b: mov    r15,QWORD PTR [r14+0x8]
    0x22a656f: cmp    rbx,r15
    0x22a6572: je     22a6597
    0x22a6574: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a6580: mov    rdi,QWORD PTR [rbx]
    0x22a6583: test   rdi,rdi
    0x22a6586: je     22a658e
    0x22a6588: mov    rax,QWORD PTR [rdi]
    0x22a658b: call   QWORD PTR [rax+0x8]
    0x22a658e: add    rbx,0x8
    0x22a6592: cmp    r15,rbx
    0x22a6595: jne    22a6580
    0x22a6597: mov    rax,QWORD PTR [r14]
    0x22a659a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a659e: mov    QWORD PTR [r14+0x8],rax
    0x22a65a2: mov    QWORD PTR [r14+0x20],rcx
    0x22a65a6: pop    rbx
    0x22a65a7: pop    r14
    0x22a65a9: pop    r15
    0x22a65ab: ret
    */
    throw "TODO: reconstruct 0x22a6560";
}
// XP2 pending 0x2317880
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2317880: push   r14
    0x2317882: push   rbx
    0x2317883: push   rax
    0x2317884: mov    rbx,rdi
    0x2317887: mov    r14d,esi
    0x231788a: mov    rsi,r14
    0x231788d: call   1edd990 <std::__1::vector<GameCore::Definition::Visibility*, std::__1::allocator<GameCore::Definition::Visibility*> >::reserve(unsigned long)@plt>
    0x2317892: add    rbx,0x18
    0x2317896: mov    rdi,rbx
    0x2317899: mov    rsi,r14
    0x231789c: add    rsp,0x8
    0x23178a0: pop    rbx
    0x23178a1: pop    r14
    0x23178a3: jmp    1edd990 <std::__1::vector<GameCore::Definition::Visibility*, std::__1::allocator<GameCore::Definition::Visibility*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2317880";
}
// XP2 pending 0x23178d0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::push_back(GameCore::Definition::Visibility * value) {
    /* XP2 assembly
    0x23178d0: push   r14
    0x23178d2: push   rbx
    0x23178d3: push   rax
    0x23178d4: mov    rbx,rdi
    0x23178d7: mov    QWORD PTR [rsp],rsi
    0x23178db: test   rsi,rsi
    0x23178de: je     2317928
    0x23178e0: mov    rax,QWORD PTR [rbx+0x8]
    0x23178e4: cmp    rax,QWORD PTR [rbx+0x10]
    0x23178e8: jae    23178f8
    0x23178ea: mov    rcx,QWORD PTR [rsp]
    0x23178ee: mov    QWORD PTR [rax],rcx
    0x23178f1: add    QWORD PTR [rbx+0x8],0x8
    0x23178f6: jmp    2317903
    0x23178f8: mov    rsi,rsp
    0x23178fb: mov    rdi,rbx
    0x23178fe: call   1e64ab0 <void std::__1::vector<GameCore::Definition::Visibility*, std::__1::allocator<GameCore::Definition::Visibility*> >::__emplace_back_slow_path<GameCore::Definition::Visibility*&>(GameCore::Definition::Visibility*&)@plt>
    0x2317903: mov    rdi,QWORD PTR [rbx+0x18]
    0x2317907: mov    rsi,QWORD PTR [rbx+0x20]
    0x231790b: lea    rbx,[rbx+0x18]
    0x231790f: mov    r14,rsp
    0x2317912: mov    rdx,r14
    0x2317915: call   1f912e0 <std::__1::__wrap_iter<GameCore::Definition::Visibility**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Visibility**>, GameCore::Definition::Visibility*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::push_back(GameCore::Definition::Visibility*)::{lambda(GameCore::Definition::Visibility const*, GameCore::Definition::Visibility const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Visibility**>, std::__1::__wrap_iter<GameCore::Definition::Visibility**>, GameCore::Definition::Visibility* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::push_back(GameCore::Definition::Visibility*)::{lambda(GameCore::Definition::Visibility const*, GameCore::Definition::Visibility const*)#1})@plt>
    0x231791a: mov    rdi,rbx
    0x231791d: mov    rsi,rax
    0x2317920: mov    rdx,r14
    0x2317923: call   1e37d80 <std::__1::__wrap_iter<GameCore::Definition::Visibility**> std::__1::vector<GameCore::Definition::Visibility*, std::__1::allocator<GameCore::Definition::Visibility*> >::emplace<GameCore::Definition::Visibility*&>(std::__1::__wrap_iter<GameCore::Definition::Visibility* const*>, GameCore::Definition::Visibility*&)@plt>
    0x2317928: add    rsp,0x8
    0x231792c: pop    rbx
    0x231792d: pop    r14
    0x231792f: ret
    */
    throw "TODO: reconstruct 0x23178d0";
}
// XP2 pending 0x231f2a0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::begin() {
    /* XP2 assembly
    0x231f2a0: mov    rax,QWORD PTR [rdi]
    0x231f2a3: ret
    */
    throw "TODO: reconstruct 0x231f2a0";
}
// XP2 pending 0x231f2b0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::end() {
    /* XP2 assembly
    0x231f2b0: mov    rax,QWORD PTR [rdi+0x8]
    0x231f2b4: ret
    */
    throw "TODO: reconstruct 0x231f2b0";
}
// XP2 pending 0x229c5f0
const GameCore::Definition::Visibility * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x229c5f0: push   rbp
    0x229c5f1: push   r15
    0x229c5f3: push   r14
    0x229c5f5: push   rbx
    0x229c5f6: push   rax
    0x229c5f7: mov    r15d,esi
    0x229c5fa: mov    rbx,QWORD PTR [rdi]
    0x229c5fd: mov    rbp,QWORD PTR [rdi+0x8]
    0x229c601: xor    r14d,r14d
    0x229c604: cmp    rbx,rbp
    0x229c607: je     229c62b
    0x229c609: nop    DWORD PTR [rax+0x0]
    0x229c610: mov    rdi,QWORD PTR [rbx]
    0x229c613: call   1e0b9c0 <GameCore::Definition::Visibility::GetDatabaseRowId() const@plt>
    0x229c618: cmp    eax,r15d
    0x229c61b: je     229c628
    0x229c61d: add    rbx,0x8
    0x229c621: cmp    rbp,rbx
    0x229c624: jne    229c610
    0x229c626: jmp    229c62b
    0x229c628: mov    r14,QWORD PTR [rbx]
    0x229c62b: mov    rax,r14
    0x229c62e: add    rsp,0x8
    0x229c632: pop    rbx
    0x229c633: pop    r14
    0x229c635: pop    r15
    0x229c637: pop    rbp
    0x229c638: ret
    */
    throw "TODO: reconstruct 0x229c5f0";
}
// XP2 pending 0x23178c0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility>::size() const {
    /* XP2 assembly
    0x23178c0: mov    rax,QWORD PTR [rdi+0x8]
    0x23178c4: sub    rax,QWORD PTR [rdi]
    0x23178c7: shr    rax,0x3
    0x23178cb: ret
    */
    throw "TODO: reconstruct 0x23178c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>
// XP2 pending 0x22477c0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22477c0: xorps  xmm0,xmm0
    0x22477c3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22477c7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22477cb: movups XMMWORD PTR [rdi],xmm0
    0x22477ce: ret
    */
    throw "TODO: reconstruct 0x22477c0";
}
// XP2 pending 0x2247890
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247890: push   rbx
    0x2247891: mov    rbx,rdi
    0x2247894: call   1f33e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::clear()@plt>
    0x2247899: lea    rdi,[rbx+0x18]
    0x224789d: call   1ea8600 <std::__1::__vector_base<GameCore::Definition::Visibility_XP2*, std::__1::allocator<GameCore::Definition::Visibility_XP2*> >::~__vector_base()@plt>
    0x22478a2: mov    rdi,rbx
    0x22478a5: pop    rbx
    0x22478a6: jmp    1ea8600 <std::__1::__vector_base<GameCore::Definition::Visibility_XP2*, std::__1::allocator<GameCore::Definition::Visibility_XP2*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247890";
}
// XP2 pending 0x22a65d0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::clear() {
    /* XP2 assembly
    0x22a65d0: push   r15
    0x22a65d2: push   r14
    0x22a65d4: push   rbx
    0x22a65d5: mov    r14,rdi
    0x22a65d8: mov    rbx,QWORD PTR [r14]
    0x22a65db: mov    r15,QWORD PTR [r14+0x8]
    0x22a65df: cmp    rbx,r15
    0x22a65e2: je     22a6607
    0x22a65e4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a65f0: mov    rdi,QWORD PTR [rbx]
    0x22a65f3: test   rdi,rdi
    0x22a65f6: je     22a65fe
    0x22a65f8: mov    rax,QWORD PTR [rdi]
    0x22a65fb: call   QWORD PTR [rax+0x8]
    0x22a65fe: add    rbx,0x8
    0x22a6602: cmp    r15,rbx
    0x22a6605: jne    22a65f0
    0x22a6607: mov    rax,QWORD PTR [r14]
    0x22a660a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a660e: mov    QWORD PTR [r14+0x8],rax
    0x22a6612: mov    QWORD PTR [r14+0x20],rcx
    0x22a6616: pop    rbx
    0x22a6617: pop    r14
    0x22a6619: pop    r15
    0x22a661b: ret
    */
    throw "TODO: reconstruct 0x22a65d0";
}
// XP2 pending 0x23180b0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::reserve(uint32_t count) {
    /* XP2 assembly
    0x23180b0: push   r14
    0x23180b2: push   rbx
    0x23180b3: push   rax
    0x23180b4: mov    rbx,rdi
    0x23180b7: mov    r14d,esi
    0x23180ba: mov    rsi,r14
    0x23180bd: call   1e64c10 <std::__1::vector<GameCore::Definition::Visibility_XP2*, std::__1::allocator<GameCore::Definition::Visibility_XP2*> >::reserve(unsigned long)@plt>
    0x23180c2: add    rbx,0x18
    0x23180c6: mov    rdi,rbx
    0x23180c9: mov    rsi,r14
    0x23180cc: add    rsp,0x8
    0x23180d0: pop    rbx
    0x23180d1: pop    r14
    0x23180d3: jmp    1e64c10 <std::__1::vector<GameCore::Definition::Visibility_XP2*, std::__1::allocator<GameCore::Definition::Visibility_XP2*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x23180b0";
}
// XP2 pending 0x2318100
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::push_back(GameCore::Definition::Visibility_XP2 * value) {
    /* XP2 assembly
    0x2318100: push   r14
    0x2318102: push   rbx
    0x2318103: push   rax
    0x2318104: mov    rbx,rdi
    0x2318107: mov    QWORD PTR [rsp],rsi
    0x231810b: test   rsi,rsi
    0x231810e: je     2318158
    0x2318110: mov    rax,QWORD PTR [rbx+0x8]
    0x2318114: cmp    rax,QWORD PTR [rbx+0x10]
    0x2318118: jae    2318128
    0x231811a: mov    rcx,QWORD PTR [rsp]
    0x231811e: mov    QWORD PTR [rax],rcx
    0x2318121: add    QWORD PTR [rbx+0x8],0x8
    0x2318126: jmp    2318133
    0x2318128: mov    rsi,rsp
    0x231812b: mov    rdi,rbx
    0x231812e: call   1f17450 <void std::__1::vector<GameCore::Definition::Visibility_XP2*, std::__1::allocator<GameCore::Definition::Visibility_XP2*> >::__emplace_back_slow_path<GameCore::Definition::Visibility_XP2*&>(GameCore::Definition::Visibility_XP2*&)@plt>
    0x2318133: mov    rdi,QWORD PTR [rbx+0x18]
    0x2318137: mov    rsi,QWORD PTR [rbx+0x20]
    0x231813b: lea    rbx,[rbx+0x18]
    0x231813f: mov    r14,rsp
    0x2318142: mov    rdx,r14
    0x2318145: call   1ec3c10 <std::__1::__wrap_iter<GameCore::Definition::Visibility_XP2**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Visibility_XP2**>, GameCore::Definition::Visibility_XP2*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::push_back(GameCore::Definition::Visibility_XP2*)::{lambda(GameCore::Definition::Visibility_XP2 const*, GameCore::Definition::Visibility_XP2 const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Visibility_XP2**>, std::__1::__wrap_iter<GameCore::Definition::Visibility_XP2**>, GameCore::Definition::Visibility_XP2* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::push_back(GameCore::Definition::Visibility_XP2*)::{lambda(GameCore::Definition::Visibility_XP2 const*, GameCore::Definition::Visibility_XP2 const*)#1})@plt>
    0x231814a: mov    rdi,rbx
    0x231814d: mov    rsi,rax
    0x2318150: mov    rdx,r14
    0x2318153: call   1e56510 <std::__1::__wrap_iter<GameCore::Definition::Visibility_XP2**> std::__1::vector<GameCore::Definition::Visibility_XP2*, std::__1::allocator<GameCore::Definition::Visibility_XP2*> >::emplace<GameCore::Definition::Visibility_XP2*&>(std::__1::__wrap_iter<GameCore::Definition::Visibility_XP2* const*>, GameCore::Definition::Visibility_XP2*&)@plt>
    0x2318158: add    rsp,0x8
    0x231815c: pop    rbx
    0x231815d: pop    r14
    0x231815f: ret
    */
    throw "TODO: reconstruct 0x2318100";
}
// XP2 pending 0x231f300
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::begin() {
    /* XP2 assembly
    0x231f300: mov    rax,QWORD PTR [rdi]
    0x231f303: ret
    */
    throw "TODO: reconstruct 0x231f300";
}
// XP2 pending 0x231f310
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::end() {
    /* XP2 assembly
    0x231f310: mov    rax,QWORD PTR [rdi+0x8]
    0x231f314: ret
    */
    throw "TODO: reconstruct 0x231f310";
}
// XP2 pending 0x23180f0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Visibility_XP2>::size() const {
    /* XP2 assembly
    0x23180f0: mov    rax,QWORD PTR [rdi+0x8]
    0x23180f4: sub    rax,QWORD PTR [rdi]
    0x23180f7: shr    rax,0x3
    0x23180fb: ret
    */
    throw "TODO: reconstruct 0x23180f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>
// XP2 pending 0x22477d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22477d0: xorps  xmm0,xmm0
    0x22477d3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22477d7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22477db: movups XMMWORD PTR [rdi],xmm0
    0x22477de: ret
    */
    throw "TODO: reconstruct 0x22477d0";
}
// XP2 pending 0x2247870
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247870: push   rbx
    0x2247871: mov    rbx,rdi
    0x2247874: call   1f9a440 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::clear()@plt>
    0x2247879: lea    rdi,[rbx+0x18]
    0x224787d: call   1efb3a0 <std::__1::__vector_base<GameCore::Definition::VotingBlocker*, std::__1::allocator<GameCore::Definition::VotingBlocker*> >::~__vector_base()@plt>
    0x2247882: mov    rdi,rbx
    0x2247885: pop    rbx
    0x2247886: jmp    1efb3a0 <std::__1::__vector_base<GameCore::Definition::VotingBlocker*, std::__1::allocator<GameCore::Definition::VotingBlocker*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247870";
}
// XP2 pending 0x22a6640
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::clear() {
    /* XP2 assembly
    0x22a6640: push   r15
    0x22a6642: push   r14
    0x22a6644: push   rbx
    0x22a6645: mov    r14,rdi
    0x22a6648: mov    rbx,QWORD PTR [r14]
    0x22a664b: mov    r15,QWORD PTR [r14+0x8]
    0x22a664f: cmp    rbx,r15
    0x22a6652: je     22a6677
    0x22a6654: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a6660: mov    rdi,QWORD PTR [rbx]
    0x22a6663: test   rdi,rdi
    0x22a6666: je     22a666e
    0x22a6668: mov    rax,QWORD PTR [rdi]
    0x22a666b: call   QWORD PTR [rax+0x8]
    0x22a666e: add    rbx,0x8
    0x22a6672: cmp    r15,rbx
    0x22a6675: jne    22a6660
    0x22a6677: mov    rax,QWORD PTR [r14]
    0x22a667a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a667e: mov    QWORD PTR [r14+0x8],rax
    0x22a6682: mov    QWORD PTR [r14+0x20],rcx
    0x22a6686: pop    rbx
    0x22a6687: pop    r14
    0x22a6689: pop    r15
    0x22a668b: ret
    */
    throw "TODO: reconstruct 0x22a6640";
}
// XP2 pending 0x23188e0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::reserve(uint32_t count) {
    /* XP2 assembly
    0x23188e0: push   r14
    0x23188e2: push   rbx
    0x23188e3: push   rax
    0x23188e4: mov    rbx,rdi
    0x23188e7: mov    r14d,esi
    0x23188ea: mov    rsi,r14
    0x23188ed: call   1ef1d10 <std::__1::vector<GameCore::Definition::VotingBlocker*, std::__1::allocator<GameCore::Definition::VotingBlocker*> >::reserve(unsigned long)@plt>
    0x23188f2: add    rbx,0x18
    0x23188f6: mov    rdi,rbx
    0x23188f9: mov    rsi,r14
    0x23188fc: add    rsp,0x8
    0x2318900: pop    rbx
    0x2318901: pop    r14
    0x2318903: jmp    1ef1d10 <std::__1::vector<GameCore::Definition::VotingBlocker*, std::__1::allocator<GameCore::Definition::VotingBlocker*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x23188e0";
}
// XP2 pending 0x2318930
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::push_back(GameCore::Definition::VotingBlocker * value) {
    /* XP2 assembly
    0x2318930: push   r14
    0x2318932: push   rbx
    0x2318933: push   rax
    0x2318934: mov    rbx,rdi
    0x2318937: mov    QWORD PTR [rsp],rsi
    0x231893b: test   rsi,rsi
    0x231893e: je     2318988
    0x2318940: mov    rax,QWORD PTR [rbx+0x8]
    0x2318944: cmp    rax,QWORD PTR [rbx+0x10]
    0x2318948: jae    2318958
    0x231894a: mov    rcx,QWORD PTR [rsp]
    0x231894e: mov    QWORD PTR [rax],rcx
    0x2318951: add    QWORD PTR [rbx+0x8],0x8
    0x2318956: jmp    2318963
    0x2318958: mov    rsi,rsp
    0x231895b: mov    rdi,rbx
    0x231895e: call   1e33040 <void std::__1::vector<GameCore::Definition::VotingBlocker*, std::__1::allocator<GameCore::Definition::VotingBlocker*> >::__emplace_back_slow_path<GameCore::Definition::VotingBlocker*&>(GameCore::Definition::VotingBlocker*&)@plt>
    0x2318963: mov    rdi,QWORD PTR [rbx+0x18]
    0x2318967: mov    rsi,QWORD PTR [rbx+0x20]
    0x231896b: lea    rbx,[rbx+0x18]
    0x231896f: mov    r14,rsp
    0x2318972: mov    rdx,r14
    0x2318975: call   1fb6390 <std::__1::__wrap_iter<GameCore::Definition::VotingBlocker**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::VotingBlocker**>, GameCore::Definition::VotingBlocker*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::push_back(GameCore::Definition::VotingBlocker*)::{lambda(GameCore::Definition::VotingBlocker const*, GameCore::Definition::VotingBlocker const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::VotingBlocker**>, std::__1::__wrap_iter<GameCore::Definition::VotingBlocker**>, GameCore::Definition::VotingBlocker* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::push_back(GameCore::Definition::VotingBlocker*)::{lambda(GameCore::Definition::VotingBlocker const*, GameCore::Definition::VotingBlocker const*)#1})@plt>
    0x231897a: mov    rdi,rbx
    0x231897d: mov    rsi,rax
    0x2318980: mov    rdx,r14
    0x2318983: call   1e5d1d0 <std::__1::__wrap_iter<GameCore::Definition::VotingBlocker**> std::__1::vector<GameCore::Definition::VotingBlocker*, std::__1::allocator<GameCore::Definition::VotingBlocker*> >::emplace<GameCore::Definition::VotingBlocker*&>(std::__1::__wrap_iter<GameCore::Definition::VotingBlocker* const*>, GameCore::Definition::VotingBlocker*&)@plt>
    0x2318988: add    rsp,0x8
    0x231898c: pop    rbx
    0x231898d: pop    r14
    0x231898f: ret
    */
    throw "TODO: reconstruct 0x2318930";
}
// XP2 pending 0x231f360
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::begin() {
    /* XP2 assembly
    0x231f360: mov    rax,QWORD PTR [rdi]
    0x231f363: ret
    */
    throw "TODO: reconstruct 0x231f360";
}
// XP2 pending 0x231f370
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::end() {
    /* XP2 assembly
    0x231f370: mov    rax,QWORD PTR [rdi+0x8]
    0x231f374: ret
    */
    throw "TODO: reconstruct 0x231f370";
}
// XP2 pending 0x2038e50
const GameCore::Definition::VotingBlocker * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::Find(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x2038e50: push   r15
    0x2038e52: push   r14
    0x2038e54: push   rbx
    0x2038e55: sub    rsp,0x10
    0x2038e59: mov    r14,rdi
    0x2038e5c: mov    DWORD PTR [rsp+0xc],esi
    0x2038e60: mov    ebx,esi
    0x2038e62: mov    rax,QWORD PTR [r14+0x8]
    0x2038e66: sub    rax,QWORD PTR [r14]
    0x2038e69: sar    rax,0x3
    0x2038e6d: cmp    rax,rbx
    0x2038e70: jbe    2038e7b
    0x2038e72: shl    rbx,0x3
    0x2038e76: add    rbx,QWORD PTR [r14]
    0x2038e79: jmp    2038eac
    0x2038e7b: mov    rdi,QWORD PTR [r14+0x18]
    0x2038e7f: mov    rsi,QWORD PTR [r14+0x20]
    0x2038e83: lea    r15,[rsp+0xc]
    0x2038e88: mov    rdx,r15
    0x2038e8b: call   1f8a7f0 <std::__1::__wrap_iter<GameCore::Definition::VotingBlocker* const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::VotingBlocker* const*>, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::Find(unsigned int) const::{lambda(GameCore::Definition::VotingBlocker const*, unsigned int)#1}>(std::__1::__wrap_iter<GameCore::Definition::VotingBlocker* const*>, std::__1::__wrap_iter<GameCore::Definition::VotingBlocker* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::Find(unsigned int) const::{lambda(GameCore::Definition::VotingBlocker const*, unsigned int)#1})@plt>
    0x2038e90: mov    rbx,rax
    0x2038e93: mov    rsi,QWORD PTR [r14+0x20]
    0x2038e97: lea    rcx,[rsp+0x8]
    0x2038e9c: mov    rdi,rbx
    0x2038e9f: mov    rdx,r15
    0x2038ea2: call   1e5ded0 <std::__1::__wrap_iter<GameCore::Definition::VotingBlocker* const*> std::__1::__upper_bound<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::VotingBlocker const*)#1}&, std::__1::__wrap_iter<GameCore::Definition::VotingBlocker* const*>, unsigned int>(std::__1::__wrap_iter<GameCore::Definition::VotingBlocker* const*>, std::__1::__wrap_iter<GameCore::Definition::VotingBlocker* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::VotingBlocker const*)#1}&)@plt>
    0x2038ea7: cmp    rbx,rax
    0x2038eaa: je     2038eb1
    0x2038eac: mov    rax,QWORD PTR [rbx]
    0x2038eaf: jmp    2038eb3
    0x2038eb1: xor    eax,eax
    0x2038eb3: add    rsp,0x10
    0x2038eb7: pop    rbx
    0x2038eb8: pop    r14
    0x2038eba: pop    r15
    0x2038ebc: ret
    */
    throw "TODO: reconstruct 0x2038e50";
}
// XP2 pending 0x2318920
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::size() const {
    /* XP2 assembly
    0x2318920: mov    rax,QWORD PTR [rdi+0x8]
    0x2318924: sub    rax,QWORD PTR [rdi]
    0x2318927: shr    rax,0x3
    0x231892b: ret
    */
    throw "TODO: reconstruct 0x2318920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>
// XP2 pending 0x22477f0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22477f0: xorps  xmm0,xmm0
    0x22477f3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22477f7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22477fb: movups XMMWORD PTR [rdi],xmm0
    0x22477fe: ret
    */
    throw "TODO: reconstruct 0x22477f0";
}
// XP2 pending 0x2247830
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247830: push   rbx
    0x2247831: mov    rbx,rdi
    0x2247834: call   1eb1f90 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::clear()@plt>
    0x2247839: lea    rdi,[rbx+0x18]
    0x224783d: call   1f9efe0 <std::__1::__vector_base<GameCore::Definition::WMD*, std::__1::allocator<GameCore::Definition::WMD*> >::~__vector_base()@plt>
    0x2247842: mov    rdi,rbx
    0x2247845: pop    rbx
    0x2247846: jmp    1f9efe0 <std::__1::__vector_base<GameCore::Definition::WMD*, std::__1::allocator<GameCore::Definition::WMD*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247830";
}
// XP2 pending 0x22a6720
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::clear() {
    /* XP2 assembly
    0x22a6720: push   r15
    0x22a6722: push   r14
    0x22a6724: push   rbx
    0x22a6725: mov    r14,rdi
    0x22a6728: mov    rbx,QWORD PTR [r14]
    0x22a672b: mov    r15,QWORD PTR [r14+0x8]
    0x22a672f: cmp    rbx,r15
    0x22a6732: je     22a6757
    0x22a6734: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a6740: mov    rdi,QWORD PTR [rbx]
    0x22a6743: test   rdi,rdi
    0x22a6746: je     22a674e
    0x22a6748: mov    rax,QWORD PTR [rdi]
    0x22a674b: call   QWORD PTR [rax+0x8]
    0x22a674e: add    rbx,0x8
    0x22a6752: cmp    r15,rbx
    0x22a6755: jne    22a6740
    0x22a6757: mov    rax,QWORD PTR [r14]
    0x22a675a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a675e: mov    QWORD PTR [r14+0x8],rax
    0x22a6762: mov    QWORD PTR [r14+0x20],rcx
    0x22a6766: pop    rbx
    0x22a6767: pop    r14
    0x22a6769: pop    r15
    0x22a676b: ret
    */
    throw "TODO: reconstruct 0x22a6720";
}
// XP2 pending 0x2319930
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2319930: push   r14
    0x2319932: push   rbx
    0x2319933: push   rax
    0x2319934: mov    rbx,rdi
    0x2319937: mov    r14d,esi
    0x231993a: mov    rsi,r14
    0x231993d: call   1f96620 <std::__1::vector<GameCore::Definition::WMD*, std::__1::allocator<GameCore::Definition::WMD*> >::reserve(unsigned long)@plt>
    0x2319942: add    rbx,0x18
    0x2319946: mov    rdi,rbx
    0x2319949: mov    rsi,r14
    0x231994c: add    rsp,0x8
    0x2319950: pop    rbx
    0x2319951: pop    r14
    0x2319953: jmp    1f96620 <std::__1::vector<GameCore::Definition::WMD*, std::__1::allocator<GameCore::Definition::WMD*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2319930";
}
// XP2 pending 0x2319980
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::push_back(GameCore::Definition::WMD * value) {
    /* XP2 assembly
    0x2319980: push   r14
    0x2319982: push   rbx
    0x2319983: push   rax
    0x2319984: mov    rbx,rdi
    0x2319987: mov    QWORD PTR [rsp],rsi
    0x231998b: test   rsi,rsi
    0x231998e: je     23199d8
    0x2319990: mov    rax,QWORD PTR [rbx+0x8]
    0x2319994: cmp    rax,QWORD PTR [rbx+0x10]
    0x2319998: jae    23199a8
    0x231999a: mov    rcx,QWORD PTR [rsp]
    0x231999e: mov    QWORD PTR [rax],rcx
    0x23199a1: add    QWORD PTR [rbx+0x8],0x8
    0x23199a6: jmp    23199b3
    0x23199a8: mov    rsi,rsp
    0x23199ab: mov    rdi,rbx
    0x23199ae: call   1e10080 <void std::__1::vector<GameCore::Definition::WMD*, std::__1::allocator<GameCore::Definition::WMD*> >::__emplace_back_slow_path<GameCore::Definition::WMD*&>(GameCore::Definition::WMD*&)@plt>
    0x23199b3: mov    rdi,QWORD PTR [rbx+0x18]
    0x23199b7: mov    rsi,QWORD PTR [rbx+0x20]
    0x23199bb: lea    rbx,[rbx+0x18]
    0x23199bf: mov    r14,rsp
    0x23199c2: mov    rdx,r14
    0x23199c5: call   1f3d840 <std::__1::__wrap_iter<GameCore::Definition::WMD**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::WMD**>, GameCore::Definition::WMD*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::push_back(GameCore::Definition::WMD*)::{lambda(GameCore::Definition::WMD const*, GameCore::Definition::WMD const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::WMD**>, std::__1::__wrap_iter<GameCore::Definition::WMD**>, GameCore::Definition::WMD* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::push_back(GameCore::Definition::WMD*)::{lambda(GameCore::Definition::WMD const*, GameCore::Definition::WMD const*)#1})@plt>
    0x23199ca: mov    rdi,rbx
    0x23199cd: mov    rsi,rax
    0x23199d0: mov    rdx,r14
    0x23199d3: call   1effb40 <std::__1::__wrap_iter<GameCore::Definition::WMD**> std::__1::vector<GameCore::Definition::WMD*, std::__1::allocator<GameCore::Definition::WMD*> >::emplace<GameCore::Definition::WMD*&>(std::__1::__wrap_iter<GameCore::Definition::WMD* const*>, GameCore::Definition::WMD*&)@plt>
    0x23199d8: add    rsp,0x8
    0x23199dc: pop    rbx
    0x23199dd: pop    r14
    0x23199df: ret
    */
    throw "TODO: reconstruct 0x2319980";
}
// XP2 pending 0x231f420
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::begin() {
    /* XP2 assembly
    0x231f420: mov    rax,QWORD PTR [rdi]
    0x231f423: ret
    */
    throw "TODO: reconstruct 0x231f420";
}
// XP2 pending 0x20e3250
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::begin() const {
    /* XP2 assembly
    0x20e3250: mov    rax,QWORD PTR [rdi]
    0x20e3253: ret
    */
    throw "TODO: reconstruct 0x20e3250";
}
// XP2 pending 0x231f430
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::end() {
    /* XP2 assembly
    0x231f430: mov    rax,QWORD PTR [rdi+0x8]
    0x231f434: ret
    */
    throw "TODO: reconstruct 0x231f430";
}
// XP2 pending 0x20e3260
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::end() const {
    /* XP2 assembly
    0x20e3260: mov    rax,QWORD PTR [rdi+0x8]
    0x20e3264: ret
    */
    throw "TODO: reconstruct 0x20e3260";
}
// XP2 pending 0x20df520
const GameCore::Definition::WMD * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::At(uint32_t index) const {
    /* XP2 assembly
    0x20df520: mov    eax,esi
    0x20df522: mov    rcx,QWORD PTR [rdi+0x8]
    0x20df526: sub    rcx,QWORD PTR [rdi]
    0x20df529: sar    rcx,0x3
    0x20df52d: cmp    rcx,rax
    0x20df530: jbe    20df53a
    0x20df532: mov    rcx,QWORD PTR [rdi]
    0x20df535: mov    rax,QWORD PTR [rcx+rax*8]
    0x20df539: ret
    0x20df53a: xor    eax,eax
    0x20df53c: ret
    */
    throw "TODO: reconstruct 0x20df520";
}
// XP2 pending 0x295bec0
const GameCore::Definition::WMD * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::Find(uint32_t uiHashOrIndex) const {
    /* XP2 assembly
    0x295bec0: push   r15
    0x295bec2: push   r14
    0x295bec4: push   rbx
    0x295bec5: sub    rsp,0x10
    0x295bec9: mov    r14,rdi
    0x295becc: mov    DWORD PTR [rsp+0xc],esi
    0x295bed0: mov    ebx,esi
    0x295bed2: mov    rax,QWORD PTR [r14+0x8]
    0x295bed6: sub    rax,QWORD PTR [r14]
    0x295bed9: sar    rax,0x3
    0x295bedd: cmp    rax,rbx
    0x295bee0: jbe    295beeb
    0x295bee2: shl    rbx,0x3
    0x295bee6: add    rbx,QWORD PTR [r14]
    0x295bee9: jmp    295bf1c
    0x295beeb: mov    rdi,QWORD PTR [r14+0x18]
    0x295beef: mov    rsi,QWORD PTR [r14+0x20]
    0x295bef3: lea    r15,[rsp+0xc]
    0x295bef8: mov    rdx,r15
    0x295befb: call   1f4de30 <std::__1::__wrap_iter<GameCore::Definition::WMD* const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::WMD* const*>, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::Find(unsigned int) const::{lambda(GameCore::Definition::WMD const*, unsigned int)#1}>(std::__1::__wrap_iter<GameCore::Definition::WMD* const*>, std::__1::__wrap_iter<GameCore::Definition::WMD* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::Find(unsigned int) const::{lambda(GameCore::Definition::WMD const*, unsigned int)#1})@plt>
    0x295bf00: mov    rbx,rax
    0x295bf03: mov    rsi,QWORD PTR [r14+0x20]
    0x295bf07: lea    rcx,[rsp+0x8]
    0x295bf0c: mov    rdi,rbx
    0x295bf0f: mov    rdx,r15
    0x295bf12: call   1e2be20 <std::__1::__wrap_iter<GameCore::Definition::WMD* const*> std::__1::__upper_bound<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::WMD const*)#1}&, std::__1::__wrap_iter<GameCore::Definition::WMD* const*>, unsigned int>(std::__1::__wrap_iter<GameCore::Definition::WMD* const*>, std::__1::__wrap_iter<GameCore::Definition::WMD* const*>, unsigned int const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::Find(unsigned int) const::{lambda(unsigned int, GameCore::Definition::WMD const*)#1}&)@plt>
    0x295bf17: cmp    rbx,rax
    0x295bf1a: je     295bf21
    0x295bf1c: mov    rax,QWORD PTR [rbx]
    0x295bf1f: jmp    295bf23
    0x295bf21: xor    eax,eax
    0x295bf23: add    rsp,0x10
    0x295bf27: pop    rbx
    0x295bf28: pop    r14
    0x295bf2a: pop    r15
    0x295bf2c: ret
    */
    throw "TODO: reconstruct 0x295bec0";
}
// XP2 pending 0x2319970
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::size() const {
    /* XP2 assembly
    0x2319970: mov    rax,QWORD PTR [rdi+0x8]
    0x2319974: sub    rax,QWORD PTR [rdi]
    0x2319977: shr    rax,0x3
    0x231997b: ret
    */
    throw "TODO: reconstruct 0x2319970";
}
// XP2 pending 0x295beb0
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::GetCount() const {
    /* XP2 assembly
    0x295beb0: jmp    1f54610 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::size() const@plt>
    */
    throw "TODO: reconstruct 0x295beb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>
// XP2 pending 0x22477e0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22477e0: xorps  xmm0,xmm0
    0x22477e3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22477e7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22477eb: movups XMMWORD PTR [rdi],xmm0
    0x22477ee: ret
    */
    throw "TODO: reconstruct 0x22477e0";
}
// XP2 pending 0x2247850
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247850: push   rbx
    0x2247851: mov    rbx,rdi
    0x2247854: call   1ebf8c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::clear()@plt>
    0x2247859: lea    rdi,[rbx+0x18]
    0x224785d: call   1f27c60 <std::__1::__vector_base<GameCore::Definition::War*, std::__1::allocator<GameCore::Definition::War*> >::~__vector_base()@plt>
    0x2247862: mov    rdi,rbx
    0x2247865: pop    rbx
    0x2247866: jmp    1f27c60 <std::__1::__vector_base<GameCore::Definition::War*, std::__1::allocator<GameCore::Definition::War*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247850";
}
// XP2 pending 0x22a66b0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::clear() {
    /* XP2 assembly
    0x22a66b0: push   r15
    0x22a66b2: push   r14
    0x22a66b4: push   rbx
    0x22a66b5: mov    r14,rdi
    0x22a66b8: mov    rbx,QWORD PTR [r14]
    0x22a66bb: mov    r15,QWORD PTR [r14+0x8]
    0x22a66bf: cmp    rbx,r15
    0x22a66c2: je     22a66e7
    0x22a66c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a66d0: mov    rdi,QWORD PTR [rbx]
    0x22a66d3: test   rdi,rdi
    0x22a66d6: je     22a66de
    0x22a66d8: mov    rax,QWORD PTR [rdi]
    0x22a66db: call   QWORD PTR [rax+0x8]
    0x22a66de: add    rbx,0x8
    0x22a66e2: cmp    r15,rbx
    0x22a66e5: jne    22a66d0
    0x22a66e7: mov    rax,QWORD PTR [r14]
    0x22a66ea: mov    rcx,QWORD PTR [r14+0x18]
    0x22a66ee: mov    QWORD PTR [r14+0x8],rax
    0x22a66f2: mov    QWORD PTR [r14+0x20],rcx
    0x22a66f6: pop    rbx
    0x22a66f7: pop    r14
    0x22a66f9: pop    r15
    0x22a66fb: ret
    */
    throw "TODO: reconstruct 0x22a66b0";
}
// XP2 pending 0x2319100
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2319100: push   r14
    0x2319102: push   rbx
    0x2319103: push   rax
    0x2319104: mov    rbx,rdi
    0x2319107: mov    r14d,esi
    0x231910a: mov    rsi,r14
    0x231910d: call   1edf980 <std::__1::vector<GameCore::Definition::War*, std::__1::allocator<GameCore::Definition::War*> >::reserve(unsigned long)@plt>
    0x2319112: add    rbx,0x18
    0x2319116: mov    rdi,rbx
    0x2319119: mov    rsi,r14
    0x231911c: add    rsp,0x8
    0x2319120: pop    rbx
    0x2319121: pop    r14
    0x2319123: jmp    1edf980 <std::__1::vector<GameCore::Definition::War*, std::__1::allocator<GameCore::Definition::War*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2319100";
}
// XP2 pending 0x2319150
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::push_back(GameCore::Definition::War * value) {
    /* XP2 assembly
    0x2319150: push   r14
    0x2319152: push   rbx
    0x2319153: push   rax
    0x2319154: mov    rbx,rdi
    0x2319157: mov    QWORD PTR [rsp],rsi
    0x231915b: test   rsi,rsi
    0x231915e: je     23191a8
    0x2319160: mov    rax,QWORD PTR [rbx+0x8]
    0x2319164: cmp    rax,QWORD PTR [rbx+0x10]
    0x2319168: jae    2319178
    0x231916a: mov    rcx,QWORD PTR [rsp]
    0x231916e: mov    QWORD PTR [rax],rcx
    0x2319171: add    QWORD PTR [rbx+0x8],0x8
    0x2319176: jmp    2319183
    0x2319178: mov    rsi,rsp
    0x231917b: mov    rdi,rbx
    0x231917e: call   1eeb900 <void std::__1::vector<GameCore::Definition::War*, std::__1::allocator<GameCore::Definition::War*> >::__emplace_back_slow_path<GameCore::Definition::War*&>(GameCore::Definition::War*&)@plt>
    0x2319183: mov    rdi,QWORD PTR [rbx+0x18]
    0x2319187: mov    rsi,QWORD PTR [rbx+0x20]
    0x231918b: lea    rbx,[rbx+0x18]
    0x231918f: mov    r14,rsp
    0x2319192: mov    rdx,r14
    0x2319195: call   1f76ab0 <std::__1::__wrap_iter<GameCore::Definition::War**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::War**>, GameCore::Definition::War*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::push_back(GameCore::Definition::War*)::{lambda(GameCore::Definition::War const*, GameCore::Definition::War const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::War**>, std::__1::__wrap_iter<GameCore::Definition::War**>, GameCore::Definition::War* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::push_back(GameCore::Definition::War*)::{lambda(GameCore::Definition::War const*, GameCore::Definition::War const*)#1})@plt>
    0x231919a: mov    rdi,rbx
    0x231919d: mov    rsi,rax
    0x23191a0: mov    rdx,r14
    0x23191a3: call   1ef9910 <std::__1::__wrap_iter<GameCore::Definition::War**> std::__1::vector<GameCore::Definition::War*, std::__1::allocator<GameCore::Definition::War*> >::emplace<GameCore::Definition::War*&>(std::__1::__wrap_iter<GameCore::Definition::War* const*>, GameCore::Definition::War*&)@plt>
    0x23191a8: add    rsp,0x8
    0x23191ac: pop    rbx
    0x23191ad: pop    r14
    0x23191af: ret
    */
    throw "TODO: reconstruct 0x2319150";
}
// XP2 pending 0x231f3c0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::begin() {
    /* XP2 assembly
    0x231f3c0: mov    rax,QWORD PTR [rdi]
    0x231f3c3: ret
    */
    throw "TODO: reconstruct 0x231f3c0";
}
// XP2 pending 0x2c6daf0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::begin() const {
    /* XP2 assembly
    0x2c6daf0: mov    rax,QWORD PTR [rdi]
    0x2c6daf3: ret
    */
    throw "TODO: reconstruct 0x2c6daf0";
}
// XP2 pending 0x231f3d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::end() {
    /* XP2 assembly
    0x231f3d0: mov    rax,QWORD PTR [rdi+0x8]
    0x231f3d4: ret
    */
    throw "TODO: reconstruct 0x231f3d0";
}
// XP2 pending 0x2c6db00
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>::end() const {
    /* XP2 assembly
    0x2c6db00: mov    rax,QWORD PTR [rdi+0x8]
    0x2c6db04: ret
    */
    throw "TODO: reconstruct 0x2c6db00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>
// XP2 pending 0x22477a0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22477a0: xorps  xmm0,xmm0
    0x22477a3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22477a7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22477ab: movups XMMWORD PTR [rdi],xmm0
    0x22477ae: ret
    */
    throw "TODO: reconstruct 0x22477a0";
}
// XP2 pending 0x22478d0
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22478d0: push   rbx
    0x22478d1: mov    rbx,rdi
    0x22478d4: call   1f4c820 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::clear()@plt>
    0x22478d9: lea    rdi,[rbx+0x18]
    0x22478dd: call   1ed0630 <std::__1::__vector_base<GameCore::Definition::Victory*, std::__1::allocator<GameCore::Definition::Victory*> >::~__vector_base()@plt>
    0x22478e2: mov    rdi,rbx
    0x22478e5: pop    rbx
    0x22478e6: jmp    1ed0630 <std::__1::__vector_base<GameCore::Definition::Victory*, std::__1::allocator<GameCore::Definition::Victory*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x22478d0";
}
// XP2 pending 0x22a64f0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::clear() {
    /* XP2 assembly
    0x22a64f0: push   r15
    0x22a64f2: push   r14
    0x22a64f4: push   rbx
    0x22a64f5: mov    r14,rdi
    0x22a64f8: mov    rbx,QWORD PTR [r14]
    0x22a64fb: mov    r15,QWORD PTR [r14+0x8]
    0x22a64ff: cmp    rbx,r15
    0x22a6502: je     22a6527
    0x22a6504: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a6510: mov    rdi,QWORD PTR [rbx]
    0x22a6513: test   rdi,rdi
    0x22a6516: je     22a651e
    0x22a6518: mov    rax,QWORD PTR [rdi]
    0x22a651b: call   QWORD PTR [rax+0x8]
    0x22a651e: add    rbx,0x8
    0x22a6522: cmp    r15,rbx
    0x22a6525: jne    22a6510
    0x22a6527: mov    rax,QWORD PTR [r14]
    0x22a652a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a652e: mov    QWORD PTR [r14+0x8],rax
    0x22a6532: mov    QWORD PTR [r14+0x20],rcx
    0x22a6536: pop    rbx
    0x22a6537: pop    r14
    0x22a6539: pop    r15
    0x22a653b: ret
    */
    throw "TODO: reconstruct 0x22a64f0";
}
// XP2 pending 0x2317050
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::reserve(uint32_t count) {
    /* XP2 assembly
    0x2317050: push   r14
    0x2317052: push   rbx
    0x2317053: push   rax
    0x2317054: mov    rbx,rdi
    0x2317057: mov    r14d,esi
    0x231705a: mov    rsi,r14
    0x231705d: call   1f7cf50 <std::__1::vector<GameCore::Definition::Victory*, std::__1::allocator<GameCore::Definition::Victory*> >::reserve(unsigned long)@plt>
    0x2317062: add    rbx,0x18
    0x2317066: mov    rdi,rbx
    0x2317069: mov    rsi,r14
    0x231706c: add    rsp,0x8
    0x2317070: pop    rbx
    0x2317071: pop    r14
    0x2317073: jmp    1f7cf50 <std::__1::vector<GameCore::Definition::Victory*, std::__1::allocator<GameCore::Definition::Victory*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2317050";
}
// XP2 pending 0x23170a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::push_back(GameCore::Definition::Victory * value) {
    /* XP2 assembly
    0x23170a0: push   r14
    0x23170a2: push   rbx
    0x23170a3: push   rax
    0x23170a4: mov    rbx,rdi
    0x23170a7: mov    QWORD PTR [rsp],rsi
    0x23170ab: test   rsi,rsi
    0x23170ae: je     23170f8
    0x23170b0: mov    rax,QWORD PTR [rbx+0x8]
    0x23170b4: cmp    rax,QWORD PTR [rbx+0x10]
    0x23170b8: jae    23170c8
    0x23170ba: mov    rcx,QWORD PTR [rsp]
    0x23170be: mov    QWORD PTR [rax],rcx
    0x23170c1: add    QWORD PTR [rbx+0x8],0x8
    0x23170c6: jmp    23170d3
    0x23170c8: mov    rsi,rsp
    0x23170cb: mov    rdi,rbx
    0x23170ce: call   1ea80d0 <void std::__1::vector<GameCore::Definition::Victory*, std::__1::allocator<GameCore::Definition::Victory*> >::__emplace_back_slow_path<GameCore::Definition::Victory*&>(GameCore::Definition::Victory*&)@plt>
    0x23170d3: mov    rdi,QWORD PTR [rbx+0x18]
    0x23170d7: mov    rsi,QWORD PTR [rbx+0x20]
    0x23170db: lea    rbx,[rbx+0x18]
    0x23170df: mov    r14,rsp
    0x23170e2: mov    rdx,r14
    0x23170e5: call   1f2de00 <std::__1::__wrap_iter<GameCore::Definition::Victory**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Victory**>, GameCore::Definition::Victory*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::push_back(GameCore::Definition::Victory*)::{lambda(GameCore::Definition::Victory const*, GameCore::Definition::Victory const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Victory**>, std::__1::__wrap_iter<GameCore::Definition::Victory**>, GameCore::Definition::Victory* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::push_back(GameCore::Definition::Victory*)::{lambda(GameCore::Definition::Victory const*, GameCore::Definition::Victory const*)#1})@plt>
    0x23170ea: mov    rdi,rbx
    0x23170ed: mov    rsi,rax
    0x23170f0: mov    rdx,r14
    0x23170f3: call   1f82430 <std::__1::__wrap_iter<GameCore::Definition::Victory**> std::__1::vector<GameCore::Definition::Victory*, std::__1::allocator<GameCore::Definition::Victory*> >::emplace<GameCore::Definition::Victory*&>(std::__1::__wrap_iter<GameCore::Definition::Victory* const*>, GameCore::Definition::Victory*&)@plt>
    0x23170f8: add    rsp,0x8
    0x23170fc: pop    rbx
    0x23170fd: pop    r14
    0x23170ff: ret
    */
    throw "TODO: reconstruct 0x23170a0";
}
// XP2 pending 0x231f240
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::begin() {
    /* XP2 assembly
    0x231f240: mov    rax,QWORD PTR [rdi]
    0x231f243: ret
    */
    throw "TODO: reconstruct 0x231f240";
}
// XP2 pending 0x206df00
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::begin() const {
    /* XP2 assembly
    0x206df00: mov    rax,QWORD PTR [rdi]
    0x206df03: ret
    */
    throw "TODO: reconstruct 0x206df00";
}
// XP2 pending 0x231f250
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::end() {
    /* XP2 assembly
    0x231f250: mov    rax,QWORD PTR [rdi+0x8]
    0x231f254: ret
    */
    throw "TODO: reconstruct 0x231f250";
}
// XP2 pending 0x206df10
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::end() const {
    /* XP2 assembly
    0x206df10: mov    rax,QWORD PTR [rdi+0x8]
    0x206df14: ret
    */
    throw "TODO: reconstruct 0x206df10";
}
// XP2 pending 0x2321a40
const GameCore::Definition::Victory * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2321a40: push   rbp
    0x2321a41: push   r15
    0x2321a43: push   r14
    0x2321a45: push   rbx
    0x2321a46: push   rax
    0x2321a47: mov    r15d,esi
    0x2321a4a: mov    rbx,QWORD PTR [rdi]
    0x2321a4d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2321a51: xor    r14d,r14d
    0x2321a54: cmp    rbx,rbp
    0x2321a57: je     2321a7b
    0x2321a59: nop    DWORD PTR [rax+0x0]
    0x2321a60: mov    rdi,QWORD PTR [rbx]
    0x2321a63: call   1f46510 <GameCore::Definition::Victory::GetDatabaseRowId() const@plt>
    0x2321a68: cmp    eax,r15d
    0x2321a6b: je     2321a78
    0x2321a6d: add    rbx,0x8
    0x2321a71: cmp    rbp,rbx
    0x2321a74: jne    2321a60
    0x2321a76: jmp    2321a7b
    0x2321a78: mov    r14,QWORD PTR [rbx]
    0x2321a7b: mov    rax,r14
    0x2321a7e: add    rsp,0x8
    0x2321a82: pop    rbx
    0x2321a83: pop    r14
    0x2321a85: pop    r15
    0x2321a87: pop    rbp
    0x2321a88: ret
    */
    throw "TODO: reconstruct 0x2321a40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>
// XP2 pending 0x2247800
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247800: xorps  xmm0,xmm0
    0x2247803: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247807: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224780b: movups XMMWORD PTR [rdi],xmm0
    0x224780e: ret
    */
    throw "TODO: reconstruct 0x2247800";
}
// XP2 pending 0x2247810
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247810: push   rbx
    0x2247811: mov    rbx,rdi
    0x2247814: call   1e500d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::clear()@plt>
    0x2247819: lea    rdi,[rbx+0x18]
    0x224781d: call   1eea540 <std::__1::__vector_base<GameCore::Definition::Yield*, std::__1::allocator<GameCore::Definition::Yield*> >::~__vector_base()@plt>
    0x2247822: mov    rdi,rbx
    0x2247825: pop    rbx
    0x2247826: jmp    1eea540 <std::__1::__vector_base<GameCore::Definition::Yield*, std::__1::allocator<GameCore::Definition::Yield*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247810";
}
// XP2 pending 0x22a6790
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::clear() {
    /* XP2 assembly
    0x22a6790: push   r15
    0x22a6792: push   r14
    0x22a6794: push   rbx
    0x22a6795: mov    r14,rdi
    0x22a6798: mov    rbx,QWORD PTR [r14]
    0x22a679b: mov    r15,QWORD PTR [r14+0x8]
    0x22a679f: cmp    rbx,r15
    0x22a67a2: je     22a67c7
    0x22a67a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a67b0: mov    rdi,QWORD PTR [rbx]
    0x22a67b3: test   rdi,rdi
    0x22a67b6: je     22a67be
    0x22a67b8: mov    rax,QWORD PTR [rdi]
    0x22a67bb: call   QWORD PTR [rax+0x8]
    0x22a67be: add    rbx,0x8
    0x22a67c2: cmp    r15,rbx
    0x22a67c5: jne    22a67b0
    0x22a67c7: mov    rax,QWORD PTR [r14]
    0x22a67ca: mov    rcx,QWORD PTR [r14+0x18]
    0x22a67ce: mov    QWORD PTR [r14+0x8],rax
    0x22a67d2: mov    QWORD PTR [r14+0x20],rcx
    0x22a67d6: pop    rbx
    0x22a67d7: pop    r14
    0x22a67d9: pop    r15
    0x22a67db: ret
    */
    throw "TODO: reconstruct 0x22a6790";
}
// XP2 pending 0x231a160
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::reserve(uint32_t count) {
    /* XP2 assembly
    0x231a160: push   r14
    0x231a162: push   rbx
    0x231a163: push   rax
    0x231a164: mov    rbx,rdi
    0x231a167: mov    r14d,esi
    0x231a16a: mov    rsi,r14
    0x231a16d: call   1ef86d0 <std::__1::vector<GameCore::Definition::Yield*, std::__1::allocator<GameCore::Definition::Yield*> >::reserve(unsigned long)@plt>
    0x231a172: add    rbx,0x18
    0x231a176: mov    rdi,rbx
    0x231a179: mov    rsi,r14
    0x231a17c: add    rsp,0x8
    0x231a180: pop    rbx
    0x231a181: pop    r14
    0x231a183: jmp    1ef86d0 <std::__1::vector<GameCore::Definition::Yield*, std::__1::allocator<GameCore::Definition::Yield*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x231a160";
}
// XP2 pending 0x231a1a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::push_back(GameCore::Definition::Yield * value) {
    /* XP2 assembly
    0x231a1a0: push   r14
    0x231a1a2: push   rbx
    0x231a1a3: push   rax
    0x231a1a4: mov    rbx,rdi
    0x231a1a7: mov    QWORD PTR [rsp],rsi
    0x231a1ab: test   rsi,rsi
    0x231a1ae: je     231a1f8
    0x231a1b0: mov    rax,QWORD PTR [rbx+0x8]
    0x231a1b4: cmp    rax,QWORD PTR [rbx+0x10]
    0x231a1b8: jae    231a1c8
    0x231a1ba: mov    rcx,QWORD PTR [rsp]
    0x231a1be: mov    QWORD PTR [rax],rcx
    0x231a1c1: add    QWORD PTR [rbx+0x8],0x8
    0x231a1c6: jmp    231a1d3
    0x231a1c8: mov    rsi,rsp
    0x231a1cb: mov    rdi,rbx
    0x231a1ce: call   1e675b0 <void std::__1::vector<GameCore::Definition::Yield*, std::__1::allocator<GameCore::Definition::Yield*> >::__emplace_back_slow_path<GameCore::Definition::Yield*&>(GameCore::Definition::Yield*&)@plt>
    0x231a1d3: mov    rdi,QWORD PTR [rbx+0x18]
    0x231a1d7: mov    rsi,QWORD PTR [rbx+0x20]
    0x231a1db: lea    rbx,[rbx+0x18]
    0x231a1df: mov    r14,rsp
    0x231a1e2: mov    rdx,r14
    0x231a1e5: call   1f27ab0 <std::__1::__wrap_iter<GameCore::Definition::Yield**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Yield**>, GameCore::Definition::Yield*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::push_back(GameCore::Definition::Yield*)::{lambda(GameCore::Definition::Yield const*, GameCore::Definition::Yield const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Yield**>, std::__1::__wrap_iter<GameCore::Definition::Yield**>, GameCore::Definition::Yield* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::push_back(GameCore::Definition::Yield*)::{lambda(GameCore::Definition::Yield const*, GameCore::Definition::Yield const*)#1})@plt>
    0x231a1ea: mov    rdi,rbx
    0x231a1ed: mov    rsi,rax
    0x231a1f0: mov    rdx,r14
    0x231a1f3: call   1f4af90 <std::__1::__wrap_iter<GameCore::Definition::Yield**> std::__1::vector<GameCore::Definition::Yield*, std::__1::allocator<GameCore::Definition::Yield*> >::emplace<GameCore::Definition::Yield*&>(std::__1::__wrap_iter<GameCore::Definition::Yield* const*>, GameCore::Definition::Yield*&)@plt>
    0x231a1f8: add    rsp,0x8
    0x231a1fc: pop    rbx
    0x231a1fd: pop    r14
    0x231a1ff: ret
    */
    throw "TODO: reconstruct 0x231a1a0";
}
// XP2 pending 0x231f470
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::begin() {
    /* XP2 assembly
    0x231f470: mov    rax,QWORD PTR [rdi]
    0x231f473: ret
    */
    throw "TODO: reconstruct 0x231f470";
}
// XP2 pending 0x2003a20
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::begin() const {
    /* XP2 assembly
    0x2003a20: mov    rax,QWORD PTR [rdi]
    0x2003a23: ret
    */
    throw "TODO: reconstruct 0x2003a20";
}
// XP2 pending 0x231f480
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::end() {
    /* XP2 assembly
    0x231f480: mov    rax,QWORD PTR [rdi+0x8]
    0x231f484: ret
    */
    throw "TODO: reconstruct 0x231f480";
}
// XP2 pending 0x2003a30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::end() const {
    /* XP2 assembly
    0x2003a30: mov    rax,QWORD PTR [rdi+0x8]
    0x2003a34: ret
    */
    throw "TODO: reconstruct 0x2003a30";
}
// XP2 pending 0x21100d0
const GameCore::Definition::Yield * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x21100d0: push   rbp
    0x21100d1: push   r15
    0x21100d3: push   r14
    0x21100d5: push   rbx
    0x21100d6: push   rax
    0x21100d7: mov    r15d,esi
    0x21100da: mov    rbx,QWORD PTR [rdi]
    0x21100dd: mov    rbp,QWORD PTR [rdi+0x8]
    0x21100e1: xor    r14d,r14d
    0x21100e4: cmp    rbx,rbp
    0x21100e7: je     211010b
    0x21100e9: nop    DWORD PTR [rax+0x0]
    0x21100f0: mov    rdi,QWORD PTR [rbx]
    0x21100f3: call   1ed5630 <GameCore::Definition::Yield::GetDatabaseRowId() const@plt>
    0x21100f8: cmp    eax,r15d
    0x21100fb: je     2110108
    0x21100fd: add    rbx,0x8
    0x2110101: cmp    rbp,rbx
    0x2110104: jne    21100f0
    0x2110106: jmp    211010b
    0x2110108: mov    r14,QWORD PTR [rbx]
    0x211010b: mov    rax,r14
    0x211010e: add    rsp,0x8
    0x2110112: pop    rbx
    0x2110113: pop    r14
    0x2110115: pop    r15
    0x2110117: pop    rbp
    0x2110118: ret
    */
    throw "TODO: reconstruct 0x21100d0";
}
#endif // XP2 scaffold
