
#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions>
// XP2 pending 0x2456ab0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions>::CollectionFactory() {
    /* XP2 assembly
    0x2456ab0: push   r14
    0x2456ab2: push   rbx
    0x2456ab3: push   rax
    0x2456ab4: mov    rbx,rdi
    0x2456ab7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x2456abc: mov    rax,QWORD PTR [rip+0x16bb22d]        # 3b11cf0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions>+0x9fcb8>
    0x2456ac3: add    rax,0x10
    0x2456ac7: mov    QWORD PTR [rbx],rax
    0x2456aca: lea    rdi,[rip+0xa400dd]        # 2e96bae <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x147e>
    0x2456ad1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2456ad6: mov    DWORD PTR [rbx+0x8],eax
    0x2456ad9: xorps  xmm0,xmm0
    0x2456adc: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2456ae0: mov    QWORD PTR [rbx+0x20],0x0
    0x2456ae8: add    rsp,0x8
    0x2456aec: pop    rbx
    0x2456aed: pop    r14
    0x2456aef: ret
    0x2456af0: mov    r14,rax
    0x2456af3: mov    rdi,rbx
    0x2456af6: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x2456afb: mov    rdi,r14
    0x2456afe: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2456ab0";
}
// XP2 pending 0x2456be0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions>::~CollectionFactory() {
    /* XP2 assembly
    0x2456be0: push   rbx
    0x2456be1: mov    rbx,rdi
    0x2456be4: mov    rax,QWORD PTR [rip+0x16bb105]        # 3b11cf0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions>+0x9fcb8>
    0x2456beb: add    rax,0x10
    0x2456bef: mov    QWORD PTR [rbx],rax
    0x2456bf2: lea    rdi,[rbx+0x10]
    0x2456bf6: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x2456bfb: mov    rdi,rbx
    0x2456bfe: pop    rbx
    0x2456bff: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2456be0";
}
// XP2 pending 0x2456c10
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions>::~CollectionFactory() {
    /* XP2 assembly
    0x2456c10: push   rbx
    0x2456c11: mov    rbx,rdi
    0x2456c14: call   1e83080 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions>::~CollectionFactory()@plt>
    0x2456c19: mov    rdi,rbx
    0x2456c1c: pop    rbx
    0x2456c1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2456c10";
}
// XP2 pending 0x2456c30
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions>::GetTypeId() const {
    /* XP2 assembly
    0x2456c30: mov    eax,DWORD PTR [rdi+0x8]
    0x2456c33: ret
    */
    throw "TODO: reconstruct 0x2456c30";
}
// XP2 pending 0x2456c40
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions>::GetTypeName() const {
    /* XP2 assembly
    0x2456c40: lea    rax,[rip+0xa3ff67]        # 2e96bae <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x147e>
    0x2456c47: ret
    */
    throw "TODO: reconstruct 0x2456c40";
}
// XP2 pending 0x2456c50
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2456c50: ret
    */
    throw "TODO: reconstruct 0x2456c50";
}
// XP2 pending 0x2456c60
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2456c60: push   r15
    0x2456c62: push   r14
    0x2456c64: push   r12
    0x2456c66: push   rbx
    0x2456c67: sub    rsp,0x58
    0x2456c6b: mov    r15,rdx
    0x2456c6e: mov    r14,rsi
    0x2456c71: mov    rbx,rdi
    0x2456c74: mov    rdi,QWORD PTR [r15+0x8]
    0x2456c78: test   rdi,rdi
    0x2456c7b: je     2456cb8
    0x2456c7d: mov    rax,QWORD PTR [rdi]
    0x2456c80: call   QWORD PTR [rax+0x28]
    0x2456c83: lea    rdi,[rsp+0x10]
    0x2456c88: mov    rsi,r14
    0x2456c8b: mov    edx,eax
    0x2456c8d: call   1efe600 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions>::GetExistingCollection(int) const@plt>
    0x2456c92: cmp    QWORD PTR [rsp+0x10],0x0
    0x2456c98: je     2456cc3
    0x2456c9a: mov    rax,QWORD PTR [rsp+0x10]
    0x2456c9f: mov    QWORD PTR [rbx],rax
    0x2456ca2: mov    rax,QWORD PTR [rsp+0x18]
    0x2456ca7: mov    QWORD PTR [rbx+0x8],rax
    0x2456cab: xorps  xmm0,xmm0
    0x2456cae: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2456cb3: jmp    2456d93
    0x2456cb8: xorps  xmm0,xmm0
    0x2456cbb: movups XMMWORD PTR [rbx],xmm0
    0x2456cbe: jmp    2456d9d
    0x2456cc3: lea    r12,[rsp+0x8]
    0x2456cc8: mov    rdi,r12
    0x2456ccb: call   1f98970 <GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions>::Allocator()@plt>
    0x2456cd0: lea    rdi,[rsp+0x30]
    0x2456cd5: mov    rsi,r12
    0x2456cd8: call   1f2ea40 <std::__1::shared_ptr<GameEffects::Collections::AllArtifactExtractions> std::__1::shared_ptr<GameEffects::Collections::AllArtifactExtractions>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions>>(GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions> const&)@plt>
    0x2456cdd: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2456ce2: xorps  xmm1,xmm1
    0x2456ce5: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x2456cea: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x2456cef: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2456cf4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2456cf9: lea    rdi,[rsp+0x48]
    0x2456cfe: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2456d03: lea    rdi,[rsp+0x30]
    0x2456d08: call   1f60990 <std::__1::shared_ptr<GameEffects::Collections::AllArtifactExtractions>::~shared_ptr()@plt>
    0x2456d0d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2456d12: test   rdi,rdi
    0x2456d15: je     2456d83
    0x2456d17: mov    rax,QWORD PTR [rdi]
    0x2456d1a: mov    rsi,r15
    0x2456d1d: call   QWORD PTR [rax]
    0x2456d1f: test   al,al
    0x2456d21: je     2456d83
    0x2456d23: mov    rax,QWORD PTR [rsp+0x10]
    0x2456d28: mov    QWORD PTR [rsp+0x20],rax
    0x2456d2d: mov    rax,QWORD PTR [rsp+0x18]
    0x2456d32: mov    QWORD PTR [rsp+0x28],rax
    0x2456d37: test   rax,rax
    0x2456d3a: je     2456d45
    0x2456d3c: lock add QWORD PTR [rax+0x8],0x1
    0x2456d45: mov    rdi,QWORD PTR [r15+0x8]
    0x2456d49: mov    rax,QWORD PTR [rdi]
    0x2456d4c: call   QWORD PTR [rax+0x28]
    0x2456d4f: lea    rsi,[rsp+0x20]
    0x2456d54: mov    rdi,r14
    0x2456d57: mov    edx,eax
    0x2456d59: call   1f32ad0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x2456d5e: lea    rdi,[rsp+0x20]
    0x2456d63: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2456d68: mov    rax,QWORD PTR [rsp+0x10]
    0x2456d6d: mov    QWORD PTR [rbx],rax
    0x2456d70: mov    rax,QWORD PTR [rsp+0x18]
    0x2456d75: mov    QWORD PTR [rbx+0x8],rax
    0x2456d79: xorps  xmm0,xmm0
    0x2456d7c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2456d81: jmp    2456d89
    0x2456d83: xorps  xmm0,xmm0
    0x2456d86: movups XMMWORD PTR [rbx],xmm0
    0x2456d89: lea    rdi,[rsp+0x8]
    0x2456d8e: call   1e2b4c0 <GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions>::~Allocator()@plt>
    0x2456d93: lea    rdi,[rsp+0x10]
    0x2456d98: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2456d9d: mov    rax,rbx
    0x2456da0: add    rsp,0x58
    0x2456da4: pop    rbx
    0x2456da5: pop    r12
    0x2456da7: pop    r14
    0x2456da9: pop    r15
    0x2456dab: ret
    0x2456dac: mov    rbx,rax
    0x2456daf: lea    rdi,[rsp+0x20]
    0x2456db4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2456db9: jmp    2456dc0
    0x2456dbb: jmp    2456dbd
    0x2456dbd: mov    rbx,rax
    0x2456dc0: lea    rdi,[rsp+0x8]
    0x2456dc5: call   1e2b4c0 <GameEffects::Memory::Allocator<GameEffects::Collections::AllArtifactExtractions>::~Allocator()@plt>
    0x2456dca: lea    rdi,[rsp+0x10]
    0x2456dcf: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2456dd4: mov    rdi,rbx
    0x2456dd7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2456c60";
}
// XP2 pending 0x2456de0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2456de0: push   rbp
    0x2456de1: push   r15
    0x2456de3: push   r14
    0x2456de5: push   r12
    0x2456de7: push   rbx
    0x2456de8: sub    rsp,0x10
    0x2456dec: mov    r12d,edx
    0x2456def: mov    r14,rdi
    0x2456df2: mov    rbx,QWORD PTR [rsi+0x10]
    0x2456df6: mov    rbp,QWORD PTR [rsi+0x18]
    0x2456dfa: cmp    rbx,rbp
    0x2456dfd: je     2456e3a
    0x2456dff: sub    rbp,rbx
    0x2456e02: add    rbx,0x8
    0x2456e06: mov    r15,rsp
    0x2456e09: nop    DWORD PTR [rax+0x0]
    0x2456e10: cmp    DWORD PTR [rbx-0x8],r12d
    0x2456e14: jne    2456e30
    0x2456e16: mov    rdi,r15
    0x2456e19: mov    rsi,rbx
    0x2456e1c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2456e21: cmp    QWORD PTR [rsp],0x0
    0x2456e26: jne    2456e43
    0x2456e28: mov    rdi,r15
    0x2456e2b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2456e30: add    rbx,0x18
    0x2456e34: add    rbp,0xffffffffffffffe8
    0x2456e38: jne    2456e10
    0x2456e3a: xorps  xmm0,xmm0
    0x2456e3d: movups XMMWORD PTR [r14],xmm0
    0x2456e41: jmp    2456e62
    0x2456e43: mov    rax,QWORD PTR [rsp]
    0x2456e47: mov    QWORD PTR [r14],rax
    0x2456e4a: mov    rax,QWORD PTR [rsp+0x8]
    0x2456e4f: mov    QWORD PTR [r14+0x8],rax
    0x2456e53: xorps  xmm0,xmm0
    0x2456e56: movaps XMMWORD PTR [rsp],xmm0
    0x2456e5a: mov    rdi,rsp
    0x2456e5d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2456e62: mov    rax,r14
    0x2456e65: add    rsp,0x10
    0x2456e69: pop    rbx
    0x2456e6a: pop    r12
    0x2456e6c: pop    r14
    0x2456e6e: pop    r15
    0x2456e70: pop    rbp
    0x2456e71: ret
    */
    throw "TODO: reconstruct 0x2456de0";
}
// XP2 pending 0x2456ec0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2456ec0: sub    rsp,0x18
    0x2456ec4: mov    DWORD PTR [rsp+0x4],edx
    0x2456ec8: mov    rax,rsi
    0x2456ecb: mov    rcx,QWORD PTR [rdi+0x10]
    0x2456ecf: mov    rdx,QWORD PTR [rdi+0x18]
    0x2456ed3: cmp    rcx,rdx
    0x2456ed6: je     2456efc
    0x2456ed8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2456ee0: mov    rsi,QWORD PTR [rcx+0x10]
    0x2456ee4: test   rsi,rsi
    0x2456ee7: je     2456f37
    0x2456ee9: mov    rsi,QWORD PTR [rsi+0x8]
    0x2456eed: cmp    rsi,0xffffffffffffffff
    0x2456ef1: je     2456f37
    0x2456ef3: add    rcx,0x18
    0x2456ef7: cmp    rdx,rcx
    0x2456efa: jne    2456ee0
    0x2456efc: mov    rcx,QWORD PTR [rdi+0x18]
    0x2456f00: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2456f04: jae    2456f8a
    0x2456f0a: mov    edx,DWORD PTR [rsp+0x4]
    0x2456f0e: mov    DWORD PTR [rcx],edx
    0x2456f10: mov    rdx,QWORD PTR [rax]
    0x2456f13: mov    QWORD PTR [rcx+0x8],rdx
    0x2456f17: mov    rax,QWORD PTR [rax+0x8]
    0x2456f1b: mov    QWORD PTR [rcx+0x10],rax
    0x2456f1f: test   rax,rax
    0x2456f22: je     2456f2d
    0x2456f24: lock add QWORD PTR [rax+0x10],0x1
    0x2456f2d: add    QWORD PTR [rdi+0x18],0x18
    0x2456f32: add    rsp,0x18
    0x2456f36: ret
    0x2456f37: mov    edx,DWORD PTR [rsp+0x4]
    0x2456f3b: mov    DWORD PTR [rcx],edx
    0x2456f3d: mov    rdx,QWORD PTR [rax]
    0x2456f40: mov    QWORD PTR [rsp+0x8],rdx
    0x2456f45: mov    rax,QWORD PTR [rax+0x8]
    0x2456f49: mov    QWORD PTR [rsp+0x10],rax
    0x2456f4e: test   rax,rax
    0x2456f51: je     2456f5c
    0x2456f53: lock add QWORD PTR [rax+0x10],0x1
    0x2456f5c: mov    rax,QWORD PTR [rcx+0x8]
    0x2456f60: mov    QWORD PTR [rsp+0x8],rax
    0x2456f65: mov    QWORD PTR [rcx+0x8],rdx
    0x2456f69: mov    rax,QWORD PTR [rsp+0x10]
    0x2456f6e: mov    rdx,QWORD PTR [rcx+0x10]
    0x2456f72: mov    QWORD PTR [rsp+0x10],rdx
    0x2456f77: mov    QWORD PTR [rcx+0x10],rax
    0x2456f7b: lea    rdi,[rsp+0x8]
    0x2456f80: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2456f85: add    rsp,0x18
    0x2456f89: ret
    0x2456f8a: add    rdi,0x10
    0x2456f8e: lea    rsi,[rsp+0x4]
    0x2456f93: mov    rdx,rax
    0x2456f96: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x2456f9b: add    rsp,0x18
    0x2456f9f: ret
    */
    throw "TODO: reconstruct 0x2456ec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities>
// XP2 pending 0x2457570
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities>::CollectionFactory() {
    /* XP2 assembly
    0x2457570: push   r14
    0x2457572: push   rbx
    0x2457573: push   rax
    0x2457574: mov    rbx,rdi
    0x2457577: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x245757c: mov    rax,QWORD PTR [rip+0x16b3045]        # 3b0a5c8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities>+0x984d0>
    0x2457583: add    rax,0x10
    0x2457587: mov    QWORD PTR [rbx],rax
    0x245758a: lea    rdi,[rip+0x9bc5eb]        # 2e13b7c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x20cc>
    0x2457591: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2457596: mov    DWORD PTR [rbx+0x8],eax
    0x2457599: xorps  xmm0,xmm0
    0x245759c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24575a0: mov    QWORD PTR [rbx+0x20],0x0
    0x24575a8: add    rsp,0x8
    0x24575ac: pop    rbx
    0x24575ad: pop    r14
    0x24575af: ret
    0x24575b0: mov    r14,rax
    0x24575b3: mov    rdi,rbx
    0x24575b6: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x24575bb: mov    rdi,r14
    0x24575be: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2457570";
}
// XP2 pending 0x24576a0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities>::~CollectionFactory() {
    /* XP2 assembly
    0x24576a0: push   rbx
    0x24576a1: mov    rbx,rdi
    0x24576a4: mov    rax,QWORD PTR [rip+0x16b2f1d]        # 3b0a5c8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities>+0x984d0>
    0x24576ab: add    rax,0x10
    0x24576af: mov    QWORD PTR [rbx],rax
    0x24576b2: lea    rdi,[rbx+0x10]
    0x24576b6: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x24576bb: mov    rdi,rbx
    0x24576be: pop    rbx
    0x24576bf: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x24576a0";
}
// XP2 pending 0x24576d0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities>::~CollectionFactory() {
    /* XP2 assembly
    0x24576d0: push   rbx
    0x24576d1: mov    rbx,rdi
    0x24576d4: call   1ece170 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities>::~CollectionFactory()@plt>
    0x24576d9: mov    rdi,rbx
    0x24576dc: pop    rbx
    0x24576dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24576d0";
}
// XP2 pending 0x24576f0
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities>::GetTypeId() const {
    /* XP2 assembly
    0x24576f0: mov    eax,DWORD PTR [rdi+0x8]
    0x24576f3: ret
    */
    throw "TODO: reconstruct 0x24576f0";
}
// XP2 pending 0x2457700
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities>::GetTypeName() const {
    /* XP2 assembly
    0x2457700: lea    rax,[rip+0x9bc475]        # 2e13b7c <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x20cc>
    0x2457707: ret
    */
    throw "TODO: reconstruct 0x2457700";
}
// XP2 pending 0x2457710
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2457710: ret
    */
    throw "TODO: reconstruct 0x2457710";
}
// XP2 pending 0x2457720
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2457720: push   r15
    0x2457722: push   r14
    0x2457724: push   r12
    0x2457726: push   rbx
    0x2457727: sub    rsp,0x58
    0x245772b: mov    r15,rdx
    0x245772e: mov    r14,rsi
    0x2457731: mov    rbx,rdi
    0x2457734: mov    rdi,QWORD PTR [r15+0x8]
    0x2457738: test   rdi,rdi
    0x245773b: je     2457778
    0x245773d: mov    rax,QWORD PTR [rdi]
    0x2457740: call   QWORD PTR [rax+0x28]
    0x2457743: lea    rdi,[rsp+0x10]
    0x2457748: mov    rsi,r14
    0x245774b: mov    edx,eax
    0x245774d: call   1e0f420 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities>::GetExistingCollection(int) const@plt>
    0x2457752: cmp    QWORD PTR [rsp+0x10],0x0
    0x2457758: je     2457783
    0x245775a: mov    rax,QWORD PTR [rsp+0x10]
    0x245775f: mov    QWORD PTR [rbx],rax
    0x2457762: mov    rax,QWORD PTR [rsp+0x18]
    0x2457767: mov    QWORD PTR [rbx+0x8],rax
    0x245776b: xorps  xmm0,xmm0
    0x245776e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2457773: jmp    2457853
    0x2457778: xorps  xmm0,xmm0
    0x245777b: movups XMMWORD PTR [rbx],xmm0
    0x245777e: jmp    245785d
    0x2457783: lea    r12,[rsp+0x8]
    0x2457788: mov    rdi,r12
    0x245778b: call   1e8f740 <GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities>::Allocator()@plt>
    0x2457790: lea    rdi,[rsp+0x30]
    0x2457795: mov    rsi,r12
    0x2457798: call   1fb3660 <std::__1::shared_ptr<GameEffects::Collections::AllCapitalCities> std::__1::shared_ptr<GameEffects::Collections::AllCapitalCities>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities>>(GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities> const&)@plt>
    0x245779d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x24577a2: xorps  xmm1,xmm1
    0x24577a5: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x24577aa: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x24577af: movups XMMWORD PTR [rsp+0x48],xmm1
    0x24577b4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24577b9: lea    rdi,[rsp+0x48]
    0x24577be: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24577c3: lea    rdi,[rsp+0x30]
    0x24577c8: call   1f59110 <std::__1::shared_ptr<GameEffects::Collections::AllCapitalCities>::~shared_ptr()@plt>
    0x24577cd: mov    rdi,QWORD PTR [rsp+0x10]
    0x24577d2: test   rdi,rdi
    0x24577d5: je     2457843
    0x24577d7: mov    rax,QWORD PTR [rdi]
    0x24577da: mov    rsi,r15
    0x24577dd: call   QWORD PTR [rax]
    0x24577df: test   al,al
    0x24577e1: je     2457843
    0x24577e3: mov    rax,QWORD PTR [rsp+0x10]
    0x24577e8: mov    QWORD PTR [rsp+0x20],rax
    0x24577ed: mov    rax,QWORD PTR [rsp+0x18]
    0x24577f2: mov    QWORD PTR [rsp+0x28],rax
    0x24577f7: test   rax,rax
    0x24577fa: je     2457805
    0x24577fc: lock add QWORD PTR [rax+0x8],0x1
    0x2457805: mov    rdi,QWORD PTR [r15+0x8]
    0x2457809: mov    rax,QWORD PTR [rdi]
    0x245780c: call   QWORD PTR [rax+0x28]
    0x245780f: lea    rsi,[rsp+0x20]
    0x2457814: mov    rdi,r14
    0x2457817: mov    edx,eax
    0x2457819: call   1e01b00 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x245781e: lea    rdi,[rsp+0x20]
    0x2457823: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2457828: mov    rax,QWORD PTR [rsp+0x10]
    0x245782d: mov    QWORD PTR [rbx],rax
    0x2457830: mov    rax,QWORD PTR [rsp+0x18]
    0x2457835: mov    QWORD PTR [rbx+0x8],rax
    0x2457839: xorps  xmm0,xmm0
    0x245783c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2457841: jmp    2457849
    0x2457843: xorps  xmm0,xmm0
    0x2457846: movups XMMWORD PTR [rbx],xmm0
    0x2457849: lea    rdi,[rsp+0x8]
    0x245784e: call   1e104f0 <GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities>::~Allocator()@plt>
    0x2457853: lea    rdi,[rsp+0x10]
    0x2457858: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245785d: mov    rax,rbx
    0x2457860: add    rsp,0x58
    0x2457864: pop    rbx
    0x2457865: pop    r12
    0x2457867: pop    r14
    0x2457869: pop    r15
    0x245786b: ret
    0x245786c: mov    rbx,rax
    0x245786f: lea    rdi,[rsp+0x20]
    0x2457874: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2457879: jmp    2457880
    0x245787b: jmp    245787d
    0x245787d: mov    rbx,rax
    0x2457880: lea    rdi,[rsp+0x8]
    0x2457885: call   1e104f0 <GameEffects::Memory::Allocator<GameEffects::Collections::AllCapitalCities>::~Allocator()@plt>
    0x245788a: lea    rdi,[rsp+0x10]
    0x245788f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2457894: mov    rdi,rbx
    0x2457897: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2457720";
}
// XP2 pending 0x24578a0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x24578a0: push   rbp
    0x24578a1: push   r15
    0x24578a3: push   r14
    0x24578a5: push   r12
    0x24578a7: push   rbx
    0x24578a8: sub    rsp,0x10
    0x24578ac: mov    r12d,edx
    0x24578af: mov    r14,rdi
    0x24578b2: mov    rbx,QWORD PTR [rsi+0x10]
    0x24578b6: mov    rbp,QWORD PTR [rsi+0x18]
    0x24578ba: cmp    rbx,rbp
    0x24578bd: je     24578fa
    0x24578bf: sub    rbp,rbx
    0x24578c2: add    rbx,0x8
    0x24578c6: mov    r15,rsp
    0x24578c9: nop    DWORD PTR [rax+0x0]
    0x24578d0: cmp    DWORD PTR [rbx-0x8],r12d
    0x24578d4: jne    24578f0
    0x24578d6: mov    rdi,r15
    0x24578d9: mov    rsi,rbx
    0x24578dc: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x24578e1: cmp    QWORD PTR [rsp],0x0
    0x24578e6: jne    2457903
    0x24578e8: mov    rdi,r15
    0x24578eb: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24578f0: add    rbx,0x18
    0x24578f4: add    rbp,0xffffffffffffffe8
    0x24578f8: jne    24578d0
    0x24578fa: xorps  xmm0,xmm0
    0x24578fd: movups XMMWORD PTR [r14],xmm0
    0x2457901: jmp    2457922
    0x2457903: mov    rax,QWORD PTR [rsp]
    0x2457907: mov    QWORD PTR [r14],rax
    0x245790a: mov    rax,QWORD PTR [rsp+0x8]
    0x245790f: mov    QWORD PTR [r14+0x8],rax
    0x2457913: xorps  xmm0,xmm0
    0x2457916: movaps XMMWORD PTR [rsp],xmm0
    0x245791a: mov    rdi,rsp
    0x245791d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2457922: mov    rax,r14
    0x2457925: add    rsp,0x10
    0x2457929: pop    rbx
    0x245792a: pop    r12
    0x245792c: pop    r14
    0x245792e: pop    r15
    0x2457930: pop    rbp
    0x2457931: ret
    */
    throw "TODO: reconstruct 0x24578a0";
}
// XP2 pending 0x2457980
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapitalCities>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2457980: sub    rsp,0x18
    0x2457984: mov    DWORD PTR [rsp+0x4],edx
    0x2457988: mov    rax,rsi
    0x245798b: mov    rcx,QWORD PTR [rdi+0x10]
    0x245798f: mov    rdx,QWORD PTR [rdi+0x18]
    0x2457993: cmp    rcx,rdx
    0x2457996: je     24579bc
    0x2457998: nop    DWORD PTR [rax+rax*1+0x0]
    0x24579a0: mov    rsi,QWORD PTR [rcx+0x10]
    0x24579a4: test   rsi,rsi
    0x24579a7: je     24579f7
    0x24579a9: mov    rsi,QWORD PTR [rsi+0x8]
    0x24579ad: cmp    rsi,0xffffffffffffffff
    0x24579b1: je     24579f7
    0x24579b3: add    rcx,0x18
    0x24579b7: cmp    rdx,rcx
    0x24579ba: jne    24579a0
    0x24579bc: mov    rcx,QWORD PTR [rdi+0x18]
    0x24579c0: cmp    rcx,QWORD PTR [rdi+0x20]
    0x24579c4: jae    2457a4a
    0x24579ca: mov    edx,DWORD PTR [rsp+0x4]
    0x24579ce: mov    DWORD PTR [rcx],edx
    0x24579d0: mov    rdx,QWORD PTR [rax]
    0x24579d3: mov    QWORD PTR [rcx+0x8],rdx
    0x24579d7: mov    rax,QWORD PTR [rax+0x8]
    0x24579db: mov    QWORD PTR [rcx+0x10],rax
    0x24579df: test   rax,rax
    0x24579e2: je     24579ed
    0x24579e4: lock add QWORD PTR [rax+0x10],0x1
    0x24579ed: add    QWORD PTR [rdi+0x18],0x18
    0x24579f2: add    rsp,0x18
    0x24579f6: ret
    0x24579f7: mov    edx,DWORD PTR [rsp+0x4]
    0x24579fb: mov    DWORD PTR [rcx],edx
    0x24579fd: mov    rdx,QWORD PTR [rax]
    0x2457a00: mov    QWORD PTR [rsp+0x8],rdx
    0x2457a05: mov    rax,QWORD PTR [rax+0x8]
    0x2457a09: mov    QWORD PTR [rsp+0x10],rax
    0x2457a0e: test   rax,rax
    0x2457a11: je     2457a1c
    0x2457a13: lock add QWORD PTR [rax+0x10],0x1
    0x2457a1c: mov    rax,QWORD PTR [rcx+0x8]
    0x2457a20: mov    QWORD PTR [rsp+0x8],rax
    0x2457a25: mov    QWORD PTR [rcx+0x8],rdx
    0x2457a29: mov    rax,QWORD PTR [rsp+0x10]
    0x2457a2e: mov    rdx,QWORD PTR [rcx+0x10]
    0x2457a32: mov    QWORD PTR [rsp+0x10],rdx
    0x2457a37: mov    QWORD PTR [rcx+0x10],rax
    0x2457a3b: lea    rdi,[rsp+0x8]
    0x2457a40: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2457a45: add    rsp,0x18
    0x2457a49: ret
    0x2457a4a: add    rdi,0x10
    0x2457a4e: lea    rsi,[rsp+0x4]
    0x2457a53: mov    rdx,rax
    0x2457a56: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x2457a5b: add    rsp,0x18
    0x2457a5f: ret
    */
    throw "TODO: reconstruct 0x2457980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities>
// XP2 pending 0x2458120
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities>::CollectionFactory() {
    /* XP2 assembly
    0x2458120: push   r14
    0x2458122: push   rbx
    0x2458123: push   rax
    0x2458124: mov    rbx,rdi
    0x2458127: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x245812c: mov    rax,QWORD PTR [rip+0x16b20d5]        # 3b0a208 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities>+0x98050>
    0x2458133: add    rax,0x10
    0x2458137: mov    QWORD PTR [rbx],rax
    0x245813a: lea    rdi,[rip+0xa3ea91]        # 2e96bd2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x14a2>
    0x2458141: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2458146: mov    DWORD PTR [rbx+0x8],eax
    0x2458149: xorps  xmm0,xmm0
    0x245814c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2458150: mov    QWORD PTR [rbx+0x20],0x0
    0x2458158: add    rsp,0x8
    0x245815c: pop    rbx
    0x245815d: pop    r14
    0x245815f: ret
    0x2458160: mov    r14,rax
    0x2458163: mov    rdi,rbx
    0x2458166: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x245816b: mov    rdi,r14
    0x245816e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2458120";
}
// XP2 pending 0x2458250
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities>::~CollectionFactory() {
    /* XP2 assembly
    0x2458250: push   rbx
    0x2458251: mov    rbx,rdi
    0x2458254: mov    rax,QWORD PTR [rip+0x16b1fad]        # 3b0a208 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities>+0x98050>
    0x245825b: add    rax,0x10
    0x245825f: mov    QWORD PTR [rbx],rax
    0x2458262: lea    rdi,[rbx+0x10]
    0x2458266: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x245826b: mov    rdi,rbx
    0x245826e: pop    rbx
    0x245826f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2458250";
}
// XP2 pending 0x2458280
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities>::~CollectionFactory() {
    /* XP2 assembly
    0x2458280: push   rbx
    0x2458281: mov    rbx,rdi
    0x2458284: call   1eec940 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities>::~CollectionFactory()@plt>
    0x2458289: mov    rdi,rbx
    0x245828c: pop    rbx
    0x245828d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2458280";
}
// XP2 pending 0x24582a0
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities>::GetTypeId() const {
    /* XP2 assembly
    0x24582a0: mov    eax,DWORD PTR [rdi+0x8]
    0x24582a3: ret
    */
    throw "TODO: reconstruct 0x24582a0";
}
// XP2 pending 0x24582b0
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities>::GetTypeName() const {
    /* XP2 assembly
    0x24582b0: lea    rax,[rip+0xa3e91b]        # 2e96bd2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x14a2>
    0x24582b7: ret
    */
    throw "TODO: reconstruct 0x24582b0";
}
// XP2 pending 0x24582c0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24582c0: ret
    */
    throw "TODO: reconstruct 0x24582c0";
}
// XP2 pending 0x24582d0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x24582d0: push   r15
    0x24582d2: push   r14
    0x24582d4: push   r12
    0x24582d6: push   rbx
    0x24582d7: sub    rsp,0x58
    0x24582db: mov    r15,rdx
    0x24582de: mov    r14,rsi
    0x24582e1: mov    rbx,rdi
    0x24582e4: mov    rdi,QWORD PTR [r15+0x8]
    0x24582e8: test   rdi,rdi
    0x24582eb: je     2458328
    0x24582ed: mov    rax,QWORD PTR [rdi]
    0x24582f0: call   QWORD PTR [rax+0x28]
    0x24582f3: lea    rdi,[rsp+0x10]
    0x24582f8: mov    rsi,r14
    0x24582fb: mov    edx,eax
    0x24582fd: call   1ef26c0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities>::GetExistingCollection(int) const@plt>
    0x2458302: cmp    QWORD PTR [rsp+0x10],0x0
    0x2458308: je     2458333
    0x245830a: mov    rax,QWORD PTR [rsp+0x10]
    0x245830f: mov    QWORD PTR [rbx],rax
    0x2458312: mov    rax,QWORD PTR [rsp+0x18]
    0x2458317: mov    QWORD PTR [rbx+0x8],rax
    0x245831b: xorps  xmm0,xmm0
    0x245831e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2458323: jmp    2458403
    0x2458328: xorps  xmm0,xmm0
    0x245832b: movups XMMWORD PTR [rbx],xmm0
    0x245832e: jmp    245840d
    0x2458333: lea    r12,[rsp+0x8]
    0x2458338: mov    rdi,r12
    0x245833b: call   1f681a0 <GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities>::Allocator()@plt>
    0x2458340: lea    rdi,[rsp+0x30]
    0x2458345: mov    rsi,r12
    0x2458348: call   1e04280 <std::__1::shared_ptr<GameEffects::Collections::AllCapturedCities> std::__1::shared_ptr<GameEffects::Collections::AllCapturedCities>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities>>(GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities> const&)@plt>
    0x245834d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2458352: xorps  xmm1,xmm1
    0x2458355: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x245835a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x245835f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2458364: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2458369: lea    rdi,[rsp+0x48]
    0x245836e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2458373: lea    rdi,[rsp+0x30]
    0x2458378: call   1f484a0 <std::__1::shared_ptr<GameEffects::Collections::AllCapturedCities>::~shared_ptr()@plt>
    0x245837d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2458382: test   rdi,rdi
    0x2458385: je     24583f3
    0x2458387: mov    rax,QWORD PTR [rdi]
    0x245838a: mov    rsi,r15
    0x245838d: call   QWORD PTR [rax]
    0x245838f: test   al,al
    0x2458391: je     24583f3
    0x2458393: mov    rax,QWORD PTR [rsp+0x10]
    0x2458398: mov    QWORD PTR [rsp+0x20],rax
    0x245839d: mov    rax,QWORD PTR [rsp+0x18]
    0x24583a2: mov    QWORD PTR [rsp+0x28],rax
    0x24583a7: test   rax,rax
    0x24583aa: je     24583b5
    0x24583ac: lock add QWORD PTR [rax+0x8],0x1
    0x24583b5: mov    rdi,QWORD PTR [r15+0x8]
    0x24583b9: mov    rax,QWORD PTR [rdi]
    0x24583bc: call   QWORD PTR [rax+0x28]
    0x24583bf: lea    rsi,[rsp+0x20]
    0x24583c4: mov    rdi,r14
    0x24583c7: mov    edx,eax
    0x24583c9: call   1e28480 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x24583ce: lea    rdi,[rsp+0x20]
    0x24583d3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24583d8: mov    rax,QWORD PTR [rsp+0x10]
    0x24583dd: mov    QWORD PTR [rbx],rax
    0x24583e0: mov    rax,QWORD PTR [rsp+0x18]
    0x24583e5: mov    QWORD PTR [rbx+0x8],rax
    0x24583e9: xorps  xmm0,xmm0
    0x24583ec: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24583f1: jmp    24583f9
    0x24583f3: xorps  xmm0,xmm0
    0x24583f6: movups XMMWORD PTR [rbx],xmm0
    0x24583f9: lea    rdi,[rsp+0x8]
    0x24583fe: call   1ebbd50 <GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities>::~Allocator()@plt>
    0x2458403: lea    rdi,[rsp+0x10]
    0x2458408: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245840d: mov    rax,rbx
    0x2458410: add    rsp,0x58
    0x2458414: pop    rbx
    0x2458415: pop    r12
    0x2458417: pop    r14
    0x2458419: pop    r15
    0x245841b: ret
    0x245841c: mov    rbx,rax
    0x245841f: lea    rdi,[rsp+0x20]
    0x2458424: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2458429: jmp    2458430
    0x245842b: jmp    245842d
    0x245842d: mov    rbx,rax
    0x2458430: lea    rdi,[rsp+0x8]
    0x2458435: call   1ebbd50 <GameEffects::Memory::Allocator<GameEffects::Collections::AllCapturedCities>::~Allocator()@plt>
    0x245843a: lea    rdi,[rsp+0x10]
    0x245843f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2458444: mov    rdi,rbx
    0x2458447: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24582d0";
}
// XP2 pending 0x2458450
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2458450: push   rbp
    0x2458451: push   r15
    0x2458453: push   r14
    0x2458455: push   r12
    0x2458457: push   rbx
    0x2458458: sub    rsp,0x10
    0x245845c: mov    r12d,edx
    0x245845f: mov    r14,rdi
    0x2458462: mov    rbx,QWORD PTR [rsi+0x10]
    0x2458466: mov    rbp,QWORD PTR [rsi+0x18]
    0x245846a: cmp    rbx,rbp
    0x245846d: je     24584aa
    0x245846f: sub    rbp,rbx
    0x2458472: add    rbx,0x8
    0x2458476: mov    r15,rsp
    0x2458479: nop    DWORD PTR [rax+0x0]
    0x2458480: cmp    DWORD PTR [rbx-0x8],r12d
    0x2458484: jne    24584a0
    0x2458486: mov    rdi,r15
    0x2458489: mov    rsi,rbx
    0x245848c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2458491: cmp    QWORD PTR [rsp],0x0
    0x2458496: jne    24584b3
    0x2458498: mov    rdi,r15
    0x245849b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24584a0: add    rbx,0x18
    0x24584a4: add    rbp,0xffffffffffffffe8
    0x24584a8: jne    2458480
    0x24584aa: xorps  xmm0,xmm0
    0x24584ad: movups XMMWORD PTR [r14],xmm0
    0x24584b1: jmp    24584d2
    0x24584b3: mov    rax,QWORD PTR [rsp]
    0x24584b7: mov    QWORD PTR [r14],rax
    0x24584ba: mov    rax,QWORD PTR [rsp+0x8]
    0x24584bf: mov    QWORD PTR [r14+0x8],rax
    0x24584c3: xorps  xmm0,xmm0
    0x24584c6: movaps XMMWORD PTR [rsp],xmm0
    0x24584ca: mov    rdi,rsp
    0x24584cd: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24584d2: mov    rax,r14
    0x24584d5: add    rsp,0x10
    0x24584d9: pop    rbx
    0x24584da: pop    r12
    0x24584dc: pop    r14
    0x24584de: pop    r15
    0x24584e0: pop    rbp
    0x24584e1: ret
    */
    throw "TODO: reconstruct 0x2458450";
}
// XP2 pending 0x2458530
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCapturedCities>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2458530: sub    rsp,0x18
    0x2458534: mov    DWORD PTR [rsp+0x4],edx
    0x2458538: mov    rax,rsi
    0x245853b: mov    rcx,QWORD PTR [rdi+0x10]
    0x245853f: mov    rdx,QWORD PTR [rdi+0x18]
    0x2458543: cmp    rcx,rdx
    0x2458546: je     245856c
    0x2458548: nop    DWORD PTR [rax+rax*1+0x0]
    0x2458550: mov    rsi,QWORD PTR [rcx+0x10]
    0x2458554: test   rsi,rsi
    0x2458557: je     24585a7
    0x2458559: mov    rsi,QWORD PTR [rsi+0x8]
    0x245855d: cmp    rsi,0xffffffffffffffff
    0x2458561: je     24585a7
    0x2458563: add    rcx,0x18
    0x2458567: cmp    rdx,rcx
    0x245856a: jne    2458550
    0x245856c: mov    rcx,QWORD PTR [rdi+0x18]
    0x2458570: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2458574: jae    24585fa
    0x245857a: mov    edx,DWORD PTR [rsp+0x4]
    0x245857e: mov    DWORD PTR [rcx],edx
    0x2458580: mov    rdx,QWORD PTR [rax]
    0x2458583: mov    QWORD PTR [rcx+0x8],rdx
    0x2458587: mov    rax,QWORD PTR [rax+0x8]
    0x245858b: mov    QWORD PTR [rcx+0x10],rax
    0x245858f: test   rax,rax
    0x2458592: je     245859d
    0x2458594: lock add QWORD PTR [rax+0x10],0x1
    0x245859d: add    QWORD PTR [rdi+0x18],0x18
    0x24585a2: add    rsp,0x18
    0x24585a6: ret
    0x24585a7: mov    edx,DWORD PTR [rsp+0x4]
    0x24585ab: mov    DWORD PTR [rcx],edx
    0x24585ad: mov    rdx,QWORD PTR [rax]
    0x24585b0: mov    QWORD PTR [rsp+0x8],rdx
    0x24585b5: mov    rax,QWORD PTR [rax+0x8]
    0x24585b9: mov    QWORD PTR [rsp+0x10],rax
    0x24585be: test   rax,rax
    0x24585c1: je     24585cc
    0x24585c3: lock add QWORD PTR [rax+0x10],0x1
    0x24585cc: mov    rax,QWORD PTR [rcx+0x8]
    0x24585d0: mov    QWORD PTR [rsp+0x8],rax
    0x24585d5: mov    QWORD PTR [rcx+0x8],rdx
    0x24585d9: mov    rax,QWORD PTR [rsp+0x10]
    0x24585de: mov    rdx,QWORD PTR [rcx+0x10]
    0x24585e2: mov    QWORD PTR [rsp+0x10],rdx
    0x24585e7: mov    QWORD PTR [rcx+0x10],rax
    0x24585eb: lea    rdi,[rsp+0x8]
    0x24585f0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x24585f5: add    rsp,0x18
    0x24585f9: ret
    0x24585fa: add    rdi,0x10
    0x24585fe: lea    rsi,[rsp+0x4]
    0x2458603: mov    rdx,rax
    0x2458606: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x245860b: add    rsp,0x18
    0x245860f: ret
    */
    throw "TODO: reconstruct 0x2458530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities>
// XP2 pending 0x2560250
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities>::CollectionFactory() {
    /* XP2 assembly
    0x2560250: push   r14
    0x2560252: push   rbx
    0x2560253: push   rax
    0x2560254: mov    rbx,rdi
    0x2560257: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x256025c: mov    rax,QWORD PTR [rip+0x15a81a5]        # 3b08408 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities>+0x789b0>
    0x2560263: add    rax,0x10
    0x2560267: mov    QWORD PTR [rbx],rax
    0x256026a: lea    rdi,[rip+0x8b394a]        # 2e13bbb <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x210b>
    0x2560271: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2560276: mov    DWORD PTR [rbx+0x8],eax
    0x2560279: xorps  xmm0,xmm0
    0x256027c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2560280: mov    QWORD PTR [rbx+0x20],0x0
    0x2560288: add    rsp,0x8
    0x256028c: pop    rbx
    0x256028d: pop    r14
    0x256028f: ret
    0x2560290: mov    r14,rax
    0x2560293: mov    rdi,rbx
    0x2560296: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x256029b: mov    rdi,r14
    0x256029e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2560250";
}
// XP2 pending 0x2560380
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities>::~CollectionFactory() {
    /* XP2 assembly
    0x2560380: push   rbx
    0x2560381: mov    rbx,rdi
    0x2560384: mov    rax,QWORD PTR [rip+0x15a807d]        # 3b08408 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities>+0x789b0>
    0x256038b: add    rax,0x10
    0x256038f: mov    QWORD PTR [rbx],rax
    0x2560392: lea    rdi,[rbx+0x10]
    0x2560396: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x256039b: mov    rdi,rbx
    0x256039e: pop    rbx
    0x256039f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2560380";
}
// XP2 pending 0x25603b0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities>::~CollectionFactory() {
    /* XP2 assembly
    0x25603b0: push   rbx
    0x25603b1: mov    rbx,rdi
    0x25603b4: call   1f9d750 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities>::~CollectionFactory()@plt>
    0x25603b9: mov    rdi,rbx
    0x25603bc: pop    rbx
    0x25603bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25603b0";
}
// XP2 pending 0x25603d0
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities>::GetTypeId() const {
    /* XP2 assembly
    0x25603d0: mov    eax,DWORD PTR [rdi+0x8]
    0x25603d3: ret
    */
    throw "TODO: reconstruct 0x25603d0";
}
// XP2 pending 0x25603e0
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities>::GetTypeName() const {
    /* XP2 assembly
    0x25603e0: lea    rax,[rip+0x8b37d4]        # 2e13bbb <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x210b>
    0x25603e7: ret
    */
    throw "TODO: reconstruct 0x25603e0";
}
// XP2 pending 0x25603f0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25603f0: ret
    */
    throw "TODO: reconstruct 0x25603f0";
}
// XP2 pending 0x2560400
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2560400: push   r15
    0x2560402: push   r14
    0x2560404: push   r12
    0x2560406: push   rbx
    0x2560407: sub    rsp,0x58
    0x256040b: mov    r15,rdx
    0x256040e: mov    r14,rsi
    0x2560411: mov    rbx,rdi
    0x2560414: mov    rdi,QWORD PTR [r15+0x8]
    0x2560418: test   rdi,rdi
    0x256041b: je     2560458
    0x256041d: mov    rax,QWORD PTR [rdi]
    0x2560420: call   QWORD PTR [rax+0x28]
    0x2560423: lea    rdi,[rsp+0x10]
    0x2560428: mov    rsi,r14
    0x256042b: mov    edx,eax
    0x256042d: call   1f43f60 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities>::GetExistingCollection(int) const@plt>
    0x2560432: cmp    QWORD PTR [rsp+0x10],0x0
    0x2560438: je     2560463
    0x256043a: mov    rax,QWORD PTR [rsp+0x10]
    0x256043f: mov    QWORD PTR [rbx],rax
    0x2560442: mov    rax,QWORD PTR [rsp+0x18]
    0x2560447: mov    QWORD PTR [rbx+0x8],rax
    0x256044b: xorps  xmm0,xmm0
    0x256044e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2560453: jmp    2560533
    0x2560458: xorps  xmm0,xmm0
    0x256045b: movups XMMWORD PTR [rbx],xmm0
    0x256045e: jmp    256053d
    0x2560463: lea    r12,[rsp+0x8]
    0x2560468: mov    rdi,r12
    0x256046b: call   1f2db90 <GameEffects::Memory::Allocator<GameEffects::Collections::AllCities>::Allocator()@plt>
    0x2560470: lea    rdi,[rsp+0x30]
    0x2560475: mov    rsi,r12
    0x2560478: call   1e628d0 <std::__1::shared_ptr<GameEffects::Collections::AllCities> std::__1::shared_ptr<GameEffects::Collections::AllCities>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::AllCities>>(GameEffects::Memory::Allocator<GameEffects::Collections::AllCities> const&)@plt>
    0x256047d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2560482: xorps  xmm1,xmm1
    0x2560485: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x256048a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x256048f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2560494: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2560499: lea    rdi,[rsp+0x48]
    0x256049e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25604a3: lea    rdi,[rsp+0x30]
    0x25604a8: call   1ea53f0 <std::__1::shared_ptr<GameEffects::Collections::AllCities>::~shared_ptr()@plt>
    0x25604ad: mov    rdi,QWORD PTR [rsp+0x10]
    0x25604b2: test   rdi,rdi
    0x25604b5: je     2560523
    0x25604b7: mov    rax,QWORD PTR [rdi]
    0x25604ba: mov    rsi,r15
    0x25604bd: call   QWORD PTR [rax]
    0x25604bf: test   al,al
    0x25604c1: je     2560523
    0x25604c3: mov    rax,QWORD PTR [rsp+0x10]
    0x25604c8: mov    QWORD PTR [rsp+0x20],rax
    0x25604cd: mov    rax,QWORD PTR [rsp+0x18]
    0x25604d2: mov    QWORD PTR [rsp+0x28],rax
    0x25604d7: test   rax,rax
    0x25604da: je     25604e5
    0x25604dc: lock add QWORD PTR [rax+0x8],0x1
    0x25604e5: mov    rdi,QWORD PTR [r15+0x8]
    0x25604e9: mov    rax,QWORD PTR [rdi]
    0x25604ec: call   QWORD PTR [rax+0x28]
    0x25604ef: lea    rsi,[rsp+0x20]
    0x25604f4: mov    rdi,r14
    0x25604f7: mov    edx,eax
    0x25604f9: call   1e53c70 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x25604fe: lea    rdi,[rsp+0x20]
    0x2560503: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2560508: mov    rax,QWORD PTR [rsp+0x10]
    0x256050d: mov    QWORD PTR [rbx],rax
    0x2560510: mov    rax,QWORD PTR [rsp+0x18]
    0x2560515: mov    QWORD PTR [rbx+0x8],rax
    0x2560519: xorps  xmm0,xmm0
    0x256051c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2560521: jmp    2560529
    0x2560523: xorps  xmm0,xmm0
    0x2560526: movups XMMWORD PTR [rbx],xmm0
    0x2560529: lea    rdi,[rsp+0x8]
    0x256052e: call   1e73610 <GameEffects::Memory::Allocator<GameEffects::Collections::AllCities>::~Allocator()@plt>
    0x2560533: lea    rdi,[rsp+0x10]
    0x2560538: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256053d: mov    rax,rbx
    0x2560540: add    rsp,0x58
    0x2560544: pop    rbx
    0x2560545: pop    r12
    0x2560547: pop    r14
    0x2560549: pop    r15
    0x256054b: ret
    0x256054c: mov    rbx,rax
    0x256054f: lea    rdi,[rsp+0x20]
    0x2560554: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2560559: jmp    2560560
    0x256055b: jmp    256055d
    0x256055d: mov    rbx,rax
    0x2560560: lea    rdi,[rsp+0x8]
    0x2560565: call   1e73610 <GameEffects::Memory::Allocator<GameEffects::Collections::AllCities>::~Allocator()@plt>
    0x256056a: lea    rdi,[rsp+0x10]
    0x256056f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2560574: mov    rdi,rbx
    0x2560577: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2560400";
}
// XP2 pending 0x2560580
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2560580: push   rbp
    0x2560581: push   r15
    0x2560583: push   r14
    0x2560585: push   r12
    0x2560587: push   rbx
    0x2560588: sub    rsp,0x10
    0x256058c: mov    r12d,edx
    0x256058f: mov    r14,rdi
    0x2560592: mov    rbx,QWORD PTR [rsi+0x10]
    0x2560596: mov    rbp,QWORD PTR [rsi+0x18]
    0x256059a: cmp    rbx,rbp
    0x256059d: je     25605da
    0x256059f: sub    rbp,rbx
    0x25605a2: add    rbx,0x8
    0x25605a6: mov    r15,rsp
    0x25605a9: nop    DWORD PTR [rax+0x0]
    0x25605b0: cmp    DWORD PTR [rbx-0x8],r12d
    0x25605b4: jne    25605d0
    0x25605b6: mov    rdi,r15
    0x25605b9: mov    rsi,rbx
    0x25605bc: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x25605c1: cmp    QWORD PTR [rsp],0x0
    0x25605c6: jne    25605e3
    0x25605c8: mov    rdi,r15
    0x25605cb: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25605d0: add    rbx,0x18
    0x25605d4: add    rbp,0xffffffffffffffe8
    0x25605d8: jne    25605b0
    0x25605da: xorps  xmm0,xmm0
    0x25605dd: movups XMMWORD PTR [r14],xmm0
    0x25605e1: jmp    2560602
    0x25605e3: mov    rax,QWORD PTR [rsp]
    0x25605e7: mov    QWORD PTR [r14],rax
    0x25605ea: mov    rax,QWORD PTR [rsp+0x8]
    0x25605ef: mov    QWORD PTR [r14+0x8],rax
    0x25605f3: xorps  xmm0,xmm0
    0x25605f6: movaps XMMWORD PTR [rsp],xmm0
    0x25605fa: mov    rdi,rsp
    0x25605fd: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2560602: mov    rax,r14
    0x2560605: add    rsp,0x10
    0x2560609: pop    rbx
    0x256060a: pop    r12
    0x256060c: pop    r14
    0x256060e: pop    r15
    0x2560610: pop    rbp
    0x2560611: ret
    */
    throw "TODO: reconstruct 0x2560580";
}
// XP2 pending 0x2560660
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllCities>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2560660: sub    rsp,0x18
    0x2560664: mov    DWORD PTR [rsp+0x4],edx
    0x2560668: mov    rax,rsi
    0x256066b: mov    rcx,QWORD PTR [rdi+0x10]
    0x256066f: mov    rdx,QWORD PTR [rdi+0x18]
    0x2560673: cmp    rcx,rdx
    0x2560676: je     256069c
    0x2560678: nop    DWORD PTR [rax+rax*1+0x0]
    0x2560680: mov    rsi,QWORD PTR [rcx+0x10]
    0x2560684: test   rsi,rsi
    0x2560687: je     25606d7
    0x2560689: mov    rsi,QWORD PTR [rsi+0x8]
    0x256068d: cmp    rsi,0xffffffffffffffff
    0x2560691: je     25606d7
    0x2560693: add    rcx,0x18
    0x2560697: cmp    rdx,rcx
    0x256069a: jne    2560680
    0x256069c: mov    rcx,QWORD PTR [rdi+0x18]
    0x25606a0: cmp    rcx,QWORD PTR [rdi+0x20]
    0x25606a4: jae    256072a
    0x25606aa: mov    edx,DWORD PTR [rsp+0x4]
    0x25606ae: mov    DWORD PTR [rcx],edx
    0x25606b0: mov    rdx,QWORD PTR [rax]
    0x25606b3: mov    QWORD PTR [rcx+0x8],rdx
    0x25606b7: mov    rax,QWORD PTR [rax+0x8]
    0x25606bb: mov    QWORD PTR [rcx+0x10],rax
    0x25606bf: test   rax,rax
    0x25606c2: je     25606cd
    0x25606c4: lock add QWORD PTR [rax+0x10],0x1
    0x25606cd: add    QWORD PTR [rdi+0x18],0x18
    0x25606d2: add    rsp,0x18
    0x25606d6: ret
    0x25606d7: mov    edx,DWORD PTR [rsp+0x4]
    0x25606db: mov    DWORD PTR [rcx],edx
    0x25606dd: mov    rdx,QWORD PTR [rax]
    0x25606e0: mov    QWORD PTR [rsp+0x8],rdx
    0x25606e5: mov    rax,QWORD PTR [rax+0x8]
    0x25606e9: mov    QWORD PTR [rsp+0x10],rax
    0x25606ee: test   rax,rax
    0x25606f1: je     25606fc
    0x25606f3: lock add QWORD PTR [rax+0x10],0x1
    0x25606fc: mov    rax,QWORD PTR [rcx+0x8]
    0x2560700: mov    QWORD PTR [rsp+0x8],rax
    0x2560705: mov    QWORD PTR [rcx+0x8],rdx
    0x2560709: mov    rax,QWORD PTR [rsp+0x10]
    0x256070e: mov    rdx,QWORD PTR [rcx+0x10]
    0x2560712: mov    QWORD PTR [rsp+0x10],rdx
    0x2560717: mov    QWORD PTR [rcx+0x10],rax
    0x256071b: lea    rdi,[rsp+0x8]
    0x2560720: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2560725: add    rsp,0x18
    0x2560729: ret
    0x256072a: add    rdi,0x10
    0x256072e: lea    rsi,[rsp+0x4]
    0x2560733: mov    rdx,rax
    0x2560736: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x256073b: add    rsp,0x18
    0x256073f: ret
    */
    throw "TODO: reconstruct 0x2560660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts>
// XP2 pending 0x2560b20
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts>::CollectionFactory() {
    /* XP2 assembly
    0x2560b20: push   r14
    0x2560b22: push   rbx
    0x2560b23: push   rax
    0x2560b24: mov    rbx,rdi
    0x2560b27: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x2560b2c: mov    rax,QWORD PTR [rip+0x15b5cfd]        # 3b16830 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts>+0x86d28>
    0x2560b33: add    rax,0x10
    0x2560b37: mov    QWORD PTR [rbx],rax
    0x2560b3a: lea    rdi,[rip+0x93cd40]        # 2e9d881 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8151>
    0x2560b41: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2560b46: mov    DWORD PTR [rbx+0x8],eax
    0x2560b49: xorps  xmm0,xmm0
    0x2560b4c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2560b50: mov    QWORD PTR [rbx+0x20],0x0
    0x2560b58: add    rsp,0x8
    0x2560b5c: pop    rbx
    0x2560b5d: pop    r14
    0x2560b5f: ret
    0x2560b60: mov    r14,rax
    0x2560b63: mov    rdi,rbx
    0x2560b66: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x2560b6b: mov    rdi,r14
    0x2560b6e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2560b20";
}
// XP2 pending 0x2560c50
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts>::~CollectionFactory() {
    /* XP2 assembly
    0x2560c50: push   rbx
    0x2560c51: mov    rbx,rdi
    0x2560c54: mov    rax,QWORD PTR [rip+0x15b5bd5]        # 3b16830 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts>+0x86d28>
    0x2560c5b: add    rax,0x10
    0x2560c5f: mov    QWORD PTR [rbx],rax
    0x2560c62: lea    rdi,[rbx+0x10]
    0x2560c66: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x2560c6b: mov    rdi,rbx
    0x2560c6e: pop    rbx
    0x2560c6f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2560c50";
}
// XP2 pending 0x2560c80
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts>::~CollectionFactory() {
    /* XP2 assembly
    0x2560c80: push   rbx
    0x2560c81: mov    rbx,rdi
    0x2560c84: call   1e5fec0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts>::~CollectionFactory()@plt>
    0x2560c89: mov    rdi,rbx
    0x2560c8c: pop    rbx
    0x2560c8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2560c80";
}
// XP2 pending 0x2560ca0
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts>::GetTypeId() const {
    /* XP2 assembly
    0x2560ca0: mov    eax,DWORD PTR [rdi+0x8]
    0x2560ca3: ret
    */
    throw "TODO: reconstruct 0x2560ca0";
}
// XP2 pending 0x2560cb0
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts>::GetTypeName() const {
    /* XP2 assembly
    0x2560cb0: lea    rax,[rip+0x93cbca]        # 2e9d881 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8151>
    0x2560cb7: ret
    */
    throw "TODO: reconstruct 0x2560cb0";
}
// XP2 pending 0x2560cc0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2560cc0: ret
    */
    throw "TODO: reconstruct 0x2560cc0";
}
// XP2 pending 0x2560cd0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2560cd0: push   r15
    0x2560cd2: push   r14
    0x2560cd4: push   r12
    0x2560cd6: push   rbx
    0x2560cd7: sub    rsp,0x58
    0x2560cdb: mov    r15,rdx
    0x2560cde: mov    r14,rsi
    0x2560ce1: mov    rbx,rdi
    0x2560ce4: mov    rdi,QWORD PTR [r15+0x8]
    0x2560ce8: test   rdi,rdi
    0x2560ceb: je     2560d28
    0x2560ced: mov    rax,QWORD PTR [rdi]
    0x2560cf0: call   QWORD PTR [rax+0x28]
    0x2560cf3: lea    rdi,[rsp+0x10]
    0x2560cf8: mov    rsi,r14
    0x2560cfb: mov    edx,eax
    0x2560cfd: call   1f1d970 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts>::GetExistingCollection(int) const@plt>
    0x2560d02: cmp    QWORD PTR [rsp+0x10],0x0
    0x2560d08: je     2560d33
    0x2560d0a: mov    rax,QWORD PTR [rsp+0x10]
    0x2560d0f: mov    QWORD PTR [rbx],rax
    0x2560d12: mov    rax,QWORD PTR [rsp+0x18]
    0x2560d17: mov    QWORD PTR [rbx+0x8],rax
    0x2560d1b: xorps  xmm0,xmm0
    0x2560d1e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2560d23: jmp    2560e03
    0x2560d28: xorps  xmm0,xmm0
    0x2560d2b: movups XMMWORD PTR [rbx],xmm0
    0x2560d2e: jmp    2560e0d
    0x2560d33: lea    r12,[rsp+0x8]
    0x2560d38: mov    rdi,r12
    0x2560d3b: call   1e27260 <GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts>::Allocator()@plt>
    0x2560d40: lea    rdi,[rsp+0x30]
    0x2560d45: mov    rsi,r12
    0x2560d48: call   1ea7340 <std::__1::shared_ptr<GameEffects::Collections::AllDistricts> std::__1::shared_ptr<GameEffects::Collections::AllDistricts>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts>>(GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts> const&)@plt>
    0x2560d4d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2560d52: xorps  xmm1,xmm1
    0x2560d55: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x2560d5a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x2560d5f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2560d64: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2560d69: lea    rdi,[rsp+0x48]
    0x2560d6e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2560d73: lea    rdi,[rsp+0x30]
    0x2560d78: call   1f73c20 <std::__1::shared_ptr<GameEffects::Collections::AllDistricts>::~shared_ptr()@plt>
    0x2560d7d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2560d82: test   rdi,rdi
    0x2560d85: je     2560df3
    0x2560d87: mov    rax,QWORD PTR [rdi]
    0x2560d8a: mov    rsi,r15
    0x2560d8d: call   QWORD PTR [rax]
    0x2560d8f: test   al,al
    0x2560d91: je     2560df3
    0x2560d93: mov    rax,QWORD PTR [rsp+0x10]
    0x2560d98: mov    QWORD PTR [rsp+0x20],rax
    0x2560d9d: mov    rax,QWORD PTR [rsp+0x18]
    0x2560da2: mov    QWORD PTR [rsp+0x28],rax
    0x2560da7: test   rax,rax
    0x2560daa: je     2560db5
    0x2560dac: lock add QWORD PTR [rax+0x8],0x1
    0x2560db5: mov    rdi,QWORD PTR [r15+0x8]
    0x2560db9: mov    rax,QWORD PTR [rdi]
    0x2560dbc: call   QWORD PTR [rax+0x28]
    0x2560dbf: lea    rsi,[rsp+0x20]
    0x2560dc4: mov    rdi,r14
    0x2560dc7: mov    edx,eax
    0x2560dc9: call   1e39a10 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x2560dce: lea    rdi,[rsp+0x20]
    0x2560dd3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2560dd8: mov    rax,QWORD PTR [rsp+0x10]
    0x2560ddd: mov    QWORD PTR [rbx],rax
    0x2560de0: mov    rax,QWORD PTR [rsp+0x18]
    0x2560de5: mov    QWORD PTR [rbx+0x8],rax
    0x2560de9: xorps  xmm0,xmm0
    0x2560dec: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2560df1: jmp    2560df9
    0x2560df3: xorps  xmm0,xmm0
    0x2560df6: movups XMMWORD PTR [rbx],xmm0
    0x2560df9: lea    rdi,[rsp+0x8]
    0x2560dfe: call   1e10ef0 <GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts>::~Allocator()@plt>
    0x2560e03: lea    rdi,[rsp+0x10]
    0x2560e08: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2560e0d: mov    rax,rbx
    0x2560e10: add    rsp,0x58
    0x2560e14: pop    rbx
    0x2560e15: pop    r12
    0x2560e17: pop    r14
    0x2560e19: pop    r15
    0x2560e1b: ret
    0x2560e1c: mov    rbx,rax
    0x2560e1f: lea    rdi,[rsp+0x20]
    0x2560e24: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2560e29: jmp    2560e30
    0x2560e2b: jmp    2560e2d
    0x2560e2d: mov    rbx,rax
    0x2560e30: lea    rdi,[rsp+0x8]
    0x2560e35: call   1e10ef0 <GameEffects::Memory::Allocator<GameEffects::Collections::AllDistricts>::~Allocator()@plt>
    0x2560e3a: lea    rdi,[rsp+0x10]
    0x2560e3f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2560e44: mov    rdi,rbx
    0x2560e47: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2560cd0";
}
// XP2 pending 0x2560e50
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2560e50: push   rbp
    0x2560e51: push   r15
    0x2560e53: push   r14
    0x2560e55: push   r12
    0x2560e57: push   rbx
    0x2560e58: sub    rsp,0x10
    0x2560e5c: mov    r12d,edx
    0x2560e5f: mov    r14,rdi
    0x2560e62: mov    rbx,QWORD PTR [rsi+0x10]
    0x2560e66: mov    rbp,QWORD PTR [rsi+0x18]
    0x2560e6a: cmp    rbx,rbp
    0x2560e6d: je     2560eaa
    0x2560e6f: sub    rbp,rbx
    0x2560e72: add    rbx,0x8
    0x2560e76: mov    r15,rsp
    0x2560e79: nop    DWORD PTR [rax+0x0]
    0x2560e80: cmp    DWORD PTR [rbx-0x8],r12d
    0x2560e84: jne    2560ea0
    0x2560e86: mov    rdi,r15
    0x2560e89: mov    rsi,rbx
    0x2560e8c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2560e91: cmp    QWORD PTR [rsp],0x0
    0x2560e96: jne    2560eb3
    0x2560e98: mov    rdi,r15
    0x2560e9b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2560ea0: add    rbx,0x18
    0x2560ea4: add    rbp,0xffffffffffffffe8
    0x2560ea8: jne    2560e80
    0x2560eaa: xorps  xmm0,xmm0
    0x2560ead: movups XMMWORD PTR [r14],xmm0
    0x2560eb1: jmp    2560ed2
    0x2560eb3: mov    rax,QWORD PTR [rsp]
    0x2560eb7: mov    QWORD PTR [r14],rax
    0x2560eba: mov    rax,QWORD PTR [rsp+0x8]
    0x2560ebf: mov    QWORD PTR [r14+0x8],rax
    0x2560ec3: xorps  xmm0,xmm0
    0x2560ec6: movaps XMMWORD PTR [rsp],xmm0
    0x2560eca: mov    rdi,rsp
    0x2560ecd: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2560ed2: mov    rax,r14
    0x2560ed5: add    rsp,0x10
    0x2560ed9: pop    rbx
    0x2560eda: pop    r12
    0x2560edc: pop    r14
    0x2560ede: pop    r15
    0x2560ee0: pop    rbp
    0x2560ee1: ret
    */
    throw "TODO: reconstruct 0x2560e50";
}
// XP2 pending 0x2560f30
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllDistricts>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2560f30: sub    rsp,0x18
    0x2560f34: mov    DWORD PTR [rsp+0x4],edx
    0x2560f38: mov    rax,rsi
    0x2560f3b: mov    rcx,QWORD PTR [rdi+0x10]
    0x2560f3f: mov    rdx,QWORD PTR [rdi+0x18]
    0x2560f43: cmp    rcx,rdx
    0x2560f46: je     2560f6c
    0x2560f48: nop    DWORD PTR [rax+rax*1+0x0]
    0x2560f50: mov    rsi,QWORD PTR [rcx+0x10]
    0x2560f54: test   rsi,rsi
    0x2560f57: je     2560fa7
    0x2560f59: mov    rsi,QWORD PTR [rsi+0x8]
    0x2560f5d: cmp    rsi,0xffffffffffffffff
    0x2560f61: je     2560fa7
    0x2560f63: add    rcx,0x18
    0x2560f67: cmp    rdx,rcx
    0x2560f6a: jne    2560f50
    0x2560f6c: mov    rcx,QWORD PTR [rdi+0x18]
    0x2560f70: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2560f74: jae    2560ffa
    0x2560f7a: mov    edx,DWORD PTR [rsp+0x4]
    0x2560f7e: mov    DWORD PTR [rcx],edx
    0x2560f80: mov    rdx,QWORD PTR [rax]
    0x2560f83: mov    QWORD PTR [rcx+0x8],rdx
    0x2560f87: mov    rax,QWORD PTR [rax+0x8]
    0x2560f8b: mov    QWORD PTR [rcx+0x10],rax
    0x2560f8f: test   rax,rax
    0x2560f92: je     2560f9d
    0x2560f94: lock add QWORD PTR [rax+0x10],0x1
    0x2560f9d: add    QWORD PTR [rdi+0x18],0x18
    0x2560fa2: add    rsp,0x18
    0x2560fa6: ret
    0x2560fa7: mov    edx,DWORD PTR [rsp+0x4]
    0x2560fab: mov    DWORD PTR [rcx],edx
    0x2560fad: mov    rdx,QWORD PTR [rax]
    0x2560fb0: mov    QWORD PTR [rsp+0x8],rdx
    0x2560fb5: mov    rax,QWORD PTR [rax+0x8]
    0x2560fb9: mov    QWORD PTR [rsp+0x10],rax
    0x2560fbe: test   rax,rax
    0x2560fc1: je     2560fcc
    0x2560fc3: lock add QWORD PTR [rax+0x10],0x1
    0x2560fcc: mov    rax,QWORD PTR [rcx+0x8]
    0x2560fd0: mov    QWORD PTR [rsp+0x8],rax
    0x2560fd5: mov    QWORD PTR [rcx+0x8],rdx
    0x2560fd9: mov    rax,QWORD PTR [rsp+0x10]
    0x2560fde: mov    rdx,QWORD PTR [rcx+0x10]
    0x2560fe2: mov    QWORD PTR [rsp+0x10],rdx
    0x2560fe7: mov    QWORD PTR [rcx+0x10],rax
    0x2560feb: lea    rdi,[rsp+0x8]
    0x2560ff0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2560ff5: add    rsp,0x18
    0x2560ff9: ret
    0x2560ffa: add    rdi,0x10
    0x2560ffe: lea    rsi,[rsp+0x4]
    0x2561003: mov    rdx,rax
    0x2561006: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x256100b: add    rsp,0x18
    0x256100f: ret
    */
    throw "TODO: reconstruct 0x2560f30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers>
// XP2 pending 0x2458ac0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers>::CollectionFactory() {
    /* XP2 assembly
    0x2458ac0: push   r14
    0x2458ac2: push   rbx
    0x2458ac3: push   rax
    0x2458ac4: mov    rbx,rdi
    0x2458ac7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x2458acc: mov    rax,QWORD PTR [rip+0x16baf25]        # 3b139f8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers>+0xa16f0>
    0x2458ad3: add    rax,0x10
    0x2458ad7: mov    QWORD PTR [rbx],rax
    0x2458ada: lea    rdi,[rip+0x9bb0f0]        # 2e13bd1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2121>
    0x2458ae1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2458ae6: mov    DWORD PTR [rbx+0x8],eax
    0x2458ae9: xorps  xmm0,xmm0
    0x2458aec: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2458af0: mov    QWORD PTR [rbx+0x20],0x0
    0x2458af8: add    rsp,0x8
    0x2458afc: pop    rbx
    0x2458afd: pop    r14
    0x2458aff: ret
    0x2458b00: mov    r14,rax
    0x2458b03: mov    rdi,rbx
    0x2458b06: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x2458b0b: mov    rdi,r14
    0x2458b0e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2458ac0";
}
// XP2 pending 0x2458bf0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers>::~CollectionFactory() {
    /* XP2 assembly
    0x2458bf0: push   rbx
    0x2458bf1: mov    rbx,rdi
    0x2458bf4: mov    rax,QWORD PTR [rip+0x16badfd]        # 3b139f8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers>+0xa16f0>
    0x2458bfb: add    rax,0x10
    0x2458bff: mov    QWORD PTR [rbx],rax
    0x2458c02: lea    rdi,[rbx+0x10]
    0x2458c06: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x2458c0b: mov    rdi,rbx
    0x2458c0e: pop    rbx
    0x2458c0f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2458bf0";
}
// XP2 pending 0x2458c20
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers>::~CollectionFactory() {
    /* XP2 assembly
    0x2458c20: push   rbx
    0x2458c21: mov    rbx,rdi
    0x2458c24: call   1f02670 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers>::~CollectionFactory()@plt>
    0x2458c29: mov    rdi,rbx
    0x2458c2c: pop    rbx
    0x2458c2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2458c20";
}
// XP2 pending 0x2458c40
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers>::GetTypeId() const {
    /* XP2 assembly
    0x2458c40: mov    eax,DWORD PTR [rdi+0x8]
    0x2458c43: ret
    */
    throw "TODO: reconstruct 0x2458c40";
}
// XP2 pending 0x2458c50
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers>::GetTypeName() const {
    /* XP2 assembly
    0x2458c50: lea    rax,[rip+0x9baf7a]        # 2e13bd1 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2121>
    0x2458c57: ret
    */
    throw "TODO: reconstruct 0x2458c50";
}
// XP2 pending 0x2458c60
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2458c60: ret
    */
    throw "TODO: reconstruct 0x2458c60";
}
// XP2 pending 0x2458c70
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2458c70: push   r15
    0x2458c72: push   r14
    0x2458c74: push   r12
    0x2458c76: push   rbx
    0x2458c77: sub    rsp,0x58
    0x2458c7b: mov    r15,rdx
    0x2458c7e: mov    r14,rsi
    0x2458c81: mov    rbx,rdi
    0x2458c84: mov    rdi,QWORD PTR [r15+0x8]
    0x2458c88: test   rdi,rdi
    0x2458c8b: je     2458cc8
    0x2458c8d: mov    rax,QWORD PTR [rdi]
    0x2458c90: call   QWORD PTR [rax+0x28]
    0x2458c93: lea    rdi,[rsp+0x10]
    0x2458c98: mov    rsi,r14
    0x2458c9b: mov    edx,eax
    0x2458c9d: call   1ede130 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers>::GetExistingCollection(int) const@plt>
    0x2458ca2: cmp    QWORD PTR [rsp+0x10],0x0
    0x2458ca8: je     2458cd3
    0x2458caa: mov    rax,QWORD PTR [rsp+0x10]
    0x2458caf: mov    QWORD PTR [rbx],rax
    0x2458cb2: mov    rax,QWORD PTR [rsp+0x18]
    0x2458cb7: mov    QWORD PTR [rbx+0x8],rax
    0x2458cbb: xorps  xmm0,xmm0
    0x2458cbe: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2458cc3: jmp    2458da3
    0x2458cc8: xorps  xmm0,xmm0
    0x2458ccb: movups XMMWORD PTR [rbx],xmm0
    0x2458cce: jmp    2458dad
    0x2458cd3: lea    r12,[rsp+0x8]
    0x2458cd8: mov    rdi,r12
    0x2458cdb: call   1f8c1f0 <GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers>::Allocator()@plt>
    0x2458ce0: lea    rdi,[rsp+0x30]
    0x2458ce5: mov    rsi,r12
    0x2458ce8: call   1f892c0 <std::__1::shared_ptr<GameEffects::Collections::AllPlayers> std::__1::shared_ptr<GameEffects::Collections::AllPlayers>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers>>(GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers> const&)@plt>
    0x2458ced: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2458cf2: xorps  xmm1,xmm1
    0x2458cf5: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x2458cfa: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x2458cff: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2458d04: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2458d09: lea    rdi,[rsp+0x48]
    0x2458d0e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2458d13: lea    rdi,[rsp+0x30]
    0x2458d18: call   1f60740 <std::__1::shared_ptr<GameEffects::Collections::AllPlayers>::~shared_ptr()@plt>
    0x2458d1d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2458d22: test   rdi,rdi
    0x2458d25: je     2458d93
    0x2458d27: mov    rax,QWORD PTR [rdi]
    0x2458d2a: mov    rsi,r15
    0x2458d2d: call   QWORD PTR [rax]
    0x2458d2f: test   al,al
    0x2458d31: je     2458d93
    0x2458d33: mov    rax,QWORD PTR [rsp+0x10]
    0x2458d38: mov    QWORD PTR [rsp+0x20],rax
    0x2458d3d: mov    rax,QWORD PTR [rsp+0x18]
    0x2458d42: mov    QWORD PTR [rsp+0x28],rax
    0x2458d47: test   rax,rax
    0x2458d4a: je     2458d55
    0x2458d4c: lock add QWORD PTR [rax+0x8],0x1
    0x2458d55: mov    rdi,QWORD PTR [r15+0x8]
    0x2458d59: mov    rax,QWORD PTR [rdi]
    0x2458d5c: call   QWORD PTR [rax+0x28]
    0x2458d5f: lea    rsi,[rsp+0x20]
    0x2458d64: mov    rdi,r14
    0x2458d67: mov    edx,eax
    0x2458d69: call   1e95260 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x2458d6e: lea    rdi,[rsp+0x20]
    0x2458d73: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2458d78: mov    rax,QWORD PTR [rsp+0x10]
    0x2458d7d: mov    QWORD PTR [rbx],rax
    0x2458d80: mov    rax,QWORD PTR [rsp+0x18]
    0x2458d85: mov    QWORD PTR [rbx+0x8],rax
    0x2458d89: xorps  xmm0,xmm0
    0x2458d8c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2458d91: jmp    2458d99
    0x2458d93: xorps  xmm0,xmm0
    0x2458d96: movups XMMWORD PTR [rbx],xmm0
    0x2458d99: lea    rdi,[rsp+0x8]
    0x2458d9e: call   1f2b9f0 <GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers>::~Allocator()@plt>
    0x2458da3: lea    rdi,[rsp+0x10]
    0x2458da8: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2458dad: mov    rax,rbx
    0x2458db0: add    rsp,0x58
    0x2458db4: pop    rbx
    0x2458db5: pop    r12
    0x2458db7: pop    r14
    0x2458db9: pop    r15
    0x2458dbb: ret
    0x2458dbc: mov    rbx,rax
    0x2458dbf: lea    rdi,[rsp+0x20]
    0x2458dc4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2458dc9: jmp    2458dd0
    0x2458dcb: jmp    2458dcd
    0x2458dcd: mov    rbx,rax
    0x2458dd0: lea    rdi,[rsp+0x8]
    0x2458dd5: call   1f2b9f0 <GameEffects::Memory::Allocator<GameEffects::Collections::AllPlayers>::~Allocator()@plt>
    0x2458dda: lea    rdi,[rsp+0x10]
    0x2458ddf: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2458de4: mov    rdi,rbx
    0x2458de7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2458c70";
}
// XP2 pending 0x2458df0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2458df0: push   rbp
    0x2458df1: push   r15
    0x2458df3: push   r14
    0x2458df5: push   r12
    0x2458df7: push   rbx
    0x2458df8: sub    rsp,0x10
    0x2458dfc: mov    r12d,edx
    0x2458dff: mov    r14,rdi
    0x2458e02: mov    rbx,QWORD PTR [rsi+0x10]
    0x2458e06: mov    rbp,QWORD PTR [rsi+0x18]
    0x2458e0a: cmp    rbx,rbp
    0x2458e0d: je     2458e4a
    0x2458e0f: sub    rbp,rbx
    0x2458e12: add    rbx,0x8
    0x2458e16: mov    r15,rsp
    0x2458e19: nop    DWORD PTR [rax+0x0]
    0x2458e20: cmp    DWORD PTR [rbx-0x8],r12d
    0x2458e24: jne    2458e40
    0x2458e26: mov    rdi,r15
    0x2458e29: mov    rsi,rbx
    0x2458e2c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2458e31: cmp    QWORD PTR [rsp],0x0
    0x2458e36: jne    2458e53
    0x2458e38: mov    rdi,r15
    0x2458e3b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2458e40: add    rbx,0x18
    0x2458e44: add    rbp,0xffffffffffffffe8
    0x2458e48: jne    2458e20
    0x2458e4a: xorps  xmm0,xmm0
    0x2458e4d: movups XMMWORD PTR [r14],xmm0
    0x2458e51: jmp    2458e72
    0x2458e53: mov    rax,QWORD PTR [rsp]
    0x2458e57: mov    QWORD PTR [r14],rax
    0x2458e5a: mov    rax,QWORD PTR [rsp+0x8]
    0x2458e5f: mov    QWORD PTR [r14+0x8],rax
    0x2458e63: xorps  xmm0,xmm0
    0x2458e66: movaps XMMWORD PTR [rsp],xmm0
    0x2458e6a: mov    rdi,rsp
    0x2458e6d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2458e72: mov    rax,r14
    0x2458e75: add    rsp,0x10
    0x2458e79: pop    rbx
    0x2458e7a: pop    r12
    0x2458e7c: pop    r14
    0x2458e7e: pop    r15
    0x2458e80: pop    rbp
    0x2458e81: ret
    */
    throw "TODO: reconstruct 0x2458df0";
}
// XP2 pending 0x2458ed0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlayers>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2458ed0: sub    rsp,0x18
    0x2458ed4: mov    DWORD PTR [rsp+0x4],edx
    0x2458ed8: mov    rax,rsi
    0x2458edb: mov    rcx,QWORD PTR [rdi+0x10]
    0x2458edf: mov    rdx,QWORD PTR [rdi+0x18]
    0x2458ee3: cmp    rcx,rdx
    0x2458ee6: je     2458f0c
    0x2458ee8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2458ef0: mov    rsi,QWORD PTR [rcx+0x10]
    0x2458ef4: test   rsi,rsi
    0x2458ef7: je     2458f47
    0x2458ef9: mov    rsi,QWORD PTR [rsi+0x8]
    0x2458efd: cmp    rsi,0xffffffffffffffff
    0x2458f01: je     2458f47
    0x2458f03: add    rcx,0x18
    0x2458f07: cmp    rdx,rcx
    0x2458f0a: jne    2458ef0
    0x2458f0c: mov    rcx,QWORD PTR [rdi+0x18]
    0x2458f10: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2458f14: jae    2458f9a
    0x2458f1a: mov    edx,DWORD PTR [rsp+0x4]
    0x2458f1e: mov    DWORD PTR [rcx],edx
    0x2458f20: mov    rdx,QWORD PTR [rax]
    0x2458f23: mov    QWORD PTR [rcx+0x8],rdx
    0x2458f27: mov    rax,QWORD PTR [rax+0x8]
    0x2458f2b: mov    QWORD PTR [rcx+0x10],rax
    0x2458f2f: test   rax,rax
    0x2458f32: je     2458f3d
    0x2458f34: lock add QWORD PTR [rax+0x10],0x1
    0x2458f3d: add    QWORD PTR [rdi+0x18],0x18
    0x2458f42: add    rsp,0x18
    0x2458f46: ret
    0x2458f47: mov    edx,DWORD PTR [rsp+0x4]
    0x2458f4b: mov    DWORD PTR [rcx],edx
    0x2458f4d: mov    rdx,QWORD PTR [rax]
    0x2458f50: mov    QWORD PTR [rsp+0x8],rdx
    0x2458f55: mov    rax,QWORD PTR [rax+0x8]
    0x2458f59: mov    QWORD PTR [rsp+0x10],rax
    0x2458f5e: test   rax,rax
    0x2458f61: je     2458f6c
    0x2458f63: lock add QWORD PTR [rax+0x10],0x1
    0x2458f6c: mov    rax,QWORD PTR [rcx+0x8]
    0x2458f70: mov    QWORD PTR [rsp+0x8],rax
    0x2458f75: mov    QWORD PTR [rcx+0x8],rdx
    0x2458f79: mov    rax,QWORD PTR [rsp+0x10]
    0x2458f7e: mov    rdx,QWORD PTR [rcx+0x10]
    0x2458f82: mov    QWORD PTR [rsp+0x10],rdx
    0x2458f87: mov    QWORD PTR [rcx+0x10],rax
    0x2458f8b: lea    rdi,[rsp+0x8]
    0x2458f90: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2458f95: add    rsp,0x18
    0x2458f99: ret
    0x2458f9a: add    rdi,0x10
    0x2458f9e: lea    rsi,[rsp+0x4]
    0x2458fa3: mov    rdx,rax
    0x2458fa6: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x2458fab: add    rsp,0x18
    0x2458faf: ret
    */
    throw "TODO: reconstruct 0x2458ed0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields>
// XP2 pending 0x24593c0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields>::CollectionFactory() {
    /* XP2 assembly
    0x24593c0: push   r14
    0x24593c2: push   rbx
    0x24593c3: push   rax
    0x24593c4: mov    rbx,rdi
    0x24593c7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x24593cc: mov    rax,QWORD PTR [rip+0x16c3a85]        # 3b1ce58 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields>+0xaaaa0>
    0x24593d3: add    rax,0x10
    0x24593d7: mov    QWORD PTR [rbx],rax
    0x24593da: lea    rdi,[rip+0xa3d810]        # 2e96bf1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x14c1>
    0x24593e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24593e6: mov    DWORD PTR [rbx+0x8],eax
    0x24593e9: xorps  xmm0,xmm0
    0x24593ec: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24593f0: mov    QWORD PTR [rbx+0x20],0x0
    0x24593f8: add    rsp,0x8
    0x24593fc: pop    rbx
    0x24593fd: pop    r14
    0x24593ff: ret
    0x2459400: mov    r14,rax
    0x2459403: mov    rdi,rbx
    0x2459406: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x245940b: mov    rdi,r14
    0x245940e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24593c0";
}
// XP2 pending 0x24594f0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields>::~CollectionFactory() {
    /* XP2 assembly
    0x24594f0: push   rbx
    0x24594f1: mov    rbx,rdi
    0x24594f4: mov    rax,QWORD PTR [rip+0x16c395d]        # 3b1ce58 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields>+0xaaaa0>
    0x24594fb: add    rax,0x10
    0x24594ff: mov    QWORD PTR [rbx],rax
    0x2459502: lea    rdi,[rbx+0x10]
    0x2459506: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x245950b: mov    rdi,rbx
    0x245950e: pop    rbx
    0x245950f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x24594f0";
}
// XP2 pending 0x2459520
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields>::~CollectionFactory() {
    /* XP2 assembly
    0x2459520: push   rbx
    0x2459521: mov    rbx,rdi
    0x2459524: call   1f9fef0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields>::~CollectionFactory()@plt>
    0x2459529: mov    rdi,rbx
    0x245952c: pop    rbx
    0x245952d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2459520";
}
// XP2 pending 0x2459540
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields>::GetTypeId() const {
    /* XP2 assembly
    0x2459540: mov    eax,DWORD PTR [rdi+0x8]
    0x2459543: ret
    */
    throw "TODO: reconstruct 0x2459540";
}
// XP2 pending 0x2459550
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields>::GetTypeName() const {
    /* XP2 assembly
    0x2459550: lea    rax,[rip+0xa3d69a]        # 2e96bf1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x14c1>
    0x2459557: ret
    */
    throw "TODO: reconstruct 0x2459550";
}
// XP2 pending 0x2459560
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2459560: mov    rdi,rsi
    0x2459563: jmp    1f9d550 <GameEffects::Collections::AllPlotYields::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x2459560";
}
// XP2 pending 0x2459570
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2459570: push   r15
    0x2459572: push   r14
    0x2459574: push   r12
    0x2459576: push   rbx
    0x2459577: sub    rsp,0x58
    0x245957b: mov    r15,rdx
    0x245957e: mov    r14,rsi
    0x2459581: mov    rbx,rdi
    0x2459584: mov    rdi,QWORD PTR [r15+0x8]
    0x2459588: test   rdi,rdi
    0x245958b: je     24595c8
    0x245958d: mov    rax,QWORD PTR [rdi]
    0x2459590: call   QWORD PTR [rax+0x28]
    0x2459593: lea    rdi,[rsp+0x10]
    0x2459598: mov    rsi,r14
    0x245959b: mov    edx,eax
    0x245959d: call   1ef77a0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields>::GetExistingCollection(int) const@plt>
    0x24595a2: cmp    QWORD PTR [rsp+0x10],0x0
    0x24595a8: je     24595d3
    0x24595aa: mov    rax,QWORD PTR [rsp+0x10]
    0x24595af: mov    QWORD PTR [rbx],rax
    0x24595b2: mov    rax,QWORD PTR [rsp+0x18]
    0x24595b7: mov    QWORD PTR [rbx+0x8],rax
    0x24595bb: xorps  xmm0,xmm0
    0x24595be: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24595c3: jmp    24596a3
    0x24595c8: xorps  xmm0,xmm0
    0x24595cb: movups XMMWORD PTR [rbx],xmm0
    0x24595ce: jmp    24596ad
    0x24595d3: lea    r12,[rsp+0x8]
    0x24595d8: mov    rdi,r12
    0x24595db: call   1f8c890 <GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields>::Allocator()@plt>
    0x24595e0: lea    rdi,[rsp+0x30]
    0x24595e5: mov    rsi,r12
    0x24595e8: call   1f51960 <std::__1::shared_ptr<GameEffects::Collections::AllPlotYields> std::__1::shared_ptr<GameEffects::Collections::AllPlotYields>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields>>(GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields> const&)@plt>
    0x24595ed: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x24595f2: xorps  xmm1,xmm1
    0x24595f5: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x24595fa: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x24595ff: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2459604: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2459609: lea    rdi,[rsp+0x48]
    0x245960e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2459613: lea    rdi,[rsp+0x30]
    0x2459618: call   1f612a0 <std::__1::shared_ptr<GameEffects::Collections::AllPlotYields>::~shared_ptr()@plt>
    0x245961d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2459622: test   rdi,rdi
    0x2459625: je     2459693
    0x2459627: mov    rax,QWORD PTR [rdi]
    0x245962a: mov    rsi,r15
    0x245962d: call   QWORD PTR [rax]
    0x245962f: test   al,al
    0x2459631: je     2459693
    0x2459633: mov    rax,QWORD PTR [rsp+0x10]
    0x2459638: mov    QWORD PTR [rsp+0x20],rax
    0x245963d: mov    rax,QWORD PTR [rsp+0x18]
    0x2459642: mov    QWORD PTR [rsp+0x28],rax
    0x2459647: test   rax,rax
    0x245964a: je     2459655
    0x245964c: lock add QWORD PTR [rax+0x8],0x1
    0x2459655: mov    rdi,QWORD PTR [r15+0x8]
    0x2459659: mov    rax,QWORD PTR [rdi]
    0x245965c: call   QWORD PTR [rax+0x28]
    0x245965f: lea    rsi,[rsp+0x20]
    0x2459664: mov    rdi,r14
    0x2459667: mov    edx,eax
    0x2459669: call   1e6cb80 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x245966e: lea    rdi,[rsp+0x20]
    0x2459673: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2459678: mov    rax,QWORD PTR [rsp+0x10]
    0x245967d: mov    QWORD PTR [rbx],rax
    0x2459680: mov    rax,QWORD PTR [rsp+0x18]
    0x2459685: mov    QWORD PTR [rbx+0x8],rax
    0x2459689: xorps  xmm0,xmm0
    0x245968c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2459691: jmp    2459699
    0x2459693: xorps  xmm0,xmm0
    0x2459696: movups XMMWORD PTR [rbx],xmm0
    0x2459699: lea    rdi,[rsp+0x8]
    0x245969e: call   1e5f910 <GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields>::~Allocator()@plt>
    0x24596a3: lea    rdi,[rsp+0x10]
    0x24596a8: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24596ad: mov    rax,rbx
    0x24596b0: add    rsp,0x58
    0x24596b4: pop    rbx
    0x24596b5: pop    r12
    0x24596b7: pop    r14
    0x24596b9: pop    r15
    0x24596bb: ret
    0x24596bc: mov    rbx,rax
    0x24596bf: lea    rdi,[rsp+0x20]
    0x24596c4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24596c9: jmp    24596d0
    0x24596cb: jmp    24596cd
    0x24596cd: mov    rbx,rax
    0x24596d0: lea    rdi,[rsp+0x8]
    0x24596d5: call   1e5f910 <GameEffects::Memory::Allocator<GameEffects::Collections::AllPlotYields>::~Allocator()@plt>
    0x24596da: lea    rdi,[rsp+0x10]
    0x24596df: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24596e4: mov    rdi,rbx
    0x24596e7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2459570";
}
// XP2 pending 0x24596f0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x24596f0: push   rbp
    0x24596f1: push   r15
    0x24596f3: push   r14
    0x24596f5: push   r12
    0x24596f7: push   rbx
    0x24596f8: sub    rsp,0x10
    0x24596fc: mov    r12d,edx
    0x24596ff: mov    r14,rdi
    0x2459702: mov    rbx,QWORD PTR [rsi+0x10]
    0x2459706: mov    rbp,QWORD PTR [rsi+0x18]
    0x245970a: cmp    rbx,rbp
    0x245970d: je     245974a
    0x245970f: sub    rbp,rbx
    0x2459712: add    rbx,0x8
    0x2459716: mov    r15,rsp
    0x2459719: nop    DWORD PTR [rax+0x0]
    0x2459720: cmp    DWORD PTR [rbx-0x8],r12d
    0x2459724: jne    2459740
    0x2459726: mov    rdi,r15
    0x2459729: mov    rsi,rbx
    0x245972c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2459731: cmp    QWORD PTR [rsp],0x0
    0x2459736: jne    2459753
    0x2459738: mov    rdi,r15
    0x245973b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2459740: add    rbx,0x18
    0x2459744: add    rbp,0xffffffffffffffe8
    0x2459748: jne    2459720
    0x245974a: xorps  xmm0,xmm0
    0x245974d: movups XMMWORD PTR [r14],xmm0
    0x2459751: jmp    2459772
    0x2459753: mov    rax,QWORD PTR [rsp]
    0x2459757: mov    QWORD PTR [r14],rax
    0x245975a: mov    rax,QWORD PTR [rsp+0x8]
    0x245975f: mov    QWORD PTR [r14+0x8],rax
    0x2459763: xorps  xmm0,xmm0
    0x2459766: movaps XMMWORD PTR [rsp],xmm0
    0x245976a: mov    rdi,rsp
    0x245976d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2459772: mov    rax,r14
    0x2459775: add    rsp,0x10
    0x2459779: pop    rbx
    0x245977a: pop    r12
    0x245977c: pop    r14
    0x245977e: pop    r15
    0x2459780: pop    rbp
    0x2459781: ret
    */
    throw "TODO: reconstruct 0x24596f0";
}
// XP2 pending 0x24597d0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x24597d0: sub    rsp,0x18
    0x24597d4: mov    DWORD PTR [rsp+0x4],edx
    0x24597d8: mov    rax,rsi
    0x24597db: mov    rcx,QWORD PTR [rdi+0x10]
    0x24597df: mov    rdx,QWORD PTR [rdi+0x18]
    0x24597e3: cmp    rcx,rdx
    0x24597e6: je     245980c
    0x24597e8: nop    DWORD PTR [rax+rax*1+0x0]
    0x24597f0: mov    rsi,QWORD PTR [rcx+0x10]
    0x24597f4: test   rsi,rsi
    0x24597f7: je     2459847
    0x24597f9: mov    rsi,QWORD PTR [rsi+0x8]
    0x24597fd: cmp    rsi,0xffffffffffffffff
    0x2459801: je     2459847
    0x2459803: add    rcx,0x18
    0x2459807: cmp    rdx,rcx
    0x245980a: jne    24597f0
    0x245980c: mov    rcx,QWORD PTR [rdi+0x18]
    0x2459810: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2459814: jae    245989a
    0x245981a: mov    edx,DWORD PTR [rsp+0x4]
    0x245981e: mov    DWORD PTR [rcx],edx
    0x2459820: mov    rdx,QWORD PTR [rax]
    0x2459823: mov    QWORD PTR [rcx+0x8],rdx
    0x2459827: mov    rax,QWORD PTR [rax+0x8]
    0x245982b: mov    QWORD PTR [rcx+0x10],rax
    0x245982f: test   rax,rax
    0x2459832: je     245983d
    0x2459834: lock add QWORD PTR [rax+0x10],0x1
    0x245983d: add    QWORD PTR [rdi+0x18],0x18
    0x2459842: add    rsp,0x18
    0x2459846: ret
    0x2459847: mov    edx,DWORD PTR [rsp+0x4]
    0x245984b: mov    DWORD PTR [rcx],edx
    0x245984d: mov    rdx,QWORD PTR [rax]
    0x2459850: mov    QWORD PTR [rsp+0x8],rdx
    0x2459855: mov    rax,QWORD PTR [rax+0x8]
    0x2459859: mov    QWORD PTR [rsp+0x10],rax
    0x245985e: test   rax,rax
    0x2459861: je     245986c
    0x2459863: lock add QWORD PTR [rax+0x10],0x1
    0x245986c: mov    rax,QWORD PTR [rcx+0x8]
    0x2459870: mov    QWORD PTR [rsp+0x8],rax
    0x2459875: mov    QWORD PTR [rcx+0x8],rdx
    0x2459879: mov    rax,QWORD PTR [rsp+0x10]
    0x245987e: mov    rdx,QWORD PTR [rcx+0x10]
    0x2459882: mov    QWORD PTR [rsp+0x10],rdx
    0x2459887: mov    QWORD PTR [rcx+0x10],rax
    0x245988b: lea    rdi,[rsp+0x8]
    0x2459890: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2459895: add    rsp,0x18
    0x2459899: ret
    0x245989a: add    rdi,0x10
    0x245989e: lea    rsi,[rsp+0x4]
    0x24598a3: mov    rdx,rax
    0x24598a6: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x24598ab: add    rsp,0x18
    0x24598af: ret
    */
    throw "TODO: reconstruct 0x24597d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams>
// XP2 pending 0x2459e60
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams>::CollectionFactory() {
    /* XP2 assembly
    0x2459e60: push   r14
    0x2459e62: push   rbx
    0x2459e63: push   rax
    0x2459e64: mov    rbx,rdi
    0x2459e67: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x2459e6c: mov    rax,QWORD PTR [rip+0x16ac58d]        # 3b06400 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams>+0x93f98>
    0x2459e73: add    rax,0x10
    0x2459e77: mov    QWORD PTR [rbx],rax
    0x2459e7a: lea    rdi,[rip+0xa3cdc1]        # 2e96c42 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1512>
    0x2459e81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2459e86: mov    DWORD PTR [rbx+0x8],eax
    0x2459e89: xorps  xmm0,xmm0
    0x2459e8c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2459e90: mov    QWORD PTR [rbx+0x20],0x0
    0x2459e98: add    rsp,0x8
    0x2459e9c: pop    rbx
    0x2459e9d: pop    r14
    0x2459e9f: ret
    0x2459ea0: mov    r14,rax
    0x2459ea3: mov    rdi,rbx
    0x2459ea6: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x2459eab: mov    rdi,r14
    0x2459eae: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2459e60";
}
// XP2 pending 0x2459f90
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams>::~CollectionFactory() {
    /* XP2 assembly
    0x2459f90: push   rbx
    0x2459f91: mov    rbx,rdi
    0x2459f94: mov    rax,QWORD PTR [rip+0x16ac465]        # 3b06400 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams>+0x93f98>
    0x2459f9b: add    rax,0x10
    0x2459f9f: mov    QWORD PTR [rbx],rax
    0x2459fa2: lea    rdi,[rbx+0x10]
    0x2459fa6: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x2459fab: mov    rdi,rbx
    0x2459fae: pop    rbx
    0x2459faf: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2459f90";
}
// XP2 pending 0x2459fc0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams>::~CollectionFactory() {
    /* XP2 assembly
    0x2459fc0: push   rbx
    0x2459fc1: mov    rbx,rdi
    0x2459fc4: call   1f27a50 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams>::~CollectionFactory()@plt>
    0x2459fc9: mov    rdi,rbx
    0x2459fcc: pop    rbx
    0x2459fcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2459fc0";
}
// XP2 pending 0x2459fe0
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams>::GetTypeId() const {
    /* XP2 assembly
    0x2459fe0: mov    eax,DWORD PTR [rdi+0x8]
    0x2459fe3: ret
    */
    throw "TODO: reconstruct 0x2459fe0";
}
// XP2 pending 0x2459ff0
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams>::GetTypeName() const {
    /* XP2 assembly
    0x2459ff0: lea    rax,[rip+0xa3cc4b]        # 2e96c42 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1512>
    0x2459ff7: ret
    */
    throw "TODO: reconstruct 0x2459ff0";
}
// XP2 pending 0x245a000
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x245a000: ret
    */
    throw "TODO: reconstruct 0x245a000";
}
// XP2 pending 0x245a010
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x245a010: push   r15
    0x245a012: push   r14
    0x245a014: push   r12
    0x245a016: push   rbx
    0x245a017: sub    rsp,0x58
    0x245a01b: mov    r15,rdx
    0x245a01e: mov    r14,rsi
    0x245a021: mov    rbx,rdi
    0x245a024: mov    rdi,QWORD PTR [r15+0x8]
    0x245a028: test   rdi,rdi
    0x245a02b: je     245a068
    0x245a02d: mov    rax,QWORD PTR [rdi]
    0x245a030: call   QWORD PTR [rax+0x28]
    0x245a033: lea    rdi,[rsp+0x10]
    0x245a038: mov    rsi,r14
    0x245a03b: mov    edx,eax
    0x245a03d: call   1f4ee00 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams>::GetExistingCollection(int) const@plt>
    0x245a042: cmp    QWORD PTR [rsp+0x10],0x0
    0x245a048: je     245a073
    0x245a04a: mov    rax,QWORD PTR [rsp+0x10]
    0x245a04f: mov    QWORD PTR [rbx],rax
    0x245a052: mov    rax,QWORD PTR [rsp+0x18]
    0x245a057: mov    QWORD PTR [rbx+0x8],rax
    0x245a05b: xorps  xmm0,xmm0
    0x245a05e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245a063: jmp    245a143
    0x245a068: xorps  xmm0,xmm0
    0x245a06b: movups XMMWORD PTR [rbx],xmm0
    0x245a06e: jmp    245a14d
    0x245a073: lea    r12,[rsp+0x8]
    0x245a078: mov    rdi,r12
    0x245a07b: call   1e78510 <GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams>::Allocator()@plt>
    0x245a080: lea    rdi,[rsp+0x30]
    0x245a085: mov    rsi,r12
    0x245a088: call   1e618b0 <std::__1::shared_ptr<GameEffects::Collections::AllTeams> std::__1::shared_ptr<GameEffects::Collections::AllTeams>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams>>(GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams> const&)@plt>
    0x245a08d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x245a092: xorps  xmm1,xmm1
    0x245a095: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x245a09a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x245a09f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x245a0a4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245a0a9: lea    rdi,[rsp+0x48]
    0x245a0ae: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245a0b3: lea    rdi,[rsp+0x30]
    0x245a0b8: call   1f2ee30 <std::__1::shared_ptr<GameEffects::Collections::AllTeams>::~shared_ptr()@plt>
    0x245a0bd: mov    rdi,QWORD PTR [rsp+0x10]
    0x245a0c2: test   rdi,rdi
    0x245a0c5: je     245a133
    0x245a0c7: mov    rax,QWORD PTR [rdi]
    0x245a0ca: mov    rsi,r15
    0x245a0cd: call   QWORD PTR [rax]
    0x245a0cf: test   al,al
    0x245a0d1: je     245a133
    0x245a0d3: mov    rax,QWORD PTR [rsp+0x10]
    0x245a0d8: mov    QWORD PTR [rsp+0x20],rax
    0x245a0dd: mov    rax,QWORD PTR [rsp+0x18]
    0x245a0e2: mov    QWORD PTR [rsp+0x28],rax
    0x245a0e7: test   rax,rax
    0x245a0ea: je     245a0f5
    0x245a0ec: lock add QWORD PTR [rax+0x8],0x1
    0x245a0f5: mov    rdi,QWORD PTR [r15+0x8]
    0x245a0f9: mov    rax,QWORD PTR [rdi]
    0x245a0fc: call   QWORD PTR [rax+0x28]
    0x245a0ff: lea    rsi,[rsp+0x20]
    0x245a104: mov    rdi,r14
    0x245a107: mov    edx,eax
    0x245a109: call   1fa2140 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x245a10e: lea    rdi,[rsp+0x20]
    0x245a113: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245a118: mov    rax,QWORD PTR [rsp+0x10]
    0x245a11d: mov    QWORD PTR [rbx],rax
    0x245a120: mov    rax,QWORD PTR [rsp+0x18]
    0x245a125: mov    QWORD PTR [rbx+0x8],rax
    0x245a129: xorps  xmm0,xmm0
    0x245a12c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245a131: jmp    245a139
    0x245a133: xorps  xmm0,xmm0
    0x245a136: movups XMMWORD PTR [rbx],xmm0
    0x245a139: lea    rdi,[rsp+0x8]
    0x245a13e: call   1f16050 <GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams>::~Allocator()@plt>
    0x245a143: lea    rdi,[rsp+0x10]
    0x245a148: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245a14d: mov    rax,rbx
    0x245a150: add    rsp,0x58
    0x245a154: pop    rbx
    0x245a155: pop    r12
    0x245a157: pop    r14
    0x245a159: pop    r15
    0x245a15b: ret
    0x245a15c: mov    rbx,rax
    0x245a15f: lea    rdi,[rsp+0x20]
    0x245a164: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245a169: jmp    245a170
    0x245a16b: jmp    245a16d
    0x245a16d: mov    rbx,rax
    0x245a170: lea    rdi,[rsp+0x8]
    0x245a175: call   1f16050 <GameEffects::Memory::Allocator<GameEffects::Collections::AllTeams>::~Allocator()@plt>
    0x245a17a: lea    rdi,[rsp+0x10]
    0x245a17f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245a184: mov    rdi,rbx
    0x245a187: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x245a010";
}
// XP2 pending 0x245a190
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x245a190: push   rbp
    0x245a191: push   r15
    0x245a193: push   r14
    0x245a195: push   r12
    0x245a197: push   rbx
    0x245a198: sub    rsp,0x10
    0x245a19c: mov    r12d,edx
    0x245a19f: mov    r14,rdi
    0x245a1a2: mov    rbx,QWORD PTR [rsi+0x10]
    0x245a1a6: mov    rbp,QWORD PTR [rsi+0x18]
    0x245a1aa: cmp    rbx,rbp
    0x245a1ad: je     245a1ea
    0x245a1af: sub    rbp,rbx
    0x245a1b2: add    rbx,0x8
    0x245a1b6: mov    r15,rsp
    0x245a1b9: nop    DWORD PTR [rax+0x0]
    0x245a1c0: cmp    DWORD PTR [rbx-0x8],r12d
    0x245a1c4: jne    245a1e0
    0x245a1c6: mov    rdi,r15
    0x245a1c9: mov    rsi,rbx
    0x245a1cc: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x245a1d1: cmp    QWORD PTR [rsp],0x0
    0x245a1d6: jne    245a1f3
    0x245a1d8: mov    rdi,r15
    0x245a1db: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245a1e0: add    rbx,0x18
    0x245a1e4: add    rbp,0xffffffffffffffe8
    0x245a1e8: jne    245a1c0
    0x245a1ea: xorps  xmm0,xmm0
    0x245a1ed: movups XMMWORD PTR [r14],xmm0
    0x245a1f1: jmp    245a212
    0x245a1f3: mov    rax,QWORD PTR [rsp]
    0x245a1f7: mov    QWORD PTR [r14],rax
    0x245a1fa: mov    rax,QWORD PTR [rsp+0x8]
    0x245a1ff: mov    QWORD PTR [r14+0x8],rax
    0x245a203: xorps  xmm0,xmm0
    0x245a206: movaps XMMWORD PTR [rsp],xmm0
    0x245a20a: mov    rdi,rsp
    0x245a20d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245a212: mov    rax,r14
    0x245a215: add    rsp,0x10
    0x245a219: pop    rbx
    0x245a21a: pop    r12
    0x245a21c: pop    r14
    0x245a21e: pop    r15
    0x245a220: pop    rbp
    0x245a221: ret
    */
    throw "TODO: reconstruct 0x245a190";
}
// XP2 pending 0x245a270
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllTeams>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x245a270: sub    rsp,0x18
    0x245a274: mov    DWORD PTR [rsp+0x4],edx
    0x245a278: mov    rax,rsi
    0x245a27b: mov    rcx,QWORD PTR [rdi+0x10]
    0x245a27f: mov    rdx,QWORD PTR [rdi+0x18]
    0x245a283: cmp    rcx,rdx
    0x245a286: je     245a2ac
    0x245a288: nop    DWORD PTR [rax+rax*1+0x0]
    0x245a290: mov    rsi,QWORD PTR [rcx+0x10]
    0x245a294: test   rsi,rsi
    0x245a297: je     245a2e7
    0x245a299: mov    rsi,QWORD PTR [rsi+0x8]
    0x245a29d: cmp    rsi,0xffffffffffffffff
    0x245a2a1: je     245a2e7
    0x245a2a3: add    rcx,0x18
    0x245a2a7: cmp    rdx,rcx
    0x245a2aa: jne    245a290
    0x245a2ac: mov    rcx,QWORD PTR [rdi+0x18]
    0x245a2b0: cmp    rcx,QWORD PTR [rdi+0x20]
    0x245a2b4: jae    245a33a
    0x245a2ba: mov    edx,DWORD PTR [rsp+0x4]
    0x245a2be: mov    DWORD PTR [rcx],edx
    0x245a2c0: mov    rdx,QWORD PTR [rax]
    0x245a2c3: mov    QWORD PTR [rcx+0x8],rdx
    0x245a2c7: mov    rax,QWORD PTR [rax+0x8]
    0x245a2cb: mov    QWORD PTR [rcx+0x10],rax
    0x245a2cf: test   rax,rax
    0x245a2d2: je     245a2dd
    0x245a2d4: lock add QWORD PTR [rax+0x10],0x1
    0x245a2dd: add    QWORD PTR [rdi+0x18],0x18
    0x245a2e2: add    rsp,0x18
    0x245a2e6: ret
    0x245a2e7: mov    edx,DWORD PTR [rsp+0x4]
    0x245a2eb: mov    DWORD PTR [rcx],edx
    0x245a2ed: mov    rdx,QWORD PTR [rax]
    0x245a2f0: mov    QWORD PTR [rsp+0x8],rdx
    0x245a2f5: mov    rax,QWORD PTR [rax+0x8]
    0x245a2f9: mov    QWORD PTR [rsp+0x10],rax
    0x245a2fe: test   rax,rax
    0x245a301: je     245a30c
    0x245a303: lock add QWORD PTR [rax+0x10],0x1
    0x245a30c: mov    rax,QWORD PTR [rcx+0x8]
    0x245a310: mov    QWORD PTR [rsp+0x8],rax
    0x245a315: mov    QWORD PTR [rcx+0x8],rdx
    0x245a319: mov    rax,QWORD PTR [rsp+0x10]
    0x245a31e: mov    rdx,QWORD PTR [rcx+0x10]
    0x245a322: mov    QWORD PTR [rsp+0x10],rdx
    0x245a327: mov    QWORD PTR [rcx+0x10],rax
    0x245a32b: lea    rdi,[rsp+0x8]
    0x245a330: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x245a335: add    rsp,0x18
    0x245a339: ret
    0x245a33a: add    rdi,0x10
    0x245a33e: lea    rsi,[rsp+0x4]
    0x245a343: mov    rdx,rax
    0x245a346: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x245a34b: add    rsp,0x18
    0x245a34f: ret
    */
    throw "TODO: reconstruct 0x245a270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths>
// XP2 pending 0x245a820
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths>::CollectionFactory() {
    /* XP2 assembly
    0x245a820: push   r14
    0x245a822: push   rbx
    0x245a823: push   rax
    0x245a824: mov    rbx,rdi
    0x245a827: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x245a82c: mov    rax,QWORD PTR [rip+0x16b0d9d]        # 3b0b5d0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths>+0x990b8>
    0x245a833: add    rax,0x10
    0x245a837: mov    QWORD PTR [rbx],rax
    0x245a83a: lea    rdi,[rip+0xa3c416]        # 2e96c57 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1527>
    0x245a841: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x245a846: mov    DWORD PTR [rbx+0x8],eax
    0x245a849: xorps  xmm0,xmm0
    0x245a84c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x245a850: mov    QWORD PTR [rbx+0x20],0x0
    0x245a858: add    rsp,0x8
    0x245a85c: pop    rbx
    0x245a85d: pop    r14
    0x245a85f: ret
    0x245a860: mov    r14,rax
    0x245a863: mov    rdi,rbx
    0x245a866: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x245a86b: mov    rdi,r14
    0x245a86e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x245a820";
}
// XP2 pending 0x245a950
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths>::~CollectionFactory() {
    /* XP2 assembly
    0x245a950: push   rbx
    0x245a951: mov    rbx,rdi
    0x245a954: mov    rax,QWORD PTR [rip+0x16b0c75]        # 3b0b5d0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths>+0x990b8>
    0x245a95b: add    rax,0x10
    0x245a95f: mov    QWORD PTR [rbx],rax
    0x245a962: lea    rdi,[rbx+0x10]
    0x245a966: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x245a96b: mov    rdi,rbx
    0x245a96e: pop    rbx
    0x245a96f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x245a950";
}
// XP2 pending 0x245a980
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths>::~CollectionFactory() {
    /* XP2 assembly
    0x245a980: push   rbx
    0x245a981: mov    rbx,rdi
    0x245a984: call   1eb10b0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths>::~CollectionFactory()@plt>
    0x245a989: mov    rdi,rbx
    0x245a98c: pop    rbx
    0x245a98d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x245a980";
}
// XP2 pending 0x245a9a0
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths>::GetTypeId() const {
    /* XP2 assembly
    0x245a9a0: mov    eax,DWORD PTR [rdi+0x8]
    0x245a9a3: ret
    */
    throw "TODO: reconstruct 0x245a9a0";
}
// XP2 pending 0x245a9b0
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths>::GetTypeName() const {
    /* XP2 assembly
    0x245a9b0: lea    rax,[rip+0xa3c2a0]        # 2e96c57 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1527>
    0x245a9b7: ret
    */
    throw "TODO: reconstruct 0x245a9b0";
}
// XP2 pending 0x245a9c0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x245a9c0: ret
    */
    throw "TODO: reconstruct 0x245a9c0";
}
// XP2 pending 0x245a9d0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x245a9d0: push   r15
    0x245a9d2: push   r14
    0x245a9d4: push   r12
    0x245a9d6: push   rbx
    0x245a9d7: sub    rsp,0x58
    0x245a9db: mov    r15,rdx
    0x245a9de: mov    r14,rsi
    0x245a9e1: mov    rbx,rdi
    0x245a9e4: mov    rdi,QWORD PTR [r15+0x8]
    0x245a9e8: test   rdi,rdi
    0x245a9eb: je     245aa28
    0x245a9ed: mov    rax,QWORD PTR [rdi]
    0x245a9f0: call   QWORD PTR [rax+0x28]
    0x245a9f3: lea    rdi,[rsp+0x10]
    0x245a9f8: mov    rsi,r14
    0x245a9fb: mov    edx,eax
    0x245a9fd: call   1f28730 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths>::GetExistingCollection(int) const@plt>
    0x245aa02: cmp    QWORD PTR [rsp+0x10],0x0
    0x245aa08: je     245aa33
    0x245aa0a: mov    rax,QWORD PTR [rsp+0x10]
    0x245aa0f: mov    QWORD PTR [rbx],rax
    0x245aa12: mov    rax,QWORD PTR [rsp+0x18]
    0x245aa17: mov    QWORD PTR [rbx+0x8],rax
    0x245aa1b: xorps  xmm0,xmm0
    0x245aa1e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245aa23: jmp    245ab03
    0x245aa28: xorps  xmm0,xmm0
    0x245aa2b: movups XMMWORD PTR [rbx],xmm0
    0x245aa2e: jmp    245ab0d
    0x245aa33: lea    r12,[rsp+0x8]
    0x245aa38: mov    rdi,r12
    0x245aa3b: call   1e54190 <GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths>::Allocator()@plt>
    0x245aa40: lea    rdi,[rsp+0x30]
    0x245aa45: mov    rsi,r12
    0x245aa48: call   1f02a30 <std::__1::shared_ptr<GameEffects::Collections::AllUnitDeaths> std::__1::shared_ptr<GameEffects::Collections::AllUnitDeaths>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths>>(GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths> const&)@plt>
    0x245aa4d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x245aa52: xorps  xmm1,xmm1
    0x245aa55: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x245aa5a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x245aa5f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x245aa64: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245aa69: lea    rdi,[rsp+0x48]
    0x245aa6e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245aa73: lea    rdi,[rsp+0x30]
    0x245aa78: call   1f17bc0 <std::__1::shared_ptr<GameEffects::Collections::AllUnitDeaths>::~shared_ptr()@plt>
    0x245aa7d: mov    rdi,QWORD PTR [rsp+0x10]
    0x245aa82: test   rdi,rdi
    0x245aa85: je     245aaf3
    0x245aa87: mov    rax,QWORD PTR [rdi]
    0x245aa8a: mov    rsi,r15
    0x245aa8d: call   QWORD PTR [rax]
    0x245aa8f: test   al,al
    0x245aa91: je     245aaf3
    0x245aa93: mov    rax,QWORD PTR [rsp+0x10]
    0x245aa98: mov    QWORD PTR [rsp+0x20],rax
    0x245aa9d: mov    rax,QWORD PTR [rsp+0x18]
    0x245aaa2: mov    QWORD PTR [rsp+0x28],rax
    0x245aaa7: test   rax,rax
    0x245aaaa: je     245aab5
    0x245aaac: lock add QWORD PTR [rax+0x8],0x1
    0x245aab5: mov    rdi,QWORD PTR [r15+0x8]
    0x245aab9: mov    rax,QWORD PTR [rdi]
    0x245aabc: call   QWORD PTR [rax+0x28]
    0x245aabf: lea    rsi,[rsp+0x20]
    0x245aac4: mov    rdi,r14
    0x245aac7: mov    edx,eax
    0x245aac9: call   1edb3e0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x245aace: lea    rdi,[rsp+0x20]
    0x245aad3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245aad8: mov    rax,QWORD PTR [rsp+0x10]
    0x245aadd: mov    QWORD PTR [rbx],rax
    0x245aae0: mov    rax,QWORD PTR [rsp+0x18]
    0x245aae5: mov    QWORD PTR [rbx+0x8],rax
    0x245aae9: xorps  xmm0,xmm0
    0x245aaec: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245aaf1: jmp    245aaf9
    0x245aaf3: xorps  xmm0,xmm0
    0x245aaf6: movups XMMWORD PTR [rbx],xmm0
    0x245aaf9: lea    rdi,[rsp+0x8]
    0x245aafe: call   1f8ef80 <GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths>::~Allocator()@plt>
    0x245ab03: lea    rdi,[rsp+0x10]
    0x245ab08: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245ab0d: mov    rax,rbx
    0x245ab10: add    rsp,0x58
    0x245ab14: pop    rbx
    0x245ab15: pop    r12
    0x245ab17: pop    r14
    0x245ab19: pop    r15
    0x245ab1b: ret
    0x245ab1c: mov    rbx,rax
    0x245ab1f: lea    rdi,[rsp+0x20]
    0x245ab24: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245ab29: jmp    245ab30
    0x245ab2b: jmp    245ab2d
    0x245ab2d: mov    rbx,rax
    0x245ab30: lea    rdi,[rsp+0x8]
    0x245ab35: call   1f8ef80 <GameEffects::Memory::Allocator<GameEffects::Collections::AllUnitDeaths>::~Allocator()@plt>
    0x245ab3a: lea    rdi,[rsp+0x10]
    0x245ab3f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245ab44: mov    rdi,rbx
    0x245ab47: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x245a9d0";
}
// XP2 pending 0x245ab50
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x245ab50: push   rbp
    0x245ab51: push   r15
    0x245ab53: push   r14
    0x245ab55: push   r12
    0x245ab57: push   rbx
    0x245ab58: sub    rsp,0x10
    0x245ab5c: mov    r12d,edx
    0x245ab5f: mov    r14,rdi
    0x245ab62: mov    rbx,QWORD PTR [rsi+0x10]
    0x245ab66: mov    rbp,QWORD PTR [rsi+0x18]
    0x245ab6a: cmp    rbx,rbp
    0x245ab6d: je     245abaa
    0x245ab6f: sub    rbp,rbx
    0x245ab72: add    rbx,0x8
    0x245ab76: mov    r15,rsp
    0x245ab79: nop    DWORD PTR [rax+0x0]
    0x245ab80: cmp    DWORD PTR [rbx-0x8],r12d
    0x245ab84: jne    245aba0
    0x245ab86: mov    rdi,r15
    0x245ab89: mov    rsi,rbx
    0x245ab8c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x245ab91: cmp    QWORD PTR [rsp],0x0
    0x245ab96: jne    245abb3
    0x245ab98: mov    rdi,r15
    0x245ab9b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245aba0: add    rbx,0x18
    0x245aba4: add    rbp,0xffffffffffffffe8
    0x245aba8: jne    245ab80
    0x245abaa: xorps  xmm0,xmm0
    0x245abad: movups XMMWORD PTR [r14],xmm0
    0x245abb1: jmp    245abd2
    0x245abb3: mov    rax,QWORD PTR [rsp]
    0x245abb7: mov    QWORD PTR [r14],rax
    0x245abba: mov    rax,QWORD PTR [rsp+0x8]
    0x245abbf: mov    QWORD PTR [r14+0x8],rax
    0x245abc3: xorps  xmm0,xmm0
    0x245abc6: movaps XMMWORD PTR [rsp],xmm0
    0x245abca: mov    rdi,rsp
    0x245abcd: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245abd2: mov    rax,r14
    0x245abd5: add    rsp,0x10
    0x245abd9: pop    rbx
    0x245abda: pop    r12
    0x245abdc: pop    r14
    0x245abde: pop    r15
    0x245abe0: pop    rbp
    0x245abe1: ret
    */
    throw "TODO: reconstruct 0x245ab50";
}
// XP2 pending 0x245ac30
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnitDeaths>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x245ac30: sub    rsp,0x18
    0x245ac34: mov    DWORD PTR [rsp+0x4],edx
    0x245ac38: mov    rax,rsi
    0x245ac3b: mov    rcx,QWORD PTR [rdi+0x10]
    0x245ac3f: mov    rdx,QWORD PTR [rdi+0x18]
    0x245ac43: cmp    rcx,rdx
    0x245ac46: je     245ac6c
    0x245ac48: nop    DWORD PTR [rax+rax*1+0x0]
    0x245ac50: mov    rsi,QWORD PTR [rcx+0x10]
    0x245ac54: test   rsi,rsi
    0x245ac57: je     245aca7
    0x245ac59: mov    rsi,QWORD PTR [rsi+0x8]
    0x245ac5d: cmp    rsi,0xffffffffffffffff
    0x245ac61: je     245aca7
    0x245ac63: add    rcx,0x18
    0x245ac67: cmp    rdx,rcx
    0x245ac6a: jne    245ac50
    0x245ac6c: mov    rcx,QWORD PTR [rdi+0x18]
    0x245ac70: cmp    rcx,QWORD PTR [rdi+0x20]
    0x245ac74: jae    245acfa
    0x245ac7a: mov    edx,DWORD PTR [rsp+0x4]
    0x245ac7e: mov    DWORD PTR [rcx],edx
    0x245ac80: mov    rdx,QWORD PTR [rax]
    0x245ac83: mov    QWORD PTR [rcx+0x8],rdx
    0x245ac87: mov    rax,QWORD PTR [rax+0x8]
    0x245ac8b: mov    QWORD PTR [rcx+0x10],rax
    0x245ac8f: test   rax,rax
    0x245ac92: je     245ac9d
    0x245ac94: lock add QWORD PTR [rax+0x10],0x1
    0x245ac9d: add    QWORD PTR [rdi+0x18],0x18
    0x245aca2: add    rsp,0x18
    0x245aca6: ret
    0x245aca7: mov    edx,DWORD PTR [rsp+0x4]
    0x245acab: mov    DWORD PTR [rcx],edx
    0x245acad: mov    rdx,QWORD PTR [rax]
    0x245acb0: mov    QWORD PTR [rsp+0x8],rdx
    0x245acb5: mov    rax,QWORD PTR [rax+0x8]
    0x245acb9: mov    QWORD PTR [rsp+0x10],rax
    0x245acbe: test   rax,rax
    0x245acc1: je     245accc
    0x245acc3: lock add QWORD PTR [rax+0x10],0x1
    0x245accc: mov    rax,QWORD PTR [rcx+0x8]
    0x245acd0: mov    QWORD PTR [rsp+0x8],rax
    0x245acd5: mov    QWORD PTR [rcx+0x8],rdx
    0x245acd9: mov    rax,QWORD PTR [rsp+0x10]
    0x245acde: mov    rdx,QWORD PTR [rcx+0x10]
    0x245ace2: mov    QWORD PTR [rsp+0x10],rdx
    0x245ace7: mov    QWORD PTR [rcx+0x10],rax
    0x245aceb: lea    rdi,[rsp+0x8]
    0x245acf0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x245acf5: add    rsp,0x18
    0x245acf9: ret
    0x245acfa: add    rdi,0x10
    0x245acfe: lea    rsi,[rsp+0x4]
    0x245ad03: mov    rdx,rax
    0x245ad06: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x245ad0b: add    rsp,0x18
    0x245ad0f: ret
    */
    throw "TODO: reconstruct 0x245ac30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits>
// XP2 pending 0x245b1b0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits>::CollectionFactory() {
    /* XP2 assembly
    0x245b1b0: push   r14
    0x245b1b2: push   rbx
    0x245b1b3: push   rax
    0x245b1b4: mov    rbx,rdi
    0x245b1b7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x245b1bc: mov    rax,QWORD PTR [rip+0x16b29fd]        # 3b0dbc0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits>+0x9b5f8>
    0x245b1c3: add    rax,0x10
    0x245b1c7: mov    QWORD PTR [rbx],rax
    0x245b1ca: lea    rdi,[rip+0x9b8a17]        # 2e13be8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2138>
    0x245b1d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x245b1d6: mov    DWORD PTR [rbx+0x8],eax
    0x245b1d9: xorps  xmm0,xmm0
    0x245b1dc: movups XMMWORD PTR [rbx+0x10],xmm0
    0x245b1e0: mov    QWORD PTR [rbx+0x20],0x0
    0x245b1e8: add    rsp,0x8
    0x245b1ec: pop    rbx
    0x245b1ed: pop    r14
    0x245b1ef: ret
    0x245b1f0: mov    r14,rax
    0x245b1f3: mov    rdi,rbx
    0x245b1f6: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x245b1fb: mov    rdi,r14
    0x245b1fe: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x245b1b0";
}
// XP2 pending 0x245b2e0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits>::~CollectionFactory() {
    /* XP2 assembly
    0x245b2e0: push   rbx
    0x245b2e1: mov    rbx,rdi
    0x245b2e4: mov    rax,QWORD PTR [rip+0x16b28d5]        # 3b0dbc0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits>+0x9b5f8>
    0x245b2eb: add    rax,0x10
    0x245b2ef: mov    QWORD PTR [rbx],rax
    0x245b2f2: lea    rdi,[rbx+0x10]
    0x245b2f6: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x245b2fb: mov    rdi,rbx
    0x245b2fe: pop    rbx
    0x245b2ff: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x245b2e0";
}
// XP2 pending 0x245b310
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits>::~CollectionFactory() {
    /* XP2 assembly
    0x245b310: push   rbx
    0x245b311: mov    rbx,rdi
    0x245b314: call   1e00990 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits>::~CollectionFactory()@plt>
    0x245b319: mov    rdi,rbx
    0x245b31c: pop    rbx
    0x245b31d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x245b310";
}
// XP2 pending 0x245b330
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits>::GetTypeId() const {
    /* XP2 assembly
    0x245b330: mov    eax,DWORD PTR [rdi+0x8]
    0x245b333: ret
    */
    throw "TODO: reconstruct 0x245b330";
}
// XP2 pending 0x245b340
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits>::GetTypeName() const {
    /* XP2 assembly
    0x245b340: lea    rax,[rip+0x9b88a1]        # 2e13be8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2138>
    0x245b347: ret
    */
    throw "TODO: reconstruct 0x245b340";
}
// XP2 pending 0x245b350
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x245b350: ret
    */
    throw "TODO: reconstruct 0x245b350";
}
// XP2 pending 0x245b360
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x245b360: push   r15
    0x245b362: push   r14
    0x245b364: push   r12
    0x245b366: push   rbx
    0x245b367: sub    rsp,0x58
    0x245b36b: mov    r15,rdx
    0x245b36e: mov    r14,rsi
    0x245b371: mov    rbx,rdi
    0x245b374: mov    rdi,QWORD PTR [r15+0x8]
    0x245b378: test   rdi,rdi
    0x245b37b: je     245b3b8
    0x245b37d: mov    rax,QWORD PTR [rdi]
    0x245b380: call   QWORD PTR [rax+0x28]
    0x245b383: lea    rdi,[rsp+0x10]
    0x245b388: mov    rsi,r14
    0x245b38b: mov    edx,eax
    0x245b38d: call   1e9e240 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits>::GetExistingCollection(int) const@plt>
    0x245b392: cmp    QWORD PTR [rsp+0x10],0x0
    0x245b398: je     245b3c3
    0x245b39a: mov    rax,QWORD PTR [rsp+0x10]
    0x245b39f: mov    QWORD PTR [rbx],rax
    0x245b3a2: mov    rax,QWORD PTR [rsp+0x18]
    0x245b3a7: mov    QWORD PTR [rbx+0x8],rax
    0x245b3ab: xorps  xmm0,xmm0
    0x245b3ae: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245b3b3: jmp    245b493
    0x245b3b8: xorps  xmm0,xmm0
    0x245b3bb: movups XMMWORD PTR [rbx],xmm0
    0x245b3be: jmp    245b49d
    0x245b3c3: lea    r12,[rsp+0x8]
    0x245b3c8: mov    rdi,r12
    0x245b3cb: call   1fb24f0 <GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits>::Allocator()@plt>
    0x245b3d0: lea    rdi,[rsp+0x30]
    0x245b3d5: mov    rsi,r12
    0x245b3d8: call   1f881c0 <std::__1::shared_ptr<GameEffects::Collections::AllUnits> std::__1::shared_ptr<GameEffects::Collections::AllUnits>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits>>(GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits> const&)@plt>
    0x245b3dd: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x245b3e2: xorps  xmm1,xmm1
    0x245b3e5: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x245b3ea: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x245b3ef: movups XMMWORD PTR [rsp+0x48],xmm1
    0x245b3f4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245b3f9: lea    rdi,[rsp+0x48]
    0x245b3fe: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245b403: lea    rdi,[rsp+0x30]
    0x245b408: call   1e1e300 <std::__1::shared_ptr<GameEffects::Collections::AllUnits>::~shared_ptr()@plt>
    0x245b40d: mov    rdi,QWORD PTR [rsp+0x10]
    0x245b412: test   rdi,rdi
    0x245b415: je     245b483
    0x245b417: mov    rax,QWORD PTR [rdi]
    0x245b41a: mov    rsi,r15
    0x245b41d: call   QWORD PTR [rax]
    0x245b41f: test   al,al
    0x245b421: je     245b483
    0x245b423: mov    rax,QWORD PTR [rsp+0x10]
    0x245b428: mov    QWORD PTR [rsp+0x20],rax
    0x245b42d: mov    rax,QWORD PTR [rsp+0x18]
    0x245b432: mov    QWORD PTR [rsp+0x28],rax
    0x245b437: test   rax,rax
    0x245b43a: je     245b445
    0x245b43c: lock add QWORD PTR [rax+0x8],0x1
    0x245b445: mov    rdi,QWORD PTR [r15+0x8]
    0x245b449: mov    rax,QWORD PTR [rdi]
    0x245b44c: call   QWORD PTR [rax+0x28]
    0x245b44f: lea    rsi,[rsp+0x20]
    0x245b454: mov    rdi,r14
    0x245b457: mov    edx,eax
    0x245b459: call   1e0a870 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x245b45e: lea    rdi,[rsp+0x20]
    0x245b463: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245b468: mov    rax,QWORD PTR [rsp+0x10]
    0x245b46d: mov    QWORD PTR [rbx],rax
    0x245b470: mov    rax,QWORD PTR [rsp+0x18]
    0x245b475: mov    QWORD PTR [rbx+0x8],rax
    0x245b479: xorps  xmm0,xmm0
    0x245b47c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245b481: jmp    245b489
    0x245b483: xorps  xmm0,xmm0
    0x245b486: movups XMMWORD PTR [rbx],xmm0
    0x245b489: lea    rdi,[rsp+0x8]
    0x245b48e: call   1dfe8c0 <GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits>::~Allocator()@plt>
    0x245b493: lea    rdi,[rsp+0x10]
    0x245b498: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245b49d: mov    rax,rbx
    0x245b4a0: add    rsp,0x58
    0x245b4a4: pop    rbx
    0x245b4a5: pop    r12
    0x245b4a7: pop    r14
    0x245b4a9: pop    r15
    0x245b4ab: ret
    0x245b4ac: mov    rbx,rax
    0x245b4af: lea    rdi,[rsp+0x20]
    0x245b4b4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245b4b9: jmp    245b4c0
    0x245b4bb: jmp    245b4bd
    0x245b4bd: mov    rbx,rax
    0x245b4c0: lea    rdi,[rsp+0x8]
    0x245b4c5: call   1dfe8c0 <GameEffects::Memory::Allocator<GameEffects::Collections::AllUnits>::~Allocator()@plt>
    0x245b4ca: lea    rdi,[rsp+0x10]
    0x245b4cf: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245b4d4: mov    rdi,rbx
    0x245b4d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x245b360";
}
// XP2 pending 0x245b4e0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x245b4e0: push   rbp
    0x245b4e1: push   r15
    0x245b4e3: push   r14
    0x245b4e5: push   r12
    0x245b4e7: push   rbx
    0x245b4e8: sub    rsp,0x10
    0x245b4ec: mov    r12d,edx
    0x245b4ef: mov    r14,rdi
    0x245b4f2: mov    rbx,QWORD PTR [rsi+0x10]
    0x245b4f6: mov    rbp,QWORD PTR [rsi+0x18]
    0x245b4fa: cmp    rbx,rbp
    0x245b4fd: je     245b53a
    0x245b4ff: sub    rbp,rbx
    0x245b502: add    rbx,0x8
    0x245b506: mov    r15,rsp
    0x245b509: nop    DWORD PTR [rax+0x0]
    0x245b510: cmp    DWORD PTR [rbx-0x8],r12d
    0x245b514: jne    245b530
    0x245b516: mov    rdi,r15
    0x245b519: mov    rsi,rbx
    0x245b51c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x245b521: cmp    QWORD PTR [rsp],0x0
    0x245b526: jne    245b543
    0x245b528: mov    rdi,r15
    0x245b52b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245b530: add    rbx,0x18
    0x245b534: add    rbp,0xffffffffffffffe8
    0x245b538: jne    245b510
    0x245b53a: xorps  xmm0,xmm0
    0x245b53d: movups XMMWORD PTR [r14],xmm0
    0x245b541: jmp    245b562
    0x245b543: mov    rax,QWORD PTR [rsp]
    0x245b547: mov    QWORD PTR [r14],rax
    0x245b54a: mov    rax,QWORD PTR [rsp+0x8]
    0x245b54f: mov    QWORD PTR [r14+0x8],rax
    0x245b553: xorps  xmm0,xmm0
    0x245b556: movaps XMMWORD PTR [rsp],xmm0
    0x245b55a: mov    rdi,rsp
    0x245b55d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245b562: mov    rax,r14
    0x245b565: add    rsp,0x10
    0x245b569: pop    rbx
    0x245b56a: pop    r12
    0x245b56c: pop    r14
    0x245b56e: pop    r15
    0x245b570: pop    rbp
    0x245b571: ret
    */
    throw "TODO: reconstruct 0x245b4e0";
}
// XP2 pending 0x245b5c0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllUnits>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x245b5c0: sub    rsp,0x18
    0x245b5c4: mov    DWORD PTR [rsp+0x4],edx
    0x245b5c8: mov    rax,rsi
    0x245b5cb: mov    rcx,QWORD PTR [rdi+0x10]
    0x245b5cf: mov    rdx,QWORD PTR [rdi+0x18]
    0x245b5d3: cmp    rcx,rdx
    0x245b5d6: je     245b5fc
    0x245b5d8: nop    DWORD PTR [rax+rax*1+0x0]
    0x245b5e0: mov    rsi,QWORD PTR [rcx+0x10]
    0x245b5e4: test   rsi,rsi
    0x245b5e7: je     245b637
    0x245b5e9: mov    rsi,QWORD PTR [rsi+0x8]
    0x245b5ed: cmp    rsi,0xffffffffffffffff
    0x245b5f1: je     245b637
    0x245b5f3: add    rcx,0x18
    0x245b5f7: cmp    rdx,rcx
    0x245b5fa: jne    245b5e0
    0x245b5fc: mov    rcx,QWORD PTR [rdi+0x18]
    0x245b600: cmp    rcx,QWORD PTR [rdi+0x20]
    0x245b604: jae    245b68a
    0x245b60a: mov    edx,DWORD PTR [rsp+0x4]
    0x245b60e: mov    DWORD PTR [rcx],edx
    0x245b610: mov    rdx,QWORD PTR [rax]
    0x245b613: mov    QWORD PTR [rcx+0x8],rdx
    0x245b617: mov    rax,QWORD PTR [rax+0x8]
    0x245b61b: mov    QWORD PTR [rcx+0x10],rax
    0x245b61f: test   rax,rax
    0x245b622: je     245b62d
    0x245b624: lock add QWORD PTR [rax+0x10],0x1
    0x245b62d: add    QWORD PTR [rdi+0x18],0x18
    0x245b632: add    rsp,0x18
    0x245b636: ret
    0x245b637: mov    edx,DWORD PTR [rsp+0x4]
    0x245b63b: mov    DWORD PTR [rcx],edx
    0x245b63d: mov    rdx,QWORD PTR [rax]
    0x245b640: mov    QWORD PTR [rsp+0x8],rdx
    0x245b645: mov    rax,QWORD PTR [rax+0x8]
    0x245b649: mov    QWORD PTR [rsp+0x10],rax
    0x245b64e: test   rax,rax
    0x245b651: je     245b65c
    0x245b653: lock add QWORD PTR [rax+0x10],0x1
    0x245b65c: mov    rax,QWORD PTR [rcx+0x8]
    0x245b660: mov    QWORD PTR [rsp+0x8],rax
    0x245b665: mov    QWORD PTR [rcx+0x8],rdx
    0x245b669: mov    rax,QWORD PTR [rsp+0x10]
    0x245b66e: mov    rdx,QWORD PTR [rcx+0x10]
    0x245b672: mov    QWORD PTR [rsp+0x10],rdx
    0x245b677: mov    QWORD PTR [rcx+0x10],rax
    0x245b67b: lea    rdi,[rsp+0x8]
    0x245b680: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x245b685: add    rsp,0x18
    0x245b689: ret
    0x245b68a: add    rdi,0x10
    0x245b68e: lea    rsi,[rsp+0x4]
    0x245b693: mov    rdx,rax
    0x245b696: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x245b69b: add    rsp,0x18
    0x245b69f: ret
    */
    throw "TODO: reconstruct 0x245b5c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities>
// XP2 pending 0x2561600
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities>::CollectionFactory() {
    /* XP2 assembly
    0x2561600: push   r14
    0x2561602: push   rbx
    0x2561603: push   rax
    0x2561604: mov    rbx,rdi
    0x2561607: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x256160c: mov    rax,QWORD PTR [rip+0x15a6285]        # 3b07898 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities>+0x77cd0>
    0x2561613: add    rax,0x10
    0x2561617: mov    QWORD PTR [rbx],rax
    0x256161a: lea    rdi,[rip+0x8b25dc]        # 2e13bfd <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x214d>
    0x2561621: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2561626: mov    DWORD PTR [rbx+0x8],eax
    0x2561629: xorps  xmm0,xmm0
    0x256162c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2561630: mov    QWORD PTR [rbx+0x20],0x0
    0x2561638: add    rsp,0x8
    0x256163c: pop    rbx
    0x256163d: pop    r14
    0x256163f: ret
    0x2561640: mov    r14,rax
    0x2561643: mov    rdi,rbx
    0x2561646: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x256164b: mov    rdi,r14
    0x256164e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2561600";
}
// XP2 pending 0x2561730
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities>::~CollectionFactory() {
    /* XP2 assembly
    0x2561730: push   rbx
    0x2561731: mov    rbx,rdi
    0x2561734: mov    rax,QWORD PTR [rip+0x15a615d]        # 3b07898 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities>+0x77cd0>
    0x256173b: add    rax,0x10
    0x256173f: mov    QWORD PTR [rbx],rax
    0x2561742: lea    rdi,[rbx+0x10]
    0x2561746: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x256174b: mov    rdi,rbx
    0x256174e: pop    rbx
    0x256174f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2561730";
}
// XP2 pending 0x2561760
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities>::~CollectionFactory() {
    /* XP2 assembly
    0x2561760: push   rbx
    0x2561761: mov    rbx,rdi
    0x2561764: call   1f5ff60 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities>::~CollectionFactory()@plt>
    0x2561769: mov    rdi,rbx
    0x256176c: pop    rbx
    0x256176d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2561760";
}
// XP2 pending 0x2561780
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities>::GetTypeId() const {
    /* XP2 assembly
    0x2561780: mov    eax,DWORD PTR [rdi+0x8]
    0x2561783: ret
    */
    throw "TODO: reconstruct 0x2561780";
}
// XP2 pending 0x2561790
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities>::GetTypeName() const {
    /* XP2 assembly
    0x2561790: lea    rax,[rip+0x8b2466]        # 2e13bfd <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x214d>
    0x2561797: ret
    */
    throw "TODO: reconstruct 0x2561790";
}
// XP2 pending 0x25617a0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25617a0: ret
    */
    throw "TODO: reconstruct 0x25617a0";
}
// XP2 pending 0x25617b0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x25617b0: push   r15
    0x25617b2: push   r14
    0x25617b4: push   r12
    0x25617b6: push   rbx
    0x25617b7: sub    rsp,0x58
    0x25617bb: mov    r15,rdx
    0x25617be: mov    r14,rsi
    0x25617c1: mov    rbx,rdi
    0x25617c4: mov    rdi,QWORD PTR [r15+0x8]
    0x25617c8: test   rdi,rdi
    0x25617cb: je     2561808
    0x25617cd: mov    rax,QWORD PTR [rdi]
    0x25617d0: call   QWORD PTR [rax+0x28]
    0x25617d3: lea    rdi,[rsp+0x10]
    0x25617d8: mov    rsi,r14
    0x25617db: mov    edx,eax
    0x25617dd: call   1f70180 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities>::GetExistingCollection(int) const@plt>
    0x25617e2: cmp    QWORD PTR [rsp+0x10],0x0
    0x25617e8: je     2561813
    0x25617ea: mov    rax,QWORD PTR [rsp+0x10]
    0x25617ef: mov    QWORD PTR [rbx],rax
    0x25617f2: mov    rax,QWORD PTR [rsp+0x18]
    0x25617f7: mov    QWORD PTR [rbx+0x8],rax
    0x25617fb: xorps  xmm0,xmm0
    0x25617fe: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2561803: jmp    25618e3
    0x2561808: xorps  xmm0,xmm0
    0x256180b: movups XMMWORD PTR [rbx],xmm0
    0x256180e: jmp    25618ed
    0x2561813: lea    r12,[rsp+0x8]
    0x2561818: mov    rdi,r12
    0x256181b: call   1e098f0 <GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities>::Allocator()@plt>
    0x2561820: lea    rdi,[rsp+0x30]
    0x2561825: mov    rsi,r12
    0x2561828: call   1e14ac0 <std::__1::shared_ptr<GameEffects::Collections::AllianceCities> std::__1::shared_ptr<GameEffects::Collections::AllianceCities>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities>>(GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities> const&)@plt>
    0x256182d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2561832: xorps  xmm1,xmm1
    0x2561835: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x256183a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x256183f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2561844: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2561849: lea    rdi,[rsp+0x48]
    0x256184e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2561853: lea    rdi,[rsp+0x30]
    0x2561858: call   1f706e0 <std::__1::shared_ptr<GameEffects::Collections::AllianceCities>::~shared_ptr()@plt>
    0x256185d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2561862: test   rdi,rdi
    0x2561865: je     25618d3
    0x2561867: mov    rax,QWORD PTR [rdi]
    0x256186a: mov    rsi,r15
    0x256186d: call   QWORD PTR [rax]
    0x256186f: test   al,al
    0x2561871: je     25618d3
    0x2561873: mov    rax,QWORD PTR [rsp+0x10]
    0x2561878: mov    QWORD PTR [rsp+0x20],rax
    0x256187d: mov    rax,QWORD PTR [rsp+0x18]
    0x2561882: mov    QWORD PTR [rsp+0x28],rax
    0x2561887: test   rax,rax
    0x256188a: je     2561895
    0x256188c: lock add QWORD PTR [rax+0x8],0x1
    0x2561895: mov    rdi,QWORD PTR [r15+0x8]
    0x2561899: mov    rax,QWORD PTR [rdi]
    0x256189c: call   QWORD PTR [rax+0x28]
    0x256189f: lea    rsi,[rsp+0x20]
    0x25618a4: mov    rdi,r14
    0x25618a7: mov    edx,eax
    0x25618a9: call   1f3b9d0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x25618ae: lea    rdi,[rsp+0x20]
    0x25618b3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25618b8: mov    rax,QWORD PTR [rsp+0x10]
    0x25618bd: mov    QWORD PTR [rbx],rax
    0x25618c0: mov    rax,QWORD PTR [rsp+0x18]
    0x25618c5: mov    QWORD PTR [rbx+0x8],rax
    0x25618c9: xorps  xmm0,xmm0
    0x25618cc: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25618d1: jmp    25618d9
    0x25618d3: xorps  xmm0,xmm0
    0x25618d6: movups XMMWORD PTR [rbx],xmm0
    0x25618d9: lea    rdi,[rsp+0x8]
    0x25618de: call   1fabda0 <GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities>::~Allocator()@plt>
    0x25618e3: lea    rdi,[rsp+0x10]
    0x25618e8: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25618ed: mov    rax,rbx
    0x25618f0: add    rsp,0x58
    0x25618f4: pop    rbx
    0x25618f5: pop    r12
    0x25618f7: pop    r14
    0x25618f9: pop    r15
    0x25618fb: ret
    0x25618fc: mov    rbx,rax
    0x25618ff: lea    rdi,[rsp+0x20]
    0x2561904: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2561909: jmp    2561910
    0x256190b: jmp    256190d
    0x256190d: mov    rbx,rax
    0x2561910: lea    rdi,[rsp+0x8]
    0x2561915: call   1fabda0 <GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCities>::~Allocator()@plt>
    0x256191a: lea    rdi,[rsp+0x10]
    0x256191f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2561924: mov    rdi,rbx
    0x2561927: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25617b0";
}
// XP2 pending 0x2561930
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2561930: push   rbp
    0x2561931: push   r15
    0x2561933: push   r14
    0x2561935: push   r12
    0x2561937: push   rbx
    0x2561938: sub    rsp,0x10
    0x256193c: mov    r12d,edx
    0x256193f: mov    r14,rdi
    0x2561942: mov    rbx,QWORD PTR [rsi+0x10]
    0x2561946: mov    rbp,QWORD PTR [rsi+0x18]
    0x256194a: cmp    rbx,rbp
    0x256194d: je     256198a
    0x256194f: sub    rbp,rbx
    0x2561952: add    rbx,0x8
    0x2561956: mov    r15,rsp
    0x2561959: nop    DWORD PTR [rax+0x0]
    0x2561960: cmp    DWORD PTR [rbx-0x8],r12d
    0x2561964: jne    2561980
    0x2561966: mov    rdi,r15
    0x2561969: mov    rsi,rbx
    0x256196c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2561971: cmp    QWORD PTR [rsp],0x0
    0x2561976: jne    2561993
    0x2561978: mov    rdi,r15
    0x256197b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2561980: add    rbx,0x18
    0x2561984: add    rbp,0xffffffffffffffe8
    0x2561988: jne    2561960
    0x256198a: xorps  xmm0,xmm0
    0x256198d: movups XMMWORD PTR [r14],xmm0
    0x2561991: jmp    25619b2
    0x2561993: mov    rax,QWORD PTR [rsp]
    0x2561997: mov    QWORD PTR [r14],rax
    0x256199a: mov    rax,QWORD PTR [rsp+0x8]
    0x256199f: mov    QWORD PTR [r14+0x8],rax
    0x25619a3: xorps  xmm0,xmm0
    0x25619a6: movaps XMMWORD PTR [rsp],xmm0
    0x25619aa: mov    rdi,rsp
    0x25619ad: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25619b2: mov    rax,r14
    0x25619b5: add    rsp,0x10
    0x25619b9: pop    rbx
    0x25619ba: pop    r12
    0x25619bc: pop    r14
    0x25619be: pop    r15
    0x25619c0: pop    rbp
    0x25619c1: ret
    */
    throw "TODO: reconstruct 0x2561930";
}
// XP2 pending 0x2561a10
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCities>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2561a10: sub    rsp,0x18
    0x2561a14: mov    DWORD PTR [rsp+0x4],edx
    0x2561a18: mov    rax,rsi
    0x2561a1b: mov    rcx,QWORD PTR [rdi+0x10]
    0x2561a1f: mov    rdx,QWORD PTR [rdi+0x18]
    0x2561a23: cmp    rcx,rdx
    0x2561a26: je     2561a4c
    0x2561a28: nop    DWORD PTR [rax+rax*1+0x0]
    0x2561a30: mov    rsi,QWORD PTR [rcx+0x10]
    0x2561a34: test   rsi,rsi
    0x2561a37: je     2561a87
    0x2561a39: mov    rsi,QWORD PTR [rsi+0x8]
    0x2561a3d: cmp    rsi,0xffffffffffffffff
    0x2561a41: je     2561a87
    0x2561a43: add    rcx,0x18
    0x2561a47: cmp    rdx,rcx
    0x2561a4a: jne    2561a30
    0x2561a4c: mov    rcx,QWORD PTR [rdi+0x18]
    0x2561a50: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2561a54: jae    2561ada
    0x2561a5a: mov    edx,DWORD PTR [rsp+0x4]
    0x2561a5e: mov    DWORD PTR [rcx],edx
    0x2561a60: mov    rdx,QWORD PTR [rax]
    0x2561a63: mov    QWORD PTR [rcx+0x8],rdx
    0x2561a67: mov    rax,QWORD PTR [rax+0x8]
    0x2561a6b: mov    QWORD PTR [rcx+0x10],rax
    0x2561a6f: test   rax,rax
    0x2561a72: je     2561a7d
    0x2561a74: lock add QWORD PTR [rax+0x10],0x1
    0x2561a7d: add    QWORD PTR [rdi+0x18],0x18
    0x2561a82: add    rsp,0x18
    0x2561a86: ret
    0x2561a87: mov    edx,DWORD PTR [rsp+0x4]
    0x2561a8b: mov    DWORD PTR [rcx],edx
    0x2561a8d: mov    rdx,QWORD PTR [rax]
    0x2561a90: mov    QWORD PTR [rsp+0x8],rdx
    0x2561a95: mov    rax,QWORD PTR [rax+0x8]
    0x2561a99: mov    QWORD PTR [rsp+0x10],rax
    0x2561a9e: test   rax,rax
    0x2561aa1: je     2561aac
    0x2561aa3: lock add QWORD PTR [rax+0x10],0x1
    0x2561aac: mov    rax,QWORD PTR [rcx+0x8]
    0x2561ab0: mov    QWORD PTR [rsp+0x8],rax
    0x2561ab5: mov    QWORD PTR [rcx+0x8],rdx
    0x2561ab9: mov    rax,QWORD PTR [rsp+0x10]
    0x2561abe: mov    rdx,QWORD PTR [rcx+0x10]
    0x2561ac2: mov    QWORD PTR [rsp+0x10],rdx
    0x2561ac7: mov    QWORD PTR [rcx+0x10],rax
    0x2561acb: lea    rdi,[rsp+0x8]
    0x2561ad0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2561ad5: add    rsp,0x18
    0x2561ad9: ret
    0x2561ada: add    rdi,0x10
    0x2561ade: lea    rsi,[rsp+0x4]
    0x2561ae3: mov    rdx,rax
    0x2561ae6: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x2561aeb: add    rsp,0x18
    0x2561aef: ret
    */
    throw "TODO: reconstruct 0x2561a10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats>
// XP2 pending 0x2561ef0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats>::CollectionFactory() {
    /* XP2 assembly
    0x2561ef0: push   r14
    0x2561ef2: push   rbx
    0x2561ef3: push   rax
    0x2561ef4: mov    rbx,rdi
    0x2561ef7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x2561efc: mov    rax,QWORD PTR [rip+0x15ba2d5]        # 3b1c1d8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats>+0x8c560>
    0x2561f03: add    rax,0x10
    0x2561f07: mov    QWORD PTR [rbx],rax
    0x2561f0a: lea    rdi,[rip+0x8b1d07]        # 2e13c18 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2168>
    0x2561f11: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2561f16: mov    DWORD PTR [rbx+0x8],eax
    0x2561f19: xorps  xmm0,xmm0
    0x2561f1c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2561f20: mov    QWORD PTR [rbx+0x20],0x0
    0x2561f28: add    rsp,0x8
    0x2561f2c: pop    rbx
    0x2561f2d: pop    r14
    0x2561f2f: ret
    0x2561f30: mov    r14,rax
    0x2561f33: mov    rdi,rbx
    0x2561f36: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x2561f3b: mov    rdi,r14
    0x2561f3e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2561ef0";
}
// XP2 pending 0x2562020
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats>::~CollectionFactory() {
    /* XP2 assembly
    0x2562020: push   rbx
    0x2562021: mov    rbx,rdi
    0x2562024: mov    rax,QWORD PTR [rip+0x15ba1ad]        # 3b1c1d8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats>+0x8c560>
    0x256202b: add    rax,0x10
    0x256202f: mov    QWORD PTR [rbx],rax
    0x2562032: lea    rdi,[rbx+0x10]
    0x2562036: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x256203b: mov    rdi,rbx
    0x256203e: pop    rbx
    0x256203f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2562020";
}
// XP2 pending 0x2562050
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats>::~CollectionFactory() {
    /* XP2 assembly
    0x2562050: push   rbx
    0x2562051: mov    rbx,rdi
    0x2562054: call   1e811e0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats>::~CollectionFactory()@plt>
    0x2562059: mov    rdi,rbx
    0x256205c: pop    rbx
    0x256205d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2562050";
}
// XP2 pending 0x2562070
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats>::GetTypeId() const {
    /* XP2 assembly
    0x2562070: mov    eax,DWORD PTR [rdi+0x8]
    0x2562073: ret
    */
    throw "TODO: reconstruct 0x2562070";
}
// XP2 pending 0x2562080
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats>::GetTypeName() const {
    /* XP2 assembly
    0x2562080: lea    rax,[rip+0x8b1b91]        # 2e13c18 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2168>
    0x2562087: ret
    */
    throw "TODO: reconstruct 0x2562080";
}
// XP2 pending 0x2562090
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2562090: ret
    */
    throw "TODO: reconstruct 0x2562090";
}
// XP2 pending 0x25620a0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x25620a0: push   r15
    0x25620a2: push   r14
    0x25620a4: push   r12
    0x25620a6: push   rbx
    0x25620a7: sub    rsp,0x58
    0x25620ab: mov    r15,rdx
    0x25620ae: mov    r14,rsi
    0x25620b1: mov    rbx,rdi
    0x25620b4: mov    rdi,QWORD PTR [r15+0x8]
    0x25620b8: test   rdi,rdi
    0x25620bb: je     25620f8
    0x25620bd: mov    rax,QWORD PTR [rdi]
    0x25620c0: call   QWORD PTR [rax+0x28]
    0x25620c3: lea    rdi,[rsp+0x10]
    0x25620c8: mov    rsi,r14
    0x25620cb: mov    edx,eax
    0x25620cd: call   1f3f470 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats>::GetExistingCollection(int) const@plt>
    0x25620d2: cmp    QWORD PTR [rsp+0x10],0x0
    0x25620d8: je     2562103
    0x25620da: mov    rax,QWORD PTR [rsp+0x10]
    0x25620df: mov    QWORD PTR [rbx],rax
    0x25620e2: mov    rax,QWORD PTR [rsp+0x18]
    0x25620e7: mov    QWORD PTR [rbx+0x8],rax
    0x25620eb: xorps  xmm0,xmm0
    0x25620ee: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25620f3: jmp    25621d3
    0x25620f8: xorps  xmm0,xmm0
    0x25620fb: movups XMMWORD PTR [rbx],xmm0
    0x25620fe: jmp    25621dd
    0x2562103: lea    r12,[rsp+0x8]
    0x2562108: mov    rdi,r12
    0x256210b: call   1e68e00 <GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats>::Allocator()@plt>
    0x2562110: lea    rdi,[rsp+0x30]
    0x2562115: mov    rsi,r12
    0x2562118: call   1f995c0 <std::__1::shared_ptr<GameEffects::Collections::AllianceCombats> std::__1::shared_ptr<GameEffects::Collections::AllianceCombats>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats>>(GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats> const&)@plt>
    0x256211d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2562122: xorps  xmm1,xmm1
    0x2562125: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x256212a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x256212f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2562134: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2562139: lea    rdi,[rsp+0x48]
    0x256213e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2562143: lea    rdi,[rsp+0x30]
    0x2562148: call   1f30750 <std::__1::shared_ptr<GameEffects::Collections::AllianceCombats>::~shared_ptr()@plt>
    0x256214d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2562152: test   rdi,rdi
    0x2562155: je     25621c3
    0x2562157: mov    rax,QWORD PTR [rdi]
    0x256215a: mov    rsi,r15
    0x256215d: call   QWORD PTR [rax]
    0x256215f: test   al,al
    0x2562161: je     25621c3
    0x2562163: mov    rax,QWORD PTR [rsp+0x10]
    0x2562168: mov    QWORD PTR [rsp+0x20],rax
    0x256216d: mov    rax,QWORD PTR [rsp+0x18]
    0x2562172: mov    QWORD PTR [rsp+0x28],rax
    0x2562177: test   rax,rax
    0x256217a: je     2562185
    0x256217c: lock add QWORD PTR [rax+0x8],0x1
    0x2562185: mov    rdi,QWORD PTR [r15+0x8]
    0x2562189: mov    rax,QWORD PTR [rdi]
    0x256218c: call   QWORD PTR [rax+0x28]
    0x256218f: lea    rsi,[rsp+0x20]
    0x2562194: mov    rdi,r14
    0x2562197: mov    edx,eax
    0x2562199: call   1f71030 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x256219e: lea    rdi,[rsp+0x20]
    0x25621a3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25621a8: mov    rax,QWORD PTR [rsp+0x10]
    0x25621ad: mov    QWORD PTR [rbx],rax
    0x25621b0: mov    rax,QWORD PTR [rsp+0x18]
    0x25621b5: mov    QWORD PTR [rbx+0x8],rax
    0x25621b9: xorps  xmm0,xmm0
    0x25621bc: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25621c1: jmp    25621c9
    0x25621c3: xorps  xmm0,xmm0
    0x25621c6: movups XMMWORD PTR [rbx],xmm0
    0x25621c9: lea    rdi,[rsp+0x8]
    0x25621ce: call   1f73f70 <GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats>::~Allocator()@plt>
    0x25621d3: lea    rdi,[rsp+0x10]
    0x25621d8: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25621dd: mov    rax,rbx
    0x25621e0: add    rsp,0x58
    0x25621e4: pop    rbx
    0x25621e5: pop    r12
    0x25621e7: pop    r14
    0x25621e9: pop    r15
    0x25621eb: ret
    0x25621ec: mov    rbx,rax
    0x25621ef: lea    rdi,[rsp+0x20]
    0x25621f4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25621f9: jmp    2562200
    0x25621fb: jmp    25621fd
    0x25621fd: mov    rbx,rax
    0x2562200: lea    rdi,[rsp+0x8]
    0x2562205: call   1f73f70 <GameEffects::Memory::Allocator<GameEffects::Collections::AllianceCombats>::~Allocator()@plt>
    0x256220a: lea    rdi,[rsp+0x10]
    0x256220f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2562214: mov    rdi,rbx
    0x2562217: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25620a0";
}
// XP2 pending 0x2562220
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2562220: push   rbp
    0x2562221: push   r15
    0x2562223: push   r14
    0x2562225: push   r12
    0x2562227: push   rbx
    0x2562228: sub    rsp,0x10
    0x256222c: mov    r12d,edx
    0x256222f: mov    r14,rdi
    0x2562232: mov    rbx,QWORD PTR [rsi+0x10]
    0x2562236: mov    rbp,QWORD PTR [rsi+0x18]
    0x256223a: cmp    rbx,rbp
    0x256223d: je     256227a
    0x256223f: sub    rbp,rbx
    0x2562242: add    rbx,0x8
    0x2562246: mov    r15,rsp
    0x2562249: nop    DWORD PTR [rax+0x0]
    0x2562250: cmp    DWORD PTR [rbx-0x8],r12d
    0x2562254: jne    2562270
    0x2562256: mov    rdi,r15
    0x2562259: mov    rsi,rbx
    0x256225c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2562261: cmp    QWORD PTR [rsp],0x0
    0x2562266: jne    2562283
    0x2562268: mov    rdi,r15
    0x256226b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2562270: add    rbx,0x18
    0x2562274: add    rbp,0xffffffffffffffe8
    0x2562278: jne    2562250
    0x256227a: xorps  xmm0,xmm0
    0x256227d: movups XMMWORD PTR [r14],xmm0
    0x2562281: jmp    25622a2
    0x2562283: mov    rax,QWORD PTR [rsp]
    0x2562287: mov    QWORD PTR [r14],rax
    0x256228a: mov    rax,QWORD PTR [rsp+0x8]
    0x256228f: mov    QWORD PTR [r14+0x8],rax
    0x2562293: xorps  xmm0,xmm0
    0x2562296: movaps XMMWORD PTR [rsp],xmm0
    0x256229a: mov    rdi,rsp
    0x256229d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25622a2: mov    rax,r14
    0x25622a5: add    rsp,0x10
    0x25622a9: pop    rbx
    0x25622aa: pop    r12
    0x25622ac: pop    r14
    0x25622ae: pop    r15
    0x25622b0: pop    rbp
    0x25622b1: ret
    */
    throw "TODO: reconstruct 0x2562220";
}
// XP2 pending 0x2562300
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceCombats>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2562300: sub    rsp,0x18
    0x2562304: mov    DWORD PTR [rsp+0x4],edx
    0x2562308: mov    rax,rsi
    0x256230b: mov    rcx,QWORD PTR [rdi+0x10]
    0x256230f: mov    rdx,QWORD PTR [rdi+0x18]
    0x2562313: cmp    rcx,rdx
    0x2562316: je     256233c
    0x2562318: nop    DWORD PTR [rax+rax*1+0x0]
    0x2562320: mov    rsi,QWORD PTR [rcx+0x10]
    0x2562324: test   rsi,rsi
    0x2562327: je     2562377
    0x2562329: mov    rsi,QWORD PTR [rsi+0x8]
    0x256232d: cmp    rsi,0xffffffffffffffff
    0x2562331: je     2562377
    0x2562333: add    rcx,0x18
    0x2562337: cmp    rdx,rcx
    0x256233a: jne    2562320
    0x256233c: mov    rcx,QWORD PTR [rdi+0x18]
    0x2562340: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2562344: jae    25623ca
    0x256234a: mov    edx,DWORD PTR [rsp+0x4]
    0x256234e: mov    DWORD PTR [rcx],edx
    0x2562350: mov    rdx,QWORD PTR [rax]
    0x2562353: mov    QWORD PTR [rcx+0x8],rdx
    0x2562357: mov    rax,QWORD PTR [rax+0x8]
    0x256235b: mov    QWORD PTR [rcx+0x10],rax
    0x256235f: test   rax,rax
    0x2562362: je     256236d
    0x2562364: lock add QWORD PTR [rax+0x10],0x1
    0x256236d: add    QWORD PTR [rdi+0x18],0x18
    0x2562372: add    rsp,0x18
    0x2562376: ret
    0x2562377: mov    edx,DWORD PTR [rsp+0x4]
    0x256237b: mov    DWORD PTR [rcx],edx
    0x256237d: mov    rdx,QWORD PTR [rax]
    0x2562380: mov    QWORD PTR [rsp+0x8],rdx
    0x2562385: mov    rax,QWORD PTR [rax+0x8]
    0x2562389: mov    QWORD PTR [rsp+0x10],rax
    0x256238e: test   rax,rax
    0x2562391: je     256239c
    0x2562393: lock add QWORD PTR [rax+0x10],0x1
    0x256239c: mov    rax,QWORD PTR [rcx+0x8]
    0x25623a0: mov    QWORD PTR [rsp+0x8],rax
    0x25623a5: mov    QWORD PTR [rcx+0x8],rdx
    0x25623a9: mov    rax,QWORD PTR [rsp+0x10]
    0x25623ae: mov    rdx,QWORD PTR [rcx+0x10]
    0x25623b2: mov    QWORD PTR [rsp+0x10],rdx
    0x25623b7: mov    QWORD PTR [rcx+0x10],rax
    0x25623bb: lea    rdi,[rsp+0x8]
    0x25623c0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x25623c5: add    rsp,0x18
    0x25623c9: ret
    0x25623ca: add    rdi,0x10
    0x25623ce: lea    rsi,[rsp+0x4]
    0x25623d3: mov    rdx,rax
    0x25623d6: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x25623db: add    rsp,0x18
    0x25623df: ret
    */
    throw "TODO: reconstruct 0x2562300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts>
// XP2 pending 0x2562960
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts>::CollectionFactory() {
    /* XP2 assembly
    0x2562960: push   r14
    0x2562962: push   rbx
    0x2562963: push   rax
    0x2562964: mov    rbx,rdi
    0x2562967: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x256296c: mov    rax,QWORD PTR [rip+0x15bb965]        # 3b1e2d8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts>+0x8e5b0>
    0x2562973: add    rax,0x10
    0x2562977: mov    QWORD PTR [rbx],rax
    0x256297a: lea    rdi,[rip+0x93af19]        # 2e9d89a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x816a>
    0x2562981: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2562986: mov    DWORD PTR [rbx+0x8],eax
    0x2562989: xorps  xmm0,xmm0
    0x256298c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2562990: mov    QWORD PTR [rbx+0x20],0x0
    0x2562998: add    rsp,0x8
    0x256299c: pop    rbx
    0x256299d: pop    r14
    0x256299f: ret
    0x25629a0: mov    r14,rax
    0x25629a3: mov    rdi,rbx
    0x25629a6: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x25629ab: mov    rdi,r14
    0x25629ae: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2562960";
}
// XP2 pending 0x2562a90
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts>::~CollectionFactory() {
    /* XP2 assembly
    0x2562a90: push   rbx
    0x2562a91: mov    rbx,rdi
    0x2562a94: mov    rax,QWORD PTR [rip+0x15bb83d]        # 3b1e2d8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts>+0x8e5b0>
    0x2562a9b: add    rax,0x10
    0x2562a9f: mov    QWORD PTR [rbx],rax
    0x2562aa2: lea    rdi,[rbx+0x10]
    0x2562aa6: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x2562aab: mov    rdi,rbx
    0x2562aae: pop    rbx
    0x2562aaf: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2562a90";
}
// XP2 pending 0x2562ac0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts>::~CollectionFactory() {
    /* XP2 assembly
    0x2562ac0: push   rbx
    0x2562ac1: mov    rbx,rdi
    0x2562ac4: call   1e066c0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts>::~CollectionFactory()@plt>
    0x2562ac9: mov    rdi,rbx
    0x2562acc: pop    rbx
    0x2562acd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2562ac0";
}
// XP2 pending 0x2562ae0
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts>::GetTypeId() const {
    /* XP2 assembly
    0x2562ae0: mov    eax,DWORD PTR [rdi+0x8]
    0x2562ae3: ret
    */
    throw "TODO: reconstruct 0x2562ae0";
}
// XP2 pending 0x2562af0
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts>::GetTypeName() const {
    /* XP2 assembly
    0x2562af0: lea    rax,[rip+0x93ada3]        # 2e9d89a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x816a>
    0x2562af7: ret
    */
    throw "TODO: reconstruct 0x2562af0";
}
// XP2 pending 0x2562b00
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2562b00: ret
    */
    throw "TODO: reconstruct 0x2562b00";
}
// XP2 pending 0x2562b10
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2562b10: push   r15
    0x2562b12: push   r14
    0x2562b14: push   r12
    0x2562b16: push   rbx
    0x2562b17: sub    rsp,0x58
    0x2562b1b: mov    r15,rdx
    0x2562b1e: mov    r14,rsi
    0x2562b21: mov    rbx,rdi
    0x2562b24: mov    rdi,QWORD PTR [r15+0x8]
    0x2562b28: test   rdi,rdi
    0x2562b2b: je     2562b68
    0x2562b2d: mov    rax,QWORD PTR [rdi]
    0x2562b30: call   QWORD PTR [rax+0x28]
    0x2562b33: lea    rdi,[rsp+0x10]
    0x2562b38: mov    rsi,r14
    0x2562b3b: mov    edx,eax
    0x2562b3d: call   1e73140 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts>::GetExistingCollection(int) const@plt>
    0x2562b42: cmp    QWORD PTR [rsp+0x10],0x0
    0x2562b48: je     2562b73
    0x2562b4a: mov    rax,QWORD PTR [rsp+0x10]
    0x2562b4f: mov    QWORD PTR [rbx],rax
    0x2562b52: mov    rax,QWORD PTR [rsp+0x18]
    0x2562b57: mov    QWORD PTR [rbx+0x8],rax
    0x2562b5b: xorps  xmm0,xmm0
    0x2562b5e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2562b63: jmp    2562c43
    0x2562b68: xorps  xmm0,xmm0
    0x2562b6b: movups XMMWORD PTR [rbx],xmm0
    0x2562b6e: jmp    2562c4d
    0x2562b73: lea    r12,[rsp+0x8]
    0x2562b78: mov    rdi,r12
    0x2562b7b: call   1ea21e0 <GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts>::Allocator()@plt>
    0x2562b80: lea    rdi,[rsp+0x30]
    0x2562b85: mov    rsi,r12
    0x2562b88: call   1fa4b00 <std::__1::shared_ptr<GameEffects::Collections::AllianceDistricts> std::__1::shared_ptr<GameEffects::Collections::AllianceDistricts>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts>>(GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts> const&)@plt>
    0x2562b8d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2562b92: xorps  xmm1,xmm1
    0x2562b95: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x2562b9a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x2562b9f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2562ba4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2562ba9: lea    rdi,[rsp+0x48]
    0x2562bae: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2562bb3: lea    rdi,[rsp+0x30]
    0x2562bb8: call   1efdcf0 <std::__1::shared_ptr<GameEffects::Collections::AllianceDistricts>::~shared_ptr()@plt>
    0x2562bbd: mov    rdi,QWORD PTR [rsp+0x10]
    0x2562bc2: test   rdi,rdi
    0x2562bc5: je     2562c33
    0x2562bc7: mov    rax,QWORD PTR [rdi]
    0x2562bca: mov    rsi,r15
    0x2562bcd: call   QWORD PTR [rax]
    0x2562bcf: test   al,al
    0x2562bd1: je     2562c33
    0x2562bd3: mov    rax,QWORD PTR [rsp+0x10]
    0x2562bd8: mov    QWORD PTR [rsp+0x20],rax
    0x2562bdd: mov    rax,QWORD PTR [rsp+0x18]
    0x2562be2: mov    QWORD PTR [rsp+0x28],rax
    0x2562be7: test   rax,rax
    0x2562bea: je     2562bf5
    0x2562bec: lock add QWORD PTR [rax+0x8],0x1
    0x2562bf5: mov    rdi,QWORD PTR [r15+0x8]
    0x2562bf9: mov    rax,QWORD PTR [rdi]
    0x2562bfc: call   QWORD PTR [rax+0x28]
    0x2562bff: lea    rsi,[rsp+0x20]
    0x2562c04: mov    rdi,r14
    0x2562c07: mov    edx,eax
    0x2562c09: call   1fb6cb0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x2562c0e: lea    rdi,[rsp+0x20]
    0x2562c13: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2562c18: mov    rax,QWORD PTR [rsp+0x10]
    0x2562c1d: mov    QWORD PTR [rbx],rax
    0x2562c20: mov    rax,QWORD PTR [rsp+0x18]
    0x2562c25: mov    QWORD PTR [rbx+0x8],rax
    0x2562c29: xorps  xmm0,xmm0
    0x2562c2c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2562c31: jmp    2562c39
    0x2562c33: xorps  xmm0,xmm0
    0x2562c36: movups XMMWORD PTR [rbx],xmm0
    0x2562c39: lea    rdi,[rsp+0x8]
    0x2562c3e: call   1e72b50 <GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts>::~Allocator()@plt>
    0x2562c43: lea    rdi,[rsp+0x10]
    0x2562c48: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2562c4d: mov    rax,rbx
    0x2562c50: add    rsp,0x58
    0x2562c54: pop    rbx
    0x2562c55: pop    r12
    0x2562c57: pop    r14
    0x2562c59: pop    r15
    0x2562c5b: ret
    0x2562c5c: mov    rbx,rax
    0x2562c5f: lea    rdi,[rsp+0x20]
    0x2562c64: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2562c69: jmp    2562c70
    0x2562c6b: jmp    2562c6d
    0x2562c6d: mov    rbx,rax
    0x2562c70: lea    rdi,[rsp+0x8]
    0x2562c75: call   1e72b50 <GameEffects::Memory::Allocator<GameEffects::Collections::AllianceDistricts>::~Allocator()@plt>
    0x2562c7a: lea    rdi,[rsp+0x10]
    0x2562c7f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2562c84: mov    rdi,rbx
    0x2562c87: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2562b10";
}
// XP2 pending 0x2562c90
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2562c90: push   rbp
    0x2562c91: push   r15
    0x2562c93: push   r14
    0x2562c95: push   r12
    0x2562c97: push   rbx
    0x2562c98: sub    rsp,0x10
    0x2562c9c: mov    r12d,edx
    0x2562c9f: mov    r14,rdi
    0x2562ca2: mov    rbx,QWORD PTR [rsi+0x10]
    0x2562ca6: mov    rbp,QWORD PTR [rsi+0x18]
    0x2562caa: cmp    rbx,rbp
    0x2562cad: je     2562cea
    0x2562caf: sub    rbp,rbx
    0x2562cb2: add    rbx,0x8
    0x2562cb6: mov    r15,rsp
    0x2562cb9: nop    DWORD PTR [rax+0x0]
    0x2562cc0: cmp    DWORD PTR [rbx-0x8],r12d
    0x2562cc4: jne    2562ce0
    0x2562cc6: mov    rdi,r15
    0x2562cc9: mov    rsi,rbx
    0x2562ccc: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2562cd1: cmp    QWORD PTR [rsp],0x0
    0x2562cd6: jne    2562cf3
    0x2562cd8: mov    rdi,r15
    0x2562cdb: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2562ce0: add    rbx,0x18
    0x2562ce4: add    rbp,0xffffffffffffffe8
    0x2562ce8: jne    2562cc0
    0x2562cea: xorps  xmm0,xmm0
    0x2562ced: movups XMMWORD PTR [r14],xmm0
    0x2562cf1: jmp    2562d12
    0x2562cf3: mov    rax,QWORD PTR [rsp]
    0x2562cf7: mov    QWORD PTR [r14],rax
    0x2562cfa: mov    rax,QWORD PTR [rsp+0x8]
    0x2562cff: mov    QWORD PTR [r14+0x8],rax
    0x2562d03: xorps  xmm0,xmm0
    0x2562d06: movaps XMMWORD PTR [rsp],xmm0
    0x2562d0a: mov    rdi,rsp
    0x2562d0d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2562d12: mov    rax,r14
    0x2562d15: add    rsp,0x10
    0x2562d19: pop    rbx
    0x2562d1a: pop    r12
    0x2562d1c: pop    r14
    0x2562d1e: pop    r15
    0x2562d20: pop    rbp
    0x2562d21: ret
    */
    throw "TODO: reconstruct 0x2562c90";
}
// XP2 pending 0x2562d70
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceDistricts>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2562d70: sub    rsp,0x18
    0x2562d74: mov    DWORD PTR [rsp+0x4],edx
    0x2562d78: mov    rax,rsi
    0x2562d7b: mov    rcx,QWORD PTR [rdi+0x10]
    0x2562d7f: mov    rdx,QWORD PTR [rdi+0x18]
    0x2562d83: cmp    rcx,rdx
    0x2562d86: je     2562dac
    0x2562d88: nop    DWORD PTR [rax+rax*1+0x0]
    0x2562d90: mov    rsi,QWORD PTR [rcx+0x10]
    0x2562d94: test   rsi,rsi
    0x2562d97: je     2562de7
    0x2562d99: mov    rsi,QWORD PTR [rsi+0x8]
    0x2562d9d: cmp    rsi,0xffffffffffffffff
    0x2562da1: je     2562de7
    0x2562da3: add    rcx,0x18
    0x2562da7: cmp    rdx,rcx
    0x2562daa: jne    2562d90
    0x2562dac: mov    rcx,QWORD PTR [rdi+0x18]
    0x2562db0: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2562db4: jae    2562e3a
    0x2562dba: mov    edx,DWORD PTR [rsp+0x4]
    0x2562dbe: mov    DWORD PTR [rcx],edx
    0x2562dc0: mov    rdx,QWORD PTR [rax]
    0x2562dc3: mov    QWORD PTR [rcx+0x8],rdx
    0x2562dc7: mov    rax,QWORD PTR [rax+0x8]
    0x2562dcb: mov    QWORD PTR [rcx+0x10],rax
    0x2562dcf: test   rax,rax
    0x2562dd2: je     2562ddd
    0x2562dd4: lock add QWORD PTR [rax+0x10],0x1
    0x2562ddd: add    QWORD PTR [rdi+0x18],0x18
    0x2562de2: add    rsp,0x18
    0x2562de6: ret
    0x2562de7: mov    edx,DWORD PTR [rsp+0x4]
    0x2562deb: mov    DWORD PTR [rcx],edx
    0x2562ded: mov    rdx,QWORD PTR [rax]
    0x2562df0: mov    QWORD PTR [rsp+0x8],rdx
    0x2562df5: mov    rax,QWORD PTR [rax+0x8]
    0x2562df9: mov    QWORD PTR [rsp+0x10],rax
    0x2562dfe: test   rax,rax
    0x2562e01: je     2562e0c
    0x2562e03: lock add QWORD PTR [rax+0x10],0x1
    0x2562e0c: mov    rax,QWORD PTR [rcx+0x8]
    0x2562e10: mov    QWORD PTR [rsp+0x8],rax
    0x2562e15: mov    QWORD PTR [rcx+0x8],rdx
    0x2562e19: mov    rax,QWORD PTR [rsp+0x10]
    0x2562e1e: mov    rdx,QWORD PTR [rcx+0x10]
    0x2562e22: mov    QWORD PTR [rsp+0x10],rdx
    0x2562e27: mov    QWORD PTR [rcx+0x10],rax
    0x2562e2b: lea    rdi,[rsp+0x8]
    0x2562e30: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2562e35: add    rsp,0x18
    0x2562e39: ret
    0x2562e3a: add    rdi,0x10
    0x2562e3e: lea    rsi,[rsp+0x4]
    0x2562e43: mov    rdx,rax
    0x2562e46: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x2562e4b: add    rsp,0x18
    0x2562e4f: ret
    */
    throw "TODO: reconstruct 0x2562d70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers>
// XP2 pending 0x2563230
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers>::CollectionFactory() {
    /* XP2 assembly
    0x2563230: push   r14
    0x2563232: push   rbx
    0x2563233: push   rax
    0x2563234: mov    rbx,rdi
    0x2563237: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x256323c: mov    rax,QWORD PTR [rip+0x15b1355]        # 3b14598 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers>+0x847c0>
    0x2563243: add    rax,0x10
    0x2563247: mov    QWORD PTR [rbx],rax
    0x256324a: lea    rdi,[rip+0x8b09e3]        # 2e13c34 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2184>
    0x2563251: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2563256: mov    DWORD PTR [rbx+0x8],eax
    0x2563259: xorps  xmm0,xmm0
    0x256325c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2563260: mov    QWORD PTR [rbx+0x20],0x0
    0x2563268: add    rsp,0x8
    0x256326c: pop    rbx
    0x256326d: pop    r14
    0x256326f: ret
    0x2563270: mov    r14,rax
    0x2563273: mov    rdi,rbx
    0x2563276: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x256327b: mov    rdi,r14
    0x256327e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2563230";
}
// XP2 pending 0x2563360
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers>::~CollectionFactory() {
    /* XP2 assembly
    0x2563360: push   rbx
    0x2563361: mov    rbx,rdi
    0x2563364: mov    rax,QWORD PTR [rip+0x15b122d]        # 3b14598 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers>+0x847c0>
    0x256336b: add    rax,0x10
    0x256336f: mov    QWORD PTR [rbx],rax
    0x2563372: lea    rdi,[rbx+0x10]
    0x2563376: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x256337b: mov    rdi,rbx
    0x256337e: pop    rbx
    0x256337f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2563360";
}
// XP2 pending 0x2563390
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers>::~CollectionFactory() {
    /* XP2 assembly
    0x2563390: push   rbx
    0x2563391: mov    rbx,rdi
    0x2563394: call   1ea0cc0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers>::~CollectionFactory()@plt>
    0x2563399: mov    rdi,rbx
    0x256339c: pop    rbx
    0x256339d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2563390";
}
// XP2 pending 0x25633b0
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers>::GetTypeId() const {
    /* XP2 assembly
    0x25633b0: mov    eax,DWORD PTR [rdi+0x8]
    0x25633b3: ret
    */
    throw "TODO: reconstruct 0x25633b0";
}
// XP2 pending 0x25633c0
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers>::GetTypeName() const {
    /* XP2 assembly
    0x25633c0: lea    rax,[rip+0x8b086d]        # 2e13c34 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2184>
    0x25633c7: ret
    */
    throw "TODO: reconstruct 0x25633c0";
}
// XP2 pending 0x25633d0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25633d0: ret
    */
    throw "TODO: reconstruct 0x25633d0";
}
// XP2 pending 0x25633e0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x25633e0: push   r15
    0x25633e2: push   r14
    0x25633e4: push   r12
    0x25633e6: push   rbx
    0x25633e7: sub    rsp,0x58
    0x25633eb: mov    r15,rdx
    0x25633ee: mov    r14,rsi
    0x25633f1: mov    rbx,rdi
    0x25633f4: mov    rdi,QWORD PTR [r15+0x8]
    0x25633f8: test   rdi,rdi
    0x25633fb: je     2563438
    0x25633fd: mov    rax,QWORD PTR [rdi]
    0x2563400: call   QWORD PTR [rax+0x28]
    0x2563403: lea    rdi,[rsp+0x10]
    0x2563408: mov    rsi,r14
    0x256340b: mov    edx,eax
    0x256340d: call   1e83500 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers>::GetExistingCollection(int) const@plt>
    0x2563412: cmp    QWORD PTR [rsp+0x10],0x0
    0x2563418: je     2563443
    0x256341a: mov    rax,QWORD PTR [rsp+0x10]
    0x256341f: mov    QWORD PTR [rbx],rax
    0x2563422: mov    rax,QWORD PTR [rsp+0x18]
    0x2563427: mov    QWORD PTR [rbx+0x8],rax
    0x256342b: xorps  xmm0,xmm0
    0x256342e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2563433: jmp    2563513
    0x2563438: xorps  xmm0,xmm0
    0x256343b: movups XMMWORD PTR [rbx],xmm0
    0x256343e: jmp    256351d
    0x2563443: lea    r12,[rsp+0x8]
    0x2563448: mov    rdi,r12
    0x256344b: call   1ee8480 <GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers>::Allocator()@plt>
    0x2563450: lea    rdi,[rsp+0x30]
    0x2563455: mov    rsi,r12
    0x2563458: call   1f69830 <std::__1::shared_ptr<GameEffects::Collections::AlliancePlayers> std::__1::shared_ptr<GameEffects::Collections::AlliancePlayers>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers>>(GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers> const&)@plt>
    0x256345d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2563462: xorps  xmm1,xmm1
    0x2563465: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x256346a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x256346f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2563474: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2563479: lea    rdi,[rsp+0x48]
    0x256347e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2563483: lea    rdi,[rsp+0x30]
    0x2563488: call   1f85700 <std::__1::shared_ptr<GameEffects::Collections::AlliancePlayers>::~shared_ptr()@plt>
    0x256348d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2563492: test   rdi,rdi
    0x2563495: je     2563503
    0x2563497: mov    rax,QWORD PTR [rdi]
    0x256349a: mov    rsi,r15
    0x256349d: call   QWORD PTR [rax]
    0x256349f: test   al,al
    0x25634a1: je     2563503
    0x25634a3: mov    rax,QWORD PTR [rsp+0x10]
    0x25634a8: mov    QWORD PTR [rsp+0x20],rax
    0x25634ad: mov    rax,QWORD PTR [rsp+0x18]
    0x25634b2: mov    QWORD PTR [rsp+0x28],rax
    0x25634b7: test   rax,rax
    0x25634ba: je     25634c5
    0x25634bc: lock add QWORD PTR [rax+0x8],0x1
    0x25634c5: mov    rdi,QWORD PTR [r15+0x8]
    0x25634c9: mov    rax,QWORD PTR [rdi]
    0x25634cc: call   QWORD PTR [rax+0x28]
    0x25634cf: lea    rsi,[rsp+0x20]
    0x25634d4: mov    rdi,r14
    0x25634d7: mov    edx,eax
    0x25634d9: call   1e542f0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x25634de: lea    rdi,[rsp+0x20]
    0x25634e3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25634e8: mov    rax,QWORD PTR [rsp+0x10]
    0x25634ed: mov    QWORD PTR [rbx],rax
    0x25634f0: mov    rax,QWORD PTR [rsp+0x18]
    0x25634f5: mov    QWORD PTR [rbx+0x8],rax
    0x25634f9: xorps  xmm0,xmm0
    0x25634fc: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2563501: jmp    2563509
    0x2563503: xorps  xmm0,xmm0
    0x2563506: movups XMMWORD PTR [rbx],xmm0
    0x2563509: lea    rdi,[rsp+0x8]
    0x256350e: call   1ef08c0 <GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers>::~Allocator()@plt>
    0x2563513: lea    rdi,[rsp+0x10]
    0x2563518: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256351d: mov    rax,rbx
    0x2563520: add    rsp,0x58
    0x2563524: pop    rbx
    0x2563525: pop    r12
    0x2563527: pop    r14
    0x2563529: pop    r15
    0x256352b: ret
    0x256352c: mov    rbx,rax
    0x256352f: lea    rdi,[rsp+0x20]
    0x2563534: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2563539: jmp    2563540
    0x256353b: jmp    256353d
    0x256353d: mov    rbx,rax
    0x2563540: lea    rdi,[rsp+0x8]
    0x2563545: call   1ef08c0 <GameEffects::Memory::Allocator<GameEffects::Collections::AlliancePlayers>::~Allocator()@plt>
    0x256354a: lea    rdi,[rsp+0x10]
    0x256354f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2563554: mov    rdi,rbx
    0x2563557: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25633e0";
}
// XP2 pending 0x2563560
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2563560: push   rbp
    0x2563561: push   r15
    0x2563563: push   r14
    0x2563565: push   r12
    0x2563567: push   rbx
    0x2563568: sub    rsp,0x10
    0x256356c: mov    r12d,edx
    0x256356f: mov    r14,rdi
    0x2563572: mov    rbx,QWORD PTR [rsi+0x10]
    0x2563576: mov    rbp,QWORD PTR [rsi+0x18]
    0x256357a: cmp    rbx,rbp
    0x256357d: je     25635ba
    0x256357f: sub    rbp,rbx
    0x2563582: add    rbx,0x8
    0x2563586: mov    r15,rsp
    0x2563589: nop    DWORD PTR [rax+0x0]
    0x2563590: cmp    DWORD PTR [rbx-0x8],r12d
    0x2563594: jne    25635b0
    0x2563596: mov    rdi,r15
    0x2563599: mov    rsi,rbx
    0x256359c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x25635a1: cmp    QWORD PTR [rsp],0x0
    0x25635a6: jne    25635c3
    0x25635a8: mov    rdi,r15
    0x25635ab: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25635b0: add    rbx,0x18
    0x25635b4: add    rbp,0xffffffffffffffe8
    0x25635b8: jne    2563590
    0x25635ba: xorps  xmm0,xmm0
    0x25635bd: movups XMMWORD PTR [r14],xmm0
    0x25635c1: jmp    25635e2
    0x25635c3: mov    rax,QWORD PTR [rsp]
    0x25635c7: mov    QWORD PTR [r14],rax
    0x25635ca: mov    rax,QWORD PTR [rsp+0x8]
    0x25635cf: mov    QWORD PTR [r14+0x8],rax
    0x25635d3: xorps  xmm0,xmm0
    0x25635d6: movaps XMMWORD PTR [rsp],xmm0
    0x25635da: mov    rdi,rsp
    0x25635dd: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25635e2: mov    rax,r14
    0x25635e5: add    rsp,0x10
    0x25635e9: pop    rbx
    0x25635ea: pop    r12
    0x25635ec: pop    r14
    0x25635ee: pop    r15
    0x25635f0: pop    rbp
    0x25635f1: ret
    */
    throw "TODO: reconstruct 0x2563560";
}
// XP2 pending 0x2563640
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AlliancePlayers>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2563640: sub    rsp,0x18
    0x2563644: mov    DWORD PTR [rsp+0x4],edx
    0x2563648: mov    rax,rsi
    0x256364b: mov    rcx,QWORD PTR [rdi+0x10]
    0x256364f: mov    rdx,QWORD PTR [rdi+0x18]
    0x2563653: cmp    rcx,rdx
    0x2563656: je     256367c
    0x2563658: nop    DWORD PTR [rax+rax*1+0x0]
    0x2563660: mov    rsi,QWORD PTR [rcx+0x10]
    0x2563664: test   rsi,rsi
    0x2563667: je     25636b7
    0x2563669: mov    rsi,QWORD PTR [rsi+0x8]
    0x256366d: cmp    rsi,0xffffffffffffffff
    0x2563671: je     25636b7
    0x2563673: add    rcx,0x18
    0x2563677: cmp    rdx,rcx
    0x256367a: jne    2563660
    0x256367c: mov    rcx,QWORD PTR [rdi+0x18]
    0x2563680: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2563684: jae    256370a
    0x256368a: mov    edx,DWORD PTR [rsp+0x4]
    0x256368e: mov    DWORD PTR [rcx],edx
    0x2563690: mov    rdx,QWORD PTR [rax]
    0x2563693: mov    QWORD PTR [rcx+0x8],rdx
    0x2563697: mov    rax,QWORD PTR [rax+0x8]
    0x256369b: mov    QWORD PTR [rcx+0x10],rax
    0x256369f: test   rax,rax
    0x25636a2: je     25636ad
    0x25636a4: lock add QWORD PTR [rax+0x10],0x1
    0x25636ad: add    QWORD PTR [rdi+0x18],0x18
    0x25636b2: add    rsp,0x18
    0x25636b6: ret
    0x25636b7: mov    edx,DWORD PTR [rsp+0x4]
    0x25636bb: mov    DWORD PTR [rcx],edx
    0x25636bd: mov    rdx,QWORD PTR [rax]
    0x25636c0: mov    QWORD PTR [rsp+0x8],rdx
    0x25636c5: mov    rax,QWORD PTR [rax+0x8]
    0x25636c9: mov    QWORD PTR [rsp+0x10],rax
    0x25636ce: test   rax,rax
    0x25636d1: je     25636dc
    0x25636d3: lock add QWORD PTR [rax+0x10],0x1
    0x25636dc: mov    rax,QWORD PTR [rcx+0x8]
    0x25636e0: mov    QWORD PTR [rsp+0x8],rax
    0x25636e5: mov    QWORD PTR [rcx+0x8],rdx
    0x25636e9: mov    rax,QWORD PTR [rsp+0x10]
    0x25636ee: mov    rdx,QWORD PTR [rcx+0x10]
    0x25636f2: mov    QWORD PTR [rsp+0x10],rdx
    0x25636f7: mov    QWORD PTR [rcx+0x10],rax
    0x25636fb: lea    rdi,[rsp+0x8]
    0x2563700: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2563705: add    rsp,0x18
    0x2563709: ret
    0x256370a: add    rdi,0x10
    0x256370e: lea    rsi,[rsp+0x4]
    0x2563713: mov    rdx,rax
    0x2563716: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x256371b: add    rsp,0x18
    0x256371f: ret
    */
    throw "TODO: reconstruct 0x2563640";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes>
// XP2 pending 0x2563b00
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes>::CollectionFactory() {
    /* XP2 assembly
    0x2563b00: push   r14
    0x2563b02: push   rbx
    0x2563b03: push   rax
    0x2563b04: mov    rbx,rdi
    0x2563b07: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x2563b0c: mov    rax,QWORD PTR [rip+0x15a9015]        # 3b0cb28 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes>+0x7cca0>
    0x2563b13: add    rax,0x10
    0x2563b17: mov    QWORD PTR [rbx],rax
    0x2563b1a: lea    rdi,[rip+0x8b0151]        # 2e13c72 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x21c2>
    0x2563b21: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2563b26: mov    DWORD PTR [rbx+0x8],eax
    0x2563b29: xorps  xmm0,xmm0
    0x2563b2c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2563b30: mov    QWORD PTR [rbx+0x20],0x0
    0x2563b38: add    rsp,0x8
    0x2563b3c: pop    rbx
    0x2563b3d: pop    r14
    0x2563b3f: ret
    0x2563b40: mov    r14,rax
    0x2563b43: mov    rdi,rbx
    0x2563b46: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x2563b4b: mov    rdi,r14
    0x2563b4e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2563b00";
}
// XP2 pending 0x2563c30
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes>::~CollectionFactory() {
    /* XP2 assembly
    0x2563c30: push   rbx
    0x2563c31: mov    rbx,rdi
    0x2563c34: mov    rax,QWORD PTR [rip+0x15a8eed]        # 3b0cb28 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes>+0x7cca0>
    0x2563c3b: add    rax,0x10
    0x2563c3f: mov    QWORD PTR [rbx],rax
    0x2563c42: lea    rdi,[rbx+0x10]
    0x2563c46: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x2563c4b: mov    rdi,rbx
    0x2563c4e: pop    rbx
    0x2563c4f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2563c30";
}
// XP2 pending 0x2563c60
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes>::~CollectionFactory() {
    /* XP2 assembly
    0x2563c60: push   rbx
    0x2563c61: mov    rbx,rdi
    0x2563c64: call   1f98620 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes>::~CollectionFactory()@plt>
    0x2563c69: mov    rdi,rbx
    0x2563c6c: pop    rbx
    0x2563c6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2563c60";
}
// XP2 pending 0x2563c80
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes>::GetTypeId() const {
    /* XP2 assembly
    0x2563c80: mov    eax,DWORD PTR [rdi+0x8]
    0x2563c83: ret
    */
    throw "TODO: reconstruct 0x2563c80";
}
// XP2 pending 0x2563c90
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes>::GetTypeName() const {
    /* XP2 assembly
    0x2563c90: lea    rax,[rip+0x8affdb]        # 2e13c72 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x21c2>
    0x2563c97: ret
    */
    throw "TODO: reconstruct 0x2563c90";
}
// XP2 pending 0x2563ca0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2563ca0: ret
    */
    throw "TODO: reconstruct 0x2563ca0";
}
// XP2 pending 0x2563cb0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2563cb0: push   r15
    0x2563cb2: push   r14
    0x2563cb4: push   r12
    0x2563cb6: push   rbx
    0x2563cb7: sub    rsp,0x58
    0x2563cbb: mov    r15,rdx
    0x2563cbe: mov    r14,rsi
    0x2563cc1: mov    rbx,rdi
    0x2563cc4: mov    rdi,QWORD PTR [r15+0x8]
    0x2563cc8: test   rdi,rdi
    0x2563ccb: je     2563d08
    0x2563ccd: mov    rax,QWORD PTR [rdi]
    0x2563cd0: call   QWORD PTR [rax+0x28]
    0x2563cd3: lea    rdi,[rsp+0x10]
    0x2563cd8: mov    rsi,r14
    0x2563cdb: mov    edx,eax
    0x2563cdd: call   1f46fa0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes>::GetExistingCollection(int) const@plt>
    0x2563ce2: cmp    QWORD PTR [rsp+0x10],0x0
    0x2563ce8: je     2563d13
    0x2563cea: mov    rax,QWORD PTR [rsp+0x10]
    0x2563cef: mov    QWORD PTR [rbx],rax
    0x2563cf2: mov    rax,QWORD PTR [rsp+0x18]
    0x2563cf7: mov    QWORD PTR [rbx+0x8],rax
    0x2563cfb: xorps  xmm0,xmm0
    0x2563cfe: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2563d03: jmp    2563de3
    0x2563d08: xorps  xmm0,xmm0
    0x2563d0b: movups XMMWORD PTR [rbx],xmm0
    0x2563d0e: jmp    2563ded
    0x2563d13: lea    r12,[rsp+0x8]
    0x2563d18: mov    rdi,r12
    0x2563d1b: call   1f60250 <GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes>::Allocator()@plt>
    0x2563d20: lea    rdi,[rsp+0x30]
    0x2563d25: mov    rsi,r12
    0x2563d28: call   1e3e660 <std::__1::shared_ptr<GameEffects::Collections::AllianceTradeRoutes> std::__1::shared_ptr<GameEffects::Collections::AllianceTradeRoutes>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes>>(GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes> const&)@plt>
    0x2563d2d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2563d32: xorps  xmm1,xmm1
    0x2563d35: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x2563d3a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x2563d3f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2563d44: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2563d49: lea    rdi,[rsp+0x48]
    0x2563d4e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2563d53: lea    rdi,[rsp+0x30]
    0x2563d58: call   1e403d0 <std::__1::shared_ptr<GameEffects::Collections::AllianceTradeRoutes>::~shared_ptr()@plt>
    0x2563d5d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2563d62: test   rdi,rdi
    0x2563d65: je     2563dd3
    0x2563d67: mov    rax,QWORD PTR [rdi]
    0x2563d6a: mov    rsi,r15
    0x2563d6d: call   QWORD PTR [rax]
    0x2563d6f: test   al,al
    0x2563d71: je     2563dd3
    0x2563d73: mov    rax,QWORD PTR [rsp+0x10]
    0x2563d78: mov    QWORD PTR [rsp+0x20],rax
    0x2563d7d: mov    rax,QWORD PTR [rsp+0x18]
    0x2563d82: mov    QWORD PTR [rsp+0x28],rax
    0x2563d87: test   rax,rax
    0x2563d8a: je     2563d95
    0x2563d8c: lock add QWORD PTR [rax+0x8],0x1
    0x2563d95: mov    rdi,QWORD PTR [r15+0x8]
    0x2563d99: mov    rax,QWORD PTR [rdi]
    0x2563d9c: call   QWORD PTR [rax+0x28]
    0x2563d9f: lea    rsi,[rsp+0x20]
    0x2563da4: mov    rdi,r14
    0x2563da7: mov    edx,eax
    0x2563da9: call   1e6b4c0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x2563dae: lea    rdi,[rsp+0x20]
    0x2563db3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2563db8: mov    rax,QWORD PTR [rsp+0x10]
    0x2563dbd: mov    QWORD PTR [rbx],rax
    0x2563dc0: mov    rax,QWORD PTR [rsp+0x18]
    0x2563dc5: mov    QWORD PTR [rbx+0x8],rax
    0x2563dc9: xorps  xmm0,xmm0
    0x2563dcc: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2563dd1: jmp    2563dd9
    0x2563dd3: xorps  xmm0,xmm0
    0x2563dd6: movups XMMWORD PTR [rbx],xmm0
    0x2563dd9: lea    rdi,[rsp+0x8]
    0x2563dde: call   1e55080 <GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes>::~Allocator()@plt>
    0x2563de3: lea    rdi,[rsp+0x10]
    0x2563de8: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2563ded: mov    rax,rbx
    0x2563df0: add    rsp,0x58
    0x2563df4: pop    rbx
    0x2563df5: pop    r12
    0x2563df7: pop    r14
    0x2563df9: pop    r15
    0x2563dfb: ret
    0x2563dfc: mov    rbx,rax
    0x2563dff: lea    rdi,[rsp+0x20]
    0x2563e04: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2563e09: jmp    2563e10
    0x2563e0b: jmp    2563e0d
    0x2563e0d: mov    rbx,rax
    0x2563e10: lea    rdi,[rsp+0x8]
    0x2563e15: call   1e55080 <GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTradeRoutes>::~Allocator()@plt>
    0x2563e1a: lea    rdi,[rsp+0x10]
    0x2563e1f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2563e24: mov    rdi,rbx
    0x2563e27: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2563cb0";
}
// XP2 pending 0x2563e30
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2563e30: push   rbp
    0x2563e31: push   r15
    0x2563e33: push   r14
    0x2563e35: push   r12
    0x2563e37: push   rbx
    0x2563e38: sub    rsp,0x10
    0x2563e3c: mov    r12d,edx
    0x2563e3f: mov    r14,rdi
    0x2563e42: mov    rbx,QWORD PTR [rsi+0x10]
    0x2563e46: mov    rbp,QWORD PTR [rsi+0x18]
    0x2563e4a: cmp    rbx,rbp
    0x2563e4d: je     2563e8a
    0x2563e4f: sub    rbp,rbx
    0x2563e52: add    rbx,0x8
    0x2563e56: mov    r15,rsp
    0x2563e59: nop    DWORD PTR [rax+0x0]
    0x2563e60: cmp    DWORD PTR [rbx-0x8],r12d
    0x2563e64: jne    2563e80
    0x2563e66: mov    rdi,r15
    0x2563e69: mov    rsi,rbx
    0x2563e6c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2563e71: cmp    QWORD PTR [rsp],0x0
    0x2563e76: jne    2563e93
    0x2563e78: mov    rdi,r15
    0x2563e7b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2563e80: add    rbx,0x18
    0x2563e84: add    rbp,0xffffffffffffffe8
    0x2563e88: jne    2563e60
    0x2563e8a: xorps  xmm0,xmm0
    0x2563e8d: movups XMMWORD PTR [r14],xmm0
    0x2563e91: jmp    2563eb2
    0x2563e93: mov    rax,QWORD PTR [rsp]
    0x2563e97: mov    QWORD PTR [r14],rax
    0x2563e9a: mov    rax,QWORD PTR [rsp+0x8]
    0x2563e9f: mov    QWORD PTR [r14+0x8],rax
    0x2563ea3: xorps  xmm0,xmm0
    0x2563ea6: movaps XMMWORD PTR [rsp],xmm0
    0x2563eaa: mov    rdi,rsp
    0x2563ead: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2563eb2: mov    rax,r14
    0x2563eb5: add    rsp,0x10
    0x2563eb9: pop    rbx
    0x2563eba: pop    r12
    0x2563ebc: pop    r14
    0x2563ebe: pop    r15
    0x2563ec0: pop    rbp
    0x2563ec1: ret
    */
    throw "TODO: reconstruct 0x2563e30";
}
// XP2 pending 0x2563f10
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2563f10: sub    rsp,0x18
    0x2563f14: mov    DWORD PTR [rsp+0x4],edx
    0x2563f18: mov    rax,rsi
    0x2563f1b: mov    rcx,QWORD PTR [rdi+0x10]
    0x2563f1f: mov    rdx,QWORD PTR [rdi+0x18]
    0x2563f23: cmp    rcx,rdx
    0x2563f26: je     2563f4c
    0x2563f28: nop    DWORD PTR [rax+rax*1+0x0]
    0x2563f30: mov    rsi,QWORD PTR [rcx+0x10]
    0x2563f34: test   rsi,rsi
    0x2563f37: je     2563f87
    0x2563f39: mov    rsi,QWORD PTR [rsi+0x8]
    0x2563f3d: cmp    rsi,0xffffffffffffffff
    0x2563f41: je     2563f87
    0x2563f43: add    rcx,0x18
    0x2563f47: cmp    rdx,rcx
    0x2563f4a: jne    2563f30
    0x2563f4c: mov    rcx,QWORD PTR [rdi+0x18]
    0x2563f50: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2563f54: jae    2563fda
    0x2563f5a: mov    edx,DWORD PTR [rsp+0x4]
    0x2563f5e: mov    DWORD PTR [rcx],edx
    0x2563f60: mov    rdx,QWORD PTR [rax]
    0x2563f63: mov    QWORD PTR [rcx+0x8],rdx
    0x2563f67: mov    rax,QWORD PTR [rax+0x8]
    0x2563f6b: mov    QWORD PTR [rcx+0x10],rax
    0x2563f6f: test   rax,rax
    0x2563f72: je     2563f7d
    0x2563f74: lock add QWORD PTR [rax+0x10],0x1
    0x2563f7d: add    QWORD PTR [rdi+0x18],0x18
    0x2563f82: add    rsp,0x18
    0x2563f86: ret
    0x2563f87: mov    edx,DWORD PTR [rsp+0x4]
    0x2563f8b: mov    DWORD PTR [rcx],edx
    0x2563f8d: mov    rdx,QWORD PTR [rax]
    0x2563f90: mov    QWORD PTR [rsp+0x8],rdx
    0x2563f95: mov    rax,QWORD PTR [rax+0x8]
    0x2563f99: mov    QWORD PTR [rsp+0x10],rax
    0x2563f9e: test   rax,rax
    0x2563fa1: je     2563fac
    0x2563fa3: lock add QWORD PTR [rax+0x10],0x1
    0x2563fac: mov    rax,QWORD PTR [rcx+0x8]
    0x2563fb0: mov    QWORD PTR [rsp+0x8],rax
    0x2563fb5: mov    QWORD PTR [rcx+0x8],rdx
    0x2563fb9: mov    rax,QWORD PTR [rsp+0x10]
    0x2563fbe: mov    rdx,QWORD PTR [rcx+0x10]
    0x2563fc2: mov    QWORD PTR [rsp+0x10],rdx
    0x2563fc7: mov    QWORD PTR [rcx+0x10],rax
    0x2563fcb: lea    rdi,[rsp+0x8]
    0x2563fd0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2563fd5: add    rsp,0x18
    0x2563fd9: ret
    0x2563fda: add    rdi,0x10
    0x2563fde: lea    rsi,[rsp+0x4]
    0x2563fe3: mov    rdx,rax
    0x2563fe6: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x2563feb: add    rsp,0x18
    0x2563fef: ret
    */
    throw "TODO: reconstruct 0x2563f10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits>
// XP2 pending 0x2564660
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits>::CollectionFactory() {
    /* XP2 assembly
    0x2564660: push   r14
    0x2564662: push   rbx
    0x2564663: push   rax
    0x2564664: mov    rbx,rdi
    0x2564667: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x256466c: mov    rax,QWORD PTR [rip+0x15a3b75]        # 3b081e8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits>+0x782a0>
    0x2564673: add    rax,0x10
    0x2564677: mov    QWORD PTR [rbx],rax
    0x256467a: lea    rdi,[rip+0x8af5cf]        # 2e13c50 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x21a0>
    0x2564681: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2564686: mov    DWORD PTR [rbx+0x8],eax
    0x2564689: xorps  xmm0,xmm0
    0x256468c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2564690: mov    QWORD PTR [rbx+0x20],0x0
    0x2564698: add    rsp,0x8
    0x256469c: pop    rbx
    0x256469d: pop    r14
    0x256469f: ret
    0x25646a0: mov    r14,rax
    0x25646a3: mov    rdi,rbx
    0x25646a6: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x25646ab: mov    rdi,r14
    0x25646ae: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2564660";
}
// XP2 pending 0x2564790
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits>::~CollectionFactory() {
    /* XP2 assembly
    0x2564790: push   rbx
    0x2564791: mov    rbx,rdi
    0x2564794: mov    rax,QWORD PTR [rip+0x15a3a4d]        # 3b081e8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits>+0x782a0>
    0x256479b: add    rax,0x10
    0x256479f: mov    QWORD PTR [rbx],rax
    0x25647a2: lea    rdi,[rbx+0x10]
    0x25647a6: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x25647ab: mov    rdi,rbx
    0x25647ae: pop    rbx
    0x25647af: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2564790";
}
// XP2 pending 0x25647c0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits>::~CollectionFactory() {
    /* XP2 assembly
    0x25647c0: push   rbx
    0x25647c1: mov    rbx,rdi
    0x25647c4: call   1f0af30 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits>::~CollectionFactory()@plt>
    0x25647c9: mov    rdi,rbx
    0x25647cc: pop    rbx
    0x25647cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25647c0";
}
// XP2 pending 0x25647e0
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits>::GetTypeId() const {
    /* XP2 assembly
    0x25647e0: mov    eax,DWORD PTR [rdi+0x8]
    0x25647e3: ret
    */
    throw "TODO: reconstruct 0x25647e0";
}
// XP2 pending 0x25647f0
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits>::GetTypeName() const {
    /* XP2 assembly
    0x25647f0: lea    rax,[rip+0x8af459]        # 2e13c50 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x21a0>
    0x25647f7: ret
    */
    throw "TODO: reconstruct 0x25647f0";
}
// XP2 pending 0x2564800
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2564800: ret
    */
    throw "TODO: reconstruct 0x2564800";
}
// XP2 pending 0x2564810
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2564810: push   r15
    0x2564812: push   r14
    0x2564814: push   r12
    0x2564816: push   rbx
    0x2564817: sub    rsp,0x58
    0x256481b: mov    r15,rdx
    0x256481e: mov    r14,rsi
    0x2564821: mov    rbx,rdi
    0x2564824: mov    rdi,QWORD PTR [r15+0x8]
    0x2564828: test   rdi,rdi
    0x256482b: je     2564868
    0x256482d: mov    rax,QWORD PTR [rdi]
    0x2564830: call   QWORD PTR [rax+0x28]
    0x2564833: lea    rdi,[rsp+0x10]
    0x2564838: mov    rsi,r14
    0x256483b: mov    edx,eax
    0x256483d: call   1e182f0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits>::GetExistingCollection(int) const@plt>
    0x2564842: cmp    QWORD PTR [rsp+0x10],0x0
    0x2564848: je     2564873
    0x256484a: mov    rax,QWORD PTR [rsp+0x10]
    0x256484f: mov    QWORD PTR [rbx],rax
    0x2564852: mov    rax,QWORD PTR [rsp+0x18]
    0x2564857: mov    QWORD PTR [rbx+0x8],rax
    0x256485b: xorps  xmm0,xmm0
    0x256485e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2564863: jmp    2564943
    0x2564868: xorps  xmm0,xmm0
    0x256486b: movups XMMWORD PTR [rbx],xmm0
    0x256486e: jmp    256494d
    0x2564873: lea    r12,[rsp+0x8]
    0x2564878: mov    rdi,r12
    0x256487b: call   1f517a0 <GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits>::Allocator()@plt>
    0x2564880: lea    rdi,[rsp+0x30]
    0x2564885: mov    rsi,r12
    0x2564888: call   1f9afd0 <std::__1::shared_ptr<GameEffects::Collections::AllianceTrainedUnits> std::__1::shared_ptr<GameEffects::Collections::AllianceTrainedUnits>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits>>(GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits> const&)@plt>
    0x256488d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2564892: xorps  xmm1,xmm1
    0x2564895: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x256489a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x256489f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x25648a4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25648a9: lea    rdi,[rsp+0x48]
    0x25648ae: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25648b3: lea    rdi,[rsp+0x30]
    0x25648b8: call   1ef0c70 <std::__1::shared_ptr<GameEffects::Collections::AllianceTrainedUnits>::~shared_ptr()@plt>
    0x25648bd: mov    rdi,QWORD PTR [rsp+0x10]
    0x25648c2: test   rdi,rdi
    0x25648c5: je     2564933
    0x25648c7: mov    rax,QWORD PTR [rdi]
    0x25648ca: mov    rsi,r15
    0x25648cd: call   QWORD PTR [rax]
    0x25648cf: test   al,al
    0x25648d1: je     2564933
    0x25648d3: mov    rax,QWORD PTR [rsp+0x10]
    0x25648d8: mov    QWORD PTR [rsp+0x20],rax
    0x25648dd: mov    rax,QWORD PTR [rsp+0x18]
    0x25648e2: mov    QWORD PTR [rsp+0x28],rax
    0x25648e7: test   rax,rax
    0x25648ea: je     25648f5
    0x25648ec: lock add QWORD PTR [rax+0x8],0x1
    0x25648f5: mov    rdi,QWORD PTR [r15+0x8]
    0x25648f9: mov    rax,QWORD PTR [rdi]
    0x25648fc: call   QWORD PTR [rax+0x28]
    0x25648ff: lea    rsi,[rsp+0x20]
    0x2564904: mov    rdi,r14
    0x2564907: mov    edx,eax
    0x2564909: call   1e4e560 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x256490e: lea    rdi,[rsp+0x20]
    0x2564913: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2564918: mov    rax,QWORD PTR [rsp+0x10]
    0x256491d: mov    QWORD PTR [rbx],rax
    0x2564920: mov    rax,QWORD PTR [rsp+0x18]
    0x2564925: mov    QWORD PTR [rbx+0x8],rax
    0x2564929: xorps  xmm0,xmm0
    0x256492c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2564931: jmp    2564939
    0x2564933: xorps  xmm0,xmm0
    0x2564936: movups XMMWORD PTR [rbx],xmm0
    0x2564939: lea    rdi,[rsp+0x8]
    0x256493e: call   1ee97a0 <GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits>::~Allocator()@plt>
    0x2564943: lea    rdi,[rsp+0x10]
    0x2564948: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256494d: mov    rax,rbx
    0x2564950: add    rsp,0x58
    0x2564954: pop    rbx
    0x2564955: pop    r12
    0x2564957: pop    r14
    0x2564959: pop    r15
    0x256495b: ret
    0x256495c: mov    rbx,rax
    0x256495f: lea    rdi,[rsp+0x20]
    0x2564964: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2564969: jmp    2564970
    0x256496b: jmp    256496d
    0x256496d: mov    rbx,rax
    0x2564970: lea    rdi,[rsp+0x8]
    0x2564975: call   1ee97a0 <GameEffects::Memory::Allocator<GameEffects::Collections::AllianceTrainedUnits>::~Allocator()@plt>
    0x256497a: lea    rdi,[rsp+0x10]
    0x256497f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2564984: mov    rdi,rbx
    0x2564987: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2564810";
}
// XP2 pending 0x2564990
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2564990: push   rbp
    0x2564991: push   r15
    0x2564993: push   r14
    0x2564995: push   r12
    0x2564997: push   rbx
    0x2564998: sub    rsp,0x10
    0x256499c: mov    r12d,edx
    0x256499f: mov    r14,rdi
    0x25649a2: mov    rbx,QWORD PTR [rsi+0x10]
    0x25649a6: mov    rbp,QWORD PTR [rsi+0x18]
    0x25649aa: cmp    rbx,rbp
    0x25649ad: je     25649ea
    0x25649af: sub    rbp,rbx
    0x25649b2: add    rbx,0x8
    0x25649b6: mov    r15,rsp
    0x25649b9: nop    DWORD PTR [rax+0x0]
    0x25649c0: cmp    DWORD PTR [rbx-0x8],r12d
    0x25649c4: jne    25649e0
    0x25649c6: mov    rdi,r15
    0x25649c9: mov    rsi,rbx
    0x25649cc: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x25649d1: cmp    QWORD PTR [rsp],0x0
    0x25649d6: jne    25649f3
    0x25649d8: mov    rdi,r15
    0x25649db: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25649e0: add    rbx,0x18
    0x25649e4: add    rbp,0xffffffffffffffe8
    0x25649e8: jne    25649c0
    0x25649ea: xorps  xmm0,xmm0
    0x25649ed: movups XMMWORD PTR [r14],xmm0
    0x25649f1: jmp    2564a12
    0x25649f3: mov    rax,QWORD PTR [rsp]
    0x25649f7: mov    QWORD PTR [r14],rax
    0x25649fa: mov    rax,QWORD PTR [rsp+0x8]
    0x25649ff: mov    QWORD PTR [r14+0x8],rax
    0x2564a03: xorps  xmm0,xmm0
    0x2564a06: movaps XMMWORD PTR [rsp],xmm0
    0x2564a0a: mov    rdi,rsp
    0x2564a0d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2564a12: mov    rax,r14
    0x2564a15: add    rsp,0x10
    0x2564a19: pop    rbx
    0x2564a1a: pop    r12
    0x2564a1c: pop    r14
    0x2564a1e: pop    r15
    0x2564a20: pop    rbp
    0x2564a21: ret
    */
    throw "TODO: reconstruct 0x2564990";
}
// XP2 pending 0x2564a70
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTrainedUnits>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2564a70: sub    rsp,0x18
    0x2564a74: mov    DWORD PTR [rsp+0x4],edx
    0x2564a78: mov    rax,rsi
    0x2564a7b: mov    rcx,QWORD PTR [rdi+0x10]
    0x2564a7f: mov    rdx,QWORD PTR [rdi+0x18]
    0x2564a83: cmp    rcx,rdx
    0x2564a86: je     2564aac
    0x2564a88: nop    DWORD PTR [rax+rax*1+0x0]
    0x2564a90: mov    rsi,QWORD PTR [rcx+0x10]
    0x2564a94: test   rsi,rsi
    0x2564a97: je     2564ae7
    0x2564a99: mov    rsi,QWORD PTR [rsi+0x8]
    0x2564a9d: cmp    rsi,0xffffffffffffffff
    0x2564aa1: je     2564ae7
    0x2564aa3: add    rcx,0x18
    0x2564aa7: cmp    rdx,rcx
    0x2564aaa: jne    2564a90
    0x2564aac: mov    rcx,QWORD PTR [rdi+0x18]
    0x2564ab0: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2564ab4: jae    2564b3a
    0x2564aba: mov    edx,DWORD PTR [rsp+0x4]
    0x2564abe: mov    DWORD PTR [rcx],edx
    0x2564ac0: mov    rdx,QWORD PTR [rax]
    0x2564ac3: mov    QWORD PTR [rcx+0x8],rdx
    0x2564ac7: mov    rax,QWORD PTR [rax+0x8]
    0x2564acb: mov    QWORD PTR [rcx+0x10],rax
    0x2564acf: test   rax,rax
    0x2564ad2: je     2564add
    0x2564ad4: lock add QWORD PTR [rax+0x10],0x1
    0x2564add: add    QWORD PTR [rdi+0x18],0x18
    0x2564ae2: add    rsp,0x18
    0x2564ae6: ret
    0x2564ae7: mov    edx,DWORD PTR [rsp+0x4]
    0x2564aeb: mov    DWORD PTR [rcx],edx
    0x2564aed: mov    rdx,QWORD PTR [rax]
    0x2564af0: mov    QWORD PTR [rsp+0x8],rdx
    0x2564af5: mov    rax,QWORD PTR [rax+0x8]
    0x2564af9: mov    QWORD PTR [rsp+0x10],rax
    0x2564afe: test   rax,rax
    0x2564b01: je     2564b0c
    0x2564b03: lock add QWORD PTR [rax+0x10],0x1
    0x2564b0c: mov    rax,QWORD PTR [rcx+0x8]
    0x2564b10: mov    QWORD PTR [rsp+0x8],rax
    0x2564b15: mov    QWORD PTR [rcx+0x8],rdx
    0x2564b19: mov    rax,QWORD PTR [rsp+0x10]
    0x2564b1e: mov    rdx,QWORD PTR [rcx+0x10]
    0x2564b22: mov    QWORD PTR [rsp+0x10],rdx
    0x2564b27: mov    QWORD PTR [rcx+0x10],rax
    0x2564b2b: lea    rdi,[rsp+0x8]
    0x2564b30: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2564b35: add    rsp,0x18
    0x2564b39: ret
    0x2564b3a: add    rdi,0x10
    0x2564b3e: lea    rsi,[rsp+0x4]
    0x2564b43: mov    rdx,rax
    0x2564b46: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x2564b4b: add    rsp,0x18
    0x2564b4f: ret
    */
    throw "TODO: reconstruct 0x2564a70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits>
// XP2 pending 0x2565000
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits>::CollectionFactory() {
    /* XP2 assembly
    0x2565000: push   r14
    0x2565002: push   rbx
    0x2565003: push   rax
    0x2565004: mov    rbx,rdi
    0x2565007: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x256500c: mov    rax,QWORD PTR [rip+0x15b2d5d]        # 3b17d70 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits>+0x87cb8>
    0x2565013: add    rax,0x10
    0x2565017: mov    QWORD PTR [rbx],rax
    0x256501a: lea    rdi,[rip+0x8aec71]        # 2e13c92 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x21e2>
    0x2565021: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2565026: mov    DWORD PTR [rbx+0x8],eax
    0x2565029: xorps  xmm0,xmm0
    0x256502c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2565030: mov    QWORD PTR [rbx+0x20],0x0
    0x2565038: add    rsp,0x8
    0x256503c: pop    rbx
    0x256503d: pop    r14
    0x256503f: ret
    0x2565040: mov    r14,rax
    0x2565043: mov    rdi,rbx
    0x2565046: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x256504b: mov    rdi,r14
    0x256504e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2565000";
}
// XP2 pending 0x2565130
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits>::~CollectionFactory() {
    /* XP2 assembly
    0x2565130: push   rbx
    0x2565131: mov    rbx,rdi
    0x2565134: mov    rax,QWORD PTR [rip+0x15b2c35]        # 3b17d70 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits>+0x87cb8>
    0x256513b: add    rax,0x10
    0x256513f: mov    QWORD PTR [rbx],rax
    0x2565142: lea    rdi,[rbx+0x10]
    0x2565146: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x256514b: mov    rdi,rbx
    0x256514e: pop    rbx
    0x256514f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2565130";
}
// XP2 pending 0x2565160
GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits>::~CollectionFactory() {
    /* XP2 assembly
    0x2565160: push   rbx
    0x2565161: mov    rbx,rdi
    0x2565164: call   1ec64e0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits>::~CollectionFactory()@plt>
    0x2565169: mov    rdi,rbx
    0x256516c: pop    rbx
    0x256516d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2565160";
}
// XP2 pending 0x2565180
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits>::GetTypeId() const {
    /* XP2 assembly
    0x2565180: mov    eax,DWORD PTR [rdi+0x8]
    0x2565183: ret
    */
    throw "TODO: reconstruct 0x2565180";
}
// XP2 pending 0x2565190
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits>::GetTypeName() const {
    /* XP2 assembly
    0x2565190: lea    rax,[rip+0x8aeafb]        # 2e13c92 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x21e2>
    0x2565197: ret
    */
    throw "TODO: reconstruct 0x2565190";
}
// XP2 pending 0x25651a0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25651a0: ret
    */
    throw "TODO: reconstruct 0x25651a0";
}
// XP2 pending 0x25651b0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x25651b0: push   r15
    0x25651b2: push   r14
    0x25651b4: push   r12
    0x25651b6: push   rbx
    0x25651b7: sub    rsp,0x58
    0x25651bb: mov    r15,rdx
    0x25651be: mov    r14,rsi
    0x25651c1: mov    rbx,rdi
    0x25651c4: mov    rdi,QWORD PTR [r15+0x8]
    0x25651c8: test   rdi,rdi
    0x25651cb: je     2565208
    0x25651cd: mov    rax,QWORD PTR [rdi]
    0x25651d0: call   QWORD PTR [rax+0x28]
    0x25651d3: lea    rdi,[rsp+0x10]
    0x25651d8: mov    rsi,r14
    0x25651db: mov    edx,eax
    0x25651dd: call   1f96e60 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits>::GetExistingCollection(int) const@plt>
    0x25651e2: cmp    QWORD PTR [rsp+0x10],0x0
    0x25651e8: je     2565213
    0x25651ea: mov    rax,QWORD PTR [rsp+0x10]
    0x25651ef: mov    QWORD PTR [rbx],rax
    0x25651f2: mov    rax,QWORD PTR [rsp+0x18]
    0x25651f7: mov    QWORD PTR [rbx+0x8],rax
    0x25651fb: xorps  xmm0,xmm0
    0x25651fe: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2565203: jmp    25652e3
    0x2565208: xorps  xmm0,xmm0
    0x256520b: movups XMMWORD PTR [rbx],xmm0
    0x256520e: jmp    25652ed
    0x2565213: lea    r12,[rsp+0x8]
    0x2565218: mov    rdi,r12
    0x256521b: call   1f7ad30 <GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits>::Allocator()@plt>
    0x2565220: lea    rdi,[rsp+0x30]
    0x2565225: mov    rsi,r12
    0x2565228: call   1e4a610 <std::__1::shared_ptr<GameEffects::Collections::AllianceUnits> std::__1::shared_ptr<GameEffects::Collections::AllianceUnits>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits>>(GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits> const&)@plt>
    0x256522d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2565232: xorps  xmm1,xmm1
    0x2565235: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x256523a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x256523f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2565244: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2565249: lea    rdi,[rsp+0x48]
    0x256524e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2565253: lea    rdi,[rsp+0x30]
    0x2565258: call   1f64130 <std::__1::shared_ptr<GameEffects::Collections::AllianceUnits>::~shared_ptr()@plt>
    0x256525d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2565262: test   rdi,rdi
    0x2565265: je     25652d3
    0x2565267: mov    rax,QWORD PTR [rdi]
    0x256526a: mov    rsi,r15
    0x256526d: call   QWORD PTR [rax]
    0x256526f: test   al,al
    0x2565271: je     25652d3
    0x2565273: mov    rax,QWORD PTR [rsp+0x10]
    0x2565278: mov    QWORD PTR [rsp+0x20],rax
    0x256527d: mov    rax,QWORD PTR [rsp+0x18]
    0x2565282: mov    QWORD PTR [rsp+0x28],rax
    0x2565287: test   rax,rax
    0x256528a: je     2565295
    0x256528c: lock add QWORD PTR [rax+0x8],0x1
    0x2565295: mov    rdi,QWORD PTR [r15+0x8]
    0x2565299: mov    rax,QWORD PTR [rdi]
    0x256529c: call   QWORD PTR [rax+0x28]
    0x256529f: lea    rsi,[rsp+0x20]
    0x25652a4: mov    rdi,r14
    0x25652a7: mov    edx,eax
    0x25652a9: call   1f24f30 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x25652ae: lea    rdi,[rsp+0x20]
    0x25652b3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25652b8: mov    rax,QWORD PTR [rsp+0x10]
    0x25652bd: mov    QWORD PTR [rbx],rax
    0x25652c0: mov    rax,QWORD PTR [rsp+0x18]
    0x25652c5: mov    QWORD PTR [rbx+0x8],rax
    0x25652c9: xorps  xmm0,xmm0
    0x25652cc: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25652d1: jmp    25652d9
    0x25652d3: xorps  xmm0,xmm0
    0x25652d6: movups XMMWORD PTR [rbx],xmm0
    0x25652d9: lea    rdi,[rsp+0x8]
    0x25652de: call   1e194f0 <GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits>::~Allocator()@plt>
    0x25652e3: lea    rdi,[rsp+0x10]
    0x25652e8: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25652ed: mov    rax,rbx
    0x25652f0: add    rsp,0x58
    0x25652f4: pop    rbx
    0x25652f5: pop    r12
    0x25652f7: pop    r14
    0x25652f9: pop    r15
    0x25652fb: ret
    0x25652fc: mov    rbx,rax
    0x25652ff: lea    rdi,[rsp+0x20]
    0x2565304: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2565309: jmp    2565310
    0x256530b: jmp    256530d
    0x256530d: mov    rbx,rax
    0x2565310: lea    rdi,[rsp+0x8]
    0x2565315: call   1e194f0 <GameEffects::Memory::Allocator<GameEffects::Collections::AllianceUnits>::~Allocator()@plt>
    0x256531a: lea    rdi,[rsp+0x10]
    0x256531f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2565324: mov    rdi,rbx
    0x2565327: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25651b0";
}
// XP2 pending 0x2565330
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2565330: push   rbp
    0x2565331: push   r15
    0x2565333: push   r14
    0x2565335: push   r12
    0x2565337: push   rbx
    0x2565338: sub    rsp,0x10
    0x256533c: mov    r12d,edx
    0x256533f: mov    r14,rdi
    0x2565342: mov    rbx,QWORD PTR [rsi+0x10]
    0x2565346: mov    rbp,QWORD PTR [rsi+0x18]
    0x256534a: cmp    rbx,rbp
    0x256534d: je     256538a
    0x256534f: sub    rbp,rbx
    0x2565352: add    rbx,0x8
    0x2565356: mov    r15,rsp
    0x2565359: nop    DWORD PTR [rax+0x0]
    0x2565360: cmp    DWORD PTR [rbx-0x8],r12d
    0x2565364: jne    2565380
    0x2565366: mov    rdi,r15
    0x2565369: mov    rsi,rbx
    0x256536c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2565371: cmp    QWORD PTR [rsp],0x0
    0x2565376: jne    2565393
    0x2565378: mov    rdi,r15
    0x256537b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2565380: add    rbx,0x18
    0x2565384: add    rbp,0xffffffffffffffe8
    0x2565388: jne    2565360
    0x256538a: xorps  xmm0,xmm0
    0x256538d: movups XMMWORD PTR [r14],xmm0
    0x2565391: jmp    25653b2
    0x2565393: mov    rax,QWORD PTR [rsp]
    0x2565397: mov    QWORD PTR [r14],rax
    0x256539a: mov    rax,QWORD PTR [rsp+0x8]
    0x256539f: mov    QWORD PTR [r14+0x8],rax
    0x25653a3: xorps  xmm0,xmm0
    0x25653a6: movaps XMMWORD PTR [rsp],xmm0
    0x25653aa: mov    rdi,rsp
    0x25653ad: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25653b2: mov    rax,r14
    0x25653b5: add    rsp,0x10
    0x25653b9: pop    rbx
    0x25653ba: pop    r12
    0x25653bc: pop    r14
    0x25653be: pop    r15
    0x25653c0: pop    rbp
    0x25653c1: ret
    */
    throw "TODO: reconstruct 0x2565330";
}
// XP2 pending 0x2565410
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceUnits>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2565410: sub    rsp,0x18
    0x2565414: mov    DWORD PTR [rsp+0x4],edx
    0x2565418: mov    rax,rsi
    0x256541b: mov    rcx,QWORD PTR [rdi+0x10]
    0x256541f: mov    rdx,QWORD PTR [rdi+0x18]
    0x2565423: cmp    rcx,rdx
    0x2565426: je     256544c
    0x2565428: nop    DWORD PTR [rax+rax*1+0x0]
    0x2565430: mov    rsi,QWORD PTR [rcx+0x10]
    0x2565434: test   rsi,rsi
    0x2565437: je     2565487
    0x2565439: mov    rsi,QWORD PTR [rsi+0x8]
    0x256543d: cmp    rsi,0xffffffffffffffff
    0x2565441: je     2565487
    0x2565443: add    rcx,0x18
    0x2565447: cmp    rdx,rcx
    0x256544a: jne    2565430
    0x256544c: mov    rcx,QWORD PTR [rdi+0x18]
    0x2565450: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2565454: jae    25654da
    0x256545a: mov    edx,DWORD PTR [rsp+0x4]
    0x256545e: mov    DWORD PTR [rcx],edx
    0x2565460: mov    rdx,QWORD PTR [rax]
    0x2565463: mov    QWORD PTR [rcx+0x8],rdx
    0x2565467: mov    rax,QWORD PTR [rax+0x8]
    0x256546b: mov    QWORD PTR [rcx+0x10],rax
    0x256546f: test   rax,rax
    0x2565472: je     256547d
    0x2565474: lock add QWORD PTR [rax+0x10],0x1
    0x256547d: add    QWORD PTR [rdi+0x18],0x18
    0x2565482: add    rsp,0x18
    0x2565486: ret
    0x2565487: mov    edx,DWORD PTR [rsp+0x4]
    0x256548b: mov    DWORD PTR [rcx],edx
    0x256548d: mov    rdx,QWORD PTR [rax]
    0x2565490: mov    QWORD PTR [rsp+0x8],rdx
    0x2565495: mov    rax,QWORD PTR [rax+0x8]
    0x2565499: mov    QWORD PTR [rsp+0x10],rax
    0x256549e: test   rax,rax
    0x25654a1: je     25654ac
    0x25654a3: lock add QWORD PTR [rax+0x10],0x1
    0x25654ac: mov    rax,QWORD PTR [rcx+0x8]
    0x25654b0: mov    QWORD PTR [rsp+0x8],rax
    0x25654b5: mov    QWORD PTR [rcx+0x8],rdx
    0x25654b9: mov    rax,QWORD PTR [rsp+0x10]
    0x25654be: mov    rdx,QWORD PTR [rcx+0x10]
    0x25654c2: mov    QWORD PTR [rsp+0x10],rdx
    0x25654c7: mov    QWORD PTR [rcx+0x10],rax
    0x25654cb: lea    rdi,[rsp+0x8]
    0x25654d0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x25654d5: add    rsp,0x18
    0x25654d9: ret
    0x25654da: add    rdi,0x10
    0x25654de: lea    rsi,[rsp+0x4]
    0x25654e3: mov    rdx,rax
    0x25654e6: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x25654eb: add    rsp,0x18
    0x25654ef: ret
    */
    throw "TODO: reconstruct 0x2565410";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts>
// XP2 pending 0x25658d0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts>::CollectionFactory() {
    /* XP2 assembly
    0x25658d0: push   r14
    0x25658d2: push   rbx
    0x25658d3: push   rax
    0x25658d4: mov    rbx,rdi
    0x25658d7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x25658dc: mov    rax,QWORD PTR [rip+0x15a5b35]        # 3b0b418 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts>+0x7b2b0>
    0x25658e3: add    rax,0x10
    0x25658e7: mov    QWORD PTR [rbx],rax
    0x25658ea: lea    rdi,[rip+0x8ae3bb]        # 2e13cac <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x21fc>
    0x25658f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25658f6: mov    DWORD PTR [rbx+0x8],eax
    0x25658f9: xorps  xmm0,xmm0
    0x25658fc: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2565900: mov    QWORD PTR [rbx+0x20],0x0
    0x2565908: add    rsp,0x8
    0x256590c: pop    rbx
    0x256590d: pop    r14
    0x256590f: ret
    0x2565910: mov    r14,rax
    0x2565913: mov    rdi,rbx
    0x2565916: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x256591b: mov    rdi,r14
    0x256591e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25658d0";
}
// XP2 pending 0x2565a00
GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts>::~CollectionFactory() {
    /* XP2 assembly
    0x2565a00: push   rbx
    0x2565a01: mov    rbx,rdi
    0x2565a04: mov    rax,QWORD PTR [rip+0x15a5a0d]        # 3b0b418 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts>+0x7b2b0>
    0x2565a0b: add    rax,0x10
    0x2565a0f: mov    QWORD PTR [rbx],rax
    0x2565a12: lea    rdi,[rbx+0x10]
    0x2565a16: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x2565a1b: mov    rdi,rbx
    0x2565a1e: pop    rbx
    0x2565a1f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2565a00";
}
// XP2 pending 0x2565a30
GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts>::~CollectionFactory() {
    /* XP2 assembly
    0x2565a30: push   rbx
    0x2565a31: mov    rbx,rdi
    0x2565a34: call   1e09a20 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts>::~CollectionFactory()@plt>
    0x2565a39: mov    rdi,rbx
    0x2565a3c: pop    rbx
    0x2565a3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2565a30";
}
// XP2 pending 0x2565a50
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts>::GetTypeId() const {
    /* XP2 assembly
    0x2565a50: mov    eax,DWORD PTR [rdi+0x8]
    0x2565a53: ret
    */
    throw "TODO: reconstruct 0x2565a50";
}
// XP2 pending 0x2565a60
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts>::GetTypeName() const {
    /* XP2 assembly
    0x2565a60: lea    rax,[rip+0x8ae245]        # 2e13cac <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x21fc>
    0x2565a67: ret
    */
    throw "TODO: reconstruct 0x2565a60";
}
// XP2 pending 0x2565a70
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2565a70: ret
    */
    throw "TODO: reconstruct 0x2565a70";
}
// XP2 pending 0x2565a80
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2565a80: push   r15
    0x2565a82: push   r14
    0x2565a84: push   r12
    0x2565a86: push   rbx
    0x2565a87: sub    rsp,0x58
    0x2565a8b: mov    r15,rdx
    0x2565a8e: mov    r14,rsi
    0x2565a91: mov    rbx,rdi
    0x2565a94: mov    rdi,QWORD PTR [r15+0x8]
    0x2565a98: test   rdi,rdi
    0x2565a9b: je     2565ad8
    0x2565a9d: mov    rax,QWORD PTR [rdi]
    0x2565aa0: call   QWORD PTR [rax+0x28]
    0x2565aa3: lea    rdi,[rsp+0x10]
    0x2565aa8: mov    rsi,r14
    0x2565aab: mov    edx,eax
    0x2565aad: call   1e17060 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts>::GetExistingCollection(int) const@plt>
    0x2565ab2: cmp    QWORD PTR [rsp+0x10],0x0
    0x2565ab8: je     2565ae3
    0x2565aba: mov    rax,QWORD PTR [rsp+0x10]
    0x2565abf: mov    QWORD PTR [rbx],rax
    0x2565ac2: mov    rax,QWORD PTR [rsp+0x18]
    0x2565ac7: mov    QWORD PTR [rbx+0x8],rax
    0x2565acb: xorps  xmm0,xmm0
    0x2565ace: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2565ad3: jmp    2565bb3
    0x2565ad8: xorps  xmm0,xmm0
    0x2565adb: movups XMMWORD PTR [rbx],xmm0
    0x2565ade: jmp    2565bbd
    0x2565ae3: lea    r12,[rsp+0x8]
    0x2565ae8: mov    rdi,r12
    0x2565aeb: call   1ec33e0 <GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts>::Allocator()@plt>
    0x2565af0: lea    rdi,[rsp+0x30]
    0x2565af5: mov    rsi,r12
    0x2565af8: call   1e23cc0 <std::__1::shared_ptr<GameEffects::Collections::CityDistricts> std::__1::shared_ptr<GameEffects::Collections::CityDistricts>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts>>(GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts> const&)@plt>
    0x2565afd: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2565b02: xorps  xmm1,xmm1
    0x2565b05: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x2565b0a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x2565b0f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2565b14: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2565b19: lea    rdi,[rsp+0x48]
    0x2565b1e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2565b23: lea    rdi,[rsp+0x30]
    0x2565b28: call   1ec4a60 <std::__1::shared_ptr<GameEffects::Collections::CityDistricts>::~shared_ptr()@plt>
    0x2565b2d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2565b32: test   rdi,rdi
    0x2565b35: je     2565ba3
    0x2565b37: mov    rax,QWORD PTR [rdi]
    0x2565b3a: mov    rsi,r15
    0x2565b3d: call   QWORD PTR [rax]
    0x2565b3f: test   al,al
    0x2565b41: je     2565ba3
    0x2565b43: mov    rax,QWORD PTR [rsp+0x10]
    0x2565b48: mov    QWORD PTR [rsp+0x20],rax
    0x2565b4d: mov    rax,QWORD PTR [rsp+0x18]
    0x2565b52: mov    QWORD PTR [rsp+0x28],rax
    0x2565b57: test   rax,rax
    0x2565b5a: je     2565b65
    0x2565b5c: lock add QWORD PTR [rax+0x8],0x1
    0x2565b65: mov    rdi,QWORD PTR [r15+0x8]
    0x2565b69: mov    rax,QWORD PTR [rdi]
    0x2565b6c: call   QWORD PTR [rax+0x28]
    0x2565b6f: lea    rsi,[rsp+0x20]
    0x2565b74: mov    rdi,r14
    0x2565b77: mov    edx,eax
    0x2565b79: call   1e92630 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x2565b7e: lea    rdi,[rsp+0x20]
    0x2565b83: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2565b88: mov    rax,QWORD PTR [rsp+0x10]
    0x2565b8d: mov    QWORD PTR [rbx],rax
    0x2565b90: mov    rax,QWORD PTR [rsp+0x18]
    0x2565b95: mov    QWORD PTR [rbx+0x8],rax
    0x2565b99: xorps  xmm0,xmm0
    0x2565b9c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2565ba1: jmp    2565ba9
    0x2565ba3: xorps  xmm0,xmm0
    0x2565ba6: movups XMMWORD PTR [rbx],xmm0
    0x2565ba9: lea    rdi,[rsp+0x8]
    0x2565bae: call   1f07d90 <GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts>::~Allocator()@plt>
    0x2565bb3: lea    rdi,[rsp+0x10]
    0x2565bb8: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2565bbd: mov    rax,rbx
    0x2565bc0: add    rsp,0x58
    0x2565bc4: pop    rbx
    0x2565bc5: pop    r12
    0x2565bc7: pop    r14
    0x2565bc9: pop    r15
    0x2565bcb: ret
    0x2565bcc: mov    rbx,rax
    0x2565bcf: lea    rdi,[rsp+0x20]
    0x2565bd4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2565bd9: jmp    2565be0
    0x2565bdb: jmp    2565bdd
    0x2565bdd: mov    rbx,rax
    0x2565be0: lea    rdi,[rsp+0x8]
    0x2565be5: call   1f07d90 <GameEffects::Memory::Allocator<GameEffects::Collections::CityDistricts>::~Allocator()@plt>
    0x2565bea: lea    rdi,[rsp+0x10]
    0x2565bef: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2565bf4: mov    rdi,rbx
    0x2565bf7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2565a80";
}
// XP2 pending 0x2565c00
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2565c00: push   rbp
    0x2565c01: push   r15
    0x2565c03: push   r14
    0x2565c05: push   r12
    0x2565c07: push   rbx
    0x2565c08: sub    rsp,0x10
    0x2565c0c: mov    r12d,edx
    0x2565c0f: mov    r14,rdi
    0x2565c12: mov    rbx,QWORD PTR [rsi+0x10]
    0x2565c16: mov    rbp,QWORD PTR [rsi+0x18]
    0x2565c1a: cmp    rbx,rbp
    0x2565c1d: je     2565c5a
    0x2565c1f: sub    rbp,rbx
    0x2565c22: add    rbx,0x8
    0x2565c26: mov    r15,rsp
    0x2565c29: nop    DWORD PTR [rax+0x0]
    0x2565c30: cmp    DWORD PTR [rbx-0x8],r12d
    0x2565c34: jne    2565c50
    0x2565c36: mov    rdi,r15
    0x2565c39: mov    rsi,rbx
    0x2565c3c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2565c41: cmp    QWORD PTR [rsp],0x0
    0x2565c46: jne    2565c63
    0x2565c48: mov    rdi,r15
    0x2565c4b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2565c50: add    rbx,0x18
    0x2565c54: add    rbp,0xffffffffffffffe8
    0x2565c58: jne    2565c30
    0x2565c5a: xorps  xmm0,xmm0
    0x2565c5d: movups XMMWORD PTR [r14],xmm0
    0x2565c61: jmp    2565c82
    0x2565c63: mov    rax,QWORD PTR [rsp]
    0x2565c67: mov    QWORD PTR [r14],rax
    0x2565c6a: mov    rax,QWORD PTR [rsp+0x8]
    0x2565c6f: mov    QWORD PTR [r14+0x8],rax
    0x2565c73: xorps  xmm0,xmm0
    0x2565c76: movaps XMMWORD PTR [rsp],xmm0
    0x2565c7a: mov    rdi,rsp
    0x2565c7d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2565c82: mov    rax,r14
    0x2565c85: add    rsp,0x10
    0x2565c89: pop    rbx
    0x2565c8a: pop    r12
    0x2565c8c: pop    r14
    0x2565c8e: pop    r15
    0x2565c90: pop    rbp
    0x2565c91: ret
    */
    throw "TODO: reconstruct 0x2565c00";
}
// XP2 pending 0x2565ce0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityDistricts>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2565ce0: sub    rsp,0x18
    0x2565ce4: mov    DWORD PTR [rsp+0x4],edx
    0x2565ce8: mov    rax,rsi
    0x2565ceb: mov    rcx,QWORD PTR [rdi+0x10]
    0x2565cef: mov    rdx,QWORD PTR [rdi+0x18]
    0x2565cf3: cmp    rcx,rdx
    0x2565cf6: je     2565d1c
    0x2565cf8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2565d00: mov    rsi,QWORD PTR [rcx+0x10]
    0x2565d04: test   rsi,rsi
    0x2565d07: je     2565d57
    0x2565d09: mov    rsi,QWORD PTR [rsi+0x8]
    0x2565d0d: cmp    rsi,0xffffffffffffffff
    0x2565d11: je     2565d57
    0x2565d13: add    rcx,0x18
    0x2565d17: cmp    rdx,rcx
    0x2565d1a: jne    2565d00
    0x2565d1c: mov    rcx,QWORD PTR [rdi+0x18]
    0x2565d20: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2565d24: jae    2565daa
    0x2565d2a: mov    edx,DWORD PTR [rsp+0x4]
    0x2565d2e: mov    DWORD PTR [rcx],edx
    0x2565d30: mov    rdx,QWORD PTR [rax]
    0x2565d33: mov    QWORD PTR [rcx+0x8],rdx
    0x2565d37: mov    rax,QWORD PTR [rax+0x8]
    0x2565d3b: mov    QWORD PTR [rcx+0x10],rax
    0x2565d3f: test   rax,rax
    0x2565d42: je     2565d4d
    0x2565d44: lock add QWORD PTR [rax+0x10],0x1
    0x2565d4d: add    QWORD PTR [rdi+0x18],0x18
    0x2565d52: add    rsp,0x18
    0x2565d56: ret
    0x2565d57: mov    edx,DWORD PTR [rsp+0x4]
    0x2565d5b: mov    DWORD PTR [rcx],edx
    0x2565d5d: mov    rdx,QWORD PTR [rax]
    0x2565d60: mov    QWORD PTR [rsp+0x8],rdx
    0x2565d65: mov    rax,QWORD PTR [rax+0x8]
    0x2565d69: mov    QWORD PTR [rsp+0x10],rax
    0x2565d6e: test   rax,rax
    0x2565d71: je     2565d7c
    0x2565d73: lock add QWORD PTR [rax+0x10],0x1
    0x2565d7c: mov    rax,QWORD PTR [rcx+0x8]
    0x2565d80: mov    QWORD PTR [rsp+0x8],rax
    0x2565d85: mov    QWORD PTR [rcx+0x8],rdx
    0x2565d89: mov    rax,QWORD PTR [rsp+0x10]
    0x2565d8e: mov    rdx,QWORD PTR [rcx+0x10]
    0x2565d92: mov    QWORD PTR [rsp+0x10],rdx
    0x2565d97: mov    QWORD PTR [rcx+0x10],rax
    0x2565d9b: lea    rdi,[rsp+0x8]
    0x2565da0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2565da5: add    rsp,0x18
    0x2565da9: ret
    0x2565daa: add    rdi,0x10
    0x2565dae: lea    rsi,[rsp+0x4]
    0x2565db3: mov    rdx,rax
    0x2565db6: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x2565dbb: add    rsp,0x18
    0x2565dbf: ret
    */
    throw "TODO: reconstruct 0x2565ce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields>
// XP2 pending 0x245bc80
GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields>::CollectionFactory() {
    /* XP2 assembly
    0x245bc80: push   r14
    0x245bc82: push   rbx
    0x245bc83: push   rax
    0x245bc84: mov    rbx,rdi
    0x245bc87: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x245bc8c: mov    rax,QWORD PTR [rip+0x16b5d7d]        # 3b11a10 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields>+0x9f388>
    0x245bc93: add    rax,0x10
    0x245bc97: mov    QWORD PTR [rbx],rax
    0x245bc9a: lea    rdi,[rip+0x9b8025]        # 2e13cc6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2216>
    0x245bca1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x245bca6: mov    DWORD PTR [rbx+0x8],eax
    0x245bca9: xorps  xmm0,xmm0
    0x245bcac: movups XMMWORD PTR [rbx+0x10],xmm0
    0x245bcb0: mov    QWORD PTR [rbx+0x20],0x0
    0x245bcb8: add    rsp,0x8
    0x245bcbc: pop    rbx
    0x245bcbd: pop    r14
    0x245bcbf: ret
    0x245bcc0: mov    r14,rax
    0x245bcc3: mov    rdi,rbx
    0x245bcc6: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x245bccb: mov    rdi,r14
    0x245bcce: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x245bc80";
}
// XP2 pending 0x245bdb0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields>::~CollectionFactory() {
    /* XP2 assembly
    0x245bdb0: push   rbx
    0x245bdb1: mov    rbx,rdi
    0x245bdb4: mov    rax,QWORD PTR [rip+0x16b5c55]        # 3b11a10 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields>+0x9f388>
    0x245bdbb: add    rax,0x10
    0x245bdbf: mov    QWORD PTR [rbx],rax
    0x245bdc2: lea    rdi,[rbx+0x10]
    0x245bdc6: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x245bdcb: mov    rdi,rbx
    0x245bdce: pop    rbx
    0x245bdcf: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x245bdb0";
}
// XP2 pending 0x245bde0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields>::~CollectionFactory() {
    /* XP2 assembly
    0x245bde0: push   rbx
    0x245bde1: mov    rbx,rdi
    0x245bde4: call   1e69880 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields>::~CollectionFactory()@plt>
    0x245bde9: mov    rdi,rbx
    0x245bdec: pop    rbx
    0x245bded: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x245bde0";
}
// XP2 pending 0x245be00
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields>::GetTypeId() const {
    /* XP2 assembly
    0x245be00: mov    eax,DWORD PTR [rdi+0x8]
    0x245be03: ret
    */
    throw "TODO: reconstruct 0x245be00";
}
// XP2 pending 0x245be10
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields>::GetTypeName() const {
    /* XP2 assembly
    0x245be10: lea    rax,[rip+0x9b7eaf]        # 2e13cc6 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2216>
    0x245be17: ret
    */
    throw "TODO: reconstruct 0x245be10";
}
// XP2 pending 0x245be20
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x245be20: ret
    */
    throw "TODO: reconstruct 0x245be20";
}
// XP2 pending 0x245be30
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x245be30: push   r15
    0x245be32: push   r14
    0x245be34: push   r12
    0x245be36: push   rbx
    0x245be37: sub    rsp,0x58
    0x245be3b: mov    r15,rdx
    0x245be3e: mov    r14,rsi
    0x245be41: mov    rbx,rdi
    0x245be44: mov    rdi,QWORD PTR [r15+0x8]
    0x245be48: test   rdi,rdi
    0x245be4b: je     245be88
    0x245be4d: mov    rax,QWORD PTR [rdi]
    0x245be50: call   QWORD PTR [rax+0x28]
    0x245be53: lea    rdi,[rsp+0x10]
    0x245be58: mov    rsi,r14
    0x245be5b: mov    edx,eax
    0x245be5d: call   1f7c200 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields>::GetExistingCollection(int) const@plt>
    0x245be62: cmp    QWORD PTR [rsp+0x10],0x0
    0x245be68: je     245be93
    0x245be6a: mov    rax,QWORD PTR [rsp+0x10]
    0x245be6f: mov    QWORD PTR [rbx],rax
    0x245be72: mov    rax,QWORD PTR [rsp+0x18]
    0x245be77: mov    QWORD PTR [rbx+0x8],rax
    0x245be7b: xorps  xmm0,xmm0
    0x245be7e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245be83: jmp    245bf63
    0x245be88: xorps  xmm0,xmm0
    0x245be8b: movups XMMWORD PTR [rbx],xmm0
    0x245be8e: jmp    245bf6d
    0x245be93: lea    r12,[rsp+0x8]
    0x245be98: mov    rdi,r12
    0x245be9b: call   1f77150 <GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields>::Allocator()@plt>
    0x245bea0: lea    rdi,[rsp+0x30]
    0x245bea5: mov    rsi,r12
    0x245bea8: call   1f63730 <std::__1::shared_ptr<GameEffects::Collections::CityPlotYields> std::__1::shared_ptr<GameEffects::Collections::CityPlotYields>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields>>(GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields> const&)@plt>
    0x245bead: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x245beb2: xorps  xmm1,xmm1
    0x245beb5: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x245beba: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x245bebf: movups XMMWORD PTR [rsp+0x48],xmm1
    0x245bec4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245bec9: lea    rdi,[rsp+0x48]
    0x245bece: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245bed3: lea    rdi,[rsp+0x30]
    0x245bed8: call   1e63f30 <std::__1::shared_ptr<GameEffects::Collections::CityPlotYields>::~shared_ptr()@plt>
    0x245bedd: mov    rdi,QWORD PTR [rsp+0x10]
    0x245bee2: test   rdi,rdi
    0x245bee5: je     245bf53
    0x245bee7: mov    rax,QWORD PTR [rdi]
    0x245beea: mov    rsi,r15
    0x245beed: call   QWORD PTR [rax]
    0x245beef: test   al,al
    0x245bef1: je     245bf53
    0x245bef3: mov    rax,QWORD PTR [rsp+0x10]
    0x245bef8: mov    QWORD PTR [rsp+0x20],rax
    0x245befd: mov    rax,QWORD PTR [rsp+0x18]
    0x245bf02: mov    QWORD PTR [rsp+0x28],rax
    0x245bf07: test   rax,rax
    0x245bf0a: je     245bf15
    0x245bf0c: lock add QWORD PTR [rax+0x8],0x1
    0x245bf15: mov    rdi,QWORD PTR [r15+0x8]
    0x245bf19: mov    rax,QWORD PTR [rdi]
    0x245bf1c: call   QWORD PTR [rax+0x28]
    0x245bf1f: lea    rsi,[rsp+0x20]
    0x245bf24: mov    rdi,r14
    0x245bf27: mov    edx,eax
    0x245bf29: call   1f91250 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x245bf2e: lea    rdi,[rsp+0x20]
    0x245bf33: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245bf38: mov    rax,QWORD PTR [rsp+0x10]
    0x245bf3d: mov    QWORD PTR [rbx],rax
    0x245bf40: mov    rax,QWORD PTR [rsp+0x18]
    0x245bf45: mov    QWORD PTR [rbx+0x8],rax
    0x245bf49: xorps  xmm0,xmm0
    0x245bf4c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245bf51: jmp    245bf59
    0x245bf53: xorps  xmm0,xmm0
    0x245bf56: movups XMMWORD PTR [rbx],xmm0
    0x245bf59: lea    rdi,[rsp+0x8]
    0x245bf5e: call   1f09cf0 <GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields>::~Allocator()@plt>
    0x245bf63: lea    rdi,[rsp+0x10]
    0x245bf68: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245bf6d: mov    rax,rbx
    0x245bf70: add    rsp,0x58
    0x245bf74: pop    rbx
    0x245bf75: pop    r12
    0x245bf77: pop    r14
    0x245bf79: pop    r15
    0x245bf7b: ret
    0x245bf7c: mov    rbx,rax
    0x245bf7f: lea    rdi,[rsp+0x20]
    0x245bf84: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245bf89: jmp    245bf90
    0x245bf8b: jmp    245bf8d
    0x245bf8d: mov    rbx,rax
    0x245bf90: lea    rdi,[rsp+0x8]
    0x245bf95: call   1f09cf0 <GameEffects::Memory::Allocator<GameEffects::Collections::CityPlotYields>::~Allocator()@plt>
    0x245bf9a: lea    rdi,[rsp+0x10]
    0x245bf9f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245bfa4: mov    rdi,rbx
    0x245bfa7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x245be30";
}
// XP2 pending 0x245bfb0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x245bfb0: push   rbp
    0x245bfb1: push   r15
    0x245bfb3: push   r14
    0x245bfb5: push   r12
    0x245bfb7: push   rbx
    0x245bfb8: sub    rsp,0x10
    0x245bfbc: mov    r12d,edx
    0x245bfbf: mov    r14,rdi
    0x245bfc2: mov    rbx,QWORD PTR [rsi+0x10]
    0x245bfc6: mov    rbp,QWORD PTR [rsi+0x18]
    0x245bfca: cmp    rbx,rbp
    0x245bfcd: je     245c00a
    0x245bfcf: sub    rbp,rbx
    0x245bfd2: add    rbx,0x8
    0x245bfd6: mov    r15,rsp
    0x245bfd9: nop    DWORD PTR [rax+0x0]
    0x245bfe0: cmp    DWORD PTR [rbx-0x8],r12d
    0x245bfe4: jne    245c000
    0x245bfe6: mov    rdi,r15
    0x245bfe9: mov    rsi,rbx
    0x245bfec: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x245bff1: cmp    QWORD PTR [rsp],0x0
    0x245bff6: jne    245c013
    0x245bff8: mov    rdi,r15
    0x245bffb: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245c000: add    rbx,0x18
    0x245c004: add    rbp,0xffffffffffffffe8
    0x245c008: jne    245bfe0
    0x245c00a: xorps  xmm0,xmm0
    0x245c00d: movups XMMWORD PTR [r14],xmm0
    0x245c011: jmp    245c032
    0x245c013: mov    rax,QWORD PTR [rsp]
    0x245c017: mov    QWORD PTR [r14],rax
    0x245c01a: mov    rax,QWORD PTR [rsp+0x8]
    0x245c01f: mov    QWORD PTR [r14+0x8],rax
    0x245c023: xorps  xmm0,xmm0
    0x245c026: movaps XMMWORD PTR [rsp],xmm0
    0x245c02a: mov    rdi,rsp
    0x245c02d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245c032: mov    rax,r14
    0x245c035: add    rsp,0x10
    0x245c039: pop    rbx
    0x245c03a: pop    r12
    0x245c03c: pop    r14
    0x245c03e: pop    r15
    0x245c040: pop    rbp
    0x245c041: ret
    */
    throw "TODO: reconstruct 0x245bfb0";
}
// XP2 pending 0x245c090
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x245c090: sub    rsp,0x18
    0x245c094: mov    DWORD PTR [rsp+0x4],edx
    0x245c098: mov    rax,rsi
    0x245c09b: mov    rcx,QWORD PTR [rdi+0x10]
    0x245c09f: mov    rdx,QWORD PTR [rdi+0x18]
    0x245c0a3: cmp    rcx,rdx
    0x245c0a6: je     245c0cc
    0x245c0a8: nop    DWORD PTR [rax+rax*1+0x0]
    0x245c0b0: mov    rsi,QWORD PTR [rcx+0x10]
    0x245c0b4: test   rsi,rsi
    0x245c0b7: je     245c107
    0x245c0b9: mov    rsi,QWORD PTR [rsi+0x8]
    0x245c0bd: cmp    rsi,0xffffffffffffffff
    0x245c0c1: je     245c107
    0x245c0c3: add    rcx,0x18
    0x245c0c7: cmp    rdx,rcx
    0x245c0ca: jne    245c0b0
    0x245c0cc: mov    rcx,QWORD PTR [rdi+0x18]
    0x245c0d0: cmp    rcx,QWORD PTR [rdi+0x20]
    0x245c0d4: jae    245c15a
    0x245c0da: mov    edx,DWORD PTR [rsp+0x4]
    0x245c0de: mov    DWORD PTR [rcx],edx
    0x245c0e0: mov    rdx,QWORD PTR [rax]
    0x245c0e3: mov    QWORD PTR [rcx+0x8],rdx
    0x245c0e7: mov    rax,QWORD PTR [rax+0x8]
    0x245c0eb: mov    QWORD PTR [rcx+0x10],rax
    0x245c0ef: test   rax,rax
    0x245c0f2: je     245c0fd
    0x245c0f4: lock add QWORD PTR [rax+0x10],0x1
    0x245c0fd: add    QWORD PTR [rdi+0x18],0x18
    0x245c102: add    rsp,0x18
    0x245c106: ret
    0x245c107: mov    edx,DWORD PTR [rsp+0x4]
    0x245c10b: mov    DWORD PTR [rcx],edx
    0x245c10d: mov    rdx,QWORD PTR [rax]
    0x245c110: mov    QWORD PTR [rsp+0x8],rdx
    0x245c115: mov    rax,QWORD PTR [rax+0x8]
    0x245c119: mov    QWORD PTR [rsp+0x10],rax
    0x245c11e: test   rax,rax
    0x245c121: je     245c12c
    0x245c123: lock add QWORD PTR [rax+0x10],0x1
    0x245c12c: mov    rax,QWORD PTR [rcx+0x8]
    0x245c130: mov    QWORD PTR [rsp+0x8],rax
    0x245c135: mov    QWORD PTR [rcx+0x8],rdx
    0x245c139: mov    rax,QWORD PTR [rsp+0x10]
    0x245c13e: mov    rdx,QWORD PTR [rcx+0x10]
    0x245c142: mov    QWORD PTR [rsp+0x10],rdx
    0x245c147: mov    QWORD PTR [rcx+0x10],rax
    0x245c14b: lea    rdi,[rsp+0x8]
    0x245c150: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x245c155: add    rsp,0x18
    0x245c159: ret
    0x245c15a: add    rdi,0x10
    0x245c15e: lea    rsi,[rsp+0x4]
    0x245c163: mov    rdx,rax
    0x245c166: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x245c16b: add    rsp,0x18
    0x245c16f: ret
    */
    throw "TODO: reconstruct 0x245c090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits>
// XP2 pending 0x25661a0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits>::CollectionFactory() {
    /* XP2 assembly
    0x25661a0: push   r14
    0x25661a2: push   rbx
    0x25661a3: push   rax
    0x25661a4: mov    rbx,rdi
    0x25661a7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x25661ac: mov    rax,QWORD PTR [rip+0x15a9bfd]        # 3b0fdb0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits>+0x7fb98>
    0x25661b3: add    rax,0x10
    0x25661b7: mov    QWORD PTR [rbx],rax
    0x25661ba: lea    rdi,[rip+0x8adb21]        # 2e13ce2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2232>
    0x25661c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25661c6: mov    DWORD PTR [rbx+0x8],eax
    0x25661c9: xorps  xmm0,xmm0
    0x25661cc: movups XMMWORD PTR [rbx+0x10],xmm0
    0x25661d0: mov    QWORD PTR [rbx+0x20],0x0
    0x25661d8: add    rsp,0x8
    0x25661dc: pop    rbx
    0x25661dd: pop    r14
    0x25661df: ret
    0x25661e0: mov    r14,rax
    0x25661e3: mov    rdi,rbx
    0x25661e6: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x25661eb: mov    rdi,r14
    0x25661ee: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25661a0";
}
// XP2 pending 0x25662d0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits>::~CollectionFactory() {
    /* XP2 assembly
    0x25662d0: push   rbx
    0x25662d1: mov    rbx,rdi
    0x25662d4: mov    rax,QWORD PTR [rip+0x15a9ad5]        # 3b0fdb0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits>+0x7fb98>
    0x25662db: add    rax,0x10
    0x25662df: mov    QWORD PTR [rbx],rax
    0x25662e2: lea    rdi,[rbx+0x10]
    0x25662e6: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x25662eb: mov    rdi,rbx
    0x25662ee: pop    rbx
    0x25662ef: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x25662d0";
}
// XP2 pending 0x2566300
GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits>::~CollectionFactory() {
    /* XP2 assembly
    0x2566300: push   rbx
    0x2566301: mov    rbx,rdi
    0x2566304: call   1f1f530 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits>::~CollectionFactory()@plt>
    0x2566309: mov    rdi,rbx
    0x256630c: pop    rbx
    0x256630d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2566300";
}
// XP2 pending 0x2566320
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits>::GetTypeId() const {
    /* XP2 assembly
    0x2566320: mov    eax,DWORD PTR [rdi+0x8]
    0x2566323: ret
    */
    throw "TODO: reconstruct 0x2566320";
}
// XP2 pending 0x2566330
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits>::GetTypeName() const {
    /* XP2 assembly
    0x2566330: lea    rax,[rip+0x8ad9ab]        # 2e13ce2 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2232>
    0x2566337: ret
    */
    throw "TODO: reconstruct 0x2566330";
}
// XP2 pending 0x2566340
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2566340: ret
    */
    throw "TODO: reconstruct 0x2566340";
}
// XP2 pending 0x2566350
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2566350: push   r15
    0x2566352: push   r14
    0x2566354: push   r12
    0x2566356: push   rbx
    0x2566357: sub    rsp,0x58
    0x256635b: mov    r15,rdx
    0x256635e: mov    r14,rsi
    0x2566361: mov    rbx,rdi
    0x2566364: mov    rdi,QWORD PTR [r15+0x8]
    0x2566368: test   rdi,rdi
    0x256636b: je     25663a8
    0x256636d: mov    rax,QWORD PTR [rdi]
    0x2566370: call   QWORD PTR [rax+0x28]
    0x2566373: lea    rdi,[rsp+0x10]
    0x2566378: mov    rsi,r14
    0x256637b: mov    edx,eax
    0x256637d: call   1e1a880 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits>::GetExistingCollection(int) const@plt>
    0x2566382: cmp    QWORD PTR [rsp+0x10],0x0
    0x2566388: je     25663b3
    0x256638a: mov    rax,QWORD PTR [rsp+0x10]
    0x256638f: mov    QWORD PTR [rbx],rax
    0x2566392: mov    rax,QWORD PTR [rsp+0x18]
    0x2566397: mov    QWORD PTR [rbx+0x8],rax
    0x256639b: xorps  xmm0,xmm0
    0x256639e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25663a3: jmp    2566483
    0x25663a8: xorps  xmm0,xmm0
    0x25663ab: movups XMMWORD PTR [rbx],xmm0
    0x25663ae: jmp    256648d
    0x25663b3: lea    r12,[rsp+0x8]
    0x25663b8: mov    rdi,r12
    0x25663bb: call   1ee3c70 <GameEffects::Memory::Allocator<GameEffects::Collections::CityTrainedUnits>::Allocator()@plt>
    0x25663c0: lea    rdi,[rsp+0x30]
    0x25663c5: mov    rsi,r12
    0x25663c8: call   1e16f50 <std::__1::shared_ptr<GameEffects::Collections::CityTrainedUnits> std::__1::shared_ptr<GameEffects::Collections::CityTrainedUnits>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::CityTrainedUnits>>(GameEffects::Memory::Allocator<GameEffects::Collections::CityTrainedUnits> const&)@plt>
    0x25663cd: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x25663d2: xorps  xmm1,xmm1
    0x25663d5: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x25663da: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x25663df: movups XMMWORD PTR [rsp+0x48],xmm1
    0x25663e4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25663e9: lea    rdi,[rsp+0x48]
    0x25663ee: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25663f3: lea    rdi,[rsp+0x30]
    0x25663f8: call   1e94930 <std::__1::shared_ptr<GameEffects::Collections::CityTrainedUnits>::~shared_ptr()@plt>
    0x25663fd: mov    rdi,QWORD PTR [rsp+0x10]
    0x2566402: test   rdi,rdi
    0x2566405: je     2566473
    0x2566407: mov    rax,QWORD PTR [rdi]
    0x256640a: mov    rsi,r15
    0x256640d: call   QWORD PTR [rax]
    0x256640f: test   al,al
    0x2566411: je     2566473
    0x2566413: mov    rax,QWORD PTR [rsp+0x10]
    0x2566418: mov    QWORD PTR [rsp+0x20],rax
    0x256641d: mov    rax,QWORD PTR [rsp+0x18]
    0x2566422: mov    QWORD PTR [rsp+0x28],rax
    0x2566427: test   rax,rax
    0x256642a: je     2566435
    0x256642c: lock add QWORD PTR [rax+0x8],0x1
    0x2566435: mov    rdi,QWORD PTR [r15+0x8]
    0x2566439: mov    rax,QWORD PTR [rdi]
    0x256643c: call   QWORD PTR [rax+0x28]
    0x256643f: lea    rsi,[rsp+0x20]
    0x2566444: mov    rdi,r14
    0x2566447: mov    edx,eax
    0x2566449: call   1f78c10 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x256644e: lea    rdi,[rsp+0x20]
    0x2566453: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2566458: mov    rax,QWORD PTR [rsp+0x10]
    0x256645d: mov    QWORD PTR [rbx],rax
    0x2566460: mov    rax,QWORD PTR [rsp+0x18]
    0x2566465: mov    QWORD PTR [rbx+0x8],rax
    0x2566469: xorps  xmm0,xmm0
    0x256646c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2566471: jmp    2566479
    0x2566473: xorps  xmm0,xmm0
    0x2566476: movups XMMWORD PTR [rbx],xmm0
    0x2566479: lea    rdi,[rsp+0x8]
    0x256647e: call   1f384a0 <GameEffects::Memory::Allocator<GameEffects::Collections::CityTrainedUnits>::~Allocator()@plt>
    0x2566483: lea    rdi,[rsp+0x10]
    0x2566488: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256648d: mov    rax,rbx
    0x2566490: add    rsp,0x58
    0x2566494: pop    rbx
    0x2566495: pop    r12
    0x2566497: pop    r14
    0x2566499: pop    r15
    0x256649b: ret
    0x256649c: mov    rbx,rax
    0x256649f: lea    rdi,[rsp+0x20]
    0x25664a4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25664a9: jmp    25664b0
    0x25664ab: jmp    25664ad
    0x25664ad: mov    rbx,rax
    0x25664b0: lea    rdi,[rsp+0x8]
    0x25664b5: call   1f384a0 <GameEffects::Memory::Allocator<GameEffects::Collections::CityTrainedUnits>::~Allocator()@plt>
    0x25664ba: lea    rdi,[rsp+0x10]
    0x25664bf: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25664c4: mov    rdi,rbx
    0x25664c7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2566350";
}
// XP2 pending 0x25664d0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x25664d0: push   rbp
    0x25664d1: push   r15
    0x25664d3: push   r14
    0x25664d5: push   r12
    0x25664d7: push   rbx
    0x25664d8: sub    rsp,0x10
    0x25664dc: mov    r12d,edx
    0x25664df: mov    r14,rdi
    0x25664e2: mov    rbx,QWORD PTR [rsi+0x10]
    0x25664e6: mov    rbp,QWORD PTR [rsi+0x18]
    0x25664ea: cmp    rbx,rbp
    0x25664ed: je     256652a
    0x25664ef: sub    rbp,rbx
    0x25664f2: add    rbx,0x8
    0x25664f6: mov    r15,rsp
    0x25664f9: nop    DWORD PTR [rax+0x0]
    0x2566500: cmp    DWORD PTR [rbx-0x8],r12d
    0x2566504: jne    2566520
    0x2566506: mov    rdi,r15
    0x2566509: mov    rsi,rbx
    0x256650c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2566511: cmp    QWORD PTR [rsp],0x0
    0x2566516: jne    2566533
    0x2566518: mov    rdi,r15
    0x256651b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2566520: add    rbx,0x18
    0x2566524: add    rbp,0xffffffffffffffe8
    0x2566528: jne    2566500
    0x256652a: xorps  xmm0,xmm0
    0x256652d: movups XMMWORD PTR [r14],xmm0
    0x2566531: jmp    2566552
    0x2566533: mov    rax,QWORD PTR [rsp]
    0x2566537: mov    QWORD PTR [r14],rax
    0x256653a: mov    rax,QWORD PTR [rsp+0x8]
    0x256653f: mov    QWORD PTR [r14+0x8],rax
    0x2566543: xorps  xmm0,xmm0
    0x2566546: movaps XMMWORD PTR [rsp],xmm0
    0x256654a: mov    rdi,rsp
    0x256654d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2566552: mov    rax,r14
    0x2566555: add    rsp,0x10
    0x2566559: pop    rbx
    0x256655a: pop    r12
    0x256655c: pop    r14
    0x256655e: pop    r15
    0x2566560: pop    rbp
    0x2566561: ret
    */
    throw "TODO: reconstruct 0x25664d0";
}
// XP2 pending 0x25665b0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityTrainedUnits>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x25665b0: sub    rsp,0x18
    0x25665b4: mov    DWORD PTR [rsp+0x4],edx
    0x25665b8: mov    rax,rsi
    0x25665bb: mov    rcx,QWORD PTR [rdi+0x10]
    0x25665bf: mov    rdx,QWORD PTR [rdi+0x18]
    0x25665c3: cmp    rcx,rdx
    0x25665c6: je     25665ec
    0x25665c8: nop    DWORD PTR [rax+rax*1+0x0]
    0x25665d0: mov    rsi,QWORD PTR [rcx+0x10]
    0x25665d4: test   rsi,rsi
    0x25665d7: je     2566627
    0x25665d9: mov    rsi,QWORD PTR [rsi+0x8]
    0x25665dd: cmp    rsi,0xffffffffffffffff
    0x25665e1: je     2566627
    0x25665e3: add    rcx,0x18
    0x25665e7: cmp    rdx,rcx
    0x25665ea: jne    25665d0
    0x25665ec: mov    rcx,QWORD PTR [rdi+0x18]
    0x25665f0: cmp    rcx,QWORD PTR [rdi+0x20]
    0x25665f4: jae    256667a
    0x25665fa: mov    edx,DWORD PTR [rsp+0x4]
    0x25665fe: mov    DWORD PTR [rcx],edx
    0x2566600: mov    rdx,QWORD PTR [rax]
    0x2566603: mov    QWORD PTR [rcx+0x8],rdx
    0x2566607: mov    rax,QWORD PTR [rax+0x8]
    0x256660b: mov    QWORD PTR [rcx+0x10],rax
    0x256660f: test   rax,rax
    0x2566612: je     256661d
    0x2566614: lock add QWORD PTR [rax+0x10],0x1
    0x256661d: add    QWORD PTR [rdi+0x18],0x18
    0x2566622: add    rsp,0x18
    0x2566626: ret
    0x2566627: mov    edx,DWORD PTR [rsp+0x4]
    0x256662b: mov    DWORD PTR [rcx],edx
    0x256662d: mov    rdx,QWORD PTR [rax]
    0x2566630: mov    QWORD PTR [rsp+0x8],rdx
    0x2566635: mov    rax,QWORD PTR [rax+0x8]
    0x2566639: mov    QWORD PTR [rsp+0x10],rax
    0x256663e: test   rax,rax
    0x2566641: je     256664c
    0x2566643: lock add QWORD PTR [rax+0x10],0x1
    0x256664c: mov    rax,QWORD PTR [rcx+0x8]
    0x2566650: mov    QWORD PTR [rsp+0x8],rax
    0x2566655: mov    QWORD PTR [rcx+0x8],rdx
    0x2566659: mov    rax,QWORD PTR [rsp+0x10]
    0x256665e: mov    rdx,QWORD PTR [rcx+0x10]
    0x2566662: mov    QWORD PTR [rsp+0x10],rdx
    0x2566667: mov    QWORD PTR [rcx+0x10],rax
    0x256666b: lea    rdi,[rsp+0x8]
    0x2566670: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2566675: add    rsp,0x18
    0x2566679: ret
    0x256667a: add    rdi,0x10
    0x256667e: lea    rsi,[rsp+0x4]
    0x2566683: mov    rdx,rax
    0x2566686: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x256668b: add    rsp,0x18
    0x256668f: ret
    */
    throw "TODO: reconstruct 0x25665b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults>
// XP2 pending 0x245c540
GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults>::CollectionFactory() {
    /* XP2 assembly
    0x245c540: push   r14
    0x245c542: push   rbx
    0x245c543: push   rax
    0x245c544: mov    rbx,rdi
    0x245c547: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x245c54c: mov    rax,QWORD PTR [rip+0x16ad76d]        # 3b09cc0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults>+0x97588>
    0x245c553: add    rax,0x10
    0x245c557: mov    QWORD PTR [rbx],rax
    0x245c55a: lea    rdi,[rip+0xa3a711]        # 2e96c72 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1542>
    0x245c561: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x245c566: mov    DWORD PTR [rbx+0x8],eax
    0x245c569: xorps  xmm0,xmm0
    0x245c56c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x245c570: mov    QWORD PTR [rbx+0x20],0x0
    0x245c578: add    rsp,0x8
    0x245c57c: pop    rbx
    0x245c57d: pop    r14
    0x245c57f: ret
    0x245c580: mov    r14,rax
    0x245c583: mov    rdi,rbx
    0x245c586: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x245c58b: mov    rdi,r14
    0x245c58e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x245c540";
}
// XP2 pending 0x245c670
GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults>::~CollectionFactory() {
    /* XP2 assembly
    0x245c670: push   rbx
    0x245c671: mov    rbx,rdi
    0x245c674: mov    rax,QWORD PTR [rip+0x16ad645]        # 3b09cc0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults>+0x97588>
    0x245c67b: add    rax,0x10
    0x245c67f: mov    QWORD PTR [rbx],rax
    0x245c682: lea    rdi,[rbx+0x10]
    0x245c686: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x245c68b: mov    rdi,rbx
    0x245c68e: pop    rbx
    0x245c68f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x245c670";
}
// XP2 pending 0x245c6a0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults>::~CollectionFactory() {
    /* XP2 assembly
    0x245c6a0: push   rbx
    0x245c6a1: mov    rbx,rdi
    0x245c6a4: call   1e60c20 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults>::~CollectionFactory()@plt>
    0x245c6a9: mov    rdi,rbx
    0x245c6ac: pop    rbx
    0x245c6ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x245c6a0";
}
// XP2 pending 0x245c6c0
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults>::GetTypeId() const {
    /* XP2 assembly
    0x245c6c0: mov    eax,DWORD PTR [rdi+0x8]
    0x245c6c3: ret
    */
    throw "TODO: reconstruct 0x245c6c0";
}
// XP2 pending 0x245c6d0
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults>::GetTypeName() const {
    /* XP2 assembly
    0x245c6d0: lea    rax,[rip+0xa3a59b]        # 2e96c72 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1542>
    0x245c6d7: ret
    */
    throw "TODO: reconstruct 0x245c6d0";
}
// XP2 pending 0x245c6e0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x245c6e0: mov    rdi,rsi
    0x245c6e3: jmp    1e379c0 <GameEffects::Collections::CombatResults::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x245c6e0";
}
// XP2 pending 0x245c6f0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x245c6f0: push   r15
    0x245c6f2: push   r14
    0x245c6f4: push   r12
    0x245c6f6: push   rbx
    0x245c6f7: sub    rsp,0x58
    0x245c6fb: mov    r15,rdx
    0x245c6fe: mov    r14,rsi
    0x245c701: mov    rbx,rdi
    0x245c704: mov    rdi,QWORD PTR [r15+0x8]
    0x245c708: test   rdi,rdi
    0x245c70b: je     245c748
    0x245c70d: mov    rax,QWORD PTR [rdi]
    0x245c710: call   QWORD PTR [rax+0x28]
    0x245c713: lea    rdi,[rsp+0x10]
    0x245c718: mov    rsi,r14
    0x245c71b: mov    edx,eax
    0x245c71d: call   1ecae00 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults>::GetExistingCollection(int) const@plt>
    0x245c722: cmp    QWORD PTR [rsp+0x10],0x0
    0x245c728: je     245c753
    0x245c72a: mov    rax,QWORD PTR [rsp+0x10]
    0x245c72f: mov    QWORD PTR [rbx],rax
    0x245c732: mov    rax,QWORD PTR [rsp+0x18]
    0x245c737: mov    QWORD PTR [rbx+0x8],rax
    0x245c73b: xorps  xmm0,xmm0
    0x245c73e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245c743: jmp    245c823
    0x245c748: xorps  xmm0,xmm0
    0x245c74b: movups XMMWORD PTR [rbx],xmm0
    0x245c74e: jmp    245c82d
    0x245c753: lea    r12,[rsp+0x8]
    0x245c758: mov    rdi,r12
    0x245c75b: call   1f8fc40 <GameEffects::Memory::Allocator<GameEffects::Collections::CombatResults>::Allocator()@plt>
    0x245c760: lea    rdi,[rsp+0x30]
    0x245c765: mov    rsi,r12
    0x245c768: call   1e564e0 <std::__1::shared_ptr<GameEffects::Collections::CombatResults> std::__1::shared_ptr<GameEffects::Collections::CombatResults>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::CombatResults>>(GameEffects::Memory::Allocator<GameEffects::Collections::CombatResults> const&)@plt>
    0x245c76d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x245c772: xorps  xmm1,xmm1
    0x245c775: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x245c77a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x245c77f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x245c784: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245c789: lea    rdi,[rsp+0x48]
    0x245c78e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245c793: lea    rdi,[rsp+0x30]
    0x245c798: call   1e05a40 <std::__1::shared_ptr<GameEffects::Collections::CombatResults>::~shared_ptr()@plt>
    0x245c79d: mov    rdi,QWORD PTR [rsp+0x10]
    0x245c7a2: test   rdi,rdi
    0x245c7a5: je     245c813
    0x245c7a7: mov    rax,QWORD PTR [rdi]
    0x245c7aa: mov    rsi,r15
    0x245c7ad: call   QWORD PTR [rax]
    0x245c7af: test   al,al
    0x245c7b1: je     245c813
    0x245c7b3: mov    rax,QWORD PTR [rsp+0x10]
    0x245c7b8: mov    QWORD PTR [rsp+0x20],rax
    0x245c7bd: mov    rax,QWORD PTR [rsp+0x18]
    0x245c7c2: mov    QWORD PTR [rsp+0x28],rax
    0x245c7c7: test   rax,rax
    0x245c7ca: je     245c7d5
    0x245c7cc: lock add QWORD PTR [rax+0x8],0x1
    0x245c7d5: mov    rdi,QWORD PTR [r15+0x8]
    0x245c7d9: mov    rax,QWORD PTR [rdi]
    0x245c7dc: call   QWORD PTR [rax+0x28]
    0x245c7df: lea    rsi,[rsp+0x20]
    0x245c7e4: mov    rdi,r14
    0x245c7e7: mov    edx,eax
    0x245c7e9: call   1f893b0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x245c7ee: lea    rdi,[rsp+0x20]
    0x245c7f3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245c7f8: mov    rax,QWORD PTR [rsp+0x10]
    0x245c7fd: mov    QWORD PTR [rbx],rax
    0x245c800: mov    rax,QWORD PTR [rsp+0x18]
    0x245c805: mov    QWORD PTR [rbx+0x8],rax
    0x245c809: xorps  xmm0,xmm0
    0x245c80c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245c811: jmp    245c819
    0x245c813: xorps  xmm0,xmm0
    0x245c816: movups XMMWORD PTR [rbx],xmm0
    0x245c819: lea    rdi,[rsp+0x8]
    0x245c81e: call   1ec6d50 <GameEffects::Memory::Allocator<GameEffects::Collections::CombatResults>::~Allocator()@plt>
    0x245c823: lea    rdi,[rsp+0x10]
    0x245c828: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245c82d: mov    rax,rbx
    0x245c830: add    rsp,0x58
    0x245c834: pop    rbx
    0x245c835: pop    r12
    0x245c837: pop    r14
    0x245c839: pop    r15
    0x245c83b: ret
    0x245c83c: mov    rbx,rax
    0x245c83f: lea    rdi,[rsp+0x20]
    0x245c844: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245c849: jmp    245c850
    0x245c84b: jmp    245c84d
    0x245c84d: mov    rbx,rax
    0x245c850: lea    rdi,[rsp+0x8]
    0x245c855: call   1ec6d50 <GameEffects::Memory::Allocator<GameEffects::Collections::CombatResults>::~Allocator()@plt>
    0x245c85a: lea    rdi,[rsp+0x10]
    0x245c85f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245c864: mov    rdi,rbx
    0x245c867: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x245c6f0";
}
// XP2 pending 0x245c870
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x245c870: push   rbp
    0x245c871: push   r15
    0x245c873: push   r14
    0x245c875: push   r12
    0x245c877: push   rbx
    0x245c878: sub    rsp,0x10
    0x245c87c: mov    r12d,edx
    0x245c87f: mov    r14,rdi
    0x245c882: mov    rbx,QWORD PTR [rsi+0x10]
    0x245c886: mov    rbp,QWORD PTR [rsi+0x18]
    0x245c88a: cmp    rbx,rbp
    0x245c88d: je     245c8ca
    0x245c88f: sub    rbp,rbx
    0x245c892: add    rbx,0x8
    0x245c896: mov    r15,rsp
    0x245c899: nop    DWORD PTR [rax+0x0]
    0x245c8a0: cmp    DWORD PTR [rbx-0x8],r12d
    0x245c8a4: jne    245c8c0
    0x245c8a6: mov    rdi,r15
    0x245c8a9: mov    rsi,rbx
    0x245c8ac: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x245c8b1: cmp    QWORD PTR [rsp],0x0
    0x245c8b6: jne    245c8d3
    0x245c8b8: mov    rdi,r15
    0x245c8bb: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245c8c0: add    rbx,0x18
    0x245c8c4: add    rbp,0xffffffffffffffe8
    0x245c8c8: jne    245c8a0
    0x245c8ca: xorps  xmm0,xmm0
    0x245c8cd: movups XMMWORD PTR [r14],xmm0
    0x245c8d1: jmp    245c8f2
    0x245c8d3: mov    rax,QWORD PTR [rsp]
    0x245c8d7: mov    QWORD PTR [r14],rax
    0x245c8da: mov    rax,QWORD PTR [rsp+0x8]
    0x245c8df: mov    QWORD PTR [r14+0x8],rax
    0x245c8e3: xorps  xmm0,xmm0
    0x245c8e6: movaps XMMWORD PTR [rsp],xmm0
    0x245c8ea: mov    rdi,rsp
    0x245c8ed: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245c8f2: mov    rax,r14
    0x245c8f5: add    rsp,0x10
    0x245c8f9: pop    rbx
    0x245c8fa: pop    r12
    0x245c8fc: pop    r14
    0x245c8fe: pop    r15
    0x245c900: pop    rbp
    0x245c901: ret
    */
    throw "TODO: reconstruct 0x245c870";
}
// XP2 pending 0x245c950
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::CombatResults>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x245c950: sub    rsp,0x18
    0x245c954: mov    DWORD PTR [rsp+0x4],edx
    0x245c958: mov    rax,rsi
    0x245c95b: mov    rcx,QWORD PTR [rdi+0x10]
    0x245c95f: mov    rdx,QWORD PTR [rdi+0x18]
    0x245c963: cmp    rcx,rdx
    0x245c966: je     245c98c
    0x245c968: nop    DWORD PTR [rax+rax*1+0x0]
    0x245c970: mov    rsi,QWORD PTR [rcx+0x10]
    0x245c974: test   rsi,rsi
    0x245c977: je     245c9c7
    0x245c979: mov    rsi,QWORD PTR [rsi+0x8]
    0x245c97d: cmp    rsi,0xffffffffffffffff
    0x245c981: je     245c9c7
    0x245c983: add    rcx,0x18
    0x245c987: cmp    rdx,rcx
    0x245c98a: jne    245c970
    0x245c98c: mov    rcx,QWORD PTR [rdi+0x18]
    0x245c990: cmp    rcx,QWORD PTR [rdi+0x20]
    0x245c994: jae    245ca1a
    0x245c99a: mov    edx,DWORD PTR [rsp+0x4]
    0x245c99e: mov    DWORD PTR [rcx],edx
    0x245c9a0: mov    rdx,QWORD PTR [rax]
    0x245c9a3: mov    QWORD PTR [rcx+0x8],rdx
    0x245c9a7: mov    rax,QWORD PTR [rax+0x8]
    0x245c9ab: mov    QWORD PTR [rcx+0x10],rax
    0x245c9af: test   rax,rax
    0x245c9b2: je     245c9bd
    0x245c9b4: lock add QWORD PTR [rax+0x10],0x1
    0x245c9bd: add    QWORD PTR [rdi+0x18],0x18
    0x245c9c2: add    rsp,0x18
    0x245c9c6: ret
    0x245c9c7: mov    edx,DWORD PTR [rsp+0x4]
    0x245c9cb: mov    DWORD PTR [rcx],edx
    0x245c9cd: mov    rdx,QWORD PTR [rax]
    0x245c9d0: mov    QWORD PTR [rsp+0x8],rdx
    0x245c9d5: mov    rax,QWORD PTR [rax+0x8]
    0x245c9d9: mov    QWORD PTR [rsp+0x10],rax
    0x245c9de: test   rax,rax
    0x245c9e1: je     245c9ec
    0x245c9e3: lock add QWORD PTR [rax+0x10],0x1
    0x245c9ec: mov    rax,QWORD PTR [rcx+0x8]
    0x245c9f0: mov    QWORD PTR [rsp+0x8],rax
    0x245c9f5: mov    QWORD PTR [rcx+0x8],rdx
    0x245c9f9: mov    rax,QWORD PTR [rsp+0x10]
    0x245c9fe: mov    rdx,QWORD PTR [rcx+0x10]
    0x245ca02: mov    QWORD PTR [rsp+0x10],rdx
    0x245ca07: mov    QWORD PTR [rcx+0x10],rax
    0x245ca0b: lea    rdi,[rsp+0x8]
    0x245ca10: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x245ca15: add    rsp,0x18
    0x245ca19: ret
    0x245ca1a: add    rdi,0x10
    0x245ca1e: lea    rsi,[rsp+0x4]
    0x245ca23: mov    rdx,rax
    0x245ca26: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x245ca2b: add    rsp,0x18
    0x245ca2f: ret
    */
    throw "TODO: reconstruct 0x245c950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities>
// XP2 pending 0x2566a50
GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities>::CollectionFactory() {
    /* XP2 assembly
    0x2566a50: push   r14
    0x2566a52: push   rbx
    0x2566a53: push   rax
    0x2566a54: mov    rbx,rdi
    0x2566a57: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x2566a5c: mov    rax,QWORD PTR [rip+0x15b615d]        # 3b1cbc0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities>+0x8c8f8>
    0x2566a63: add    rax,0x10
    0x2566a67: mov    QWORD PTR [rbx],rax
    0x2566a6a: lea    rdi,[rip+0x936e47]        # 2e9d8b8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8188>
    0x2566a71: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2566a76: mov    DWORD PTR [rbx+0x8],eax
    0x2566a79: xorps  xmm0,xmm0
    0x2566a7c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2566a80: mov    QWORD PTR [rbx+0x20],0x0
    0x2566a88: add    rsp,0x8
    0x2566a8c: pop    rbx
    0x2566a8d: pop    r14
    0x2566a8f: ret
    0x2566a90: mov    r14,rax
    0x2566a93: mov    rdi,rbx
    0x2566a96: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x2566a9b: mov    rdi,r14
    0x2566a9e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2566a50";
}
// XP2 pending 0x2566b80
GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities>::~CollectionFactory() {
    /* XP2 assembly
    0x2566b80: push   rbx
    0x2566b81: mov    rbx,rdi
    0x2566b84: mov    rax,QWORD PTR [rip+0x15b6035]        # 3b1cbc0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities>+0x8c8f8>
    0x2566b8b: add    rax,0x10
    0x2566b8f: mov    QWORD PTR [rbx],rax
    0x2566b92: lea    rdi,[rbx+0x10]
    0x2566b96: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x2566b9b: mov    rdi,rbx
    0x2566b9e: pop    rbx
    0x2566b9f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2566b80";
}
// XP2 pending 0x2566bb0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities>::~CollectionFactory() {
    /* XP2 assembly
    0x2566bb0: push   rbx
    0x2566bb1: mov    rbx,rdi
    0x2566bb4: call   1e87b10 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities>::~CollectionFactory()@plt>
    0x2566bb9: mov    rdi,rbx
    0x2566bbc: pop    rbx
    0x2566bbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2566bb0";
}
// XP2 pending 0x2566bd0
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities>::GetTypeId() const {
    /* XP2 assembly
    0x2566bd0: mov    eax,DWORD PTR [rdi+0x8]
    0x2566bd3: ret
    */
    throw "TODO: reconstruct 0x2566bd0";
}
// XP2 pending 0x2566be0
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities>::GetTypeName() const {
    /* XP2 assembly
    0x2566be0: lea    rax,[rip+0x936cd1]        # 2e9d8b8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8188>
    0x2566be7: ret
    */
    throw "TODO: reconstruct 0x2566be0";
}
// XP2 pending 0x2566bf0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2566bf0: ret
    */
    throw "TODO: reconstruct 0x2566bf0";
}
// XP2 pending 0x2566c00
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2566c00: push   r15
    0x2566c02: push   r14
    0x2566c04: push   r12
    0x2566c06: push   rbx
    0x2566c07: sub    rsp,0x58
    0x2566c0b: mov    r15,rdx
    0x2566c0e: mov    r14,rsi
    0x2566c11: mov    rbx,rdi
    0x2566c14: mov    rdi,QWORD PTR [r15+0x8]
    0x2566c18: test   rdi,rdi
    0x2566c1b: je     2566c58
    0x2566c1d: mov    rax,QWORD PTR [rdi]
    0x2566c20: call   QWORD PTR [rax+0x28]
    0x2566c23: lea    rdi,[rsp+0x10]
    0x2566c28: mov    rsi,r14
    0x2566c2b: mov    edx,eax
    0x2566c2d: call   1e1cbf0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities>::GetExistingCollection(int) const@plt>
    0x2566c32: cmp    QWORD PTR [rsp+0x10],0x0
    0x2566c38: je     2566c63
    0x2566c3a: mov    rax,QWORD PTR [rsp+0x10]
    0x2566c3f: mov    QWORD PTR [rbx],rax
    0x2566c42: mov    rax,QWORD PTR [rsp+0x18]
    0x2566c47: mov    QWORD PTR [rbx+0x8],rax
    0x2566c4b: xorps  xmm0,xmm0
    0x2566c4e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2566c53: jmp    2566d33
    0x2566c58: xorps  xmm0,xmm0
    0x2566c5b: movups XMMWORD PTR [rbx],xmm0
    0x2566c5e: jmp    2566d3d
    0x2566c63: lea    r12,[rsp+0x8]
    0x2566c68: mov    rdi,r12
    0x2566c6b: call   1f131b0 <GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities>::Allocator()@plt>
    0x2566c70: lea    rdi,[rsp+0x30]
    0x2566c75: mov    rsi,r12
    0x2566c78: call   1e5e700 <std::__1::shared_ptr<GameEffects::Collections::EmergencyCapitalCities> std::__1::shared_ptr<GameEffects::Collections::EmergencyCapitalCities>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities>>(GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities> const&)@plt>
    0x2566c7d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2566c82: xorps  xmm1,xmm1
    0x2566c85: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x2566c8a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x2566c8f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2566c94: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2566c99: lea    rdi,[rsp+0x48]
    0x2566c9e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2566ca3: lea    rdi,[rsp+0x30]
    0x2566ca8: call   1ed5fb0 <std::__1::shared_ptr<GameEffects::Collections::EmergencyCapitalCities>::~shared_ptr()@plt>
    0x2566cad: mov    rdi,QWORD PTR [rsp+0x10]
    0x2566cb2: test   rdi,rdi
    0x2566cb5: je     2566d23
    0x2566cb7: mov    rax,QWORD PTR [rdi]
    0x2566cba: mov    rsi,r15
    0x2566cbd: call   QWORD PTR [rax]
    0x2566cbf: test   al,al
    0x2566cc1: je     2566d23
    0x2566cc3: mov    rax,QWORD PTR [rsp+0x10]
    0x2566cc8: mov    QWORD PTR [rsp+0x20],rax
    0x2566ccd: mov    rax,QWORD PTR [rsp+0x18]
    0x2566cd2: mov    QWORD PTR [rsp+0x28],rax
    0x2566cd7: test   rax,rax
    0x2566cda: je     2566ce5
    0x2566cdc: lock add QWORD PTR [rax+0x8],0x1
    0x2566ce5: mov    rdi,QWORD PTR [r15+0x8]
    0x2566ce9: mov    rax,QWORD PTR [rdi]
    0x2566cec: call   QWORD PTR [rax+0x28]
    0x2566cef: lea    rsi,[rsp+0x20]
    0x2566cf4: mov    rdi,r14
    0x2566cf7: mov    edx,eax
    0x2566cf9: call   1f2ed90 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x2566cfe: lea    rdi,[rsp+0x20]
    0x2566d03: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2566d08: mov    rax,QWORD PTR [rsp+0x10]
    0x2566d0d: mov    QWORD PTR [rbx],rax
    0x2566d10: mov    rax,QWORD PTR [rsp+0x18]
    0x2566d15: mov    QWORD PTR [rbx+0x8],rax
    0x2566d19: xorps  xmm0,xmm0
    0x2566d1c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2566d21: jmp    2566d29
    0x2566d23: xorps  xmm0,xmm0
    0x2566d26: movups XMMWORD PTR [rbx],xmm0
    0x2566d29: lea    rdi,[rsp+0x8]
    0x2566d2e: call   1e8b9e0 <GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities>::~Allocator()@plt>
    0x2566d33: lea    rdi,[rsp+0x10]
    0x2566d38: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2566d3d: mov    rax,rbx
    0x2566d40: add    rsp,0x58
    0x2566d44: pop    rbx
    0x2566d45: pop    r12
    0x2566d47: pop    r14
    0x2566d49: pop    r15
    0x2566d4b: ret
    0x2566d4c: mov    rbx,rax
    0x2566d4f: lea    rdi,[rsp+0x20]
    0x2566d54: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2566d59: jmp    2566d60
    0x2566d5b: jmp    2566d5d
    0x2566d5d: mov    rbx,rax
    0x2566d60: lea    rdi,[rsp+0x8]
    0x2566d65: call   1e8b9e0 <GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCapitalCities>::~Allocator()@plt>
    0x2566d6a: lea    rdi,[rsp+0x10]
    0x2566d6f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2566d74: mov    rdi,rbx
    0x2566d77: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2566c00";
}
// XP2 pending 0x2566d80
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2566d80: push   rbp
    0x2566d81: push   r15
    0x2566d83: push   r14
    0x2566d85: push   r12
    0x2566d87: push   rbx
    0x2566d88: sub    rsp,0x10
    0x2566d8c: mov    r12d,edx
    0x2566d8f: mov    r14,rdi
    0x2566d92: mov    rbx,QWORD PTR [rsi+0x10]
    0x2566d96: mov    rbp,QWORD PTR [rsi+0x18]
    0x2566d9a: cmp    rbx,rbp
    0x2566d9d: je     2566dda
    0x2566d9f: sub    rbp,rbx
    0x2566da2: add    rbx,0x8
    0x2566da6: mov    r15,rsp
    0x2566da9: nop    DWORD PTR [rax+0x0]
    0x2566db0: cmp    DWORD PTR [rbx-0x8],r12d
    0x2566db4: jne    2566dd0
    0x2566db6: mov    rdi,r15
    0x2566db9: mov    rsi,rbx
    0x2566dbc: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2566dc1: cmp    QWORD PTR [rsp],0x0
    0x2566dc6: jne    2566de3
    0x2566dc8: mov    rdi,r15
    0x2566dcb: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2566dd0: add    rbx,0x18
    0x2566dd4: add    rbp,0xffffffffffffffe8
    0x2566dd8: jne    2566db0
    0x2566dda: xorps  xmm0,xmm0
    0x2566ddd: movups XMMWORD PTR [r14],xmm0
    0x2566de1: jmp    2566e02
    0x2566de3: mov    rax,QWORD PTR [rsp]
    0x2566de7: mov    QWORD PTR [r14],rax
    0x2566dea: mov    rax,QWORD PTR [rsp+0x8]
    0x2566def: mov    QWORD PTR [r14+0x8],rax
    0x2566df3: xorps  xmm0,xmm0
    0x2566df6: movaps XMMWORD PTR [rsp],xmm0
    0x2566dfa: mov    rdi,rsp
    0x2566dfd: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2566e02: mov    rax,r14
    0x2566e05: add    rsp,0x10
    0x2566e09: pop    rbx
    0x2566e0a: pop    r12
    0x2566e0c: pop    r14
    0x2566e0e: pop    r15
    0x2566e10: pop    rbp
    0x2566e11: ret
    */
    throw "TODO: reconstruct 0x2566d80";
}
// XP2 pending 0x2566e60
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCapitalCities>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2566e60: sub    rsp,0x18
    0x2566e64: mov    DWORD PTR [rsp+0x4],edx
    0x2566e68: mov    rax,rsi
    0x2566e6b: mov    rcx,QWORD PTR [rdi+0x10]
    0x2566e6f: mov    rdx,QWORD PTR [rdi+0x18]
    0x2566e73: cmp    rcx,rdx
    0x2566e76: je     2566e9c
    0x2566e78: nop    DWORD PTR [rax+rax*1+0x0]
    0x2566e80: mov    rsi,QWORD PTR [rcx+0x10]
    0x2566e84: test   rsi,rsi
    0x2566e87: je     2566ed7
    0x2566e89: mov    rsi,QWORD PTR [rsi+0x8]
    0x2566e8d: cmp    rsi,0xffffffffffffffff
    0x2566e91: je     2566ed7
    0x2566e93: add    rcx,0x18
    0x2566e97: cmp    rdx,rcx
    0x2566e9a: jne    2566e80
    0x2566e9c: mov    rcx,QWORD PTR [rdi+0x18]
    0x2566ea0: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2566ea4: jae    2566f2a
    0x2566eaa: mov    edx,DWORD PTR [rsp+0x4]
    0x2566eae: mov    DWORD PTR [rcx],edx
    0x2566eb0: mov    rdx,QWORD PTR [rax]
    0x2566eb3: mov    QWORD PTR [rcx+0x8],rdx
    0x2566eb7: mov    rax,QWORD PTR [rax+0x8]
    0x2566ebb: mov    QWORD PTR [rcx+0x10],rax
    0x2566ebf: test   rax,rax
    0x2566ec2: je     2566ecd
    0x2566ec4: lock add QWORD PTR [rax+0x10],0x1
    0x2566ecd: add    QWORD PTR [rdi+0x18],0x18
    0x2566ed2: add    rsp,0x18
    0x2566ed6: ret
    0x2566ed7: mov    edx,DWORD PTR [rsp+0x4]
    0x2566edb: mov    DWORD PTR [rcx],edx
    0x2566edd: mov    rdx,QWORD PTR [rax]
    0x2566ee0: mov    QWORD PTR [rsp+0x8],rdx
    0x2566ee5: mov    rax,QWORD PTR [rax+0x8]
    0x2566ee9: mov    QWORD PTR [rsp+0x10],rax
    0x2566eee: test   rax,rax
    0x2566ef1: je     2566efc
    0x2566ef3: lock add QWORD PTR [rax+0x10],0x1
    0x2566efc: mov    rax,QWORD PTR [rcx+0x8]
    0x2566f00: mov    QWORD PTR [rsp+0x8],rax
    0x2566f05: mov    QWORD PTR [rcx+0x8],rdx
    0x2566f09: mov    rax,QWORD PTR [rsp+0x10]
    0x2566f0e: mov    rdx,QWORD PTR [rcx+0x10]
    0x2566f12: mov    QWORD PTR [rsp+0x10],rdx
    0x2566f17: mov    QWORD PTR [rcx+0x10],rax
    0x2566f1b: lea    rdi,[rsp+0x8]
    0x2566f20: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2566f25: add    rsp,0x18
    0x2566f29: ret
    0x2566f2a: add    rdi,0x10
    0x2566f2e: lea    rsi,[rsp+0x4]
    0x2566f33: mov    rdx,rax
    0x2566f36: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x2566f3b: add    rsp,0x18
    0x2566f3f: ret
    */
    throw "TODO: reconstruct 0x2566e60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities>
// XP2 pending 0x2567340
GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities>::CollectionFactory() {
    /* XP2 assembly
    0x2567340: push   r14
    0x2567342: push   rbx
    0x2567343: push   rax
    0x2567344: mov    rbx,rdi
    0x2567347: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x256734c: mov    rax,QWORD PTR [rip+0x15aad35]        # 3b12088 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities>+0x81d10>
    0x2567353: add    rax,0x10
    0x2567357: mov    QWORD PTR [rbx],rax
    0x256735a: lea    rdi,[rip+0x93657b]        # 2e9d8dc <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x81ac>
    0x2567361: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2567366: mov    DWORD PTR [rbx+0x8],eax
    0x2567369: xorps  xmm0,xmm0
    0x256736c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2567370: mov    QWORD PTR [rbx+0x20],0x0
    0x2567378: add    rsp,0x8
    0x256737c: pop    rbx
    0x256737d: pop    r14
    0x256737f: ret
    0x2567380: mov    r14,rax
    0x2567383: mov    rdi,rbx
    0x2567386: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x256738b: mov    rdi,r14
    0x256738e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2567340";
}
// XP2 pending 0x2567470
GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities>::~CollectionFactory() {
    /* XP2 assembly
    0x2567470: push   rbx
    0x2567471: mov    rbx,rdi
    0x2567474: mov    rax,QWORD PTR [rip+0x15aac0d]        # 3b12088 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities>+0x81d10>
    0x256747b: add    rax,0x10
    0x256747f: mov    QWORD PTR [rbx],rax
    0x2567482: lea    rdi,[rbx+0x10]
    0x2567486: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x256748b: mov    rdi,rbx
    0x256748e: pop    rbx
    0x256748f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2567470";
}
// XP2 pending 0x25674a0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities>::~CollectionFactory() {
    /* XP2 assembly
    0x25674a0: push   rbx
    0x25674a1: mov    rbx,rdi
    0x25674a4: call   1f0aef0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities>::~CollectionFactory()@plt>
    0x25674a9: mov    rdi,rbx
    0x25674ac: pop    rbx
    0x25674ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25674a0";
}
// XP2 pending 0x25674c0
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities>::GetTypeId() const {
    /* XP2 assembly
    0x25674c0: mov    eax,DWORD PTR [rdi+0x8]
    0x25674c3: ret
    */
    throw "TODO: reconstruct 0x25674c0";
}
// XP2 pending 0x25674d0
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities>::GetTypeName() const {
    /* XP2 assembly
    0x25674d0: lea    rax,[rip+0x936405]        # 2e9d8dc <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x81ac>
    0x25674d7: ret
    */
    throw "TODO: reconstruct 0x25674d0";
}
// XP2 pending 0x25674e0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x25674e0: ret
    */
    throw "TODO: reconstruct 0x25674e0";
}
// XP2 pending 0x25674f0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x25674f0: push   r15
    0x25674f2: push   r14
    0x25674f4: push   r12
    0x25674f6: push   rbx
    0x25674f7: sub    rsp,0x58
    0x25674fb: mov    r15,rdx
    0x25674fe: mov    r14,rsi
    0x2567501: mov    rbx,rdi
    0x2567504: mov    rdi,QWORD PTR [r15+0x8]
    0x2567508: test   rdi,rdi
    0x256750b: je     2567548
    0x256750d: mov    rax,QWORD PTR [rdi]
    0x2567510: call   QWORD PTR [rax+0x28]
    0x2567513: lea    rdi,[rsp+0x10]
    0x2567518: mov    rsi,r14
    0x256751b: mov    edx,eax
    0x256751d: call   1f51640 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities>::GetExistingCollection(int) const@plt>
    0x2567522: cmp    QWORD PTR [rsp+0x10],0x0
    0x2567528: je     2567553
    0x256752a: mov    rax,QWORD PTR [rsp+0x10]
    0x256752f: mov    QWORD PTR [rbx],rax
    0x2567532: mov    rax,QWORD PTR [rsp+0x18]
    0x2567537: mov    QWORD PTR [rbx+0x8],rax
    0x256753b: xorps  xmm0,xmm0
    0x256753e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2567543: jmp    2567623
    0x2567548: xorps  xmm0,xmm0
    0x256754b: movups XMMWORD PTR [rbx],xmm0
    0x256754e: jmp    256762d
    0x2567553: lea    r12,[rsp+0x8]
    0x2567558: mov    rdi,r12
    0x256755b: call   1e3cff0 <GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities>::Allocator()@plt>
    0x2567560: lea    rdi,[rsp+0x30]
    0x2567565: mov    rsi,r12
    0x2567568: call   1ecbac0 <std::__1::shared_ptr<GameEffects::Collections::EmergencyCities> std::__1::shared_ptr<GameEffects::Collections::EmergencyCities>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities>>(GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities> const&)@plt>
    0x256756d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2567572: xorps  xmm1,xmm1
    0x2567575: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x256757a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x256757f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2567584: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2567589: lea    rdi,[rsp+0x48]
    0x256758e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2567593: lea    rdi,[rsp+0x30]
    0x2567598: call   1f27300 <std::__1::shared_ptr<GameEffects::Collections::EmergencyCities>::~shared_ptr()@plt>
    0x256759d: mov    rdi,QWORD PTR [rsp+0x10]
    0x25675a2: test   rdi,rdi
    0x25675a5: je     2567613
    0x25675a7: mov    rax,QWORD PTR [rdi]
    0x25675aa: mov    rsi,r15
    0x25675ad: call   QWORD PTR [rax]
    0x25675af: test   al,al
    0x25675b1: je     2567613
    0x25675b3: mov    rax,QWORD PTR [rsp+0x10]
    0x25675b8: mov    QWORD PTR [rsp+0x20],rax
    0x25675bd: mov    rax,QWORD PTR [rsp+0x18]
    0x25675c2: mov    QWORD PTR [rsp+0x28],rax
    0x25675c7: test   rax,rax
    0x25675ca: je     25675d5
    0x25675cc: lock add QWORD PTR [rax+0x8],0x1
    0x25675d5: mov    rdi,QWORD PTR [r15+0x8]
    0x25675d9: mov    rax,QWORD PTR [rdi]
    0x25675dc: call   QWORD PTR [rax+0x28]
    0x25675df: lea    rsi,[rsp+0x20]
    0x25675e4: mov    rdi,r14
    0x25675e7: mov    edx,eax
    0x25675e9: call   1ec0740 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x25675ee: lea    rdi,[rsp+0x20]
    0x25675f3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25675f8: mov    rax,QWORD PTR [rsp+0x10]
    0x25675fd: mov    QWORD PTR [rbx],rax
    0x2567600: mov    rax,QWORD PTR [rsp+0x18]
    0x2567605: mov    QWORD PTR [rbx+0x8],rax
    0x2567609: xorps  xmm0,xmm0
    0x256760c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2567611: jmp    2567619
    0x2567613: xorps  xmm0,xmm0
    0x2567616: movups XMMWORD PTR [rbx],xmm0
    0x2567619: lea    rdi,[rsp+0x8]
    0x256761e: call   1f9af10 <GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities>::~Allocator()@plt>
    0x2567623: lea    rdi,[rsp+0x10]
    0x2567628: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256762d: mov    rax,rbx
    0x2567630: add    rsp,0x58
    0x2567634: pop    rbx
    0x2567635: pop    r12
    0x2567637: pop    r14
    0x2567639: pop    r15
    0x256763b: ret
    0x256763c: mov    rbx,rax
    0x256763f: lea    rdi,[rsp+0x20]
    0x2567644: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2567649: jmp    2567650
    0x256764b: jmp    256764d
    0x256764d: mov    rbx,rax
    0x2567650: lea    rdi,[rsp+0x8]
    0x2567655: call   1f9af10 <GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCities>::~Allocator()@plt>
    0x256765a: lea    rdi,[rsp+0x10]
    0x256765f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2567664: mov    rdi,rbx
    0x2567667: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25674f0";
}
// XP2 pending 0x2567670
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2567670: push   rbp
    0x2567671: push   r15
    0x2567673: push   r14
    0x2567675: push   r12
    0x2567677: push   rbx
    0x2567678: sub    rsp,0x10
    0x256767c: mov    r12d,edx
    0x256767f: mov    r14,rdi
    0x2567682: mov    rbx,QWORD PTR [rsi+0x10]
    0x2567686: mov    rbp,QWORD PTR [rsi+0x18]
    0x256768a: cmp    rbx,rbp
    0x256768d: je     25676ca
    0x256768f: sub    rbp,rbx
    0x2567692: add    rbx,0x8
    0x2567696: mov    r15,rsp
    0x2567699: nop    DWORD PTR [rax+0x0]
    0x25676a0: cmp    DWORD PTR [rbx-0x8],r12d
    0x25676a4: jne    25676c0
    0x25676a6: mov    rdi,r15
    0x25676a9: mov    rsi,rbx
    0x25676ac: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x25676b1: cmp    QWORD PTR [rsp],0x0
    0x25676b6: jne    25676d3
    0x25676b8: mov    rdi,r15
    0x25676bb: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25676c0: add    rbx,0x18
    0x25676c4: add    rbp,0xffffffffffffffe8
    0x25676c8: jne    25676a0
    0x25676ca: xorps  xmm0,xmm0
    0x25676cd: movups XMMWORD PTR [r14],xmm0
    0x25676d1: jmp    25676f2
    0x25676d3: mov    rax,QWORD PTR [rsp]
    0x25676d7: mov    QWORD PTR [r14],rax
    0x25676da: mov    rax,QWORD PTR [rsp+0x8]
    0x25676df: mov    QWORD PTR [r14+0x8],rax
    0x25676e3: xorps  xmm0,xmm0
    0x25676e6: movaps XMMWORD PTR [rsp],xmm0
    0x25676ea: mov    rdi,rsp
    0x25676ed: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25676f2: mov    rax,r14
    0x25676f5: add    rsp,0x10
    0x25676f9: pop    rbx
    0x25676fa: pop    r12
    0x25676fc: pop    r14
    0x25676fe: pop    r15
    0x2567700: pop    rbp
    0x2567701: ret
    */
    throw "TODO: reconstruct 0x2567670";
}
// XP2 pending 0x2567750
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCities>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2567750: sub    rsp,0x18
    0x2567754: mov    DWORD PTR [rsp+0x4],edx
    0x2567758: mov    rax,rsi
    0x256775b: mov    rcx,QWORD PTR [rdi+0x10]
    0x256775f: mov    rdx,QWORD PTR [rdi+0x18]
    0x2567763: cmp    rcx,rdx
    0x2567766: je     256778c
    0x2567768: nop    DWORD PTR [rax+rax*1+0x0]
    0x2567770: mov    rsi,QWORD PTR [rcx+0x10]
    0x2567774: test   rsi,rsi
    0x2567777: je     25677c7
    0x2567779: mov    rsi,QWORD PTR [rsi+0x8]
    0x256777d: cmp    rsi,0xffffffffffffffff
    0x2567781: je     25677c7
    0x2567783: add    rcx,0x18
    0x2567787: cmp    rdx,rcx
    0x256778a: jne    2567770
    0x256778c: mov    rcx,QWORD PTR [rdi+0x18]
    0x2567790: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2567794: jae    256781a
    0x256779a: mov    edx,DWORD PTR [rsp+0x4]
    0x256779e: mov    DWORD PTR [rcx],edx
    0x25677a0: mov    rdx,QWORD PTR [rax]
    0x25677a3: mov    QWORD PTR [rcx+0x8],rdx
    0x25677a7: mov    rax,QWORD PTR [rax+0x8]
    0x25677ab: mov    QWORD PTR [rcx+0x10],rax
    0x25677af: test   rax,rax
    0x25677b2: je     25677bd
    0x25677b4: lock add QWORD PTR [rax+0x10],0x1
    0x25677bd: add    QWORD PTR [rdi+0x18],0x18
    0x25677c2: add    rsp,0x18
    0x25677c6: ret
    0x25677c7: mov    edx,DWORD PTR [rsp+0x4]
    0x25677cb: mov    DWORD PTR [rcx],edx
    0x25677cd: mov    rdx,QWORD PTR [rax]
    0x25677d0: mov    QWORD PTR [rsp+0x8],rdx
    0x25677d5: mov    rax,QWORD PTR [rax+0x8]
    0x25677d9: mov    QWORD PTR [rsp+0x10],rax
    0x25677de: test   rax,rax
    0x25677e1: je     25677ec
    0x25677e3: lock add QWORD PTR [rax+0x10],0x1
    0x25677ec: mov    rax,QWORD PTR [rcx+0x8]
    0x25677f0: mov    QWORD PTR [rsp+0x8],rax
    0x25677f5: mov    QWORD PTR [rcx+0x8],rdx
    0x25677f9: mov    rax,QWORD PTR [rsp+0x10]
    0x25677fe: mov    rdx,QWORD PTR [rcx+0x10]
    0x2567802: mov    QWORD PTR [rsp+0x10],rdx
    0x2567807: mov    QWORD PTR [rcx+0x10],rax
    0x256780b: lea    rdi,[rsp+0x8]
    0x2567810: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2567815: add    rsp,0x18
    0x2567819: ret
    0x256781a: add    rdi,0x10
    0x256781e: lea    rsi,[rsp+0x4]
    0x2567823: mov    rdx,rax
    0x2567826: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x256782b: add    rsp,0x18
    0x256782f: ret
    */
    throw "TODO: reconstruct 0x2567750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats>
// XP2 pending 0x2567c10
GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats>::CollectionFactory() {
    /* XP2 assembly
    0x2567c10: push   r14
    0x2567c12: push   rbx
    0x2567c13: push   rax
    0x2567c14: mov    rbx,rdi
    0x2567c17: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x2567c1c: mov    rax,QWORD PTR [rip+0x15a0795]        # 3b083b8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats>+0x77f90>
    0x2567c23: add    rax,0x10
    0x2567c27: mov    QWORD PTR [rbx],rax
    0x2567c2a: lea    rdi,[rip+0x935cc7]        # 2e9d8f8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x81c8>
    0x2567c31: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2567c36: mov    DWORD PTR [rbx+0x8],eax
    0x2567c39: xorps  xmm0,xmm0
    0x2567c3c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2567c40: mov    QWORD PTR [rbx+0x20],0x0
    0x2567c48: add    rsp,0x8
    0x2567c4c: pop    rbx
    0x2567c4d: pop    r14
    0x2567c4f: ret
    0x2567c50: mov    r14,rax
    0x2567c53: mov    rdi,rbx
    0x2567c56: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x2567c5b: mov    rdi,r14
    0x2567c5e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2567c10";
}
// XP2 pending 0x2567d40
GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats>::~CollectionFactory() {
    /* XP2 assembly
    0x2567d40: push   rbx
    0x2567d41: mov    rbx,rdi
    0x2567d44: mov    rax,QWORD PTR [rip+0x15a066d]        # 3b083b8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats>+0x77f90>
    0x2567d4b: add    rax,0x10
    0x2567d4f: mov    QWORD PTR [rbx],rax
    0x2567d52: lea    rdi,[rbx+0x10]
    0x2567d56: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x2567d5b: mov    rdi,rbx
    0x2567d5e: pop    rbx
    0x2567d5f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2567d40";
}
// XP2 pending 0x2567d70
GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats>::~CollectionFactory() {
    /* XP2 assembly
    0x2567d70: push   rbx
    0x2567d71: mov    rbx,rdi
    0x2567d74: call   1f60710 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats>::~CollectionFactory()@plt>
    0x2567d79: mov    rdi,rbx
    0x2567d7c: pop    rbx
    0x2567d7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2567d70";
}
// XP2 pending 0x2567d90
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats>::GetTypeId() const {
    /* XP2 assembly
    0x2567d90: mov    eax,DWORD PTR [rdi+0x8]
    0x2567d93: ret
    */
    throw "TODO: reconstruct 0x2567d90";
}
// XP2 pending 0x2567da0
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats>::GetTypeName() const {
    /* XP2 assembly
    0x2567da0: lea    rax,[rip+0x935b51]        # 2e9d8f8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x81c8>
    0x2567da7: ret
    */
    throw "TODO: reconstruct 0x2567da0";
}
// XP2 pending 0x2567db0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2567db0: ret
    */
    throw "TODO: reconstruct 0x2567db0";
}
// XP2 pending 0x2567dc0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2567dc0: push   r15
    0x2567dc2: push   r14
    0x2567dc4: push   r12
    0x2567dc6: push   rbx
    0x2567dc7: sub    rsp,0x58
    0x2567dcb: mov    r15,rdx
    0x2567dce: mov    r14,rsi
    0x2567dd1: mov    rbx,rdi
    0x2567dd4: mov    rdi,QWORD PTR [r15+0x8]
    0x2567dd8: test   rdi,rdi
    0x2567ddb: je     2567e18
    0x2567ddd: mov    rax,QWORD PTR [rdi]
    0x2567de0: call   QWORD PTR [rax+0x28]
    0x2567de3: lea    rdi,[rsp+0x10]
    0x2567de8: mov    rsi,r14
    0x2567deb: mov    edx,eax
    0x2567ded: call   1e08790 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats>::GetExistingCollection(int) const@plt>
    0x2567df2: cmp    QWORD PTR [rsp+0x10],0x0
    0x2567df8: je     2567e23
    0x2567dfa: mov    rax,QWORD PTR [rsp+0x10]
    0x2567dff: mov    QWORD PTR [rbx],rax
    0x2567e02: mov    rax,QWORD PTR [rsp+0x18]
    0x2567e07: mov    QWORD PTR [rbx+0x8],rax
    0x2567e0b: xorps  xmm0,xmm0
    0x2567e0e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2567e13: jmp    2567ef3
    0x2567e18: xorps  xmm0,xmm0
    0x2567e1b: movups XMMWORD PTR [rbx],xmm0
    0x2567e1e: jmp    2567efd
    0x2567e23: lea    r12,[rsp+0x8]
    0x2567e28: mov    rdi,r12
    0x2567e2b: call   1e38e50 <GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats>::Allocator()@plt>
    0x2567e30: lea    rdi,[rsp+0x30]
    0x2567e35: mov    rsi,r12
    0x2567e38: call   1f2cc40 <std::__1::shared_ptr<GameEffects::Collections::EmergencyCombats> std::__1::shared_ptr<GameEffects::Collections::EmergencyCombats>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats>>(GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats> const&)@plt>
    0x2567e3d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2567e42: xorps  xmm1,xmm1
    0x2567e45: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x2567e4a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x2567e4f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2567e54: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2567e59: lea    rdi,[rsp+0x48]
    0x2567e5e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2567e63: lea    rdi,[rsp+0x30]
    0x2567e68: call   1f6b3c0 <std::__1::shared_ptr<GameEffects::Collections::EmergencyCombats>::~shared_ptr()@plt>
    0x2567e6d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2567e72: test   rdi,rdi
    0x2567e75: je     2567ee3
    0x2567e77: mov    rax,QWORD PTR [rdi]
    0x2567e7a: mov    rsi,r15
    0x2567e7d: call   QWORD PTR [rax]
    0x2567e7f: test   al,al
    0x2567e81: je     2567ee3
    0x2567e83: mov    rax,QWORD PTR [rsp+0x10]
    0x2567e88: mov    QWORD PTR [rsp+0x20],rax
    0x2567e8d: mov    rax,QWORD PTR [rsp+0x18]
    0x2567e92: mov    QWORD PTR [rsp+0x28],rax
    0x2567e97: test   rax,rax
    0x2567e9a: je     2567ea5
    0x2567e9c: lock add QWORD PTR [rax+0x8],0x1
    0x2567ea5: mov    rdi,QWORD PTR [r15+0x8]
    0x2567ea9: mov    rax,QWORD PTR [rdi]
    0x2567eac: call   QWORD PTR [rax+0x28]
    0x2567eaf: lea    rsi,[rsp+0x20]
    0x2567eb4: mov    rdi,r14
    0x2567eb7: mov    edx,eax
    0x2567eb9: call   1fad0d0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x2567ebe: lea    rdi,[rsp+0x20]
    0x2567ec3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2567ec8: mov    rax,QWORD PTR [rsp+0x10]
    0x2567ecd: mov    QWORD PTR [rbx],rax
    0x2567ed0: mov    rax,QWORD PTR [rsp+0x18]
    0x2567ed5: mov    QWORD PTR [rbx+0x8],rax
    0x2567ed9: xorps  xmm0,xmm0
    0x2567edc: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2567ee1: jmp    2567ee9
    0x2567ee3: xorps  xmm0,xmm0
    0x2567ee6: movups XMMWORD PTR [rbx],xmm0
    0x2567ee9: lea    rdi,[rsp+0x8]
    0x2567eee: call   1ebdc20 <GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats>::~Allocator()@plt>
    0x2567ef3: lea    rdi,[rsp+0x10]
    0x2567ef8: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2567efd: mov    rax,rbx
    0x2567f00: add    rsp,0x58
    0x2567f04: pop    rbx
    0x2567f05: pop    r12
    0x2567f07: pop    r14
    0x2567f09: pop    r15
    0x2567f0b: ret
    0x2567f0c: mov    rbx,rax
    0x2567f0f: lea    rdi,[rsp+0x20]
    0x2567f14: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2567f19: jmp    2567f20
    0x2567f1b: jmp    2567f1d
    0x2567f1d: mov    rbx,rax
    0x2567f20: lea    rdi,[rsp+0x8]
    0x2567f25: call   1ebdc20 <GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyCombats>::~Allocator()@plt>
    0x2567f2a: lea    rdi,[rsp+0x10]
    0x2567f2f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2567f34: mov    rdi,rbx
    0x2567f37: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2567dc0";
}
// XP2 pending 0x2567f40
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2567f40: push   rbp
    0x2567f41: push   r15
    0x2567f43: push   r14
    0x2567f45: push   r12
    0x2567f47: push   rbx
    0x2567f48: sub    rsp,0x10
    0x2567f4c: mov    r12d,edx
    0x2567f4f: mov    r14,rdi
    0x2567f52: mov    rbx,QWORD PTR [rsi+0x10]
    0x2567f56: mov    rbp,QWORD PTR [rsi+0x18]
    0x2567f5a: cmp    rbx,rbp
    0x2567f5d: je     2567f9a
    0x2567f5f: sub    rbp,rbx
    0x2567f62: add    rbx,0x8
    0x2567f66: mov    r15,rsp
    0x2567f69: nop    DWORD PTR [rax+0x0]
    0x2567f70: cmp    DWORD PTR [rbx-0x8],r12d
    0x2567f74: jne    2567f90
    0x2567f76: mov    rdi,r15
    0x2567f79: mov    rsi,rbx
    0x2567f7c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2567f81: cmp    QWORD PTR [rsp],0x0
    0x2567f86: jne    2567fa3
    0x2567f88: mov    rdi,r15
    0x2567f8b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2567f90: add    rbx,0x18
    0x2567f94: add    rbp,0xffffffffffffffe8
    0x2567f98: jne    2567f70
    0x2567f9a: xorps  xmm0,xmm0
    0x2567f9d: movups XMMWORD PTR [r14],xmm0
    0x2567fa1: jmp    2567fc2
    0x2567fa3: mov    rax,QWORD PTR [rsp]
    0x2567fa7: mov    QWORD PTR [r14],rax
    0x2567faa: mov    rax,QWORD PTR [rsp+0x8]
    0x2567faf: mov    QWORD PTR [r14+0x8],rax
    0x2567fb3: xorps  xmm0,xmm0
    0x2567fb6: movaps XMMWORD PTR [rsp],xmm0
    0x2567fba: mov    rdi,rsp
    0x2567fbd: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2567fc2: mov    rax,r14
    0x2567fc5: add    rsp,0x10
    0x2567fc9: pop    rbx
    0x2567fca: pop    r12
    0x2567fcc: pop    r14
    0x2567fce: pop    r15
    0x2567fd0: pop    rbp
    0x2567fd1: ret
    */
    throw "TODO: reconstruct 0x2567f40";
}
// XP2 pending 0x2568020
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyCombats>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2568020: sub    rsp,0x18
    0x2568024: mov    DWORD PTR [rsp+0x4],edx
    0x2568028: mov    rax,rsi
    0x256802b: mov    rcx,QWORD PTR [rdi+0x10]
    0x256802f: mov    rdx,QWORD PTR [rdi+0x18]
    0x2568033: cmp    rcx,rdx
    0x2568036: je     256805c
    0x2568038: nop    DWORD PTR [rax+rax*1+0x0]
    0x2568040: mov    rsi,QWORD PTR [rcx+0x10]
    0x2568044: test   rsi,rsi
    0x2568047: je     2568097
    0x2568049: mov    rsi,QWORD PTR [rsi+0x8]
    0x256804d: cmp    rsi,0xffffffffffffffff
    0x2568051: je     2568097
    0x2568053: add    rcx,0x18
    0x2568057: cmp    rdx,rcx
    0x256805a: jne    2568040
    0x256805c: mov    rcx,QWORD PTR [rdi+0x18]
    0x2568060: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2568064: jae    25680ea
    0x256806a: mov    edx,DWORD PTR [rsp+0x4]
    0x256806e: mov    DWORD PTR [rcx],edx
    0x2568070: mov    rdx,QWORD PTR [rax]
    0x2568073: mov    QWORD PTR [rcx+0x8],rdx
    0x2568077: mov    rax,QWORD PTR [rax+0x8]
    0x256807b: mov    QWORD PTR [rcx+0x10],rax
    0x256807f: test   rax,rax
    0x2568082: je     256808d
    0x2568084: lock add QWORD PTR [rax+0x10],0x1
    0x256808d: add    QWORD PTR [rdi+0x18],0x18
    0x2568092: add    rsp,0x18
    0x2568096: ret
    0x2568097: mov    edx,DWORD PTR [rsp+0x4]
    0x256809b: mov    DWORD PTR [rcx],edx
    0x256809d: mov    rdx,QWORD PTR [rax]
    0x25680a0: mov    QWORD PTR [rsp+0x8],rdx
    0x25680a5: mov    rax,QWORD PTR [rax+0x8]
    0x25680a9: mov    QWORD PTR [rsp+0x10],rax
    0x25680ae: test   rax,rax
    0x25680b1: je     25680bc
    0x25680b3: lock add QWORD PTR [rax+0x10],0x1
    0x25680bc: mov    rax,QWORD PTR [rcx+0x8]
    0x25680c0: mov    QWORD PTR [rsp+0x8],rax
    0x25680c5: mov    QWORD PTR [rcx+0x8],rdx
    0x25680c9: mov    rax,QWORD PTR [rsp+0x10]
    0x25680ce: mov    rdx,QWORD PTR [rcx+0x10]
    0x25680d2: mov    QWORD PTR [rsp+0x10],rdx
    0x25680d7: mov    QWORD PTR [rcx+0x10],rax
    0x25680db: lea    rdi,[rsp+0x8]
    0x25680e0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x25680e5: add    rsp,0x18
    0x25680e9: ret
    0x25680ea: add    rdi,0x10
    0x25680ee: lea    rsi,[rsp+0x4]
    0x25680f3: mov    rdx,rax
    0x25680f6: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x25680fb: add    rsp,0x18
    0x25680ff: ret
    */
    throw "TODO: reconstruct 0x2568020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts>
// XP2 pending 0x25684e0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts>::CollectionFactory() {
    /* XP2 assembly
    0x25684e0: push   r14
    0x25684e2: push   rbx
    0x25684e3: push   rax
    0x25684e4: mov    rbx,rdi
    0x25684e7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x25684ec: mov    rax,QWORD PTR [rip+0x15aecd5]        # 3b171c8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts>+0x86cf0>
    0x25684f3: add    rax,0x10
    0x25684f7: mov    QWORD PTR [rbx],rax
    0x25684fa: lea    rdi,[rip+0x935414]        # 2e9d915 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x81e5>
    0x2568501: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2568506: mov    DWORD PTR [rbx+0x8],eax
    0x2568509: xorps  xmm0,xmm0
    0x256850c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2568510: mov    QWORD PTR [rbx+0x20],0x0
    0x2568518: add    rsp,0x8
    0x256851c: pop    rbx
    0x256851d: pop    r14
    0x256851f: ret
    0x2568520: mov    r14,rax
    0x2568523: mov    rdi,rbx
    0x2568526: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x256852b: mov    rdi,r14
    0x256852e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25684e0";
}
// XP2 pending 0x2568610
GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts>::~CollectionFactory() {
    /* XP2 assembly
    0x2568610: push   rbx
    0x2568611: mov    rbx,rdi
    0x2568614: mov    rax,QWORD PTR [rip+0x15aebad]        # 3b171c8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts>+0x86cf0>
    0x256861b: add    rax,0x10
    0x256861f: mov    QWORD PTR [rbx],rax
    0x2568622: lea    rdi,[rbx+0x10]
    0x2568626: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x256862b: mov    rdi,rbx
    0x256862e: pop    rbx
    0x256862f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2568610";
}
// XP2 pending 0x2568640
GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts>::~CollectionFactory() {
    /* XP2 assembly
    0x2568640: push   rbx
    0x2568641: mov    rbx,rdi
    0x2568644: call   1e59a10 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts>::~CollectionFactory()@plt>
    0x2568649: mov    rdi,rbx
    0x256864c: pop    rbx
    0x256864d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2568640";
}
// XP2 pending 0x2568660
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts>::GetTypeId() const {
    /* XP2 assembly
    0x2568660: mov    eax,DWORD PTR [rdi+0x8]
    0x2568663: ret
    */
    throw "TODO: reconstruct 0x2568660";
}
// XP2 pending 0x2568670
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts>::GetTypeName() const {
    /* XP2 assembly
    0x2568670: lea    rax,[rip+0x93529e]        # 2e9d915 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x81e5>
    0x2568677: ret
    */
    throw "TODO: reconstruct 0x2568670";
}
// XP2 pending 0x2568680
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2568680: ret
    */
    throw "TODO: reconstruct 0x2568680";
}
// XP2 pending 0x2568690
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2568690: push   r15
    0x2568692: push   r14
    0x2568694: push   r12
    0x2568696: push   rbx
    0x2568697: sub    rsp,0x58
    0x256869b: mov    r15,rdx
    0x256869e: mov    r14,rsi
    0x25686a1: mov    rbx,rdi
    0x25686a4: mov    rdi,QWORD PTR [r15+0x8]
    0x25686a8: test   rdi,rdi
    0x25686ab: je     25686e8
    0x25686ad: mov    rax,QWORD PTR [rdi]
    0x25686b0: call   QWORD PTR [rax+0x28]
    0x25686b3: lea    rdi,[rsp+0x10]
    0x25686b8: mov    rsi,r14
    0x25686bb: mov    edx,eax
    0x25686bd: call   1f80f70 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts>::GetExistingCollection(int) const@plt>
    0x25686c2: cmp    QWORD PTR [rsp+0x10],0x0
    0x25686c8: je     25686f3
    0x25686ca: mov    rax,QWORD PTR [rsp+0x10]
    0x25686cf: mov    QWORD PTR [rbx],rax
    0x25686d2: mov    rax,QWORD PTR [rsp+0x18]
    0x25686d7: mov    QWORD PTR [rbx+0x8],rax
    0x25686db: xorps  xmm0,xmm0
    0x25686de: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25686e3: jmp    25687c3
    0x25686e8: xorps  xmm0,xmm0
    0x25686eb: movups XMMWORD PTR [rbx],xmm0
    0x25686ee: jmp    25687cd
    0x25686f3: lea    r12,[rsp+0x8]
    0x25686f8: mov    rdi,r12
    0x25686fb: call   1ef7a40 <GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts>::Allocator()@plt>
    0x2568700: lea    rdi,[rsp+0x30]
    0x2568705: mov    rsi,r12
    0x2568708: call   1e17780 <std::__1::shared_ptr<GameEffects::Collections::EmergencyDistricts> std::__1::shared_ptr<GameEffects::Collections::EmergencyDistricts>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts>>(GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts> const&)@plt>
    0x256870d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2568712: xorps  xmm1,xmm1
    0x2568715: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x256871a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x256871f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2568724: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2568729: lea    rdi,[rsp+0x48]
    0x256872e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2568733: lea    rdi,[rsp+0x30]
    0x2568738: call   1e43390 <std::__1::shared_ptr<GameEffects::Collections::EmergencyDistricts>::~shared_ptr()@plt>
    0x256873d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2568742: test   rdi,rdi
    0x2568745: je     25687b3
    0x2568747: mov    rax,QWORD PTR [rdi]
    0x256874a: mov    rsi,r15
    0x256874d: call   QWORD PTR [rax]
    0x256874f: test   al,al
    0x2568751: je     25687b3
    0x2568753: mov    rax,QWORD PTR [rsp+0x10]
    0x2568758: mov    QWORD PTR [rsp+0x20],rax
    0x256875d: mov    rax,QWORD PTR [rsp+0x18]
    0x2568762: mov    QWORD PTR [rsp+0x28],rax
    0x2568767: test   rax,rax
    0x256876a: je     2568775
    0x256876c: lock add QWORD PTR [rax+0x8],0x1
    0x2568775: mov    rdi,QWORD PTR [r15+0x8]
    0x2568779: mov    rax,QWORD PTR [rdi]
    0x256877c: call   QWORD PTR [rax+0x28]
    0x256877f: lea    rsi,[rsp+0x20]
    0x2568784: mov    rdi,r14
    0x2568787: mov    edx,eax
    0x2568789: call   1efa520 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x256878e: lea    rdi,[rsp+0x20]
    0x2568793: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2568798: mov    rax,QWORD PTR [rsp+0x10]
    0x256879d: mov    QWORD PTR [rbx],rax
    0x25687a0: mov    rax,QWORD PTR [rsp+0x18]
    0x25687a5: mov    QWORD PTR [rbx+0x8],rax
    0x25687a9: xorps  xmm0,xmm0
    0x25687ac: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25687b1: jmp    25687b9
    0x25687b3: xorps  xmm0,xmm0
    0x25687b6: movups XMMWORD PTR [rbx],xmm0
    0x25687b9: lea    rdi,[rsp+0x8]
    0x25687be: call   1ef8be0 <GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts>::~Allocator()@plt>
    0x25687c3: lea    rdi,[rsp+0x10]
    0x25687c8: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25687cd: mov    rax,rbx
    0x25687d0: add    rsp,0x58
    0x25687d4: pop    rbx
    0x25687d5: pop    r12
    0x25687d7: pop    r14
    0x25687d9: pop    r15
    0x25687db: ret
    0x25687dc: mov    rbx,rax
    0x25687df: lea    rdi,[rsp+0x20]
    0x25687e4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25687e9: jmp    25687f0
    0x25687eb: jmp    25687ed
    0x25687ed: mov    rbx,rax
    0x25687f0: lea    rdi,[rsp+0x8]
    0x25687f5: call   1ef8be0 <GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyDistricts>::~Allocator()@plt>
    0x25687fa: lea    rdi,[rsp+0x10]
    0x25687ff: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2568804: mov    rdi,rbx
    0x2568807: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2568690";
}
// XP2 pending 0x2568810
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2568810: push   rbp
    0x2568811: push   r15
    0x2568813: push   r14
    0x2568815: push   r12
    0x2568817: push   rbx
    0x2568818: sub    rsp,0x10
    0x256881c: mov    r12d,edx
    0x256881f: mov    r14,rdi
    0x2568822: mov    rbx,QWORD PTR [rsi+0x10]
    0x2568826: mov    rbp,QWORD PTR [rsi+0x18]
    0x256882a: cmp    rbx,rbp
    0x256882d: je     256886a
    0x256882f: sub    rbp,rbx
    0x2568832: add    rbx,0x8
    0x2568836: mov    r15,rsp
    0x2568839: nop    DWORD PTR [rax+0x0]
    0x2568840: cmp    DWORD PTR [rbx-0x8],r12d
    0x2568844: jne    2568860
    0x2568846: mov    rdi,r15
    0x2568849: mov    rsi,rbx
    0x256884c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2568851: cmp    QWORD PTR [rsp],0x0
    0x2568856: jne    2568873
    0x2568858: mov    rdi,r15
    0x256885b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2568860: add    rbx,0x18
    0x2568864: add    rbp,0xffffffffffffffe8
    0x2568868: jne    2568840
    0x256886a: xorps  xmm0,xmm0
    0x256886d: movups XMMWORD PTR [r14],xmm0
    0x2568871: jmp    2568892
    0x2568873: mov    rax,QWORD PTR [rsp]
    0x2568877: mov    QWORD PTR [r14],rax
    0x256887a: mov    rax,QWORD PTR [rsp+0x8]
    0x256887f: mov    QWORD PTR [r14+0x8],rax
    0x2568883: xorps  xmm0,xmm0
    0x2568886: movaps XMMWORD PTR [rsp],xmm0
    0x256888a: mov    rdi,rsp
    0x256888d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2568892: mov    rax,r14
    0x2568895: add    rsp,0x10
    0x2568899: pop    rbx
    0x256889a: pop    r12
    0x256889c: pop    r14
    0x256889e: pop    r15
    0x25688a0: pop    rbp
    0x25688a1: ret
    */
    throw "TODO: reconstruct 0x2568810";
}
// XP2 pending 0x25688f0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyDistricts>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x25688f0: sub    rsp,0x18
    0x25688f4: mov    DWORD PTR [rsp+0x4],edx
    0x25688f8: mov    rax,rsi
    0x25688fb: mov    rcx,QWORD PTR [rdi+0x10]
    0x25688ff: mov    rdx,QWORD PTR [rdi+0x18]
    0x2568903: cmp    rcx,rdx
    0x2568906: je     256892c
    0x2568908: nop    DWORD PTR [rax+rax*1+0x0]
    0x2568910: mov    rsi,QWORD PTR [rcx+0x10]
    0x2568914: test   rsi,rsi
    0x2568917: je     2568967
    0x2568919: mov    rsi,QWORD PTR [rsi+0x8]
    0x256891d: cmp    rsi,0xffffffffffffffff
    0x2568921: je     2568967
    0x2568923: add    rcx,0x18
    0x2568927: cmp    rdx,rcx
    0x256892a: jne    2568910
    0x256892c: mov    rcx,QWORD PTR [rdi+0x18]
    0x2568930: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2568934: jae    25689ba
    0x256893a: mov    edx,DWORD PTR [rsp+0x4]
    0x256893e: mov    DWORD PTR [rcx],edx
    0x2568940: mov    rdx,QWORD PTR [rax]
    0x2568943: mov    QWORD PTR [rcx+0x8],rdx
    0x2568947: mov    rax,QWORD PTR [rax+0x8]
    0x256894b: mov    QWORD PTR [rcx+0x10],rax
    0x256894f: test   rax,rax
    0x2568952: je     256895d
    0x2568954: lock add QWORD PTR [rax+0x10],0x1
    0x256895d: add    QWORD PTR [rdi+0x18],0x18
    0x2568962: add    rsp,0x18
    0x2568966: ret
    0x2568967: mov    edx,DWORD PTR [rsp+0x4]
    0x256896b: mov    DWORD PTR [rcx],edx
    0x256896d: mov    rdx,QWORD PTR [rax]
    0x2568970: mov    QWORD PTR [rsp+0x8],rdx
    0x2568975: mov    rax,QWORD PTR [rax+0x8]
    0x2568979: mov    QWORD PTR [rsp+0x10],rax
    0x256897e: test   rax,rax
    0x2568981: je     256898c
    0x2568983: lock add QWORD PTR [rax+0x10],0x1
    0x256898c: mov    rax,QWORD PTR [rcx+0x8]
    0x2568990: mov    QWORD PTR [rsp+0x8],rax
    0x2568995: mov    QWORD PTR [rcx+0x8],rdx
    0x2568999: mov    rax,QWORD PTR [rsp+0x10]
    0x256899e: mov    rdx,QWORD PTR [rcx+0x10]
    0x25689a2: mov    QWORD PTR [rsp+0x10],rdx
    0x25689a7: mov    QWORD PTR [rcx+0x10],rax
    0x25689ab: lea    rdi,[rsp+0x8]
    0x25689b0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x25689b5: add    rsp,0x18
    0x25689b9: ret
    0x25689ba: add    rdi,0x10
    0x25689be: lea    rsi,[rsp+0x4]
    0x25689c3: mov    rdx,rax
    0x25689c6: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x25689cb: add    rsp,0x18
    0x25689cf: ret
    */
    throw "TODO: reconstruct 0x25688f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers>
// XP2 pending 0x2568db0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers>::CollectionFactory() {
    /* XP2 assembly
    0x2568db0: push   r14
    0x2568db2: push   rbx
    0x2568db3: push   rax
    0x2568db4: mov    rbx,rdi
    0x2568db7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x2568dbc: mov    rax,QWORD PTR [rip+0x15a47e5]        # 3b0d5a8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers>+0x7d020>
    0x2568dc3: add    rax,0x10
    0x2568dc7: mov    QWORD PTR [rbx],rax
    0x2568dca: lea    rdi,[rip+0x934b63]        # 2e9d934 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8204>
    0x2568dd1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2568dd6: mov    DWORD PTR [rbx+0x8],eax
    0x2568dd9: xorps  xmm0,xmm0
    0x2568ddc: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2568de0: mov    QWORD PTR [rbx+0x20],0x0
    0x2568de8: add    rsp,0x8
    0x2568dec: pop    rbx
    0x2568ded: pop    r14
    0x2568def: ret
    0x2568df0: mov    r14,rax
    0x2568df3: mov    rdi,rbx
    0x2568df6: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x2568dfb: mov    rdi,r14
    0x2568dfe: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2568db0";
}
// XP2 pending 0x2568ee0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers>::~CollectionFactory() {
    /* XP2 assembly
    0x2568ee0: push   rbx
    0x2568ee1: mov    rbx,rdi
    0x2568ee4: mov    rax,QWORD PTR [rip+0x15a46bd]        # 3b0d5a8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers>+0x7d020>
    0x2568eeb: add    rax,0x10
    0x2568eef: mov    QWORD PTR [rbx],rax
    0x2568ef2: lea    rdi,[rbx+0x10]
    0x2568ef6: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x2568efb: mov    rdi,rbx
    0x2568efe: pop    rbx
    0x2568eff: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2568ee0";
}
// XP2 pending 0x2568f10
GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers>::~CollectionFactory() {
    /* XP2 assembly
    0x2568f10: push   rbx
    0x2568f11: mov    rbx,rdi
    0x2568f14: call   1ee9270 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers>::~CollectionFactory()@plt>
    0x2568f19: mov    rdi,rbx
    0x2568f1c: pop    rbx
    0x2568f1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2568f10";
}
// XP2 pending 0x2568f30
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers>::GetTypeId() const {
    /* XP2 assembly
    0x2568f30: mov    eax,DWORD PTR [rdi+0x8]
    0x2568f33: ret
    */
    throw "TODO: reconstruct 0x2568f30";
}
// XP2 pending 0x2568f40
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers>::GetTypeName() const {
    /* XP2 assembly
    0x2568f40: lea    rax,[rip+0x9349ed]        # 2e9d934 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8204>
    0x2568f47: ret
    */
    throw "TODO: reconstruct 0x2568f40";
}
// XP2 pending 0x2568f50
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2568f50: ret
    */
    throw "TODO: reconstruct 0x2568f50";
}
// XP2 pending 0x2568f60
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2568f60: push   r15
    0x2568f62: push   r14
    0x2568f64: push   r12
    0x2568f66: push   rbx
    0x2568f67: sub    rsp,0x58
    0x2568f6b: mov    r15,rdx
    0x2568f6e: mov    r14,rsi
    0x2568f71: mov    rbx,rdi
    0x2568f74: mov    rdi,QWORD PTR [r15+0x8]
    0x2568f78: test   rdi,rdi
    0x2568f7b: je     2568fb8
    0x2568f7d: mov    rax,QWORD PTR [rdi]
    0x2568f80: call   QWORD PTR [rax+0x28]
    0x2568f83: lea    rdi,[rsp+0x10]
    0x2568f88: mov    rsi,r14
    0x2568f8b: mov    edx,eax
    0x2568f8d: call   1e144e0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers>::GetExistingCollection(int) const@plt>
    0x2568f92: cmp    QWORD PTR [rsp+0x10],0x0
    0x2568f98: je     2568fc3
    0x2568f9a: mov    rax,QWORD PTR [rsp+0x10]
    0x2568f9f: mov    QWORD PTR [rbx],rax
    0x2568fa2: mov    rax,QWORD PTR [rsp+0x18]
    0x2568fa7: mov    QWORD PTR [rbx+0x8],rax
    0x2568fab: xorps  xmm0,xmm0
    0x2568fae: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2568fb3: jmp    2569093
    0x2568fb8: xorps  xmm0,xmm0
    0x2568fbb: movups XMMWORD PTR [rbx],xmm0
    0x2568fbe: jmp    256909d
    0x2568fc3: lea    r12,[rsp+0x8]
    0x2568fc8: mov    rdi,r12
    0x2568fcb: call   1e16810 <GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers>::Allocator()@plt>
    0x2568fd0: lea    rdi,[rsp+0x30]
    0x2568fd5: mov    rsi,r12
    0x2568fd8: call   1e3efc0 <std::__1::shared_ptr<GameEffects::Collections::EmergencyPlayers> std::__1::shared_ptr<GameEffects::Collections::EmergencyPlayers>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers>>(GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers> const&)@plt>
    0x2568fdd: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2568fe2: xorps  xmm1,xmm1
    0x2568fe5: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x2568fea: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x2568fef: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2568ff4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2568ff9: lea    rdi,[rsp+0x48]
    0x2568ffe: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2569003: lea    rdi,[rsp+0x30]
    0x2569008: call   1f054a0 <std::__1::shared_ptr<GameEffects::Collections::EmergencyPlayers>::~shared_ptr()@plt>
    0x256900d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2569012: test   rdi,rdi
    0x2569015: je     2569083
    0x2569017: mov    rax,QWORD PTR [rdi]
    0x256901a: mov    rsi,r15
    0x256901d: call   QWORD PTR [rax]
    0x256901f: test   al,al
    0x2569021: je     2569083
    0x2569023: mov    rax,QWORD PTR [rsp+0x10]
    0x2569028: mov    QWORD PTR [rsp+0x20],rax
    0x256902d: mov    rax,QWORD PTR [rsp+0x18]
    0x2569032: mov    QWORD PTR [rsp+0x28],rax
    0x2569037: test   rax,rax
    0x256903a: je     2569045
    0x256903c: lock add QWORD PTR [rax+0x8],0x1
    0x2569045: mov    rdi,QWORD PTR [r15+0x8]
    0x2569049: mov    rax,QWORD PTR [rdi]
    0x256904c: call   QWORD PTR [rax+0x28]
    0x256904f: lea    rsi,[rsp+0x20]
    0x2569054: mov    rdi,r14
    0x2569057: mov    edx,eax
    0x2569059: call   1e9e680 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x256905e: lea    rdi,[rsp+0x20]
    0x2569063: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2569068: mov    rax,QWORD PTR [rsp+0x10]
    0x256906d: mov    QWORD PTR [rbx],rax
    0x2569070: mov    rax,QWORD PTR [rsp+0x18]
    0x2569075: mov    QWORD PTR [rbx+0x8],rax
    0x2569079: xorps  xmm0,xmm0
    0x256907c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2569081: jmp    2569089
    0x2569083: xorps  xmm0,xmm0
    0x2569086: movups XMMWORD PTR [rbx],xmm0
    0x2569089: lea    rdi,[rsp+0x8]
    0x256908e: call   1ea7150 <GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers>::~Allocator()@plt>
    0x2569093: lea    rdi,[rsp+0x10]
    0x2569098: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256909d: mov    rax,rbx
    0x25690a0: add    rsp,0x58
    0x25690a4: pop    rbx
    0x25690a5: pop    r12
    0x25690a7: pop    r14
    0x25690a9: pop    r15
    0x25690ab: ret
    0x25690ac: mov    rbx,rax
    0x25690af: lea    rdi,[rsp+0x20]
    0x25690b4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25690b9: jmp    25690c0
    0x25690bb: jmp    25690bd
    0x25690bd: mov    rbx,rax
    0x25690c0: lea    rdi,[rsp+0x8]
    0x25690c5: call   1ea7150 <GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyPlayers>::~Allocator()@plt>
    0x25690ca: lea    rdi,[rsp+0x10]
    0x25690cf: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25690d4: mov    rdi,rbx
    0x25690d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2568f60";
}
// XP2 pending 0x25690e0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x25690e0: push   rbp
    0x25690e1: push   r15
    0x25690e3: push   r14
    0x25690e5: push   r12
    0x25690e7: push   rbx
    0x25690e8: sub    rsp,0x10
    0x25690ec: mov    r12d,edx
    0x25690ef: mov    r14,rdi
    0x25690f2: mov    rbx,QWORD PTR [rsi+0x10]
    0x25690f6: mov    rbp,QWORD PTR [rsi+0x18]
    0x25690fa: cmp    rbx,rbp
    0x25690fd: je     256913a
    0x25690ff: sub    rbp,rbx
    0x2569102: add    rbx,0x8
    0x2569106: mov    r15,rsp
    0x2569109: nop    DWORD PTR [rax+0x0]
    0x2569110: cmp    DWORD PTR [rbx-0x8],r12d
    0x2569114: jne    2569130
    0x2569116: mov    rdi,r15
    0x2569119: mov    rsi,rbx
    0x256911c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2569121: cmp    QWORD PTR [rsp],0x0
    0x2569126: jne    2569143
    0x2569128: mov    rdi,r15
    0x256912b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2569130: add    rbx,0x18
    0x2569134: add    rbp,0xffffffffffffffe8
    0x2569138: jne    2569110
    0x256913a: xorps  xmm0,xmm0
    0x256913d: movups XMMWORD PTR [r14],xmm0
    0x2569141: jmp    2569162
    0x2569143: mov    rax,QWORD PTR [rsp]
    0x2569147: mov    QWORD PTR [r14],rax
    0x256914a: mov    rax,QWORD PTR [rsp+0x8]
    0x256914f: mov    QWORD PTR [r14+0x8],rax
    0x2569153: xorps  xmm0,xmm0
    0x2569156: movaps XMMWORD PTR [rsp],xmm0
    0x256915a: mov    rdi,rsp
    0x256915d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2569162: mov    rax,r14
    0x2569165: add    rsp,0x10
    0x2569169: pop    rbx
    0x256916a: pop    r12
    0x256916c: pop    r14
    0x256916e: pop    r15
    0x2569170: pop    rbp
    0x2569171: ret
    */
    throw "TODO: reconstruct 0x25690e0";
}
// XP2 pending 0x25691c0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyPlayers>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x25691c0: sub    rsp,0x18
    0x25691c4: mov    DWORD PTR [rsp+0x4],edx
    0x25691c8: mov    rax,rsi
    0x25691cb: mov    rcx,QWORD PTR [rdi+0x10]
    0x25691cf: mov    rdx,QWORD PTR [rdi+0x18]
    0x25691d3: cmp    rcx,rdx
    0x25691d6: je     25691fc
    0x25691d8: nop    DWORD PTR [rax+rax*1+0x0]
    0x25691e0: mov    rsi,QWORD PTR [rcx+0x10]
    0x25691e4: test   rsi,rsi
    0x25691e7: je     2569237
    0x25691e9: mov    rsi,QWORD PTR [rsi+0x8]
    0x25691ed: cmp    rsi,0xffffffffffffffff
    0x25691f1: je     2569237
    0x25691f3: add    rcx,0x18
    0x25691f7: cmp    rdx,rcx
    0x25691fa: jne    25691e0
    0x25691fc: mov    rcx,QWORD PTR [rdi+0x18]
    0x2569200: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2569204: jae    256928a
    0x256920a: mov    edx,DWORD PTR [rsp+0x4]
    0x256920e: mov    DWORD PTR [rcx],edx
    0x2569210: mov    rdx,QWORD PTR [rax]
    0x2569213: mov    QWORD PTR [rcx+0x8],rdx
    0x2569217: mov    rax,QWORD PTR [rax+0x8]
    0x256921b: mov    QWORD PTR [rcx+0x10],rax
    0x256921f: test   rax,rax
    0x2569222: je     256922d
    0x2569224: lock add QWORD PTR [rax+0x10],0x1
    0x256922d: add    QWORD PTR [rdi+0x18],0x18
    0x2569232: add    rsp,0x18
    0x2569236: ret
    0x2569237: mov    edx,DWORD PTR [rsp+0x4]
    0x256923b: mov    DWORD PTR [rcx],edx
    0x256923d: mov    rdx,QWORD PTR [rax]
    0x2569240: mov    QWORD PTR [rsp+0x8],rdx
    0x2569245: mov    rax,QWORD PTR [rax+0x8]
    0x2569249: mov    QWORD PTR [rsp+0x10],rax
    0x256924e: test   rax,rax
    0x2569251: je     256925c
    0x2569253: lock add QWORD PTR [rax+0x10],0x1
    0x256925c: mov    rax,QWORD PTR [rcx+0x8]
    0x2569260: mov    QWORD PTR [rsp+0x8],rax
    0x2569265: mov    QWORD PTR [rcx+0x8],rdx
    0x2569269: mov    rax,QWORD PTR [rsp+0x10]
    0x256926e: mov    rdx,QWORD PTR [rcx+0x10]
    0x2569272: mov    QWORD PTR [rsp+0x10],rdx
    0x2569277: mov    QWORD PTR [rcx+0x10],rax
    0x256927b: lea    rdi,[rsp+0x8]
    0x2569280: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2569285: add    rsp,0x18
    0x2569289: ret
    0x256928a: add    rdi,0x10
    0x256928e: lea    rsi,[rsp+0x4]
    0x2569293: mov    rdx,rax
    0x2569296: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x256929b: add    rsp,0x18
    0x256929f: ret
    */
    throw "TODO: reconstruct 0x25691c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes>
// XP2 pending 0x2569680
GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes>::CollectionFactory() {
    /* XP2 assembly
    0x2569680: push   r14
    0x2569682: push   rbx
    0x2569683: push   rax
    0x2569684: mov    rbx,rdi
    0x2569687: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x256968c: mov    rax,QWORD PTR [rip+0x159c7b5]        # 3b05e48 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes>+0x75810>
    0x2569693: add    rax,0x10
    0x2569697: mov    QWORD PTR [rbx],rax
    0x256969a: lea    rdi,[rip+0x9342b0]        # 2e9d951 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8221>
    0x25696a1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25696a6: mov    DWORD PTR [rbx+0x8],eax
    0x25696a9: xorps  xmm0,xmm0
    0x25696ac: movups XMMWORD PTR [rbx+0x10],xmm0
    0x25696b0: mov    QWORD PTR [rbx+0x20],0x0
    0x25696b8: add    rsp,0x8
    0x25696bc: pop    rbx
    0x25696bd: pop    r14
    0x25696bf: ret
    0x25696c0: mov    r14,rax
    0x25696c3: mov    rdi,rbx
    0x25696c6: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x25696cb: mov    rdi,r14
    0x25696ce: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2569680";
}
// XP2 pending 0x25697b0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes>::~CollectionFactory() {
    /* XP2 assembly
    0x25697b0: push   rbx
    0x25697b1: mov    rbx,rdi
    0x25697b4: mov    rax,QWORD PTR [rip+0x159c68d]        # 3b05e48 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes>+0x75810>
    0x25697bb: add    rax,0x10
    0x25697bf: mov    QWORD PTR [rbx],rax
    0x25697c2: lea    rdi,[rbx+0x10]
    0x25697c6: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x25697cb: mov    rdi,rbx
    0x25697ce: pop    rbx
    0x25697cf: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x25697b0";
}
// XP2 pending 0x25697e0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes>::~CollectionFactory() {
    /* XP2 assembly
    0x25697e0: push   rbx
    0x25697e1: mov    rbx,rdi
    0x25697e4: call   1e76a10 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes>::~CollectionFactory()@plt>
    0x25697e9: mov    rdi,rbx
    0x25697ec: pop    rbx
    0x25697ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x25697e0";
}
// XP2 pending 0x2569800
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes>::GetTypeId() const {
    /* XP2 assembly
    0x2569800: mov    eax,DWORD PTR [rdi+0x8]
    0x2569803: ret
    */
    throw "TODO: reconstruct 0x2569800";
}
// XP2 pending 0x2569810
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes>::GetTypeName() const {
    /* XP2 assembly
    0x2569810: lea    rax,[rip+0x93413a]        # 2e9d951 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8221>
    0x2569817: ret
    */
    throw "TODO: reconstruct 0x2569810";
}
// XP2 pending 0x2569820
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2569820: ret
    */
    throw "TODO: reconstruct 0x2569820";
}
// XP2 pending 0x2569830
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2569830: push   r15
    0x2569832: push   r14
    0x2569834: push   r12
    0x2569836: push   rbx
    0x2569837: sub    rsp,0x58
    0x256983b: mov    r15,rdx
    0x256983e: mov    r14,rsi
    0x2569841: mov    rbx,rdi
    0x2569844: mov    rdi,QWORD PTR [r15+0x8]
    0x2569848: test   rdi,rdi
    0x256984b: je     2569888
    0x256984d: mov    rax,QWORD PTR [rdi]
    0x2569850: call   QWORD PTR [rax+0x28]
    0x2569853: lea    rdi,[rsp+0x10]
    0x2569858: mov    rsi,r14
    0x256985b: mov    edx,eax
    0x256985d: call   1f022f0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes>::GetExistingCollection(int) const@plt>
    0x2569862: cmp    QWORD PTR [rsp+0x10],0x0
    0x2569868: je     2569893
    0x256986a: mov    rax,QWORD PTR [rsp+0x10]
    0x256986f: mov    QWORD PTR [rbx],rax
    0x2569872: mov    rax,QWORD PTR [rsp+0x18]
    0x2569877: mov    QWORD PTR [rbx+0x8],rax
    0x256987b: xorps  xmm0,xmm0
    0x256987e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2569883: jmp    2569963
    0x2569888: xorps  xmm0,xmm0
    0x256988b: movups XMMWORD PTR [rbx],xmm0
    0x256988e: jmp    256996d
    0x2569893: lea    r12,[rsp+0x8]
    0x2569898: mov    rdi,r12
    0x256989b: call   1f1a640 <GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes>::Allocator()@plt>
    0x25698a0: lea    rdi,[rsp+0x30]
    0x25698a5: mov    rsi,r12
    0x25698a8: call   1f14050 <std::__1::shared_ptr<GameEffects::Collections::EmergencyTradeRoutes> std::__1::shared_ptr<GameEffects::Collections::EmergencyTradeRoutes>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes>>(GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes> const&)@plt>
    0x25698ad: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x25698b2: xorps  xmm1,xmm1
    0x25698b5: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x25698ba: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x25698bf: movups XMMWORD PTR [rsp+0x48],xmm1
    0x25698c4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25698c9: lea    rdi,[rsp+0x48]
    0x25698ce: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25698d3: lea    rdi,[rsp+0x30]
    0x25698d8: call   1e49630 <std::__1::shared_ptr<GameEffects::Collections::EmergencyTradeRoutes>::~shared_ptr()@plt>
    0x25698dd: mov    rdi,QWORD PTR [rsp+0x10]
    0x25698e2: test   rdi,rdi
    0x25698e5: je     2569953
    0x25698e7: mov    rax,QWORD PTR [rdi]
    0x25698ea: mov    rsi,r15
    0x25698ed: call   QWORD PTR [rax]
    0x25698ef: test   al,al
    0x25698f1: je     2569953
    0x25698f3: mov    rax,QWORD PTR [rsp+0x10]
    0x25698f8: mov    QWORD PTR [rsp+0x20],rax
    0x25698fd: mov    rax,QWORD PTR [rsp+0x18]
    0x2569902: mov    QWORD PTR [rsp+0x28],rax
    0x2569907: test   rax,rax
    0x256990a: je     2569915
    0x256990c: lock add QWORD PTR [rax+0x8],0x1
    0x2569915: mov    rdi,QWORD PTR [r15+0x8]
    0x2569919: mov    rax,QWORD PTR [rdi]
    0x256991c: call   QWORD PTR [rax+0x28]
    0x256991f: lea    rsi,[rsp+0x20]
    0x2569924: mov    rdi,r14
    0x2569927: mov    edx,eax
    0x2569929: call   1e6a9a0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x256992e: lea    rdi,[rsp+0x20]
    0x2569933: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2569938: mov    rax,QWORD PTR [rsp+0x10]
    0x256993d: mov    QWORD PTR [rbx],rax
    0x2569940: mov    rax,QWORD PTR [rsp+0x18]
    0x2569945: mov    QWORD PTR [rbx+0x8],rax
    0x2569949: xorps  xmm0,xmm0
    0x256994c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2569951: jmp    2569959
    0x2569953: xorps  xmm0,xmm0
    0x2569956: movups XMMWORD PTR [rbx],xmm0
    0x2569959: lea    rdi,[rsp+0x8]
    0x256995e: call   1f20f60 <GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes>::~Allocator()@plt>
    0x2569963: lea    rdi,[rsp+0x10]
    0x2569968: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256996d: mov    rax,rbx
    0x2569970: add    rsp,0x58
    0x2569974: pop    rbx
    0x2569975: pop    r12
    0x2569977: pop    r14
    0x2569979: pop    r15
    0x256997b: ret
    0x256997c: mov    rbx,rax
    0x256997f: lea    rdi,[rsp+0x20]
    0x2569984: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2569989: jmp    2569990
    0x256998b: jmp    256998d
    0x256998d: mov    rbx,rax
    0x2569990: lea    rdi,[rsp+0x8]
    0x2569995: call   1f20f60 <GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyTradeRoutes>::~Allocator()@plt>
    0x256999a: lea    rdi,[rsp+0x10]
    0x256999f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25699a4: mov    rdi,rbx
    0x25699a7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2569830";
}
// XP2 pending 0x25699b0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x25699b0: push   rbp
    0x25699b1: push   r15
    0x25699b3: push   r14
    0x25699b5: push   r12
    0x25699b7: push   rbx
    0x25699b8: sub    rsp,0x10
    0x25699bc: mov    r12d,edx
    0x25699bf: mov    r14,rdi
    0x25699c2: mov    rbx,QWORD PTR [rsi+0x10]
    0x25699c6: mov    rbp,QWORD PTR [rsi+0x18]
    0x25699ca: cmp    rbx,rbp
    0x25699cd: je     2569a0a
    0x25699cf: sub    rbp,rbx
    0x25699d2: add    rbx,0x8
    0x25699d6: mov    r15,rsp
    0x25699d9: nop    DWORD PTR [rax+0x0]
    0x25699e0: cmp    DWORD PTR [rbx-0x8],r12d
    0x25699e4: jne    2569a00
    0x25699e6: mov    rdi,r15
    0x25699e9: mov    rsi,rbx
    0x25699ec: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x25699f1: cmp    QWORD PTR [rsp],0x0
    0x25699f6: jne    2569a13
    0x25699f8: mov    rdi,r15
    0x25699fb: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2569a00: add    rbx,0x18
    0x2569a04: add    rbp,0xffffffffffffffe8
    0x2569a08: jne    25699e0
    0x2569a0a: xorps  xmm0,xmm0
    0x2569a0d: movups XMMWORD PTR [r14],xmm0
    0x2569a11: jmp    2569a32
    0x2569a13: mov    rax,QWORD PTR [rsp]
    0x2569a17: mov    QWORD PTR [r14],rax
    0x2569a1a: mov    rax,QWORD PTR [rsp+0x8]
    0x2569a1f: mov    QWORD PTR [r14+0x8],rax
    0x2569a23: xorps  xmm0,xmm0
    0x2569a26: movaps XMMWORD PTR [rsp],xmm0
    0x2569a2a: mov    rdi,rsp
    0x2569a2d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2569a32: mov    rax,r14
    0x2569a35: add    rsp,0x10
    0x2569a39: pop    rbx
    0x2569a3a: pop    r12
    0x2569a3c: pop    r14
    0x2569a3e: pop    r15
    0x2569a40: pop    rbp
    0x2569a41: ret
    */
    throw "TODO: reconstruct 0x25699b0";
}
// XP2 pending 0x2569a90
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2569a90: sub    rsp,0x18
    0x2569a94: mov    DWORD PTR [rsp+0x4],edx
    0x2569a98: mov    rax,rsi
    0x2569a9b: mov    rcx,QWORD PTR [rdi+0x10]
    0x2569a9f: mov    rdx,QWORD PTR [rdi+0x18]
    0x2569aa3: cmp    rcx,rdx
    0x2569aa6: je     2569acc
    0x2569aa8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2569ab0: mov    rsi,QWORD PTR [rcx+0x10]
    0x2569ab4: test   rsi,rsi
    0x2569ab7: je     2569b07
    0x2569ab9: mov    rsi,QWORD PTR [rsi+0x8]
    0x2569abd: cmp    rsi,0xffffffffffffffff
    0x2569ac1: je     2569b07
    0x2569ac3: add    rcx,0x18
    0x2569ac7: cmp    rdx,rcx
    0x2569aca: jne    2569ab0
    0x2569acc: mov    rcx,QWORD PTR [rdi+0x18]
    0x2569ad0: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2569ad4: jae    2569b5a
    0x2569ada: mov    edx,DWORD PTR [rsp+0x4]
    0x2569ade: mov    DWORD PTR [rcx],edx
    0x2569ae0: mov    rdx,QWORD PTR [rax]
    0x2569ae3: mov    QWORD PTR [rcx+0x8],rdx
    0x2569ae7: mov    rax,QWORD PTR [rax+0x8]
    0x2569aeb: mov    QWORD PTR [rcx+0x10],rax
    0x2569aef: test   rax,rax
    0x2569af2: je     2569afd
    0x2569af4: lock add QWORD PTR [rax+0x10],0x1
    0x2569afd: add    QWORD PTR [rdi+0x18],0x18
    0x2569b02: add    rsp,0x18
    0x2569b06: ret
    0x2569b07: mov    edx,DWORD PTR [rsp+0x4]
    0x2569b0b: mov    DWORD PTR [rcx],edx
    0x2569b0d: mov    rdx,QWORD PTR [rax]
    0x2569b10: mov    QWORD PTR [rsp+0x8],rdx
    0x2569b15: mov    rax,QWORD PTR [rax+0x8]
    0x2569b19: mov    QWORD PTR [rsp+0x10],rax
    0x2569b1e: test   rax,rax
    0x2569b21: je     2569b2c
    0x2569b23: lock add QWORD PTR [rax+0x10],0x1
    0x2569b2c: mov    rax,QWORD PTR [rcx+0x8]
    0x2569b30: mov    QWORD PTR [rsp+0x8],rax
    0x2569b35: mov    QWORD PTR [rcx+0x8],rdx
    0x2569b39: mov    rax,QWORD PTR [rsp+0x10]
    0x2569b3e: mov    rdx,QWORD PTR [rcx+0x10]
    0x2569b42: mov    QWORD PTR [rsp+0x10],rdx
    0x2569b47: mov    QWORD PTR [rcx+0x10],rax
    0x2569b4b: lea    rdi,[rsp+0x8]
    0x2569b50: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2569b55: add    rsp,0x18
    0x2569b59: ret
    0x2569b5a: add    rdi,0x10
    0x2569b5e: lea    rsi,[rsp+0x4]
    0x2569b63: mov    rdx,rax
    0x2569b66: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x2569b6b: add    rsp,0x18
    0x2569b6f: ret
    */
    throw "TODO: reconstruct 0x2569a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits>
// XP2 pending 0x2569fd0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits>::CollectionFactory() {
    /* XP2 assembly
    0x2569fd0: push   r14
    0x2569fd2: push   rbx
    0x2569fd3: push   rax
    0x2569fd4: mov    rbx,rdi
    0x2569fd7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x2569fdc: mov    rax,QWORD PTR [rip+0x15a70a5]        # 3b11088 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits>+0x809a0>
    0x2569fe3: add    rax,0x10
    0x2569fe7: mov    QWORD PTR [rbx],rax
    0x2569fea: lea    rdi,[rip+0x933982]        # 2e9d973 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8243>
    0x2569ff1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2569ff6: mov    DWORD PTR [rbx+0x8],eax
    0x2569ff9: xorps  xmm0,xmm0
    0x2569ffc: movups XMMWORD PTR [rbx+0x10],xmm0
    0x256a000: mov    QWORD PTR [rbx+0x20],0x0
    0x256a008: add    rsp,0x8
    0x256a00c: pop    rbx
    0x256a00d: pop    r14
    0x256a00f: ret
    0x256a010: mov    r14,rax
    0x256a013: mov    rdi,rbx
    0x256a016: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x256a01b: mov    rdi,r14
    0x256a01e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2569fd0";
}
// XP2 pending 0x256a100
GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits>::~CollectionFactory() {
    /* XP2 assembly
    0x256a100: push   rbx
    0x256a101: mov    rbx,rdi
    0x256a104: mov    rax,QWORD PTR [rip+0x15a6f7d]        # 3b11088 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits>+0x809a0>
    0x256a10b: add    rax,0x10
    0x256a10f: mov    QWORD PTR [rbx],rax
    0x256a112: lea    rdi,[rbx+0x10]
    0x256a116: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x256a11b: mov    rdi,rbx
    0x256a11e: pop    rbx
    0x256a11f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x256a100";
}
// XP2 pending 0x256a130
GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits>::~CollectionFactory() {
    /* XP2 assembly
    0x256a130: push   rbx
    0x256a131: mov    rbx,rdi
    0x256a134: call   1f73620 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits>::~CollectionFactory()@plt>
    0x256a139: mov    rdi,rbx
    0x256a13c: pop    rbx
    0x256a13d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x256a130";
}
// XP2 pending 0x256a150
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits>::GetTypeId() const {
    /* XP2 assembly
    0x256a150: mov    eax,DWORD PTR [rdi+0x8]
    0x256a153: ret
    */
    throw "TODO: reconstruct 0x256a150";
}
// XP2 pending 0x256a160
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits>::GetTypeName() const {
    /* XP2 assembly
    0x256a160: lea    rax,[rip+0x93380c]        # 2e9d973 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8243>
    0x256a167: ret
    */
    throw "TODO: reconstruct 0x256a160";
}
// XP2 pending 0x256a170
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x256a170: ret
    */
    throw "TODO: reconstruct 0x256a170";
}
// XP2 pending 0x256a180
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x256a180: push   r15
    0x256a182: push   r14
    0x256a184: push   r12
    0x256a186: push   rbx
    0x256a187: sub    rsp,0x58
    0x256a18b: mov    r15,rdx
    0x256a18e: mov    r14,rsi
    0x256a191: mov    rbx,rdi
    0x256a194: mov    rdi,QWORD PTR [r15+0x8]
    0x256a198: test   rdi,rdi
    0x256a19b: je     256a1d8
    0x256a19d: mov    rax,QWORD PTR [rdi]
    0x256a1a0: call   QWORD PTR [rax+0x28]
    0x256a1a3: lea    rdi,[rsp+0x10]
    0x256a1a8: mov    rsi,r14
    0x256a1ab: mov    edx,eax
    0x256a1ad: call   1e75c30 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits>::GetExistingCollection(int) const@plt>
    0x256a1b2: cmp    QWORD PTR [rsp+0x10],0x0
    0x256a1b8: je     256a1e3
    0x256a1ba: mov    rax,QWORD PTR [rsp+0x10]
    0x256a1bf: mov    QWORD PTR [rbx],rax
    0x256a1c2: mov    rax,QWORD PTR [rsp+0x18]
    0x256a1c7: mov    QWORD PTR [rbx+0x8],rax
    0x256a1cb: xorps  xmm0,xmm0
    0x256a1ce: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256a1d3: jmp    256a2b3
    0x256a1d8: xorps  xmm0,xmm0
    0x256a1db: movups XMMWORD PTR [rbx],xmm0
    0x256a1de: jmp    256a2bd
    0x256a1e3: lea    r12,[rsp+0x8]
    0x256a1e8: mov    rdi,r12
    0x256a1eb: call   1fa9650 <GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits>::Allocator()@plt>
    0x256a1f0: lea    rdi,[rsp+0x30]
    0x256a1f5: mov    rsi,r12
    0x256a1f8: call   1ec5860 <std::__1::shared_ptr<GameEffects::Collections::EmergencyUnits> std::__1::shared_ptr<GameEffects::Collections::EmergencyUnits>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits>>(GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits> const&)@plt>
    0x256a1fd: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x256a202: xorps  xmm1,xmm1
    0x256a205: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x256a20a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x256a20f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x256a214: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256a219: lea    rdi,[rsp+0x48]
    0x256a21e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256a223: lea    rdi,[rsp+0x30]
    0x256a228: call   1e1dc40 <std::__1::shared_ptr<GameEffects::Collections::EmergencyUnits>::~shared_ptr()@plt>
    0x256a22d: mov    rdi,QWORD PTR [rsp+0x10]
    0x256a232: test   rdi,rdi
    0x256a235: je     256a2a3
    0x256a237: mov    rax,QWORD PTR [rdi]
    0x256a23a: mov    rsi,r15
    0x256a23d: call   QWORD PTR [rax]
    0x256a23f: test   al,al
    0x256a241: je     256a2a3
    0x256a243: mov    rax,QWORD PTR [rsp+0x10]
    0x256a248: mov    QWORD PTR [rsp+0x20],rax
    0x256a24d: mov    rax,QWORD PTR [rsp+0x18]
    0x256a252: mov    QWORD PTR [rsp+0x28],rax
    0x256a257: test   rax,rax
    0x256a25a: je     256a265
    0x256a25c: lock add QWORD PTR [rax+0x8],0x1
    0x256a265: mov    rdi,QWORD PTR [r15+0x8]
    0x256a269: mov    rax,QWORD PTR [rdi]
    0x256a26c: call   QWORD PTR [rax+0x28]
    0x256a26f: lea    rsi,[rsp+0x20]
    0x256a274: mov    rdi,r14
    0x256a277: mov    edx,eax
    0x256a279: call   1e8c980 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x256a27e: lea    rdi,[rsp+0x20]
    0x256a283: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256a288: mov    rax,QWORD PTR [rsp+0x10]
    0x256a28d: mov    QWORD PTR [rbx],rax
    0x256a290: mov    rax,QWORD PTR [rsp+0x18]
    0x256a295: mov    QWORD PTR [rbx+0x8],rax
    0x256a299: xorps  xmm0,xmm0
    0x256a29c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256a2a1: jmp    256a2a9
    0x256a2a3: xorps  xmm0,xmm0
    0x256a2a6: movups XMMWORD PTR [rbx],xmm0
    0x256a2a9: lea    rdi,[rsp+0x8]
    0x256a2ae: call   1f4e660 <GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits>::~Allocator()@plt>
    0x256a2b3: lea    rdi,[rsp+0x10]
    0x256a2b8: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256a2bd: mov    rax,rbx
    0x256a2c0: add    rsp,0x58
    0x256a2c4: pop    rbx
    0x256a2c5: pop    r12
    0x256a2c7: pop    r14
    0x256a2c9: pop    r15
    0x256a2cb: ret
    0x256a2cc: mov    rbx,rax
    0x256a2cf: lea    rdi,[rsp+0x20]
    0x256a2d4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256a2d9: jmp    256a2e0
    0x256a2db: jmp    256a2dd
    0x256a2dd: mov    rbx,rax
    0x256a2e0: lea    rdi,[rsp+0x8]
    0x256a2e5: call   1f4e660 <GameEffects::Memory::Allocator<GameEffects::Collections::EmergencyUnits>::~Allocator()@plt>
    0x256a2ea: lea    rdi,[rsp+0x10]
    0x256a2ef: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256a2f4: mov    rdi,rbx
    0x256a2f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x256a180";
}
// XP2 pending 0x256a300
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x256a300: push   rbp
    0x256a301: push   r15
    0x256a303: push   r14
    0x256a305: push   r12
    0x256a307: push   rbx
    0x256a308: sub    rsp,0x10
    0x256a30c: mov    r12d,edx
    0x256a30f: mov    r14,rdi
    0x256a312: mov    rbx,QWORD PTR [rsi+0x10]
    0x256a316: mov    rbp,QWORD PTR [rsi+0x18]
    0x256a31a: cmp    rbx,rbp
    0x256a31d: je     256a35a
    0x256a31f: sub    rbp,rbx
    0x256a322: add    rbx,0x8
    0x256a326: mov    r15,rsp
    0x256a329: nop    DWORD PTR [rax+0x0]
    0x256a330: cmp    DWORD PTR [rbx-0x8],r12d
    0x256a334: jne    256a350
    0x256a336: mov    rdi,r15
    0x256a339: mov    rsi,rbx
    0x256a33c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x256a341: cmp    QWORD PTR [rsp],0x0
    0x256a346: jne    256a363
    0x256a348: mov    rdi,r15
    0x256a34b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256a350: add    rbx,0x18
    0x256a354: add    rbp,0xffffffffffffffe8
    0x256a358: jne    256a330
    0x256a35a: xorps  xmm0,xmm0
    0x256a35d: movups XMMWORD PTR [r14],xmm0
    0x256a361: jmp    256a382
    0x256a363: mov    rax,QWORD PTR [rsp]
    0x256a367: mov    QWORD PTR [r14],rax
    0x256a36a: mov    rax,QWORD PTR [rsp+0x8]
    0x256a36f: mov    QWORD PTR [r14+0x8],rax
    0x256a373: xorps  xmm0,xmm0
    0x256a376: movaps XMMWORD PTR [rsp],xmm0
    0x256a37a: mov    rdi,rsp
    0x256a37d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256a382: mov    rax,r14
    0x256a385: add    rsp,0x10
    0x256a389: pop    rbx
    0x256a38a: pop    r12
    0x256a38c: pop    r14
    0x256a38e: pop    r15
    0x256a390: pop    rbp
    0x256a391: ret
    */
    throw "TODO: reconstruct 0x256a300";
}
// XP2 pending 0x256a3e0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyUnits>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x256a3e0: sub    rsp,0x18
    0x256a3e4: mov    DWORD PTR [rsp+0x4],edx
    0x256a3e8: mov    rax,rsi
    0x256a3eb: mov    rcx,QWORD PTR [rdi+0x10]
    0x256a3ef: mov    rdx,QWORD PTR [rdi+0x18]
    0x256a3f3: cmp    rcx,rdx
    0x256a3f6: je     256a41c
    0x256a3f8: nop    DWORD PTR [rax+rax*1+0x0]
    0x256a400: mov    rsi,QWORD PTR [rcx+0x10]
    0x256a404: test   rsi,rsi
    0x256a407: je     256a457
    0x256a409: mov    rsi,QWORD PTR [rsi+0x8]
    0x256a40d: cmp    rsi,0xffffffffffffffff
    0x256a411: je     256a457
    0x256a413: add    rcx,0x18
    0x256a417: cmp    rdx,rcx
    0x256a41a: jne    256a400
    0x256a41c: mov    rcx,QWORD PTR [rdi+0x18]
    0x256a420: cmp    rcx,QWORD PTR [rdi+0x20]
    0x256a424: jae    256a4aa
    0x256a42a: mov    edx,DWORD PTR [rsp+0x4]
    0x256a42e: mov    DWORD PTR [rcx],edx
    0x256a430: mov    rdx,QWORD PTR [rax]
    0x256a433: mov    QWORD PTR [rcx+0x8],rdx
    0x256a437: mov    rax,QWORD PTR [rax+0x8]
    0x256a43b: mov    QWORD PTR [rcx+0x10],rax
    0x256a43f: test   rax,rax
    0x256a442: je     256a44d
    0x256a444: lock add QWORD PTR [rax+0x10],0x1
    0x256a44d: add    QWORD PTR [rdi+0x18],0x18
    0x256a452: add    rsp,0x18
    0x256a456: ret
    0x256a457: mov    edx,DWORD PTR [rsp+0x4]
    0x256a45b: mov    DWORD PTR [rcx],edx
    0x256a45d: mov    rdx,QWORD PTR [rax]
    0x256a460: mov    QWORD PTR [rsp+0x8],rdx
    0x256a465: mov    rax,QWORD PTR [rax+0x8]
    0x256a469: mov    QWORD PTR [rsp+0x10],rax
    0x256a46e: test   rax,rax
    0x256a471: je     256a47c
    0x256a473: lock add QWORD PTR [rax+0x10],0x1
    0x256a47c: mov    rax,QWORD PTR [rcx+0x8]
    0x256a480: mov    QWORD PTR [rsp+0x8],rax
    0x256a485: mov    QWORD PTR [rcx+0x8],rdx
    0x256a489: mov    rax,QWORD PTR [rsp+0x10]
    0x256a48e: mov    rdx,QWORD PTR [rcx+0x10]
    0x256a492: mov    QWORD PTR [rsp+0x10],rdx
    0x256a497: mov    QWORD PTR [rcx+0x10],rax
    0x256a49b: lea    rdi,[rsp+0x8]
    0x256a4a0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x256a4a5: add    rsp,0x18
    0x256a4a9: ret
    0x256a4aa: add    rdi,0x10
    0x256a4ae: lea    rsi,[rsp+0x4]
    0x256a4b3: mov    rdx,rax
    0x256a4b6: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x256a4bb: add    rsp,0x18
    0x256a4bf: ret
    */
    throw "TODO: reconstruct 0x256a3e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers>
// XP2 pending 0x245ce10
GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers>::CollectionFactory() {
    /* XP2 assembly
    0x245ce10: push   r14
    0x245ce12: push   rbx
    0x245ce13: push   rax
    0x245ce14: mov    rbx,rdi
    0x245ce17: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x245ce1c: mov    rax,QWORD PTR [rip+0x16b148d]        # 3b0e2b0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers>+0x9bac8>
    0x245ce23: add    rax,0x10
    0x245ce27: mov    QWORD PTR [rbx],rax
    0x245ce2a: lea    rdi,[rip+0xa39e7f]        # 2e96cb0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1580>
    0x245ce31: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x245ce36: mov    DWORD PTR [rbx+0x8],eax
    0x245ce39: xorps  xmm0,xmm0
    0x245ce3c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x245ce40: mov    QWORD PTR [rbx+0x20],0x0
    0x245ce48: add    rsp,0x8
    0x245ce4c: pop    rbx
    0x245ce4d: pop    r14
    0x245ce4f: ret
    0x245ce50: mov    r14,rax
    0x245ce53: mov    rdi,rbx
    0x245ce56: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x245ce5b: mov    rdi,r14
    0x245ce5e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x245ce10";
}
// XP2 pending 0x245cf40
GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers>::~CollectionFactory() {
    /* XP2 assembly
    0x245cf40: push   rbx
    0x245cf41: mov    rbx,rdi
    0x245cf44: mov    rax,QWORD PTR [rip+0x16b1365]        # 3b0e2b0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers>+0x9bac8>
    0x245cf4b: add    rax,0x10
    0x245cf4f: mov    QWORD PTR [rbx],rax
    0x245cf52: lea    rdi,[rbx+0x10]
    0x245cf56: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x245cf5b: mov    rdi,rbx
    0x245cf5e: pop    rbx
    0x245cf5f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x245cf40";
}
// XP2 pending 0x245cf70
GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers>::~CollectionFactory() {
    /* XP2 assembly
    0x245cf70: push   rbx
    0x245cf71: mov    rbx,rdi
    0x245cf74: call   1fa1350 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers>::~CollectionFactory()@plt>
    0x245cf79: mov    rdi,rbx
    0x245cf7c: pop    rbx
    0x245cf7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x245cf70";
}
// XP2 pending 0x245cf90
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers>::GetTypeId() const {
    /* XP2 assembly
    0x245cf90: mov    eax,DWORD PTR [rdi+0x8]
    0x245cf93: ret
    */
    throw "TODO: reconstruct 0x245cf90";
}
// XP2 pending 0x245cfa0
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers>::GetTypeName() const {
    /* XP2 assembly
    0x245cfa0: lea    rax,[rip+0xa39d09]        # 2e96cb0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1580>
    0x245cfa7: ret
    */
    throw "TODO: reconstruct 0x245cfa0";
}
// XP2 pending 0x245cfb0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x245cfb0: mov    rdi,rsi
    0x245cfb3: jmp    1eae6d0 <GameEffects::Collections::MajorOpposingPlayers::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x245cfb0";
}
// XP2 pending 0x245cfc0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x245cfc0: push   r15
    0x245cfc2: push   r14
    0x245cfc4: push   r12
    0x245cfc6: push   rbx
    0x245cfc7: sub    rsp,0x58
    0x245cfcb: mov    r15,rdx
    0x245cfce: mov    r14,rsi
    0x245cfd1: mov    rbx,rdi
    0x245cfd4: mov    rdi,QWORD PTR [r15+0x8]
    0x245cfd8: test   rdi,rdi
    0x245cfdb: je     245d018
    0x245cfdd: mov    rax,QWORD PTR [rdi]
    0x245cfe0: call   QWORD PTR [rax+0x28]
    0x245cfe3: lea    rdi,[rsp+0x10]
    0x245cfe8: mov    rsi,r14
    0x245cfeb: mov    edx,eax
    0x245cfed: call   1f9fb20 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers>::GetExistingCollection(int) const@plt>
    0x245cff2: cmp    QWORD PTR [rsp+0x10],0x0
    0x245cff8: je     245d023
    0x245cffa: mov    rax,QWORD PTR [rsp+0x10]
    0x245cfff: mov    QWORD PTR [rbx],rax
    0x245d002: mov    rax,QWORD PTR [rsp+0x18]
    0x245d007: mov    QWORD PTR [rbx+0x8],rax
    0x245d00b: xorps  xmm0,xmm0
    0x245d00e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245d013: jmp    245d0f3
    0x245d018: xorps  xmm0,xmm0
    0x245d01b: movups XMMWORD PTR [rbx],xmm0
    0x245d01e: jmp    245d0fd
    0x245d023: lea    r12,[rsp+0x8]
    0x245d028: mov    rdi,r12
    0x245d02b: call   1ef2030 <GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers>::Allocator()@plt>
    0x245d030: lea    rdi,[rsp+0x30]
    0x245d035: mov    rsi,r12
    0x245d038: call   1eaf180 <std::__1::shared_ptr<GameEffects::Collections::MajorOpposingPlayers> std::__1::shared_ptr<GameEffects::Collections::MajorOpposingPlayers>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers>>(GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers> const&)@plt>
    0x245d03d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x245d042: xorps  xmm1,xmm1
    0x245d045: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x245d04a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x245d04f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x245d054: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245d059: lea    rdi,[rsp+0x48]
    0x245d05e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245d063: lea    rdi,[rsp+0x30]
    0x245d068: call   1f8a0b0 <std::__1::shared_ptr<GameEffects::Collections::MajorOpposingPlayers>::~shared_ptr()@plt>
    0x245d06d: mov    rdi,QWORD PTR [rsp+0x10]
    0x245d072: test   rdi,rdi
    0x245d075: je     245d0e3
    0x245d077: mov    rax,QWORD PTR [rdi]
    0x245d07a: mov    rsi,r15
    0x245d07d: call   QWORD PTR [rax]
    0x245d07f: test   al,al
    0x245d081: je     245d0e3
    0x245d083: mov    rax,QWORD PTR [rsp+0x10]
    0x245d088: mov    QWORD PTR [rsp+0x20],rax
    0x245d08d: mov    rax,QWORD PTR [rsp+0x18]
    0x245d092: mov    QWORD PTR [rsp+0x28],rax
    0x245d097: test   rax,rax
    0x245d09a: je     245d0a5
    0x245d09c: lock add QWORD PTR [rax+0x8],0x1
    0x245d0a5: mov    rdi,QWORD PTR [r15+0x8]
    0x245d0a9: mov    rax,QWORD PTR [rdi]
    0x245d0ac: call   QWORD PTR [rax+0x28]
    0x245d0af: lea    rsi,[rsp+0x20]
    0x245d0b4: mov    rdi,r14
    0x245d0b7: mov    edx,eax
    0x245d0b9: call   1ebdfe0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x245d0be: lea    rdi,[rsp+0x20]
    0x245d0c3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245d0c8: mov    rax,QWORD PTR [rsp+0x10]
    0x245d0cd: mov    QWORD PTR [rbx],rax
    0x245d0d0: mov    rax,QWORD PTR [rsp+0x18]
    0x245d0d5: mov    QWORD PTR [rbx+0x8],rax
    0x245d0d9: xorps  xmm0,xmm0
    0x245d0dc: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245d0e1: jmp    245d0e9
    0x245d0e3: xorps  xmm0,xmm0
    0x245d0e6: movups XMMWORD PTR [rbx],xmm0
    0x245d0e9: lea    rdi,[rsp+0x8]
    0x245d0ee: call   1e38570 <GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers>::~Allocator()@plt>
    0x245d0f3: lea    rdi,[rsp+0x10]
    0x245d0f8: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245d0fd: mov    rax,rbx
    0x245d100: add    rsp,0x58
    0x245d104: pop    rbx
    0x245d105: pop    r12
    0x245d107: pop    r14
    0x245d109: pop    r15
    0x245d10b: ret
    0x245d10c: mov    rbx,rax
    0x245d10f: lea    rdi,[rsp+0x20]
    0x245d114: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245d119: jmp    245d120
    0x245d11b: jmp    245d11d
    0x245d11d: mov    rbx,rax
    0x245d120: lea    rdi,[rsp+0x8]
    0x245d125: call   1e38570 <GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingPlayers>::~Allocator()@plt>
    0x245d12a: lea    rdi,[rsp+0x10]
    0x245d12f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245d134: mov    rdi,rbx
    0x245d137: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x245cfc0";
}
// XP2 pending 0x245d140
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x245d140: push   rbp
    0x245d141: push   r15
    0x245d143: push   r14
    0x245d145: push   r12
    0x245d147: push   rbx
    0x245d148: sub    rsp,0x10
    0x245d14c: mov    r12d,edx
    0x245d14f: mov    r14,rdi
    0x245d152: mov    rbx,QWORD PTR [rsi+0x10]
    0x245d156: mov    rbp,QWORD PTR [rsi+0x18]
    0x245d15a: cmp    rbx,rbp
    0x245d15d: je     245d19a
    0x245d15f: sub    rbp,rbx
    0x245d162: add    rbx,0x8
    0x245d166: mov    r15,rsp
    0x245d169: nop    DWORD PTR [rax+0x0]
    0x245d170: cmp    DWORD PTR [rbx-0x8],r12d
    0x245d174: jne    245d190
    0x245d176: mov    rdi,r15
    0x245d179: mov    rsi,rbx
    0x245d17c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x245d181: cmp    QWORD PTR [rsp],0x0
    0x245d186: jne    245d1a3
    0x245d188: mov    rdi,r15
    0x245d18b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245d190: add    rbx,0x18
    0x245d194: add    rbp,0xffffffffffffffe8
    0x245d198: jne    245d170
    0x245d19a: xorps  xmm0,xmm0
    0x245d19d: movups XMMWORD PTR [r14],xmm0
    0x245d1a1: jmp    245d1c2
    0x245d1a3: mov    rax,QWORD PTR [rsp]
    0x245d1a7: mov    QWORD PTR [r14],rax
    0x245d1aa: mov    rax,QWORD PTR [rsp+0x8]
    0x245d1af: mov    QWORD PTR [r14+0x8],rax
    0x245d1b3: xorps  xmm0,xmm0
    0x245d1b6: movaps XMMWORD PTR [rsp],xmm0
    0x245d1ba: mov    rdi,rsp
    0x245d1bd: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245d1c2: mov    rax,r14
    0x245d1c5: add    rsp,0x10
    0x245d1c9: pop    rbx
    0x245d1ca: pop    r12
    0x245d1cc: pop    r14
    0x245d1ce: pop    r15
    0x245d1d0: pop    rbp
    0x245d1d1: ret
    */
    throw "TODO: reconstruct 0x245d140";
}
// XP2 pending 0x245d220
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingPlayers>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x245d220: sub    rsp,0x18
    0x245d224: mov    DWORD PTR [rsp+0x4],edx
    0x245d228: mov    rax,rsi
    0x245d22b: mov    rcx,QWORD PTR [rdi+0x10]
    0x245d22f: mov    rdx,QWORD PTR [rdi+0x18]
    0x245d233: cmp    rcx,rdx
    0x245d236: je     245d25c
    0x245d238: nop    DWORD PTR [rax+rax*1+0x0]
    0x245d240: mov    rsi,QWORD PTR [rcx+0x10]
    0x245d244: test   rsi,rsi
    0x245d247: je     245d297
    0x245d249: mov    rsi,QWORD PTR [rsi+0x8]
    0x245d24d: cmp    rsi,0xffffffffffffffff
    0x245d251: je     245d297
    0x245d253: add    rcx,0x18
    0x245d257: cmp    rdx,rcx
    0x245d25a: jne    245d240
    0x245d25c: mov    rcx,QWORD PTR [rdi+0x18]
    0x245d260: cmp    rcx,QWORD PTR [rdi+0x20]
    0x245d264: jae    245d2ea
    0x245d26a: mov    edx,DWORD PTR [rsp+0x4]
    0x245d26e: mov    DWORD PTR [rcx],edx
    0x245d270: mov    rdx,QWORD PTR [rax]
    0x245d273: mov    QWORD PTR [rcx+0x8],rdx
    0x245d277: mov    rax,QWORD PTR [rax+0x8]
    0x245d27b: mov    QWORD PTR [rcx+0x10],rax
    0x245d27f: test   rax,rax
    0x245d282: je     245d28d
    0x245d284: lock add QWORD PTR [rax+0x10],0x1
    0x245d28d: add    QWORD PTR [rdi+0x18],0x18
    0x245d292: add    rsp,0x18
    0x245d296: ret
    0x245d297: mov    edx,DWORD PTR [rsp+0x4]
    0x245d29b: mov    DWORD PTR [rcx],edx
    0x245d29d: mov    rdx,QWORD PTR [rax]
    0x245d2a0: mov    QWORD PTR [rsp+0x8],rdx
    0x245d2a5: mov    rax,QWORD PTR [rax+0x8]
    0x245d2a9: mov    QWORD PTR [rsp+0x10],rax
    0x245d2ae: test   rax,rax
    0x245d2b1: je     245d2bc
    0x245d2b3: lock add QWORD PTR [rax+0x10],0x1
    0x245d2bc: mov    rax,QWORD PTR [rcx+0x8]
    0x245d2c0: mov    QWORD PTR [rsp+0x8],rax
    0x245d2c5: mov    QWORD PTR [rcx+0x8],rdx
    0x245d2c9: mov    rax,QWORD PTR [rsp+0x10]
    0x245d2ce: mov    rdx,QWORD PTR [rcx+0x10]
    0x245d2d2: mov    QWORD PTR [rsp+0x10],rdx
    0x245d2d7: mov    QWORD PTR [rcx+0x10],rax
    0x245d2db: lea    rdi,[rsp+0x8]
    0x245d2e0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x245d2e5: add    rsp,0x18
    0x245d2e9: ret
    0x245d2ea: add    rdi,0x10
    0x245d2ee: lea    rsi,[rsp+0x4]
    0x245d2f3: mov    rdx,rax
    0x245d2f6: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x245d2fb: add    rsp,0x18
    0x245d2ff: ret
    */
    throw "TODO: reconstruct 0x245d220";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams>
// XP2 pending 0x245d720
GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams>::CollectionFactory() {
    /* XP2 assembly
    0x245d720: push   r14
    0x245d722: push   rbx
    0x245d723: push   rax
    0x245d724: mov    rbx,rdi
    0x245d727: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x245d72c: mov    rax,QWORD PTR [rip+0x16a92f5]        # 3b06a28 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams>+0x94190>
    0x245d733: add    rax,0x10
    0x245d737: mov    QWORD PTR [rbx],rax
    0x245d73a: lea    rdi,[rip+0xa395d5]        # 2e96d16 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x15e6>
    0x245d741: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x245d746: mov    DWORD PTR [rbx+0x8],eax
    0x245d749: xorps  xmm0,xmm0
    0x245d74c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x245d750: mov    QWORD PTR [rbx+0x20],0x0
    0x245d758: add    rsp,0x8
    0x245d75c: pop    rbx
    0x245d75d: pop    r14
    0x245d75f: ret
    0x245d760: mov    r14,rax
    0x245d763: mov    rdi,rbx
    0x245d766: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x245d76b: mov    rdi,r14
    0x245d76e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x245d720";
}
// XP2 pending 0x245d850
GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams>::~CollectionFactory() {
    /* XP2 assembly
    0x245d850: push   rbx
    0x245d851: mov    rbx,rdi
    0x245d854: mov    rax,QWORD PTR [rip+0x16a91cd]        # 3b06a28 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams>+0x94190>
    0x245d85b: add    rax,0x10
    0x245d85f: mov    QWORD PTR [rbx],rax
    0x245d862: lea    rdi,[rbx+0x10]
    0x245d866: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x245d86b: mov    rdi,rbx
    0x245d86e: pop    rbx
    0x245d86f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x245d850";
}
// XP2 pending 0x245d880
GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams>::~CollectionFactory() {
    /* XP2 assembly
    0x245d880: push   rbx
    0x245d881: mov    rbx,rdi
    0x245d884: call   1ea06c0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams>::~CollectionFactory()@plt>
    0x245d889: mov    rdi,rbx
    0x245d88c: pop    rbx
    0x245d88d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x245d880";
}
// XP2 pending 0x245d8a0
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams>::GetTypeId() const {
    /* XP2 assembly
    0x245d8a0: mov    eax,DWORD PTR [rdi+0x8]
    0x245d8a3: ret
    */
    throw "TODO: reconstruct 0x245d8a0";
}
// XP2 pending 0x245d8b0
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams>::GetTypeName() const {
    /* XP2 assembly
    0x245d8b0: lea    rax,[rip+0xa3945f]        # 2e96d16 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x15e6>
    0x245d8b7: ret
    */
    throw "TODO: reconstruct 0x245d8b0";
}
// XP2 pending 0x245d8c0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x245d8c0: mov    rdi,rsi
    0x245d8c3: jmp    1edd610 <GameEffects::Collections::MajorOpposingTeams::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x245d8c0";
}
// XP2 pending 0x245d8d0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x245d8d0: push   r15
    0x245d8d2: push   r14
    0x245d8d4: push   r12
    0x245d8d6: push   rbx
    0x245d8d7: sub    rsp,0x58
    0x245d8db: mov    r15,rdx
    0x245d8de: mov    r14,rsi
    0x245d8e1: mov    rbx,rdi
    0x245d8e4: mov    rdi,QWORD PTR [r15+0x8]
    0x245d8e8: test   rdi,rdi
    0x245d8eb: je     245d928
    0x245d8ed: mov    rax,QWORD PTR [rdi]
    0x245d8f0: call   QWORD PTR [rax+0x28]
    0x245d8f3: lea    rdi,[rsp+0x10]
    0x245d8f8: mov    rsi,r14
    0x245d8fb: mov    edx,eax
    0x245d8fd: call   1e1cb50 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams>::GetExistingCollection(int) const@plt>
    0x245d902: cmp    QWORD PTR [rsp+0x10],0x0
    0x245d908: je     245d933
    0x245d90a: mov    rax,QWORD PTR [rsp+0x10]
    0x245d90f: mov    QWORD PTR [rbx],rax
    0x245d912: mov    rax,QWORD PTR [rsp+0x18]
    0x245d917: mov    QWORD PTR [rbx+0x8],rax
    0x245d91b: xorps  xmm0,xmm0
    0x245d91e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245d923: jmp    245da03
    0x245d928: xorps  xmm0,xmm0
    0x245d92b: movups XMMWORD PTR [rbx],xmm0
    0x245d92e: jmp    245da0d
    0x245d933: lea    r12,[rsp+0x8]
    0x245d938: mov    rdi,r12
    0x245d93b: call   1f38d00 <GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams>::Allocator()@plt>
    0x245d940: lea    rdi,[rsp+0x30]
    0x245d945: mov    rsi,r12
    0x245d948: call   1fb2790 <std::__1::shared_ptr<GameEffects::Collections::MajorOpposingTeams> std::__1::shared_ptr<GameEffects::Collections::MajorOpposingTeams>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams>>(GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams> const&)@plt>
    0x245d94d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x245d952: xorps  xmm1,xmm1
    0x245d955: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x245d95a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x245d95f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x245d964: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245d969: lea    rdi,[rsp+0x48]
    0x245d96e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245d973: lea    rdi,[rsp+0x30]
    0x245d978: call   1ed2280 <std::__1::shared_ptr<GameEffects::Collections::MajorOpposingTeams>::~shared_ptr()@plt>
    0x245d97d: mov    rdi,QWORD PTR [rsp+0x10]
    0x245d982: test   rdi,rdi
    0x245d985: je     245d9f3
    0x245d987: mov    rax,QWORD PTR [rdi]
    0x245d98a: mov    rsi,r15
    0x245d98d: call   QWORD PTR [rax]
    0x245d98f: test   al,al
    0x245d991: je     245d9f3
    0x245d993: mov    rax,QWORD PTR [rsp+0x10]
    0x245d998: mov    QWORD PTR [rsp+0x20],rax
    0x245d99d: mov    rax,QWORD PTR [rsp+0x18]
    0x245d9a2: mov    QWORD PTR [rsp+0x28],rax
    0x245d9a7: test   rax,rax
    0x245d9aa: je     245d9b5
    0x245d9ac: lock add QWORD PTR [rax+0x8],0x1
    0x245d9b5: mov    rdi,QWORD PTR [r15+0x8]
    0x245d9b9: mov    rax,QWORD PTR [rdi]
    0x245d9bc: call   QWORD PTR [rax+0x28]
    0x245d9bf: lea    rsi,[rsp+0x20]
    0x245d9c4: mov    rdi,r14
    0x245d9c7: mov    edx,eax
    0x245d9c9: call   1e897b0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x245d9ce: lea    rdi,[rsp+0x20]
    0x245d9d3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245d9d8: mov    rax,QWORD PTR [rsp+0x10]
    0x245d9dd: mov    QWORD PTR [rbx],rax
    0x245d9e0: mov    rax,QWORD PTR [rsp+0x18]
    0x245d9e5: mov    QWORD PTR [rbx+0x8],rax
    0x245d9e9: xorps  xmm0,xmm0
    0x245d9ec: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245d9f1: jmp    245d9f9
    0x245d9f3: xorps  xmm0,xmm0
    0x245d9f6: movups XMMWORD PTR [rbx],xmm0
    0x245d9f9: lea    rdi,[rsp+0x8]
    0x245d9fe: call   1edd450 <GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams>::~Allocator()@plt>
    0x245da03: lea    rdi,[rsp+0x10]
    0x245da08: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245da0d: mov    rax,rbx
    0x245da10: add    rsp,0x58
    0x245da14: pop    rbx
    0x245da15: pop    r12
    0x245da17: pop    r14
    0x245da19: pop    r15
    0x245da1b: ret
    0x245da1c: mov    rbx,rax
    0x245da1f: lea    rdi,[rsp+0x20]
    0x245da24: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245da29: jmp    245da30
    0x245da2b: jmp    245da2d
    0x245da2d: mov    rbx,rax
    0x245da30: lea    rdi,[rsp+0x8]
    0x245da35: call   1edd450 <GameEffects::Memory::Allocator<GameEffects::Collections::MajorOpposingTeams>::~Allocator()@plt>
    0x245da3a: lea    rdi,[rsp+0x10]
    0x245da3f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245da44: mov    rdi,rbx
    0x245da47: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x245d8d0";
}
// XP2 pending 0x245da50
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x245da50: push   rbp
    0x245da51: push   r15
    0x245da53: push   r14
    0x245da55: push   r12
    0x245da57: push   rbx
    0x245da58: sub    rsp,0x10
    0x245da5c: mov    r12d,edx
    0x245da5f: mov    r14,rdi
    0x245da62: mov    rbx,QWORD PTR [rsi+0x10]
    0x245da66: mov    rbp,QWORD PTR [rsi+0x18]
    0x245da6a: cmp    rbx,rbp
    0x245da6d: je     245daaa
    0x245da6f: sub    rbp,rbx
    0x245da72: add    rbx,0x8
    0x245da76: mov    r15,rsp
    0x245da79: nop    DWORD PTR [rax+0x0]
    0x245da80: cmp    DWORD PTR [rbx-0x8],r12d
    0x245da84: jne    245daa0
    0x245da86: mov    rdi,r15
    0x245da89: mov    rsi,rbx
    0x245da8c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x245da91: cmp    QWORD PTR [rsp],0x0
    0x245da96: jne    245dab3
    0x245da98: mov    rdi,r15
    0x245da9b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245daa0: add    rbx,0x18
    0x245daa4: add    rbp,0xffffffffffffffe8
    0x245daa8: jne    245da80
    0x245daaa: xorps  xmm0,xmm0
    0x245daad: movups XMMWORD PTR [r14],xmm0
    0x245dab1: jmp    245dad2
    0x245dab3: mov    rax,QWORD PTR [rsp]
    0x245dab7: mov    QWORD PTR [r14],rax
    0x245daba: mov    rax,QWORD PTR [rsp+0x8]
    0x245dabf: mov    QWORD PTR [r14+0x8],rax
    0x245dac3: xorps  xmm0,xmm0
    0x245dac6: movaps XMMWORD PTR [rsp],xmm0
    0x245daca: mov    rdi,rsp
    0x245dacd: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245dad2: mov    rax,r14
    0x245dad5: add    rsp,0x10
    0x245dad9: pop    rbx
    0x245dada: pop    r12
    0x245dadc: pop    r14
    0x245dade: pop    r15
    0x245dae0: pop    rbp
    0x245dae1: ret
    */
    throw "TODO: reconstruct 0x245da50";
}
// XP2 pending 0x245db30
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorOpposingTeams>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x245db30: sub    rsp,0x18
    0x245db34: mov    DWORD PTR [rsp+0x4],edx
    0x245db38: mov    rax,rsi
    0x245db3b: mov    rcx,QWORD PTR [rdi+0x10]
    0x245db3f: mov    rdx,QWORD PTR [rdi+0x18]
    0x245db43: cmp    rcx,rdx
    0x245db46: je     245db6c
    0x245db48: nop    DWORD PTR [rax+rax*1+0x0]
    0x245db50: mov    rsi,QWORD PTR [rcx+0x10]
    0x245db54: test   rsi,rsi
    0x245db57: je     245dba7
    0x245db59: mov    rsi,QWORD PTR [rsi+0x8]
    0x245db5d: cmp    rsi,0xffffffffffffffff
    0x245db61: je     245dba7
    0x245db63: add    rcx,0x18
    0x245db67: cmp    rdx,rcx
    0x245db6a: jne    245db50
    0x245db6c: mov    rcx,QWORD PTR [rdi+0x18]
    0x245db70: cmp    rcx,QWORD PTR [rdi+0x20]
    0x245db74: jae    245dbfa
    0x245db7a: mov    edx,DWORD PTR [rsp+0x4]
    0x245db7e: mov    DWORD PTR [rcx],edx
    0x245db80: mov    rdx,QWORD PTR [rax]
    0x245db83: mov    QWORD PTR [rcx+0x8],rdx
    0x245db87: mov    rax,QWORD PTR [rax+0x8]
    0x245db8b: mov    QWORD PTR [rcx+0x10],rax
    0x245db8f: test   rax,rax
    0x245db92: je     245db9d
    0x245db94: lock add QWORD PTR [rax+0x10],0x1
    0x245db9d: add    QWORD PTR [rdi+0x18],0x18
    0x245dba2: add    rsp,0x18
    0x245dba6: ret
    0x245dba7: mov    edx,DWORD PTR [rsp+0x4]
    0x245dbab: mov    DWORD PTR [rcx],edx
    0x245dbad: mov    rdx,QWORD PTR [rax]
    0x245dbb0: mov    QWORD PTR [rsp+0x8],rdx
    0x245dbb5: mov    rax,QWORD PTR [rax+0x8]
    0x245dbb9: mov    QWORD PTR [rsp+0x10],rax
    0x245dbbe: test   rax,rax
    0x245dbc1: je     245dbcc
    0x245dbc3: lock add QWORD PTR [rax+0x10],0x1
    0x245dbcc: mov    rax,QWORD PTR [rcx+0x8]
    0x245dbd0: mov    QWORD PTR [rsp+0x8],rax
    0x245dbd5: mov    QWORD PTR [rcx+0x8],rdx
    0x245dbd9: mov    rax,QWORD PTR [rsp+0x10]
    0x245dbde: mov    rdx,QWORD PTR [rcx+0x10]
    0x245dbe2: mov    QWORD PTR [rsp+0x10],rdx
    0x245dbe7: mov    QWORD PTR [rcx+0x10],rax
    0x245dbeb: lea    rdi,[rsp+0x8]
    0x245dbf0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x245dbf5: add    rsp,0x18
    0x245dbf9: ret
    0x245dbfa: add    rdi,0x10
    0x245dbfe: lea    rsi,[rsp+0x4]
    0x245dc03: mov    rdx,rax
    0x245dc06: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x245dc0b: add    rsp,0x18
    0x245dc0f: ret
    */
    throw "TODO: reconstruct 0x245db30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers>
// XP2 pending 0x245ec40
GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers>::CollectionFactory() {
    /* XP2 assembly
    0x245ec40: push   r14
    0x245ec42: push   rbx
    0x245ec43: push   rax
    0x245ec44: mov    rbx,rdi
    0x245ec47: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x245ec4c: mov    rax,QWORD PTR [rip+0x16a751d]        # 3b06170 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers>+0x93828>
    0x245ec53: add    rax,0x10
    0x245ec57: mov    QWORD PTR [rbx],rax
    0x245ec5a: lea    rdi,[rip+0x9b50be]        # 2e13d1f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x226f>
    0x245ec61: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x245ec66: mov    DWORD PTR [rbx+0x8],eax
    0x245ec69: xorps  xmm0,xmm0
    0x245ec6c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x245ec70: mov    QWORD PTR [rbx+0x20],0x0
    0x245ec78: add    rsp,0x8
    0x245ec7c: pop    rbx
    0x245ec7d: pop    r14
    0x245ec7f: ret
    0x245ec80: mov    r14,rax
    0x245ec83: mov    rdi,rbx
    0x245ec86: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x245ec8b: mov    rdi,r14
    0x245ec8e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x245ec40";
}
// XP2 pending 0x245ed70
GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers>::~CollectionFactory() {
    /* XP2 assembly
    0x245ed70: push   rbx
    0x245ed71: mov    rbx,rdi
    0x245ed74: mov    rax,QWORD PTR [rip+0x16a73f5]        # 3b06170 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers>+0x93828>
    0x245ed7b: add    rax,0x10
    0x245ed7f: mov    QWORD PTR [rbx],rax
    0x245ed82: lea    rdi,[rbx+0x10]
    0x245ed86: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x245ed8b: mov    rdi,rbx
    0x245ed8e: pop    rbx
    0x245ed8f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x245ed70";
}
// XP2 pending 0x245eda0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers>::~CollectionFactory() {
    /* XP2 assembly
    0x245eda0: push   rbx
    0x245eda1: mov    rbx,rdi
    0x245eda4: call   1ee02d0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers>::~CollectionFactory()@plt>
    0x245eda9: mov    rdi,rbx
    0x245edac: pop    rbx
    0x245edad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x245eda0";
}
// XP2 pending 0x245edc0
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers>::GetTypeId() const {
    /* XP2 assembly
    0x245edc0: mov    eax,DWORD PTR [rdi+0x8]
    0x245edc3: ret
    */
    throw "TODO: reconstruct 0x245edc0";
}
// XP2 pending 0x245edd0
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers>::GetTypeName() const {
    /* XP2 assembly
    0x245edd0: lea    rax,[rip+0x9b4f48]        # 2e13d1f <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x226f>
    0x245edd7: ret
    */
    throw "TODO: reconstruct 0x245edd0";
}
// XP2 pending 0x245ede0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x245ede0: ret
    */
    throw "TODO: reconstruct 0x245ede0";
}
// XP2 pending 0x245edf0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x245edf0: push   r15
    0x245edf2: push   r14
    0x245edf4: push   r12
    0x245edf6: push   rbx
    0x245edf7: sub    rsp,0x58
    0x245edfb: mov    r15,rdx
    0x245edfe: mov    r14,rsi
    0x245ee01: mov    rbx,rdi
    0x245ee04: mov    rdi,QWORD PTR [r15+0x8]
    0x245ee08: test   rdi,rdi
    0x245ee0b: je     245ee48
    0x245ee0d: mov    rax,QWORD PTR [rdi]
    0x245ee10: call   QWORD PTR [rax+0x28]
    0x245ee13: lea    rdi,[rsp+0x10]
    0x245ee18: mov    rsi,r14
    0x245ee1b: mov    edx,eax
    0x245ee1d: call   1e671c0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers>::GetExistingCollection(int) const@plt>
    0x245ee22: cmp    QWORD PTR [rsp+0x10],0x0
    0x245ee28: je     245ee53
    0x245ee2a: mov    rax,QWORD PTR [rsp+0x10]
    0x245ee2f: mov    QWORD PTR [rbx],rax
    0x245ee32: mov    rax,QWORD PTR [rsp+0x18]
    0x245ee37: mov    QWORD PTR [rbx+0x8],rax
    0x245ee3b: xorps  xmm0,xmm0
    0x245ee3e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245ee43: jmp    245ef23
    0x245ee48: xorps  xmm0,xmm0
    0x245ee4b: movups XMMWORD PTR [rbx],xmm0
    0x245ee4e: jmp    245ef2d
    0x245ee53: lea    r12,[rsp+0x8]
    0x245ee58: mov    rdi,r12
    0x245ee5b: call   1edbb90 <GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers>::Allocator()@plt>
    0x245ee60: lea    rdi,[rsp+0x30]
    0x245ee65: mov    rsi,r12
    0x245ee68: call   1e9fef0 <std::__1::shared_ptr<GameEffects::Collections::MajorPlayers> std::__1::shared_ptr<GameEffects::Collections::MajorPlayers>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers>>(GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers> const&)@plt>
    0x245ee6d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x245ee72: xorps  xmm1,xmm1
    0x245ee75: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x245ee7a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x245ee7f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x245ee84: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245ee89: lea    rdi,[rsp+0x48]
    0x245ee8e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245ee93: lea    rdi,[rsp+0x30]
    0x245ee98: call   1e2b480 <std::__1::shared_ptr<GameEffects::Collections::MajorPlayers>::~shared_ptr()@plt>
    0x245ee9d: mov    rdi,QWORD PTR [rsp+0x10]
    0x245eea2: test   rdi,rdi
    0x245eea5: je     245ef13
    0x245eea7: mov    rax,QWORD PTR [rdi]
    0x245eeaa: mov    rsi,r15
    0x245eead: call   QWORD PTR [rax]
    0x245eeaf: test   al,al
    0x245eeb1: je     245ef13
    0x245eeb3: mov    rax,QWORD PTR [rsp+0x10]
    0x245eeb8: mov    QWORD PTR [rsp+0x20],rax
    0x245eebd: mov    rax,QWORD PTR [rsp+0x18]
    0x245eec2: mov    QWORD PTR [rsp+0x28],rax
    0x245eec7: test   rax,rax
    0x245eeca: je     245eed5
    0x245eecc: lock add QWORD PTR [rax+0x8],0x1
    0x245eed5: mov    rdi,QWORD PTR [r15+0x8]
    0x245eed9: mov    rax,QWORD PTR [rdi]
    0x245eedc: call   QWORD PTR [rax+0x28]
    0x245eedf: lea    rsi,[rsp+0x20]
    0x245eee4: mov    rdi,r14
    0x245eee7: mov    edx,eax
    0x245eee9: call   1e24dc0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x245eeee: lea    rdi,[rsp+0x20]
    0x245eef3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245eef8: mov    rax,QWORD PTR [rsp+0x10]
    0x245eefd: mov    QWORD PTR [rbx],rax
    0x245ef00: mov    rax,QWORD PTR [rsp+0x18]
    0x245ef05: mov    QWORD PTR [rbx+0x8],rax
    0x245ef09: xorps  xmm0,xmm0
    0x245ef0c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245ef11: jmp    245ef19
    0x245ef13: xorps  xmm0,xmm0
    0x245ef16: movups XMMWORD PTR [rbx],xmm0
    0x245ef19: lea    rdi,[rsp+0x8]
    0x245ef1e: call   1f1f7f0 <GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers>::~Allocator()@plt>
    0x245ef23: lea    rdi,[rsp+0x10]
    0x245ef28: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245ef2d: mov    rax,rbx
    0x245ef30: add    rsp,0x58
    0x245ef34: pop    rbx
    0x245ef35: pop    r12
    0x245ef37: pop    r14
    0x245ef39: pop    r15
    0x245ef3b: ret
    0x245ef3c: mov    rbx,rax
    0x245ef3f: lea    rdi,[rsp+0x20]
    0x245ef44: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245ef49: jmp    245ef50
    0x245ef4b: jmp    245ef4d
    0x245ef4d: mov    rbx,rax
    0x245ef50: lea    rdi,[rsp+0x8]
    0x245ef55: call   1f1f7f0 <GameEffects::Memory::Allocator<GameEffects::Collections::MajorPlayers>::~Allocator()@plt>
    0x245ef5a: lea    rdi,[rsp+0x10]
    0x245ef5f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245ef64: mov    rdi,rbx
    0x245ef67: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x245edf0";
}
// XP2 pending 0x245ef70
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x245ef70: push   rbp
    0x245ef71: push   r15
    0x245ef73: push   r14
    0x245ef75: push   r12
    0x245ef77: push   rbx
    0x245ef78: sub    rsp,0x10
    0x245ef7c: mov    r12d,edx
    0x245ef7f: mov    r14,rdi
    0x245ef82: mov    rbx,QWORD PTR [rsi+0x10]
    0x245ef86: mov    rbp,QWORD PTR [rsi+0x18]
    0x245ef8a: cmp    rbx,rbp
    0x245ef8d: je     245efca
    0x245ef8f: sub    rbp,rbx
    0x245ef92: add    rbx,0x8
    0x245ef96: mov    r15,rsp
    0x245ef99: nop    DWORD PTR [rax+0x0]
    0x245efa0: cmp    DWORD PTR [rbx-0x8],r12d
    0x245efa4: jne    245efc0
    0x245efa6: mov    rdi,r15
    0x245efa9: mov    rsi,rbx
    0x245efac: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x245efb1: cmp    QWORD PTR [rsp],0x0
    0x245efb6: jne    245efd3
    0x245efb8: mov    rdi,r15
    0x245efbb: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245efc0: add    rbx,0x18
    0x245efc4: add    rbp,0xffffffffffffffe8
    0x245efc8: jne    245efa0
    0x245efca: xorps  xmm0,xmm0
    0x245efcd: movups XMMWORD PTR [r14],xmm0
    0x245efd1: jmp    245eff2
    0x245efd3: mov    rax,QWORD PTR [rsp]
    0x245efd7: mov    QWORD PTR [r14],rax
    0x245efda: mov    rax,QWORD PTR [rsp+0x8]
    0x245efdf: mov    QWORD PTR [r14+0x8],rax
    0x245efe3: xorps  xmm0,xmm0
    0x245efe6: movaps XMMWORD PTR [rsp],xmm0
    0x245efea: mov    rdi,rsp
    0x245efed: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245eff2: mov    rax,r14
    0x245eff5: add    rsp,0x10
    0x245eff9: pop    rbx
    0x245effa: pop    r12
    0x245effc: pop    r14
    0x245effe: pop    r15
    0x245f000: pop    rbp
    0x245f001: ret
    */
    throw "TODO: reconstruct 0x245ef70";
}
// XP2 pending 0x245f050
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorPlayers>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x245f050: sub    rsp,0x18
    0x245f054: mov    DWORD PTR [rsp+0x4],edx
    0x245f058: mov    rax,rsi
    0x245f05b: mov    rcx,QWORD PTR [rdi+0x10]
    0x245f05f: mov    rdx,QWORD PTR [rdi+0x18]
    0x245f063: cmp    rcx,rdx
    0x245f066: je     245f08c
    0x245f068: nop    DWORD PTR [rax+rax*1+0x0]
    0x245f070: mov    rsi,QWORD PTR [rcx+0x10]
    0x245f074: test   rsi,rsi
    0x245f077: je     245f0c7
    0x245f079: mov    rsi,QWORD PTR [rsi+0x8]
    0x245f07d: cmp    rsi,0xffffffffffffffff
    0x245f081: je     245f0c7
    0x245f083: add    rcx,0x18
    0x245f087: cmp    rdx,rcx
    0x245f08a: jne    245f070
    0x245f08c: mov    rcx,QWORD PTR [rdi+0x18]
    0x245f090: cmp    rcx,QWORD PTR [rdi+0x20]
    0x245f094: jae    245f11a
    0x245f09a: mov    edx,DWORD PTR [rsp+0x4]
    0x245f09e: mov    DWORD PTR [rcx],edx
    0x245f0a0: mov    rdx,QWORD PTR [rax]
    0x245f0a3: mov    QWORD PTR [rcx+0x8],rdx
    0x245f0a7: mov    rax,QWORD PTR [rax+0x8]
    0x245f0ab: mov    QWORD PTR [rcx+0x10],rax
    0x245f0af: test   rax,rax
    0x245f0b2: je     245f0bd
    0x245f0b4: lock add QWORD PTR [rax+0x10],0x1
    0x245f0bd: add    QWORD PTR [rdi+0x18],0x18
    0x245f0c2: add    rsp,0x18
    0x245f0c6: ret
    0x245f0c7: mov    edx,DWORD PTR [rsp+0x4]
    0x245f0cb: mov    DWORD PTR [rcx],edx
    0x245f0cd: mov    rdx,QWORD PTR [rax]
    0x245f0d0: mov    QWORD PTR [rsp+0x8],rdx
    0x245f0d5: mov    rax,QWORD PTR [rax+0x8]
    0x245f0d9: mov    QWORD PTR [rsp+0x10],rax
    0x245f0de: test   rax,rax
    0x245f0e1: je     245f0ec
    0x245f0e3: lock add QWORD PTR [rax+0x10],0x1
    0x245f0ec: mov    rax,QWORD PTR [rcx+0x8]
    0x245f0f0: mov    QWORD PTR [rsp+0x8],rax
    0x245f0f5: mov    QWORD PTR [rcx+0x8],rdx
    0x245f0f9: mov    rax,QWORD PTR [rsp+0x10]
    0x245f0fe: mov    rdx,QWORD PTR [rcx+0x10]
    0x245f102: mov    QWORD PTR [rsp+0x10],rdx
    0x245f107: mov    QWORD PTR [rcx+0x10],rax
    0x245f10b: lea    rdi,[rsp+0x8]
    0x245f110: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x245f115: add    rsp,0x18
    0x245f119: ret
    0x245f11a: add    rdi,0x10
    0x245f11e: lea    rsi,[rsp+0x4]
    0x245f123: mov    rdx,rax
    0x245f126: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x245f12b: add    rsp,0x18
    0x245f12f: ret
    */
    throw "TODO: reconstruct 0x245f050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams>
// XP2 pending 0x245f540
GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams>::CollectionFactory() {
    /* XP2 assembly
    0x245f540: push   r14
    0x245f542: push   rbx
    0x245f543: push   rax
    0x245f544: mov    rbx,rdi
    0x245f547: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x245f54c: mov    rax,QWORD PTR [rip+0x16af175]        # 3b0e6c8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams>+0x9bcd0>
    0x245f553: add    rax,0x10
    0x245f557: mov    QWORD PTR [rbx],rax
    0x245f55a: lea    rdi,[rip+0xa3781f]        # 2e96d80 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1650>
    0x245f561: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x245f566: mov    DWORD PTR [rbx+0x8],eax
    0x245f569: xorps  xmm0,xmm0
    0x245f56c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x245f570: mov    QWORD PTR [rbx+0x20],0x0
    0x245f578: add    rsp,0x8
    0x245f57c: pop    rbx
    0x245f57d: pop    r14
    0x245f57f: ret
    0x245f580: mov    r14,rax
    0x245f583: mov    rdi,rbx
    0x245f586: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x245f58b: mov    rdi,r14
    0x245f58e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x245f540";
}
// XP2 pending 0x245f670
GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams>::~CollectionFactory() {
    /* XP2 assembly
    0x245f670: push   rbx
    0x245f671: mov    rbx,rdi
    0x245f674: mov    rax,QWORD PTR [rip+0x16af04d]        # 3b0e6c8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams>+0x9bcd0>
    0x245f67b: add    rax,0x10
    0x245f67f: mov    QWORD PTR [rbx],rax
    0x245f682: lea    rdi,[rbx+0x10]
    0x245f686: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x245f68b: mov    rdi,rbx
    0x245f68e: pop    rbx
    0x245f68f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x245f670";
}
// XP2 pending 0x245f6a0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams>::~CollectionFactory() {
    /* XP2 assembly
    0x245f6a0: push   rbx
    0x245f6a1: mov    rbx,rdi
    0x245f6a4: call   1e6be00 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams>::~CollectionFactory()@plt>
    0x245f6a9: mov    rdi,rbx
    0x245f6ac: pop    rbx
    0x245f6ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x245f6a0";
}
// XP2 pending 0x245f6c0
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams>::GetTypeId() const {
    /* XP2 assembly
    0x245f6c0: mov    eax,DWORD PTR [rdi+0x8]
    0x245f6c3: ret
    */
    throw "TODO: reconstruct 0x245f6c0";
}
// XP2 pending 0x245f6d0
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams>::GetTypeName() const {
    /* XP2 assembly
    0x245f6d0: lea    rax,[rip+0xa376a9]        # 2e96d80 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1650>
    0x245f6d7: ret
    */
    throw "TODO: reconstruct 0x245f6d0";
}
// XP2 pending 0x245f6e0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x245f6e0: ret
    */
    throw "TODO: reconstruct 0x245f6e0";
}
// XP2 pending 0x245f6f0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x245f6f0: push   r15
    0x245f6f2: push   r14
    0x245f6f4: push   r12
    0x245f6f6: push   rbx
    0x245f6f7: sub    rsp,0x58
    0x245f6fb: mov    r15,rdx
    0x245f6fe: mov    r14,rsi
    0x245f701: mov    rbx,rdi
    0x245f704: mov    rdi,QWORD PTR [r15+0x8]
    0x245f708: test   rdi,rdi
    0x245f70b: je     245f748
    0x245f70d: mov    rax,QWORD PTR [rdi]
    0x245f710: call   QWORD PTR [rax+0x28]
    0x245f713: lea    rdi,[rsp+0x10]
    0x245f718: mov    rsi,r14
    0x245f71b: mov    edx,eax
    0x245f71d: call   1eea410 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams>::GetExistingCollection(int) const@plt>
    0x245f722: cmp    QWORD PTR [rsp+0x10],0x0
    0x245f728: je     245f753
    0x245f72a: mov    rax,QWORD PTR [rsp+0x10]
    0x245f72f: mov    QWORD PTR [rbx],rax
    0x245f732: mov    rax,QWORD PTR [rsp+0x18]
    0x245f737: mov    QWORD PTR [rbx+0x8],rax
    0x245f73b: xorps  xmm0,xmm0
    0x245f73e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245f743: jmp    245f823
    0x245f748: xorps  xmm0,xmm0
    0x245f74b: movups XMMWORD PTR [rbx],xmm0
    0x245f74e: jmp    245f82d
    0x245f753: lea    r12,[rsp+0x8]
    0x245f758: mov    rdi,r12
    0x245f75b: call   1f30920 <GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams>::Allocator()@plt>
    0x245f760: lea    rdi,[rsp+0x30]
    0x245f765: mov    rsi,r12
    0x245f768: call   1f51d10 <std::__1::shared_ptr<GameEffects::Collections::MajorTeams> std::__1::shared_ptr<GameEffects::Collections::MajorTeams>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams>>(GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams> const&)@plt>
    0x245f76d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x245f772: xorps  xmm1,xmm1
    0x245f775: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x245f77a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x245f77f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x245f784: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245f789: lea    rdi,[rsp+0x48]
    0x245f78e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245f793: lea    rdi,[rsp+0x30]
    0x245f798: call   1e191e0 <std::__1::shared_ptr<GameEffects::Collections::MajorTeams>::~shared_ptr()@plt>
    0x245f79d: mov    rdi,QWORD PTR [rsp+0x10]
    0x245f7a2: test   rdi,rdi
    0x245f7a5: je     245f813
    0x245f7a7: mov    rax,QWORD PTR [rdi]
    0x245f7aa: mov    rsi,r15
    0x245f7ad: call   QWORD PTR [rax]
    0x245f7af: test   al,al
    0x245f7b1: je     245f813
    0x245f7b3: mov    rax,QWORD PTR [rsp+0x10]
    0x245f7b8: mov    QWORD PTR [rsp+0x20],rax
    0x245f7bd: mov    rax,QWORD PTR [rsp+0x18]
    0x245f7c2: mov    QWORD PTR [rsp+0x28],rax
    0x245f7c7: test   rax,rax
    0x245f7ca: je     245f7d5
    0x245f7cc: lock add QWORD PTR [rax+0x8],0x1
    0x245f7d5: mov    rdi,QWORD PTR [r15+0x8]
    0x245f7d9: mov    rax,QWORD PTR [rdi]
    0x245f7dc: call   QWORD PTR [rax+0x28]
    0x245f7df: lea    rsi,[rsp+0x20]
    0x245f7e4: mov    rdi,r14
    0x245f7e7: mov    edx,eax
    0x245f7e9: call   1e15780 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x245f7ee: lea    rdi,[rsp+0x20]
    0x245f7f3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245f7f8: mov    rax,QWORD PTR [rsp+0x10]
    0x245f7fd: mov    QWORD PTR [rbx],rax
    0x245f800: mov    rax,QWORD PTR [rsp+0x18]
    0x245f805: mov    QWORD PTR [rbx+0x8],rax
    0x245f809: xorps  xmm0,xmm0
    0x245f80c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x245f811: jmp    245f819
    0x245f813: xorps  xmm0,xmm0
    0x245f816: movups XMMWORD PTR [rbx],xmm0
    0x245f819: lea    rdi,[rsp+0x8]
    0x245f81e: call   1fa1730 <GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams>::~Allocator()@plt>
    0x245f823: lea    rdi,[rsp+0x10]
    0x245f828: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245f82d: mov    rax,rbx
    0x245f830: add    rsp,0x58
    0x245f834: pop    rbx
    0x245f835: pop    r12
    0x245f837: pop    r14
    0x245f839: pop    r15
    0x245f83b: ret
    0x245f83c: mov    rbx,rax
    0x245f83f: lea    rdi,[rsp+0x20]
    0x245f844: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245f849: jmp    245f850
    0x245f84b: jmp    245f84d
    0x245f84d: mov    rbx,rax
    0x245f850: lea    rdi,[rsp+0x8]
    0x245f855: call   1fa1730 <GameEffects::Memory::Allocator<GameEffects::Collections::MajorTeams>::~Allocator()@plt>
    0x245f85a: lea    rdi,[rsp+0x10]
    0x245f85f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245f864: mov    rdi,rbx
    0x245f867: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x245f6f0";
}
// XP2 pending 0x245f870
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x245f870: push   rbp
    0x245f871: push   r15
    0x245f873: push   r14
    0x245f875: push   r12
    0x245f877: push   rbx
    0x245f878: sub    rsp,0x10
    0x245f87c: mov    r12d,edx
    0x245f87f: mov    r14,rdi
    0x245f882: mov    rbx,QWORD PTR [rsi+0x10]
    0x245f886: mov    rbp,QWORD PTR [rsi+0x18]
    0x245f88a: cmp    rbx,rbp
    0x245f88d: je     245f8ca
    0x245f88f: sub    rbp,rbx
    0x245f892: add    rbx,0x8
    0x245f896: mov    r15,rsp
    0x245f899: nop    DWORD PTR [rax+0x0]
    0x245f8a0: cmp    DWORD PTR [rbx-0x8],r12d
    0x245f8a4: jne    245f8c0
    0x245f8a6: mov    rdi,r15
    0x245f8a9: mov    rsi,rbx
    0x245f8ac: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x245f8b1: cmp    QWORD PTR [rsp],0x0
    0x245f8b6: jne    245f8d3
    0x245f8b8: mov    rdi,r15
    0x245f8bb: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245f8c0: add    rbx,0x18
    0x245f8c4: add    rbp,0xffffffffffffffe8
    0x245f8c8: jne    245f8a0
    0x245f8ca: xorps  xmm0,xmm0
    0x245f8cd: movups XMMWORD PTR [r14],xmm0
    0x245f8d1: jmp    245f8f2
    0x245f8d3: mov    rax,QWORD PTR [rsp]
    0x245f8d7: mov    QWORD PTR [r14],rax
    0x245f8da: mov    rax,QWORD PTR [rsp+0x8]
    0x245f8df: mov    QWORD PTR [r14+0x8],rax
    0x245f8e3: xorps  xmm0,xmm0
    0x245f8e6: movaps XMMWORD PTR [rsp],xmm0
    0x245f8ea: mov    rdi,rsp
    0x245f8ed: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x245f8f2: mov    rax,r14
    0x245f8f5: add    rsp,0x10
    0x245f8f9: pop    rbx
    0x245f8fa: pop    r12
    0x245f8fc: pop    r14
    0x245f8fe: pop    r15
    0x245f900: pop    rbp
    0x245f901: ret
    */
    throw "TODO: reconstruct 0x245f870";
}
// XP2 pending 0x245f950
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::MajorTeams>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x245f950: sub    rsp,0x18
    0x245f954: mov    DWORD PTR [rsp+0x4],edx
    0x245f958: mov    rax,rsi
    0x245f95b: mov    rcx,QWORD PTR [rdi+0x10]
    0x245f95f: mov    rdx,QWORD PTR [rdi+0x18]
    0x245f963: cmp    rcx,rdx
    0x245f966: je     245f98c
    0x245f968: nop    DWORD PTR [rax+rax*1+0x0]
    0x245f970: mov    rsi,QWORD PTR [rcx+0x10]
    0x245f974: test   rsi,rsi
    0x245f977: je     245f9c7
    0x245f979: mov    rsi,QWORD PTR [rsi+0x8]
    0x245f97d: cmp    rsi,0xffffffffffffffff
    0x245f981: je     245f9c7
    0x245f983: add    rcx,0x18
    0x245f987: cmp    rdx,rcx
    0x245f98a: jne    245f970
    0x245f98c: mov    rcx,QWORD PTR [rdi+0x18]
    0x245f990: cmp    rcx,QWORD PTR [rdi+0x20]
    0x245f994: jae    245fa1a
    0x245f99a: mov    edx,DWORD PTR [rsp+0x4]
    0x245f99e: mov    DWORD PTR [rcx],edx
    0x245f9a0: mov    rdx,QWORD PTR [rax]
    0x245f9a3: mov    QWORD PTR [rcx+0x8],rdx
    0x245f9a7: mov    rax,QWORD PTR [rax+0x8]
    0x245f9ab: mov    QWORD PTR [rcx+0x10],rax
    0x245f9af: test   rax,rax
    0x245f9b2: je     245f9bd
    0x245f9b4: lock add QWORD PTR [rax+0x10],0x1
    0x245f9bd: add    QWORD PTR [rdi+0x18],0x18
    0x245f9c2: add    rsp,0x18
    0x245f9c6: ret
    0x245f9c7: mov    edx,DWORD PTR [rsp+0x4]
    0x245f9cb: mov    DWORD PTR [rcx],edx
    0x245f9cd: mov    rdx,QWORD PTR [rax]
    0x245f9d0: mov    QWORD PTR [rsp+0x8],rdx
    0x245f9d5: mov    rax,QWORD PTR [rax+0x8]
    0x245f9d9: mov    QWORD PTR [rsp+0x10],rax
    0x245f9de: test   rax,rax
    0x245f9e1: je     245f9ec
    0x245f9e3: lock add QWORD PTR [rax+0x10],0x1
    0x245f9ec: mov    rax,QWORD PTR [rcx+0x8]
    0x245f9f0: mov    QWORD PTR [rsp+0x8],rax
    0x245f9f5: mov    QWORD PTR [rcx+0x8],rdx
    0x245f9f9: mov    rax,QWORD PTR [rsp+0x10]
    0x245f9fe: mov    rdx,QWORD PTR [rcx+0x10]
    0x245fa02: mov    QWORD PTR [rsp+0x10],rdx
    0x245fa07: mov    QWORD PTR [rcx+0x10],rax
    0x245fa0b: lea    rdi,[rsp+0x8]
    0x245fa10: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x245fa15: add    rsp,0x18
    0x245fa19: ret
    0x245fa1a: add    rdi,0x10
    0x245fa1e: lea    rsi,[rsp+0x4]
    0x245fa23: mov    rdx,rax
    0x245fa26: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x245fa2b: add    rsp,0x18
    0x245fa2f: ret
    */
    throw "TODO: reconstruct 0x245f950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner>
// XP2 pending 0x243de70
GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner>::CollectionFactory() {
    /* XP2 assembly
    0x243de70: push   r14
    0x243de72: push   rbx
    0x243de73: push   rax
    0x243de74: mov    rbx,rdi
    0x243de77: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x243de7c: mov    rax,QWORD PTR [rip+0x16e063d]        # 3b1e4c0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner>+0xad7e0>
    0x243de83: add    rax,0x10
    0x243de87: mov    QWORD PTR [rbx],rax
    0x243de8a: lea    rdi,[rip+0x9d5ec0]        # 2e13d51 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x22a1>
    0x243de91: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x243de96: mov    DWORD PTR [rbx+0x8],eax
    0x243de99: xorps  xmm0,xmm0
    0x243de9c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x243dea0: mov    QWORD PTR [rbx+0x20],0x0
    0x243dea8: add    rsp,0x8
    0x243deac: pop    rbx
    0x243dead: pop    r14
    0x243deaf: ret
    0x243deb0: mov    r14,rax
    0x243deb3: mov    rdi,rbx
    0x243deb6: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x243debb: mov    rdi,r14
    0x243debe: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x243de70";
}
// XP2 pending 0x243e140
GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner>::~CollectionFactory() {
    /* XP2 assembly
    0x243e140: push   rbx
    0x243e141: mov    rbx,rdi
    0x243e144: mov    rax,QWORD PTR [rip+0x16e0375]        # 3b1e4c0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner>+0xad7e0>
    0x243e14b: add    rax,0x10
    0x243e14f: mov    QWORD PTR [rbx],rax
    0x243e152: lea    rdi,[rbx+0x10]
    0x243e156: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x243e15b: mov    rdi,rbx
    0x243e15e: pop    rbx
    0x243e15f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x243e140";
}
// XP2 pending 0x243e170
GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner>::~CollectionFactory() {
    /* XP2 assembly
    0x243e170: push   rbx
    0x243e171: mov    rbx,rdi
    0x243e174: call   1e2a200 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner>::~CollectionFactory()@plt>
    0x243e179: mov    rdi,rbx
    0x243e17c: pop    rbx
    0x243e17d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x243e170";
}
// XP2 pending 0x243e190
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner>::GetTypeId() const {
    /* XP2 assembly
    0x243e190: mov    eax,DWORD PTR [rdi+0x8]
    0x243e193: ret
    */
    throw "TODO: reconstruct 0x243e190";
}
// XP2 pending 0x243e1a0
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner>::GetTypeName() const {
    /* XP2 assembly
    0x243e1a0: lea    rax,[rip+0x9d5baa]        # 2e13d51 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x22a1>
    0x243e1a7: ret
    */
    throw "TODO: reconstruct 0x243e1a0";
}
// XP2 pending 0x243e1b0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x243e1b0: ret
    */
    throw "TODO: reconstruct 0x243e1b0";
}
// XP2 pending 0x243e1c0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x243e1c0: push   r15
    0x243e1c2: push   r14
    0x243e1c4: push   r12
    0x243e1c6: push   rbx
    0x243e1c7: sub    rsp,0x58
    0x243e1cb: mov    r15,rdx
    0x243e1ce: mov    r14,rsi
    0x243e1d1: mov    rbx,rdi
    0x243e1d4: mov    rdi,QWORD PTR [r15+0x8]
    0x243e1d8: test   rdi,rdi
    0x243e1db: je     243e218
    0x243e1dd: mov    rax,QWORD PTR [rdi]
    0x243e1e0: call   QWORD PTR [rax+0x28]
    0x243e1e3: lea    rdi,[rsp+0x10]
    0x243e1e8: mov    rsi,r14
    0x243e1eb: mov    edx,eax
    0x243e1ed: call   1ef3160 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner>::GetExistingCollection(int) const@plt>
    0x243e1f2: cmp    QWORD PTR [rsp+0x10],0x0
    0x243e1f8: je     243e223
    0x243e1fa: mov    rax,QWORD PTR [rsp+0x10]
    0x243e1ff: mov    QWORD PTR [rbx],rax
    0x243e202: mov    rax,QWORD PTR [rsp+0x18]
    0x243e207: mov    QWORD PTR [rbx+0x8],rax
    0x243e20b: xorps  xmm0,xmm0
    0x243e20e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x243e213: jmp    243e2f3
    0x243e218: xorps  xmm0,xmm0
    0x243e21b: movups XMMWORD PTR [rbx],xmm0
    0x243e21e: jmp    243e2fd
    0x243e223: lea    r12,[rsp+0x8]
    0x243e228: mov    rdi,r12
    0x243e22b: call   1eb9040 <GameEffects::Memory::Allocator<GameEffects::Collections::Owner>::Allocator()@plt>
    0x243e230: lea    rdi,[rsp+0x30]
    0x243e235: mov    rsi,r12
    0x243e238: call   1f45c20 <std::__1::shared_ptr<GameEffects::Collections::Owner> std::__1::shared_ptr<GameEffects::Collections::Owner>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::Owner>>(GameEffects::Memory::Allocator<GameEffects::Collections::Owner> const&)@plt>
    0x243e23d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x243e242: xorps  xmm1,xmm1
    0x243e245: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x243e24a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x243e24f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x243e254: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x243e259: lea    rdi,[rsp+0x48]
    0x243e25e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x243e263: lea    rdi,[rsp+0x30]
    0x243e268: call   1e6ea40 <std::__1::shared_ptr<GameEffects::Collections::Owner>::~shared_ptr()@plt>
    0x243e26d: mov    rdi,QWORD PTR [rsp+0x10]
    0x243e272: test   rdi,rdi
    0x243e275: je     243e2e3
    0x243e277: mov    rax,QWORD PTR [rdi]
    0x243e27a: mov    rsi,r15
    0x243e27d: call   QWORD PTR [rax]
    0x243e27f: test   al,al
    0x243e281: je     243e2e3
    0x243e283: mov    rax,QWORD PTR [rsp+0x10]
    0x243e288: mov    QWORD PTR [rsp+0x20],rax
    0x243e28d: mov    rax,QWORD PTR [rsp+0x18]
    0x243e292: mov    QWORD PTR [rsp+0x28],rax
    0x243e297: test   rax,rax
    0x243e29a: je     243e2a5
    0x243e29c: lock add QWORD PTR [rax+0x8],0x1
    0x243e2a5: mov    rdi,QWORD PTR [r15+0x8]
    0x243e2a9: mov    rax,QWORD PTR [rdi]
    0x243e2ac: call   QWORD PTR [rax+0x28]
    0x243e2af: lea    rsi,[rsp+0x20]
    0x243e2b4: mov    rdi,r14
    0x243e2b7: mov    edx,eax
    0x243e2b9: call   1e64d50 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x243e2be: lea    rdi,[rsp+0x20]
    0x243e2c3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x243e2c8: mov    rax,QWORD PTR [rsp+0x10]
    0x243e2cd: mov    QWORD PTR [rbx],rax
    0x243e2d0: mov    rax,QWORD PTR [rsp+0x18]
    0x243e2d5: mov    QWORD PTR [rbx+0x8],rax
    0x243e2d9: xorps  xmm0,xmm0
    0x243e2dc: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x243e2e1: jmp    243e2e9
    0x243e2e3: xorps  xmm0,xmm0
    0x243e2e6: movups XMMWORD PTR [rbx],xmm0
    0x243e2e9: lea    rdi,[rsp+0x8]
    0x243e2ee: call   1f4fb90 <GameEffects::Memory::Allocator<GameEffects::Collections::Owner>::~Allocator()@plt>
    0x243e2f3: lea    rdi,[rsp+0x10]
    0x243e2f8: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x243e2fd: mov    rax,rbx
    0x243e300: add    rsp,0x58
    0x243e304: pop    rbx
    0x243e305: pop    r12
    0x243e307: pop    r14
    0x243e309: pop    r15
    0x243e30b: ret
    0x243e30c: mov    rbx,rax
    0x243e30f: lea    rdi,[rsp+0x20]
    0x243e314: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x243e319: jmp    243e320
    0x243e31b: jmp    243e31d
    0x243e31d: mov    rbx,rax
    0x243e320: lea    rdi,[rsp+0x8]
    0x243e325: call   1f4fb90 <GameEffects::Memory::Allocator<GameEffects::Collections::Owner>::~Allocator()@plt>
    0x243e32a: lea    rdi,[rsp+0x10]
    0x243e32f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x243e334: mov    rdi,rbx
    0x243e337: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x243e1c0";
}
// XP2 pending 0x243e400
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x243e400: push   rbp
    0x243e401: push   r15
    0x243e403: push   r14
    0x243e405: push   r12
    0x243e407: push   rbx
    0x243e408: sub    rsp,0x10
    0x243e40c: mov    r12d,edx
    0x243e40f: mov    r14,rdi
    0x243e412: mov    rbx,QWORD PTR [rsi+0x10]
    0x243e416: mov    rbp,QWORD PTR [rsi+0x18]
    0x243e41a: cmp    rbx,rbp
    0x243e41d: je     243e45a
    0x243e41f: sub    rbp,rbx
    0x243e422: add    rbx,0x8
    0x243e426: mov    r15,rsp
    0x243e429: nop    DWORD PTR [rax+0x0]
    0x243e430: cmp    DWORD PTR [rbx-0x8],r12d
    0x243e434: jne    243e450
    0x243e436: mov    rdi,r15
    0x243e439: mov    rsi,rbx
    0x243e43c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x243e441: cmp    QWORD PTR [rsp],0x0
    0x243e446: jne    243e463
    0x243e448: mov    rdi,r15
    0x243e44b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x243e450: add    rbx,0x18
    0x243e454: add    rbp,0xffffffffffffffe8
    0x243e458: jne    243e430
    0x243e45a: xorps  xmm0,xmm0
    0x243e45d: movups XMMWORD PTR [r14],xmm0
    0x243e461: jmp    243e482
    0x243e463: mov    rax,QWORD PTR [rsp]
    0x243e467: mov    QWORD PTR [r14],rax
    0x243e46a: mov    rax,QWORD PTR [rsp+0x8]
    0x243e46f: mov    QWORD PTR [r14+0x8],rax
    0x243e473: xorps  xmm0,xmm0
    0x243e476: movaps XMMWORD PTR [rsp],xmm0
    0x243e47a: mov    rdi,rsp
    0x243e47d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x243e482: mov    rax,r14
    0x243e485: add    rsp,0x10
    0x243e489: pop    rbx
    0x243e48a: pop    r12
    0x243e48c: pop    r14
    0x243e48e: pop    r15
    0x243e490: pop    rbp
    0x243e491: ret
    */
    throw "TODO: reconstruct 0x243e400";
}
// XP2 pending 0x243e4e0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::Owner>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x243e4e0: sub    rsp,0x18
    0x243e4e4: mov    DWORD PTR [rsp+0x4],edx
    0x243e4e8: mov    rax,rsi
    0x243e4eb: mov    rcx,QWORD PTR [rdi+0x10]
    0x243e4ef: mov    rdx,QWORD PTR [rdi+0x18]
    0x243e4f3: cmp    rcx,rdx
    0x243e4f6: je     243e51c
    0x243e4f8: nop    DWORD PTR [rax+rax*1+0x0]
    0x243e500: mov    rsi,QWORD PTR [rcx+0x10]
    0x243e504: test   rsi,rsi
    0x243e507: je     243e557
    0x243e509: mov    rsi,QWORD PTR [rsi+0x8]
    0x243e50d: cmp    rsi,0xffffffffffffffff
    0x243e511: je     243e557
    0x243e513: add    rcx,0x18
    0x243e517: cmp    rdx,rcx
    0x243e51a: jne    243e500
    0x243e51c: mov    rcx,QWORD PTR [rdi+0x18]
    0x243e520: cmp    rcx,QWORD PTR [rdi+0x20]
    0x243e524: jae    243e5aa
    0x243e52a: mov    edx,DWORD PTR [rsp+0x4]
    0x243e52e: mov    DWORD PTR [rcx],edx
    0x243e530: mov    rdx,QWORD PTR [rax]
    0x243e533: mov    QWORD PTR [rcx+0x8],rdx
    0x243e537: mov    rax,QWORD PTR [rax+0x8]
    0x243e53b: mov    QWORD PTR [rcx+0x10],rax
    0x243e53f: test   rax,rax
    0x243e542: je     243e54d
    0x243e544: lock add QWORD PTR [rax+0x10],0x1
    0x243e54d: add    QWORD PTR [rdi+0x18],0x18
    0x243e552: add    rsp,0x18
    0x243e556: ret
    0x243e557: mov    edx,DWORD PTR [rsp+0x4]
    0x243e55b: mov    DWORD PTR [rcx],edx
    0x243e55d: mov    rdx,QWORD PTR [rax]
    0x243e560: mov    QWORD PTR [rsp+0x8],rdx
    0x243e565: mov    rax,QWORD PTR [rax+0x8]
    0x243e569: mov    QWORD PTR [rsp+0x10],rax
    0x243e56e: test   rax,rax
    0x243e571: je     243e57c
    0x243e573: lock add QWORD PTR [rax+0x10],0x1
    0x243e57c: mov    rax,QWORD PTR [rcx+0x8]
    0x243e580: mov    QWORD PTR [rsp+0x8],rax
    0x243e585: mov    QWORD PTR [rcx+0x8],rdx
    0x243e589: mov    rax,QWORD PTR [rsp+0x10]
    0x243e58e: mov    rdx,QWORD PTR [rcx+0x10]
    0x243e592: mov    QWORD PTR [rsp+0x10],rdx
    0x243e597: mov    QWORD PTR [rcx+0x10],rax
    0x243e59b: lea    rdi,[rsp+0x8]
    0x243e5a0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x243e5a5: add    rsp,0x18
    0x243e5a9: ret
    0x243e5aa: add    rdi,0x10
    0x243e5ae: lea    rsi,[rsp+0x4]
    0x243e5b3: mov    rdx,rax
    0x243e5b6: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x243e5bb: add    rsp,0x18
    0x243e5bf: ret
    */
    throw "TODO: reconstruct 0x243e4e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity>
// XP2 pending 0x245fe40
GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity>::CollectionFactory() {
    /* XP2 assembly
    0x245fe40: push   r14
    0x245fe42: push   rbx
    0x245fe43: push   rax
    0x245fe44: mov    rbx,rdi
    0x245fe47: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x245fe4c: mov    rax,QWORD PTR [rip+0x16a6d8d]        # 3b06be0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity>+0x94138>
    0x245fe53: add    rax,0x10
    0x245fe57: mov    QWORD PTR [rbx],rax
    0x245fe5a: lea    rdi,[rip+0xa36f36]        # 2e96d97 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1667>
    0x245fe61: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x245fe66: mov    DWORD PTR [rbx+0x8],eax
    0x245fe69: xorps  xmm0,xmm0
    0x245fe6c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x245fe70: mov    QWORD PTR [rbx+0x20],0x0
    0x245fe78: add    rsp,0x8
    0x245fe7c: pop    rbx
    0x245fe7d: pop    r14
    0x245fe7f: ret
    0x245fe80: mov    r14,rax
    0x245fe83: mov    rdi,rbx
    0x245fe86: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x245fe8b: mov    rdi,r14
    0x245fe8e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x245fe40";
}
// XP2 pending 0x245ff70
GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity>::~CollectionFactory() {
    /* XP2 assembly
    0x245ff70: push   rbx
    0x245ff71: mov    rbx,rdi
    0x245ff74: mov    rax,QWORD PTR [rip+0x16a6c65]        # 3b06be0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity>+0x94138>
    0x245ff7b: add    rax,0x10
    0x245ff7f: mov    QWORD PTR [rbx],rax
    0x245ff82: lea    rdi,[rbx+0x10]
    0x245ff86: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x245ff8b: mov    rdi,rbx
    0x245ff8e: pop    rbx
    0x245ff8f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x245ff70";
}
// XP2 pending 0x245ffa0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity>::~CollectionFactory() {
    /* XP2 assembly
    0x245ffa0: push   rbx
    0x245ffa1: mov    rbx,rdi
    0x245ffa4: call   1e4dcb0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity>::~CollectionFactory()@plt>
    0x245ffa9: mov    rdi,rbx
    0x245ffac: pop    rbx
    0x245ffad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x245ffa0";
}
// XP2 pending 0x245ffc0
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity>::GetTypeId() const {
    /* XP2 assembly
    0x245ffc0: mov    eax,DWORD PTR [rdi+0x8]
    0x245ffc3: ret
    */
    throw "TODO: reconstruct 0x245ffc0";
}
// XP2 pending 0x245ffd0
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity>::GetTypeName() const {
    /* XP2 assembly
    0x245ffd0: lea    rax,[rip+0xa36dc0]        # 2e96d97 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1667>
    0x245ffd7: ret
    */
    throw "TODO: reconstruct 0x245ffd0";
}
// XP2 pending 0x245ffe0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x245ffe0: mov    rdi,rsi
    0x245ffe3: jmp    1e57e00 <GameEffects::Collections::OwnerCity::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x245ffe0";
}
// XP2 pending 0x245fff0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x245fff0: push   r15
    0x245fff2: push   r14
    0x245fff4: push   r12
    0x245fff6: push   rbx
    0x245fff7: sub    rsp,0x58
    0x245fffb: mov    r15,rdx
    0x245fffe: mov    r14,rsi
    0x2460001: mov    rbx,rdi
    0x2460004: mov    rdi,QWORD PTR [r15+0x8]
    0x2460008: test   rdi,rdi
    0x246000b: je     2460048
    0x246000d: mov    rax,QWORD PTR [rdi]
    0x2460010: call   QWORD PTR [rax+0x28]
    0x2460013: lea    rdi,[rsp+0x10]
    0x2460018: mov    rsi,r14
    0x246001b: mov    edx,eax
    0x246001d: call   1f35710 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity>::GetExistingCollection(int) const@plt>
    0x2460022: cmp    QWORD PTR [rsp+0x10],0x0
    0x2460028: je     2460053
    0x246002a: mov    rax,QWORD PTR [rsp+0x10]
    0x246002f: mov    QWORD PTR [rbx],rax
    0x2460032: mov    rax,QWORD PTR [rsp+0x18]
    0x2460037: mov    QWORD PTR [rbx+0x8],rax
    0x246003b: xorps  xmm0,xmm0
    0x246003e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2460043: jmp    2460123
    0x2460048: xorps  xmm0,xmm0
    0x246004b: movups XMMWORD PTR [rbx],xmm0
    0x246004e: jmp    246012d
    0x2460053: lea    r12,[rsp+0x8]
    0x2460058: mov    rdi,r12
    0x246005b: call   1ed7bc0 <GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity>::Allocator()@plt>
    0x2460060: lea    rdi,[rsp+0x30]
    0x2460065: mov    rsi,r12
    0x2460068: call   1dfecd0 <std::__1::shared_ptr<GameEffects::Collections::OwnerCity> std::__1::shared_ptr<GameEffects::Collections::OwnerCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity>>(GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity> const&)@plt>
    0x246006d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2460072: xorps  xmm1,xmm1
    0x2460075: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x246007a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x246007f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2460084: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2460089: lea    rdi,[rsp+0x48]
    0x246008e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2460093: lea    rdi,[rsp+0x30]
    0x2460098: call   1f71df0 <std::__1::shared_ptr<GameEffects::Collections::OwnerCity>::~shared_ptr()@plt>
    0x246009d: mov    rdi,QWORD PTR [rsp+0x10]
    0x24600a2: test   rdi,rdi
    0x24600a5: je     2460113
    0x24600a7: mov    rax,QWORD PTR [rdi]
    0x24600aa: mov    rsi,r15
    0x24600ad: call   QWORD PTR [rax]
    0x24600af: test   al,al
    0x24600b1: je     2460113
    0x24600b3: mov    rax,QWORD PTR [rsp+0x10]
    0x24600b8: mov    QWORD PTR [rsp+0x20],rax
    0x24600bd: mov    rax,QWORD PTR [rsp+0x18]
    0x24600c2: mov    QWORD PTR [rsp+0x28],rax
    0x24600c7: test   rax,rax
    0x24600ca: je     24600d5
    0x24600cc: lock add QWORD PTR [rax+0x8],0x1
    0x24600d5: mov    rdi,QWORD PTR [r15+0x8]
    0x24600d9: mov    rax,QWORD PTR [rdi]
    0x24600dc: call   QWORD PTR [rax+0x28]
    0x24600df: lea    rsi,[rsp+0x20]
    0x24600e4: mov    rdi,r14
    0x24600e7: mov    edx,eax
    0x24600e9: call   1e2dc20 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x24600ee: lea    rdi,[rsp+0x20]
    0x24600f3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24600f8: mov    rax,QWORD PTR [rsp+0x10]
    0x24600fd: mov    QWORD PTR [rbx],rax
    0x2460100: mov    rax,QWORD PTR [rsp+0x18]
    0x2460105: mov    QWORD PTR [rbx+0x8],rax
    0x2460109: xorps  xmm0,xmm0
    0x246010c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2460111: jmp    2460119
    0x2460113: xorps  xmm0,xmm0
    0x2460116: movups XMMWORD PTR [rbx],xmm0
    0x2460119: lea    rdi,[rsp+0x8]
    0x246011e: call   1f456e0 <GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity>::~Allocator()@plt>
    0x2460123: lea    rdi,[rsp+0x10]
    0x2460128: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x246012d: mov    rax,rbx
    0x2460130: add    rsp,0x58
    0x2460134: pop    rbx
    0x2460135: pop    r12
    0x2460137: pop    r14
    0x2460139: pop    r15
    0x246013b: ret
    0x246013c: mov    rbx,rax
    0x246013f: lea    rdi,[rsp+0x20]
    0x2460144: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2460149: jmp    2460150
    0x246014b: jmp    246014d
    0x246014d: mov    rbx,rax
    0x2460150: lea    rdi,[rsp+0x8]
    0x2460155: call   1f456e0 <GameEffects::Memory::Allocator<GameEffects::Collections::OwnerCity>::~Allocator()@plt>
    0x246015a: lea    rdi,[rsp+0x10]
    0x246015f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2460164: mov    rdi,rbx
    0x2460167: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x245fff0";
}
// XP2 pending 0x2460170
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2460170: push   rbp
    0x2460171: push   r15
    0x2460173: push   r14
    0x2460175: push   r12
    0x2460177: push   rbx
    0x2460178: sub    rsp,0x10
    0x246017c: mov    r12d,edx
    0x246017f: mov    r14,rdi
    0x2460182: mov    rbx,QWORD PTR [rsi+0x10]
    0x2460186: mov    rbp,QWORD PTR [rsi+0x18]
    0x246018a: cmp    rbx,rbp
    0x246018d: je     24601ca
    0x246018f: sub    rbp,rbx
    0x2460192: add    rbx,0x8
    0x2460196: mov    r15,rsp
    0x2460199: nop    DWORD PTR [rax+0x0]
    0x24601a0: cmp    DWORD PTR [rbx-0x8],r12d
    0x24601a4: jne    24601c0
    0x24601a6: mov    rdi,r15
    0x24601a9: mov    rsi,rbx
    0x24601ac: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x24601b1: cmp    QWORD PTR [rsp],0x0
    0x24601b6: jne    24601d3
    0x24601b8: mov    rdi,r15
    0x24601bb: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24601c0: add    rbx,0x18
    0x24601c4: add    rbp,0xffffffffffffffe8
    0x24601c8: jne    24601a0
    0x24601ca: xorps  xmm0,xmm0
    0x24601cd: movups XMMWORD PTR [r14],xmm0
    0x24601d1: jmp    24601f2
    0x24601d3: mov    rax,QWORD PTR [rsp]
    0x24601d7: mov    QWORD PTR [r14],rax
    0x24601da: mov    rax,QWORD PTR [rsp+0x8]
    0x24601df: mov    QWORD PTR [r14+0x8],rax
    0x24601e3: xorps  xmm0,xmm0
    0x24601e6: movaps XMMWORD PTR [rsp],xmm0
    0x24601ea: mov    rdi,rsp
    0x24601ed: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24601f2: mov    rax,r14
    0x24601f5: add    rsp,0x10
    0x24601f9: pop    rbx
    0x24601fa: pop    r12
    0x24601fc: pop    r14
    0x24601fe: pop    r15
    0x2460200: pop    rbp
    0x2460201: ret
    */
    throw "TODO: reconstruct 0x2460170";
}
// XP2 pending 0x2460250
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerCity>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2460250: sub    rsp,0x18
    0x2460254: mov    DWORD PTR [rsp+0x4],edx
    0x2460258: mov    rax,rsi
    0x246025b: mov    rcx,QWORD PTR [rdi+0x10]
    0x246025f: mov    rdx,QWORD PTR [rdi+0x18]
    0x2460263: cmp    rcx,rdx
    0x2460266: je     246028c
    0x2460268: nop    DWORD PTR [rax+rax*1+0x0]
    0x2460270: mov    rsi,QWORD PTR [rcx+0x10]
    0x2460274: test   rsi,rsi
    0x2460277: je     24602c7
    0x2460279: mov    rsi,QWORD PTR [rsi+0x8]
    0x246027d: cmp    rsi,0xffffffffffffffff
    0x2460281: je     24602c7
    0x2460283: add    rcx,0x18
    0x2460287: cmp    rdx,rcx
    0x246028a: jne    2460270
    0x246028c: mov    rcx,QWORD PTR [rdi+0x18]
    0x2460290: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2460294: jae    246031a
    0x246029a: mov    edx,DWORD PTR [rsp+0x4]
    0x246029e: mov    DWORD PTR [rcx],edx
    0x24602a0: mov    rdx,QWORD PTR [rax]
    0x24602a3: mov    QWORD PTR [rcx+0x8],rdx
    0x24602a7: mov    rax,QWORD PTR [rax+0x8]
    0x24602ab: mov    QWORD PTR [rcx+0x10],rax
    0x24602af: test   rax,rax
    0x24602b2: je     24602bd
    0x24602b4: lock add QWORD PTR [rax+0x10],0x1
    0x24602bd: add    QWORD PTR [rdi+0x18],0x18
    0x24602c2: add    rsp,0x18
    0x24602c6: ret
    0x24602c7: mov    edx,DWORD PTR [rsp+0x4]
    0x24602cb: mov    DWORD PTR [rcx],edx
    0x24602cd: mov    rdx,QWORD PTR [rax]
    0x24602d0: mov    QWORD PTR [rsp+0x8],rdx
    0x24602d5: mov    rax,QWORD PTR [rax+0x8]
    0x24602d9: mov    QWORD PTR [rsp+0x10],rax
    0x24602de: test   rax,rax
    0x24602e1: je     24602ec
    0x24602e3: lock add QWORD PTR [rax+0x10],0x1
    0x24602ec: mov    rax,QWORD PTR [rcx+0x8]
    0x24602f0: mov    QWORD PTR [rsp+0x8],rax
    0x24602f5: mov    QWORD PTR [rcx+0x8],rdx
    0x24602f9: mov    rax,QWORD PTR [rsp+0x10]
    0x24602fe: mov    rdx,QWORD PTR [rcx+0x10]
    0x2460302: mov    QWORD PTR [rsp+0x10],rdx
    0x2460307: mov    QWORD PTR [rcx+0x10],rax
    0x246030b: lea    rdi,[rsp+0x8]
    0x2460310: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2460315: add    rsp,0x18
    0x2460319: ret
    0x246031a: add    rdi,0x10
    0x246031e: lea    rsi,[rsp+0x4]
    0x2460323: mov    rdx,rax
    0x2460326: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x246032b: add    rsp,0x18
    0x246032f: ret
    */
    throw "TODO: reconstruct 0x2460250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer>
// XP2 pending 0x24606d0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer>::CollectionFactory() {
    /* XP2 assembly
    0x24606d0: push   r14
    0x24606d2: push   rbx
    0x24606d3: push   rax
    0x24606d4: mov    rbx,rdi
    0x24606d7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x24606dc: mov    rax,QWORD PTR [rip+0x16a86f5]        # 3b08dd8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer>+0x96280>
    0x24606e3: add    rax,0x10
    0x24606e7: mov    QWORD PTR [rbx],rax
    0x24606ea: lea    rdi,[rip+0xa36739]        # 2e96e2a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x16fa>
    0x24606f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24606f6: mov    DWORD PTR [rbx+0x8],eax
    0x24606f9: xorps  xmm0,xmm0
    0x24606fc: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2460700: mov    QWORD PTR [rbx+0x20],0x0
    0x2460708: add    rsp,0x8
    0x246070c: pop    rbx
    0x246070d: pop    r14
    0x246070f: ret
    0x2460710: mov    r14,rax
    0x2460713: mov    rdi,rbx
    0x2460716: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x246071b: mov    rdi,r14
    0x246071e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24606d0";
}
// XP2 pending 0x2460800
GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer>::~CollectionFactory() {
    /* XP2 assembly
    0x2460800: push   rbx
    0x2460801: mov    rbx,rdi
    0x2460804: mov    rax,QWORD PTR [rip+0x16a85cd]        # 3b08dd8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer>+0x96280>
    0x246080b: add    rax,0x10
    0x246080f: mov    QWORD PTR [rbx],rax
    0x2460812: lea    rdi,[rbx+0x10]
    0x2460816: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x246081b: mov    rdi,rbx
    0x246081e: pop    rbx
    0x246081f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2460800";
}
// XP2 pending 0x2460830
GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer>::~CollectionFactory() {
    /* XP2 assembly
    0x2460830: push   rbx
    0x2460831: mov    rbx,rdi
    0x2460834: call   1e2a2e0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer>::~CollectionFactory()@plt>
    0x2460839: mov    rdi,rbx
    0x246083c: pop    rbx
    0x246083d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2460830";
}
// XP2 pending 0x2460850
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer>::GetTypeId() const {
    /* XP2 assembly
    0x2460850: mov    eax,DWORD PTR [rdi+0x8]
    0x2460853: ret
    */
    throw "TODO: reconstruct 0x2460850";
}
// XP2 pending 0x2460860
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer>::GetTypeName() const {
    /* XP2 assembly
    0x2460860: lea    rax,[rip+0xa365c3]        # 2e96e2a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x16fa>
    0x2460867: ret
    */
    throw "TODO: reconstruct 0x2460860";
}
// XP2 pending 0x2460870
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2460870: mov    rdi,rsi
    0x2460873: jmp    1f74ac0 <GameEffects::Collections::OwnerPlayer::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x2460870";
}
// XP2 pending 0x2460880
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2460880: push   r15
    0x2460882: push   r14
    0x2460884: push   r12
    0x2460886: push   rbx
    0x2460887: sub    rsp,0x58
    0x246088b: mov    r15,rdx
    0x246088e: mov    r14,rsi
    0x2460891: mov    rbx,rdi
    0x2460894: mov    rdi,QWORD PTR [r15+0x8]
    0x2460898: test   rdi,rdi
    0x246089b: je     24608d8
    0x246089d: mov    rax,QWORD PTR [rdi]
    0x24608a0: call   QWORD PTR [rax+0x28]
    0x24608a3: lea    rdi,[rsp+0x10]
    0x24608a8: mov    rsi,r14
    0x24608ab: mov    edx,eax
    0x24608ad: call   1e2da10 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer>::GetExistingCollection(int) const@plt>
    0x24608b2: cmp    QWORD PTR [rsp+0x10],0x0
    0x24608b8: je     24608e3
    0x24608ba: mov    rax,QWORD PTR [rsp+0x10]
    0x24608bf: mov    QWORD PTR [rbx],rax
    0x24608c2: mov    rax,QWORD PTR [rsp+0x18]
    0x24608c7: mov    QWORD PTR [rbx+0x8],rax
    0x24608cb: xorps  xmm0,xmm0
    0x24608ce: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24608d3: jmp    24609b3
    0x24608d8: xorps  xmm0,xmm0
    0x24608db: movups XMMWORD PTR [rbx],xmm0
    0x24608de: jmp    24609bd
    0x24608e3: lea    r12,[rsp+0x8]
    0x24608e8: mov    rdi,r12
    0x24608eb: call   1fa8510 <GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer>::Allocator()@plt>
    0x24608f0: lea    rdi,[rsp+0x30]
    0x24608f5: mov    rsi,r12
    0x24608f8: call   1ef3270 <std::__1::shared_ptr<GameEffects::Collections::OwnerPlayer> std::__1::shared_ptr<GameEffects::Collections::OwnerPlayer>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer>>(GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer> const&)@plt>
    0x24608fd: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2460902: xorps  xmm1,xmm1
    0x2460905: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x246090a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x246090f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2460914: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2460919: lea    rdi,[rsp+0x48]
    0x246091e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2460923: lea    rdi,[rsp+0x30]
    0x2460928: call   1ea85d0 <std::__1::shared_ptr<GameEffects::Collections::OwnerPlayer>::~shared_ptr()@plt>
    0x246092d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2460932: test   rdi,rdi
    0x2460935: je     24609a3
    0x2460937: mov    rax,QWORD PTR [rdi]
    0x246093a: mov    rsi,r15
    0x246093d: call   QWORD PTR [rax]
    0x246093f: test   al,al
    0x2460941: je     24609a3
    0x2460943: mov    rax,QWORD PTR [rsp+0x10]
    0x2460948: mov    QWORD PTR [rsp+0x20],rax
    0x246094d: mov    rax,QWORD PTR [rsp+0x18]
    0x2460952: mov    QWORD PTR [rsp+0x28],rax
    0x2460957: test   rax,rax
    0x246095a: je     2460965
    0x246095c: lock add QWORD PTR [rax+0x8],0x1
    0x2460965: mov    rdi,QWORD PTR [r15+0x8]
    0x2460969: mov    rax,QWORD PTR [rdi]
    0x246096c: call   QWORD PTR [rax+0x28]
    0x246096f: lea    rsi,[rsp+0x20]
    0x2460974: mov    rdi,r14
    0x2460977: mov    edx,eax
    0x2460979: call   1ea1c60 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x246097e: lea    rdi,[rsp+0x20]
    0x2460983: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2460988: mov    rax,QWORD PTR [rsp+0x10]
    0x246098d: mov    QWORD PTR [rbx],rax
    0x2460990: mov    rax,QWORD PTR [rsp+0x18]
    0x2460995: mov    QWORD PTR [rbx+0x8],rax
    0x2460999: xorps  xmm0,xmm0
    0x246099c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24609a1: jmp    24609a9
    0x24609a3: xorps  xmm0,xmm0
    0x24609a6: movups XMMWORD PTR [rbx],xmm0
    0x24609a9: lea    rdi,[rsp+0x8]
    0x24609ae: call   1e2b9b0 <GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer>::~Allocator()@plt>
    0x24609b3: lea    rdi,[rsp+0x10]
    0x24609b8: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24609bd: mov    rax,rbx
    0x24609c0: add    rsp,0x58
    0x24609c4: pop    rbx
    0x24609c5: pop    r12
    0x24609c7: pop    r14
    0x24609c9: pop    r15
    0x24609cb: ret
    0x24609cc: mov    rbx,rax
    0x24609cf: lea    rdi,[rsp+0x20]
    0x24609d4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24609d9: jmp    24609e0
    0x24609db: jmp    24609dd
    0x24609dd: mov    rbx,rax
    0x24609e0: lea    rdi,[rsp+0x8]
    0x24609e5: call   1e2b9b0 <GameEffects::Memory::Allocator<GameEffects::Collections::OwnerPlayer>::~Allocator()@plt>
    0x24609ea: lea    rdi,[rsp+0x10]
    0x24609ef: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24609f4: mov    rdi,rbx
    0x24609f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2460880";
}
// XP2 pending 0x2460a00
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2460a00: push   rbp
    0x2460a01: push   r15
    0x2460a03: push   r14
    0x2460a05: push   r12
    0x2460a07: push   rbx
    0x2460a08: sub    rsp,0x10
    0x2460a0c: mov    r12d,edx
    0x2460a0f: mov    r14,rdi
    0x2460a12: mov    rbx,QWORD PTR [rsi+0x10]
    0x2460a16: mov    rbp,QWORD PTR [rsi+0x18]
    0x2460a1a: cmp    rbx,rbp
    0x2460a1d: je     2460a5a
    0x2460a1f: sub    rbp,rbx
    0x2460a22: add    rbx,0x8
    0x2460a26: mov    r15,rsp
    0x2460a29: nop    DWORD PTR [rax+0x0]
    0x2460a30: cmp    DWORD PTR [rbx-0x8],r12d
    0x2460a34: jne    2460a50
    0x2460a36: mov    rdi,r15
    0x2460a39: mov    rsi,rbx
    0x2460a3c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2460a41: cmp    QWORD PTR [rsp],0x0
    0x2460a46: jne    2460a63
    0x2460a48: mov    rdi,r15
    0x2460a4b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2460a50: add    rbx,0x18
    0x2460a54: add    rbp,0xffffffffffffffe8
    0x2460a58: jne    2460a30
    0x2460a5a: xorps  xmm0,xmm0
    0x2460a5d: movups XMMWORD PTR [r14],xmm0
    0x2460a61: jmp    2460a82
    0x2460a63: mov    rax,QWORD PTR [rsp]
    0x2460a67: mov    QWORD PTR [r14],rax
    0x2460a6a: mov    rax,QWORD PTR [rsp+0x8]
    0x2460a6f: mov    QWORD PTR [r14+0x8],rax
    0x2460a73: xorps  xmm0,xmm0
    0x2460a76: movaps XMMWORD PTR [rsp],xmm0
    0x2460a7a: mov    rdi,rsp
    0x2460a7d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2460a82: mov    rax,r14
    0x2460a85: add    rsp,0x10
    0x2460a89: pop    rbx
    0x2460a8a: pop    r12
    0x2460a8c: pop    r14
    0x2460a8e: pop    r15
    0x2460a90: pop    rbp
    0x2460a91: ret
    */
    throw "TODO: reconstruct 0x2460a00";
}
// XP2 pending 0x2460ae0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerPlayer>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2460ae0: sub    rsp,0x18
    0x2460ae4: mov    DWORD PTR [rsp+0x4],edx
    0x2460ae8: mov    rax,rsi
    0x2460aeb: mov    rcx,QWORD PTR [rdi+0x10]
    0x2460aef: mov    rdx,QWORD PTR [rdi+0x18]
    0x2460af3: cmp    rcx,rdx
    0x2460af6: je     2460b1c
    0x2460af8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2460b00: mov    rsi,QWORD PTR [rcx+0x10]
    0x2460b04: test   rsi,rsi
    0x2460b07: je     2460b57
    0x2460b09: mov    rsi,QWORD PTR [rsi+0x8]
    0x2460b0d: cmp    rsi,0xffffffffffffffff
    0x2460b11: je     2460b57
    0x2460b13: add    rcx,0x18
    0x2460b17: cmp    rdx,rcx
    0x2460b1a: jne    2460b00
    0x2460b1c: mov    rcx,QWORD PTR [rdi+0x18]
    0x2460b20: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2460b24: jae    2460baa
    0x2460b2a: mov    edx,DWORD PTR [rsp+0x4]
    0x2460b2e: mov    DWORD PTR [rcx],edx
    0x2460b30: mov    rdx,QWORD PTR [rax]
    0x2460b33: mov    QWORD PTR [rcx+0x8],rdx
    0x2460b37: mov    rax,QWORD PTR [rax+0x8]
    0x2460b3b: mov    QWORD PTR [rcx+0x10],rax
    0x2460b3f: test   rax,rax
    0x2460b42: je     2460b4d
    0x2460b44: lock add QWORD PTR [rax+0x10],0x1
    0x2460b4d: add    QWORD PTR [rdi+0x18],0x18
    0x2460b52: add    rsp,0x18
    0x2460b56: ret
    0x2460b57: mov    edx,DWORD PTR [rsp+0x4]
    0x2460b5b: mov    DWORD PTR [rcx],edx
    0x2460b5d: mov    rdx,QWORD PTR [rax]
    0x2460b60: mov    QWORD PTR [rsp+0x8],rdx
    0x2460b65: mov    rax,QWORD PTR [rax+0x8]
    0x2460b69: mov    QWORD PTR [rsp+0x10],rax
    0x2460b6e: test   rax,rax
    0x2460b71: je     2460b7c
    0x2460b73: lock add QWORD PTR [rax+0x10],0x1
    0x2460b7c: mov    rax,QWORD PTR [rcx+0x8]
    0x2460b80: mov    QWORD PTR [rsp+0x8],rax
    0x2460b85: mov    QWORD PTR [rcx+0x8],rdx
    0x2460b89: mov    rax,QWORD PTR [rsp+0x10]
    0x2460b8e: mov    rdx,QWORD PTR [rcx+0x10]
    0x2460b92: mov    QWORD PTR [rsp+0x10],rdx
    0x2460b97: mov    QWORD PTR [rcx+0x10],rax
    0x2460b9b: lea    rdi,[rsp+0x8]
    0x2460ba0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2460ba5: add    rsp,0x18
    0x2460ba9: ret
    0x2460baa: add    rdi,0x10
    0x2460bae: lea    rsi,[rsp+0x4]
    0x2460bb3: mov    rdx,rax
    0x2460bb6: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x2460bbb: add    rsp,0x18
    0x2460bbf: ret
    */
    throw "TODO: reconstruct 0x2460ae0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit>
// XP2 pending 0x2460f60
GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit>::CollectionFactory() {
    /* XP2 assembly
    0x2460f60: push   r14
    0x2460f62: push   rbx
    0x2460f63: push   rax
    0x2460f64: mov    rbx,rdi
    0x2460f67: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x2460f6c: mov    rax,QWORD PTR [rip+0x16bc57d]        # 3b1d4f0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit>+0xaa8e8>
    0x2460f73: add    rax,0x10
    0x2460f77: mov    QWORD PTR [rbx],rax
    0x2460f7a: lea    rdi,[rip+0xa35f40]        # 2e96ec1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1791>
    0x2460f81: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2460f86: mov    DWORD PTR [rbx+0x8],eax
    0x2460f89: xorps  xmm0,xmm0
    0x2460f8c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2460f90: mov    QWORD PTR [rbx+0x20],0x0
    0x2460f98: add    rsp,0x8
    0x2460f9c: pop    rbx
    0x2460f9d: pop    r14
    0x2460f9f: ret
    0x2460fa0: mov    r14,rax
    0x2460fa3: mov    rdi,rbx
    0x2460fa6: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x2460fab: mov    rdi,r14
    0x2460fae: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2460f60";
}
// XP2 pending 0x2461090
GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit>::~CollectionFactory() {
    /* XP2 assembly
    0x2461090: push   rbx
    0x2461091: mov    rbx,rdi
    0x2461094: mov    rax,QWORD PTR [rip+0x16bc455]        # 3b1d4f0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit>+0xaa8e8>
    0x246109b: add    rax,0x10
    0x246109f: mov    QWORD PTR [rbx],rax
    0x24610a2: lea    rdi,[rbx+0x10]
    0x24610a6: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x24610ab: mov    rdi,rbx
    0x24610ae: pop    rbx
    0x24610af: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2461090";
}
// XP2 pending 0x24610c0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit>::~CollectionFactory() {
    /* XP2 assembly
    0x24610c0: push   rbx
    0x24610c1: mov    rbx,rdi
    0x24610c4: call   1e24280 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit>::~CollectionFactory()@plt>
    0x24610c9: mov    rdi,rbx
    0x24610cc: pop    rbx
    0x24610cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24610c0";
}
// XP2 pending 0x24610e0
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit>::GetTypeId() const {
    /* XP2 assembly
    0x24610e0: mov    eax,DWORD PTR [rdi+0x8]
    0x24610e3: ret
    */
    throw "TODO: reconstruct 0x24610e0";
}
// XP2 pending 0x24610f0
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit>::GetTypeName() const {
    /* XP2 assembly
    0x24610f0: lea    rax,[rip+0xa35dca]        # 2e96ec1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1791>
    0x24610f7: ret
    */
    throw "TODO: reconstruct 0x24610f0";
}
// XP2 pending 0x2461100
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2461100: mov    rdi,rsi
    0x2461103: jmp    1f8ca10 <GameEffects::Collections::OwnerUnit::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x2461100";
}
// XP2 pending 0x2461110
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2461110: push   r15
    0x2461112: push   r14
    0x2461114: push   r12
    0x2461116: push   rbx
    0x2461117: sub    rsp,0x58
    0x246111b: mov    r15,rdx
    0x246111e: mov    r14,rsi
    0x2461121: mov    rbx,rdi
    0x2461124: mov    rdi,QWORD PTR [r15+0x8]
    0x2461128: test   rdi,rdi
    0x246112b: je     2461168
    0x246112d: mov    rax,QWORD PTR [rdi]
    0x2461130: call   QWORD PTR [rax+0x28]
    0x2461133: lea    rdi,[rsp+0x10]
    0x2461138: mov    rsi,r14
    0x246113b: mov    edx,eax
    0x246113d: call   1e31ea0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit>::GetExistingCollection(int) const@plt>
    0x2461142: cmp    QWORD PTR [rsp+0x10],0x0
    0x2461148: je     2461173
    0x246114a: mov    rax,QWORD PTR [rsp+0x10]
    0x246114f: mov    QWORD PTR [rbx],rax
    0x2461152: mov    rax,QWORD PTR [rsp+0x18]
    0x2461157: mov    QWORD PTR [rbx+0x8],rax
    0x246115b: xorps  xmm0,xmm0
    0x246115e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2461163: jmp    2461243
    0x2461168: xorps  xmm0,xmm0
    0x246116b: movups XMMWORD PTR [rbx],xmm0
    0x246116e: jmp    246124d
    0x2461173: lea    r12,[rsp+0x8]
    0x2461178: mov    rdi,r12
    0x246117b: call   1e14940 <GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit>::Allocator()@plt>
    0x2461180: lea    rdi,[rsp+0x30]
    0x2461185: mov    rsi,r12
    0x2461188: call   1e35b70 <std::__1::shared_ptr<GameEffects::Collections::OwnerUnit> std::__1::shared_ptr<GameEffects::Collections::OwnerUnit>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit>>(GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit> const&)@plt>
    0x246118d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2461192: xorps  xmm1,xmm1
    0x2461195: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x246119a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x246119f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x24611a4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24611a9: lea    rdi,[rsp+0x48]
    0x24611ae: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24611b3: lea    rdi,[rsp+0x30]
    0x24611b8: call   1f37290 <std::__1::shared_ptr<GameEffects::Collections::OwnerUnit>::~shared_ptr()@plt>
    0x24611bd: mov    rdi,QWORD PTR [rsp+0x10]
    0x24611c2: test   rdi,rdi
    0x24611c5: je     2461233
    0x24611c7: mov    rax,QWORD PTR [rdi]
    0x24611ca: mov    rsi,r15
    0x24611cd: call   QWORD PTR [rax]
    0x24611cf: test   al,al
    0x24611d1: je     2461233
    0x24611d3: mov    rax,QWORD PTR [rsp+0x10]
    0x24611d8: mov    QWORD PTR [rsp+0x20],rax
    0x24611dd: mov    rax,QWORD PTR [rsp+0x18]
    0x24611e2: mov    QWORD PTR [rsp+0x28],rax
    0x24611e7: test   rax,rax
    0x24611ea: je     24611f5
    0x24611ec: lock add QWORD PTR [rax+0x8],0x1
    0x24611f5: mov    rdi,QWORD PTR [r15+0x8]
    0x24611f9: mov    rax,QWORD PTR [rdi]
    0x24611fc: call   QWORD PTR [rax+0x28]
    0x24611ff: lea    rsi,[rsp+0x20]
    0x2461204: mov    rdi,r14
    0x2461207: mov    edx,eax
    0x2461209: call   1ec0470 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x246120e: lea    rdi,[rsp+0x20]
    0x2461213: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2461218: mov    rax,QWORD PTR [rsp+0x10]
    0x246121d: mov    QWORD PTR [rbx],rax
    0x2461220: mov    rax,QWORD PTR [rsp+0x18]
    0x2461225: mov    QWORD PTR [rbx+0x8],rax
    0x2461229: xorps  xmm0,xmm0
    0x246122c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2461231: jmp    2461239
    0x2461233: xorps  xmm0,xmm0
    0x2461236: movups XMMWORD PTR [rbx],xmm0
    0x2461239: lea    rdi,[rsp+0x8]
    0x246123e: call   1e3a0c0 <GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit>::~Allocator()@plt>
    0x2461243: lea    rdi,[rsp+0x10]
    0x2461248: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x246124d: mov    rax,rbx
    0x2461250: add    rsp,0x58
    0x2461254: pop    rbx
    0x2461255: pop    r12
    0x2461257: pop    r14
    0x2461259: pop    r15
    0x246125b: ret
    0x246125c: mov    rbx,rax
    0x246125f: lea    rdi,[rsp+0x20]
    0x2461264: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2461269: jmp    2461270
    0x246126b: jmp    246126d
    0x246126d: mov    rbx,rax
    0x2461270: lea    rdi,[rsp+0x8]
    0x2461275: call   1e3a0c0 <GameEffects::Memory::Allocator<GameEffects::Collections::OwnerUnit>::~Allocator()@plt>
    0x246127a: lea    rdi,[rsp+0x10]
    0x246127f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2461284: mov    rdi,rbx
    0x2461287: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2461110";
}
// XP2 pending 0x2461290
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2461290: push   rbp
    0x2461291: push   r15
    0x2461293: push   r14
    0x2461295: push   r12
    0x2461297: push   rbx
    0x2461298: sub    rsp,0x10
    0x246129c: mov    r12d,edx
    0x246129f: mov    r14,rdi
    0x24612a2: mov    rbx,QWORD PTR [rsi+0x10]
    0x24612a6: mov    rbp,QWORD PTR [rsi+0x18]
    0x24612aa: cmp    rbx,rbp
    0x24612ad: je     24612ea
    0x24612af: sub    rbp,rbx
    0x24612b2: add    rbx,0x8
    0x24612b6: mov    r15,rsp
    0x24612b9: nop    DWORD PTR [rax+0x0]
    0x24612c0: cmp    DWORD PTR [rbx-0x8],r12d
    0x24612c4: jne    24612e0
    0x24612c6: mov    rdi,r15
    0x24612c9: mov    rsi,rbx
    0x24612cc: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x24612d1: cmp    QWORD PTR [rsp],0x0
    0x24612d6: jne    24612f3
    0x24612d8: mov    rdi,r15
    0x24612db: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24612e0: add    rbx,0x18
    0x24612e4: add    rbp,0xffffffffffffffe8
    0x24612e8: jne    24612c0
    0x24612ea: xorps  xmm0,xmm0
    0x24612ed: movups XMMWORD PTR [r14],xmm0
    0x24612f1: jmp    2461312
    0x24612f3: mov    rax,QWORD PTR [rsp]
    0x24612f7: mov    QWORD PTR [r14],rax
    0x24612fa: mov    rax,QWORD PTR [rsp+0x8]
    0x24612ff: mov    QWORD PTR [r14+0x8],rax
    0x2461303: xorps  xmm0,xmm0
    0x2461306: movaps XMMWORD PTR [rsp],xmm0
    0x246130a: mov    rdi,rsp
    0x246130d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2461312: mov    rax,r14
    0x2461315: add    rsp,0x10
    0x2461319: pop    rbx
    0x246131a: pop    r12
    0x246131c: pop    r14
    0x246131e: pop    r15
    0x2461320: pop    rbp
    0x2461321: ret
    */
    throw "TODO: reconstruct 0x2461290";
}
// XP2 pending 0x2461370
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::OwnerUnit>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2461370: sub    rsp,0x18
    0x2461374: mov    DWORD PTR [rsp+0x4],edx
    0x2461378: mov    rax,rsi
    0x246137b: mov    rcx,QWORD PTR [rdi+0x10]
    0x246137f: mov    rdx,QWORD PTR [rdi+0x18]
    0x2461383: cmp    rcx,rdx
    0x2461386: je     24613ac
    0x2461388: nop    DWORD PTR [rax+rax*1+0x0]
    0x2461390: mov    rsi,QWORD PTR [rcx+0x10]
    0x2461394: test   rsi,rsi
    0x2461397: je     24613e7
    0x2461399: mov    rsi,QWORD PTR [rsi+0x8]
    0x246139d: cmp    rsi,0xffffffffffffffff
    0x24613a1: je     24613e7
    0x24613a3: add    rcx,0x18
    0x24613a7: cmp    rdx,rcx
    0x24613aa: jne    2461390
    0x24613ac: mov    rcx,QWORD PTR [rdi+0x18]
    0x24613b0: cmp    rcx,QWORD PTR [rdi+0x20]
    0x24613b4: jae    246143a
    0x24613ba: mov    edx,DWORD PTR [rsp+0x4]
    0x24613be: mov    DWORD PTR [rcx],edx
    0x24613c0: mov    rdx,QWORD PTR [rax]
    0x24613c3: mov    QWORD PTR [rcx+0x8],rdx
    0x24613c7: mov    rax,QWORD PTR [rax+0x8]
    0x24613cb: mov    QWORD PTR [rcx+0x10],rax
    0x24613cf: test   rax,rax
    0x24613d2: je     24613dd
    0x24613d4: lock add QWORD PTR [rax+0x10],0x1
    0x24613dd: add    QWORD PTR [rdi+0x18],0x18
    0x24613e2: add    rsp,0x18
    0x24613e6: ret
    0x24613e7: mov    edx,DWORD PTR [rsp+0x4]
    0x24613eb: mov    DWORD PTR [rcx],edx
    0x24613ed: mov    rdx,QWORD PTR [rax]
    0x24613f0: mov    QWORD PTR [rsp+0x8],rdx
    0x24613f5: mov    rax,QWORD PTR [rax+0x8]
    0x24613f9: mov    QWORD PTR [rsp+0x10],rax
    0x24613fe: test   rax,rax
    0x2461401: je     246140c
    0x2461403: lock add QWORD PTR [rax+0x10],0x1
    0x246140c: mov    rax,QWORD PTR [rcx+0x8]
    0x2461410: mov    QWORD PTR [rsp+0x8],rax
    0x2461415: mov    QWORD PTR [rcx+0x8],rdx
    0x2461419: mov    rax,QWORD PTR [rsp+0x10]
    0x246141e: mov    rdx,QWORD PTR [rcx+0x10]
    0x2461422: mov    QWORD PTR [rsp+0x10],rdx
    0x2461427: mov    QWORD PTR [rcx+0x10],rax
    0x246142b: lea    rdi,[rsp+0x8]
    0x2461430: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2461435: add    rsp,0x18
    0x2461439: ret
    0x246143a: add    rdi,0x10
    0x246143e: lea    rsi,[rsp+0x4]
    0x2461443: mov    rdx,rax
    0x2461446: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x246144b: add    rsp,0x18
    0x246144f: ret
    */
    throw "TODO: reconstruct 0x2461370";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances>
// XP2 pending 0x256a8a0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances>::CollectionFactory() {
    /* XP2 assembly
    0x256a8a0: push   r14
    0x256a8a2: push   rbx
    0x256a8a3: push   rax
    0x256a8a4: mov    rbx,rdi
    0x256a8a7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x256a8ac: mov    rax,QWORD PTR [rip+0x159c52d]        # 3b06de0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances>+0x76648>
    0x256a8b3: add    rax,0x10
    0x256a8b7: mov    QWORD PTR [rbx],rax
    0x256a8ba: lea    rdi,[rip+0x9330cd]        # 2e9d98e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x825e>
    0x256a8c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x256a8c6: mov    DWORD PTR [rbx+0x8],eax
    0x256a8c9: xorps  xmm0,xmm0
    0x256a8cc: movups XMMWORD PTR [rbx+0x10],xmm0
    0x256a8d0: mov    QWORD PTR [rbx+0x20],0x0
    0x256a8d8: add    rsp,0x8
    0x256a8dc: pop    rbx
    0x256a8dd: pop    r14
    0x256a8df: ret
    0x256a8e0: mov    r14,rax
    0x256a8e3: mov    rdi,rbx
    0x256a8e6: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x256a8eb: mov    rdi,r14
    0x256a8ee: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x256a8a0";
}
// XP2 pending 0x256a9d0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances>::~CollectionFactory() {
    /* XP2 assembly
    0x256a9d0: push   rbx
    0x256a9d1: mov    rbx,rdi
    0x256a9d4: mov    rax,QWORD PTR [rip+0x159c405]        # 3b06de0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances>+0x76648>
    0x256a9db: add    rax,0x10
    0x256a9df: mov    QWORD PTR [rbx],rax
    0x256a9e2: lea    rdi,[rbx+0x10]
    0x256a9e6: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x256a9eb: mov    rdi,rbx
    0x256a9ee: pop    rbx
    0x256a9ef: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x256a9d0";
}
// XP2 pending 0x256aa00
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances>::~CollectionFactory() {
    /* XP2 assembly
    0x256aa00: push   rbx
    0x256aa01: mov    rbx,rdi
    0x256aa04: call   1f4ecf0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances>::~CollectionFactory()@plt>
    0x256aa09: mov    rdi,rbx
    0x256aa0c: pop    rbx
    0x256aa0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x256aa00";
}
// XP2 pending 0x256aa20
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances>::GetTypeId() const {
    /* XP2 assembly
    0x256aa20: mov    eax,DWORD PTR [rdi+0x8]
    0x256aa23: ret
    */
    throw "TODO: reconstruct 0x256aa20";
}
// XP2 pending 0x256aa30
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances>::GetTypeName() const {
    /* XP2 assembly
    0x256aa30: lea    rax,[rip+0x932f57]        # 2e9d98e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x825e>
    0x256aa37: ret
    */
    throw "TODO: reconstruct 0x256aa30";
}
// XP2 pending 0x256aa40
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x256aa40: ret
    */
    throw "TODO: reconstruct 0x256aa40";
}
// XP2 pending 0x256aa50
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x256aa50: push   r15
    0x256aa52: push   r14
    0x256aa54: push   r12
    0x256aa56: push   rbx
    0x256aa57: sub    rsp,0x58
    0x256aa5b: mov    r15,rdx
    0x256aa5e: mov    r14,rsi
    0x256aa61: mov    rbx,rdi
    0x256aa64: mov    rdi,QWORD PTR [r15+0x8]
    0x256aa68: test   rdi,rdi
    0x256aa6b: je     256aaa8
    0x256aa6d: mov    rax,QWORD PTR [rdi]
    0x256aa70: call   QWORD PTR [rax+0x28]
    0x256aa73: lea    rdi,[rsp+0x10]
    0x256aa78: mov    rsi,r14
    0x256aa7b: mov    edx,eax
    0x256aa7d: call   1e75850 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances>::GetExistingCollection(int) const@plt>
    0x256aa82: cmp    QWORD PTR [rsp+0x10],0x0
    0x256aa88: je     256aab3
    0x256aa8a: mov    rax,QWORD PTR [rsp+0x10]
    0x256aa8f: mov    QWORD PTR [rbx],rax
    0x256aa92: mov    rax,QWORD PTR [rsp+0x18]
    0x256aa97: mov    QWORD PTR [rbx+0x8],rax
    0x256aa9b: xorps  xmm0,xmm0
    0x256aa9e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256aaa3: jmp    256ab83
    0x256aaa8: xorps  xmm0,xmm0
    0x256aaab: movups XMMWORD PTR [rbx],xmm0
    0x256aaae: jmp    256ab8d
    0x256aab3: lea    r12,[rsp+0x8]
    0x256aab8: mov    rdi,r12
    0x256aabb: call   1f1b250 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances>::Allocator()@plt>
    0x256aac0: lea    rdi,[rsp+0x30]
    0x256aac5: mov    rsi,r12
    0x256aac8: call   1e0db30 <std::__1::shared_ptr<GameEffects::Collections::PlayerAlliances> std::__1::shared_ptr<GameEffects::Collections::PlayerAlliances>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances>>(GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances> const&)@plt>
    0x256aacd: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x256aad2: xorps  xmm1,xmm1
    0x256aad5: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x256aada: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x256aadf: movups XMMWORD PTR [rsp+0x48],xmm1
    0x256aae4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256aae9: lea    rdi,[rsp+0x48]
    0x256aaee: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256aaf3: lea    rdi,[rsp+0x30]
    0x256aaf8: call   1e1c4b0 <std::__1::shared_ptr<GameEffects::Collections::PlayerAlliances>::~shared_ptr()@plt>
    0x256aafd: mov    rdi,QWORD PTR [rsp+0x10]
    0x256ab02: test   rdi,rdi
    0x256ab05: je     256ab73
    0x256ab07: mov    rax,QWORD PTR [rdi]
    0x256ab0a: mov    rsi,r15
    0x256ab0d: call   QWORD PTR [rax]
    0x256ab0f: test   al,al
    0x256ab11: je     256ab73
    0x256ab13: mov    rax,QWORD PTR [rsp+0x10]
    0x256ab18: mov    QWORD PTR [rsp+0x20],rax
    0x256ab1d: mov    rax,QWORD PTR [rsp+0x18]
    0x256ab22: mov    QWORD PTR [rsp+0x28],rax
    0x256ab27: test   rax,rax
    0x256ab2a: je     256ab35
    0x256ab2c: lock add QWORD PTR [rax+0x8],0x1
    0x256ab35: mov    rdi,QWORD PTR [r15+0x8]
    0x256ab39: mov    rax,QWORD PTR [rdi]
    0x256ab3c: call   QWORD PTR [rax+0x28]
    0x256ab3f: lea    rsi,[rsp+0x20]
    0x256ab44: mov    rdi,r14
    0x256ab47: mov    edx,eax
    0x256ab49: call   1f6fc30 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x256ab4e: lea    rdi,[rsp+0x20]
    0x256ab53: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256ab58: mov    rax,QWORD PTR [rsp+0x10]
    0x256ab5d: mov    QWORD PTR [rbx],rax
    0x256ab60: mov    rax,QWORD PTR [rsp+0x18]
    0x256ab65: mov    QWORD PTR [rbx+0x8],rax
    0x256ab69: xorps  xmm0,xmm0
    0x256ab6c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256ab71: jmp    256ab79
    0x256ab73: xorps  xmm0,xmm0
    0x256ab76: movups XMMWORD PTR [rbx],xmm0
    0x256ab79: lea    rdi,[rsp+0x8]
    0x256ab7e: call   1f30470 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances>::~Allocator()@plt>
    0x256ab83: lea    rdi,[rsp+0x10]
    0x256ab88: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256ab8d: mov    rax,rbx
    0x256ab90: add    rsp,0x58
    0x256ab94: pop    rbx
    0x256ab95: pop    r12
    0x256ab97: pop    r14
    0x256ab99: pop    r15
    0x256ab9b: ret
    0x256ab9c: mov    rbx,rax
    0x256ab9f: lea    rdi,[rsp+0x20]
    0x256aba4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256aba9: jmp    256abb0
    0x256abab: jmp    256abad
    0x256abad: mov    rbx,rax
    0x256abb0: lea    rdi,[rsp+0x8]
    0x256abb5: call   1f30470 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerAlliances>::~Allocator()@plt>
    0x256abba: lea    rdi,[rsp+0x10]
    0x256abbf: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256abc4: mov    rdi,rbx
    0x256abc7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x256aa50";
}
// XP2 pending 0x256abd0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x256abd0: push   rbp
    0x256abd1: push   r15
    0x256abd3: push   r14
    0x256abd5: push   r12
    0x256abd7: push   rbx
    0x256abd8: sub    rsp,0x10
    0x256abdc: mov    r12d,edx
    0x256abdf: mov    r14,rdi
    0x256abe2: mov    rbx,QWORD PTR [rsi+0x10]
    0x256abe6: mov    rbp,QWORD PTR [rsi+0x18]
    0x256abea: cmp    rbx,rbp
    0x256abed: je     256ac2a
    0x256abef: sub    rbp,rbx
    0x256abf2: add    rbx,0x8
    0x256abf6: mov    r15,rsp
    0x256abf9: nop    DWORD PTR [rax+0x0]
    0x256ac00: cmp    DWORD PTR [rbx-0x8],r12d
    0x256ac04: jne    256ac20
    0x256ac06: mov    rdi,r15
    0x256ac09: mov    rsi,rbx
    0x256ac0c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x256ac11: cmp    QWORD PTR [rsp],0x0
    0x256ac16: jne    256ac33
    0x256ac18: mov    rdi,r15
    0x256ac1b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256ac20: add    rbx,0x18
    0x256ac24: add    rbp,0xffffffffffffffe8
    0x256ac28: jne    256ac00
    0x256ac2a: xorps  xmm0,xmm0
    0x256ac2d: movups XMMWORD PTR [r14],xmm0
    0x256ac31: jmp    256ac52
    0x256ac33: mov    rax,QWORD PTR [rsp]
    0x256ac37: mov    QWORD PTR [r14],rax
    0x256ac3a: mov    rax,QWORD PTR [rsp+0x8]
    0x256ac3f: mov    QWORD PTR [r14+0x8],rax
    0x256ac43: xorps  xmm0,xmm0
    0x256ac46: movaps XMMWORD PTR [rsp],xmm0
    0x256ac4a: mov    rdi,rsp
    0x256ac4d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256ac52: mov    rax,r14
    0x256ac55: add    rsp,0x10
    0x256ac59: pop    rbx
    0x256ac5a: pop    r12
    0x256ac5c: pop    r14
    0x256ac5e: pop    r15
    0x256ac60: pop    rbp
    0x256ac61: ret
    */
    throw "TODO: reconstruct 0x256abd0";
}
// XP2 pending 0x256acb0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerAlliances>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x256acb0: sub    rsp,0x18
    0x256acb4: mov    DWORD PTR [rsp+0x4],edx
    0x256acb8: mov    rax,rsi
    0x256acbb: mov    rcx,QWORD PTR [rdi+0x10]
    0x256acbf: mov    rdx,QWORD PTR [rdi+0x18]
    0x256acc3: cmp    rcx,rdx
    0x256acc6: je     256acec
    0x256acc8: nop    DWORD PTR [rax+rax*1+0x0]
    0x256acd0: mov    rsi,QWORD PTR [rcx+0x10]
    0x256acd4: test   rsi,rsi
    0x256acd7: je     256ad27
    0x256acd9: mov    rsi,QWORD PTR [rsi+0x8]
    0x256acdd: cmp    rsi,0xffffffffffffffff
    0x256ace1: je     256ad27
    0x256ace3: add    rcx,0x18
    0x256ace7: cmp    rdx,rcx
    0x256acea: jne    256acd0
    0x256acec: mov    rcx,QWORD PTR [rdi+0x18]
    0x256acf0: cmp    rcx,QWORD PTR [rdi+0x20]
    0x256acf4: jae    256ad7a
    0x256acfa: mov    edx,DWORD PTR [rsp+0x4]
    0x256acfe: mov    DWORD PTR [rcx],edx
    0x256ad00: mov    rdx,QWORD PTR [rax]
    0x256ad03: mov    QWORD PTR [rcx+0x8],rdx
    0x256ad07: mov    rax,QWORD PTR [rax+0x8]
    0x256ad0b: mov    QWORD PTR [rcx+0x10],rax
    0x256ad0f: test   rax,rax
    0x256ad12: je     256ad1d
    0x256ad14: lock add QWORD PTR [rax+0x10],0x1
    0x256ad1d: add    QWORD PTR [rdi+0x18],0x18
    0x256ad22: add    rsp,0x18
    0x256ad26: ret
    0x256ad27: mov    edx,DWORD PTR [rsp+0x4]
    0x256ad2b: mov    DWORD PTR [rcx],edx
    0x256ad2d: mov    rdx,QWORD PTR [rax]
    0x256ad30: mov    QWORD PTR [rsp+0x8],rdx
    0x256ad35: mov    rax,QWORD PTR [rax+0x8]
    0x256ad39: mov    QWORD PTR [rsp+0x10],rax
    0x256ad3e: test   rax,rax
    0x256ad41: je     256ad4c
    0x256ad43: lock add QWORD PTR [rax+0x10],0x1
    0x256ad4c: mov    rax,QWORD PTR [rcx+0x8]
    0x256ad50: mov    QWORD PTR [rsp+0x8],rax
    0x256ad55: mov    QWORD PTR [rcx+0x8],rdx
    0x256ad59: mov    rax,QWORD PTR [rsp+0x10]
    0x256ad5e: mov    rdx,QWORD PTR [rcx+0x10]
    0x256ad62: mov    QWORD PTR [rsp+0x10],rdx
    0x256ad67: mov    QWORD PTR [rcx+0x10],rax
    0x256ad6b: lea    rdi,[rsp+0x8]
    0x256ad70: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x256ad75: add    rsp,0x18
    0x256ad79: ret
    0x256ad7a: add    rdi,0x10
    0x256ad7e: lea    rsi,[rsp+0x4]
    0x256ad83: mov    rdx,rax
    0x256ad86: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x256ad8b: add    rsp,0x18
    0x256ad8f: ret
    */
    throw "TODO: reconstruct 0x256acb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities>
// XP2 pending 0x256b170
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities>::CollectionFactory() {
    /* XP2 assembly
    0x256b170: push   r14
    0x256b172: push   rbx
    0x256b173: push   rax
    0x256b174: mov    rbx,rdi
    0x256b177: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x256b17c: mov    rax,QWORD PTR [rip+0x15a30b5]        # 3b0e238 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities>+0x7d9f0>
    0x256b183: add    rax,0x10
    0x256b187: mov    QWORD PTR [rbx],rax
    0x256b18a: lea    rdi,[rip+0x932819]        # 2e9d9aa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x827a>
    0x256b191: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x256b196: mov    DWORD PTR [rbx+0x8],eax
    0x256b199: xorps  xmm0,xmm0
    0x256b19c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x256b1a0: mov    QWORD PTR [rbx+0x20],0x0
    0x256b1a8: add    rsp,0x8
    0x256b1ac: pop    rbx
    0x256b1ad: pop    r14
    0x256b1af: ret
    0x256b1b0: mov    r14,rax
    0x256b1b3: mov    rdi,rbx
    0x256b1b6: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x256b1bb: mov    rdi,r14
    0x256b1be: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x256b170";
}
// XP2 pending 0x256b2a0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities>::~CollectionFactory() {
    /* XP2 assembly
    0x256b2a0: push   rbx
    0x256b2a1: mov    rbx,rdi
    0x256b2a4: mov    rax,QWORD PTR [rip+0x15a2f8d]        # 3b0e238 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities>+0x7d9f0>
    0x256b2ab: add    rax,0x10
    0x256b2af: mov    QWORD PTR [rbx],rax
    0x256b2b2: lea    rdi,[rbx+0x10]
    0x256b2b6: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x256b2bb: mov    rdi,rbx
    0x256b2be: pop    rbx
    0x256b2bf: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x256b2a0";
}
// XP2 pending 0x256b2d0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities>::~CollectionFactory() {
    /* XP2 assembly
    0x256b2d0: push   rbx
    0x256b2d1: mov    rbx,rdi
    0x256b2d4: call   1f85e90 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities>::~CollectionFactory()@plt>
    0x256b2d9: mov    rdi,rbx
    0x256b2dc: pop    rbx
    0x256b2dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x256b2d0";
}
// XP2 pending 0x256b2f0
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities>::GetTypeId() const {
    /* XP2 assembly
    0x256b2f0: mov    eax,DWORD PTR [rdi+0x8]
    0x256b2f3: ret
    */
    throw "TODO: reconstruct 0x256b2f0";
}
// XP2 pending 0x256b300
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities>::GetTypeName() const {
    /* XP2 assembly
    0x256b300: lea    rax,[rip+0x9326a3]        # 2e9d9aa <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x827a>
    0x256b307: ret
    */
    throw "TODO: reconstruct 0x256b300";
}
// XP2 pending 0x256b310
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x256b310: ret
    */
    throw "TODO: reconstruct 0x256b310";
}
// XP2 pending 0x256b320
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x256b320: push   r15
    0x256b322: push   r14
    0x256b324: push   r12
    0x256b326: push   rbx
    0x256b327: sub    rsp,0x58
    0x256b32b: mov    r15,rdx
    0x256b32e: mov    r14,rsi
    0x256b331: mov    rbx,rdi
    0x256b334: mov    rdi,QWORD PTR [r15+0x8]
    0x256b338: test   rdi,rdi
    0x256b33b: je     256b378
    0x256b33d: mov    rax,QWORD PTR [rdi]
    0x256b340: call   QWORD PTR [rax+0x28]
    0x256b343: lea    rdi,[rsp+0x10]
    0x256b348: mov    rsi,r14
    0x256b34b: mov    edx,eax
    0x256b34d: call   1ed8a70 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities>::GetExistingCollection(int) const@plt>
    0x256b352: cmp    QWORD PTR [rsp+0x10],0x0
    0x256b358: je     256b383
    0x256b35a: mov    rax,QWORD PTR [rsp+0x10]
    0x256b35f: mov    QWORD PTR [rbx],rax
    0x256b362: mov    rax,QWORD PTR [rsp+0x18]
    0x256b367: mov    QWORD PTR [rbx+0x8],rax
    0x256b36b: xorps  xmm0,xmm0
    0x256b36e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256b373: jmp    256b453
    0x256b378: xorps  xmm0,xmm0
    0x256b37b: movups XMMWORD PTR [rbx],xmm0
    0x256b37e: jmp    256b45d
    0x256b383: lea    r12,[rsp+0x8]
    0x256b388: mov    rdi,r12
    0x256b38b: call   1f25ee0 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities>::Allocator()@plt>
    0x256b390: lea    rdi,[rsp+0x30]
    0x256b395: mov    rsi,r12
    0x256b398: call   1e2e6a0 <std::__1::shared_ptr<GameEffects::Collections::PlayerBuiltCities> std::__1::shared_ptr<GameEffects::Collections::PlayerBuiltCities>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities>>(GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities> const&)@plt>
    0x256b39d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x256b3a2: xorps  xmm1,xmm1
    0x256b3a5: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x256b3aa: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x256b3af: movups XMMWORD PTR [rsp+0x48],xmm1
    0x256b3b4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256b3b9: lea    rdi,[rsp+0x48]
    0x256b3be: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256b3c3: lea    rdi,[rsp+0x30]
    0x256b3c8: call   1f69ae0 <std::__1::shared_ptr<GameEffects::Collections::PlayerBuiltCities>::~shared_ptr()@plt>
    0x256b3cd: mov    rdi,QWORD PTR [rsp+0x10]
    0x256b3d2: test   rdi,rdi
    0x256b3d5: je     256b443
    0x256b3d7: mov    rax,QWORD PTR [rdi]
    0x256b3da: mov    rsi,r15
    0x256b3dd: call   QWORD PTR [rax]
    0x256b3df: test   al,al
    0x256b3e1: je     256b443
    0x256b3e3: mov    rax,QWORD PTR [rsp+0x10]
    0x256b3e8: mov    QWORD PTR [rsp+0x20],rax
    0x256b3ed: mov    rax,QWORD PTR [rsp+0x18]
    0x256b3f2: mov    QWORD PTR [rsp+0x28],rax
    0x256b3f7: test   rax,rax
    0x256b3fa: je     256b405
    0x256b3fc: lock add QWORD PTR [rax+0x8],0x1
    0x256b405: mov    rdi,QWORD PTR [r15+0x8]
    0x256b409: mov    rax,QWORD PTR [rdi]
    0x256b40c: call   QWORD PTR [rax+0x28]
    0x256b40f: lea    rsi,[rsp+0x20]
    0x256b414: mov    rdi,r14
    0x256b417: mov    edx,eax
    0x256b419: call   1e5a620 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x256b41e: lea    rdi,[rsp+0x20]
    0x256b423: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256b428: mov    rax,QWORD PTR [rsp+0x10]
    0x256b42d: mov    QWORD PTR [rbx],rax
    0x256b430: mov    rax,QWORD PTR [rsp+0x18]
    0x256b435: mov    QWORD PTR [rbx+0x8],rax
    0x256b439: xorps  xmm0,xmm0
    0x256b43c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256b441: jmp    256b449
    0x256b443: xorps  xmm0,xmm0
    0x256b446: movups XMMWORD PTR [rbx],xmm0
    0x256b449: lea    rdi,[rsp+0x8]
    0x256b44e: call   1ed8be0 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities>::~Allocator()@plt>
    0x256b453: lea    rdi,[rsp+0x10]
    0x256b458: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256b45d: mov    rax,rbx
    0x256b460: add    rsp,0x58
    0x256b464: pop    rbx
    0x256b465: pop    r12
    0x256b467: pop    r14
    0x256b469: pop    r15
    0x256b46b: ret
    0x256b46c: mov    rbx,rax
    0x256b46f: lea    rdi,[rsp+0x20]
    0x256b474: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256b479: jmp    256b480
    0x256b47b: jmp    256b47d
    0x256b47d: mov    rbx,rax
    0x256b480: lea    rdi,[rsp+0x8]
    0x256b485: call   1ed8be0 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerBuiltCities>::~Allocator()@plt>
    0x256b48a: lea    rdi,[rsp+0x10]
    0x256b48f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256b494: mov    rdi,rbx
    0x256b497: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x256b320";
}
// XP2 pending 0x256b4a0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x256b4a0: push   rbp
    0x256b4a1: push   r15
    0x256b4a3: push   r14
    0x256b4a5: push   r12
    0x256b4a7: push   rbx
    0x256b4a8: sub    rsp,0x10
    0x256b4ac: mov    r12d,edx
    0x256b4af: mov    r14,rdi
    0x256b4b2: mov    rbx,QWORD PTR [rsi+0x10]
    0x256b4b6: mov    rbp,QWORD PTR [rsi+0x18]
    0x256b4ba: cmp    rbx,rbp
    0x256b4bd: je     256b4fa
    0x256b4bf: sub    rbp,rbx
    0x256b4c2: add    rbx,0x8
    0x256b4c6: mov    r15,rsp
    0x256b4c9: nop    DWORD PTR [rax+0x0]
    0x256b4d0: cmp    DWORD PTR [rbx-0x8],r12d
    0x256b4d4: jne    256b4f0
    0x256b4d6: mov    rdi,r15
    0x256b4d9: mov    rsi,rbx
    0x256b4dc: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x256b4e1: cmp    QWORD PTR [rsp],0x0
    0x256b4e6: jne    256b503
    0x256b4e8: mov    rdi,r15
    0x256b4eb: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256b4f0: add    rbx,0x18
    0x256b4f4: add    rbp,0xffffffffffffffe8
    0x256b4f8: jne    256b4d0
    0x256b4fa: xorps  xmm0,xmm0
    0x256b4fd: movups XMMWORD PTR [r14],xmm0
    0x256b501: jmp    256b522
    0x256b503: mov    rax,QWORD PTR [rsp]
    0x256b507: mov    QWORD PTR [r14],rax
    0x256b50a: mov    rax,QWORD PTR [rsp+0x8]
    0x256b50f: mov    QWORD PTR [r14+0x8],rax
    0x256b513: xorps  xmm0,xmm0
    0x256b516: movaps XMMWORD PTR [rsp],xmm0
    0x256b51a: mov    rdi,rsp
    0x256b51d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256b522: mov    rax,r14
    0x256b525: add    rsp,0x10
    0x256b529: pop    rbx
    0x256b52a: pop    r12
    0x256b52c: pop    r14
    0x256b52e: pop    r15
    0x256b530: pop    rbp
    0x256b531: ret
    */
    throw "TODO: reconstruct 0x256b4a0";
}
// XP2 pending 0x256b580
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerBuiltCities>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x256b580: sub    rsp,0x18
    0x256b584: mov    DWORD PTR [rsp+0x4],edx
    0x256b588: mov    rax,rsi
    0x256b58b: mov    rcx,QWORD PTR [rdi+0x10]
    0x256b58f: mov    rdx,QWORD PTR [rdi+0x18]
    0x256b593: cmp    rcx,rdx
    0x256b596: je     256b5bc
    0x256b598: nop    DWORD PTR [rax+rax*1+0x0]
    0x256b5a0: mov    rsi,QWORD PTR [rcx+0x10]
    0x256b5a4: test   rsi,rsi
    0x256b5a7: je     256b5f7
    0x256b5a9: mov    rsi,QWORD PTR [rsi+0x8]
    0x256b5ad: cmp    rsi,0xffffffffffffffff
    0x256b5b1: je     256b5f7
    0x256b5b3: add    rcx,0x18
    0x256b5b7: cmp    rdx,rcx
    0x256b5ba: jne    256b5a0
    0x256b5bc: mov    rcx,QWORD PTR [rdi+0x18]
    0x256b5c0: cmp    rcx,QWORD PTR [rdi+0x20]
    0x256b5c4: jae    256b64a
    0x256b5ca: mov    edx,DWORD PTR [rsp+0x4]
    0x256b5ce: mov    DWORD PTR [rcx],edx
    0x256b5d0: mov    rdx,QWORD PTR [rax]
    0x256b5d3: mov    QWORD PTR [rcx+0x8],rdx
    0x256b5d7: mov    rax,QWORD PTR [rax+0x8]
    0x256b5db: mov    QWORD PTR [rcx+0x10],rax
    0x256b5df: test   rax,rax
    0x256b5e2: je     256b5ed
    0x256b5e4: lock add QWORD PTR [rax+0x10],0x1
    0x256b5ed: add    QWORD PTR [rdi+0x18],0x18
    0x256b5f2: add    rsp,0x18
    0x256b5f6: ret
    0x256b5f7: mov    edx,DWORD PTR [rsp+0x4]
    0x256b5fb: mov    DWORD PTR [rcx],edx
    0x256b5fd: mov    rdx,QWORD PTR [rax]
    0x256b600: mov    QWORD PTR [rsp+0x8],rdx
    0x256b605: mov    rax,QWORD PTR [rax+0x8]
    0x256b609: mov    QWORD PTR [rsp+0x10],rax
    0x256b60e: test   rax,rax
    0x256b611: je     256b61c
    0x256b613: lock add QWORD PTR [rax+0x10],0x1
    0x256b61c: mov    rax,QWORD PTR [rcx+0x8]
    0x256b620: mov    QWORD PTR [rsp+0x8],rax
    0x256b625: mov    QWORD PTR [rcx+0x8],rdx
    0x256b629: mov    rax,QWORD PTR [rsp+0x10]
    0x256b62e: mov    rdx,QWORD PTR [rcx+0x10]
    0x256b632: mov    QWORD PTR [rsp+0x10],rdx
    0x256b637: mov    QWORD PTR [rcx+0x10],rax
    0x256b63b: lea    rdi,[rsp+0x8]
    0x256b640: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x256b645: add    rsp,0x18
    0x256b649: ret
    0x256b64a: add    rdi,0x10
    0x256b64e: lea    rsi,[rsp+0x4]
    0x256b653: mov    rdx,rax
    0x256b656: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x256b65b: add    rsp,0x18
    0x256b65f: ret
    */
    throw "TODO: reconstruct 0x256b580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity>
// XP2 pending 0x24617f0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity>::CollectionFactory() {
    /* XP2 assembly
    0x24617f0: push   r14
    0x24617f2: push   rbx
    0x24617f3: push   rax
    0x24617f4: mov    rbx,rdi
    0x24617f7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x24617fc: mov    rax,QWORD PTR [rip+0x16a8dad]        # 3b0a5b0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity>+0x978f8>
    0x2461803: add    rax,0x10
    0x2461807: mov    QWORD PTR [rbx],rax
    0x246180a: lea    rdi,[rip+0x9b2551]        # 2e13d62 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x22b2>
    0x2461811: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2461816: mov    DWORD PTR [rbx+0x8],eax
    0x2461819: xorps  xmm0,xmm0
    0x246181c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2461820: mov    QWORD PTR [rbx+0x20],0x0
    0x2461828: add    rsp,0x8
    0x246182c: pop    rbx
    0x246182d: pop    r14
    0x246182f: ret
    0x2461830: mov    r14,rax
    0x2461833: mov    rdi,rbx
    0x2461836: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x246183b: mov    rdi,r14
    0x246183e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24617f0";
}
// XP2 pending 0x2461920
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity>::~CollectionFactory() {
    /* XP2 assembly
    0x2461920: push   rbx
    0x2461921: mov    rbx,rdi
    0x2461924: mov    rax,QWORD PTR [rip+0x16a8c85]        # 3b0a5b0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity>+0x978f8>
    0x246192b: add    rax,0x10
    0x246192f: mov    QWORD PTR [rbx],rax
    0x2461932: lea    rdi,[rbx+0x10]
    0x2461936: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x246193b: mov    rdi,rbx
    0x246193e: pop    rbx
    0x246193f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2461920";
}
// XP2 pending 0x2461950
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity>::~CollectionFactory() {
    /* XP2 assembly
    0x2461950: push   rbx
    0x2461951: mov    rbx,rdi
    0x2461954: call   1e632e0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity>::~CollectionFactory()@plt>
    0x2461959: mov    rdi,rbx
    0x246195c: pop    rbx
    0x246195d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2461950";
}
// XP2 pending 0x2461970
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity>::GetTypeId() const {
    /* XP2 assembly
    0x2461970: mov    eax,DWORD PTR [rdi+0x8]
    0x2461973: ret
    */
    throw "TODO: reconstruct 0x2461970";
}
// XP2 pending 0x2461980
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity>::GetTypeName() const {
    /* XP2 assembly
    0x2461980: lea    rax,[rip+0x9b23db]        # 2e13d62 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x22b2>
    0x2461987: ret
    */
    throw "TODO: reconstruct 0x2461980";
}
// XP2 pending 0x2461990
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2461990: ret
    */
    throw "TODO: reconstruct 0x2461990";
}
// XP2 pending 0x24619a0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x24619a0: push   r15
    0x24619a2: push   r14
    0x24619a4: push   r12
    0x24619a6: push   rbx
    0x24619a7: sub    rsp,0x58
    0x24619ab: mov    r15,rdx
    0x24619ae: mov    r14,rsi
    0x24619b1: mov    rbx,rdi
    0x24619b4: mov    rdi,QWORD PTR [r15+0x8]
    0x24619b8: test   rdi,rdi
    0x24619bb: je     24619f8
    0x24619bd: mov    rax,QWORD PTR [rdi]
    0x24619c0: call   QWORD PTR [rax+0x28]
    0x24619c3: lea    rdi,[rsp+0x10]
    0x24619c8: mov    rsi,r14
    0x24619cb: mov    edx,eax
    0x24619cd: call   1e21840 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity>::GetExistingCollection(int) const@plt>
    0x24619d2: cmp    QWORD PTR [rsp+0x10],0x0
    0x24619d8: je     2461a03
    0x24619da: mov    rax,QWORD PTR [rsp+0x10]
    0x24619df: mov    QWORD PTR [rbx],rax
    0x24619e2: mov    rax,QWORD PTR [rsp+0x18]
    0x24619e7: mov    QWORD PTR [rbx+0x8],rax
    0x24619eb: xorps  xmm0,xmm0
    0x24619ee: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24619f3: jmp    2461ad3
    0x24619f8: xorps  xmm0,xmm0
    0x24619fb: movups XMMWORD PTR [rbx],xmm0
    0x24619fe: jmp    2461add
    0x2461a03: lea    r12,[rsp+0x8]
    0x2461a08: mov    rdi,r12
    0x2461a0b: call   1e1c420 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity>::Allocator()@plt>
    0x2461a10: lea    rdi,[rsp+0x30]
    0x2461a15: mov    rsi,r12
    0x2461a18: call   1e0cb50 <std::__1::shared_ptr<GameEffects::Collections::PlayerCapitalCity> std::__1::shared_ptr<GameEffects::Collections::PlayerCapitalCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity>>(GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity> const&)@plt>
    0x2461a1d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2461a22: xorps  xmm1,xmm1
    0x2461a25: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x2461a2a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x2461a2f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2461a34: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2461a39: lea    rdi,[rsp+0x48]
    0x2461a3e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2461a43: lea    rdi,[rsp+0x30]
    0x2461a48: call   1edf610 <std::__1::shared_ptr<GameEffects::Collections::PlayerCapitalCity>::~shared_ptr()@plt>
    0x2461a4d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2461a52: test   rdi,rdi
    0x2461a55: je     2461ac3
    0x2461a57: mov    rax,QWORD PTR [rdi]
    0x2461a5a: mov    rsi,r15
    0x2461a5d: call   QWORD PTR [rax]
    0x2461a5f: test   al,al
    0x2461a61: je     2461ac3
    0x2461a63: mov    rax,QWORD PTR [rsp+0x10]
    0x2461a68: mov    QWORD PTR [rsp+0x20],rax
    0x2461a6d: mov    rax,QWORD PTR [rsp+0x18]
    0x2461a72: mov    QWORD PTR [rsp+0x28],rax
    0x2461a77: test   rax,rax
    0x2461a7a: je     2461a85
    0x2461a7c: lock add QWORD PTR [rax+0x8],0x1
    0x2461a85: mov    rdi,QWORD PTR [r15+0x8]
    0x2461a89: mov    rax,QWORD PTR [rdi]
    0x2461a8c: call   QWORD PTR [rax+0x28]
    0x2461a8f: lea    rsi,[rsp+0x20]
    0x2461a94: mov    rdi,r14
    0x2461a97: mov    edx,eax
    0x2461a99: call   1f7c950 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x2461a9e: lea    rdi,[rsp+0x20]
    0x2461aa3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2461aa8: mov    rax,QWORD PTR [rsp+0x10]
    0x2461aad: mov    QWORD PTR [rbx],rax
    0x2461ab0: mov    rax,QWORD PTR [rsp+0x18]
    0x2461ab5: mov    QWORD PTR [rbx+0x8],rax
    0x2461ab9: xorps  xmm0,xmm0
    0x2461abc: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2461ac1: jmp    2461ac9
    0x2461ac3: xorps  xmm0,xmm0
    0x2461ac6: movups XMMWORD PTR [rbx],xmm0
    0x2461ac9: lea    rdi,[rsp+0x8]
    0x2461ace: call   1f54c10 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity>::~Allocator()@plt>
    0x2461ad3: lea    rdi,[rsp+0x10]
    0x2461ad8: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2461add: mov    rax,rbx
    0x2461ae0: add    rsp,0x58
    0x2461ae4: pop    rbx
    0x2461ae5: pop    r12
    0x2461ae7: pop    r14
    0x2461ae9: pop    r15
    0x2461aeb: ret
    0x2461aec: mov    rbx,rax
    0x2461aef: lea    rdi,[rsp+0x20]
    0x2461af4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2461af9: jmp    2461b00
    0x2461afb: jmp    2461afd
    0x2461afd: mov    rbx,rax
    0x2461b00: lea    rdi,[rsp+0x8]
    0x2461b05: call   1f54c10 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapitalCity>::~Allocator()@plt>
    0x2461b0a: lea    rdi,[rsp+0x10]
    0x2461b0f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2461b14: mov    rdi,rbx
    0x2461b17: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24619a0";
}
// XP2 pending 0x2461b20
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2461b20: push   rbp
    0x2461b21: push   r15
    0x2461b23: push   r14
    0x2461b25: push   r12
    0x2461b27: push   rbx
    0x2461b28: sub    rsp,0x10
    0x2461b2c: mov    r12d,edx
    0x2461b2f: mov    r14,rdi
    0x2461b32: mov    rbx,QWORD PTR [rsi+0x10]
    0x2461b36: mov    rbp,QWORD PTR [rsi+0x18]
    0x2461b3a: cmp    rbx,rbp
    0x2461b3d: je     2461b7a
    0x2461b3f: sub    rbp,rbx
    0x2461b42: add    rbx,0x8
    0x2461b46: mov    r15,rsp
    0x2461b49: nop    DWORD PTR [rax+0x0]
    0x2461b50: cmp    DWORD PTR [rbx-0x8],r12d
    0x2461b54: jne    2461b70
    0x2461b56: mov    rdi,r15
    0x2461b59: mov    rsi,rbx
    0x2461b5c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2461b61: cmp    QWORD PTR [rsp],0x0
    0x2461b66: jne    2461b83
    0x2461b68: mov    rdi,r15
    0x2461b6b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2461b70: add    rbx,0x18
    0x2461b74: add    rbp,0xffffffffffffffe8
    0x2461b78: jne    2461b50
    0x2461b7a: xorps  xmm0,xmm0
    0x2461b7d: movups XMMWORD PTR [r14],xmm0
    0x2461b81: jmp    2461ba2
    0x2461b83: mov    rax,QWORD PTR [rsp]
    0x2461b87: mov    QWORD PTR [r14],rax
    0x2461b8a: mov    rax,QWORD PTR [rsp+0x8]
    0x2461b8f: mov    QWORD PTR [r14+0x8],rax
    0x2461b93: xorps  xmm0,xmm0
    0x2461b96: movaps XMMWORD PTR [rsp],xmm0
    0x2461b9a: mov    rdi,rsp
    0x2461b9d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2461ba2: mov    rax,r14
    0x2461ba5: add    rsp,0x10
    0x2461ba9: pop    rbx
    0x2461baa: pop    r12
    0x2461bac: pop    r14
    0x2461bae: pop    r15
    0x2461bb0: pop    rbp
    0x2461bb1: ret
    */
    throw "TODO: reconstruct 0x2461b20";
}
// XP2 pending 0x2461c00
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapitalCity>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2461c00: sub    rsp,0x18
    0x2461c04: mov    DWORD PTR [rsp+0x4],edx
    0x2461c08: mov    rax,rsi
    0x2461c0b: mov    rcx,QWORD PTR [rdi+0x10]
    0x2461c0f: mov    rdx,QWORD PTR [rdi+0x18]
    0x2461c13: cmp    rcx,rdx
    0x2461c16: je     2461c3c
    0x2461c18: nop    DWORD PTR [rax+rax*1+0x0]
    0x2461c20: mov    rsi,QWORD PTR [rcx+0x10]
    0x2461c24: test   rsi,rsi
    0x2461c27: je     2461c77
    0x2461c29: mov    rsi,QWORD PTR [rsi+0x8]
    0x2461c2d: cmp    rsi,0xffffffffffffffff
    0x2461c31: je     2461c77
    0x2461c33: add    rcx,0x18
    0x2461c37: cmp    rdx,rcx
    0x2461c3a: jne    2461c20
    0x2461c3c: mov    rcx,QWORD PTR [rdi+0x18]
    0x2461c40: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2461c44: jae    2461cca
    0x2461c4a: mov    edx,DWORD PTR [rsp+0x4]
    0x2461c4e: mov    DWORD PTR [rcx],edx
    0x2461c50: mov    rdx,QWORD PTR [rax]
    0x2461c53: mov    QWORD PTR [rcx+0x8],rdx
    0x2461c57: mov    rax,QWORD PTR [rax+0x8]
    0x2461c5b: mov    QWORD PTR [rcx+0x10],rax
    0x2461c5f: test   rax,rax
    0x2461c62: je     2461c6d
    0x2461c64: lock add QWORD PTR [rax+0x10],0x1
    0x2461c6d: add    QWORD PTR [rdi+0x18],0x18
    0x2461c72: add    rsp,0x18
    0x2461c76: ret
    0x2461c77: mov    edx,DWORD PTR [rsp+0x4]
    0x2461c7b: mov    DWORD PTR [rcx],edx
    0x2461c7d: mov    rdx,QWORD PTR [rax]
    0x2461c80: mov    QWORD PTR [rsp+0x8],rdx
    0x2461c85: mov    rax,QWORD PTR [rax+0x8]
    0x2461c89: mov    QWORD PTR [rsp+0x10],rax
    0x2461c8e: test   rax,rax
    0x2461c91: je     2461c9c
    0x2461c93: lock add QWORD PTR [rax+0x10],0x1
    0x2461c9c: mov    rax,QWORD PTR [rcx+0x8]
    0x2461ca0: mov    QWORD PTR [rsp+0x8],rax
    0x2461ca5: mov    QWORD PTR [rcx+0x8],rdx
    0x2461ca9: mov    rax,QWORD PTR [rsp+0x10]
    0x2461cae: mov    rdx,QWORD PTR [rcx+0x10]
    0x2461cb2: mov    QWORD PTR [rsp+0x10],rdx
    0x2461cb7: mov    QWORD PTR [rcx+0x10],rax
    0x2461cbb: lea    rdi,[rsp+0x8]
    0x2461cc0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2461cc5: add    rsp,0x18
    0x2461cc9: ret
    0x2461cca: add    rdi,0x10
    0x2461cce: lea    rsi,[rsp+0x4]
    0x2461cd3: mov    rdx,rax
    0x2461cd6: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x2461cdb: add    rsp,0x18
    0x2461cdf: ret
    */
    throw "TODO: reconstruct 0x2461c00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities>
// XP2 pending 0x256bb10
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities>::CollectionFactory() {
    /* XP2 assembly
    0x256bb10: push   r14
    0x256bb12: push   rbx
    0x256bb13: push   rax
    0x256bb14: mov    rbx,rdi
    0x256bb17: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x256bb1c: mov    rax,QWORD PTR [rip+0x15aa06d]        # 3b15b90 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities>+0x851f8>
    0x256bb23: add    rax,0x10
    0x256bb27: mov    QWORD PTR [rbx],rax
    0x256bb2a: lea    rdi,[rip+0x931e98]        # 2e9d9c9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8299>
    0x256bb31: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x256bb36: mov    DWORD PTR [rbx+0x8],eax
    0x256bb39: xorps  xmm0,xmm0
    0x256bb3c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x256bb40: mov    QWORD PTR [rbx+0x20],0x0
    0x256bb48: add    rsp,0x8
    0x256bb4c: pop    rbx
    0x256bb4d: pop    r14
    0x256bb4f: ret
    0x256bb50: mov    r14,rax
    0x256bb53: mov    rdi,rbx
    0x256bb56: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x256bb5b: mov    rdi,r14
    0x256bb5e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x256bb10";
}
// XP2 pending 0x256bc40
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities>::~CollectionFactory() {
    /* XP2 assembly
    0x256bc40: push   rbx
    0x256bc41: mov    rbx,rdi
    0x256bc44: mov    rax,QWORD PTR [rip+0x15a9f45]        # 3b15b90 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities>+0x851f8>
    0x256bc4b: add    rax,0x10
    0x256bc4f: mov    QWORD PTR [rbx],rax
    0x256bc52: lea    rdi,[rbx+0x10]
    0x256bc56: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x256bc5b: mov    rdi,rbx
    0x256bc5e: pop    rbx
    0x256bc5f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x256bc40";
}
// XP2 pending 0x256bc70
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities>::~CollectionFactory() {
    /* XP2 assembly
    0x256bc70: push   rbx
    0x256bc71: mov    rbx,rdi
    0x256bc74: call   1e79660 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities>::~CollectionFactory()@plt>
    0x256bc79: mov    rdi,rbx
    0x256bc7c: pop    rbx
    0x256bc7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x256bc70";
}
// XP2 pending 0x256bc90
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities>::GetTypeId() const {
    /* XP2 assembly
    0x256bc90: mov    eax,DWORD PTR [rdi+0x8]
    0x256bc93: ret
    */
    throw "TODO: reconstruct 0x256bc90";
}
// XP2 pending 0x256bca0
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities>::GetTypeName() const {
    /* XP2 assembly
    0x256bca0: lea    rax,[rip+0x931d22]        # 2e9d9c9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8299>
    0x256bca7: ret
    */
    throw "TODO: reconstruct 0x256bca0";
}
// XP2 pending 0x256bcb0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x256bcb0: ret
    */
    throw "TODO: reconstruct 0x256bcb0";
}
// XP2 pending 0x256bcc0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x256bcc0: push   r15
    0x256bcc2: push   r14
    0x256bcc4: push   r12
    0x256bcc6: push   rbx
    0x256bcc7: sub    rsp,0x58
    0x256bccb: mov    r15,rdx
    0x256bcce: mov    r14,rsi
    0x256bcd1: mov    rbx,rdi
    0x256bcd4: mov    rdi,QWORD PTR [r15+0x8]
    0x256bcd8: test   rdi,rdi
    0x256bcdb: je     256bd18
    0x256bcdd: mov    rax,QWORD PTR [rdi]
    0x256bce0: call   QWORD PTR [rax+0x28]
    0x256bce3: lea    rdi,[rsp+0x10]
    0x256bce8: mov    rsi,r14
    0x256bceb: mov    edx,eax
    0x256bced: call   1e5dbd0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities>::GetExistingCollection(int) const@plt>
    0x256bcf2: cmp    QWORD PTR [rsp+0x10],0x0
    0x256bcf8: je     256bd23
    0x256bcfa: mov    rax,QWORD PTR [rsp+0x10]
    0x256bcff: mov    QWORD PTR [rbx],rax
    0x256bd02: mov    rax,QWORD PTR [rsp+0x18]
    0x256bd07: mov    QWORD PTR [rbx+0x8],rax
    0x256bd0b: xorps  xmm0,xmm0
    0x256bd0e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256bd13: jmp    256bdf3
    0x256bd18: xorps  xmm0,xmm0
    0x256bd1b: movups XMMWORD PTR [rbx],xmm0
    0x256bd1e: jmp    256bdfd
    0x256bd23: lea    r12,[rsp+0x8]
    0x256bd28: mov    rdi,r12
    0x256bd2b: call   1f8aa90 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities>::Allocator()@plt>
    0x256bd30: lea    rdi,[rsp+0x30]
    0x256bd35: mov    rsi,r12
    0x256bd38: call   1f85de0 <std::__1::shared_ptr<GameEffects::Collections::PlayerCapturedCities> std::__1::shared_ptr<GameEffects::Collections::PlayerCapturedCities>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities>>(GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities> const&)@plt>
    0x256bd3d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x256bd42: xorps  xmm1,xmm1
    0x256bd45: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x256bd4a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x256bd4f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x256bd54: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256bd59: lea    rdi,[rsp+0x48]
    0x256bd5e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256bd63: lea    rdi,[rsp+0x30]
    0x256bd68: call   1f2fa90 <std::__1::shared_ptr<GameEffects::Collections::PlayerCapturedCities>::~shared_ptr()@plt>
    0x256bd6d: mov    rdi,QWORD PTR [rsp+0x10]
    0x256bd72: test   rdi,rdi
    0x256bd75: je     256bde3
    0x256bd77: mov    rax,QWORD PTR [rdi]
    0x256bd7a: mov    rsi,r15
    0x256bd7d: call   QWORD PTR [rax]
    0x256bd7f: test   al,al
    0x256bd81: je     256bde3
    0x256bd83: mov    rax,QWORD PTR [rsp+0x10]
    0x256bd88: mov    QWORD PTR [rsp+0x20],rax
    0x256bd8d: mov    rax,QWORD PTR [rsp+0x18]
    0x256bd92: mov    QWORD PTR [rsp+0x28],rax
    0x256bd97: test   rax,rax
    0x256bd9a: je     256bda5
    0x256bd9c: lock add QWORD PTR [rax+0x8],0x1
    0x256bda5: mov    rdi,QWORD PTR [r15+0x8]
    0x256bda9: mov    rax,QWORD PTR [rdi]
    0x256bdac: call   QWORD PTR [rax+0x28]
    0x256bdaf: lea    rsi,[rsp+0x20]
    0x256bdb4: mov    rdi,r14
    0x256bdb7: mov    edx,eax
    0x256bdb9: call   1f78790 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x256bdbe: lea    rdi,[rsp+0x20]
    0x256bdc3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256bdc8: mov    rax,QWORD PTR [rsp+0x10]
    0x256bdcd: mov    QWORD PTR [rbx],rax
    0x256bdd0: mov    rax,QWORD PTR [rsp+0x18]
    0x256bdd5: mov    QWORD PTR [rbx+0x8],rax
    0x256bdd9: xorps  xmm0,xmm0
    0x256bddc: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256bde1: jmp    256bde9
    0x256bde3: xorps  xmm0,xmm0
    0x256bde6: movups XMMWORD PTR [rbx],xmm0
    0x256bde9: lea    rdi,[rsp+0x8]
    0x256bdee: call   1e6a170 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities>::~Allocator()@plt>
    0x256bdf3: lea    rdi,[rsp+0x10]
    0x256bdf8: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256bdfd: mov    rax,rbx
    0x256be00: add    rsp,0x58
    0x256be04: pop    rbx
    0x256be05: pop    r12
    0x256be07: pop    r14
    0x256be09: pop    r15
    0x256be0b: ret
    0x256be0c: mov    rbx,rax
    0x256be0f: lea    rdi,[rsp+0x20]
    0x256be14: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256be19: jmp    256be20
    0x256be1b: jmp    256be1d
    0x256be1d: mov    rbx,rax
    0x256be20: lea    rdi,[rsp+0x8]
    0x256be25: call   1e6a170 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCapturedCities>::~Allocator()@plt>
    0x256be2a: lea    rdi,[rsp+0x10]
    0x256be2f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256be34: mov    rdi,rbx
    0x256be37: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x256bcc0";
}
// XP2 pending 0x256be40
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x256be40: push   rbp
    0x256be41: push   r15
    0x256be43: push   r14
    0x256be45: push   r12
    0x256be47: push   rbx
    0x256be48: sub    rsp,0x10
    0x256be4c: mov    r12d,edx
    0x256be4f: mov    r14,rdi
    0x256be52: mov    rbx,QWORD PTR [rsi+0x10]
    0x256be56: mov    rbp,QWORD PTR [rsi+0x18]
    0x256be5a: cmp    rbx,rbp
    0x256be5d: je     256be9a
    0x256be5f: sub    rbp,rbx
    0x256be62: add    rbx,0x8
    0x256be66: mov    r15,rsp
    0x256be69: nop    DWORD PTR [rax+0x0]
    0x256be70: cmp    DWORD PTR [rbx-0x8],r12d
    0x256be74: jne    256be90
    0x256be76: mov    rdi,r15
    0x256be79: mov    rsi,rbx
    0x256be7c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x256be81: cmp    QWORD PTR [rsp],0x0
    0x256be86: jne    256bea3
    0x256be88: mov    rdi,r15
    0x256be8b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256be90: add    rbx,0x18
    0x256be94: add    rbp,0xffffffffffffffe8
    0x256be98: jne    256be70
    0x256be9a: xorps  xmm0,xmm0
    0x256be9d: movups XMMWORD PTR [r14],xmm0
    0x256bea1: jmp    256bec2
    0x256bea3: mov    rax,QWORD PTR [rsp]
    0x256bea7: mov    QWORD PTR [r14],rax
    0x256beaa: mov    rax,QWORD PTR [rsp+0x8]
    0x256beaf: mov    QWORD PTR [r14+0x8],rax
    0x256beb3: xorps  xmm0,xmm0
    0x256beb6: movaps XMMWORD PTR [rsp],xmm0
    0x256beba: mov    rdi,rsp
    0x256bebd: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256bec2: mov    rax,r14
    0x256bec5: add    rsp,0x10
    0x256bec9: pop    rbx
    0x256beca: pop    r12
    0x256becc: pop    r14
    0x256bece: pop    r15
    0x256bed0: pop    rbp
    0x256bed1: ret
    */
    throw "TODO: reconstruct 0x256be40";
}
// XP2 pending 0x256bf20
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCapturedCities>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x256bf20: sub    rsp,0x18
    0x256bf24: mov    DWORD PTR [rsp+0x4],edx
    0x256bf28: mov    rax,rsi
    0x256bf2b: mov    rcx,QWORD PTR [rdi+0x10]
    0x256bf2f: mov    rdx,QWORD PTR [rdi+0x18]
    0x256bf33: cmp    rcx,rdx
    0x256bf36: je     256bf5c
    0x256bf38: nop    DWORD PTR [rax+rax*1+0x0]
    0x256bf40: mov    rsi,QWORD PTR [rcx+0x10]
    0x256bf44: test   rsi,rsi
    0x256bf47: je     256bf97
    0x256bf49: mov    rsi,QWORD PTR [rsi+0x8]
    0x256bf4d: cmp    rsi,0xffffffffffffffff
    0x256bf51: je     256bf97
    0x256bf53: add    rcx,0x18
    0x256bf57: cmp    rdx,rcx
    0x256bf5a: jne    256bf40
    0x256bf5c: mov    rcx,QWORD PTR [rdi+0x18]
    0x256bf60: cmp    rcx,QWORD PTR [rdi+0x20]
    0x256bf64: jae    256bfea
    0x256bf6a: mov    edx,DWORD PTR [rsp+0x4]
    0x256bf6e: mov    DWORD PTR [rcx],edx
    0x256bf70: mov    rdx,QWORD PTR [rax]
    0x256bf73: mov    QWORD PTR [rcx+0x8],rdx
    0x256bf77: mov    rax,QWORD PTR [rax+0x8]
    0x256bf7b: mov    QWORD PTR [rcx+0x10],rax
    0x256bf7f: test   rax,rax
    0x256bf82: je     256bf8d
    0x256bf84: lock add QWORD PTR [rax+0x10],0x1
    0x256bf8d: add    QWORD PTR [rdi+0x18],0x18
    0x256bf92: add    rsp,0x18
    0x256bf96: ret
    0x256bf97: mov    edx,DWORD PTR [rsp+0x4]
    0x256bf9b: mov    DWORD PTR [rcx],edx
    0x256bf9d: mov    rdx,QWORD PTR [rax]
    0x256bfa0: mov    QWORD PTR [rsp+0x8],rdx
    0x256bfa5: mov    rax,QWORD PTR [rax+0x8]
    0x256bfa9: mov    QWORD PTR [rsp+0x10],rax
    0x256bfae: test   rax,rax
    0x256bfb1: je     256bfbc
    0x256bfb3: lock add QWORD PTR [rax+0x10],0x1
    0x256bfbc: mov    rax,QWORD PTR [rcx+0x8]
    0x256bfc0: mov    QWORD PTR [rsp+0x8],rax
    0x256bfc5: mov    QWORD PTR [rcx+0x8],rdx
    0x256bfc9: mov    rax,QWORD PTR [rsp+0x10]
    0x256bfce: mov    rdx,QWORD PTR [rcx+0x10]
    0x256bfd2: mov    QWORD PTR [rsp+0x10],rdx
    0x256bfd7: mov    QWORD PTR [rcx+0x10],rax
    0x256bfdb: lea    rdi,[rsp+0x8]
    0x256bfe0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x256bfe5: add    rsp,0x18
    0x256bfe9: ret
    0x256bfea: add    rdi,0x10
    0x256bfee: lea    rsi,[rsp+0x4]
    0x256bff3: mov    rdx,rax
    0x256bff6: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x256bffb: add    rsp,0x18
    0x256bfff: ret
    */
    throw "TODO: reconstruct 0x256bf20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities>
// XP2 pending 0x256c4f0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities>::CollectionFactory() {
    /* XP2 assembly
    0x256c4f0: push   r14
    0x256c4f2: push   rbx
    0x256c4f3: push   rax
    0x256c4f4: mov    rbx,rdi
    0x256c4f7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x256c4fc: mov    rax,QWORD PTR [rip+0x159f1c5]        # 3b0b6c8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities>+0x7abe0>
    0x256c503: add    rax,0x10
    0x256c507: mov    QWORD PTR [rbx],rax
    0x256c50a: lea    rdi,[rip+0x8a7894]        # 2e13da5 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x22f5>
    0x256c511: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x256c516: mov    DWORD PTR [rbx+0x8],eax
    0x256c519: xorps  xmm0,xmm0
    0x256c51c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x256c520: mov    QWORD PTR [rbx+0x20],0x0
    0x256c528: add    rsp,0x8
    0x256c52c: pop    rbx
    0x256c52d: pop    r14
    0x256c52f: ret
    0x256c530: mov    r14,rax
    0x256c533: mov    rdi,rbx
    0x256c536: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x256c53b: mov    rdi,r14
    0x256c53e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x256c4f0";
}
// XP2 pending 0x256c620
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities>::~CollectionFactory() {
    /* XP2 assembly
    0x256c620: push   rbx
    0x256c621: mov    rbx,rdi
    0x256c624: mov    rax,QWORD PTR [rip+0x159f09d]        # 3b0b6c8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities>+0x7abe0>
    0x256c62b: add    rax,0x10
    0x256c62f: mov    QWORD PTR [rbx],rax
    0x256c632: lea    rdi,[rbx+0x10]
    0x256c636: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x256c63b: mov    rdi,rbx
    0x256c63e: pop    rbx
    0x256c63f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x256c620";
}
// XP2 pending 0x256c650
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities>::~CollectionFactory() {
    /* XP2 assembly
    0x256c650: push   rbx
    0x256c651: mov    rbx,rdi
    0x256c654: call   1ee49e0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities>::~CollectionFactory()@plt>
    0x256c659: mov    rdi,rbx
    0x256c65c: pop    rbx
    0x256c65d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x256c650";
}
// XP2 pending 0x256c670
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities>::GetTypeId() const {
    /* XP2 assembly
    0x256c670: mov    eax,DWORD PTR [rdi+0x8]
    0x256c673: ret
    */
    throw "TODO: reconstruct 0x256c670";
}
// XP2 pending 0x256c680
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities>::GetTypeName() const {
    /* XP2 assembly
    0x256c680: lea    rax,[rip+0x8a771e]        # 2e13da5 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x22f5>
    0x256c687: ret
    */
    throw "TODO: reconstruct 0x256c680";
}
// XP2 pending 0x256c690
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x256c690: ret
    */
    throw "TODO: reconstruct 0x256c690";
}
// XP2 pending 0x256c6a0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x256c6a0: push   r15
    0x256c6a2: push   r14
    0x256c6a4: push   r12
    0x256c6a6: push   rbx
    0x256c6a7: sub    rsp,0x58
    0x256c6ab: mov    r15,rdx
    0x256c6ae: mov    r14,rsi
    0x256c6b1: mov    rbx,rdi
    0x256c6b4: mov    rdi,QWORD PTR [r15+0x8]
    0x256c6b8: test   rdi,rdi
    0x256c6bb: je     256c6f8
    0x256c6bd: mov    rax,QWORD PTR [rdi]
    0x256c6c0: call   QWORD PTR [rax+0x28]
    0x256c6c3: lea    rdi,[rsp+0x10]
    0x256c6c8: mov    rsi,r14
    0x256c6cb: mov    edx,eax
    0x256c6cd: call   1eb6980 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities>::GetExistingCollection(int) const@plt>
    0x256c6d2: cmp    QWORD PTR [rsp+0x10],0x0
    0x256c6d8: je     256c703
    0x256c6da: mov    rax,QWORD PTR [rsp+0x10]
    0x256c6df: mov    QWORD PTR [rbx],rax
    0x256c6e2: mov    rax,QWORD PTR [rsp+0x18]
    0x256c6e7: mov    QWORD PTR [rbx+0x8],rax
    0x256c6eb: xorps  xmm0,xmm0
    0x256c6ee: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256c6f3: jmp    256c7d3
    0x256c6f8: xorps  xmm0,xmm0
    0x256c6fb: movups XMMWORD PTR [rbx],xmm0
    0x256c6fe: jmp    256c7dd
    0x256c703: lea    r12,[rsp+0x8]
    0x256c708: mov    rdi,r12
    0x256c70b: call   1f03490 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities>::Allocator()@plt>
    0x256c710: lea    rdi,[rsp+0x30]
    0x256c715: mov    rsi,r12
    0x256c718: call   1eff860 <std::__1::shared_ptr<GameEffects::Collections::PlayerCities> std::__1::shared_ptr<GameEffects::Collections::PlayerCities>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities>>(GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities> const&)@plt>
    0x256c71d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x256c722: xorps  xmm1,xmm1
    0x256c725: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x256c72a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x256c72f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x256c734: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256c739: lea    rdi,[rsp+0x48]
    0x256c73e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256c743: lea    rdi,[rsp+0x30]
    0x256c748: call   1eb87c0 <std::__1::shared_ptr<GameEffects::Collections::PlayerCities>::~shared_ptr()@plt>
    0x256c74d: mov    rdi,QWORD PTR [rsp+0x10]
    0x256c752: test   rdi,rdi
    0x256c755: je     256c7c3
    0x256c757: mov    rax,QWORD PTR [rdi]
    0x256c75a: mov    rsi,r15
    0x256c75d: call   QWORD PTR [rax]
    0x256c75f: test   al,al
    0x256c761: je     256c7c3
    0x256c763: mov    rax,QWORD PTR [rsp+0x10]
    0x256c768: mov    QWORD PTR [rsp+0x20],rax
    0x256c76d: mov    rax,QWORD PTR [rsp+0x18]
    0x256c772: mov    QWORD PTR [rsp+0x28],rax
    0x256c777: test   rax,rax
    0x256c77a: je     256c785
    0x256c77c: lock add QWORD PTR [rax+0x8],0x1
    0x256c785: mov    rdi,QWORD PTR [r15+0x8]
    0x256c789: mov    rax,QWORD PTR [rdi]
    0x256c78c: call   QWORD PTR [rax+0x28]
    0x256c78f: lea    rsi,[rsp+0x20]
    0x256c794: mov    rdi,r14
    0x256c797: mov    edx,eax
    0x256c799: call   1eb0790 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x256c79e: lea    rdi,[rsp+0x20]
    0x256c7a3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256c7a8: mov    rax,QWORD PTR [rsp+0x10]
    0x256c7ad: mov    QWORD PTR [rbx],rax
    0x256c7b0: mov    rax,QWORD PTR [rsp+0x18]
    0x256c7b5: mov    QWORD PTR [rbx+0x8],rax
    0x256c7b9: xorps  xmm0,xmm0
    0x256c7bc: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256c7c1: jmp    256c7c9
    0x256c7c3: xorps  xmm0,xmm0
    0x256c7c6: movups XMMWORD PTR [rbx],xmm0
    0x256c7c9: lea    rdi,[rsp+0x8]
    0x256c7ce: call   1ecdfd0 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities>::~Allocator()@plt>
    0x256c7d3: lea    rdi,[rsp+0x10]
    0x256c7d8: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256c7dd: mov    rax,rbx
    0x256c7e0: add    rsp,0x58
    0x256c7e4: pop    rbx
    0x256c7e5: pop    r12
    0x256c7e7: pop    r14
    0x256c7e9: pop    r15
    0x256c7eb: ret
    0x256c7ec: mov    rbx,rax
    0x256c7ef: lea    rdi,[rsp+0x20]
    0x256c7f4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256c7f9: jmp    256c800
    0x256c7fb: jmp    256c7fd
    0x256c7fd: mov    rbx,rax
    0x256c800: lea    rdi,[rsp+0x8]
    0x256c805: call   1ecdfd0 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCities>::~Allocator()@plt>
    0x256c80a: lea    rdi,[rsp+0x10]
    0x256c80f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256c814: mov    rdi,rbx
    0x256c817: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x256c6a0";
}
// XP2 pending 0x256c820
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x256c820: push   rbp
    0x256c821: push   r15
    0x256c823: push   r14
    0x256c825: push   r12
    0x256c827: push   rbx
    0x256c828: sub    rsp,0x10
    0x256c82c: mov    r12d,edx
    0x256c82f: mov    r14,rdi
    0x256c832: mov    rbx,QWORD PTR [rsi+0x10]
    0x256c836: mov    rbp,QWORD PTR [rsi+0x18]
    0x256c83a: cmp    rbx,rbp
    0x256c83d: je     256c87a
    0x256c83f: sub    rbp,rbx
    0x256c842: add    rbx,0x8
    0x256c846: mov    r15,rsp
    0x256c849: nop    DWORD PTR [rax+0x0]
    0x256c850: cmp    DWORD PTR [rbx-0x8],r12d
    0x256c854: jne    256c870
    0x256c856: mov    rdi,r15
    0x256c859: mov    rsi,rbx
    0x256c85c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x256c861: cmp    QWORD PTR [rsp],0x0
    0x256c866: jne    256c883
    0x256c868: mov    rdi,r15
    0x256c86b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256c870: add    rbx,0x18
    0x256c874: add    rbp,0xffffffffffffffe8
    0x256c878: jne    256c850
    0x256c87a: xorps  xmm0,xmm0
    0x256c87d: movups XMMWORD PTR [r14],xmm0
    0x256c881: jmp    256c8a2
    0x256c883: mov    rax,QWORD PTR [rsp]
    0x256c887: mov    QWORD PTR [r14],rax
    0x256c88a: mov    rax,QWORD PTR [rsp+0x8]
    0x256c88f: mov    QWORD PTR [r14+0x8],rax
    0x256c893: xorps  xmm0,xmm0
    0x256c896: movaps XMMWORD PTR [rsp],xmm0
    0x256c89a: mov    rdi,rsp
    0x256c89d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256c8a2: mov    rax,r14
    0x256c8a5: add    rsp,0x10
    0x256c8a9: pop    rbx
    0x256c8aa: pop    r12
    0x256c8ac: pop    r14
    0x256c8ae: pop    r15
    0x256c8b0: pop    rbp
    0x256c8b1: ret
    */
    throw "TODO: reconstruct 0x256c820";
}
// XP2 pending 0x256c900
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCities>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x256c900: sub    rsp,0x18
    0x256c904: mov    DWORD PTR [rsp+0x4],edx
    0x256c908: mov    rax,rsi
    0x256c90b: mov    rcx,QWORD PTR [rdi+0x10]
    0x256c90f: mov    rdx,QWORD PTR [rdi+0x18]
    0x256c913: cmp    rcx,rdx
    0x256c916: je     256c93c
    0x256c918: nop    DWORD PTR [rax+rax*1+0x0]
    0x256c920: mov    rsi,QWORD PTR [rcx+0x10]
    0x256c924: test   rsi,rsi
    0x256c927: je     256c977
    0x256c929: mov    rsi,QWORD PTR [rsi+0x8]
    0x256c92d: cmp    rsi,0xffffffffffffffff
    0x256c931: je     256c977
    0x256c933: add    rcx,0x18
    0x256c937: cmp    rdx,rcx
    0x256c93a: jne    256c920
    0x256c93c: mov    rcx,QWORD PTR [rdi+0x18]
    0x256c940: cmp    rcx,QWORD PTR [rdi+0x20]
    0x256c944: jae    256c9ca
    0x256c94a: mov    edx,DWORD PTR [rsp+0x4]
    0x256c94e: mov    DWORD PTR [rcx],edx
    0x256c950: mov    rdx,QWORD PTR [rax]
    0x256c953: mov    QWORD PTR [rcx+0x8],rdx
    0x256c957: mov    rax,QWORD PTR [rax+0x8]
    0x256c95b: mov    QWORD PTR [rcx+0x10],rax
    0x256c95f: test   rax,rax
    0x256c962: je     256c96d
    0x256c964: lock add QWORD PTR [rax+0x10],0x1
    0x256c96d: add    QWORD PTR [rdi+0x18],0x18
    0x256c972: add    rsp,0x18
    0x256c976: ret
    0x256c977: mov    edx,DWORD PTR [rsp+0x4]
    0x256c97b: mov    DWORD PTR [rcx],edx
    0x256c97d: mov    rdx,QWORD PTR [rax]
    0x256c980: mov    QWORD PTR [rsp+0x8],rdx
    0x256c985: mov    rax,QWORD PTR [rax+0x8]
    0x256c989: mov    QWORD PTR [rsp+0x10],rax
    0x256c98e: test   rax,rax
    0x256c991: je     256c99c
    0x256c993: lock add QWORD PTR [rax+0x10],0x1
    0x256c99c: mov    rax,QWORD PTR [rcx+0x8]
    0x256c9a0: mov    QWORD PTR [rsp+0x8],rax
    0x256c9a5: mov    QWORD PTR [rcx+0x8],rdx
    0x256c9a9: mov    rax,QWORD PTR [rsp+0x10]
    0x256c9ae: mov    rdx,QWORD PTR [rcx+0x10]
    0x256c9b2: mov    QWORD PTR [rsp+0x10],rdx
    0x256c9b7: mov    QWORD PTR [rcx+0x10],rax
    0x256c9bb: lea    rdi,[rsp+0x8]
    0x256c9c0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x256c9c5: add    rsp,0x18
    0x256c9c9: ret
    0x256c9ca: add    rdi,0x10
    0x256c9ce: lea    rsi,[rsp+0x4]
    0x256c9d3: mov    rdx,rax
    0x256c9d6: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x256c9db: add    rsp,0x18
    0x256c9df: ret
    */
    throw "TODO: reconstruct 0x256c900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits>
// XP2 pending 0x256cdc0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits>::CollectionFactory() {
    /* XP2 assembly
    0x256cdc0: push   r14
    0x256cdc2: push   rbx
    0x256cdc3: push   rax
    0x256cdc4: mov    rbx,rdi
    0x256cdc7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x256cdcc: mov    rax,QWORD PTR [rip+0x15b3ca5]        # 3b20a78 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits>+0x8fee0>
    0x256cdd3: add    rax,0x10
    0x256cdd7: mov    QWORD PTR [rbx],rax
    0x256cdda: lea    rdi,[rip+0x930c0a]        # 2e9d9eb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x82bb>
    0x256cde1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x256cde6: mov    DWORD PTR [rbx+0x8],eax
    0x256cde9: xorps  xmm0,xmm0
    0x256cdec: movups XMMWORD PTR [rbx+0x10],xmm0
    0x256cdf0: mov    QWORD PTR [rbx+0x20],0x0
    0x256cdf8: add    rsp,0x8
    0x256cdfc: pop    rbx
    0x256cdfd: pop    r14
    0x256cdff: ret
    0x256ce00: mov    r14,rax
    0x256ce03: mov    rdi,rbx
    0x256ce06: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x256ce0b: mov    rdi,r14
    0x256ce0e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x256cdc0";
}
// XP2 pending 0x256cef0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits>::~CollectionFactory() {
    /* XP2 assembly
    0x256cef0: push   rbx
    0x256cef1: mov    rbx,rdi
    0x256cef4: mov    rax,QWORD PTR [rip+0x15b3b7d]        # 3b20a78 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits>+0x8fee0>
    0x256cefb: add    rax,0x10
    0x256ceff: mov    QWORD PTR [rbx],rax
    0x256cf02: lea    rdi,[rbx+0x10]
    0x256cf06: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x256cf0b: mov    rdi,rbx
    0x256cf0e: pop    rbx
    0x256cf0f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x256cef0";
}
// XP2 pending 0x256cf20
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits>::~CollectionFactory() {
    /* XP2 assembly
    0x256cf20: push   rbx
    0x256cf21: mov    rbx,rdi
    0x256cf24: call   1f1d770 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits>::~CollectionFactory()@plt>
    0x256cf29: mov    rdi,rbx
    0x256cf2c: pop    rbx
    0x256cf2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x256cf20";
}
// XP2 pending 0x256cf40
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits>::GetTypeId() const {
    /* XP2 assembly
    0x256cf40: mov    eax,DWORD PTR [rdi+0x8]
    0x256cf43: ret
    */
    throw "TODO: reconstruct 0x256cf40";
}
// XP2 pending 0x256cf50
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits>::GetTypeName() const {
    /* XP2 assembly
    0x256cf50: lea    rax,[rip+0x930a94]        # 2e9d9eb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x82bb>
    0x256cf57: ret
    */
    throw "TODO: reconstruct 0x256cf50";
}
// XP2 pending 0x256cf60
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x256cf60: ret
    */
    throw "TODO: reconstruct 0x256cf60";
}
// XP2 pending 0x256cf70
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x256cf70: push   r15
    0x256cf72: push   r14
    0x256cf74: push   r12
    0x256cf76: push   rbx
    0x256cf77: sub    rsp,0x58
    0x256cf7b: mov    r15,rdx
    0x256cf7e: mov    r14,rsi
    0x256cf81: mov    rbx,rdi
    0x256cf84: mov    rdi,QWORD PTR [r15+0x8]
    0x256cf88: test   rdi,rdi
    0x256cf8b: je     256cfc8
    0x256cf8d: mov    rax,QWORD PTR [rdi]
    0x256cf90: call   QWORD PTR [rax+0x28]
    0x256cf93: lea    rdi,[rsp+0x10]
    0x256cf98: mov    rsi,r14
    0x256cf9b: mov    edx,eax
    0x256cf9d: call   1e10cf0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits>::GetExistingCollection(int) const@plt>
    0x256cfa2: cmp    QWORD PTR [rsp+0x10],0x0
    0x256cfa8: je     256cfd3
    0x256cfaa: mov    rax,QWORD PTR [rsp+0x10]
    0x256cfaf: mov    QWORD PTR [rbx],rax
    0x256cfb2: mov    rax,QWORD PTR [rsp+0x18]
    0x256cfb7: mov    QWORD PTR [rbx+0x8],rax
    0x256cfbb: xorps  xmm0,xmm0
    0x256cfbe: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256cfc3: jmp    256d0a3
    0x256cfc8: xorps  xmm0,xmm0
    0x256cfcb: movups XMMWORD PTR [rbx],xmm0
    0x256cfce: jmp    256d0ad
    0x256cfd3: lea    r12,[rsp+0x8]
    0x256cfd8: mov    rdi,r12
    0x256cfdb: call   1f1b720 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits>::Allocator()@plt>
    0x256cfe0: lea    rdi,[rsp+0x30]
    0x256cfe5: mov    rsi,r12
    0x256cfe8: call   1ebb360 <std::__1::shared_ptr<GameEffects::Collections::PlayerCityStateUnits> std::__1::shared_ptr<GameEffects::Collections::PlayerCityStateUnits>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits>>(GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits> const&)@plt>
    0x256cfed: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x256cff2: xorps  xmm1,xmm1
    0x256cff5: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x256cffa: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x256cfff: movups XMMWORD PTR [rsp+0x48],xmm1
    0x256d004: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256d009: lea    rdi,[rsp+0x48]
    0x256d00e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256d013: lea    rdi,[rsp+0x30]
    0x256d018: call   1e6c0b0 <std::__1::shared_ptr<GameEffects::Collections::PlayerCityStateUnits>::~shared_ptr()@plt>
    0x256d01d: mov    rdi,QWORD PTR [rsp+0x10]
    0x256d022: test   rdi,rdi
    0x256d025: je     256d093
    0x256d027: mov    rax,QWORD PTR [rdi]
    0x256d02a: mov    rsi,r15
    0x256d02d: call   QWORD PTR [rax]
    0x256d02f: test   al,al
    0x256d031: je     256d093
    0x256d033: mov    rax,QWORD PTR [rsp+0x10]
    0x256d038: mov    QWORD PTR [rsp+0x20],rax
    0x256d03d: mov    rax,QWORD PTR [rsp+0x18]
    0x256d042: mov    QWORD PTR [rsp+0x28],rax
    0x256d047: test   rax,rax
    0x256d04a: je     256d055
    0x256d04c: lock add QWORD PTR [rax+0x8],0x1
    0x256d055: mov    rdi,QWORD PTR [r15+0x8]
    0x256d059: mov    rax,QWORD PTR [rdi]
    0x256d05c: call   QWORD PTR [rax+0x28]
    0x256d05f: lea    rsi,[rsp+0x20]
    0x256d064: mov    rdi,r14
    0x256d067: mov    edx,eax
    0x256d069: call   1eecd40 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x256d06e: lea    rdi,[rsp+0x20]
    0x256d073: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256d078: mov    rax,QWORD PTR [rsp+0x10]
    0x256d07d: mov    QWORD PTR [rbx],rax
    0x256d080: mov    rax,QWORD PTR [rsp+0x18]
    0x256d085: mov    QWORD PTR [rbx+0x8],rax
    0x256d089: xorps  xmm0,xmm0
    0x256d08c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256d091: jmp    256d099
    0x256d093: xorps  xmm0,xmm0
    0x256d096: movups XMMWORD PTR [rbx],xmm0
    0x256d099: lea    rdi,[rsp+0x8]
    0x256d09e: call   1ef64e0 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits>::~Allocator()@plt>
    0x256d0a3: lea    rdi,[rsp+0x10]
    0x256d0a8: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256d0ad: mov    rax,rbx
    0x256d0b0: add    rsp,0x58
    0x256d0b4: pop    rbx
    0x256d0b5: pop    r12
    0x256d0b7: pop    r14
    0x256d0b9: pop    r15
    0x256d0bb: ret
    0x256d0bc: mov    rbx,rax
    0x256d0bf: lea    rdi,[rsp+0x20]
    0x256d0c4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256d0c9: jmp    256d0d0
    0x256d0cb: jmp    256d0cd
    0x256d0cd: mov    rbx,rax
    0x256d0d0: lea    rdi,[rsp+0x8]
    0x256d0d5: call   1ef64e0 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCityStateUnits>::~Allocator()@plt>
    0x256d0da: lea    rdi,[rsp+0x10]
    0x256d0df: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256d0e4: mov    rdi,rbx
    0x256d0e7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x256cf70";
}
// XP2 pending 0x256d0f0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x256d0f0: push   rbp
    0x256d0f1: push   r15
    0x256d0f3: push   r14
    0x256d0f5: push   r12
    0x256d0f7: push   rbx
    0x256d0f8: sub    rsp,0x10
    0x256d0fc: mov    r12d,edx
    0x256d0ff: mov    r14,rdi
    0x256d102: mov    rbx,QWORD PTR [rsi+0x10]
    0x256d106: mov    rbp,QWORD PTR [rsi+0x18]
    0x256d10a: cmp    rbx,rbp
    0x256d10d: je     256d14a
    0x256d10f: sub    rbp,rbx
    0x256d112: add    rbx,0x8
    0x256d116: mov    r15,rsp
    0x256d119: nop    DWORD PTR [rax+0x0]
    0x256d120: cmp    DWORD PTR [rbx-0x8],r12d
    0x256d124: jne    256d140
    0x256d126: mov    rdi,r15
    0x256d129: mov    rsi,rbx
    0x256d12c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x256d131: cmp    QWORD PTR [rsp],0x0
    0x256d136: jne    256d153
    0x256d138: mov    rdi,r15
    0x256d13b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256d140: add    rbx,0x18
    0x256d144: add    rbp,0xffffffffffffffe8
    0x256d148: jne    256d120
    0x256d14a: xorps  xmm0,xmm0
    0x256d14d: movups XMMWORD PTR [r14],xmm0
    0x256d151: jmp    256d172
    0x256d153: mov    rax,QWORD PTR [rsp]
    0x256d157: mov    QWORD PTR [r14],rax
    0x256d15a: mov    rax,QWORD PTR [rsp+0x8]
    0x256d15f: mov    QWORD PTR [r14+0x8],rax
    0x256d163: xorps  xmm0,xmm0
    0x256d166: movaps XMMWORD PTR [rsp],xmm0
    0x256d16a: mov    rdi,rsp
    0x256d16d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256d172: mov    rax,r14
    0x256d175: add    rsp,0x10
    0x256d179: pop    rbx
    0x256d17a: pop    r12
    0x256d17c: pop    r14
    0x256d17e: pop    r15
    0x256d180: pop    rbp
    0x256d181: ret
    */
    throw "TODO: reconstruct 0x256d0f0";
}
// XP2 pending 0x256d1d0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCityStateUnits>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x256d1d0: sub    rsp,0x18
    0x256d1d4: mov    DWORD PTR [rsp+0x4],edx
    0x256d1d8: mov    rax,rsi
    0x256d1db: mov    rcx,QWORD PTR [rdi+0x10]
    0x256d1df: mov    rdx,QWORD PTR [rdi+0x18]
    0x256d1e3: cmp    rcx,rdx
    0x256d1e6: je     256d20c
    0x256d1e8: nop    DWORD PTR [rax+rax*1+0x0]
    0x256d1f0: mov    rsi,QWORD PTR [rcx+0x10]
    0x256d1f4: test   rsi,rsi
    0x256d1f7: je     256d247
    0x256d1f9: mov    rsi,QWORD PTR [rsi+0x8]
    0x256d1fd: cmp    rsi,0xffffffffffffffff
    0x256d201: je     256d247
    0x256d203: add    rcx,0x18
    0x256d207: cmp    rdx,rcx
    0x256d20a: jne    256d1f0
    0x256d20c: mov    rcx,QWORD PTR [rdi+0x18]
    0x256d210: cmp    rcx,QWORD PTR [rdi+0x20]
    0x256d214: jae    256d29a
    0x256d21a: mov    edx,DWORD PTR [rsp+0x4]
    0x256d21e: mov    DWORD PTR [rcx],edx
    0x256d220: mov    rdx,QWORD PTR [rax]
    0x256d223: mov    QWORD PTR [rcx+0x8],rdx
    0x256d227: mov    rax,QWORD PTR [rax+0x8]
    0x256d22b: mov    QWORD PTR [rcx+0x10],rax
    0x256d22f: test   rax,rax
    0x256d232: je     256d23d
    0x256d234: lock add QWORD PTR [rax+0x10],0x1
    0x256d23d: add    QWORD PTR [rdi+0x18],0x18
    0x256d242: add    rsp,0x18
    0x256d246: ret
    0x256d247: mov    edx,DWORD PTR [rsp+0x4]
    0x256d24b: mov    DWORD PTR [rcx],edx
    0x256d24d: mov    rdx,QWORD PTR [rax]
    0x256d250: mov    QWORD PTR [rsp+0x8],rdx
    0x256d255: mov    rax,QWORD PTR [rax+0x8]
    0x256d259: mov    QWORD PTR [rsp+0x10],rax
    0x256d25e: test   rax,rax
    0x256d261: je     256d26c
    0x256d263: lock add QWORD PTR [rax+0x10],0x1
    0x256d26c: mov    rax,QWORD PTR [rcx+0x8]
    0x256d270: mov    QWORD PTR [rsp+0x8],rax
    0x256d275: mov    QWORD PTR [rcx+0x8],rdx
    0x256d279: mov    rax,QWORD PTR [rsp+0x10]
    0x256d27e: mov    rdx,QWORD PTR [rcx+0x10]
    0x256d282: mov    QWORD PTR [rsp+0x10],rdx
    0x256d287: mov    QWORD PTR [rcx+0x10],rax
    0x256d28b: lea    rdi,[rsp+0x8]
    0x256d290: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x256d295: add    rsp,0x18
    0x256d299: ret
    0x256d29a: add    rdi,0x10
    0x256d29e: lea    rsi,[rsp+0x4]
    0x256d2a3: mov    rdx,rax
    0x256d2a6: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x256d2ab: add    rsp,0x18
    0x256d2af: ret
    */
    throw "TODO: reconstruct 0x256d1d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat>
// XP2 pending 0x24620d0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat>::CollectionFactory() {
    /* XP2 assembly
    0x24620d0: push   r14
    0x24620d2: push   rbx
    0x24620d3: push   rax
    0x24620d4: mov    rbx,rdi
    0x24620d7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x24620dc: mov    rax,QWORD PTR [rip+0x16b9f15]        # 3b1bff8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat>+0xa9290>
    0x24620e3: add    rax,0x10
    0x24620e7: mov    QWORD PTR [rbx],rax
    0x24620ea: lea    rdi,[rip+0xa34e63]        # 2e96f54 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1824>
    0x24620f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24620f6: mov    DWORD PTR [rbx+0x8],eax
    0x24620f9: xorps  xmm0,xmm0
    0x24620fc: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2462100: mov    QWORD PTR [rbx+0x20],0x0
    0x2462108: add    rsp,0x8
    0x246210c: pop    rbx
    0x246210d: pop    r14
    0x246210f: ret
    0x2462110: mov    r14,rax
    0x2462113: mov    rdi,rbx
    0x2462116: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x246211b: mov    rdi,r14
    0x246211e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24620d0";
}
// XP2 pending 0x2462200
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat>::~CollectionFactory() {
    /* XP2 assembly
    0x2462200: push   rbx
    0x2462201: mov    rbx,rdi
    0x2462204: mov    rax,QWORD PTR [rip+0x16b9ded]        # 3b1bff8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat>+0xa9290>
    0x246220b: add    rax,0x10
    0x246220f: mov    QWORD PTR [rbx],rax
    0x2462212: lea    rdi,[rbx+0x10]
    0x2462216: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x246221b: mov    rdi,rbx
    0x246221e: pop    rbx
    0x246221f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2462200";
}
// XP2 pending 0x2462230
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat>::~CollectionFactory() {
    /* XP2 assembly
    0x2462230: push   rbx
    0x2462231: mov    rbx,rdi
    0x2462234: call   1f61950 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat>::~CollectionFactory()@plt>
    0x2462239: mov    rdi,rbx
    0x246223c: pop    rbx
    0x246223d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2462230";
}
// XP2 pending 0x2462250
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat>::GetTypeId() const {
    /* XP2 assembly
    0x2462250: mov    eax,DWORD PTR [rdi+0x8]
    0x2462253: ret
    */
    throw "TODO: reconstruct 0x2462250";
}
// XP2 pending 0x2462260
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat>::GetTypeName() const {
    /* XP2 assembly
    0x2462260: lea    rax,[rip+0xa34ced]        # 2e96f54 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1824>
    0x2462267: ret
    */
    throw "TODO: reconstruct 0x2462260";
}
// XP2 pending 0x2462270
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2462270: ret
    */
    throw "TODO: reconstruct 0x2462270";
}
// XP2 pending 0x2462280
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2462280: push   r15
    0x2462282: push   r14
    0x2462284: push   r12
    0x2462286: push   rbx
    0x2462287: sub    rsp,0x58
    0x246228b: mov    r15,rdx
    0x246228e: mov    r14,rsi
    0x2462291: mov    rbx,rdi
    0x2462294: mov    rdi,QWORD PTR [r15+0x8]
    0x2462298: test   rdi,rdi
    0x246229b: je     24622d8
    0x246229d: mov    rax,QWORD PTR [rdi]
    0x24622a0: call   QWORD PTR [rax+0x28]
    0x24622a3: lea    rdi,[rsp+0x10]
    0x24622a8: mov    rsi,r14
    0x24622ab: mov    edx,eax
    0x24622ad: call   1e8c560 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat>::GetExistingCollection(int) const@plt>
    0x24622b2: cmp    QWORD PTR [rsp+0x10],0x0
    0x24622b8: je     24622e3
    0x24622ba: mov    rax,QWORD PTR [rsp+0x10]
    0x24622bf: mov    QWORD PTR [rbx],rax
    0x24622c2: mov    rax,QWORD PTR [rsp+0x18]
    0x24622c7: mov    QWORD PTR [rbx+0x8],rax
    0x24622cb: xorps  xmm0,xmm0
    0x24622ce: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24622d3: jmp    24623b3
    0x24622d8: xorps  xmm0,xmm0
    0x24622db: movups XMMWORD PTR [rbx],xmm0
    0x24622de: jmp    24623bd
    0x24622e3: lea    r12,[rsp+0x8]
    0x24622e8: mov    rdi,r12
    0x24622eb: call   1f6fa80 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat>::Allocator()@plt>
    0x24622f0: lea    rdi,[rsp+0x30]
    0x24622f5: mov    rsi,r12
    0x24622f8: call   1eb02f0 <std::__1::shared_ptr<GameEffects::Collections::PlayerCombat> std::__1::shared_ptr<GameEffects::Collections::PlayerCombat>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat>>(GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat> const&)@plt>
    0x24622fd: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2462302: xorps  xmm1,xmm1
    0x2462305: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x246230a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x246230f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2462314: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2462319: lea    rdi,[rsp+0x48]
    0x246231e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2462323: lea    rdi,[rsp+0x30]
    0x2462328: call   1f57270 <std::__1::shared_ptr<GameEffects::Collections::PlayerCombat>::~shared_ptr()@plt>
    0x246232d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2462332: test   rdi,rdi
    0x2462335: je     24623a3
    0x2462337: mov    rax,QWORD PTR [rdi]
    0x246233a: mov    rsi,r15
    0x246233d: call   QWORD PTR [rax]
    0x246233f: test   al,al
    0x2462341: je     24623a3
    0x2462343: mov    rax,QWORD PTR [rsp+0x10]
    0x2462348: mov    QWORD PTR [rsp+0x20],rax
    0x246234d: mov    rax,QWORD PTR [rsp+0x18]
    0x2462352: mov    QWORD PTR [rsp+0x28],rax
    0x2462357: test   rax,rax
    0x246235a: je     2462365
    0x246235c: lock add QWORD PTR [rax+0x8],0x1
    0x2462365: mov    rdi,QWORD PTR [r15+0x8]
    0x2462369: mov    rax,QWORD PTR [rdi]
    0x246236c: call   QWORD PTR [rax+0x28]
    0x246236f: lea    rsi,[rsp+0x20]
    0x2462374: mov    rdi,r14
    0x2462377: mov    edx,eax
    0x2462379: call   1e1b170 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x246237e: lea    rdi,[rsp+0x20]
    0x2462383: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2462388: mov    rax,QWORD PTR [rsp+0x10]
    0x246238d: mov    QWORD PTR [rbx],rax
    0x2462390: mov    rax,QWORD PTR [rsp+0x18]
    0x2462395: mov    QWORD PTR [rbx+0x8],rax
    0x2462399: xorps  xmm0,xmm0
    0x246239c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24623a1: jmp    24623a9
    0x24623a3: xorps  xmm0,xmm0
    0x24623a6: movups XMMWORD PTR [rbx],xmm0
    0x24623a9: lea    rdi,[rsp+0x8]
    0x24623ae: call   1eb5630 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat>::~Allocator()@plt>
    0x24623b3: lea    rdi,[rsp+0x10]
    0x24623b8: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24623bd: mov    rax,rbx
    0x24623c0: add    rsp,0x58
    0x24623c4: pop    rbx
    0x24623c5: pop    r12
    0x24623c7: pop    r14
    0x24623c9: pop    r15
    0x24623cb: ret
    0x24623cc: mov    rbx,rax
    0x24623cf: lea    rdi,[rsp+0x20]
    0x24623d4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24623d9: jmp    24623e0
    0x24623db: jmp    24623dd
    0x24623dd: mov    rbx,rax
    0x24623e0: lea    rdi,[rsp+0x8]
    0x24623e5: call   1eb5630 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerCombat>::~Allocator()@plt>
    0x24623ea: lea    rdi,[rsp+0x10]
    0x24623ef: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24623f4: mov    rdi,rbx
    0x24623f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2462280";
}
// XP2 pending 0x2462400
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2462400: push   rbp
    0x2462401: push   r15
    0x2462403: push   r14
    0x2462405: push   r12
    0x2462407: push   rbx
    0x2462408: sub    rsp,0x10
    0x246240c: mov    r12d,edx
    0x246240f: mov    r14,rdi
    0x2462412: mov    rbx,QWORD PTR [rsi+0x10]
    0x2462416: mov    rbp,QWORD PTR [rsi+0x18]
    0x246241a: cmp    rbx,rbp
    0x246241d: je     246245a
    0x246241f: sub    rbp,rbx
    0x2462422: add    rbx,0x8
    0x2462426: mov    r15,rsp
    0x2462429: nop    DWORD PTR [rax+0x0]
    0x2462430: cmp    DWORD PTR [rbx-0x8],r12d
    0x2462434: jne    2462450
    0x2462436: mov    rdi,r15
    0x2462439: mov    rsi,rbx
    0x246243c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2462441: cmp    QWORD PTR [rsp],0x0
    0x2462446: jne    2462463
    0x2462448: mov    rdi,r15
    0x246244b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2462450: add    rbx,0x18
    0x2462454: add    rbp,0xffffffffffffffe8
    0x2462458: jne    2462430
    0x246245a: xorps  xmm0,xmm0
    0x246245d: movups XMMWORD PTR [r14],xmm0
    0x2462461: jmp    2462482
    0x2462463: mov    rax,QWORD PTR [rsp]
    0x2462467: mov    QWORD PTR [r14],rax
    0x246246a: mov    rax,QWORD PTR [rsp+0x8]
    0x246246f: mov    QWORD PTR [r14+0x8],rax
    0x2462473: xorps  xmm0,xmm0
    0x2462476: movaps XMMWORD PTR [rsp],xmm0
    0x246247a: mov    rdi,rsp
    0x246247d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2462482: mov    rax,r14
    0x2462485: add    rsp,0x10
    0x2462489: pop    rbx
    0x246248a: pop    r12
    0x246248c: pop    r14
    0x246248e: pop    r15
    0x2462490: pop    rbp
    0x2462491: ret
    */
    throw "TODO: reconstruct 0x2462400";
}
// XP2 pending 0x24624e0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerCombat>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x24624e0: sub    rsp,0x18
    0x24624e4: mov    DWORD PTR [rsp+0x4],edx
    0x24624e8: mov    rax,rsi
    0x24624eb: mov    rcx,QWORD PTR [rdi+0x10]
    0x24624ef: mov    rdx,QWORD PTR [rdi+0x18]
    0x24624f3: cmp    rcx,rdx
    0x24624f6: je     246251c
    0x24624f8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2462500: mov    rsi,QWORD PTR [rcx+0x10]
    0x2462504: test   rsi,rsi
    0x2462507: je     2462557
    0x2462509: mov    rsi,QWORD PTR [rsi+0x8]
    0x246250d: cmp    rsi,0xffffffffffffffff
    0x2462511: je     2462557
    0x2462513: add    rcx,0x18
    0x2462517: cmp    rdx,rcx
    0x246251a: jne    2462500
    0x246251c: mov    rcx,QWORD PTR [rdi+0x18]
    0x2462520: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2462524: jae    24625aa
    0x246252a: mov    edx,DWORD PTR [rsp+0x4]
    0x246252e: mov    DWORD PTR [rcx],edx
    0x2462530: mov    rdx,QWORD PTR [rax]
    0x2462533: mov    QWORD PTR [rcx+0x8],rdx
    0x2462537: mov    rax,QWORD PTR [rax+0x8]
    0x246253b: mov    QWORD PTR [rcx+0x10],rax
    0x246253f: test   rax,rax
    0x2462542: je     246254d
    0x2462544: lock add QWORD PTR [rax+0x10],0x1
    0x246254d: add    QWORD PTR [rdi+0x18],0x18
    0x2462552: add    rsp,0x18
    0x2462556: ret
    0x2462557: mov    edx,DWORD PTR [rsp+0x4]
    0x246255b: mov    DWORD PTR [rcx],edx
    0x246255d: mov    rdx,QWORD PTR [rax]
    0x2462560: mov    QWORD PTR [rsp+0x8],rdx
    0x2462565: mov    rax,QWORD PTR [rax+0x8]
    0x2462569: mov    QWORD PTR [rsp+0x10],rax
    0x246256e: test   rax,rax
    0x2462571: je     246257c
    0x2462573: lock add QWORD PTR [rax+0x10],0x1
    0x246257c: mov    rax,QWORD PTR [rcx+0x8]
    0x2462580: mov    QWORD PTR [rsp+0x8],rax
    0x2462585: mov    QWORD PTR [rcx+0x8],rdx
    0x2462589: mov    rax,QWORD PTR [rsp+0x10]
    0x246258e: mov    rdx,QWORD PTR [rcx+0x10]
    0x2462592: mov    QWORD PTR [rsp+0x10],rdx
    0x2462597: mov    QWORD PTR [rcx+0x10],rax
    0x246259b: lea    rdi,[rsp+0x8]
    0x24625a0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x24625a5: add    rsp,0x18
    0x24625a9: ret
    0x24625aa: add    rdi,0x10
    0x24625ae: lea    rsi,[rsp+0x4]
    0x24625b3: mov    rdx,rax
    0x24625b6: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x24625bb: add    rsp,0x18
    0x24625bf: ret
    */
    throw "TODO: reconstruct 0x24624e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts>
// XP2 pending 0x256d720
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts>::CollectionFactory() {
    /* XP2 assembly
    0x256d720: push   r14
    0x256d722: push   rbx
    0x256d723: push   rax
    0x256d724: mov    rbx,rdi
    0x256d727: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x256d72c: mov    rax,QWORD PTR [rip+0x15b44cd]        # 3b21c00 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts>+0x90fb8>
    0x256d733: add    rax,0x10
    0x256d737: mov    QWORD PTR [rbx],rax
    0x256d73a: lea    rdi,[rip+0x8a667d]        # 2e13dbe <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x230e>
    0x256d741: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x256d746: mov    DWORD PTR [rbx+0x8],eax
    0x256d749: xorps  xmm0,xmm0
    0x256d74c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x256d750: mov    QWORD PTR [rbx+0x20],0x0
    0x256d758: add    rsp,0x8
    0x256d75c: pop    rbx
    0x256d75d: pop    r14
    0x256d75f: ret
    0x256d760: mov    r14,rax
    0x256d763: mov    rdi,rbx
    0x256d766: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x256d76b: mov    rdi,r14
    0x256d76e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x256d720";
}
// XP2 pending 0x256d850
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts>::~CollectionFactory() {
    /* XP2 assembly
    0x256d850: push   rbx
    0x256d851: mov    rbx,rdi
    0x256d854: mov    rax,QWORD PTR [rip+0x15b43a5]        # 3b21c00 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts>+0x90fb8>
    0x256d85b: add    rax,0x10
    0x256d85f: mov    QWORD PTR [rbx],rax
    0x256d862: lea    rdi,[rbx+0x10]
    0x256d866: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x256d86b: mov    rdi,rbx
    0x256d86e: pop    rbx
    0x256d86f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x256d850";
}
// XP2 pending 0x256d880
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts>::~CollectionFactory() {
    /* XP2 assembly
    0x256d880: push   rbx
    0x256d881: mov    rbx,rdi
    0x256d884: call   1e2ab50 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts>::~CollectionFactory()@plt>
    0x256d889: mov    rdi,rbx
    0x256d88c: pop    rbx
    0x256d88d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x256d880";
}
// XP2 pending 0x256d8a0
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts>::GetTypeId() const {
    /* XP2 assembly
    0x256d8a0: mov    eax,DWORD PTR [rdi+0x8]
    0x256d8a3: ret
    */
    throw "TODO: reconstruct 0x256d8a0";
}
// XP2 pending 0x256d8b0
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts>::GetTypeName() const {
    /* XP2 assembly
    0x256d8b0: lea    rax,[rip+0x8a6507]        # 2e13dbe <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x230e>
    0x256d8b7: ret
    */
    throw "TODO: reconstruct 0x256d8b0";
}
// XP2 pending 0x256d8c0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x256d8c0: ret
    */
    throw "TODO: reconstruct 0x256d8c0";
}
// XP2 pending 0x256d8d0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x256d8d0: push   r15
    0x256d8d2: push   r14
    0x256d8d4: push   r12
    0x256d8d6: push   rbx
    0x256d8d7: sub    rsp,0x58
    0x256d8db: mov    r15,rdx
    0x256d8de: mov    r14,rsi
    0x256d8e1: mov    rbx,rdi
    0x256d8e4: mov    rdi,QWORD PTR [r15+0x8]
    0x256d8e8: test   rdi,rdi
    0x256d8eb: je     256d928
    0x256d8ed: mov    rax,QWORD PTR [rdi]
    0x256d8f0: call   QWORD PTR [rax+0x28]
    0x256d8f3: lea    rdi,[rsp+0x10]
    0x256d8f8: mov    rsi,r14
    0x256d8fb: mov    edx,eax
    0x256d8fd: call   1f3b0e0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts>::GetExistingCollection(int) const@plt>
    0x256d902: cmp    QWORD PTR [rsp+0x10],0x0
    0x256d908: je     256d933
    0x256d90a: mov    rax,QWORD PTR [rsp+0x10]
    0x256d90f: mov    QWORD PTR [rbx],rax
    0x256d912: mov    rax,QWORD PTR [rsp+0x18]
    0x256d917: mov    QWORD PTR [rbx+0x8],rax
    0x256d91b: xorps  xmm0,xmm0
    0x256d91e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256d923: jmp    256da03
    0x256d928: xorps  xmm0,xmm0
    0x256d92b: movups XMMWORD PTR [rbx],xmm0
    0x256d92e: jmp    256da0d
    0x256d933: lea    r12,[rsp+0x8]
    0x256d938: mov    rdi,r12
    0x256d93b: call   1f910a0 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts>::Allocator()@plt>
    0x256d940: lea    rdi,[rsp+0x30]
    0x256d945: mov    rsi,r12
    0x256d948: call   1ed4e50 <std::__1::shared_ptr<GameEffects::Collections::PlayerDistricts> std::__1::shared_ptr<GameEffects::Collections::PlayerDistricts>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts>>(GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts> const&)@plt>
    0x256d94d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x256d952: xorps  xmm1,xmm1
    0x256d955: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x256d95a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x256d95f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x256d964: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256d969: lea    rdi,[rsp+0x48]
    0x256d96e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256d973: lea    rdi,[rsp+0x30]
    0x256d978: call   1f53bb0 <std::__1::shared_ptr<GameEffects::Collections::PlayerDistricts>::~shared_ptr()@plt>
    0x256d97d: mov    rdi,QWORD PTR [rsp+0x10]
    0x256d982: test   rdi,rdi
    0x256d985: je     256d9f3
    0x256d987: mov    rax,QWORD PTR [rdi]
    0x256d98a: mov    rsi,r15
    0x256d98d: call   QWORD PTR [rax]
    0x256d98f: test   al,al
    0x256d991: je     256d9f3
    0x256d993: mov    rax,QWORD PTR [rsp+0x10]
    0x256d998: mov    QWORD PTR [rsp+0x20],rax
    0x256d99d: mov    rax,QWORD PTR [rsp+0x18]
    0x256d9a2: mov    QWORD PTR [rsp+0x28],rax
    0x256d9a7: test   rax,rax
    0x256d9aa: je     256d9b5
    0x256d9ac: lock add QWORD PTR [rax+0x8],0x1
    0x256d9b5: mov    rdi,QWORD PTR [r15+0x8]
    0x256d9b9: mov    rax,QWORD PTR [rdi]
    0x256d9bc: call   QWORD PTR [rax+0x28]
    0x256d9bf: lea    rsi,[rsp+0x20]
    0x256d9c4: mov    rdi,r14
    0x256d9c7: mov    edx,eax
    0x256d9c9: call   1e8f2c0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x256d9ce: lea    rdi,[rsp+0x20]
    0x256d9d3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256d9d8: mov    rax,QWORD PTR [rsp+0x10]
    0x256d9dd: mov    QWORD PTR [rbx],rax
    0x256d9e0: mov    rax,QWORD PTR [rsp+0x18]
    0x256d9e5: mov    QWORD PTR [rbx+0x8],rax
    0x256d9e9: xorps  xmm0,xmm0
    0x256d9ec: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256d9f1: jmp    256d9f9
    0x256d9f3: xorps  xmm0,xmm0
    0x256d9f6: movups XMMWORD PTR [rbx],xmm0
    0x256d9f9: lea    rdi,[rsp+0x8]
    0x256d9fe: call   1e03510 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts>::~Allocator()@plt>
    0x256da03: lea    rdi,[rsp+0x10]
    0x256da08: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256da0d: mov    rax,rbx
    0x256da10: add    rsp,0x58
    0x256da14: pop    rbx
    0x256da15: pop    r12
    0x256da17: pop    r14
    0x256da19: pop    r15
    0x256da1b: ret
    0x256da1c: mov    rbx,rax
    0x256da1f: lea    rdi,[rsp+0x20]
    0x256da24: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256da29: jmp    256da30
    0x256da2b: jmp    256da2d
    0x256da2d: mov    rbx,rax
    0x256da30: lea    rdi,[rsp+0x8]
    0x256da35: call   1e03510 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerDistricts>::~Allocator()@plt>
    0x256da3a: lea    rdi,[rsp+0x10]
    0x256da3f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256da44: mov    rdi,rbx
    0x256da47: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x256d8d0";
}
// XP2 pending 0x256da50
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x256da50: push   rbp
    0x256da51: push   r15
    0x256da53: push   r14
    0x256da55: push   r12
    0x256da57: push   rbx
    0x256da58: sub    rsp,0x10
    0x256da5c: mov    r12d,edx
    0x256da5f: mov    r14,rdi
    0x256da62: mov    rbx,QWORD PTR [rsi+0x10]
    0x256da66: mov    rbp,QWORD PTR [rsi+0x18]
    0x256da6a: cmp    rbx,rbp
    0x256da6d: je     256daaa
    0x256da6f: sub    rbp,rbx
    0x256da72: add    rbx,0x8
    0x256da76: mov    r15,rsp
    0x256da79: nop    DWORD PTR [rax+0x0]
    0x256da80: cmp    DWORD PTR [rbx-0x8],r12d
    0x256da84: jne    256daa0
    0x256da86: mov    rdi,r15
    0x256da89: mov    rsi,rbx
    0x256da8c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x256da91: cmp    QWORD PTR [rsp],0x0
    0x256da96: jne    256dab3
    0x256da98: mov    rdi,r15
    0x256da9b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256daa0: add    rbx,0x18
    0x256daa4: add    rbp,0xffffffffffffffe8
    0x256daa8: jne    256da80
    0x256daaa: xorps  xmm0,xmm0
    0x256daad: movups XMMWORD PTR [r14],xmm0
    0x256dab1: jmp    256dad2
    0x256dab3: mov    rax,QWORD PTR [rsp]
    0x256dab7: mov    QWORD PTR [r14],rax
    0x256daba: mov    rax,QWORD PTR [rsp+0x8]
    0x256dabf: mov    QWORD PTR [r14+0x8],rax
    0x256dac3: xorps  xmm0,xmm0
    0x256dac6: movaps XMMWORD PTR [rsp],xmm0
    0x256daca: mov    rdi,rsp
    0x256dacd: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256dad2: mov    rax,r14
    0x256dad5: add    rsp,0x10
    0x256dad9: pop    rbx
    0x256dada: pop    r12
    0x256dadc: pop    r14
    0x256dade: pop    r15
    0x256dae0: pop    rbp
    0x256dae1: ret
    */
    throw "TODO: reconstruct 0x256da50";
}
// XP2 pending 0x256db30
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerDistricts>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x256db30: sub    rsp,0x18
    0x256db34: mov    DWORD PTR [rsp+0x4],edx
    0x256db38: mov    rax,rsi
    0x256db3b: mov    rcx,QWORD PTR [rdi+0x10]
    0x256db3f: mov    rdx,QWORD PTR [rdi+0x18]
    0x256db43: cmp    rcx,rdx
    0x256db46: je     256db6c
    0x256db48: nop    DWORD PTR [rax+rax*1+0x0]
    0x256db50: mov    rsi,QWORD PTR [rcx+0x10]
    0x256db54: test   rsi,rsi
    0x256db57: je     256dba7
    0x256db59: mov    rsi,QWORD PTR [rsi+0x8]
    0x256db5d: cmp    rsi,0xffffffffffffffff
    0x256db61: je     256dba7
    0x256db63: add    rcx,0x18
    0x256db67: cmp    rdx,rcx
    0x256db6a: jne    256db50
    0x256db6c: mov    rcx,QWORD PTR [rdi+0x18]
    0x256db70: cmp    rcx,QWORD PTR [rdi+0x20]
    0x256db74: jae    256dbfa
    0x256db7a: mov    edx,DWORD PTR [rsp+0x4]
    0x256db7e: mov    DWORD PTR [rcx],edx
    0x256db80: mov    rdx,QWORD PTR [rax]
    0x256db83: mov    QWORD PTR [rcx+0x8],rdx
    0x256db87: mov    rax,QWORD PTR [rax+0x8]
    0x256db8b: mov    QWORD PTR [rcx+0x10],rax
    0x256db8f: test   rax,rax
    0x256db92: je     256db9d
    0x256db94: lock add QWORD PTR [rax+0x10],0x1
    0x256db9d: add    QWORD PTR [rdi+0x18],0x18
    0x256dba2: add    rsp,0x18
    0x256dba6: ret
    0x256dba7: mov    edx,DWORD PTR [rsp+0x4]
    0x256dbab: mov    DWORD PTR [rcx],edx
    0x256dbad: mov    rdx,QWORD PTR [rax]
    0x256dbb0: mov    QWORD PTR [rsp+0x8],rdx
    0x256dbb5: mov    rax,QWORD PTR [rax+0x8]
    0x256dbb9: mov    QWORD PTR [rsp+0x10],rax
    0x256dbbe: test   rax,rax
    0x256dbc1: je     256dbcc
    0x256dbc3: lock add QWORD PTR [rax+0x10],0x1
    0x256dbcc: mov    rax,QWORD PTR [rcx+0x8]
    0x256dbd0: mov    QWORD PTR [rsp+0x8],rax
    0x256dbd5: mov    QWORD PTR [rcx+0x8],rdx
    0x256dbd9: mov    rax,QWORD PTR [rsp+0x10]
    0x256dbde: mov    rdx,QWORD PTR [rcx+0x10]
    0x256dbe2: mov    QWORD PTR [rsp+0x10],rdx
    0x256dbe7: mov    QWORD PTR [rcx+0x10],rax
    0x256dbeb: lea    rdi,[rsp+0x8]
    0x256dbf0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x256dbf5: add    rsp,0x18
    0x256dbf9: ret
    0x256dbfa: add    rdi,0x10
    0x256dbfe: lea    rsi,[rsp+0x4]
    0x256dc03: mov    rdx,rax
    0x256dc06: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x256dc0b: add    rsp,0x18
    0x256dc0f: ret
    */
    throw "TODO: reconstruct 0x256db30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors>
// XP2 pending 0x256dff0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors>::CollectionFactory() {
    /* XP2 assembly
    0x256dff0: push   r14
    0x256dff2: push   rbx
    0x256dff3: push   rax
    0x256dff4: mov    rbx,rdi
    0x256dff7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x256dffc: mov    rax,QWORD PTR [rip+0x15a8add]        # 3b16ae0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors>+0x85de8>
    0x256e003: add    rax,0x10
    0x256e007: mov    QWORD PTR [rbx],rax
    0x256e00a: lea    rdi,[rip+0x92f9fd]        # 2e9da0e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x82de>
    0x256e011: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x256e016: mov    DWORD PTR [rbx+0x8],eax
    0x256e019: xorps  xmm0,xmm0
    0x256e01c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x256e020: mov    QWORD PTR [rbx+0x20],0x0
    0x256e028: add    rsp,0x8
    0x256e02c: pop    rbx
    0x256e02d: pop    r14
    0x256e02f: ret
    0x256e030: mov    r14,rax
    0x256e033: mov    rdi,rbx
    0x256e036: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x256e03b: mov    rdi,r14
    0x256e03e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x256dff0";
}
// XP2 pending 0x256e120
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors>::~CollectionFactory() {
    /* XP2 assembly
    0x256e120: push   rbx
    0x256e121: mov    rbx,rdi
    0x256e124: mov    rax,QWORD PTR [rip+0x15a89b5]        # 3b16ae0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors>+0x85de8>
    0x256e12b: add    rax,0x10
    0x256e12f: mov    QWORD PTR [rbx],rax
    0x256e132: lea    rdi,[rbx+0x10]
    0x256e136: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x256e13b: mov    rdi,rbx
    0x256e13e: pop    rbx
    0x256e13f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x256e120";
}
// XP2 pending 0x256e150
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors>::~CollectionFactory() {
    /* XP2 assembly
    0x256e150: push   rbx
    0x256e151: mov    rbx,rdi
    0x256e154: call   1e5be00 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors>::~CollectionFactory()@plt>
    0x256e159: mov    rdi,rbx
    0x256e15c: pop    rbx
    0x256e15d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x256e150";
}
// XP2 pending 0x256e170
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors>::GetTypeId() const {
    /* XP2 assembly
    0x256e170: mov    eax,DWORD PTR [rdi+0x8]
    0x256e173: ret
    */
    throw "TODO: reconstruct 0x256e170";
}
// XP2 pending 0x256e180
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors>::GetTypeName() const {
    /* XP2 assembly
    0x256e180: lea    rax,[rip+0x92f887]        # 2e9da0e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x82de>
    0x256e187: ret
    */
    throw "TODO: reconstruct 0x256e180";
}
// XP2 pending 0x256e190
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x256e190: ret
    */
    throw "TODO: reconstruct 0x256e190";
}
// XP2 pending 0x256e1a0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x256e1a0: push   r15
    0x256e1a2: push   r14
    0x256e1a4: push   r12
    0x256e1a6: push   rbx
    0x256e1a7: sub    rsp,0x58
    0x256e1ab: mov    r15,rdx
    0x256e1ae: mov    r14,rsi
    0x256e1b1: mov    rbx,rdi
    0x256e1b4: mov    rdi,QWORD PTR [r15+0x8]
    0x256e1b8: test   rdi,rdi
    0x256e1bb: je     256e1f8
    0x256e1bd: mov    rax,QWORD PTR [rdi]
    0x256e1c0: call   QWORD PTR [rax+0x28]
    0x256e1c3: lea    rdi,[rsp+0x10]
    0x256e1c8: mov    rsi,r14
    0x256e1cb: mov    edx,eax
    0x256e1cd: call   1efd230 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors>::GetExistingCollection(int) const@plt>
    0x256e1d2: cmp    QWORD PTR [rsp+0x10],0x0
    0x256e1d8: je     256e203
    0x256e1da: mov    rax,QWORD PTR [rsp+0x10]
    0x256e1df: mov    QWORD PTR [rbx],rax
    0x256e1e2: mov    rax,QWORD PTR [rsp+0x18]
    0x256e1e7: mov    QWORD PTR [rbx+0x8],rax
    0x256e1eb: xorps  xmm0,xmm0
    0x256e1ee: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256e1f3: jmp    256e2d3
    0x256e1f8: xorps  xmm0,xmm0
    0x256e1fb: movups XMMWORD PTR [rbx],xmm0
    0x256e1fe: jmp    256e2dd
    0x256e203: lea    r12,[rsp+0x8]
    0x256e208: mov    rdi,r12
    0x256e20b: call   1ec1640 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors>::Allocator()@plt>
    0x256e210: lea    rdi,[rsp+0x30]
    0x256e215: mov    rsi,r12
    0x256e218: call   1f5df20 <std::__1::shared_ptr<GameEffects::Collections::PlayerGovernors> std::__1::shared_ptr<GameEffects::Collections::PlayerGovernors>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors>>(GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors> const&)@plt>
    0x256e21d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x256e222: xorps  xmm1,xmm1
    0x256e225: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x256e22a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x256e22f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x256e234: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256e239: lea    rdi,[rsp+0x48]
    0x256e23e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256e243: lea    rdi,[rsp+0x30]
    0x256e248: call   1f18b30 <std::__1::shared_ptr<GameEffects::Collections::PlayerGovernors>::~shared_ptr()@plt>
    0x256e24d: mov    rdi,QWORD PTR [rsp+0x10]
    0x256e252: test   rdi,rdi
    0x256e255: je     256e2c3
    0x256e257: mov    rax,QWORD PTR [rdi]
    0x256e25a: mov    rsi,r15
    0x256e25d: call   QWORD PTR [rax]
    0x256e25f: test   al,al
    0x256e261: je     256e2c3
    0x256e263: mov    rax,QWORD PTR [rsp+0x10]
    0x256e268: mov    QWORD PTR [rsp+0x20],rax
    0x256e26d: mov    rax,QWORD PTR [rsp+0x18]
    0x256e272: mov    QWORD PTR [rsp+0x28],rax
    0x256e277: test   rax,rax
    0x256e27a: je     256e285
    0x256e27c: lock add QWORD PTR [rax+0x8],0x1
    0x256e285: mov    rdi,QWORD PTR [r15+0x8]
    0x256e289: mov    rax,QWORD PTR [rdi]
    0x256e28c: call   QWORD PTR [rax+0x28]
    0x256e28f: lea    rsi,[rsp+0x20]
    0x256e294: mov    rdi,r14
    0x256e297: mov    edx,eax
    0x256e299: call   1f10150 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x256e29e: lea    rdi,[rsp+0x20]
    0x256e2a3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256e2a8: mov    rax,QWORD PTR [rsp+0x10]
    0x256e2ad: mov    QWORD PTR [rbx],rax
    0x256e2b0: mov    rax,QWORD PTR [rsp+0x18]
    0x256e2b5: mov    QWORD PTR [rbx+0x8],rax
    0x256e2b9: xorps  xmm0,xmm0
    0x256e2bc: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256e2c1: jmp    256e2c9
    0x256e2c3: xorps  xmm0,xmm0
    0x256e2c6: movups XMMWORD PTR [rbx],xmm0
    0x256e2c9: lea    rdi,[rsp+0x8]
    0x256e2ce: call   1ea3870 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors>::~Allocator()@plt>
    0x256e2d3: lea    rdi,[rsp+0x10]
    0x256e2d8: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256e2dd: mov    rax,rbx
    0x256e2e0: add    rsp,0x58
    0x256e2e4: pop    rbx
    0x256e2e5: pop    r12
    0x256e2e7: pop    r14
    0x256e2e9: pop    r15
    0x256e2eb: ret
    0x256e2ec: mov    rbx,rax
    0x256e2ef: lea    rdi,[rsp+0x20]
    0x256e2f4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256e2f9: jmp    256e300
    0x256e2fb: jmp    256e2fd
    0x256e2fd: mov    rbx,rax
    0x256e300: lea    rdi,[rsp+0x8]
    0x256e305: call   1ea3870 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerGovernors>::~Allocator()@plt>
    0x256e30a: lea    rdi,[rsp+0x10]
    0x256e30f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256e314: mov    rdi,rbx
    0x256e317: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x256e1a0";
}
// XP2 pending 0x256e320
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x256e320: push   rbp
    0x256e321: push   r15
    0x256e323: push   r14
    0x256e325: push   r12
    0x256e327: push   rbx
    0x256e328: sub    rsp,0x10
    0x256e32c: mov    r12d,edx
    0x256e32f: mov    r14,rdi
    0x256e332: mov    rbx,QWORD PTR [rsi+0x10]
    0x256e336: mov    rbp,QWORD PTR [rsi+0x18]
    0x256e33a: cmp    rbx,rbp
    0x256e33d: je     256e37a
    0x256e33f: sub    rbp,rbx
    0x256e342: add    rbx,0x8
    0x256e346: mov    r15,rsp
    0x256e349: nop    DWORD PTR [rax+0x0]
    0x256e350: cmp    DWORD PTR [rbx-0x8],r12d
    0x256e354: jne    256e370
    0x256e356: mov    rdi,r15
    0x256e359: mov    rsi,rbx
    0x256e35c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x256e361: cmp    QWORD PTR [rsp],0x0
    0x256e366: jne    256e383
    0x256e368: mov    rdi,r15
    0x256e36b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256e370: add    rbx,0x18
    0x256e374: add    rbp,0xffffffffffffffe8
    0x256e378: jne    256e350
    0x256e37a: xorps  xmm0,xmm0
    0x256e37d: movups XMMWORD PTR [r14],xmm0
    0x256e381: jmp    256e3a2
    0x256e383: mov    rax,QWORD PTR [rsp]
    0x256e387: mov    QWORD PTR [r14],rax
    0x256e38a: mov    rax,QWORD PTR [rsp+0x8]
    0x256e38f: mov    QWORD PTR [r14+0x8],rax
    0x256e393: xorps  xmm0,xmm0
    0x256e396: movaps XMMWORD PTR [rsp],xmm0
    0x256e39a: mov    rdi,rsp
    0x256e39d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256e3a2: mov    rax,r14
    0x256e3a5: add    rsp,0x10
    0x256e3a9: pop    rbx
    0x256e3aa: pop    r12
    0x256e3ac: pop    r14
    0x256e3ae: pop    r15
    0x256e3b0: pop    rbp
    0x256e3b1: ret
    */
    throw "TODO: reconstruct 0x256e320";
}
// XP2 pending 0x256e400
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerGovernors>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x256e400: sub    rsp,0x18
    0x256e404: mov    DWORD PTR [rsp+0x4],edx
    0x256e408: mov    rax,rsi
    0x256e40b: mov    rcx,QWORD PTR [rdi+0x10]
    0x256e40f: mov    rdx,QWORD PTR [rdi+0x18]
    0x256e413: cmp    rcx,rdx
    0x256e416: je     256e43c
    0x256e418: nop    DWORD PTR [rax+rax*1+0x0]
    0x256e420: mov    rsi,QWORD PTR [rcx+0x10]
    0x256e424: test   rsi,rsi
    0x256e427: je     256e477
    0x256e429: mov    rsi,QWORD PTR [rsi+0x8]
    0x256e42d: cmp    rsi,0xffffffffffffffff
    0x256e431: je     256e477
    0x256e433: add    rcx,0x18
    0x256e437: cmp    rdx,rcx
    0x256e43a: jne    256e420
    0x256e43c: mov    rcx,QWORD PTR [rdi+0x18]
    0x256e440: cmp    rcx,QWORD PTR [rdi+0x20]
    0x256e444: jae    256e4ca
    0x256e44a: mov    edx,DWORD PTR [rsp+0x4]
    0x256e44e: mov    DWORD PTR [rcx],edx
    0x256e450: mov    rdx,QWORD PTR [rax]
    0x256e453: mov    QWORD PTR [rcx+0x8],rdx
    0x256e457: mov    rax,QWORD PTR [rax+0x8]
    0x256e45b: mov    QWORD PTR [rcx+0x10],rax
    0x256e45f: test   rax,rax
    0x256e462: je     256e46d
    0x256e464: lock add QWORD PTR [rax+0x10],0x1
    0x256e46d: add    QWORD PTR [rdi+0x18],0x18
    0x256e472: add    rsp,0x18
    0x256e476: ret
    0x256e477: mov    edx,DWORD PTR [rsp+0x4]
    0x256e47b: mov    DWORD PTR [rcx],edx
    0x256e47d: mov    rdx,QWORD PTR [rax]
    0x256e480: mov    QWORD PTR [rsp+0x8],rdx
    0x256e485: mov    rax,QWORD PTR [rax+0x8]
    0x256e489: mov    QWORD PTR [rsp+0x10],rax
    0x256e48e: test   rax,rax
    0x256e491: je     256e49c
    0x256e493: lock add QWORD PTR [rax+0x10],0x1
    0x256e49c: mov    rax,QWORD PTR [rcx+0x8]
    0x256e4a0: mov    QWORD PTR [rsp+0x8],rax
    0x256e4a5: mov    QWORD PTR [rcx+0x8],rdx
    0x256e4a9: mov    rax,QWORD PTR [rsp+0x10]
    0x256e4ae: mov    rdx,QWORD PTR [rcx+0x10]
    0x256e4b2: mov    QWORD PTR [rsp+0x10],rdx
    0x256e4b7: mov    QWORD PTR [rcx+0x10],rax
    0x256e4bb: lea    rdi,[rsp+0x8]
    0x256e4c0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x256e4c5: add    rsp,0x18
    0x256e4c9: ret
    0x256e4ca: add    rdi,0x10
    0x256e4ce: lea    rsi,[rsp+0x4]
    0x256e4d3: mov    rdx,rax
    0x256e4d6: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x256e4db: add    rsp,0x18
    0x256e4df: ret
    */
    throw "TODO: reconstruct 0x256e400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements>
// XP2 pending 0x24629a0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements>::CollectionFactory() {
    /* XP2 assembly
    0x24629a0: push   r14
    0x24629a2: push   rbx
    0x24629a3: push   rax
    0x24629a4: mov    rbx,rdi
    0x24629a7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x24629ac: mov    rax,QWORD PTR [rip+0x16bcd0d]        # 3b1f6c0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements>+0xac898>
    0x24629b3: add    rax,0x10
    0x24629b7: mov    QWORD PTR [rbx],rax
    0x24629ba: lea    rdi,[rip+0xa345ac]        # 2e96f6d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x183d>
    0x24629c1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24629c6: mov    DWORD PTR [rbx+0x8],eax
    0x24629c9: xorps  xmm0,xmm0
    0x24629cc: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24629d0: mov    QWORD PTR [rbx+0x20],0x0
    0x24629d8: add    rsp,0x8
    0x24629dc: pop    rbx
    0x24629dd: pop    r14
    0x24629df: ret
    0x24629e0: mov    r14,rax
    0x24629e3: mov    rdi,rbx
    0x24629e6: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x24629eb: mov    rdi,r14
    0x24629ee: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24629a0";
}
// XP2 pending 0x2462ad0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements>::~CollectionFactory() {
    /* XP2 assembly
    0x2462ad0: push   rbx
    0x2462ad1: mov    rbx,rdi
    0x2462ad4: mov    rax,QWORD PTR [rip+0x16bcbe5]        # 3b1f6c0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements>+0xac898>
    0x2462adb: add    rax,0x10
    0x2462adf: mov    QWORD PTR [rbx],rax
    0x2462ae2: lea    rdi,[rbx+0x10]
    0x2462ae6: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x2462aeb: mov    rdi,rbx
    0x2462aee: pop    rbx
    0x2462aef: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2462ad0";
}
// XP2 pending 0x2462b00
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements>::~CollectionFactory() {
    /* XP2 assembly
    0x2462b00: push   rbx
    0x2462b01: mov    rbx,rdi
    0x2462b04: call   1ed0fc0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements>::~CollectionFactory()@plt>
    0x2462b09: mov    rdi,rbx
    0x2462b0c: pop    rbx
    0x2462b0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2462b00";
}
// XP2 pending 0x2462b20
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements>::GetTypeId() const {
    /* XP2 assembly
    0x2462b20: mov    eax,DWORD PTR [rdi+0x8]
    0x2462b23: ret
    */
    throw "TODO: reconstruct 0x2462b20";
}
// XP2 pending 0x2462b30
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements>::GetTypeName() const {
    /* XP2 assembly
    0x2462b30: lea    rax,[rip+0xa34436]        # 2e96f6d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x183d>
    0x2462b37: ret
    */
    throw "TODO: reconstruct 0x2462b30";
}
// XP2 pending 0x2462b40
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2462b40: ret
    */
    throw "TODO: reconstruct 0x2462b40";
}
// XP2 pending 0x2462b50
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2462b50: push   r15
    0x2462b52: push   r14
    0x2462b54: push   r12
    0x2462b56: push   rbx
    0x2462b57: sub    rsp,0x58
    0x2462b5b: mov    r15,rdx
    0x2462b5e: mov    r14,rsi
    0x2462b61: mov    rbx,rdi
    0x2462b64: mov    rdi,QWORD PTR [r15+0x8]
    0x2462b68: test   rdi,rdi
    0x2462b6b: je     2462ba8
    0x2462b6d: mov    rax,QWORD PTR [rdi]
    0x2462b70: call   QWORD PTR [rax+0x28]
    0x2462b73: lea    rdi,[rsp+0x10]
    0x2462b78: mov    rsi,r14
    0x2462b7b: mov    edx,eax
    0x2462b7d: call   1f65a20 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements>::GetExistingCollection(int) const@plt>
    0x2462b82: cmp    QWORD PTR [rsp+0x10],0x0
    0x2462b88: je     2462bb3
    0x2462b8a: mov    rax,QWORD PTR [rsp+0x10]
    0x2462b8f: mov    QWORD PTR [rbx],rax
    0x2462b92: mov    rax,QWORD PTR [rsp+0x18]
    0x2462b97: mov    QWORD PTR [rbx+0x8],rax
    0x2462b9b: xorps  xmm0,xmm0
    0x2462b9e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2462ba3: jmp    2462c83
    0x2462ba8: xorps  xmm0,xmm0
    0x2462bab: movups XMMWORD PTR [rbx],xmm0
    0x2462bae: jmp    2462c8d
    0x2462bb3: lea    r12,[rsp+0x8]
    0x2462bb8: mov    rdi,r12
    0x2462bbb: call   1fa8000 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements>::Allocator()@plt>
    0x2462bc0: lea    rdi,[rsp+0x30]
    0x2462bc5: mov    rsi,r12
    0x2462bc8: call   1ef1a00 <std::__1::shared_ptr<GameEffects::Collections::PlayerImprovements> std::__1::shared_ptr<GameEffects::Collections::PlayerImprovements>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements>>(GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements> const&)@plt>
    0x2462bcd: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2462bd2: xorps  xmm1,xmm1
    0x2462bd5: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x2462bda: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x2462bdf: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2462be4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2462be9: lea    rdi,[rsp+0x48]
    0x2462bee: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2462bf3: lea    rdi,[rsp+0x30]
    0x2462bf8: call   1ef92f0 <std::__1::shared_ptr<GameEffects::Collections::PlayerImprovements>::~shared_ptr()@plt>
    0x2462bfd: mov    rdi,QWORD PTR [rsp+0x10]
    0x2462c02: test   rdi,rdi
    0x2462c05: je     2462c73
    0x2462c07: mov    rax,QWORD PTR [rdi]
    0x2462c0a: mov    rsi,r15
    0x2462c0d: call   QWORD PTR [rax]
    0x2462c0f: test   al,al
    0x2462c11: je     2462c73
    0x2462c13: mov    rax,QWORD PTR [rsp+0x10]
    0x2462c18: mov    QWORD PTR [rsp+0x20],rax
    0x2462c1d: mov    rax,QWORD PTR [rsp+0x18]
    0x2462c22: mov    QWORD PTR [rsp+0x28],rax
    0x2462c27: test   rax,rax
    0x2462c2a: je     2462c35
    0x2462c2c: lock add QWORD PTR [rax+0x8],0x1
    0x2462c35: mov    rdi,QWORD PTR [r15+0x8]
    0x2462c39: mov    rax,QWORD PTR [rdi]
    0x2462c3c: call   QWORD PTR [rax+0x28]
    0x2462c3f: lea    rsi,[rsp+0x20]
    0x2462c44: mov    rdi,r14
    0x2462c47: mov    edx,eax
    0x2462c49: call   1eceab0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x2462c4e: lea    rdi,[rsp+0x20]
    0x2462c53: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2462c58: mov    rax,QWORD PTR [rsp+0x10]
    0x2462c5d: mov    QWORD PTR [rbx],rax
    0x2462c60: mov    rax,QWORD PTR [rsp+0x18]
    0x2462c65: mov    QWORD PTR [rbx+0x8],rax
    0x2462c69: xorps  xmm0,xmm0
    0x2462c6c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2462c71: jmp    2462c79
    0x2462c73: xorps  xmm0,xmm0
    0x2462c76: movups XMMWORD PTR [rbx],xmm0
    0x2462c79: lea    rdi,[rsp+0x8]
    0x2462c7e: call   1e7df40 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements>::~Allocator()@plt>
    0x2462c83: lea    rdi,[rsp+0x10]
    0x2462c88: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2462c8d: mov    rax,rbx
    0x2462c90: add    rsp,0x58
    0x2462c94: pop    rbx
    0x2462c95: pop    r12
    0x2462c97: pop    r14
    0x2462c99: pop    r15
    0x2462c9b: ret
    0x2462c9c: mov    rbx,rax
    0x2462c9f: lea    rdi,[rsp+0x20]
    0x2462ca4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2462ca9: jmp    2462cb0
    0x2462cab: jmp    2462cad
    0x2462cad: mov    rbx,rax
    0x2462cb0: lea    rdi,[rsp+0x8]
    0x2462cb5: call   1e7df40 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerImprovements>::~Allocator()@plt>
    0x2462cba: lea    rdi,[rsp+0x10]
    0x2462cbf: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2462cc4: mov    rdi,rbx
    0x2462cc7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2462b50";
}
// XP2 pending 0x2462cd0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2462cd0: push   rbp
    0x2462cd1: push   r15
    0x2462cd3: push   r14
    0x2462cd5: push   r12
    0x2462cd7: push   rbx
    0x2462cd8: sub    rsp,0x10
    0x2462cdc: mov    r12d,edx
    0x2462cdf: mov    r14,rdi
    0x2462ce2: mov    rbx,QWORD PTR [rsi+0x10]
    0x2462ce6: mov    rbp,QWORD PTR [rsi+0x18]
    0x2462cea: cmp    rbx,rbp
    0x2462ced: je     2462d2a
    0x2462cef: sub    rbp,rbx
    0x2462cf2: add    rbx,0x8
    0x2462cf6: mov    r15,rsp
    0x2462cf9: nop    DWORD PTR [rax+0x0]
    0x2462d00: cmp    DWORD PTR [rbx-0x8],r12d
    0x2462d04: jne    2462d20
    0x2462d06: mov    rdi,r15
    0x2462d09: mov    rsi,rbx
    0x2462d0c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2462d11: cmp    QWORD PTR [rsp],0x0
    0x2462d16: jne    2462d33
    0x2462d18: mov    rdi,r15
    0x2462d1b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2462d20: add    rbx,0x18
    0x2462d24: add    rbp,0xffffffffffffffe8
    0x2462d28: jne    2462d00
    0x2462d2a: xorps  xmm0,xmm0
    0x2462d2d: movups XMMWORD PTR [r14],xmm0
    0x2462d31: jmp    2462d52
    0x2462d33: mov    rax,QWORD PTR [rsp]
    0x2462d37: mov    QWORD PTR [r14],rax
    0x2462d3a: mov    rax,QWORD PTR [rsp+0x8]
    0x2462d3f: mov    QWORD PTR [r14+0x8],rax
    0x2462d43: xorps  xmm0,xmm0
    0x2462d46: movaps XMMWORD PTR [rsp],xmm0
    0x2462d4a: mov    rdi,rsp
    0x2462d4d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2462d52: mov    rax,r14
    0x2462d55: add    rsp,0x10
    0x2462d59: pop    rbx
    0x2462d5a: pop    r12
    0x2462d5c: pop    r14
    0x2462d5e: pop    r15
    0x2462d60: pop    rbp
    0x2462d61: ret
    */
    throw "TODO: reconstruct 0x2462cd0";
}
// XP2 pending 0x2462db0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerImprovements>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2462db0: sub    rsp,0x18
    0x2462db4: mov    DWORD PTR [rsp+0x4],edx
    0x2462db8: mov    rax,rsi
    0x2462dbb: mov    rcx,QWORD PTR [rdi+0x10]
    0x2462dbf: mov    rdx,QWORD PTR [rdi+0x18]
    0x2462dc3: cmp    rcx,rdx
    0x2462dc6: je     2462dec
    0x2462dc8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2462dd0: mov    rsi,QWORD PTR [rcx+0x10]
    0x2462dd4: test   rsi,rsi
    0x2462dd7: je     2462e27
    0x2462dd9: mov    rsi,QWORD PTR [rsi+0x8]
    0x2462ddd: cmp    rsi,0xffffffffffffffff
    0x2462de1: je     2462e27
    0x2462de3: add    rcx,0x18
    0x2462de7: cmp    rdx,rcx
    0x2462dea: jne    2462dd0
    0x2462dec: mov    rcx,QWORD PTR [rdi+0x18]
    0x2462df0: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2462df4: jae    2462e7a
    0x2462dfa: mov    edx,DWORD PTR [rsp+0x4]
    0x2462dfe: mov    DWORD PTR [rcx],edx
    0x2462e00: mov    rdx,QWORD PTR [rax]
    0x2462e03: mov    QWORD PTR [rcx+0x8],rdx
    0x2462e07: mov    rax,QWORD PTR [rax+0x8]
    0x2462e0b: mov    QWORD PTR [rcx+0x10],rax
    0x2462e0f: test   rax,rax
    0x2462e12: je     2462e1d
    0x2462e14: lock add QWORD PTR [rax+0x10],0x1
    0x2462e1d: add    QWORD PTR [rdi+0x18],0x18
    0x2462e22: add    rsp,0x18
    0x2462e26: ret
    0x2462e27: mov    edx,DWORD PTR [rsp+0x4]
    0x2462e2b: mov    DWORD PTR [rcx],edx
    0x2462e2d: mov    rdx,QWORD PTR [rax]
    0x2462e30: mov    QWORD PTR [rsp+0x8],rdx
    0x2462e35: mov    rax,QWORD PTR [rax+0x8]
    0x2462e39: mov    QWORD PTR [rsp+0x10],rax
    0x2462e3e: test   rax,rax
    0x2462e41: je     2462e4c
    0x2462e43: lock add QWORD PTR [rax+0x10],0x1
    0x2462e4c: mov    rax,QWORD PTR [rcx+0x8]
    0x2462e50: mov    QWORD PTR [rsp+0x8],rax
    0x2462e55: mov    QWORD PTR [rcx+0x8],rdx
    0x2462e59: mov    rax,QWORD PTR [rsp+0x10]
    0x2462e5e: mov    rdx,QWORD PTR [rcx+0x10]
    0x2462e62: mov    QWORD PTR [rsp+0x10],rdx
    0x2462e67: mov    QWORD PTR [rcx+0x10],rax
    0x2462e6b: lea    rdi,[rsp+0x8]
    0x2462e70: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2462e75: add    rsp,0x18
    0x2462e79: ret
    0x2462e7a: add    rdi,0x10
    0x2462e7e: lea    rsi,[rsp+0x4]
    0x2462e83: mov    rdx,rax
    0x2462e86: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x2462e8b: add    rsp,0x18
    0x2462e8f: ret
    */
    throw "TODO: reconstruct 0x2462db0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields>
// XP2 pending 0x24638f0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields>::CollectionFactory() {
    /* XP2 assembly
    0x24638f0: push   r14
    0x24638f2: push   rbx
    0x24638f3: push   rax
    0x24638f4: mov    rbx,rdi
    0x24638f7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x24638fc: mov    rax,QWORD PTR [rip+0x16a6ebd]        # 3b0a7c0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields>+0x978b8>
    0x2463903: add    rax,0x10
    0x2463907: mov    QWORD PTR [rbx],rax
    0x246390a: lea    rdi,[rip+0x9b04c9]        # 2e13dda <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x232a>
    0x2463911: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2463916: mov    DWORD PTR [rbx+0x8],eax
    0x2463919: xorps  xmm0,xmm0
    0x246391c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2463920: mov    QWORD PTR [rbx+0x20],0x0
    0x2463928: add    rsp,0x8
    0x246392c: pop    rbx
    0x246392d: pop    r14
    0x246392f: ret
    0x2463930: mov    r14,rax
    0x2463933: mov    rdi,rbx
    0x2463936: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x246393b: mov    rdi,r14
    0x246393e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24638f0";
}
// XP2 pending 0x2463a20
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields>::~CollectionFactory() {
    /* XP2 assembly
    0x2463a20: push   rbx
    0x2463a21: mov    rbx,rdi
    0x2463a24: mov    rax,QWORD PTR [rip+0x16a6d95]        # 3b0a7c0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields>+0x978b8>
    0x2463a2b: add    rax,0x10
    0x2463a2f: mov    QWORD PTR [rbx],rax
    0x2463a32: lea    rdi,[rbx+0x10]
    0x2463a36: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x2463a3b: mov    rdi,rbx
    0x2463a3e: pop    rbx
    0x2463a3f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2463a20";
}
// XP2 pending 0x2463a50
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields>::~CollectionFactory() {
    /* XP2 assembly
    0x2463a50: push   rbx
    0x2463a51: mov    rbx,rdi
    0x2463a54: call   1f76d10 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields>::~CollectionFactory()@plt>
    0x2463a59: mov    rdi,rbx
    0x2463a5c: pop    rbx
    0x2463a5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2463a50";
}
// XP2 pending 0x2463a70
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields>::GetTypeId() const {
    /* XP2 assembly
    0x2463a70: mov    eax,DWORD PTR [rdi+0x8]
    0x2463a73: ret
    */
    throw "TODO: reconstruct 0x2463a70";
}
// XP2 pending 0x2463a80
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields>::GetTypeName() const {
    /* XP2 assembly
    0x2463a80: lea    rax,[rip+0x9b0353]        # 2e13dda <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x232a>
    0x2463a87: ret
    */
    throw "TODO: reconstruct 0x2463a80";
}
// XP2 pending 0x2463a90
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2463a90: ret
    */
    throw "TODO: reconstruct 0x2463a90";
}
// XP2 pending 0x2463aa0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2463aa0: push   r15
    0x2463aa2: push   r14
    0x2463aa4: push   r12
    0x2463aa6: push   rbx
    0x2463aa7: sub    rsp,0x58
    0x2463aab: mov    r15,rdx
    0x2463aae: mov    r14,rsi
    0x2463ab1: mov    rbx,rdi
    0x2463ab4: mov    rdi,QWORD PTR [r15+0x8]
    0x2463ab8: test   rdi,rdi
    0x2463abb: je     2463af8
    0x2463abd: mov    rax,QWORD PTR [rdi]
    0x2463ac0: call   QWORD PTR [rax+0x28]
    0x2463ac3: lea    rdi,[rsp+0x10]
    0x2463ac8: mov    rsi,r14
    0x2463acb: mov    edx,eax
    0x2463acd: call   1edfdb0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields>::GetExistingCollection(int) const@plt>
    0x2463ad2: cmp    QWORD PTR [rsp+0x10],0x0
    0x2463ad8: je     2463b03
    0x2463ada: mov    rax,QWORD PTR [rsp+0x10]
    0x2463adf: mov    QWORD PTR [rbx],rax
    0x2463ae2: mov    rax,QWORD PTR [rsp+0x18]
    0x2463ae7: mov    QWORD PTR [rbx+0x8],rax
    0x2463aeb: xorps  xmm0,xmm0
    0x2463aee: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2463af3: jmp    2463bd3
    0x2463af8: xorps  xmm0,xmm0
    0x2463afb: movups XMMWORD PTR [rbx],xmm0
    0x2463afe: jmp    2463bdd
    0x2463b03: lea    r12,[rsp+0x8]
    0x2463b08: mov    rdi,r12
    0x2463b0b: call   1f02ed0 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields>::Allocator()@plt>
    0x2463b10: lea    rdi,[rsp+0x30]
    0x2463b15: mov    rsi,r12
    0x2463b18: call   1f8b1b0 <std::__1::shared_ptr<GameEffects::Collections::PlayerPlotYields> std::__1::shared_ptr<GameEffects::Collections::PlayerPlotYields>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields>>(GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields> const&)@plt>
    0x2463b1d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2463b22: xorps  xmm1,xmm1
    0x2463b25: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x2463b2a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x2463b2f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2463b34: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2463b39: lea    rdi,[rsp+0x48]
    0x2463b3e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2463b43: lea    rdi,[rsp+0x30]
    0x2463b48: call   1e1f590 <std::__1::shared_ptr<GameEffects::Collections::PlayerPlotYields>::~shared_ptr()@plt>
    0x2463b4d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2463b52: test   rdi,rdi
    0x2463b55: je     2463bc3
    0x2463b57: mov    rax,QWORD PTR [rdi]
    0x2463b5a: mov    rsi,r15
    0x2463b5d: call   QWORD PTR [rax]
    0x2463b5f: test   al,al
    0x2463b61: je     2463bc3
    0x2463b63: mov    rax,QWORD PTR [rsp+0x10]
    0x2463b68: mov    QWORD PTR [rsp+0x20],rax
    0x2463b6d: mov    rax,QWORD PTR [rsp+0x18]
    0x2463b72: mov    QWORD PTR [rsp+0x28],rax
    0x2463b77: test   rax,rax
    0x2463b7a: je     2463b85
    0x2463b7c: lock add QWORD PTR [rax+0x8],0x1
    0x2463b85: mov    rdi,QWORD PTR [r15+0x8]
    0x2463b89: mov    rax,QWORD PTR [rdi]
    0x2463b8c: call   QWORD PTR [rax+0x28]
    0x2463b8f: lea    rsi,[rsp+0x20]
    0x2463b94: mov    rdi,r14
    0x2463b97: mov    edx,eax
    0x2463b99: call   1f1a1f0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x2463b9e: lea    rdi,[rsp+0x20]
    0x2463ba3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2463ba8: mov    rax,QWORD PTR [rsp+0x10]
    0x2463bad: mov    QWORD PTR [rbx],rax
    0x2463bb0: mov    rax,QWORD PTR [rsp+0x18]
    0x2463bb5: mov    QWORD PTR [rbx+0x8],rax
    0x2463bb9: xorps  xmm0,xmm0
    0x2463bbc: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2463bc1: jmp    2463bc9
    0x2463bc3: xorps  xmm0,xmm0
    0x2463bc6: movups XMMWORD PTR [rbx],xmm0
    0x2463bc9: lea    rdi,[rsp+0x8]
    0x2463bce: call   1f7f800 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields>::~Allocator()@plt>
    0x2463bd3: lea    rdi,[rsp+0x10]
    0x2463bd8: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2463bdd: mov    rax,rbx
    0x2463be0: add    rsp,0x58
    0x2463be4: pop    rbx
    0x2463be5: pop    r12
    0x2463be7: pop    r14
    0x2463be9: pop    r15
    0x2463beb: ret
    0x2463bec: mov    rbx,rax
    0x2463bef: lea    rdi,[rsp+0x20]
    0x2463bf4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2463bf9: jmp    2463c00
    0x2463bfb: jmp    2463bfd
    0x2463bfd: mov    rbx,rax
    0x2463c00: lea    rdi,[rsp+0x8]
    0x2463c05: call   1f7f800 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerPlotYields>::~Allocator()@plt>
    0x2463c0a: lea    rdi,[rsp+0x10]
    0x2463c0f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2463c14: mov    rdi,rbx
    0x2463c17: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2463aa0";
}
// XP2 pending 0x2463c20
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2463c20: push   rbp
    0x2463c21: push   r15
    0x2463c23: push   r14
    0x2463c25: push   r12
    0x2463c27: push   rbx
    0x2463c28: sub    rsp,0x10
    0x2463c2c: mov    r12d,edx
    0x2463c2f: mov    r14,rdi
    0x2463c32: mov    rbx,QWORD PTR [rsi+0x10]
    0x2463c36: mov    rbp,QWORD PTR [rsi+0x18]
    0x2463c3a: cmp    rbx,rbp
    0x2463c3d: je     2463c7a
    0x2463c3f: sub    rbp,rbx
    0x2463c42: add    rbx,0x8
    0x2463c46: mov    r15,rsp
    0x2463c49: nop    DWORD PTR [rax+0x0]
    0x2463c50: cmp    DWORD PTR [rbx-0x8],r12d
    0x2463c54: jne    2463c70
    0x2463c56: mov    rdi,r15
    0x2463c59: mov    rsi,rbx
    0x2463c5c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2463c61: cmp    QWORD PTR [rsp],0x0
    0x2463c66: jne    2463c83
    0x2463c68: mov    rdi,r15
    0x2463c6b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2463c70: add    rbx,0x18
    0x2463c74: add    rbp,0xffffffffffffffe8
    0x2463c78: jne    2463c50
    0x2463c7a: xorps  xmm0,xmm0
    0x2463c7d: movups XMMWORD PTR [r14],xmm0
    0x2463c81: jmp    2463ca2
    0x2463c83: mov    rax,QWORD PTR [rsp]
    0x2463c87: mov    QWORD PTR [r14],rax
    0x2463c8a: mov    rax,QWORD PTR [rsp+0x8]
    0x2463c8f: mov    QWORD PTR [r14+0x8],rax
    0x2463c93: xorps  xmm0,xmm0
    0x2463c96: movaps XMMWORD PTR [rsp],xmm0
    0x2463c9a: mov    rdi,rsp
    0x2463c9d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2463ca2: mov    rax,r14
    0x2463ca5: add    rsp,0x10
    0x2463ca9: pop    rbx
    0x2463caa: pop    r12
    0x2463cac: pop    r14
    0x2463cae: pop    r15
    0x2463cb0: pop    rbp
    0x2463cb1: ret
    */
    throw "TODO: reconstruct 0x2463c20";
}
// XP2 pending 0x2463d00
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerPlotYields>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2463d00: sub    rsp,0x18
    0x2463d04: mov    DWORD PTR [rsp+0x4],edx
    0x2463d08: mov    rax,rsi
    0x2463d0b: mov    rcx,QWORD PTR [rdi+0x10]
    0x2463d0f: mov    rdx,QWORD PTR [rdi+0x18]
    0x2463d13: cmp    rcx,rdx
    0x2463d16: je     2463d3c
    0x2463d18: nop    DWORD PTR [rax+rax*1+0x0]
    0x2463d20: mov    rsi,QWORD PTR [rcx+0x10]
    0x2463d24: test   rsi,rsi
    0x2463d27: je     2463d77
    0x2463d29: mov    rsi,QWORD PTR [rsi+0x8]
    0x2463d2d: cmp    rsi,0xffffffffffffffff
    0x2463d31: je     2463d77
    0x2463d33: add    rcx,0x18
    0x2463d37: cmp    rdx,rcx
    0x2463d3a: jne    2463d20
    0x2463d3c: mov    rcx,QWORD PTR [rdi+0x18]
    0x2463d40: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2463d44: jae    2463dca
    0x2463d4a: mov    edx,DWORD PTR [rsp+0x4]
    0x2463d4e: mov    DWORD PTR [rcx],edx
    0x2463d50: mov    rdx,QWORD PTR [rax]
    0x2463d53: mov    QWORD PTR [rcx+0x8],rdx
    0x2463d57: mov    rax,QWORD PTR [rax+0x8]
    0x2463d5b: mov    QWORD PTR [rcx+0x10],rax
    0x2463d5f: test   rax,rax
    0x2463d62: je     2463d6d
    0x2463d64: lock add QWORD PTR [rax+0x10],0x1
    0x2463d6d: add    QWORD PTR [rdi+0x18],0x18
    0x2463d72: add    rsp,0x18
    0x2463d76: ret
    0x2463d77: mov    edx,DWORD PTR [rsp+0x4]
    0x2463d7b: mov    DWORD PTR [rcx],edx
    0x2463d7d: mov    rdx,QWORD PTR [rax]
    0x2463d80: mov    QWORD PTR [rsp+0x8],rdx
    0x2463d85: mov    rax,QWORD PTR [rax+0x8]
    0x2463d89: mov    QWORD PTR [rsp+0x10],rax
    0x2463d8e: test   rax,rax
    0x2463d91: je     2463d9c
    0x2463d93: lock add QWORD PTR [rax+0x10],0x1
    0x2463d9c: mov    rax,QWORD PTR [rcx+0x8]
    0x2463da0: mov    QWORD PTR [rsp+0x8],rax
    0x2463da5: mov    QWORD PTR [rcx+0x8],rdx
    0x2463da9: mov    rax,QWORD PTR [rsp+0x10]
    0x2463dae: mov    rdx,QWORD PTR [rcx+0x10]
    0x2463db2: mov    QWORD PTR [rsp+0x10],rdx
    0x2463db7: mov    QWORD PTR [rcx+0x10],rax
    0x2463dbb: lea    rdi,[rsp+0x8]
    0x2463dc0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2463dc5: add    rsp,0x18
    0x2463dc9: ret
    0x2463dca: add    rdi,0x10
    0x2463dce: lea    rsi,[rsp+0x4]
    0x2463dd3: mov    rdx,rax
    0x2463dd6: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x2463ddb: add    rsp,0x18
    0x2463ddf: ret
    */
    throw "TODO: reconstruct 0x2463d00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits>
// XP2 pending 0x256eab0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits>::CollectionFactory() {
    /* XP2 assembly
    0x256eab0: push   r14
    0x256eab2: push   rbx
    0x256eab3: push   rax
    0x256eab4: mov    rbx,rdi
    0x256eab7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x256eabc: mov    rax,QWORD PTR [rip+0x15a3275]        # 3b11d38 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits>+0x80f80>
    0x256eac3: add    rax,0x10
    0x256eac7: mov    QWORD PTR [rbx],rax
    0x256eaca: lea    rdi,[rip+0x92ef59]        # 2e9da2a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x82fa>
    0x256ead1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x256ead6: mov    DWORD PTR [rbx+0x8],eax
    0x256ead9: xorps  xmm0,xmm0
    0x256eadc: movups XMMWORD PTR [rbx+0x10],xmm0
    0x256eae0: mov    QWORD PTR [rbx+0x20],0x0
    0x256eae8: add    rsp,0x8
    0x256eaec: pop    rbx
    0x256eaed: pop    r14
    0x256eaef: ret
    0x256eaf0: mov    r14,rax
    0x256eaf3: mov    rdi,rbx
    0x256eaf6: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x256eafb: mov    rdi,r14
    0x256eafe: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x256eab0";
}
// XP2 pending 0x256ebe0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits>::~CollectionFactory() {
    /* XP2 assembly
    0x256ebe0: push   rbx
    0x256ebe1: mov    rbx,rdi
    0x256ebe4: mov    rax,QWORD PTR [rip+0x15a314d]        # 3b11d38 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits>+0x80f80>
    0x256ebeb: add    rax,0x10
    0x256ebef: mov    QWORD PTR [rbx],rax
    0x256ebf2: lea    rdi,[rbx+0x10]
    0x256ebf6: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x256ebfb: mov    rdi,rbx
    0x256ebfe: pop    rbx
    0x256ebff: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x256ebe0";
}
// XP2 pending 0x256ec10
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits>::~CollectionFactory() {
    /* XP2 assembly
    0x256ec10: push   rbx
    0x256ec11: mov    rbx,rdi
    0x256ec14: call   1e7e820 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits>::~CollectionFactory()@plt>
    0x256ec19: mov    rdi,rbx
    0x256ec1c: pop    rbx
    0x256ec1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x256ec10";
}
// XP2 pending 0x256ec30
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits>::GetTypeId() const {
    /* XP2 assembly
    0x256ec30: mov    eax,DWORD PTR [rdi+0x8]
    0x256ec33: ret
    */
    throw "TODO: reconstruct 0x256ec30";
}
// XP2 pending 0x256ec40
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits>::GetTypeName() const {
    /* XP2 assembly
    0x256ec40: lea    rax,[rip+0x92ede3]        # 2e9da2a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x82fa>
    0x256ec47: ret
    */
    throw "TODO: reconstruct 0x256ec40";
}
// XP2 pending 0x256ec50
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x256ec50: ret
    */
    throw "TODO: reconstruct 0x256ec50";
}
// XP2 pending 0x256ec60
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x256ec60: push   r15
    0x256ec62: push   r14
    0x256ec64: push   r12
    0x256ec66: push   rbx
    0x256ec67: sub    rsp,0x58
    0x256ec6b: mov    r15,rdx
    0x256ec6e: mov    r14,rsi
    0x256ec71: mov    rbx,rdi
    0x256ec74: mov    rdi,QWORD PTR [r15+0x8]
    0x256ec78: test   rdi,rdi
    0x256ec7b: je     256ecb8
    0x256ec7d: mov    rax,QWORD PTR [rdi]
    0x256ec80: call   QWORD PTR [rax+0x28]
    0x256ec83: lea    rdi,[rsp+0x10]
    0x256ec88: mov    rsi,r14
    0x256ec8b: mov    edx,eax
    0x256ec8d: call   1f214c0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits>::GetExistingCollection(int) const@plt>
    0x256ec92: cmp    QWORD PTR [rsp+0x10],0x0
    0x256ec98: je     256ecc3
    0x256ec9a: mov    rax,QWORD PTR [rsp+0x10]
    0x256ec9f: mov    QWORD PTR [rbx],rax
    0x256eca2: mov    rax,QWORD PTR [rsp+0x18]
    0x256eca7: mov    QWORD PTR [rbx+0x8],rax
    0x256ecab: xorps  xmm0,xmm0
    0x256ecae: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256ecb3: jmp    256ed93
    0x256ecb8: xorps  xmm0,xmm0
    0x256ecbb: movups XMMWORD PTR [rbx],xmm0
    0x256ecbe: jmp    256ed9d
    0x256ecc3: lea    r12,[rsp+0x8]
    0x256ecc8: mov    rdi,r12
    0x256eccb: call   1e8ebc0 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits>::Allocator()@plt>
    0x256ecd0: lea    rdi,[rsp+0x30]
    0x256ecd5: mov    rsi,r12
    0x256ecd8: call   1f1dfa0 <std::__1::shared_ptr<GameEffects::Collections::PlayerTrainedUnits> std::__1::shared_ptr<GameEffects::Collections::PlayerTrainedUnits>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits>>(GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits> const&)@plt>
    0x256ecdd: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x256ece2: xorps  xmm1,xmm1
    0x256ece5: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x256ecea: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x256ecef: movups XMMWORD PTR [rsp+0x48],xmm1
    0x256ecf4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256ecf9: lea    rdi,[rsp+0x48]
    0x256ecfe: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256ed03: lea    rdi,[rsp+0x30]
    0x256ed08: call   1e6ad00 <std::__1::shared_ptr<GameEffects::Collections::PlayerTrainedUnits>::~shared_ptr()@plt>
    0x256ed0d: mov    rdi,QWORD PTR [rsp+0x10]
    0x256ed12: test   rdi,rdi
    0x256ed15: je     256ed83
    0x256ed17: mov    rax,QWORD PTR [rdi]
    0x256ed1a: mov    rsi,r15
    0x256ed1d: call   QWORD PTR [rax]
    0x256ed1f: test   al,al
    0x256ed21: je     256ed83
    0x256ed23: mov    rax,QWORD PTR [rsp+0x10]
    0x256ed28: mov    QWORD PTR [rsp+0x20],rax
    0x256ed2d: mov    rax,QWORD PTR [rsp+0x18]
    0x256ed32: mov    QWORD PTR [rsp+0x28],rax
    0x256ed37: test   rax,rax
    0x256ed3a: je     256ed45
    0x256ed3c: lock add QWORD PTR [rax+0x8],0x1
    0x256ed45: mov    rdi,QWORD PTR [r15+0x8]
    0x256ed49: mov    rax,QWORD PTR [rdi]
    0x256ed4c: call   QWORD PTR [rax+0x28]
    0x256ed4f: lea    rsi,[rsp+0x20]
    0x256ed54: mov    rdi,r14
    0x256ed57: mov    edx,eax
    0x256ed59: call   1eb13a0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x256ed5e: lea    rdi,[rsp+0x20]
    0x256ed63: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256ed68: mov    rax,QWORD PTR [rsp+0x10]
    0x256ed6d: mov    QWORD PTR [rbx],rax
    0x256ed70: mov    rax,QWORD PTR [rsp+0x18]
    0x256ed75: mov    QWORD PTR [rbx+0x8],rax
    0x256ed79: xorps  xmm0,xmm0
    0x256ed7c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256ed81: jmp    256ed89
    0x256ed83: xorps  xmm0,xmm0
    0x256ed86: movups XMMWORD PTR [rbx],xmm0
    0x256ed89: lea    rdi,[rsp+0x8]
    0x256ed8e: call   1f721b0 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits>::~Allocator()@plt>
    0x256ed93: lea    rdi,[rsp+0x10]
    0x256ed98: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256ed9d: mov    rax,rbx
    0x256eda0: add    rsp,0x58
    0x256eda4: pop    rbx
    0x256eda5: pop    r12
    0x256eda7: pop    r14
    0x256eda9: pop    r15
    0x256edab: ret
    0x256edac: mov    rbx,rax
    0x256edaf: lea    rdi,[rsp+0x20]
    0x256edb4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256edb9: jmp    256edc0
    0x256edbb: jmp    256edbd
    0x256edbd: mov    rbx,rax
    0x256edc0: lea    rdi,[rsp+0x8]
    0x256edc5: call   1f721b0 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerTrainedUnits>::~Allocator()@plt>
    0x256edca: lea    rdi,[rsp+0x10]
    0x256edcf: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256edd4: mov    rdi,rbx
    0x256edd7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x256ec60";
}
// XP2 pending 0x256ede0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x256ede0: push   rbp
    0x256ede1: push   r15
    0x256ede3: push   r14
    0x256ede5: push   r12
    0x256ede7: push   rbx
    0x256ede8: sub    rsp,0x10
    0x256edec: mov    r12d,edx
    0x256edef: mov    r14,rdi
    0x256edf2: mov    rbx,QWORD PTR [rsi+0x10]
    0x256edf6: mov    rbp,QWORD PTR [rsi+0x18]
    0x256edfa: cmp    rbx,rbp
    0x256edfd: je     256ee3a
    0x256edff: sub    rbp,rbx
    0x256ee02: add    rbx,0x8
    0x256ee06: mov    r15,rsp
    0x256ee09: nop    DWORD PTR [rax+0x0]
    0x256ee10: cmp    DWORD PTR [rbx-0x8],r12d
    0x256ee14: jne    256ee30
    0x256ee16: mov    rdi,r15
    0x256ee19: mov    rsi,rbx
    0x256ee1c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x256ee21: cmp    QWORD PTR [rsp],0x0
    0x256ee26: jne    256ee43
    0x256ee28: mov    rdi,r15
    0x256ee2b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256ee30: add    rbx,0x18
    0x256ee34: add    rbp,0xffffffffffffffe8
    0x256ee38: jne    256ee10
    0x256ee3a: xorps  xmm0,xmm0
    0x256ee3d: movups XMMWORD PTR [r14],xmm0
    0x256ee41: jmp    256ee62
    0x256ee43: mov    rax,QWORD PTR [rsp]
    0x256ee47: mov    QWORD PTR [r14],rax
    0x256ee4a: mov    rax,QWORD PTR [rsp+0x8]
    0x256ee4f: mov    QWORD PTR [r14+0x8],rax
    0x256ee53: xorps  xmm0,xmm0
    0x256ee56: movaps XMMWORD PTR [rsp],xmm0
    0x256ee5a: mov    rdi,rsp
    0x256ee5d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256ee62: mov    rax,r14
    0x256ee65: add    rsp,0x10
    0x256ee69: pop    rbx
    0x256ee6a: pop    r12
    0x256ee6c: pop    r14
    0x256ee6e: pop    r15
    0x256ee70: pop    rbp
    0x256ee71: ret
    */
    throw "TODO: reconstruct 0x256ede0";
}
// XP2 pending 0x256eec0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerTrainedUnits>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x256eec0: sub    rsp,0x18
    0x256eec4: mov    DWORD PTR [rsp+0x4],edx
    0x256eec8: mov    rax,rsi
    0x256eecb: mov    rcx,QWORD PTR [rdi+0x10]
    0x256eecf: mov    rdx,QWORD PTR [rdi+0x18]
    0x256eed3: cmp    rcx,rdx
    0x256eed6: je     256eefc
    0x256eed8: nop    DWORD PTR [rax+rax*1+0x0]
    0x256eee0: mov    rsi,QWORD PTR [rcx+0x10]
    0x256eee4: test   rsi,rsi
    0x256eee7: je     256ef37
    0x256eee9: mov    rsi,QWORD PTR [rsi+0x8]
    0x256eeed: cmp    rsi,0xffffffffffffffff
    0x256eef1: je     256ef37
    0x256eef3: add    rcx,0x18
    0x256eef7: cmp    rdx,rcx
    0x256eefa: jne    256eee0
    0x256eefc: mov    rcx,QWORD PTR [rdi+0x18]
    0x256ef00: cmp    rcx,QWORD PTR [rdi+0x20]
    0x256ef04: jae    256ef8a
    0x256ef0a: mov    edx,DWORD PTR [rsp+0x4]
    0x256ef0e: mov    DWORD PTR [rcx],edx
    0x256ef10: mov    rdx,QWORD PTR [rax]
    0x256ef13: mov    QWORD PTR [rcx+0x8],rdx
    0x256ef17: mov    rax,QWORD PTR [rax+0x8]
    0x256ef1b: mov    QWORD PTR [rcx+0x10],rax
    0x256ef1f: test   rax,rax
    0x256ef22: je     256ef2d
    0x256ef24: lock add QWORD PTR [rax+0x10],0x1
    0x256ef2d: add    QWORD PTR [rdi+0x18],0x18
    0x256ef32: add    rsp,0x18
    0x256ef36: ret
    0x256ef37: mov    edx,DWORD PTR [rsp+0x4]
    0x256ef3b: mov    DWORD PTR [rcx],edx
    0x256ef3d: mov    rdx,QWORD PTR [rax]
    0x256ef40: mov    QWORD PTR [rsp+0x8],rdx
    0x256ef45: mov    rax,QWORD PTR [rax+0x8]
    0x256ef49: mov    QWORD PTR [rsp+0x10],rax
    0x256ef4e: test   rax,rax
    0x256ef51: je     256ef5c
    0x256ef53: lock add QWORD PTR [rax+0x10],0x1
    0x256ef5c: mov    rax,QWORD PTR [rcx+0x8]
    0x256ef60: mov    QWORD PTR [rsp+0x8],rax
    0x256ef65: mov    QWORD PTR [rcx+0x8],rdx
    0x256ef69: mov    rax,QWORD PTR [rsp+0x10]
    0x256ef6e: mov    rdx,QWORD PTR [rcx+0x10]
    0x256ef72: mov    QWORD PTR [rsp+0x10],rdx
    0x256ef77: mov    QWORD PTR [rcx+0x10],rax
    0x256ef7b: lea    rdi,[rsp+0x8]
    0x256ef80: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x256ef85: add    rsp,0x18
    0x256ef89: ret
    0x256ef8a: add    rdi,0x10
    0x256ef8e: lea    rsi,[rsp+0x4]
    0x256ef93: mov    rdx,rax
    0x256ef96: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x256ef9b: add    rsp,0x18
    0x256ef9f: ret
    */
    throw "TODO: reconstruct 0x256eec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults>
// XP2 pending 0x256f370
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults>::CollectionFactory() {
    /* XP2 assembly
    0x256f370: push   r14
    0x256f372: push   rbx
    0x256f373: push   rax
    0x256f374: mov    rbx,rdi
    0x256f377: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x256f37c: mov    rax,QWORD PTR [rip+0x15a12dd]        # 3b10660 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults>+0x7f7f8>
    0x256f383: add    rax,0x10
    0x256f387: mov    QWORD PTR [rbx],rax
    0x256f38a: lea    rdi,[rip+0x92e6b9]        # 2e9da4a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x831a>
    0x256f391: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x256f396: mov    DWORD PTR [rbx+0x8],eax
    0x256f399: xorps  xmm0,xmm0
    0x256f39c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x256f3a0: mov    QWORD PTR [rbx+0x20],0x0
    0x256f3a8: add    rsp,0x8
    0x256f3ac: pop    rbx
    0x256f3ad: pop    r14
    0x256f3af: ret
    0x256f3b0: mov    r14,rax
    0x256f3b3: mov    rdi,rbx
    0x256f3b6: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x256f3bb: mov    rdi,r14
    0x256f3be: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x256f370";
}
// XP2 pending 0x256f4a0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults>::~CollectionFactory() {
    /* XP2 assembly
    0x256f4a0: push   rbx
    0x256f4a1: mov    rbx,rdi
    0x256f4a4: mov    rax,QWORD PTR [rip+0x15a11b5]        # 3b10660 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults>+0x7f7f8>
    0x256f4ab: add    rax,0x10
    0x256f4af: mov    QWORD PTR [rbx],rax
    0x256f4b2: lea    rdi,[rbx+0x10]
    0x256f4b6: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x256f4bb: mov    rdi,rbx
    0x256f4be: pop    rbx
    0x256f4bf: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x256f4a0";
}
// XP2 pending 0x256f4d0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults>::~CollectionFactory() {
    /* XP2 assembly
    0x256f4d0: push   rbx
    0x256f4d1: mov    rbx,rdi
    0x256f4d4: call   1e2ea70 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults>::~CollectionFactory()@plt>
    0x256f4d9: mov    rdi,rbx
    0x256f4dc: pop    rbx
    0x256f4dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x256f4d0";
}
// XP2 pending 0x256f4f0
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults>::GetTypeId() const {
    /* XP2 assembly
    0x256f4f0: mov    eax,DWORD PTR [rdi+0x8]
    0x256f4f3: ret
    */
    throw "TODO: reconstruct 0x256f4f0";
}
// XP2 pending 0x256f500
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults>::GetTypeName() const {
    /* XP2 assembly
    0x256f500: lea    rax,[rip+0x92e543]        # 2e9da4a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x831a>
    0x256f507: ret
    */
    throw "TODO: reconstruct 0x256f500";
}
// XP2 pending 0x256f510
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x256f510: mov    rdi,rsi
    0x256f513: jmp    1f87160 <GameEffects::Collections::PlayerUnitCombatResults::GetTypeInfo(GameEffects::TypeInfo&)@plt>
    */
    throw "TODO: reconstruct 0x256f510";
}
// XP2 pending 0x256f520
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x256f520: push   r15
    0x256f522: push   r14
    0x256f524: push   r12
    0x256f526: push   rbx
    0x256f527: sub    rsp,0x58
    0x256f52b: mov    r15,rdx
    0x256f52e: mov    r14,rsi
    0x256f531: mov    rbx,rdi
    0x256f534: mov    rdi,QWORD PTR [r15+0x8]
    0x256f538: test   rdi,rdi
    0x256f53b: je     256f578
    0x256f53d: mov    rax,QWORD PTR [rdi]
    0x256f540: call   QWORD PTR [rax+0x28]
    0x256f543: lea    rdi,[rsp+0x10]
    0x256f548: mov    rsi,r14
    0x256f54b: mov    edx,eax
    0x256f54d: call   1ecc330 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults>::GetExistingCollection(int) const@plt>
    0x256f552: cmp    QWORD PTR [rsp+0x10],0x0
    0x256f558: je     256f583
    0x256f55a: mov    rax,QWORD PTR [rsp+0x10]
    0x256f55f: mov    QWORD PTR [rbx],rax
    0x256f562: mov    rax,QWORD PTR [rsp+0x18]
    0x256f567: mov    QWORD PTR [rbx+0x8],rax
    0x256f56b: xorps  xmm0,xmm0
    0x256f56e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256f573: jmp    256f653
    0x256f578: xorps  xmm0,xmm0
    0x256f57b: movups XMMWORD PTR [rbx],xmm0
    0x256f57e: jmp    256f65d
    0x256f583: lea    r12,[rsp+0x8]
    0x256f588: mov    rdi,r12
    0x256f58b: call   1ecd2c0 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults>::Allocator()@plt>
    0x256f590: lea    rdi,[rsp+0x30]
    0x256f595: mov    rsi,r12
    0x256f598: call   1f20500 <std::__1::shared_ptr<GameEffects::Collections::PlayerUnitCombatResults> std::__1::shared_ptr<GameEffects::Collections::PlayerUnitCombatResults>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults>>(GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults> const&)@plt>
    0x256f59d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x256f5a2: xorps  xmm1,xmm1
    0x256f5a5: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x256f5aa: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x256f5af: movups XMMWORD PTR [rsp+0x48],xmm1
    0x256f5b4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256f5b9: lea    rdi,[rsp+0x48]
    0x256f5be: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256f5c3: lea    rdi,[rsp+0x30]
    0x256f5c8: call   1e493c0 <std::__1::shared_ptr<GameEffects::Collections::PlayerUnitCombatResults>::~shared_ptr()@plt>
    0x256f5cd: mov    rdi,QWORD PTR [rsp+0x10]
    0x256f5d2: test   rdi,rdi
    0x256f5d5: je     256f643
    0x256f5d7: mov    rax,QWORD PTR [rdi]
    0x256f5da: mov    rsi,r15
    0x256f5dd: call   QWORD PTR [rax]
    0x256f5df: test   al,al
    0x256f5e1: je     256f643
    0x256f5e3: mov    rax,QWORD PTR [rsp+0x10]
    0x256f5e8: mov    QWORD PTR [rsp+0x20],rax
    0x256f5ed: mov    rax,QWORD PTR [rsp+0x18]
    0x256f5f2: mov    QWORD PTR [rsp+0x28],rax
    0x256f5f7: test   rax,rax
    0x256f5fa: je     256f605
    0x256f5fc: lock add QWORD PTR [rax+0x8],0x1
    0x256f605: mov    rdi,QWORD PTR [r15+0x8]
    0x256f609: mov    rax,QWORD PTR [rdi]
    0x256f60c: call   QWORD PTR [rax+0x28]
    0x256f60f: lea    rsi,[rsp+0x20]
    0x256f614: mov    rdi,r14
    0x256f617: mov    edx,eax
    0x256f619: call   1f92340 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x256f61e: lea    rdi,[rsp+0x20]
    0x256f623: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256f628: mov    rax,QWORD PTR [rsp+0x10]
    0x256f62d: mov    QWORD PTR [rbx],rax
    0x256f630: mov    rax,QWORD PTR [rsp+0x18]
    0x256f635: mov    QWORD PTR [rbx+0x8],rax
    0x256f639: xorps  xmm0,xmm0
    0x256f63c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256f641: jmp    256f649
    0x256f643: xorps  xmm0,xmm0
    0x256f646: movups XMMWORD PTR [rbx],xmm0
    0x256f649: lea    rdi,[rsp+0x8]
    0x256f64e: call   1ef02e0 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults>::~Allocator()@plt>
    0x256f653: lea    rdi,[rsp+0x10]
    0x256f658: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256f65d: mov    rax,rbx
    0x256f660: add    rsp,0x58
    0x256f664: pop    rbx
    0x256f665: pop    r12
    0x256f667: pop    r14
    0x256f669: pop    r15
    0x256f66b: ret
    0x256f66c: mov    rbx,rax
    0x256f66f: lea    rdi,[rsp+0x20]
    0x256f674: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256f679: jmp    256f680
    0x256f67b: jmp    256f67d
    0x256f67d: mov    rbx,rax
    0x256f680: lea    rdi,[rsp+0x8]
    0x256f685: call   1ef02e0 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnitCombatResults>::~Allocator()@plt>
    0x256f68a: lea    rdi,[rsp+0x10]
    0x256f68f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256f694: mov    rdi,rbx
    0x256f697: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x256f520";
}
// XP2 pending 0x256f6a0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x256f6a0: push   rbp
    0x256f6a1: push   r15
    0x256f6a3: push   r14
    0x256f6a5: push   r12
    0x256f6a7: push   rbx
    0x256f6a8: sub    rsp,0x10
    0x256f6ac: mov    r12d,edx
    0x256f6af: mov    r14,rdi
    0x256f6b2: mov    rbx,QWORD PTR [rsi+0x10]
    0x256f6b6: mov    rbp,QWORD PTR [rsi+0x18]
    0x256f6ba: cmp    rbx,rbp
    0x256f6bd: je     256f6fa
    0x256f6bf: sub    rbp,rbx
    0x256f6c2: add    rbx,0x8
    0x256f6c6: mov    r15,rsp
    0x256f6c9: nop    DWORD PTR [rax+0x0]
    0x256f6d0: cmp    DWORD PTR [rbx-0x8],r12d
    0x256f6d4: jne    256f6f0
    0x256f6d6: mov    rdi,r15
    0x256f6d9: mov    rsi,rbx
    0x256f6dc: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x256f6e1: cmp    QWORD PTR [rsp],0x0
    0x256f6e6: jne    256f703
    0x256f6e8: mov    rdi,r15
    0x256f6eb: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256f6f0: add    rbx,0x18
    0x256f6f4: add    rbp,0xffffffffffffffe8
    0x256f6f8: jne    256f6d0
    0x256f6fa: xorps  xmm0,xmm0
    0x256f6fd: movups XMMWORD PTR [r14],xmm0
    0x256f701: jmp    256f722
    0x256f703: mov    rax,QWORD PTR [rsp]
    0x256f707: mov    QWORD PTR [r14],rax
    0x256f70a: mov    rax,QWORD PTR [rsp+0x8]
    0x256f70f: mov    QWORD PTR [r14+0x8],rax
    0x256f713: xorps  xmm0,xmm0
    0x256f716: movaps XMMWORD PTR [rsp],xmm0
    0x256f71a: mov    rdi,rsp
    0x256f71d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256f722: mov    rax,r14
    0x256f725: add    rsp,0x10
    0x256f729: pop    rbx
    0x256f72a: pop    r12
    0x256f72c: pop    r14
    0x256f72e: pop    r15
    0x256f730: pop    rbp
    0x256f731: ret
    */
    throw "TODO: reconstruct 0x256f6a0";
}
// XP2 pending 0x256f780
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnitCombatResults>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x256f780: sub    rsp,0x18
    0x256f784: mov    DWORD PTR [rsp+0x4],edx
    0x256f788: mov    rax,rsi
    0x256f78b: mov    rcx,QWORD PTR [rdi+0x10]
    0x256f78f: mov    rdx,QWORD PTR [rdi+0x18]
    0x256f793: cmp    rcx,rdx
    0x256f796: je     256f7bc
    0x256f798: nop    DWORD PTR [rax+rax*1+0x0]
    0x256f7a0: mov    rsi,QWORD PTR [rcx+0x10]
    0x256f7a4: test   rsi,rsi
    0x256f7a7: je     256f7f7
    0x256f7a9: mov    rsi,QWORD PTR [rsi+0x8]
    0x256f7ad: cmp    rsi,0xffffffffffffffff
    0x256f7b1: je     256f7f7
    0x256f7b3: add    rcx,0x18
    0x256f7b7: cmp    rdx,rcx
    0x256f7ba: jne    256f7a0
    0x256f7bc: mov    rcx,QWORD PTR [rdi+0x18]
    0x256f7c0: cmp    rcx,QWORD PTR [rdi+0x20]
    0x256f7c4: jae    256f84a
    0x256f7ca: mov    edx,DWORD PTR [rsp+0x4]
    0x256f7ce: mov    DWORD PTR [rcx],edx
    0x256f7d0: mov    rdx,QWORD PTR [rax]
    0x256f7d3: mov    QWORD PTR [rcx+0x8],rdx
    0x256f7d7: mov    rax,QWORD PTR [rax+0x8]
    0x256f7db: mov    QWORD PTR [rcx+0x10],rax
    0x256f7df: test   rax,rax
    0x256f7e2: je     256f7ed
    0x256f7e4: lock add QWORD PTR [rax+0x10],0x1
    0x256f7ed: add    QWORD PTR [rdi+0x18],0x18
    0x256f7f2: add    rsp,0x18
    0x256f7f6: ret
    0x256f7f7: mov    edx,DWORD PTR [rsp+0x4]
    0x256f7fb: mov    DWORD PTR [rcx],edx
    0x256f7fd: mov    rdx,QWORD PTR [rax]
    0x256f800: mov    QWORD PTR [rsp+0x8],rdx
    0x256f805: mov    rax,QWORD PTR [rax+0x8]
    0x256f809: mov    QWORD PTR [rsp+0x10],rax
    0x256f80e: test   rax,rax
    0x256f811: je     256f81c
    0x256f813: lock add QWORD PTR [rax+0x10],0x1
    0x256f81c: mov    rax,QWORD PTR [rcx+0x8]
    0x256f820: mov    QWORD PTR [rsp+0x8],rax
    0x256f825: mov    QWORD PTR [rcx+0x8],rdx
    0x256f829: mov    rax,QWORD PTR [rsp+0x10]
    0x256f82e: mov    rdx,QWORD PTR [rcx+0x10]
    0x256f832: mov    QWORD PTR [rsp+0x10],rdx
    0x256f837: mov    QWORD PTR [rcx+0x10],rax
    0x256f83b: lea    rdi,[rsp+0x8]
    0x256f840: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x256f845: add    rsp,0x18
    0x256f849: ret
    0x256f84a: add    rdi,0x10
    0x256f84e: lea    rsi,[rsp+0x4]
    0x256f853: mov    rdx,rax
    0x256f856: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x256f85b: add    rsp,0x18
    0x256f85f: ret
    */
    throw "TODO: reconstruct 0x256f780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits>
// XP2 pending 0x24641b0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits>::CollectionFactory() {
    /* XP2 assembly
    0x24641b0: push   r14
    0x24641b2: push   rbx
    0x24641b3: push   rax
    0x24641b4: mov    rbx,rdi
    0x24641b7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x24641bc: mov    rax,QWORD PTR [rip+0x16ba355]        # 3b1e518 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits>+0xab560>
    0x24641c3: add    rax,0x10
    0x24641c7: mov    QWORD PTR [rbx],rax
    0x24641ca: lea    rdi,[rip+0x9afc27]        # 2e13df8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2348>
    0x24641d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24641d6: mov    DWORD PTR [rbx+0x8],eax
    0x24641d9: xorps  xmm0,xmm0
    0x24641dc: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24641e0: mov    QWORD PTR [rbx+0x20],0x0
    0x24641e8: add    rsp,0x8
    0x24641ec: pop    rbx
    0x24641ed: pop    r14
    0x24641ef: ret
    0x24641f0: mov    r14,rax
    0x24641f3: mov    rdi,rbx
    0x24641f6: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x24641fb: mov    rdi,r14
    0x24641fe: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24641b0";
}
// XP2 pending 0x24642e0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits>::~CollectionFactory() {
    /* XP2 assembly
    0x24642e0: push   rbx
    0x24642e1: mov    rbx,rdi
    0x24642e4: mov    rax,QWORD PTR [rip+0x16ba22d]        # 3b1e518 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits>+0xab560>
    0x24642eb: add    rax,0x10
    0x24642ef: mov    QWORD PTR [rbx],rax
    0x24642f2: lea    rdi,[rbx+0x10]
    0x24642f6: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x24642fb: mov    rdi,rbx
    0x24642fe: pop    rbx
    0x24642ff: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x24642e0";
}
// XP2 pending 0x2464310
GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits>::~CollectionFactory() {
    /* XP2 assembly
    0x2464310: push   rbx
    0x2464311: mov    rbx,rdi
    0x2464314: call   1e34550 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits>::~CollectionFactory()@plt>
    0x2464319: mov    rdi,rbx
    0x246431c: pop    rbx
    0x246431d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2464310";
}
// XP2 pending 0x2464330
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits>::GetTypeId() const {
    /* XP2 assembly
    0x2464330: mov    eax,DWORD PTR [rdi+0x8]
    0x2464333: ret
    */
    throw "TODO: reconstruct 0x2464330";
}
// XP2 pending 0x2464340
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits>::GetTypeName() const {
    /* XP2 assembly
    0x2464340: lea    rax,[rip+0x9afab1]        # 2e13df8 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2348>
    0x2464347: ret
    */
    throw "TODO: reconstruct 0x2464340";
}
// XP2 pending 0x2464350
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2464350: ret
    */
    throw "TODO: reconstruct 0x2464350";
}
// XP2 pending 0x2464360
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2464360: push   r15
    0x2464362: push   r14
    0x2464364: push   r12
    0x2464366: push   rbx
    0x2464367: sub    rsp,0x58
    0x246436b: mov    r15,rdx
    0x246436e: mov    r14,rsi
    0x2464371: mov    rbx,rdi
    0x2464374: mov    rdi,QWORD PTR [r15+0x8]
    0x2464378: test   rdi,rdi
    0x246437b: je     24643b8
    0x246437d: mov    rax,QWORD PTR [rdi]
    0x2464380: call   QWORD PTR [rax+0x28]
    0x2464383: lea    rdi,[rsp+0x10]
    0x2464388: mov    rsi,r14
    0x246438b: mov    edx,eax
    0x246438d: call   1e639d0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits>::GetExistingCollection(int) const@plt>
    0x2464392: cmp    QWORD PTR [rsp+0x10],0x0
    0x2464398: je     24643c3
    0x246439a: mov    rax,QWORD PTR [rsp+0x10]
    0x246439f: mov    QWORD PTR [rbx],rax
    0x24643a2: mov    rax,QWORD PTR [rsp+0x18]
    0x24643a7: mov    QWORD PTR [rbx+0x8],rax
    0x24643ab: xorps  xmm0,xmm0
    0x24643ae: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24643b3: jmp    2464493
    0x24643b8: xorps  xmm0,xmm0
    0x24643bb: movups XMMWORD PTR [rbx],xmm0
    0x24643be: jmp    246449d
    0x24643c3: lea    r12,[rsp+0x8]
    0x24643c8: mov    rdi,r12
    0x24643cb: call   1f4ada0 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits>::Allocator()@plt>
    0x24643d0: lea    rdi,[rsp+0x30]
    0x24643d5: mov    rsi,r12
    0x24643d8: call   1ea3dd0 <std::__1::shared_ptr<GameEffects::Collections::PlayerUnits> std::__1::shared_ptr<GameEffects::Collections::PlayerUnits>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits>>(GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits> const&)@plt>
    0x24643dd: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x24643e2: xorps  xmm1,xmm1
    0x24643e5: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x24643ea: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x24643ef: movups XMMWORD PTR [rsp+0x48],xmm1
    0x24643f4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24643f9: lea    rdi,[rsp+0x48]
    0x24643fe: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2464403: lea    rdi,[rsp+0x30]
    0x2464408: call   1faead0 <std::__1::shared_ptr<GameEffects::Collections::PlayerUnits>::~shared_ptr()@plt>
    0x246440d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2464412: test   rdi,rdi
    0x2464415: je     2464483
    0x2464417: mov    rax,QWORD PTR [rdi]
    0x246441a: mov    rsi,r15
    0x246441d: call   QWORD PTR [rax]
    0x246441f: test   al,al
    0x2464421: je     2464483
    0x2464423: mov    rax,QWORD PTR [rsp+0x10]
    0x2464428: mov    QWORD PTR [rsp+0x20],rax
    0x246442d: mov    rax,QWORD PTR [rsp+0x18]
    0x2464432: mov    QWORD PTR [rsp+0x28],rax
    0x2464437: test   rax,rax
    0x246443a: je     2464445
    0x246443c: lock add QWORD PTR [rax+0x8],0x1
    0x2464445: mov    rdi,QWORD PTR [r15+0x8]
    0x2464449: mov    rax,QWORD PTR [rdi]
    0x246444c: call   QWORD PTR [rax+0x28]
    0x246444f: lea    rsi,[rsp+0x20]
    0x2464454: mov    rdi,r14
    0x2464457: mov    edx,eax
    0x2464459: call   1e8f8a0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x246445e: lea    rdi,[rsp+0x20]
    0x2464463: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2464468: mov    rax,QWORD PTR [rsp+0x10]
    0x246446d: mov    QWORD PTR [rbx],rax
    0x2464470: mov    rax,QWORD PTR [rsp+0x18]
    0x2464475: mov    QWORD PTR [rbx+0x8],rax
    0x2464479: xorps  xmm0,xmm0
    0x246447c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2464481: jmp    2464489
    0x2464483: xorps  xmm0,xmm0
    0x2464486: movups XMMWORD PTR [rbx],xmm0
    0x2464489: lea    rdi,[rsp+0x8]
    0x246448e: call   1ec1a60 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits>::~Allocator()@plt>
    0x2464493: lea    rdi,[rsp+0x10]
    0x2464498: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x246449d: mov    rax,rbx
    0x24644a0: add    rsp,0x58
    0x24644a4: pop    rbx
    0x24644a5: pop    r12
    0x24644a7: pop    r14
    0x24644a9: pop    r15
    0x24644ab: ret
    0x24644ac: mov    rbx,rax
    0x24644af: lea    rdi,[rsp+0x20]
    0x24644b4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24644b9: jmp    24644c0
    0x24644bb: jmp    24644bd
    0x24644bd: mov    rbx,rax
    0x24644c0: lea    rdi,[rsp+0x8]
    0x24644c5: call   1ec1a60 <GameEffects::Memory::Allocator<GameEffects::Collections::PlayerUnits>::~Allocator()@plt>
    0x24644ca: lea    rdi,[rsp+0x10]
    0x24644cf: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24644d4: mov    rdi,rbx
    0x24644d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2464360";
}
// XP2 pending 0x24644e0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x24644e0: push   rbp
    0x24644e1: push   r15
    0x24644e3: push   r14
    0x24644e5: push   r12
    0x24644e7: push   rbx
    0x24644e8: sub    rsp,0x10
    0x24644ec: mov    r12d,edx
    0x24644ef: mov    r14,rdi
    0x24644f2: mov    rbx,QWORD PTR [rsi+0x10]
    0x24644f6: mov    rbp,QWORD PTR [rsi+0x18]
    0x24644fa: cmp    rbx,rbp
    0x24644fd: je     246453a
    0x24644ff: sub    rbp,rbx
    0x2464502: add    rbx,0x8
    0x2464506: mov    r15,rsp
    0x2464509: nop    DWORD PTR [rax+0x0]
    0x2464510: cmp    DWORD PTR [rbx-0x8],r12d
    0x2464514: jne    2464530
    0x2464516: mov    rdi,r15
    0x2464519: mov    rsi,rbx
    0x246451c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2464521: cmp    QWORD PTR [rsp],0x0
    0x2464526: jne    2464543
    0x2464528: mov    rdi,r15
    0x246452b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2464530: add    rbx,0x18
    0x2464534: add    rbp,0xffffffffffffffe8
    0x2464538: jne    2464510
    0x246453a: xorps  xmm0,xmm0
    0x246453d: movups XMMWORD PTR [r14],xmm0
    0x2464541: jmp    2464562
    0x2464543: mov    rax,QWORD PTR [rsp]
    0x2464547: mov    QWORD PTR [r14],rax
    0x246454a: mov    rax,QWORD PTR [rsp+0x8]
    0x246454f: mov    QWORD PTR [r14+0x8],rax
    0x2464553: xorps  xmm0,xmm0
    0x2464556: movaps XMMWORD PTR [rsp],xmm0
    0x246455a: mov    rdi,rsp
    0x246455d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2464562: mov    rax,r14
    0x2464565: add    rsp,0x10
    0x2464569: pop    rbx
    0x246456a: pop    r12
    0x246456c: pop    r14
    0x246456e: pop    r15
    0x2464570: pop    rbp
    0x2464571: ret
    */
    throw "TODO: reconstruct 0x24644e0";
}
// XP2 pending 0x24645c0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::PlayerUnits>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x24645c0: sub    rsp,0x18
    0x24645c4: mov    DWORD PTR [rsp+0x4],edx
    0x24645c8: mov    rax,rsi
    0x24645cb: mov    rcx,QWORD PTR [rdi+0x10]
    0x24645cf: mov    rdx,QWORD PTR [rdi+0x18]
    0x24645d3: cmp    rcx,rdx
    0x24645d6: je     24645fc
    0x24645d8: nop    DWORD PTR [rax+rax*1+0x0]
    0x24645e0: mov    rsi,QWORD PTR [rcx+0x10]
    0x24645e4: test   rsi,rsi
    0x24645e7: je     2464637
    0x24645e9: mov    rsi,QWORD PTR [rsi+0x8]
    0x24645ed: cmp    rsi,0xffffffffffffffff
    0x24645f1: je     2464637
    0x24645f3: add    rcx,0x18
    0x24645f7: cmp    rdx,rcx
    0x24645fa: jne    24645e0
    0x24645fc: mov    rcx,QWORD PTR [rdi+0x18]
    0x2464600: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2464604: jae    246468a
    0x246460a: mov    edx,DWORD PTR [rsp+0x4]
    0x246460e: mov    DWORD PTR [rcx],edx
    0x2464610: mov    rdx,QWORD PTR [rax]
    0x2464613: mov    QWORD PTR [rcx+0x8],rdx
    0x2464617: mov    rax,QWORD PTR [rax+0x8]
    0x246461b: mov    QWORD PTR [rcx+0x10],rax
    0x246461f: test   rax,rax
    0x2464622: je     246462d
    0x2464624: lock add QWORD PTR [rax+0x10],0x1
    0x246462d: add    QWORD PTR [rdi+0x18],0x18
    0x2464632: add    rsp,0x18
    0x2464636: ret
    0x2464637: mov    edx,DWORD PTR [rsp+0x4]
    0x246463b: mov    DWORD PTR [rcx],edx
    0x246463d: mov    rdx,QWORD PTR [rax]
    0x2464640: mov    QWORD PTR [rsp+0x8],rdx
    0x2464645: mov    rax,QWORD PTR [rax+0x8]
    0x2464649: mov    QWORD PTR [rsp+0x10],rax
    0x246464e: test   rax,rax
    0x2464651: je     246465c
    0x2464653: lock add QWORD PTR [rax+0x10],0x1
    0x246465c: mov    rax,QWORD PTR [rcx+0x8]
    0x2464660: mov    QWORD PTR [rsp+0x8],rax
    0x2464665: mov    QWORD PTR [rcx+0x8],rdx
    0x2464669: mov    rax,QWORD PTR [rsp+0x10]
    0x246466e: mov    rdx,QWORD PTR [rcx+0x10]
    0x2464672: mov    QWORD PTR [rsp+0x10],rdx
    0x2464677: mov    QWORD PTR [rcx+0x10],rax
    0x246467b: lea    rdi,[rsp+0x8]
    0x2464680: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2464685: add    rsp,0x18
    0x2464689: ret
    0x246468a: add    rdi,0x10
    0x246468e: lea    rsi,[rsp+0x4]
    0x2464693: mov    rdx,rax
    0x2464696: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x246469b: add    rsp,0x18
    0x246469f: ret
    */
    throw "TODO: reconstruct 0x24645c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields>
// XP2 pending 0x2464a80
GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields>::CollectionFactory() {
    /* XP2 assembly
    0x2464a80: push   r14
    0x2464a82: push   rbx
    0x2464a83: push   rax
    0x2464a84: mov    rbx,rdi
    0x2464a87: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x2464a8c: mov    rax,QWORD PTR [rip+0x16b2af5]        # 3b17588 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields>+0xa4520>
    0x2464a93: add    rax,0x10
    0x2464a97: mov    QWORD PTR [rbx],rax
    0x2464a9a: lea    rdi,[rip+0x9af36f]        # 2e13e10 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2360>
    0x2464aa1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2464aa6: mov    DWORD PTR [rbx+0x8],eax
    0x2464aa9: xorps  xmm0,xmm0
    0x2464aac: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2464ab0: mov    QWORD PTR [rbx+0x20],0x0
    0x2464ab8: add    rsp,0x8
    0x2464abc: pop    rbx
    0x2464abd: pop    r14
    0x2464abf: ret
    0x2464ac0: mov    r14,rax
    0x2464ac3: mov    rdi,rbx
    0x2464ac6: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x2464acb: mov    rdi,r14
    0x2464ace: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2464a80";
}
// XP2 pending 0x2464bb0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields>::~CollectionFactory() {
    /* XP2 assembly
    0x2464bb0: push   rbx
    0x2464bb1: mov    rbx,rdi
    0x2464bb4: mov    rax,QWORD PTR [rip+0x16b29cd]        # 3b17588 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields>+0xa4520>
    0x2464bbb: add    rax,0x10
    0x2464bbf: mov    QWORD PTR [rbx],rax
    0x2464bc2: lea    rdi,[rbx+0x10]
    0x2464bc6: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x2464bcb: mov    rdi,rbx
    0x2464bce: pop    rbx
    0x2464bcf: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2464bb0";
}
// XP2 pending 0x2464be0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields>::~CollectionFactory() {
    /* XP2 assembly
    0x2464be0: push   rbx
    0x2464be1: mov    rbx,rdi
    0x2464be4: call   1e53bf0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields>::~CollectionFactory()@plt>
    0x2464be9: mov    rdi,rbx
    0x2464bec: pop    rbx
    0x2464bed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2464be0";
}
// XP2 pending 0x2464c00
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields>::GetTypeId() const {
    /* XP2 assembly
    0x2464c00: mov    eax,DWORD PTR [rdi+0x8]
    0x2464c03: ret
    */
    throw "TODO: reconstruct 0x2464c00";
}
// XP2 pending 0x2464c10
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields>::GetTypeName() const {
    /* XP2 assembly
    0x2464c10: lea    rax,[rip+0x9af1f9]        # 2e13e10 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2360>
    0x2464c17: ret
    */
    throw "TODO: reconstruct 0x2464c10";
}
// XP2 pending 0x2464c20
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2464c20: ret
    */
    throw "TODO: reconstruct 0x2464c20";
}
// XP2 pending 0x2464c30
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2464c30: push   r15
    0x2464c32: push   r14
    0x2464c34: push   r12
    0x2464c36: push   rbx
    0x2464c37: sub    rsp,0x58
    0x2464c3b: mov    r15,rdx
    0x2464c3e: mov    r14,rsi
    0x2464c41: mov    rbx,rdi
    0x2464c44: mov    rdi,QWORD PTR [r15+0x8]
    0x2464c48: test   rdi,rdi
    0x2464c4b: je     2464c88
    0x2464c4d: mov    rax,QWORD PTR [rdi]
    0x2464c50: call   QWORD PTR [rax+0x28]
    0x2464c53: lea    rdi,[rsp+0x10]
    0x2464c58: mov    rsi,r14
    0x2464c5b: mov    edx,eax
    0x2464c5d: call   1f3c450 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields>::GetExistingCollection(int) const@plt>
    0x2464c62: cmp    QWORD PTR [rsp+0x10],0x0
    0x2464c68: je     2464c93
    0x2464c6a: mov    rax,QWORD PTR [rsp+0x10]
    0x2464c6f: mov    QWORD PTR [rbx],rax
    0x2464c72: mov    rax,QWORD PTR [rsp+0x18]
    0x2464c77: mov    QWORD PTR [rbx+0x8],rax
    0x2464c7b: xorps  xmm0,xmm0
    0x2464c7e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2464c83: jmp    2464d63
    0x2464c88: xorps  xmm0,xmm0
    0x2464c8b: movups XMMWORD PTR [rbx],xmm0
    0x2464c8e: jmp    2464d6d
    0x2464c93: lea    r12,[rsp+0x8]
    0x2464c98: mov    rdi,r12
    0x2464c9b: call   1f36af0 <GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields>::Allocator()@plt>
    0x2464ca0: lea    rdi,[rsp+0x30]
    0x2464ca5: mov    rsi,r12
    0x2464ca8: call   1ef4d40 <std::__1::shared_ptr<GameEffects::Collections::SinglePlotYields> std::__1::shared_ptr<GameEffects::Collections::SinglePlotYields>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields>>(GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields> const&)@plt>
    0x2464cad: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2464cb2: xorps  xmm1,xmm1
    0x2464cb5: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x2464cba: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x2464cbf: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2464cc4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2464cc9: lea    rdi,[rsp+0x48]
    0x2464cce: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2464cd3: lea    rdi,[rsp+0x30]
    0x2464cd8: call   1e39d00 <std::__1::shared_ptr<GameEffects::Collections::SinglePlotYields>::~shared_ptr()@plt>
    0x2464cdd: mov    rdi,QWORD PTR [rsp+0x10]
    0x2464ce2: test   rdi,rdi
    0x2464ce5: je     2464d53
    0x2464ce7: mov    rax,QWORD PTR [rdi]
    0x2464cea: mov    rsi,r15
    0x2464ced: call   QWORD PTR [rax]
    0x2464cef: test   al,al
    0x2464cf1: je     2464d53
    0x2464cf3: mov    rax,QWORD PTR [rsp+0x10]
    0x2464cf8: mov    QWORD PTR [rsp+0x20],rax
    0x2464cfd: mov    rax,QWORD PTR [rsp+0x18]
    0x2464d02: mov    QWORD PTR [rsp+0x28],rax
    0x2464d07: test   rax,rax
    0x2464d0a: je     2464d15
    0x2464d0c: lock add QWORD PTR [rax+0x8],0x1
    0x2464d15: mov    rdi,QWORD PTR [r15+0x8]
    0x2464d19: mov    rax,QWORD PTR [rdi]
    0x2464d1c: call   QWORD PTR [rax+0x28]
    0x2464d1f: lea    rsi,[rsp+0x20]
    0x2464d24: mov    rdi,r14
    0x2464d27: mov    edx,eax
    0x2464d29: call   1eaf820 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x2464d2e: lea    rdi,[rsp+0x20]
    0x2464d33: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2464d38: mov    rax,QWORD PTR [rsp+0x10]
    0x2464d3d: mov    QWORD PTR [rbx],rax
    0x2464d40: mov    rax,QWORD PTR [rsp+0x18]
    0x2464d45: mov    QWORD PTR [rbx+0x8],rax
    0x2464d49: xorps  xmm0,xmm0
    0x2464d4c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2464d51: jmp    2464d59
    0x2464d53: xorps  xmm0,xmm0
    0x2464d56: movups XMMWORD PTR [rbx],xmm0
    0x2464d59: lea    rdi,[rsp+0x8]
    0x2464d5e: call   1eb3fd0 <GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields>::~Allocator()@plt>
    0x2464d63: lea    rdi,[rsp+0x10]
    0x2464d68: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2464d6d: mov    rax,rbx
    0x2464d70: add    rsp,0x58
    0x2464d74: pop    rbx
    0x2464d75: pop    r12
    0x2464d77: pop    r14
    0x2464d79: pop    r15
    0x2464d7b: ret
    0x2464d7c: mov    rbx,rax
    0x2464d7f: lea    rdi,[rsp+0x20]
    0x2464d84: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2464d89: jmp    2464d90
    0x2464d8b: jmp    2464d8d
    0x2464d8d: mov    rbx,rax
    0x2464d90: lea    rdi,[rsp+0x8]
    0x2464d95: call   1eb3fd0 <GameEffects::Memory::Allocator<GameEffects::Collections::SinglePlotYields>::~Allocator()@plt>
    0x2464d9a: lea    rdi,[rsp+0x10]
    0x2464d9f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2464da4: mov    rdi,rbx
    0x2464da7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2464c30";
}
// XP2 pending 0x2464db0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2464db0: push   rbp
    0x2464db1: push   r15
    0x2464db3: push   r14
    0x2464db5: push   r12
    0x2464db7: push   rbx
    0x2464db8: sub    rsp,0x10
    0x2464dbc: mov    r12d,edx
    0x2464dbf: mov    r14,rdi
    0x2464dc2: mov    rbx,QWORD PTR [rsi+0x10]
    0x2464dc6: mov    rbp,QWORD PTR [rsi+0x18]
    0x2464dca: cmp    rbx,rbp
    0x2464dcd: je     2464e0a
    0x2464dcf: sub    rbp,rbx
    0x2464dd2: add    rbx,0x8
    0x2464dd6: mov    r15,rsp
    0x2464dd9: nop    DWORD PTR [rax+0x0]
    0x2464de0: cmp    DWORD PTR [rbx-0x8],r12d
    0x2464de4: jne    2464e00
    0x2464de6: mov    rdi,r15
    0x2464de9: mov    rsi,rbx
    0x2464dec: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2464df1: cmp    QWORD PTR [rsp],0x0
    0x2464df6: jne    2464e13
    0x2464df8: mov    rdi,r15
    0x2464dfb: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2464e00: add    rbx,0x18
    0x2464e04: add    rbp,0xffffffffffffffe8
    0x2464e08: jne    2464de0
    0x2464e0a: xorps  xmm0,xmm0
    0x2464e0d: movups XMMWORD PTR [r14],xmm0
    0x2464e11: jmp    2464e32
    0x2464e13: mov    rax,QWORD PTR [rsp]
    0x2464e17: mov    QWORD PTR [r14],rax
    0x2464e1a: mov    rax,QWORD PTR [rsp+0x8]
    0x2464e1f: mov    QWORD PTR [r14+0x8],rax
    0x2464e23: xorps  xmm0,xmm0
    0x2464e26: movaps XMMWORD PTR [rsp],xmm0
    0x2464e2a: mov    rdi,rsp
    0x2464e2d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2464e32: mov    rax,r14
    0x2464e35: add    rsp,0x10
    0x2464e39: pop    rbx
    0x2464e3a: pop    r12
    0x2464e3c: pop    r14
    0x2464e3e: pop    r15
    0x2464e40: pop    rbp
    0x2464e41: ret
    */
    throw "TODO: reconstruct 0x2464db0";
}
// XP2 pending 0x2464e90
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2464e90: sub    rsp,0x18
    0x2464e94: mov    DWORD PTR [rsp+0x4],edx
    0x2464e98: mov    rax,rsi
    0x2464e9b: mov    rcx,QWORD PTR [rdi+0x10]
    0x2464e9f: mov    rdx,QWORD PTR [rdi+0x18]
    0x2464ea3: cmp    rcx,rdx
    0x2464ea6: je     2464ecc
    0x2464ea8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2464eb0: mov    rsi,QWORD PTR [rcx+0x10]
    0x2464eb4: test   rsi,rsi
    0x2464eb7: je     2464f07
    0x2464eb9: mov    rsi,QWORD PTR [rsi+0x8]
    0x2464ebd: cmp    rsi,0xffffffffffffffff
    0x2464ec1: je     2464f07
    0x2464ec3: add    rcx,0x18
    0x2464ec7: cmp    rdx,rcx
    0x2464eca: jne    2464eb0
    0x2464ecc: mov    rcx,QWORD PTR [rdi+0x18]
    0x2464ed0: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2464ed4: jae    2464f5a
    0x2464eda: mov    edx,DWORD PTR [rsp+0x4]
    0x2464ede: mov    DWORD PTR [rcx],edx
    0x2464ee0: mov    rdx,QWORD PTR [rax]
    0x2464ee3: mov    QWORD PTR [rcx+0x8],rdx
    0x2464ee7: mov    rax,QWORD PTR [rax+0x8]
    0x2464eeb: mov    QWORD PTR [rcx+0x10],rax
    0x2464eef: test   rax,rax
    0x2464ef2: je     2464efd
    0x2464ef4: lock add QWORD PTR [rax+0x10],0x1
    0x2464efd: add    QWORD PTR [rdi+0x18],0x18
    0x2464f02: add    rsp,0x18
    0x2464f06: ret
    0x2464f07: mov    edx,DWORD PTR [rsp+0x4]
    0x2464f0b: mov    DWORD PTR [rcx],edx
    0x2464f0d: mov    rdx,QWORD PTR [rax]
    0x2464f10: mov    QWORD PTR [rsp+0x8],rdx
    0x2464f15: mov    rax,QWORD PTR [rax+0x8]
    0x2464f19: mov    QWORD PTR [rsp+0x10],rax
    0x2464f1e: test   rax,rax
    0x2464f21: je     2464f2c
    0x2464f23: lock add QWORD PTR [rax+0x10],0x1
    0x2464f2c: mov    rax,QWORD PTR [rcx+0x8]
    0x2464f30: mov    QWORD PTR [rsp+0x8],rax
    0x2464f35: mov    QWORD PTR [rcx+0x8],rdx
    0x2464f39: mov    rax,QWORD PTR [rsp+0x10]
    0x2464f3e: mov    rdx,QWORD PTR [rcx+0x10]
    0x2464f42: mov    QWORD PTR [rsp+0x10],rdx
    0x2464f47: mov    QWORD PTR [rcx+0x10],rax
    0x2464f4b: lea    rdi,[rsp+0x8]
    0x2464f50: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2464f55: add    rsp,0x18
    0x2464f59: ret
    0x2464f5a: add    rdi,0x10
    0x2464f5e: lea    rsi,[rsp+0x4]
    0x2464f63: mov    rdx,rax
    0x2464f66: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x2464f6b: add    rsp,0x18
    0x2464f6f: ret
    */
    throw "TODO: reconstruct 0x2464e90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities>
// XP2 pending 0x2465350
GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities>::CollectionFactory() {
    /* XP2 assembly
    0x2465350: push   r14
    0x2465352: push   rbx
    0x2465353: push   rax
    0x2465354: mov    rbx,rdi
    0x2465357: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x246535c: mov    rax,QWORD PTR [rip+0x16a456d]        # 3b098d0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities>+0x967b8>
    0x2465363: add    rax,0x10
    0x2465367: mov    QWORD PTR [rbx],rax
    0x246536a: lea    rdi,[rip+0xa31c1b]        # 2e96f8c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x185c>
    0x2465371: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2465376: mov    DWORD PTR [rbx+0x8],eax
    0x2465379: xorps  xmm0,xmm0
    0x246537c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2465380: mov    QWORD PTR [rbx+0x20],0x0
    0x2465388: add    rsp,0x8
    0x246538c: pop    rbx
    0x246538d: pop    r14
    0x246538f: ret
    0x2465390: mov    r14,rax
    0x2465393: mov    rdi,rbx
    0x2465396: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x246539b: mov    rdi,r14
    0x246539e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2465350";
}
// XP2 pending 0x2465480
GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities>::~CollectionFactory() {
    /* XP2 assembly
    0x2465480: push   rbx
    0x2465481: mov    rbx,rdi
    0x2465484: mov    rax,QWORD PTR [rip+0x16a4445]        # 3b098d0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities>+0x967b8>
    0x246548b: add    rax,0x10
    0x246548f: mov    QWORD PTR [rbx],rax
    0x2465492: lea    rdi,[rbx+0x10]
    0x2465496: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x246549b: mov    rdi,rbx
    0x246549e: pop    rbx
    0x246549f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2465480";
}
// XP2 pending 0x24654b0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities>::~CollectionFactory() {
    /* XP2 assembly
    0x24654b0: push   rbx
    0x24654b1: mov    rbx,rdi
    0x24654b4: call   1f6df40 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities>::~CollectionFactory()@plt>
    0x24654b9: mov    rdi,rbx
    0x24654bc: pop    rbx
    0x24654bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24654b0";
}
// XP2 pending 0x24654d0
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities>::GetTypeId() const {
    /* XP2 assembly
    0x24654d0: mov    eax,DWORD PTR [rdi+0x8]
    0x24654d3: ret
    */
    throw "TODO: reconstruct 0x24654d0";
}
// XP2 pending 0x24654e0
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities>::GetTypeName() const {
    /* XP2 assembly
    0x24654e0: lea    rax,[rip+0xa31aa5]        # 2e96f8c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x185c>
    0x24654e7: ret
    */
    throw "TODO: reconstruct 0x24654e0";
}
// XP2 pending 0x24654f0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x24654f0: ret
    */
    throw "TODO: reconstruct 0x24654f0";
}
// XP2 pending 0x2465500
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2465500: push   r15
    0x2465502: push   r14
    0x2465504: push   r12
    0x2465506: push   rbx
    0x2465507: sub    rsp,0x58
    0x246550b: mov    r15,rdx
    0x246550e: mov    r14,rsi
    0x2465511: mov    rbx,rdi
    0x2465514: mov    rdi,QWORD PTR [r15+0x8]
    0x2465518: test   rdi,rdi
    0x246551b: je     2465558
    0x246551d: mov    rax,QWORD PTR [rdi]
    0x2465520: call   QWORD PTR [rax+0x28]
    0x2465523: lea    rdi,[rsp+0x10]
    0x2465528: mov    rsi,r14
    0x246552b: mov    edx,eax
    0x246552d: call   1f067f0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities>::GetExistingCollection(int) const@plt>
    0x2465532: cmp    QWORD PTR [rsp+0x10],0x0
    0x2465538: je     2465563
    0x246553a: mov    rax,QWORD PTR [rsp+0x10]
    0x246553f: mov    QWORD PTR [rbx],rax
    0x2465542: mov    rax,QWORD PTR [rsp+0x18]
    0x2465547: mov    QWORD PTR [rbx+0x8],rax
    0x246554b: xorps  xmm0,xmm0
    0x246554e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2465553: jmp    2465633
    0x2465558: xorps  xmm0,xmm0
    0x246555b: movups XMMWORD PTR [rbx],xmm0
    0x246555e: jmp    246563d
    0x2465563: lea    r12,[rsp+0x8]
    0x2465568: mov    rdi,r12
    0x246556b: call   1e25930 <GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities>::Allocator()@plt>
    0x2465570: lea    rdi,[rsp+0x30]
    0x2465575: mov    rsi,r12
    0x2465578: call   1e29300 <std::__1::shared_ptr<GameEffects::Collections::TeamCapitalCities> std::__1::shared_ptr<GameEffects::Collections::TeamCapitalCities>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities>>(GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities> const&)@plt>
    0x246557d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2465582: xorps  xmm1,xmm1
    0x2465585: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x246558a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x246558f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2465594: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2465599: lea    rdi,[rsp+0x48]
    0x246559e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24655a3: lea    rdi,[rsp+0x30]
    0x24655a8: call   1ee9e80 <std::__1::shared_ptr<GameEffects::Collections::TeamCapitalCities>::~shared_ptr()@plt>
    0x24655ad: mov    rdi,QWORD PTR [rsp+0x10]
    0x24655b2: test   rdi,rdi
    0x24655b5: je     2465623
    0x24655b7: mov    rax,QWORD PTR [rdi]
    0x24655ba: mov    rsi,r15
    0x24655bd: call   QWORD PTR [rax]
    0x24655bf: test   al,al
    0x24655c1: je     2465623
    0x24655c3: mov    rax,QWORD PTR [rsp+0x10]
    0x24655c8: mov    QWORD PTR [rsp+0x20],rax
    0x24655cd: mov    rax,QWORD PTR [rsp+0x18]
    0x24655d2: mov    QWORD PTR [rsp+0x28],rax
    0x24655d7: test   rax,rax
    0x24655da: je     24655e5
    0x24655dc: lock add QWORD PTR [rax+0x8],0x1
    0x24655e5: mov    rdi,QWORD PTR [r15+0x8]
    0x24655e9: mov    rax,QWORD PTR [rdi]
    0x24655ec: call   QWORD PTR [rax+0x28]
    0x24655ef: lea    rsi,[rsp+0x20]
    0x24655f4: mov    rdi,r14
    0x24655f7: mov    edx,eax
    0x24655f9: call   1f21340 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x24655fe: lea    rdi,[rsp+0x20]
    0x2465603: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2465608: mov    rax,QWORD PTR [rsp+0x10]
    0x246560d: mov    QWORD PTR [rbx],rax
    0x2465610: mov    rax,QWORD PTR [rsp+0x18]
    0x2465615: mov    QWORD PTR [rbx+0x8],rax
    0x2465619: xorps  xmm0,xmm0
    0x246561c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2465621: jmp    2465629
    0x2465623: xorps  xmm0,xmm0
    0x2465626: movups XMMWORD PTR [rbx],xmm0
    0x2465629: lea    rdi,[rsp+0x8]
    0x246562e: call   1efc240 <GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities>::~Allocator()@plt>
    0x2465633: lea    rdi,[rsp+0x10]
    0x2465638: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x246563d: mov    rax,rbx
    0x2465640: add    rsp,0x58
    0x2465644: pop    rbx
    0x2465645: pop    r12
    0x2465647: pop    r14
    0x2465649: pop    r15
    0x246564b: ret
    0x246564c: mov    rbx,rax
    0x246564f: lea    rdi,[rsp+0x20]
    0x2465654: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2465659: jmp    2465660
    0x246565b: jmp    246565d
    0x246565d: mov    rbx,rax
    0x2465660: lea    rdi,[rsp+0x8]
    0x2465665: call   1efc240 <GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapitalCities>::~Allocator()@plt>
    0x246566a: lea    rdi,[rsp+0x10]
    0x246566f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2465674: mov    rdi,rbx
    0x2465677: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2465500";
}
// XP2 pending 0x2465680
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2465680: push   rbp
    0x2465681: push   r15
    0x2465683: push   r14
    0x2465685: push   r12
    0x2465687: push   rbx
    0x2465688: sub    rsp,0x10
    0x246568c: mov    r12d,edx
    0x246568f: mov    r14,rdi
    0x2465692: mov    rbx,QWORD PTR [rsi+0x10]
    0x2465696: mov    rbp,QWORD PTR [rsi+0x18]
    0x246569a: cmp    rbx,rbp
    0x246569d: je     24656da
    0x246569f: sub    rbp,rbx
    0x24656a2: add    rbx,0x8
    0x24656a6: mov    r15,rsp
    0x24656a9: nop    DWORD PTR [rax+0x0]
    0x24656b0: cmp    DWORD PTR [rbx-0x8],r12d
    0x24656b4: jne    24656d0
    0x24656b6: mov    rdi,r15
    0x24656b9: mov    rsi,rbx
    0x24656bc: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x24656c1: cmp    QWORD PTR [rsp],0x0
    0x24656c6: jne    24656e3
    0x24656c8: mov    rdi,r15
    0x24656cb: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24656d0: add    rbx,0x18
    0x24656d4: add    rbp,0xffffffffffffffe8
    0x24656d8: jne    24656b0
    0x24656da: xorps  xmm0,xmm0
    0x24656dd: movups XMMWORD PTR [r14],xmm0
    0x24656e1: jmp    2465702
    0x24656e3: mov    rax,QWORD PTR [rsp]
    0x24656e7: mov    QWORD PTR [r14],rax
    0x24656ea: mov    rax,QWORD PTR [rsp+0x8]
    0x24656ef: mov    QWORD PTR [r14+0x8],rax
    0x24656f3: xorps  xmm0,xmm0
    0x24656f6: movaps XMMWORD PTR [rsp],xmm0
    0x24656fa: mov    rdi,rsp
    0x24656fd: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2465702: mov    rax,r14
    0x2465705: add    rsp,0x10
    0x2465709: pop    rbx
    0x246570a: pop    r12
    0x246570c: pop    r14
    0x246570e: pop    r15
    0x2465710: pop    rbp
    0x2465711: ret
    */
    throw "TODO: reconstruct 0x2465680";
}
// XP2 pending 0x2465760
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapitalCities>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2465760: sub    rsp,0x18
    0x2465764: mov    DWORD PTR [rsp+0x4],edx
    0x2465768: mov    rax,rsi
    0x246576b: mov    rcx,QWORD PTR [rdi+0x10]
    0x246576f: mov    rdx,QWORD PTR [rdi+0x18]
    0x2465773: cmp    rcx,rdx
    0x2465776: je     246579c
    0x2465778: nop    DWORD PTR [rax+rax*1+0x0]
    0x2465780: mov    rsi,QWORD PTR [rcx+0x10]
    0x2465784: test   rsi,rsi
    0x2465787: je     24657d7
    0x2465789: mov    rsi,QWORD PTR [rsi+0x8]
    0x246578d: cmp    rsi,0xffffffffffffffff
    0x2465791: je     24657d7
    0x2465793: add    rcx,0x18
    0x2465797: cmp    rdx,rcx
    0x246579a: jne    2465780
    0x246579c: mov    rcx,QWORD PTR [rdi+0x18]
    0x24657a0: cmp    rcx,QWORD PTR [rdi+0x20]
    0x24657a4: jae    246582a
    0x24657aa: mov    edx,DWORD PTR [rsp+0x4]
    0x24657ae: mov    DWORD PTR [rcx],edx
    0x24657b0: mov    rdx,QWORD PTR [rax]
    0x24657b3: mov    QWORD PTR [rcx+0x8],rdx
    0x24657b7: mov    rax,QWORD PTR [rax+0x8]
    0x24657bb: mov    QWORD PTR [rcx+0x10],rax
    0x24657bf: test   rax,rax
    0x24657c2: je     24657cd
    0x24657c4: lock add QWORD PTR [rax+0x10],0x1
    0x24657cd: add    QWORD PTR [rdi+0x18],0x18
    0x24657d2: add    rsp,0x18
    0x24657d6: ret
    0x24657d7: mov    edx,DWORD PTR [rsp+0x4]
    0x24657db: mov    DWORD PTR [rcx],edx
    0x24657dd: mov    rdx,QWORD PTR [rax]
    0x24657e0: mov    QWORD PTR [rsp+0x8],rdx
    0x24657e5: mov    rax,QWORD PTR [rax+0x8]
    0x24657e9: mov    QWORD PTR [rsp+0x10],rax
    0x24657ee: test   rax,rax
    0x24657f1: je     24657fc
    0x24657f3: lock add QWORD PTR [rax+0x10],0x1
    0x24657fc: mov    rax,QWORD PTR [rcx+0x8]
    0x2465800: mov    QWORD PTR [rsp+0x8],rax
    0x2465805: mov    QWORD PTR [rcx+0x8],rdx
    0x2465809: mov    rax,QWORD PTR [rsp+0x10]
    0x246580e: mov    rdx,QWORD PTR [rcx+0x10]
    0x2465812: mov    QWORD PTR [rsp+0x10],rdx
    0x2465817: mov    QWORD PTR [rcx+0x10],rax
    0x246581b: lea    rdi,[rsp+0x8]
    0x2465820: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2465825: add    rsp,0x18
    0x2465829: ret
    0x246582a: add    rdi,0x10
    0x246582e: lea    rsi,[rsp+0x4]
    0x2465833: mov    rdx,rax
    0x2465836: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x246583b: add    rsp,0x18
    0x246583f: ret
    */
    throw "TODO: reconstruct 0x2465760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities>
// XP2 pending 0x2465c20
GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities>::CollectionFactory() {
    /* XP2 assembly
    0x2465c20: push   r14
    0x2465c22: push   rbx
    0x2465c23: push   rax
    0x2465c24: mov    rbx,rdi
    0x2465c27: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x2465c2c: mov    rax,QWORD PTR [rip+0x16b979d]        # 3b1f3d0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities>+0xac208>
    0x2465c33: add    rax,0x10
    0x2465c37: mov    QWORD PTR [rbx],rax
    0x2465c3a: lea    rdi,[rip+0xa3136a]        # 2e96fab <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x187b>
    0x2465c41: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2465c46: mov    DWORD PTR [rbx+0x8],eax
    0x2465c49: xorps  xmm0,xmm0
    0x2465c4c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2465c50: mov    QWORD PTR [rbx+0x20],0x0
    0x2465c58: add    rsp,0x8
    0x2465c5c: pop    rbx
    0x2465c5d: pop    r14
    0x2465c5f: ret
    0x2465c60: mov    r14,rax
    0x2465c63: mov    rdi,rbx
    0x2465c66: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x2465c6b: mov    rdi,r14
    0x2465c6e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2465c20";
}
// XP2 pending 0x2465d50
GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities>::~CollectionFactory() {
    /* XP2 assembly
    0x2465d50: push   rbx
    0x2465d51: mov    rbx,rdi
    0x2465d54: mov    rax,QWORD PTR [rip+0x16b9675]        # 3b1f3d0 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities>+0xac208>
    0x2465d5b: add    rax,0x10
    0x2465d5f: mov    QWORD PTR [rbx],rax
    0x2465d62: lea    rdi,[rbx+0x10]
    0x2465d66: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x2465d6b: mov    rdi,rbx
    0x2465d6e: pop    rbx
    0x2465d6f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2465d50";
}
// XP2 pending 0x2465d80
GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities>::~CollectionFactory() {
    /* XP2 assembly
    0x2465d80: push   rbx
    0x2465d81: mov    rbx,rdi
    0x2465d84: call   1fabbe0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities>::~CollectionFactory()@plt>
    0x2465d89: mov    rdi,rbx
    0x2465d8c: pop    rbx
    0x2465d8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2465d80";
}
// XP2 pending 0x2465da0
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities>::GetTypeId() const {
    /* XP2 assembly
    0x2465da0: mov    eax,DWORD PTR [rdi+0x8]
    0x2465da3: ret
    */
    throw "TODO: reconstruct 0x2465da0";
}
// XP2 pending 0x2465db0
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities>::GetTypeName() const {
    /* XP2 assembly
    0x2465db0: lea    rax,[rip+0xa311f4]        # 2e96fab <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x187b>
    0x2465db7: ret
    */
    throw "TODO: reconstruct 0x2465db0";
}
// XP2 pending 0x2465dc0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2465dc0: ret
    */
    throw "TODO: reconstruct 0x2465dc0";
}
// XP2 pending 0x2465dd0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2465dd0: push   r15
    0x2465dd2: push   r14
    0x2465dd4: push   r12
    0x2465dd6: push   rbx
    0x2465dd7: sub    rsp,0x58
    0x2465ddb: mov    r15,rdx
    0x2465dde: mov    r14,rsi
    0x2465de1: mov    rbx,rdi
    0x2465de4: mov    rdi,QWORD PTR [r15+0x8]
    0x2465de8: test   rdi,rdi
    0x2465deb: je     2465e28
    0x2465ded: mov    rax,QWORD PTR [rdi]
    0x2465df0: call   QWORD PTR [rax+0x28]
    0x2465df3: lea    rdi,[rsp+0x10]
    0x2465df8: mov    rsi,r14
    0x2465dfb: mov    edx,eax
    0x2465dfd: call   1e49e40 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities>::GetExistingCollection(int) const@plt>
    0x2465e02: cmp    QWORD PTR [rsp+0x10],0x0
    0x2465e08: je     2465e33
    0x2465e0a: mov    rax,QWORD PTR [rsp+0x10]
    0x2465e0f: mov    QWORD PTR [rbx],rax
    0x2465e12: mov    rax,QWORD PTR [rsp+0x18]
    0x2465e17: mov    QWORD PTR [rbx+0x8],rax
    0x2465e1b: xorps  xmm0,xmm0
    0x2465e1e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2465e23: jmp    2465f03
    0x2465e28: xorps  xmm0,xmm0
    0x2465e2b: movups XMMWORD PTR [rbx],xmm0
    0x2465e2e: jmp    2465f0d
    0x2465e33: lea    r12,[rsp+0x8]
    0x2465e38: mov    rdi,r12
    0x2465e3b: call   1eb9cf0 <GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities>::Allocator()@plt>
    0x2465e40: lea    rdi,[rsp+0x30]
    0x2465e45: mov    rsi,r12
    0x2465e48: call   1f10070 <std::__1::shared_ptr<GameEffects::Collections::TeamCapturedCities> std::__1::shared_ptr<GameEffects::Collections::TeamCapturedCities>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities>>(GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities> const&)@plt>
    0x2465e4d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2465e52: xorps  xmm1,xmm1
    0x2465e55: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x2465e5a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x2465e5f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2465e64: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2465e69: lea    rdi,[rsp+0x48]
    0x2465e6e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2465e73: lea    rdi,[rsp+0x30]
    0x2465e78: call   1ee4820 <std::__1::shared_ptr<GameEffects::Collections::TeamCapturedCities>::~shared_ptr()@plt>
    0x2465e7d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2465e82: test   rdi,rdi
    0x2465e85: je     2465ef3
    0x2465e87: mov    rax,QWORD PTR [rdi]
    0x2465e8a: mov    rsi,r15
    0x2465e8d: call   QWORD PTR [rax]
    0x2465e8f: test   al,al
    0x2465e91: je     2465ef3
    0x2465e93: mov    rax,QWORD PTR [rsp+0x10]
    0x2465e98: mov    QWORD PTR [rsp+0x20],rax
    0x2465e9d: mov    rax,QWORD PTR [rsp+0x18]
    0x2465ea2: mov    QWORD PTR [rsp+0x28],rax
    0x2465ea7: test   rax,rax
    0x2465eaa: je     2465eb5
    0x2465eac: lock add QWORD PTR [rax+0x8],0x1
    0x2465eb5: mov    rdi,QWORD PTR [r15+0x8]
    0x2465eb9: mov    rax,QWORD PTR [rdi]
    0x2465ebc: call   QWORD PTR [rax+0x28]
    0x2465ebf: lea    rsi,[rsp+0x20]
    0x2465ec4: mov    rdi,r14
    0x2465ec7: mov    edx,eax
    0x2465ec9: call   1eb1910 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x2465ece: lea    rdi,[rsp+0x20]
    0x2465ed3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2465ed8: mov    rax,QWORD PTR [rsp+0x10]
    0x2465edd: mov    QWORD PTR [rbx],rax
    0x2465ee0: mov    rax,QWORD PTR [rsp+0x18]
    0x2465ee5: mov    QWORD PTR [rbx+0x8],rax
    0x2465ee9: xorps  xmm0,xmm0
    0x2465eec: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2465ef1: jmp    2465ef9
    0x2465ef3: xorps  xmm0,xmm0
    0x2465ef6: movups XMMWORD PTR [rbx],xmm0
    0x2465ef9: lea    rdi,[rsp+0x8]
    0x2465efe: call   1e62f30 <GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities>::~Allocator()@plt>
    0x2465f03: lea    rdi,[rsp+0x10]
    0x2465f08: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2465f0d: mov    rax,rbx
    0x2465f10: add    rsp,0x58
    0x2465f14: pop    rbx
    0x2465f15: pop    r12
    0x2465f17: pop    r14
    0x2465f19: pop    r15
    0x2465f1b: ret
    0x2465f1c: mov    rbx,rax
    0x2465f1f: lea    rdi,[rsp+0x20]
    0x2465f24: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2465f29: jmp    2465f30
    0x2465f2b: jmp    2465f2d
    0x2465f2d: mov    rbx,rax
    0x2465f30: lea    rdi,[rsp+0x8]
    0x2465f35: call   1e62f30 <GameEffects::Memory::Allocator<GameEffects::Collections::TeamCapturedCities>::~Allocator()@plt>
    0x2465f3a: lea    rdi,[rsp+0x10]
    0x2465f3f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2465f44: mov    rdi,rbx
    0x2465f47: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2465dd0";
}
// XP2 pending 0x2465f50
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2465f50: push   rbp
    0x2465f51: push   r15
    0x2465f53: push   r14
    0x2465f55: push   r12
    0x2465f57: push   rbx
    0x2465f58: sub    rsp,0x10
    0x2465f5c: mov    r12d,edx
    0x2465f5f: mov    r14,rdi
    0x2465f62: mov    rbx,QWORD PTR [rsi+0x10]
    0x2465f66: mov    rbp,QWORD PTR [rsi+0x18]
    0x2465f6a: cmp    rbx,rbp
    0x2465f6d: je     2465faa
    0x2465f6f: sub    rbp,rbx
    0x2465f72: add    rbx,0x8
    0x2465f76: mov    r15,rsp
    0x2465f79: nop    DWORD PTR [rax+0x0]
    0x2465f80: cmp    DWORD PTR [rbx-0x8],r12d
    0x2465f84: jne    2465fa0
    0x2465f86: mov    rdi,r15
    0x2465f89: mov    rsi,rbx
    0x2465f8c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2465f91: cmp    QWORD PTR [rsp],0x0
    0x2465f96: jne    2465fb3
    0x2465f98: mov    rdi,r15
    0x2465f9b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2465fa0: add    rbx,0x18
    0x2465fa4: add    rbp,0xffffffffffffffe8
    0x2465fa8: jne    2465f80
    0x2465faa: xorps  xmm0,xmm0
    0x2465fad: movups XMMWORD PTR [r14],xmm0
    0x2465fb1: jmp    2465fd2
    0x2465fb3: mov    rax,QWORD PTR [rsp]
    0x2465fb7: mov    QWORD PTR [r14],rax
    0x2465fba: mov    rax,QWORD PTR [rsp+0x8]
    0x2465fbf: mov    QWORD PTR [r14+0x8],rax
    0x2465fc3: xorps  xmm0,xmm0
    0x2465fc6: movaps XMMWORD PTR [rsp],xmm0
    0x2465fca: mov    rdi,rsp
    0x2465fcd: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2465fd2: mov    rax,r14
    0x2465fd5: add    rsp,0x10
    0x2465fd9: pop    rbx
    0x2465fda: pop    r12
    0x2465fdc: pop    r14
    0x2465fde: pop    r15
    0x2465fe0: pop    rbp
    0x2465fe1: ret
    */
    throw "TODO: reconstruct 0x2465f50";
}
// XP2 pending 0x2466030
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCapturedCities>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2466030: sub    rsp,0x18
    0x2466034: mov    DWORD PTR [rsp+0x4],edx
    0x2466038: mov    rax,rsi
    0x246603b: mov    rcx,QWORD PTR [rdi+0x10]
    0x246603f: mov    rdx,QWORD PTR [rdi+0x18]
    0x2466043: cmp    rcx,rdx
    0x2466046: je     246606c
    0x2466048: nop    DWORD PTR [rax+rax*1+0x0]
    0x2466050: mov    rsi,QWORD PTR [rcx+0x10]
    0x2466054: test   rsi,rsi
    0x2466057: je     24660a7
    0x2466059: mov    rsi,QWORD PTR [rsi+0x8]
    0x246605d: cmp    rsi,0xffffffffffffffff
    0x2466061: je     24660a7
    0x2466063: add    rcx,0x18
    0x2466067: cmp    rdx,rcx
    0x246606a: jne    2466050
    0x246606c: mov    rcx,QWORD PTR [rdi+0x18]
    0x2466070: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2466074: jae    24660fa
    0x246607a: mov    edx,DWORD PTR [rsp+0x4]
    0x246607e: mov    DWORD PTR [rcx],edx
    0x2466080: mov    rdx,QWORD PTR [rax]
    0x2466083: mov    QWORD PTR [rcx+0x8],rdx
    0x2466087: mov    rax,QWORD PTR [rax+0x8]
    0x246608b: mov    QWORD PTR [rcx+0x10],rax
    0x246608f: test   rax,rax
    0x2466092: je     246609d
    0x2466094: lock add QWORD PTR [rax+0x10],0x1
    0x246609d: add    QWORD PTR [rdi+0x18],0x18
    0x24660a2: add    rsp,0x18
    0x24660a6: ret
    0x24660a7: mov    edx,DWORD PTR [rsp+0x4]
    0x24660ab: mov    DWORD PTR [rcx],edx
    0x24660ad: mov    rdx,QWORD PTR [rax]
    0x24660b0: mov    QWORD PTR [rsp+0x8],rdx
    0x24660b5: mov    rax,QWORD PTR [rax+0x8]
    0x24660b9: mov    QWORD PTR [rsp+0x10],rax
    0x24660be: test   rax,rax
    0x24660c1: je     24660cc
    0x24660c3: lock add QWORD PTR [rax+0x10],0x1
    0x24660cc: mov    rax,QWORD PTR [rcx+0x8]
    0x24660d0: mov    QWORD PTR [rsp+0x8],rax
    0x24660d5: mov    QWORD PTR [rcx+0x8],rdx
    0x24660d9: mov    rax,QWORD PTR [rsp+0x10]
    0x24660de: mov    rdx,QWORD PTR [rcx+0x10]
    0x24660e2: mov    QWORD PTR [rsp+0x10],rdx
    0x24660e7: mov    QWORD PTR [rcx+0x10],rax
    0x24660eb: lea    rdi,[rsp+0x8]
    0x24660f0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x24660f5: add    rsp,0x18
    0x24660f9: ret
    0x24660fa: add    rdi,0x10
    0x24660fe: lea    rsi,[rsp+0x4]
    0x2466103: mov    rdx,rax
    0x2466106: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x246610b: add    rsp,0x18
    0x246610f: ret
    */
    throw "TODO: reconstruct 0x2466030";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities>
// XP2 pending 0x256fd00
GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities>::CollectionFactory() {
    /* XP2 assembly
    0x256fd00: push   r14
    0x256fd02: push   rbx
    0x256fd03: push   rax
    0x256fd04: mov    rbx,rdi
    0x256fd07: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x256fd0c: mov    rax,QWORD PTR [rip+0x159e17d]        # 3b0de90 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities>+0x7ceb8>
    0x256fd13: add    rax,0x10
    0x256fd17: mov    QWORD PTR [rbx],rax
    0x256fd1a: lea    rdi,[rip+0x92dd4a]        # 2e9da6b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x833b>
    0x256fd21: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x256fd26: mov    DWORD PTR [rbx+0x8],eax
    0x256fd29: xorps  xmm0,xmm0
    0x256fd2c: movups XMMWORD PTR [rbx+0x10],xmm0
    0x256fd30: mov    QWORD PTR [rbx+0x20],0x0
    0x256fd38: add    rsp,0x8
    0x256fd3c: pop    rbx
    0x256fd3d: pop    r14
    0x256fd3f: ret
    0x256fd40: mov    r14,rax
    0x256fd43: mov    rdi,rbx
    0x256fd46: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x256fd4b: mov    rdi,r14
    0x256fd4e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x256fd00";
}
// XP2 pending 0x256fe30
GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities>::~CollectionFactory() {
    /* XP2 assembly
    0x256fe30: push   rbx
    0x256fe31: mov    rbx,rdi
    0x256fe34: mov    rax,QWORD PTR [rip+0x159e055]        # 3b0de90 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities>+0x7ceb8>
    0x256fe3b: add    rax,0x10
    0x256fe3f: mov    QWORD PTR [rbx],rax
    0x256fe42: lea    rdi,[rbx+0x10]
    0x256fe46: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x256fe4b: mov    rdi,rbx
    0x256fe4e: pop    rbx
    0x256fe4f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x256fe30";
}
// XP2 pending 0x256fe60
GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities>::~CollectionFactory() {
    /* XP2 assembly
    0x256fe60: push   rbx
    0x256fe61: mov    rbx,rdi
    0x256fe64: call   1f15b40 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities>::~CollectionFactory()@plt>
    0x256fe69: mov    rdi,rbx
    0x256fe6c: pop    rbx
    0x256fe6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x256fe60";
}
// XP2 pending 0x256fe80
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities>::GetTypeId() const {
    /* XP2 assembly
    0x256fe80: mov    eax,DWORD PTR [rdi+0x8]
    0x256fe83: ret
    */
    throw "TODO: reconstruct 0x256fe80";
}
// XP2 pending 0x256fe90
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities>::GetTypeName() const {
    /* XP2 assembly
    0x256fe90: lea    rax,[rip+0x92dbd4]        # 2e9da6b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x833b>
    0x256fe97: ret
    */
    throw "TODO: reconstruct 0x256fe90";
}
// XP2 pending 0x256fea0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x256fea0: ret
    */
    throw "TODO: reconstruct 0x256fea0";
}
// XP2 pending 0x256feb0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x256feb0: push   r15
    0x256feb2: push   r14
    0x256feb4: push   r12
    0x256feb6: push   rbx
    0x256feb7: sub    rsp,0x58
    0x256febb: mov    r15,rdx
    0x256febe: mov    r14,rsi
    0x256fec1: mov    rbx,rdi
    0x256fec4: mov    rdi,QWORD PTR [r15+0x8]
    0x256fec8: test   rdi,rdi
    0x256fecb: je     256ff08
    0x256fecd: mov    rax,QWORD PTR [rdi]
    0x256fed0: call   QWORD PTR [rax+0x28]
    0x256fed3: lea    rdi,[rsp+0x10]
    0x256fed8: mov    rsi,r14
    0x256fedb: mov    edx,eax
    0x256fedd: call   1fb04c0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities>::GetExistingCollection(int) const@plt>
    0x256fee2: cmp    QWORD PTR [rsp+0x10],0x0
    0x256fee8: je     256ff13
    0x256feea: mov    rax,QWORD PTR [rsp+0x10]
    0x256feef: mov    QWORD PTR [rbx],rax
    0x256fef2: mov    rax,QWORD PTR [rsp+0x18]
    0x256fef7: mov    QWORD PTR [rbx+0x8],rax
    0x256fefb: xorps  xmm0,xmm0
    0x256fefe: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256ff03: jmp    256ffe3
    0x256ff08: xorps  xmm0,xmm0
    0x256ff0b: movups XMMWORD PTR [rbx],xmm0
    0x256ff0e: jmp    256ffed
    0x256ff13: lea    r12,[rsp+0x8]
    0x256ff18: mov    rdi,r12
    0x256ff1b: call   1f97080 <GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities>::Allocator()@plt>
    0x256ff20: lea    rdi,[rsp+0x30]
    0x256ff25: mov    rsi,r12
    0x256ff28: call   1e1fa70 <std::__1::shared_ptr<GameEffects::Collections::TeamCities> std::__1::shared_ptr<GameEffects::Collections::TeamCities>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities>>(GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities> const&)@plt>
    0x256ff2d: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x256ff32: xorps  xmm1,xmm1
    0x256ff35: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x256ff3a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x256ff3f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x256ff44: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256ff49: lea    rdi,[rsp+0x48]
    0x256ff4e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256ff53: lea    rdi,[rsp+0x30]
    0x256ff58: call   1f42ad0 <std::__1::shared_ptr<GameEffects::Collections::TeamCities>::~shared_ptr()@plt>
    0x256ff5d: mov    rdi,QWORD PTR [rsp+0x10]
    0x256ff62: test   rdi,rdi
    0x256ff65: je     256ffd3
    0x256ff67: mov    rax,QWORD PTR [rdi]
    0x256ff6a: mov    rsi,r15
    0x256ff6d: call   QWORD PTR [rax]
    0x256ff6f: test   al,al
    0x256ff71: je     256ffd3
    0x256ff73: mov    rax,QWORD PTR [rsp+0x10]
    0x256ff78: mov    QWORD PTR [rsp+0x20],rax
    0x256ff7d: mov    rax,QWORD PTR [rsp+0x18]
    0x256ff82: mov    QWORD PTR [rsp+0x28],rax
    0x256ff87: test   rax,rax
    0x256ff8a: je     256ff95
    0x256ff8c: lock add QWORD PTR [rax+0x8],0x1
    0x256ff95: mov    rdi,QWORD PTR [r15+0x8]
    0x256ff99: mov    rax,QWORD PTR [rdi]
    0x256ff9c: call   QWORD PTR [rax+0x28]
    0x256ff9f: lea    rsi,[rsp+0x20]
    0x256ffa4: mov    rdi,r14
    0x256ffa7: mov    edx,eax
    0x256ffa9: call   1f39de0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x256ffae: lea    rdi,[rsp+0x20]
    0x256ffb3: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256ffb8: mov    rax,QWORD PTR [rsp+0x10]
    0x256ffbd: mov    QWORD PTR [rbx],rax
    0x256ffc0: mov    rax,QWORD PTR [rsp+0x18]
    0x256ffc5: mov    QWORD PTR [rbx+0x8],rax
    0x256ffc9: xorps  xmm0,xmm0
    0x256ffcc: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x256ffd1: jmp    256ffd9
    0x256ffd3: xorps  xmm0,xmm0
    0x256ffd6: movups XMMWORD PTR [rbx],xmm0
    0x256ffd9: lea    rdi,[rsp+0x8]
    0x256ffde: call   1e6ebc0 <GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities>::~Allocator()@plt>
    0x256ffe3: lea    rdi,[rsp+0x10]
    0x256ffe8: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x256ffed: mov    rax,rbx
    0x256fff0: add    rsp,0x58
    0x256fff4: pop    rbx
    0x256fff5: pop    r12
    0x256fff7: pop    r14
    0x256fff9: pop    r15
    0x256fffb: ret
    0x256fffc: mov    rbx,rax
    0x256ffff: lea    rdi,[rsp+0x20]
    0x2570004: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2570009: jmp    2570010
    0x257000b: jmp    257000d
    0x257000d: mov    rbx,rax
    0x2570010: lea    rdi,[rsp+0x8]
    0x2570015: call   1e6ebc0 <GameEffects::Memory::Allocator<GameEffects::Collections::TeamCities>::~Allocator()@plt>
    0x257001a: lea    rdi,[rsp+0x10]
    0x257001f: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2570024: mov    rdi,rbx
    0x2570027: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x256feb0";
}
// XP2 pending 0x2570030
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2570030: push   rbp
    0x2570031: push   r15
    0x2570033: push   r14
    0x2570035: push   r12
    0x2570037: push   rbx
    0x2570038: sub    rsp,0x10
    0x257003c: mov    r12d,edx
    0x257003f: mov    r14,rdi
    0x2570042: mov    rbx,QWORD PTR [rsi+0x10]
    0x2570046: mov    rbp,QWORD PTR [rsi+0x18]
    0x257004a: cmp    rbx,rbp
    0x257004d: je     257008a
    0x257004f: sub    rbp,rbx
    0x2570052: add    rbx,0x8
    0x2570056: mov    r15,rsp
    0x2570059: nop    DWORD PTR [rax+0x0]
    0x2570060: cmp    DWORD PTR [rbx-0x8],r12d
    0x2570064: jne    2570080
    0x2570066: mov    rdi,r15
    0x2570069: mov    rsi,rbx
    0x257006c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2570071: cmp    QWORD PTR [rsp],0x0
    0x2570076: jne    2570093
    0x2570078: mov    rdi,r15
    0x257007b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2570080: add    rbx,0x18
    0x2570084: add    rbp,0xffffffffffffffe8
    0x2570088: jne    2570060
    0x257008a: xorps  xmm0,xmm0
    0x257008d: movups XMMWORD PTR [r14],xmm0
    0x2570091: jmp    25700b2
    0x2570093: mov    rax,QWORD PTR [rsp]
    0x2570097: mov    QWORD PTR [r14],rax
    0x257009a: mov    rax,QWORD PTR [rsp+0x8]
    0x257009f: mov    QWORD PTR [r14+0x8],rax
    0x25700a3: xorps  xmm0,xmm0
    0x25700a6: movaps XMMWORD PTR [rsp],xmm0
    0x25700aa: mov    rdi,rsp
    0x25700ad: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25700b2: mov    rax,r14
    0x25700b5: add    rsp,0x10
    0x25700b9: pop    rbx
    0x25700ba: pop    r12
    0x25700bc: pop    r14
    0x25700be: pop    r15
    0x25700c0: pop    rbp
    0x25700c1: ret
    */
    throw "TODO: reconstruct 0x2570030";
}
// XP2 pending 0x2570110
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamCities>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2570110: sub    rsp,0x18
    0x2570114: mov    DWORD PTR [rsp+0x4],edx
    0x2570118: mov    rax,rsi
    0x257011b: mov    rcx,QWORD PTR [rdi+0x10]
    0x257011f: mov    rdx,QWORD PTR [rdi+0x18]
    0x2570123: cmp    rcx,rdx
    0x2570126: je     257014c
    0x2570128: nop    DWORD PTR [rax+rax*1+0x0]
    0x2570130: mov    rsi,QWORD PTR [rcx+0x10]
    0x2570134: test   rsi,rsi
    0x2570137: je     2570187
    0x2570139: mov    rsi,QWORD PTR [rsi+0x8]
    0x257013d: cmp    rsi,0xffffffffffffffff
    0x2570141: je     2570187
    0x2570143: add    rcx,0x18
    0x2570147: cmp    rdx,rcx
    0x257014a: jne    2570130
    0x257014c: mov    rcx,QWORD PTR [rdi+0x18]
    0x2570150: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2570154: jae    25701da
    0x257015a: mov    edx,DWORD PTR [rsp+0x4]
    0x257015e: mov    DWORD PTR [rcx],edx
    0x2570160: mov    rdx,QWORD PTR [rax]
    0x2570163: mov    QWORD PTR [rcx+0x8],rdx
    0x2570167: mov    rax,QWORD PTR [rax+0x8]
    0x257016b: mov    QWORD PTR [rcx+0x10],rax
    0x257016f: test   rax,rax
    0x2570172: je     257017d
    0x2570174: lock add QWORD PTR [rax+0x10],0x1
    0x257017d: add    QWORD PTR [rdi+0x18],0x18
    0x2570182: add    rsp,0x18
    0x2570186: ret
    0x2570187: mov    edx,DWORD PTR [rsp+0x4]
    0x257018b: mov    DWORD PTR [rcx],edx
    0x257018d: mov    rdx,QWORD PTR [rax]
    0x2570190: mov    QWORD PTR [rsp+0x8],rdx
    0x2570195: mov    rax,QWORD PTR [rax+0x8]
    0x2570199: mov    QWORD PTR [rsp+0x10],rax
    0x257019e: test   rax,rax
    0x25701a1: je     25701ac
    0x25701a3: lock add QWORD PTR [rax+0x10],0x1
    0x25701ac: mov    rax,QWORD PTR [rcx+0x8]
    0x25701b0: mov    QWORD PTR [rsp+0x8],rax
    0x25701b5: mov    QWORD PTR [rcx+0x8],rdx
    0x25701b9: mov    rax,QWORD PTR [rsp+0x10]
    0x25701be: mov    rdx,QWORD PTR [rcx+0x10]
    0x25701c2: mov    QWORD PTR [rsp+0x10],rdx
    0x25701c7: mov    QWORD PTR [rcx+0x10],rax
    0x25701cb: lea    rdi,[rsp+0x8]
    0x25701d0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x25701d5: add    rsp,0x18
    0x25701d9: ret
    0x25701da: add    rdi,0x10
    0x25701de: lea    rsi,[rsp+0x4]
    0x25701e3: mov    rdx,rax
    0x25701e6: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x25701eb: add    rsp,0x18
    0x25701ef: ret
    */
    throw "TODO: reconstruct 0x2570110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts>
// XP2 pending 0x25705d0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts>::CollectionFactory() {
    /* XP2 assembly
    0x25705d0: push   r14
    0x25705d2: push   rbx
    0x25705d3: push   rax
    0x25705d4: mov    rbx,rdi
    0x25705d7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x25705dc: mov    rax,QWORD PTR [rip+0x159b615]        # 3b0bbf8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts>+0x7ab70>
    0x25705e3: add    rax,0x10
    0x25705e7: mov    QWORD PTR [rbx],rax
    0x25705ea: lea    rdi,[rip+0x92d491]        # 2e9da82 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8352>
    0x25705f1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x25705f6: mov    DWORD PTR [rbx+0x8],eax
    0x25705f9: xorps  xmm0,xmm0
    0x25705fc: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2570600: mov    QWORD PTR [rbx+0x20],0x0
    0x2570608: add    rsp,0x8
    0x257060c: pop    rbx
    0x257060d: pop    r14
    0x257060f: ret
    0x2570610: mov    r14,rax
    0x2570613: mov    rdi,rbx
    0x2570616: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x257061b: mov    rdi,r14
    0x257061e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25705d0";
}
// XP2 pending 0x2570700
GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts>::~CollectionFactory() {
    /* XP2 assembly
    0x2570700: push   rbx
    0x2570701: mov    rbx,rdi
    0x2570704: mov    rax,QWORD PTR [rip+0x159b4ed]        # 3b0bbf8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts>+0x7ab70>
    0x257070b: add    rax,0x10
    0x257070f: mov    QWORD PTR [rbx],rax
    0x2570712: lea    rdi,[rbx+0x10]
    0x2570716: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x257071b: mov    rdi,rbx
    0x257071e: pop    rbx
    0x257071f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2570700";
}
// XP2 pending 0x2570730
GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts>::~CollectionFactory() {
    /* XP2 assembly
    0x2570730: push   rbx
    0x2570731: mov    rbx,rdi
    0x2570734: call   1f4caf0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts>::~CollectionFactory()@plt>
    0x2570739: mov    rdi,rbx
    0x257073c: pop    rbx
    0x257073d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2570730";
}
// XP2 pending 0x2570750
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts>::GetTypeId() const {
    /* XP2 assembly
    0x2570750: mov    eax,DWORD PTR [rdi+0x8]
    0x2570753: ret
    */
    throw "TODO: reconstruct 0x2570750";
}
// XP2 pending 0x2570760
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts>::GetTypeName() const {
    /* XP2 assembly
    0x2570760: lea    rax,[rip+0x92d31b]        # 2e9da82 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8352>
    0x2570767: ret
    */
    throw "TODO: reconstruct 0x2570760";
}
// XP2 pending 0x2570770
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2570770: ret
    */
    throw "TODO: reconstruct 0x2570770";
}
// XP2 pending 0x2570780
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2570780: push   r15
    0x2570782: push   r14
    0x2570784: push   r12
    0x2570786: push   rbx
    0x2570787: sub    rsp,0x58
    0x257078b: mov    r15,rdx
    0x257078e: mov    r14,rsi
    0x2570791: mov    rbx,rdi
    0x2570794: mov    rdi,QWORD PTR [r15+0x8]
    0x2570798: test   rdi,rdi
    0x257079b: je     25707d8
    0x257079d: mov    rax,QWORD PTR [rdi]
    0x25707a0: call   QWORD PTR [rax+0x28]
    0x25707a3: lea    rdi,[rsp+0x10]
    0x25707a8: mov    rsi,r14
    0x25707ab: mov    edx,eax
    0x25707ad: call   1f51f70 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts>::GetExistingCollection(int) const@plt>
    0x25707b2: cmp    QWORD PTR [rsp+0x10],0x0
    0x25707b8: je     25707e3
    0x25707ba: mov    rax,QWORD PTR [rsp+0x10]
    0x25707bf: mov    QWORD PTR [rbx],rax
    0x25707c2: mov    rax,QWORD PTR [rsp+0x18]
    0x25707c7: mov    QWORD PTR [rbx+0x8],rax
    0x25707cb: xorps  xmm0,xmm0
    0x25707ce: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25707d3: jmp    25708b3
    0x25707d8: xorps  xmm0,xmm0
    0x25707db: movups XMMWORD PTR [rbx],xmm0
    0x25707de: jmp    25708bd
    0x25707e3: lea    r12,[rsp+0x8]
    0x25707e8: mov    rdi,r12
    0x25707eb: call   1e96fb0 <GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts>::Allocator()@plt>
    0x25707f0: lea    rdi,[rsp+0x30]
    0x25707f5: mov    rsi,r12
    0x25707f8: call   1f80220 <std::__1::shared_ptr<GameEffects::Collections::TeamDistricts> std::__1::shared_ptr<GameEffects::Collections::TeamDistricts>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts>>(GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts> const&)@plt>
    0x25707fd: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x2570802: xorps  xmm1,xmm1
    0x2570805: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x257080a: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x257080f: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2570814: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2570819: lea    rdi,[rsp+0x48]
    0x257081e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2570823: lea    rdi,[rsp+0x30]
    0x2570828: call   1f862c0 <std::__1::shared_ptr<GameEffects::Collections::TeamDistricts>::~shared_ptr()@plt>
    0x257082d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2570832: test   rdi,rdi
    0x2570835: je     25708a3
    0x2570837: mov    rax,QWORD PTR [rdi]
    0x257083a: mov    rsi,r15
    0x257083d: call   QWORD PTR [rax]
    0x257083f: test   al,al
    0x2570841: je     25708a3
    0x2570843: mov    rax,QWORD PTR [rsp+0x10]
    0x2570848: mov    QWORD PTR [rsp+0x20],rax
    0x257084d: mov    rax,QWORD PTR [rsp+0x18]
    0x2570852: mov    QWORD PTR [rsp+0x28],rax
    0x2570857: test   rax,rax
    0x257085a: je     2570865
    0x257085c: lock add QWORD PTR [rax+0x8],0x1
    0x2570865: mov    rdi,QWORD PTR [r15+0x8]
    0x2570869: mov    rax,QWORD PTR [rdi]
    0x257086c: call   QWORD PTR [rax+0x28]
    0x257086f: lea    rsi,[rsp+0x20]
    0x2570874: mov    rdi,r14
    0x2570877: mov    edx,eax
    0x2570879: call   1f0c640 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x257087e: lea    rdi,[rsp+0x20]
    0x2570883: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2570888: mov    rax,QWORD PTR [rsp+0x10]
    0x257088d: mov    QWORD PTR [rbx],rax
    0x2570890: mov    rax,QWORD PTR [rsp+0x18]
    0x2570895: mov    QWORD PTR [rbx+0x8],rax
    0x2570899: xorps  xmm0,xmm0
    0x257089c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25708a1: jmp    25708a9
    0x25708a3: xorps  xmm0,xmm0
    0x25708a6: movups XMMWORD PTR [rbx],xmm0
    0x25708a9: lea    rdi,[rsp+0x8]
    0x25708ae: call   1e53c90 <GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts>::~Allocator()@plt>
    0x25708b3: lea    rdi,[rsp+0x10]
    0x25708b8: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25708bd: mov    rax,rbx
    0x25708c0: add    rsp,0x58
    0x25708c4: pop    rbx
    0x25708c5: pop    r12
    0x25708c7: pop    r14
    0x25708c9: pop    r15
    0x25708cb: ret
    0x25708cc: mov    rbx,rax
    0x25708cf: lea    rdi,[rsp+0x20]
    0x25708d4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25708d9: jmp    25708e0
    0x25708db: jmp    25708dd
    0x25708dd: mov    rbx,rax
    0x25708e0: lea    rdi,[rsp+0x8]
    0x25708e5: call   1e53c90 <GameEffects::Memory::Allocator<GameEffects::Collections::TeamDistricts>::~Allocator()@plt>
    0x25708ea: lea    rdi,[rsp+0x10]
    0x25708ef: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25708f4: mov    rdi,rbx
    0x25708f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2570780";
}
// XP2 pending 0x2570900
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2570900: push   rbp
    0x2570901: push   r15
    0x2570903: push   r14
    0x2570905: push   r12
    0x2570907: push   rbx
    0x2570908: sub    rsp,0x10
    0x257090c: mov    r12d,edx
    0x257090f: mov    r14,rdi
    0x2570912: mov    rbx,QWORD PTR [rsi+0x10]
    0x2570916: mov    rbp,QWORD PTR [rsi+0x18]
    0x257091a: cmp    rbx,rbp
    0x257091d: je     257095a
    0x257091f: sub    rbp,rbx
    0x2570922: add    rbx,0x8
    0x2570926: mov    r15,rsp
    0x2570929: nop    DWORD PTR [rax+0x0]
    0x2570930: cmp    DWORD PTR [rbx-0x8],r12d
    0x2570934: jne    2570950
    0x2570936: mov    rdi,r15
    0x2570939: mov    rsi,rbx
    0x257093c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2570941: cmp    QWORD PTR [rsp],0x0
    0x2570946: jne    2570963
    0x2570948: mov    rdi,r15
    0x257094b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2570950: add    rbx,0x18
    0x2570954: add    rbp,0xffffffffffffffe8
    0x2570958: jne    2570930
    0x257095a: xorps  xmm0,xmm0
    0x257095d: movups XMMWORD PTR [r14],xmm0
    0x2570961: jmp    2570982
    0x2570963: mov    rax,QWORD PTR [rsp]
    0x2570967: mov    QWORD PTR [r14],rax
    0x257096a: mov    rax,QWORD PTR [rsp+0x8]
    0x257096f: mov    QWORD PTR [r14+0x8],rax
    0x2570973: xorps  xmm0,xmm0
    0x2570976: movaps XMMWORD PTR [rsp],xmm0
    0x257097a: mov    rdi,rsp
    0x257097d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2570982: mov    rax,r14
    0x2570985: add    rsp,0x10
    0x2570989: pop    rbx
    0x257098a: pop    r12
    0x257098c: pop    r14
    0x257098e: pop    r15
    0x2570990: pop    rbp
    0x2570991: ret
    */
    throw "TODO: reconstruct 0x2570900";
}
// XP2 pending 0x25709e0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamDistricts>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x25709e0: sub    rsp,0x18
    0x25709e4: mov    DWORD PTR [rsp+0x4],edx
    0x25709e8: mov    rax,rsi
    0x25709eb: mov    rcx,QWORD PTR [rdi+0x10]
    0x25709ef: mov    rdx,QWORD PTR [rdi+0x18]
    0x25709f3: cmp    rcx,rdx
    0x25709f6: je     2570a1c
    0x25709f8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2570a00: mov    rsi,QWORD PTR [rcx+0x10]
    0x2570a04: test   rsi,rsi
    0x2570a07: je     2570a57
    0x2570a09: mov    rsi,QWORD PTR [rsi+0x8]
    0x2570a0d: cmp    rsi,0xffffffffffffffff
    0x2570a11: je     2570a57
    0x2570a13: add    rcx,0x18
    0x2570a17: cmp    rdx,rcx
    0x2570a1a: jne    2570a00
    0x2570a1c: mov    rcx,QWORD PTR [rdi+0x18]
    0x2570a20: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2570a24: jae    2570aaa
    0x2570a2a: mov    edx,DWORD PTR [rsp+0x4]
    0x2570a2e: mov    DWORD PTR [rcx],edx
    0x2570a30: mov    rdx,QWORD PTR [rax]
    0x2570a33: mov    QWORD PTR [rcx+0x8],rdx
    0x2570a37: mov    rax,QWORD PTR [rax+0x8]
    0x2570a3b: mov    QWORD PTR [rcx+0x10],rax
    0x2570a3f: test   rax,rax
    0x2570a42: je     2570a4d
    0x2570a44: lock add QWORD PTR [rax+0x10],0x1
    0x2570a4d: add    QWORD PTR [rdi+0x18],0x18
    0x2570a52: add    rsp,0x18
    0x2570a56: ret
    0x2570a57: mov    edx,DWORD PTR [rsp+0x4]
    0x2570a5b: mov    DWORD PTR [rcx],edx
    0x2570a5d: mov    rdx,QWORD PTR [rax]
    0x2570a60: mov    QWORD PTR [rsp+0x8],rdx
    0x2570a65: mov    rax,QWORD PTR [rax+0x8]
    0x2570a69: mov    QWORD PTR [rsp+0x10],rax
    0x2570a6e: test   rax,rax
    0x2570a71: je     2570a7c
    0x2570a73: lock add QWORD PTR [rax+0x10],0x1
    0x2570a7c: mov    rax,QWORD PTR [rcx+0x8]
    0x2570a80: mov    QWORD PTR [rsp+0x8],rax
    0x2570a85: mov    QWORD PTR [rcx+0x8],rdx
    0x2570a89: mov    rax,QWORD PTR [rsp+0x10]
    0x2570a8e: mov    rdx,QWORD PTR [rcx+0x10]
    0x2570a92: mov    QWORD PTR [rsp+0x10],rdx
    0x2570a97: mov    QWORD PTR [rcx+0x10],rax
    0x2570a9b: lea    rdi,[rsp+0x8]
    0x2570aa0: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2570aa5: add    rsp,0x18
    0x2570aa9: ret
    0x2570aaa: add    rdi,0x10
    0x2570aae: lea    rsi,[rsp+0x4]
    0x2570ab3: mov    rdx,rax
    0x2570ab6: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x2570abb: add    rsp,0x18
    0x2570abf: ret
    */
    throw "TODO: reconstruct 0x25709e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers>
// XP2 pending 0x24665c0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers>::CollectionFactory() {
    /* XP2 assembly
    0x24665c0: push   r14
    0x24665c2: push   rbx
    0x24665c3: push   rax
    0x24665c4: mov    rbx,rdi
    0x24665c7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x24665cc: mov    rax,QWORD PTR [rip+0x16a9e55]        # 3b10428 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers>+0x9d110>
    0x24665d3: add    rax,0x10
    0x24665d7: mov    QWORD PTR [rbx],rax
    0x24665da: lea    rdi,[rip+0xa309ea]        # 2e96fcb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x189b>
    0x24665e1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24665e6: mov    DWORD PTR [rbx+0x8],eax
    0x24665e9: xorps  xmm0,xmm0
    0x24665ec: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24665f0: mov    QWORD PTR [rbx+0x20],0x0
    0x24665f8: add    rsp,0x8
    0x24665fc: pop    rbx
    0x24665fd: pop    r14
    0x24665ff: ret
    0x2466600: mov    r14,rax
    0x2466603: mov    rdi,rbx
    0x2466606: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x246660b: mov    rdi,r14
    0x246660e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24665c0";
}
// XP2 pending 0x24666f0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers>::~CollectionFactory() {
    /* XP2 assembly
    0x24666f0: push   rbx
    0x24666f1: mov    rbx,rdi
    0x24666f4: mov    rax,QWORD PTR [rip+0x16a9d2d]        # 3b10428 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers>+0x9d110>
    0x24666fb: add    rax,0x10
    0x24666ff: mov    QWORD PTR [rbx],rax
    0x2466702: lea    rdi,[rbx+0x10]
    0x2466706: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x246670b: mov    rdi,rbx
    0x246670e: pop    rbx
    0x246670f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x24666f0";
}
// XP2 pending 0x2466720
GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers>::~CollectionFactory() {
    /* XP2 assembly
    0x2466720: push   rbx
    0x2466721: mov    rbx,rdi
    0x2466724: call   1e060b0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers>::~CollectionFactory()@plt>
    0x2466729: mov    rdi,rbx
    0x246672c: pop    rbx
    0x246672d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2466720";
}
// XP2 pending 0x2466740
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers>::GetTypeId() const {
    /* XP2 assembly
    0x2466740: mov    eax,DWORD PTR [rdi+0x8]
    0x2466743: ret
    */
    throw "TODO: reconstruct 0x2466740";
}
// XP2 pending 0x2466750
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers>::GetTypeName() const {
    /* XP2 assembly
    0x2466750: lea    rax,[rip+0xa30874]        # 2e96fcb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x189b>
    0x2466757: ret
    */
    throw "TODO: reconstruct 0x2466750";
}
// XP2 pending 0x2466760
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2466760: ret
    */
    throw "TODO: reconstruct 0x2466760";
}
// XP2 pending 0x2466770
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2466770: push   r15
    0x2466772: push   r14
    0x2466774: push   r12
    0x2466776: push   rbx
    0x2466777: sub    rsp,0x58
    0x246677b: mov    r15,rdx
    0x246677e: mov    r14,rsi
    0x2466781: mov    rbx,rdi
    0x2466784: mov    rdi,QWORD PTR [r15+0x8]
    0x2466788: test   rdi,rdi
    0x246678b: je     24667c8
    0x246678d: mov    rax,QWORD PTR [rdi]
    0x2466790: call   QWORD PTR [rax+0x28]
    0x2466793: lea    rdi,[rsp+0x10]
    0x2466798: mov    rsi,r14
    0x246679b: mov    edx,eax
    0x246679d: call   1ed11f0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers>::GetExistingCollection(int) const@plt>
    0x24667a2: cmp    QWORD PTR [rsp+0x10],0x0
    0x24667a8: je     24667d3
    0x24667aa: mov    rax,QWORD PTR [rsp+0x10]
    0x24667af: mov    QWORD PTR [rbx],rax
    0x24667b2: mov    rax,QWORD PTR [rsp+0x18]
    0x24667b7: mov    QWORD PTR [rbx+0x8],rax
    0x24667bb: xorps  xmm0,xmm0
    0x24667be: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24667c3: jmp    24668a3
    0x24667c8: xorps  xmm0,xmm0
    0x24667cb: movups XMMWORD PTR [rbx],xmm0
    0x24667ce: jmp    24668ad
    0x24667d3: lea    r12,[rsp+0x8]
    0x24667d8: mov    rdi,r12
    0x24667db: call   1ed3d70 <GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers>::Allocator()@plt>
    0x24667e0: lea    rdi,[rsp+0x30]
    0x24667e5: mov    rsi,r12
    0x24667e8: call   1e47570 <std::__1::shared_ptr<GameEffects::Collections::TeamPlayers> std::__1::shared_ptr<GameEffects::Collections::TeamPlayers>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers>>(GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers> const&)@plt>
    0x24667ed: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x24667f2: xorps  xmm1,xmm1
    0x24667f5: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x24667fa: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x24667ff: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2466804: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2466809: lea    rdi,[rsp+0x48]
    0x246680e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2466813: lea    rdi,[rsp+0x30]
    0x2466818: call   1f99220 <std::__1::shared_ptr<GameEffects::Collections::TeamPlayers>::~shared_ptr()@plt>
    0x246681d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2466822: test   rdi,rdi
    0x2466825: je     2466893
    0x2466827: mov    rax,QWORD PTR [rdi]
    0x246682a: mov    rsi,r15
    0x246682d: call   QWORD PTR [rax]
    0x246682f: test   al,al
    0x2466831: je     2466893
    0x2466833: mov    rax,QWORD PTR [rsp+0x10]
    0x2466838: mov    QWORD PTR [rsp+0x20],rax
    0x246683d: mov    rax,QWORD PTR [rsp+0x18]
    0x2466842: mov    QWORD PTR [rsp+0x28],rax
    0x2466847: test   rax,rax
    0x246684a: je     2466855
    0x246684c: lock add QWORD PTR [rax+0x8],0x1
    0x2466855: mov    rdi,QWORD PTR [r15+0x8]
    0x2466859: mov    rax,QWORD PTR [rdi]
    0x246685c: call   QWORD PTR [rax+0x28]
    0x246685f: lea    rsi,[rsp+0x20]
    0x2466864: mov    rdi,r14
    0x2466867: mov    edx,eax
    0x2466869: call   1f975c0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x246686e: lea    rdi,[rsp+0x20]
    0x2466873: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2466878: mov    rax,QWORD PTR [rsp+0x10]
    0x246687d: mov    QWORD PTR [rbx],rax
    0x2466880: mov    rax,QWORD PTR [rsp+0x18]
    0x2466885: mov    QWORD PTR [rbx+0x8],rax
    0x2466889: xorps  xmm0,xmm0
    0x246688c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2466891: jmp    2466899
    0x2466893: xorps  xmm0,xmm0
    0x2466896: movups XMMWORD PTR [rbx],xmm0
    0x2466899: lea    rdi,[rsp+0x8]
    0x246689e: call   1e9d8f0 <GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers>::~Allocator()@plt>
    0x24668a3: lea    rdi,[rsp+0x10]
    0x24668a8: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24668ad: mov    rax,rbx
    0x24668b0: add    rsp,0x58
    0x24668b4: pop    rbx
    0x24668b5: pop    r12
    0x24668b7: pop    r14
    0x24668b9: pop    r15
    0x24668bb: ret
    0x24668bc: mov    rbx,rax
    0x24668bf: lea    rdi,[rsp+0x20]
    0x24668c4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24668c9: jmp    24668d0
    0x24668cb: jmp    24668cd
    0x24668cd: mov    rbx,rax
    0x24668d0: lea    rdi,[rsp+0x8]
    0x24668d5: call   1e9d8f0 <GameEffects::Memory::Allocator<GameEffects::Collections::TeamPlayers>::~Allocator()@plt>
    0x24668da: lea    rdi,[rsp+0x10]
    0x24668df: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24668e4: mov    rdi,rbx
    0x24668e7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2466770";
}
// XP2 pending 0x24668f0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x24668f0: push   rbp
    0x24668f1: push   r15
    0x24668f3: push   r14
    0x24668f5: push   r12
    0x24668f7: push   rbx
    0x24668f8: sub    rsp,0x10
    0x24668fc: mov    r12d,edx
    0x24668ff: mov    r14,rdi
    0x2466902: mov    rbx,QWORD PTR [rsi+0x10]
    0x2466906: mov    rbp,QWORD PTR [rsi+0x18]
    0x246690a: cmp    rbx,rbp
    0x246690d: je     246694a
    0x246690f: sub    rbp,rbx
    0x2466912: add    rbx,0x8
    0x2466916: mov    r15,rsp
    0x2466919: nop    DWORD PTR [rax+0x0]
    0x2466920: cmp    DWORD PTR [rbx-0x8],r12d
    0x2466924: jne    2466940
    0x2466926: mov    rdi,r15
    0x2466929: mov    rsi,rbx
    0x246692c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2466931: cmp    QWORD PTR [rsp],0x0
    0x2466936: jne    2466953
    0x2466938: mov    rdi,r15
    0x246693b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2466940: add    rbx,0x18
    0x2466944: add    rbp,0xffffffffffffffe8
    0x2466948: jne    2466920
    0x246694a: xorps  xmm0,xmm0
    0x246694d: movups XMMWORD PTR [r14],xmm0
    0x2466951: jmp    2466972
    0x2466953: mov    rax,QWORD PTR [rsp]
    0x2466957: mov    QWORD PTR [r14],rax
    0x246695a: mov    rax,QWORD PTR [rsp+0x8]
    0x246695f: mov    QWORD PTR [r14+0x8],rax
    0x2466963: xorps  xmm0,xmm0
    0x2466966: movaps XMMWORD PTR [rsp],xmm0
    0x246696a: mov    rdi,rsp
    0x246696d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2466972: mov    rax,r14
    0x2466975: add    rsp,0x10
    0x2466979: pop    rbx
    0x246697a: pop    r12
    0x246697c: pop    r14
    0x246697e: pop    r15
    0x2466980: pop    rbp
    0x2466981: ret
    */
    throw "TODO: reconstruct 0x24668f0";
}
// XP2 pending 0x24669d0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamPlayers>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x24669d0: sub    rsp,0x18
    0x24669d4: mov    DWORD PTR [rsp+0x4],edx
    0x24669d8: mov    rax,rsi
    0x24669db: mov    rcx,QWORD PTR [rdi+0x10]
    0x24669df: mov    rdx,QWORD PTR [rdi+0x18]
    0x24669e3: cmp    rcx,rdx
    0x24669e6: je     2466a0c
    0x24669e8: nop    DWORD PTR [rax+rax*1+0x0]
    0x24669f0: mov    rsi,QWORD PTR [rcx+0x10]
    0x24669f4: test   rsi,rsi
    0x24669f7: je     2466a47
    0x24669f9: mov    rsi,QWORD PTR [rsi+0x8]
    0x24669fd: cmp    rsi,0xffffffffffffffff
    0x2466a01: je     2466a47
    0x2466a03: add    rcx,0x18
    0x2466a07: cmp    rdx,rcx
    0x2466a0a: jne    24669f0
    0x2466a0c: mov    rcx,QWORD PTR [rdi+0x18]
    0x2466a10: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2466a14: jae    2466a9a
    0x2466a1a: mov    edx,DWORD PTR [rsp+0x4]
    0x2466a1e: mov    DWORD PTR [rcx],edx
    0x2466a20: mov    rdx,QWORD PTR [rax]
    0x2466a23: mov    QWORD PTR [rcx+0x8],rdx
    0x2466a27: mov    rax,QWORD PTR [rax+0x8]
    0x2466a2b: mov    QWORD PTR [rcx+0x10],rax
    0x2466a2f: test   rax,rax
    0x2466a32: je     2466a3d
    0x2466a34: lock add QWORD PTR [rax+0x10],0x1
    0x2466a3d: add    QWORD PTR [rdi+0x18],0x18
    0x2466a42: add    rsp,0x18
    0x2466a46: ret
    0x2466a47: mov    edx,DWORD PTR [rsp+0x4]
    0x2466a4b: mov    DWORD PTR [rcx],edx
    0x2466a4d: mov    rdx,QWORD PTR [rax]
    0x2466a50: mov    QWORD PTR [rsp+0x8],rdx
    0x2466a55: mov    rax,QWORD PTR [rax+0x8]
    0x2466a59: mov    QWORD PTR [rsp+0x10],rax
    0x2466a5e: test   rax,rax
    0x2466a61: je     2466a6c
    0x2466a63: lock add QWORD PTR [rax+0x10],0x1
    0x2466a6c: mov    rax,QWORD PTR [rcx+0x8]
    0x2466a70: mov    QWORD PTR [rsp+0x8],rax
    0x2466a75: mov    QWORD PTR [rcx+0x8],rdx
    0x2466a79: mov    rax,QWORD PTR [rsp+0x10]
    0x2466a7e: mov    rdx,QWORD PTR [rcx+0x10]
    0x2466a82: mov    QWORD PTR [rsp+0x10],rdx
    0x2466a87: mov    QWORD PTR [rcx+0x10],rax
    0x2466a8b: lea    rdi,[rsp+0x8]
    0x2466a90: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2466a95: add    rsp,0x18
    0x2466a99: ret
    0x2466a9a: add    rdi,0x10
    0x2466a9e: lea    rsi,[rsp+0x4]
    0x2466aa3: mov    rdx,rax
    0x2466aa6: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x2466aab: add    rsp,0x18
    0x2466aaf: ret
    */
    throw "TODO: reconstruct 0x24669d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits>
// XP2 pending 0x2466ec0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits>::CollectionFactory() {
    /* XP2 assembly
    0x2466ec0: push   r14
    0x2466ec2: push   rbx
    0x2466ec3: push   rax
    0x2466ec4: mov    rbx,rdi
    0x2466ec7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x2466ecc: mov    rax,QWORD PTR [rip+0x16b2045]        # 3b18f18 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits>+0xa5b50>
    0x2466ed3: add    rax,0x10
    0x2466ed7: mov    QWORD PTR [rbx],rax
    0x2466eda: lea    rdi,[rip+0xa30102]        # 2e96fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x18b3>
    0x2466ee1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2466ee6: mov    DWORD PTR [rbx+0x8],eax
    0x2466ee9: xorps  xmm0,xmm0
    0x2466eec: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2466ef0: mov    QWORD PTR [rbx+0x20],0x0
    0x2466ef8: add    rsp,0x8
    0x2466efc: pop    rbx
    0x2466efd: pop    r14
    0x2466eff: ret
    0x2466f00: mov    r14,rax
    0x2466f03: mov    rdi,rbx
    0x2466f06: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x2466f0b: mov    rdi,r14
    0x2466f0e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2466ec0";
}
// XP2 pending 0x2466ff0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits>::~CollectionFactory() {
    /* XP2 assembly
    0x2466ff0: push   rbx
    0x2466ff1: mov    rbx,rdi
    0x2466ff4: mov    rax,QWORD PTR [rip+0x16b1f1d]        # 3b18f18 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits>+0xa5b50>
    0x2466ffb: add    rax,0x10
    0x2466fff: mov    QWORD PTR [rbx],rax
    0x2467002: lea    rdi,[rbx+0x10]
    0x2467006: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x246700b: mov    rdi,rbx
    0x246700e: pop    rbx
    0x246700f: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2466ff0";
}
// XP2 pending 0x2467020
GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits>::~CollectionFactory() {
    /* XP2 assembly
    0x2467020: push   rbx
    0x2467021: mov    rbx,rdi
    0x2467024: call   1f28da0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits>::~CollectionFactory()@plt>
    0x2467029: mov    rdi,rbx
    0x246702c: pop    rbx
    0x246702d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2467020";
}
// XP2 pending 0x2467040
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits>::GetTypeId() const {
    /* XP2 assembly
    0x2467040: mov    eax,DWORD PTR [rdi+0x8]
    0x2467043: ret
    */
    throw "TODO: reconstruct 0x2467040";
}
// XP2 pending 0x2467050
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits>::GetTypeName() const {
    /* XP2 assembly
    0x2467050: lea    rax,[rip+0xa2ff8c]        # 2e96fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x18b3>
    0x2467057: ret
    */
    throw "TODO: reconstruct 0x2467050";
}
// XP2 pending 0x2467060
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2467060: ret
    */
    throw "TODO: reconstruct 0x2467060";
}
// XP2 pending 0x2467070
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2467070: push   r15
    0x2467072: push   r14
    0x2467074: push   r12
    0x2467076: push   rbx
    0x2467077: sub    rsp,0x58
    0x246707b: mov    r15,rdx
    0x246707e: mov    r14,rsi
    0x2467081: mov    rbx,rdi
    0x2467084: mov    rdi,QWORD PTR [r15+0x8]
    0x2467088: test   rdi,rdi
    0x246708b: je     24670c8
    0x246708d: mov    rax,QWORD PTR [rdi]
    0x2467090: call   QWORD PTR [rax+0x28]
    0x2467093: lea    rdi,[rsp+0x10]
    0x2467098: mov    rsi,r14
    0x246709b: mov    edx,eax
    0x246709d: call   1ee3790 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits>::GetExistingCollection(int) const@plt>
    0x24670a2: cmp    QWORD PTR [rsp+0x10],0x0
    0x24670a8: je     24670d3
    0x24670aa: mov    rax,QWORD PTR [rsp+0x10]
    0x24670af: mov    QWORD PTR [rbx],rax
    0x24670b2: mov    rax,QWORD PTR [rsp+0x18]
    0x24670b7: mov    QWORD PTR [rbx+0x8],rax
    0x24670bb: xorps  xmm0,xmm0
    0x24670be: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24670c3: jmp    24671a3
    0x24670c8: xorps  xmm0,xmm0
    0x24670cb: movups XMMWORD PTR [rbx],xmm0
    0x24670ce: jmp    24671ad
    0x24670d3: lea    r12,[rsp+0x8]
    0x24670d8: mov    rdi,r12
    0x24670db: call   1ed4c10 <GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits>::Allocator()@plt>
    0x24670e0: lea    rdi,[rsp+0x30]
    0x24670e5: mov    rsi,r12
    0x24670e8: call   1f70bd0 <std::__1::shared_ptr<GameEffects::Collections::TeamUnits> std::__1::shared_ptr<GameEffects::Collections::TeamUnits>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits>>(GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits> const&)@plt>
    0x24670ed: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x24670f2: xorps  xmm1,xmm1
    0x24670f5: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x24670fa: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x24670ff: movups XMMWORD PTR [rsp+0x48],xmm1
    0x2467104: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2467109: lea    rdi,[rsp+0x48]
    0x246710e: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2467113: lea    rdi,[rsp+0x30]
    0x2467118: call   1ede670 <std::__1::shared_ptr<GameEffects::Collections::TeamUnits>::~shared_ptr()@plt>
    0x246711d: mov    rdi,QWORD PTR [rsp+0x10]
    0x2467122: test   rdi,rdi
    0x2467125: je     2467193
    0x2467127: mov    rax,QWORD PTR [rdi]
    0x246712a: mov    rsi,r15
    0x246712d: call   QWORD PTR [rax]
    0x246712f: test   al,al
    0x2467131: je     2467193
    0x2467133: mov    rax,QWORD PTR [rsp+0x10]
    0x2467138: mov    QWORD PTR [rsp+0x20],rax
    0x246713d: mov    rax,QWORD PTR [rsp+0x18]
    0x2467142: mov    QWORD PTR [rsp+0x28],rax
    0x2467147: test   rax,rax
    0x246714a: je     2467155
    0x246714c: lock add QWORD PTR [rax+0x8],0x1
    0x2467155: mov    rdi,QWORD PTR [r15+0x8]
    0x2467159: mov    rax,QWORD PTR [rdi]
    0x246715c: call   QWORD PTR [rax+0x28]
    0x246715f: lea    rsi,[rsp+0x20]
    0x2467164: mov    rdi,r14
    0x2467167: mov    edx,eax
    0x2467169: call   1e41a40 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x246716e: lea    rdi,[rsp+0x20]
    0x2467173: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2467178: mov    rax,QWORD PTR [rsp+0x10]
    0x246717d: mov    QWORD PTR [rbx],rax
    0x2467180: mov    rax,QWORD PTR [rsp+0x18]
    0x2467185: mov    QWORD PTR [rbx+0x8],rax
    0x2467189: xorps  xmm0,xmm0
    0x246718c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2467191: jmp    2467199
    0x2467193: xorps  xmm0,xmm0
    0x2467196: movups XMMWORD PTR [rbx],xmm0
    0x2467199: lea    rdi,[rsp+0x8]
    0x246719e: call   1e1bea0 <GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits>::~Allocator()@plt>
    0x24671a3: lea    rdi,[rsp+0x10]
    0x24671a8: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24671ad: mov    rax,rbx
    0x24671b0: add    rsp,0x58
    0x24671b4: pop    rbx
    0x24671b5: pop    r12
    0x24671b7: pop    r14
    0x24671b9: pop    r15
    0x24671bb: ret
    0x24671bc: mov    rbx,rax
    0x24671bf: lea    rdi,[rsp+0x20]
    0x24671c4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24671c9: jmp    24671d0
    0x24671cb: jmp    24671cd
    0x24671cd: mov    rbx,rax
    0x24671d0: lea    rdi,[rsp+0x8]
    0x24671d5: call   1e1bea0 <GameEffects::Memory::Allocator<GameEffects::Collections::TeamUnits>::~Allocator()@plt>
    0x24671da: lea    rdi,[rsp+0x10]
    0x24671df: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24671e4: mov    rdi,rbx
    0x24671e7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2467070";
}
// XP2 pending 0x24671f0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x24671f0: push   rbp
    0x24671f1: push   r15
    0x24671f3: push   r14
    0x24671f5: push   r12
    0x24671f7: push   rbx
    0x24671f8: sub    rsp,0x10
    0x24671fc: mov    r12d,edx
    0x24671ff: mov    r14,rdi
    0x2467202: mov    rbx,QWORD PTR [rsi+0x10]
    0x2467206: mov    rbp,QWORD PTR [rsi+0x18]
    0x246720a: cmp    rbx,rbp
    0x246720d: je     246724a
    0x246720f: sub    rbp,rbx
    0x2467212: add    rbx,0x8
    0x2467216: mov    r15,rsp
    0x2467219: nop    DWORD PTR [rax+0x0]
    0x2467220: cmp    DWORD PTR [rbx-0x8],r12d
    0x2467224: jne    2467240
    0x2467226: mov    rdi,r15
    0x2467229: mov    rsi,rbx
    0x246722c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2467231: cmp    QWORD PTR [rsp],0x0
    0x2467236: jne    2467253
    0x2467238: mov    rdi,r15
    0x246723b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2467240: add    rbx,0x18
    0x2467244: add    rbp,0xffffffffffffffe8
    0x2467248: jne    2467220
    0x246724a: xorps  xmm0,xmm0
    0x246724d: movups XMMWORD PTR [r14],xmm0
    0x2467251: jmp    2467272
    0x2467253: mov    rax,QWORD PTR [rsp]
    0x2467257: mov    QWORD PTR [r14],rax
    0x246725a: mov    rax,QWORD PTR [rsp+0x8]
    0x246725f: mov    QWORD PTR [r14+0x8],rax
    0x2467263: xorps  xmm0,xmm0
    0x2467266: movaps XMMWORD PTR [rsp],xmm0
    0x246726a: mov    rdi,rsp
    0x246726d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2467272: mov    rax,r14
    0x2467275: add    rsp,0x10
    0x2467279: pop    rbx
    0x246727a: pop    r12
    0x246727c: pop    r14
    0x246727e: pop    r15
    0x2467280: pop    rbp
    0x2467281: ret
    */
    throw "TODO: reconstruct 0x24671f0";
}
// XP2 pending 0x24672d0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::TeamUnits>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x24672d0: sub    rsp,0x18
    0x24672d4: mov    DWORD PTR [rsp+0x4],edx
    0x24672d8: mov    rax,rsi
    0x24672db: mov    rcx,QWORD PTR [rdi+0x10]
    0x24672df: mov    rdx,QWORD PTR [rdi+0x18]
    0x24672e3: cmp    rcx,rdx
    0x24672e6: je     246730c
    0x24672e8: nop    DWORD PTR [rax+rax*1+0x0]
    0x24672f0: mov    rsi,QWORD PTR [rcx+0x10]
    0x24672f4: test   rsi,rsi
    0x24672f7: je     2467347
    0x24672f9: mov    rsi,QWORD PTR [rsi+0x8]
    0x24672fd: cmp    rsi,0xffffffffffffffff
    0x2467301: je     2467347
    0x2467303: add    rcx,0x18
    0x2467307: cmp    rdx,rcx
    0x246730a: jne    24672f0
    0x246730c: mov    rcx,QWORD PTR [rdi+0x18]
    0x2467310: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2467314: jae    246739a
    0x246731a: mov    edx,DWORD PTR [rsp+0x4]
    0x246731e: mov    DWORD PTR [rcx],edx
    0x2467320: mov    rdx,QWORD PTR [rax]
    0x2467323: mov    QWORD PTR [rcx+0x8],rdx
    0x2467327: mov    rax,QWORD PTR [rax+0x8]
    0x246732b: mov    QWORD PTR [rcx+0x10],rax
    0x246732f: test   rax,rax
    0x2467332: je     246733d
    0x2467334: lock add QWORD PTR [rax+0x10],0x1
    0x246733d: add    QWORD PTR [rdi+0x18],0x18
    0x2467342: add    rsp,0x18
    0x2467346: ret
    0x2467347: mov    edx,DWORD PTR [rsp+0x4]
    0x246734b: mov    DWORD PTR [rcx],edx
    0x246734d: mov    rdx,QWORD PTR [rax]
    0x2467350: mov    QWORD PTR [rsp+0x8],rdx
    0x2467355: mov    rax,QWORD PTR [rax+0x8]
    0x2467359: mov    QWORD PTR [rsp+0x10],rax
    0x246735e: test   rax,rax
    0x2467361: je     246736c
    0x2467363: lock add QWORD PTR [rax+0x10],0x1
    0x246736c: mov    rax,QWORD PTR [rcx+0x8]
    0x2467370: mov    QWORD PTR [rsp+0x8],rax
    0x2467375: mov    QWORD PTR [rcx+0x8],rdx
    0x2467379: mov    rax,QWORD PTR [rsp+0x10]
    0x246737e: mov    rdx,QWORD PTR [rcx+0x10]
    0x2467382: mov    QWORD PTR [rsp+0x10],rdx
    0x2467387: mov    QWORD PTR [rcx+0x10],rax
    0x246738b: lea    rdi,[rsp+0x8]
    0x2467390: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2467395: add    rsp,0x18
    0x2467399: ret
    0x246739a: add    rdi,0x10
    0x246739e: lea    rsi,[rsp+0x4]
    0x24673a3: mov    rdx,rax
    0x24673a6: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x24673ab: add    rsp,0x18
    0x24673af: ret
    */
    throw "TODO: reconstruct 0x24672d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat>
// XP2 pending 0x2467790
GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat>::CollectionFactory() {
    /* XP2 assembly
    0x2467790: push   r14
    0x2467792: push   rbx
    0x2467793: push   rax
    0x2467794: mov    rbx,rdi
    0x2467797: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x246779c: mov    rax,QWORD PTR [rip+0x16b3a55]        # 3b1b1f8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat>+0xa7d80>
    0x24677a3: add    rax,0x10
    0x24677a7: mov    QWORD PTR [rbx],rax
    0x24677aa: lea    rdi,[rip+0x9ac67d]        # 2e13e2e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x237e>
    0x24677b1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x24677b6: mov    DWORD PTR [rbx+0x8],eax
    0x24677b9: xorps  xmm0,xmm0
    0x24677bc: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24677c0: mov    QWORD PTR [rbx+0x20],0x0
    0x24677c8: add    rsp,0x8
    0x24677cc: pop    rbx
    0x24677cd: pop    r14
    0x24677cf: ret
    0x24677d0: mov    r14,rax
    0x24677d3: mov    rdi,rbx
    0x24677d6: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x24677db: mov    rdi,r14
    0x24677de: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2467790";
}
// XP2 pending 0x24678c0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat>::~CollectionFactory() {
    /* XP2 assembly
    0x24678c0: push   rbx
    0x24678c1: mov    rbx,rdi
    0x24678c4: mov    rax,QWORD PTR [rip+0x16b392d]        # 3b1b1f8 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat>+0xa7d80>
    0x24678cb: add    rax,0x10
    0x24678cf: mov    QWORD PTR [rbx],rax
    0x24678d2: lea    rdi,[rbx+0x10]
    0x24678d6: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x24678db: mov    rdi,rbx
    0x24678de: pop    rbx
    0x24678df: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x24678c0";
}
// XP2 pending 0x24678f0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat>::~CollectionFactory() {
    /* XP2 assembly
    0x24678f0: push   rbx
    0x24678f1: mov    rbx,rdi
    0x24678f4: call   1f61c50 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat>::~CollectionFactory()@plt>
    0x24678f9: mov    rdi,rbx
    0x24678fc: pop    rbx
    0x24678fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24678f0";
}
// XP2 pending 0x2467910
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat>::GetTypeId() const {
    /* XP2 assembly
    0x2467910: mov    eax,DWORD PTR [rdi+0x8]
    0x2467913: ret
    */
    throw "TODO: reconstruct 0x2467910";
}
// XP2 pending 0x2467920
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat>::GetTypeName() const {
    /* XP2 assembly
    0x2467920: lea    rax,[rip+0x9ac507]        # 2e13e2e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x237e>
    0x2467927: ret
    */
    throw "TODO: reconstruct 0x2467920";
}
// XP2 pending 0x2467930
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2467930: ret
    */
    throw "TODO: reconstruct 0x2467930";
}
// XP2 pending 0x2467940
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2467940: push   r15
    0x2467942: push   r14
    0x2467944: push   r12
    0x2467946: push   rbx
    0x2467947: sub    rsp,0x58
    0x246794b: mov    r15,rdx
    0x246794e: mov    r14,rsi
    0x2467951: mov    rbx,rdi
    0x2467954: mov    rdi,QWORD PTR [r15+0x8]
    0x2467958: test   rdi,rdi
    0x246795b: je     2467998
    0x246795d: mov    rax,QWORD PTR [rdi]
    0x2467960: call   QWORD PTR [rax+0x28]
    0x2467963: lea    rdi,[rsp+0x10]
    0x2467968: mov    rsi,r14
    0x246796b: mov    edx,eax
    0x246796d: call   1e5f270 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat>::GetExistingCollection(int) const@plt>
    0x2467972: cmp    QWORD PTR [rsp+0x10],0x0
    0x2467978: je     24679a3
    0x246797a: mov    rax,QWORD PTR [rsp+0x10]
    0x246797f: mov    QWORD PTR [rbx],rax
    0x2467982: mov    rax,QWORD PTR [rsp+0x18]
    0x2467987: mov    QWORD PTR [rbx+0x8],rax
    0x246798b: xorps  xmm0,xmm0
    0x246798e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2467993: jmp    2467a73
    0x2467998: xorps  xmm0,xmm0
    0x246799b: movups XMMWORD PTR [rbx],xmm0
    0x246799e: jmp    2467a7d
    0x24679a3: lea    r12,[rsp+0x8]
    0x24679a8: mov    rdi,r12
    0x24679ab: call   1f7f0b0 <GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat>::Allocator()@plt>
    0x24679b0: lea    rdi,[rsp+0x30]
    0x24679b5: mov    rsi,r12
    0x24679b8: call   1ea1a70 <std::__1::shared_ptr<GameEffects::Collections::UnitCombat> std::__1::shared_ptr<GameEffects::Collections::UnitCombat>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat>>(GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat> const&)@plt>
    0x24679bd: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x24679c2: xorps  xmm1,xmm1
    0x24679c5: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x24679ca: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x24679cf: movups XMMWORD PTR [rsp+0x48],xmm1
    0x24679d4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x24679d9: lea    rdi,[rsp+0x48]
    0x24679de: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x24679e3: lea    rdi,[rsp+0x30]
    0x24679e8: call   1e6cf00 <std::__1::shared_ptr<GameEffects::Collections::UnitCombat>::~shared_ptr()@plt>
    0x24679ed: mov    rdi,QWORD PTR [rsp+0x10]
    0x24679f2: test   rdi,rdi
    0x24679f5: je     2467a63
    0x24679f7: mov    rax,QWORD PTR [rdi]
    0x24679fa: mov    rsi,r15
    0x24679fd: call   QWORD PTR [rax]
    0x24679ff: test   al,al
    0x2467a01: je     2467a63
    0x2467a03: mov    rax,QWORD PTR [rsp+0x10]
    0x2467a08: mov    QWORD PTR [rsp+0x20],rax
    0x2467a0d: mov    rax,QWORD PTR [rsp+0x18]
    0x2467a12: mov    QWORD PTR [rsp+0x28],rax
    0x2467a17: test   rax,rax
    0x2467a1a: je     2467a25
    0x2467a1c: lock add QWORD PTR [rax+0x8],0x1
    0x2467a25: mov    rdi,QWORD PTR [r15+0x8]
    0x2467a29: mov    rax,QWORD PTR [rdi]
    0x2467a2c: call   QWORD PTR [rax+0x28]
    0x2467a2f: lea    rsi,[rsp+0x20]
    0x2467a34: mov    rdi,r14
    0x2467a37: mov    edx,eax
    0x2467a39: call   1e55b00 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x2467a3e: lea    rdi,[rsp+0x20]
    0x2467a43: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2467a48: mov    rax,QWORD PTR [rsp+0x10]
    0x2467a4d: mov    QWORD PTR [rbx],rax
    0x2467a50: mov    rax,QWORD PTR [rsp+0x18]
    0x2467a55: mov    QWORD PTR [rbx+0x8],rax
    0x2467a59: xorps  xmm0,xmm0
    0x2467a5c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2467a61: jmp    2467a69
    0x2467a63: xorps  xmm0,xmm0
    0x2467a66: movups XMMWORD PTR [rbx],xmm0
    0x2467a69: lea    rdi,[rsp+0x8]
    0x2467a6e: call   1eef350 <GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat>::~Allocator()@plt>
    0x2467a73: lea    rdi,[rsp+0x10]
    0x2467a78: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2467a7d: mov    rax,rbx
    0x2467a80: add    rsp,0x58
    0x2467a84: pop    rbx
    0x2467a85: pop    r12
    0x2467a87: pop    r14
    0x2467a89: pop    r15
    0x2467a8b: ret
    0x2467a8c: mov    rbx,rax
    0x2467a8f: lea    rdi,[rsp+0x20]
    0x2467a94: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2467a99: jmp    2467aa0
    0x2467a9b: jmp    2467a9d
    0x2467a9d: mov    rbx,rax
    0x2467aa0: lea    rdi,[rsp+0x8]
    0x2467aa5: call   1eef350 <GameEffects::Memory::Allocator<GameEffects::Collections::UnitCombat>::~Allocator()@plt>
    0x2467aaa: lea    rdi,[rsp+0x10]
    0x2467aaf: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2467ab4: mov    rdi,rbx
    0x2467ab7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2467940";
}
// XP2 pending 0x2467ac0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x2467ac0: push   rbp
    0x2467ac1: push   r15
    0x2467ac3: push   r14
    0x2467ac5: push   r12
    0x2467ac7: push   rbx
    0x2467ac8: sub    rsp,0x10
    0x2467acc: mov    r12d,edx
    0x2467acf: mov    r14,rdi
    0x2467ad2: mov    rbx,QWORD PTR [rsi+0x10]
    0x2467ad6: mov    rbp,QWORD PTR [rsi+0x18]
    0x2467ada: cmp    rbx,rbp
    0x2467add: je     2467b1a
    0x2467adf: sub    rbp,rbx
    0x2467ae2: add    rbx,0x8
    0x2467ae6: mov    r15,rsp
    0x2467ae9: nop    DWORD PTR [rax+0x0]
    0x2467af0: cmp    DWORD PTR [rbx-0x8],r12d
    0x2467af4: jne    2467b10
    0x2467af6: mov    rdi,r15
    0x2467af9: mov    rsi,rbx
    0x2467afc: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2467b01: cmp    QWORD PTR [rsp],0x0
    0x2467b06: jne    2467b23
    0x2467b08: mov    rdi,r15
    0x2467b0b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2467b10: add    rbx,0x18
    0x2467b14: add    rbp,0xffffffffffffffe8
    0x2467b18: jne    2467af0
    0x2467b1a: xorps  xmm0,xmm0
    0x2467b1d: movups XMMWORD PTR [r14],xmm0
    0x2467b21: jmp    2467b42
    0x2467b23: mov    rax,QWORD PTR [rsp]
    0x2467b27: mov    QWORD PTR [r14],rax
    0x2467b2a: mov    rax,QWORD PTR [rsp+0x8]
    0x2467b2f: mov    QWORD PTR [r14+0x8],rax
    0x2467b33: xorps  xmm0,xmm0
    0x2467b36: movaps XMMWORD PTR [rsp],xmm0
    0x2467b3a: mov    rdi,rsp
    0x2467b3d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2467b42: mov    rax,r14
    0x2467b45: add    rsp,0x10
    0x2467b49: pop    rbx
    0x2467b4a: pop    r12
    0x2467b4c: pop    r14
    0x2467b4e: pop    r15
    0x2467b50: pop    rbp
    0x2467b51: ret
    */
    throw "TODO: reconstruct 0x2467ac0";
}
// XP2 pending 0x2467ba0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitCombat>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x2467ba0: sub    rsp,0x18
    0x2467ba4: mov    DWORD PTR [rsp+0x4],edx
    0x2467ba8: mov    rax,rsi
    0x2467bab: mov    rcx,QWORD PTR [rdi+0x10]
    0x2467baf: mov    rdx,QWORD PTR [rdi+0x18]
    0x2467bb3: cmp    rcx,rdx
    0x2467bb6: je     2467bdc
    0x2467bb8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2467bc0: mov    rsi,QWORD PTR [rcx+0x10]
    0x2467bc4: test   rsi,rsi
    0x2467bc7: je     2467c17
    0x2467bc9: mov    rsi,QWORD PTR [rsi+0x8]
    0x2467bcd: cmp    rsi,0xffffffffffffffff
    0x2467bd1: je     2467c17
    0x2467bd3: add    rcx,0x18
    0x2467bd7: cmp    rdx,rcx
    0x2467bda: jne    2467bc0
    0x2467bdc: mov    rcx,QWORD PTR [rdi+0x18]
    0x2467be0: cmp    rcx,QWORD PTR [rdi+0x20]
    0x2467be4: jae    2467c6a
    0x2467bea: mov    edx,DWORD PTR [rsp+0x4]
    0x2467bee: mov    DWORD PTR [rcx],edx
    0x2467bf0: mov    rdx,QWORD PTR [rax]
    0x2467bf3: mov    QWORD PTR [rcx+0x8],rdx
    0x2467bf7: mov    rax,QWORD PTR [rax+0x8]
    0x2467bfb: mov    QWORD PTR [rcx+0x10],rax
    0x2467bff: test   rax,rax
    0x2467c02: je     2467c0d
    0x2467c04: lock add QWORD PTR [rax+0x10],0x1
    0x2467c0d: add    QWORD PTR [rdi+0x18],0x18
    0x2467c12: add    rsp,0x18
    0x2467c16: ret
    0x2467c17: mov    edx,DWORD PTR [rsp+0x4]
    0x2467c1b: mov    DWORD PTR [rcx],edx
    0x2467c1d: mov    rdx,QWORD PTR [rax]
    0x2467c20: mov    QWORD PTR [rsp+0x8],rdx
    0x2467c25: mov    rax,QWORD PTR [rax+0x8]
    0x2467c29: mov    QWORD PTR [rsp+0x10],rax
    0x2467c2e: test   rax,rax
    0x2467c31: je     2467c3c
    0x2467c33: lock add QWORD PTR [rax+0x10],0x1
    0x2467c3c: mov    rax,QWORD PTR [rcx+0x8]
    0x2467c40: mov    QWORD PTR [rsp+0x8],rax
    0x2467c45: mov    QWORD PTR [rcx+0x8],rdx
    0x2467c49: mov    rax,QWORD PTR [rsp+0x10]
    0x2467c4e: mov    rdx,QWORD PTR [rcx+0x10]
    0x2467c52: mov    QWORD PTR [rsp+0x10],rdx
    0x2467c57: mov    QWORD PTR [rcx+0x10],rax
    0x2467c5b: lea    rdi,[rsp+0x8]
    0x2467c60: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2467c65: add    rsp,0x18
    0x2467c69: ret
    0x2467c6a: add    rdi,0x10
    0x2467c6e: lea    rsi,[rsp+0x4]
    0x2467c73: mov    rdx,rax
    0x2467c76: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x2467c7b: add    rsp,0x18
    0x2467c7f: ret
    */
    throw "TODO: reconstruct 0x2467ba0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity>
// XP2 pending 0x2570ea0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity>::CollectionFactory() {
    /* XP2 assembly
    0x2570ea0: push   r14
    0x2570ea2: push   rbx
    0x2570ea3: push   rax
    0x2570ea4: mov    rbx,rdi
    0x2570ea7: call   1f65780 <GameEffects::IModifierCollectionFactory::IModifierCollectionFactory()@plt>
    0x2570eac: mov    rax,QWORD PTR [rip+0x1598ecd]        # 3b09d80 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity>+0x78c48>
    0x2570eb3: add    rax,0x10
    0x2570eb7: mov    QWORD PTR [rbx],rax
    0x2570eba: lea    rdi,[rip+0x92cbdb]        # 2e9da9c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x836c>
    0x2570ec1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2570ec6: mov    DWORD PTR [rbx+0x8],eax
    0x2570ec9: xorps  xmm0,xmm0
    0x2570ecc: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2570ed0: mov    QWORD PTR [rbx+0x20],0x0
    0x2570ed8: add    rsp,0x8
    0x2570edc: pop    rbx
    0x2570edd: pop    r14
    0x2570edf: ret
    0x2570ee0: mov    r14,rax
    0x2570ee3: mov    rdi,rbx
    0x2570ee6: call   1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    0x2570eeb: mov    rdi,r14
    0x2570eee: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2570ea0";
}
// XP2 pending 0x2570fd0
GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity>::~CollectionFactory() {
    /* XP2 assembly
    0x2570fd0: push   rbx
    0x2570fd1: mov    rbx,rdi
    0x2570fd4: mov    rax,QWORD PTR [rip+0x1598da5]        # 3b09d80 <vtable for GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity>+0x78c48>
    0x2570fdb: add    rax,0x10
    0x2570fdf: mov    QWORD PTR [rbx],rax
    0x2570fe2: lea    rdi,[rbx+0x10]
    0x2570fe6: call   1f53e70 <std::__1::__vector_base<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::~__vector_base()@plt>
    0x2570feb: mov    rdi,rbx
    0x2570fee: pop    rbx
    0x2570fef: jmp    1ec2b40 <GameEffects::IModifierCollectionFactory::~IModifierCollectionFactory()@plt>
    */
    throw "TODO: reconstruct 0x2570fd0";
}
// XP2 pending 0x2571000
GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity>::~CollectionFactory() {
    /* XP2 assembly
    0x2571000: push   rbx
    0x2571001: mov    rbx,rdi
    0x2571004: call   1f3a2f0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity>::~CollectionFactory()@plt>
    0x2571009: mov    rdi,rbx
    0x257100c: pop    rbx
    0x257100d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2571000";
}
// XP2 pending 0x2571020
GameEffects::CollectionTypeId GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity>::GetTypeId() const {
    /* XP2 assembly
    0x2571020: mov    eax,DWORD PTR [rdi+0x8]
    0x2571023: ret
    */
    throw "TODO: reconstruct 0x2571020";
}
// XP2 pending 0x2571030
const char * GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity>::GetTypeName() const {
    /* XP2 assembly
    0x2571030: lea    rax,[rip+0x92ca65]        # 2e9da9c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x836c>
    0x2571037: ret
    */
    throw "TODO: reconstruct 0x2571030";
}
// XP2 pending 0x2571040
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity>::GetTypeInfo(GameEffects::TypeInfo & info) const {
    /* XP2 assembly
    0x2571040: ret
    */
    throw "TODO: reconstruct 0x2571040";
}
// XP2 pending 0x2571050
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity>::Create(const GameEffects::CollectionParameters & params) {
    /* XP2 assembly
    0x2571050: push   r15
    0x2571052: push   r14
    0x2571054: push   r12
    0x2571056: push   rbx
    0x2571057: sub    rsp,0x58
    0x257105b: mov    r15,rdx
    0x257105e: mov    r14,rsi
    0x2571061: mov    rbx,rdi
    0x2571064: mov    rdi,QWORD PTR [r15+0x8]
    0x2571068: test   rdi,rdi
    0x257106b: je     25710a8
    0x257106d: mov    rax,QWORD PTR [rdi]
    0x2571070: call   QWORD PTR [rax+0x28]
    0x2571073: lea    rdi,[rsp+0x10]
    0x2571078: mov    rsi,r14
    0x257107b: mov    edx,eax
    0x257107d: call   1f14220 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity>::GetExistingCollection(int) const@plt>
    0x2571082: cmp    QWORD PTR [rsp+0x10],0x0
    0x2571088: je     25710b3
    0x257108a: mov    rax,QWORD PTR [rsp+0x10]
    0x257108f: mov    QWORD PTR [rbx],rax
    0x2571092: mov    rax,QWORD PTR [rsp+0x18]
    0x2571097: mov    QWORD PTR [rbx+0x8],rax
    0x257109b: xorps  xmm0,xmm0
    0x257109e: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25710a3: jmp    2571183
    0x25710a8: xorps  xmm0,xmm0
    0x25710ab: movups XMMWORD PTR [rbx],xmm0
    0x25710ae: jmp    257118d
    0x25710b3: lea    r12,[rsp+0x8]
    0x25710b8: mov    rdi,r12
    0x25710bb: call   1e43620 <GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity>::Allocator()@plt>
    0x25710c0: lea    rdi,[rsp+0x30]
    0x25710c5: mov    rsi,r12
    0x25710c8: call   1f68a70 <std::__1::shared_ptr<GameEffects::Collections::UnitNearestOwnerCity> std::__1::shared_ptr<GameEffects::Collections::UnitNearestOwnerCity>::allocate_shared<GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity>>(GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity> const&)@plt>
    0x25710cd: movaps xmm0,XMMWORD PTR [rsp+0x30]
    0x25710d2: xorps  xmm1,xmm1
    0x25710d5: movaps XMMWORD PTR [rsp+0x30],xmm1
    0x25710da: movaps xmm1,XMMWORD PTR [rsp+0x10]
    0x25710df: movups XMMWORD PTR [rsp+0x48],xmm1
    0x25710e4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x25710e9: lea    rdi,[rsp+0x48]
    0x25710ee: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25710f3: lea    rdi,[rsp+0x30]
    0x25710f8: call   1ea6b40 <std::__1::shared_ptr<GameEffects::Collections::UnitNearestOwnerCity>::~shared_ptr()@plt>
    0x25710fd: mov    rdi,QWORD PTR [rsp+0x10]
    0x2571102: test   rdi,rdi
    0x2571105: je     2571173
    0x2571107: mov    rax,QWORD PTR [rdi]
    0x257110a: mov    rsi,r15
    0x257110d: call   QWORD PTR [rax]
    0x257110f: test   al,al
    0x2571111: je     2571173
    0x2571113: mov    rax,QWORD PTR [rsp+0x10]
    0x2571118: mov    QWORD PTR [rsp+0x20],rax
    0x257111d: mov    rax,QWORD PTR [rsp+0x18]
    0x2571122: mov    QWORD PTR [rsp+0x28],rax
    0x2571127: test   rax,rax
    0x257112a: je     2571135
    0x257112c: lock add QWORD PTR [rax+0x8],0x1
    0x2571135: mov    rdi,QWORD PTR [r15+0x8]
    0x2571139: mov    rax,QWORD PTR [rdi]
    0x257113c: call   QWORD PTR [rax+0x28]
    0x257113f: lea    rsi,[rsp+0x20]
    0x2571144: mov    rdi,r14
    0x2571147: mov    edx,eax
    0x2571149: call   1e33ac0 <GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity>::RegisterExistingCollection(std::__1::shared_ptr<GameEffects::IModifierCollection>, int)@plt>
    0x257114e: lea    rdi,[rsp+0x20]
    0x2571153: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2571158: mov    rax,QWORD PTR [rsp+0x10]
    0x257115d: mov    QWORD PTR [rbx],rax
    0x2571160: mov    rax,QWORD PTR [rsp+0x18]
    0x2571165: mov    QWORD PTR [rbx+0x8],rax
    0x2571169: xorps  xmm0,xmm0
    0x257116c: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2571171: jmp    2571179
    0x2571173: xorps  xmm0,xmm0
    0x2571176: movups XMMWORD PTR [rbx],xmm0
    0x2571179: lea    rdi,[rsp+0x8]
    0x257117e: call   1f44830 <GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity>::~Allocator()@plt>
    0x2571183: lea    rdi,[rsp+0x10]
    0x2571188: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x257118d: mov    rax,rbx
    0x2571190: add    rsp,0x58
    0x2571194: pop    rbx
    0x2571195: pop    r12
    0x2571197: pop    r14
    0x2571199: pop    r15
    0x257119b: ret
    0x257119c: mov    rbx,rax
    0x257119f: lea    rdi,[rsp+0x20]
    0x25711a4: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25711a9: jmp    25711b0
    0x25711ab: jmp    25711ad
    0x25711ad: mov    rbx,rax
    0x25711b0: lea    rdi,[rsp+0x8]
    0x25711b5: call   1f44830 <GameEffects::Memory::Allocator<GameEffects::Collections::UnitNearestOwnerCity>::~Allocator()@plt>
    0x25711ba: lea    rdi,[rsp+0x10]
    0x25711bf: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x25711c4: mov    rdi,rbx
    0x25711c7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2571050";
}
// XP2 pending 0x25711d0
GameEffects::ModifierCollectionReference GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity>::GetExistingCollection(int ownerId) const {
    /* XP2 assembly
    0x25711d0: push   rbp
    0x25711d1: push   r15
    0x25711d3: push   r14
    0x25711d5: push   r12
    0x25711d7: push   rbx
    0x25711d8: sub    rsp,0x10
    0x25711dc: mov    r12d,edx
    0x25711df: mov    r14,rdi
    0x25711e2: mov    rbx,QWORD PTR [rsi+0x10]
    0x25711e6: mov    rbp,QWORD PTR [rsi+0x18]
    0x25711ea: cmp    rbx,rbp
    0x25711ed: je     257122a
    0x25711ef: sub    rbp,rbx
    0x25711f2: add    rbx,0x8
    0x25711f6: mov    r15,rsp
    0x25711f9: nop    DWORD PTR [rax+0x0]
    0x2571200: cmp    DWORD PTR [rbx-0x8],r12d
    0x2571204: jne    2571220
    0x2571206: mov    rdi,r15
    0x2571209: mov    rsi,rbx
    0x257120c: call   1e8dc80 <std::__1::weak_ptr<GameEffects::IModifierCollection>::lock() const@plt>
    0x2571211: cmp    QWORD PTR [rsp],0x0
    0x2571216: jne    2571233
    0x2571218: mov    rdi,r15
    0x257121b: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2571220: add    rbx,0x18
    0x2571224: add    rbp,0xffffffffffffffe8
    0x2571228: jne    2571200
    0x257122a: xorps  xmm0,xmm0
    0x257122d: movups XMMWORD PTR [r14],xmm0
    0x2571231: jmp    2571252
    0x2571233: mov    rax,QWORD PTR [rsp]
    0x2571237: mov    QWORD PTR [r14],rax
    0x257123a: mov    rax,QWORD PTR [rsp+0x8]
    0x257123f: mov    QWORD PTR [r14+0x8],rax
    0x2571243: xorps  xmm0,xmm0
    0x2571246: movaps XMMWORD PTR [rsp],xmm0
    0x257124a: mov    rdi,rsp
    0x257124d: call   1e8e0d0 <std::__1::shared_ptr<GameEffects::IModifierCollection>::~shared_ptr()@plt>
    0x2571252: mov    rax,r14
    0x2571255: add    rsp,0x10
    0x2571259: pop    rbx
    0x257125a: pop    r12
    0x257125c: pop    r14
    0x257125e: pop    r15
    0x2571260: pop    rbp
    0x2571261: ret
    */
    throw "TODO: reconstruct 0x25711d0";
}
// XP2 pending 0x25712b0
void GameEffects::Factories::CollectionFactory<GameEffects::Collections::UnitNearestOwnerCity>::RegisterExistingCollection(GameEffects::ModifierCollectionReference collection, int ownerId) {
    /* XP2 assembly
    0x25712b0: sub    rsp,0x18
    0x25712b4: mov    DWORD PTR [rsp+0x4],edx
    0x25712b8: mov    rax,rsi
    0x25712bb: mov    rcx,QWORD PTR [rdi+0x10]
    0x25712bf: mov    rdx,QWORD PTR [rdi+0x18]
    0x25712c3: cmp    rcx,rdx
    0x25712c6: je     25712ec
    0x25712c8: nop    DWORD PTR [rax+rax*1+0x0]
    0x25712d0: mov    rsi,QWORD PTR [rcx+0x10]
    0x25712d4: test   rsi,rsi
    0x25712d7: je     2571327
    0x25712d9: mov    rsi,QWORD PTR [rsi+0x8]
    0x25712dd: cmp    rsi,0xffffffffffffffff
    0x25712e1: je     2571327
    0x25712e3: add    rcx,0x18
    0x25712e7: cmp    rdx,rcx
    0x25712ea: jne    25712d0
    0x25712ec: mov    rcx,QWORD PTR [rdi+0x18]
    0x25712f0: cmp    rcx,QWORD PTR [rdi+0x20]
    0x25712f4: jae    257137a
    0x25712fa: mov    edx,DWORD PTR [rsp+0x4]
    0x25712fe: mov    DWORD PTR [rcx],edx
    0x2571300: mov    rdx,QWORD PTR [rax]
    0x2571303: mov    QWORD PTR [rcx+0x8],rdx
    0x2571307: mov    rax,QWORD PTR [rax+0x8]
    0x257130b: mov    QWORD PTR [rcx+0x10],rax
    0x257130f: test   rax,rax
    0x2571312: je     257131d
    0x2571314: lock add QWORD PTR [rax+0x10],0x1
    0x257131d: add    QWORD PTR [rdi+0x18],0x18
    0x2571322: add    rsp,0x18
    0x2571326: ret
    0x2571327: mov    edx,DWORD PTR [rsp+0x4]
    0x257132b: mov    DWORD PTR [rcx],edx
    0x257132d: mov    rdx,QWORD PTR [rax]
    0x2571330: mov    QWORD PTR [rsp+0x8],rdx
    0x2571335: mov    rax,QWORD PTR [rax+0x8]
    0x2571339: mov    QWORD PTR [rsp+0x10],rax
    0x257133e: test   rax,rax
    0x2571341: je     257134c
    0x2571343: lock add QWORD PTR [rax+0x10],0x1
    0x257134c: mov    rax,QWORD PTR [rcx+0x8]
    0x2571350: mov    QWORD PTR [rsp+0x8],rax
    0x2571355: mov    QWORD PTR [rcx+0x8],rdx
    0x2571359: mov    rax,QWORD PTR [rsp+0x10]
    0x257135e: mov    rdx,QWORD PTR [rcx+0x10]
    0x2571362: mov    QWORD PTR [rsp+0x10],rdx
    0x2571367: mov    QWORD PTR [rcx+0x10],rax
    0x257136b: lea    rdi,[rsp+0x8]
    0x2571370: call   1f89750 <std::__1::weak_ptr<GameEffects::IModifierCollection>::~weak_ptr()@plt>
    0x2571375: add    rsp,0x18
    0x2571379: ret
    0x257137a: add    rdi,0x10
    0x257137e: lea    rsi,[rsp+0x4]
    0x2571383: mov    rdx,rax
    0x2571386: call   1e6a7f0 <void std::__1::vector<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> >, std::__1::allocator<std::__1::tuple<int, std::__1::weak_ptr<GameEffects::IModifierCollection> > > >::__emplace_back_slow_path<int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&>(int&, std::__1::shared_ptr<GameEffects::IModifierCollection>&)@plt>
    0x257138b: add    rsp,0x18
    0x257138f: ret
    */
    throw "TODO: reconstruct 0x25712b0";
}
#endif // XP2 scaffold
