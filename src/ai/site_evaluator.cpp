
#if 0 // XP2 scaffold
// GameCore::AI::CitySiteEvaluation
// XP2 pending 0x2103770
GameCore::AI::CitySiteEvaluation::~CitySiteEvaluation() {
    /* XP2 assembly
    0x2103770: push   rbx
    0x2103771: mov    rbx,rdi
    0x2103774: lea    rdi,[rbx+0x70]
    0x2103778: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x210377d: lea    rdi,[rbx+0x58]
    0x2103781: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2103786: lea    rdi,[rbx+0x40]
    0x210378a: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x210378f: lea    rdi,[rbx+0x28]
    0x2103793: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2103798: add    rbx,0x10
    0x210379c: mov    rdi,rbx
    0x210379f: pop    rbx
    0x21037a0: jmp    1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2103770";
}
// XP2 pending 0x2112ee0
GameCore::AI::CitySiteEvaluation & GameCore::AI::CitySiteEvaluation::operator=(const GameCore::AI::CitySiteEvaluation &) {
    /* XP2 assembly
    0x2112ee0: push   r14
    0x2112ee2: push   rbx
    0x2112ee3: push   rax
    0x2112ee4: mov    rbx,rsi
    0x2112ee7: mov    r14,rdi
    0x2112eea: mov    eax,DWORD PTR [rbx+0x8]
    0x2112eed: mov    DWORD PTR [r14+0x8],eax
    0x2112ef1: mov    rax,QWORD PTR [rbx]
    0x2112ef4: mov    QWORD PTR [r14],rax
    0x2112ef7: lea    rdi,[r14+0x10]
    0x2112efb: lea    rsi,[rbx+0x10]
    0x2112eff: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2112f04: lea    rdi,[r14+0x28]
    0x2112f08: lea    rsi,[rbx+0x28]
    0x2112f0c: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2112f11: lea    rdi,[r14+0x40]
    0x2112f15: lea    rsi,[rbx+0x40]
    0x2112f19: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2112f1e: lea    rdi,[r14+0x58]
    0x2112f22: lea    rsi,[rbx+0x58]
    0x2112f26: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2112f2b: lea    rdi,[r14+0x70]
    0x2112f2f: add    rbx,0x70
    0x2112f33: mov    rsi,rbx
    0x2112f36: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2112f3b: mov    rax,r14
    0x2112f3e: add    rsp,0x8
    0x2112f42: pop    rbx
    0x2112f43: pop    r14
    0x2112f45: ret
    */
    throw "TODO: reconstruct 0x2112ee0";
}
// XP2 pending 0x2129e00
GameCore::AI::CitySiteEvaluation::CitySiteEvaluation(GameCore::AI::CitySiteEvaluation &&) {
    /* XP2 assembly
    0x2129e00: push   rbp
    0x2129e01: push   r15
    0x2129e03: push   r14
    0x2129e05: push   r13
    0x2129e07: push   r12
    0x2129e09: push   rbx
    0x2129e0a: push   rax
    0x2129e0b: mov    r13,rsi
    0x2129e0e: mov    rbx,rdi
    0x2129e11: mov    eax,DWORD PTR [r13+0x8]
    0x2129e15: mov    DWORD PTR [rbx+0x8],eax
    0x2129e18: mov    rax,QWORD PTR [r13+0x0]
    0x2129e1c: mov    QWORD PTR [rbx],rax
    0x2129e1f: lea    r14,[rbx+0x10]
    0x2129e23: lea    rsi,[r13+0x10]
    0x2129e27: mov    rdi,r14
    0x2129e2a: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2129e2f: lea    r15,[rbx+0x28]
    0x2129e33: lea    rsi,[r13+0x28]
    0x2129e37: mov    rdi,r15
    0x2129e3a: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2129e3f: lea    r12,[rbx+0x40]
    0x2129e43: lea    rsi,[r13+0x40]
    0x2129e47: mov    rdi,r12
    0x2129e4a: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2129e4f: lea    rbp,[rbx+0x58]
    0x2129e53: lea    rsi,[r13+0x58]
    0x2129e57: mov    rdi,rbp
    0x2129e5a: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2129e5f: add    rbx,0x70
    0x2129e63: add    r13,0x70
    0x2129e67: mov    rdi,rbx
    0x2129e6a: mov    rsi,r13
    0x2129e6d: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2129e72: add    rsp,0x8
    0x2129e76: pop    rbx
    0x2129e77: pop    r12
    0x2129e79: pop    r13
    0x2129e7b: pop    r14
    0x2129e7d: pop    r15
    0x2129e7f: pop    rbp
    0x2129e80: ret
    0x2129e81: mov    rbx,rax
    0x2129e84: mov    rdi,rbp
    0x2129e87: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2129e8c: jmp    2129e91
    0x2129e8e: mov    rbx,rax
    0x2129e91: mov    rdi,r12
    0x2129e94: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2129e99: jmp    2129e9e
    0x2129e9b: mov    rbx,rax
    0x2129e9e: mov    rdi,r15
    0x2129ea1: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2129ea6: jmp    2129eab
    0x2129ea8: mov    rbx,rax
    0x2129eab: mov    rdi,r14
    0x2129eae: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2129eb3: mov    rdi,rbx
    0x2129eb6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2129e00";
}
// XP2 pending 0x212a010
GameCore::AI::CitySiteEvaluation::CitySiteEvaluation(const GameCore::AI::CitySiteEvaluation &) {
    /* XP2 assembly
    0x212a010: push   rbp
    0x212a011: push   r15
    0x212a013: push   r14
    0x212a015: push   r13
    0x212a017: push   r12
    0x212a019: push   rbx
    0x212a01a: push   rax
    0x212a01b: mov    r13,rsi
    0x212a01e: mov    rbx,rdi
    0x212a021: mov    eax,DWORD PTR [r13+0x8]
    0x212a025: mov    DWORD PTR [rbx+0x8],eax
    0x212a028: mov    rax,QWORD PTR [r13+0x0]
    0x212a02c: mov    QWORD PTR [rbx],rax
    0x212a02f: lea    r14,[rbx+0x10]
    0x212a033: lea    rsi,[r13+0x10]
    0x212a037: mov    rdi,r14
    0x212a03a: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x212a03f: lea    r15,[rbx+0x28]
    0x212a043: lea    rsi,[r13+0x28]
    0x212a047: mov    rdi,r15
    0x212a04a: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x212a04f: lea    r12,[rbx+0x40]
    0x212a053: lea    rsi,[r13+0x40]
    0x212a057: mov    rdi,r12
    0x212a05a: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x212a05f: lea    rbp,[rbx+0x58]
    0x212a063: lea    rsi,[r13+0x58]
    0x212a067: mov    rdi,rbp
    0x212a06a: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x212a06f: add    rbx,0x70
    0x212a073: add    r13,0x70
    0x212a077: mov    rdi,rbx
    0x212a07a: mov    rsi,r13
    0x212a07d: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x212a082: add    rsp,0x8
    0x212a086: pop    rbx
    0x212a087: pop    r12
    0x212a089: pop    r13
    0x212a08b: pop    r14
    0x212a08d: pop    r15
    0x212a08f: pop    rbp
    0x212a090: ret
    0x212a091: mov    rbx,rax
    0x212a094: mov    rdi,rbp
    0x212a097: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212a09c: jmp    212a0a1
    0x212a09e: mov    rbx,rax
    0x212a0a1: mov    rdi,r12
    0x212a0a4: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212a0a9: jmp    212a0ae
    0x212a0ab: mov    rbx,rax
    0x212a0ae: mov    rdi,r15
    0x212a0b1: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212a0b6: jmp    212a0bb
    0x212a0b8: mov    rbx,rax
    0x212a0bb: mov    rdi,r14
    0x212a0be: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212a0c3: mov    rdi,rbx
    0x212a0c6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x212a010";
}
// XP2 pending 0x2192520
GameCore::AI::CitySiteEvaluation::CitySiteEvaluation() {
    /* XP2 assembly
    0x2192520: push   rbp
    0x2192521: push   r15
    0x2192523: push   r14
    0x2192525: push   r13
    0x2192527: push   r12
    0x2192529: push   rbx
    0x219252a: push   rax
    0x219252b: mov    rbx,rdi
    0x219252e: mov    QWORD PTR [rbx+0x4],0x0
    0x2192536: lea    r14,[rbx+0x10]
    0x219253a: mov    rdi,r14
    0x219253d: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2192542: lea    r15,[rbx+0x28]
    0x2192546: mov    rdi,r15
    0x2192549: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x219254e: lea    r12,[rbx+0x40]
    0x2192552: mov    rdi,r12
    0x2192555: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x219255a: lea    r13,[rbx+0x58]
    0x219255e: mov    rdi,r13
    0x2192561: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2192566: add    rbx,0x70
    0x219256a: mov    rdi,rbx
    0x219256d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2192572: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2192577: mov    rdi,rax
    0x219257a: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x219257f: mov    DWORD PTR [rsp+0x4],0x0
    0x2192587: lea    rdx,[rsp+0x4]
    0x219258c: mov    rdi,r15
    0x219258f: mov    esi,eax
    0x2192591: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2192596: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x219259b: mov    rdi,rax
    0x219259e: call   1ea1ad0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::GetCount() const@plt>
    0x21925a3: mov    DWORD PTR [rsp+0x4],0x0
    0x21925ab: lea    rdx,[rsp+0x4]
    0x21925b0: mov    rdi,r12
    0x21925b3: mov    esi,eax
    0x21925b5: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x21925ba: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x21925bf: mov    rdi,rax
    0x21925c2: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x21925c7: mov    DWORD PTR [rsp+0x4],0x0
    0x21925cf: lea    rdx,[rsp+0x4]
    0x21925d4: mov    rdi,r14
    0x21925d7: mov    esi,eax
    0x21925d9: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x21925de: mov    DWORD PTR [rsp+0x4],0x0
    0x21925e6: lea    rdx,[rsp+0x4]
    0x21925eb: mov    esi,0x3
    0x21925f0: mov    rdi,r13
    0x21925f3: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x21925f8: add    rsp,0x8
    0x21925fc: pop    rbx
    0x21925fd: pop    r12
    0x21925ff: pop    r13
    0x2192601: pop    r14
    0x2192603: pop    r15
    0x2192605: pop    rbp
    0x2192606: ret
    0x2192607: jmp    2192623
    0x2192609: jmp    2192623
    0x219260b: jmp    2192623
    0x219260d: jmp    2192623
    0x219260f: mov    rbp,rax
    0x2192612: jmp    219262e
    0x2192614: mov    rbp,rax
    0x2192617: jmp    2192636
    0x2192619: mov    rbp,rax
    0x219261c: jmp    219263e
    0x219261e: mov    rbp,rax
    0x2192621: jmp    2192646
    0x2192623: mov    rbp,rax
    0x2192626: mov    rdi,rbx
    0x2192629: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x219262e: mov    rdi,r13
    0x2192631: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2192636: mov    rdi,r12
    0x2192639: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x219263e: mov    rdi,r15
    0x2192641: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2192646: mov    rdi,r14
    0x2192649: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x219264e: mov    rdi,rbp
    0x2192651: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2192520";
}
// XP2 pending 0x21131d0
void GameCore::AI::CitySiteEvaluation::Initialize(int i) {
    /* XP2 assembly
    0x21131d0: mov    DWORD PTR [rdi],esi
    0x21131d2: ret
    */
    throw "TODO: reconstruct 0x21131d0";
}
// XP2 pending 0x2192660
void GameCore::AI::CitySiteEvaluation::AddSubValue(int value, const String::Basic & subType) {
    /* XP2 assembly
    0x2192660: push   rbp
    0x2192661: push   r15
    0x2192663: push   r14
    0x2192665: push   r13
    0x2192667: push   r12
    0x2192669: push   rbx
    0x219266a: push   rax
    0x219266b: mov    rbp,rdx
    0x219266e: mov    r14d,esi
    0x2192671: mov    r13,rdi
    0x2192674: mov    eax,DWORD PTR [r13+0x0]
    0x2192678: mov    rcx,QWORD PTR [rip+0x197ccc1]        # 3b0f340 <GameCore::AI::YIELD_TOTAL-0xf1478>
    0x219267f: cmp    eax,DWORD PTR [rcx]
    0x2192681: je     21926d2
    0x2192683: mov    rcx,QWORD PTR [rip+0x197e39e]        # 3b10a28 <GameCore::AI::YIELD_INNER-0xefd8c>
    0x219268a: cmp    eax,DWORD PTR [rcx]
    0x219268c: je     21926d2
    0x219268e: mov    rcx,QWORD PTR [rip+0x19830b3]        # 3b15748 <GameCore::AI::SPECIFIC_RESOURCE-0xeb07c>
    0x2192695: cmp    eax,DWORD PTR [rcx]
    0x2192697: jne    2192721
    0x219269d: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x21926a2: mov    rbx,rax
    0x21926a5: mov    rdi,rbp
    0x21926a8: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21926ad: mov    rdi,rax
    0x21926b0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21926b5: mov    rdi,rbx
    0x21926b8: mov    esi,eax
    0x21926ba: call   1f88380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::Find(unsigned int) const@plt>
    0x21926bf: test   rax,rax
    0x21926c2: je     2192712
    0x21926c4: add    r13,0x28
    0x21926c8: mov    rdi,rax
    0x21926cb: call   1f90ed0 <GameCore::Definition::Resource::GetCollectionIndex() const@plt>
    0x21926d0: jmp    2192705
    0x21926d2: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x21926d7: mov    rbx,rax
    0x21926da: mov    rdi,rbp
    0x21926dd: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21926e2: mov    rdi,rax
    0x21926e5: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21926ea: mov    rdi,rbx
    0x21926ed: mov    esi,eax
    0x21926ef: call   1ecb780 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::Find(unsigned int) const@plt>
    0x21926f4: test   rax,rax
    0x21926f7: je     2192712
    0x21926f9: add    r13,0x10
    0x21926fd: mov    rdi,rax
    0x2192700: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x2192705: mov    esi,eax
    0x2192707: mov    rdi,r13
    0x219270a: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x219270f: add    DWORD PTR [rax],r14d
    0x2192712: add    rsp,0x8
    0x2192716: pop    rbx
    0x2192717: pop    r12
    0x2192719: pop    r13
    0x219271b: pop    r14
    0x219271d: pop    r15
    0x219271f: pop    rbp
    0x2192720: ret
    0x2192721: mov    rcx,QWORD PTR [rip+0x198d4e8]        # 3b1fc10 <GameCore::AI::SPECIFIC_FEATURE-0xe0bb8>
    0x2192728: cmp    eax,DWORD PTR [rcx]
    0x219272a: jne    21927d0
    0x2192730: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2192735: mov    rbx,rax
    0x2192738: mov    rdi,rbp
    0x219273b: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2192740: mov    rdi,rax
    0x2192743: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2192748: mov    rdi,rbx
    0x219274b: mov    esi,eax
    0x219274d: call   1e6f930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::Find(unsigned int) const@plt>
    0x2192752: mov    r15,rax
    0x2192755: test   r15,r15
    0x2192758: je     2192712
    0x219275a: mov    rdi,r15
    0x219275d: call   1f6e5e0 <GameCore::Definition::Feature::IsNaturalWonder() const@plt>
    0x2192762: test   al,al
    0x2192764: je     219280c
    0x219276a: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x219276f: mov    rbx,rax
    0x2192772: mov    rdi,rbx
    0x2192775: call   1ecbf10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::begin() const@plt>
    0x219277a: mov    rbp,rax
    0x219277d: mov    rdi,rbx
    0x2192780: call   1e48860 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::end() const@plt>
    0x2192785: mov    r12,rax
    0x2192788: cmp    rbp,r12
    0x219278b: je     2192712
    0x219278d: add    r13,0x40
    0x2192791: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21927a0: mov    rdi,QWORD PTR [rbp+0x0]
    0x21927a4: call   1f6e5e0 <GameCore::Definition::Feature::IsNaturalWonder() const@plt>
    0x21927a9: test   al,al
    0x21927ab: je     21927c2
    0x21927ad: mov    rdi,r15
    0x21927b0: call   1f6d570 <GameCore::Definition::Feature::GetCollectionIndex() const@plt>
    0x21927b5: mov    esi,eax
    0x21927b7: mov    rdi,r13
    0x21927ba: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21927bf: add    DWORD PTR [rax],r14d
    0x21927c2: add    rbp,0x8
    0x21927c6: cmp    r12,rbp
    0x21927c9: jne    21927a0
    0x21927cb: jmp    2192712
    0x21927d0: mov    rcx,QWORD PTR [rip+0x1983c11]        # 3b163e8 <GameCore::AI::RESOURCE_CLASS-0xea3e4>
    0x21927d7: cmp    eax,DWORD PTR [rcx]
    0x21927d9: jne    2192712
    0x21927df: mov    rdi,rbp
    0x21927e2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21927e7: mov    rdi,rax
    0x21927ea: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21927ef: mov    ebp,eax
    0x21927f1: lea    rdi,[rip+0xc95a05]        # 2e281fd <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x3bd>
    0x21927f8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21927fd: cmp    ebp,eax
    0x21927ff: jne    219281d
    0x2192801: add    r13,0x58
    0x2192805: xor    esi,esi
    0x2192807: jmp    2192707
    0x219280c: add    r13,0x40
    0x2192810: mov    rdi,r15
    0x2192813: call   1f6d570 <GameCore::Definition::Feature::GetCollectionIndex() const@plt>
    0x2192818: jmp    2192705
    0x219281d: lea    rdi,[rip+0xc75f84]        # 2e087a8 <typeinfo name for GameCore::AI::StateVector+0x8f8>
    0x2192824: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2192829: cmp    ebp,eax
    0x219282b: jne    219283b
    0x219282d: add    r13,0x58
    0x2192831: mov    esi,0x1
    0x2192836: jmp    2192707
    0x219283b: lea    rdi,[rip+0xc78773]        # 2e0afb5 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x215>
    0x2192842: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2192847: cmp    ebp,eax
    0x2192849: jne    2192712
    0x219284f: add    r13,0x58
    0x2192853: mov    esi,0x2
    0x2192858: jmp    2192707
    */
    throw "TODO: reconstruct 0x2192660";
}
// XP2 pending 0x2191fa0
AutoVariableString GameCore::AI::CitySiteEvaluation::toString() const {
    /* XP2 assembly
    0x2191fa0: push   r14
    0x2191fa2: push   rbx
    0x2191fa3: push   rax
    0x2191fa4: mov    r14,rsi
    0x2191fa7: mov    rbx,rdi
    0x2191faa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2191faf: mov    esi,0x40
    0x2191fb4: mov    rdi,rbx
    0x2191fb7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2191fbc: mov    edx,DWORD PTR [r14]
    0x2191fbf: mov    ecx,DWORD PTR [r14+0x4]
    0x2191fc3: mov    r8d,DWORD PTR [r14+0x8]
    0x2191fc7: lea    rsi,[rip+0xc9d7f1]        # 2e2f7bf <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x12f>
    0x2191fce: xor    eax,eax
    0x2191fd0: mov    rdi,rbx
    0x2191fd3: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2191fd8: lea    rsi,[r14+0x10]
    0x2191fdc: mov    rdi,rbx
    0x2191fdf: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2191fe4: lea    rsi,[rip+0xc9d803]        # 2e2f7ee <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x15e>
    0x2191feb: mov    rdi,rbx
    0x2191fee: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x2191ff3: lea    rsi,[r14+0x28]
    0x2191ff7: mov    rdi,rbx
    0x2191ffa: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2191fff: lea    rsi,[rip+0xc9d7f4]        # 2e2f7fa <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x16a>
    0x2192006: mov    rdi,rbx
    0x2192009: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x219200e: lea    rsi,[r14+0x40]
    0x2192012: mov    rdi,rbx
    0x2192015: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x219201a: lea    rsi,[rip+0xc9d7e4]        # 2e2f805 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x175>
    0x2192021: mov    rdi,rbx
    0x2192024: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x2192029: add    r14,0x58
    0x219202d: mov    rdi,rbx
    0x2192030: mov    rsi,r14
    0x2192033: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2192038: mov    rax,rbx
    0x219203b: add    rsp,0x8
    0x219203f: pop    rbx
    0x2192040: pop    r14
    0x2192042: ret
    0x2192043: mov    r14,rax
    0x2192046: mov    rdi,rbx
    0x2192049: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x219204e: mov    rdi,r14
    0x2192051: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2191fa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PlotEvaluation
// XP2 pending 0x2128110
GameCore::AI::PlotEvaluation::PlotEvaluation() {
    /* XP2 assembly
    0x2128110: push   rbp
    0x2128111: push   r15
    0x2128113: push   r14
    0x2128115: push   r13
    0x2128117: push   r12
    0x2128119: push   rbx
    0x212811a: push   rax
    0x212811b: mov    rbx,rdi
    0x212811e: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2128123: lea    r14,[rbx+0x10]
    0x2128127: mov    rdi,r14
    0x212812a: call   1f15d20 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::IndexList()@plt>
    0x212812f: lea    r15,[rbx+0x30]
    0x2128133: mov    rdi,r15
    0x2128136: call   1f15d20 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::IndexList()@plt>
    0x212813b: lea    r12,[rbx+0x50]
    0x212813f: mov    rdi,r12
    0x2128142: call   1eed3a0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::IndexList()@plt>
    0x2128147: lea    r13,[rbx+0x88]
    0x212814e: mov    rdi,r13
    0x2128151: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2128156: lea    rbp,[rbx+0xa0]
    0x212815d: mov    rdi,rbp
    0x2128160: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2128165: lea    rdi,[rbx+0xb8]
    0x212816c: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2128171: add    rbx,0xd0
    0x2128178: mov    rdi,rbx
    0x212817b: add    rsp,0x8
    0x212817f: pop    rbx
    0x2128180: pop    r12
    0x2128182: pop    r13
    0x2128184: pop    r14
    0x2128186: pop    r15
    0x2128188: pop    rbp
    0x2128189: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x212818e: mov    rbx,rax
    0x2128191: mov    rdi,rbp
    0x2128194: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2128199: jmp    212819e
    0x212819b: mov    rbx,rax
    0x212819e: mov    rdi,r13
    0x21281a1: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21281a6: jmp    21281ab
    0x21281a8: mov    rbx,rax
    0x21281ab: mov    rdi,r12
    0x21281ae: call   1f9de40 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::~IndexList()@plt>
    0x21281b3: jmp    21281b8
    0x21281b5: mov    rbx,rax
    0x21281b8: mov    rdi,r15
    0x21281bb: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x21281c0: jmp    21281c5
    0x21281c2: mov    rbx,rax
    0x21281c5: mov    rdi,r14
    0x21281c8: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x21281cd: mov    rdi,rbx
    0x21281d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2128110";
}
// XP2 pending 0x21282f0
GameCore::AI::PlotEvaluation::~PlotEvaluation() {
    /* XP2 assembly
    0x21282f0: push   rbx
    0x21282f1: mov    rbx,rdi
    0x21282f4: lea    rdi,[rbx+0xb8]
    0x21282fb: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2128300: lea    rdi,[rbx+0xa0]
    0x2128307: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212830c: lea    rdi,[rbx+0x88]
    0x2128313: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2128318: lea    rdi,[rbx+0x50]
    0x212831c: call   1f9de40 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::~IndexList()@plt>
    0x2128321: lea    rdi,[rbx+0x30]
    0x2128325: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x212832a: add    rbx,0x10
    0x212832e: mov    rdi,rbx
    0x2128331: pop    rbx
    0x2128332: jmp    1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    */
    throw "TODO: reconstruct 0x21282f0";
}
// XP2 pending 0x212ca90
GameCore::AI::PlotEvaluation::PlotEvaluation(GameCore::AI::PlotEvaluation &&) {
    /* XP2 assembly
    0x212ca90: push   rbp
    0x212ca91: push   r15
    0x212ca93: push   r14
    0x212ca95: push   r13
    0x212ca97: push   r12
    0x212ca99: push   rbx
    0x212ca9a: sub    rsp,0x18
    0x212ca9e: mov    r13,rsi
    0x212caa1: mov    rbx,rdi
    0x212caa4: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x212caa9: mov    eax,DWORD PTR [r13+0x8]
    0x212caad: mov    DWORD PTR [rbx+0x8],eax
    0x212cab0: lea    rdi,[rbx+0x10]
    0x212cab4: lea    rsi,[r13+0x10]
    0x212cab8: mov    QWORD PTR [rsp+0x10],rdi
    0x212cabd: call   1e77210 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>&&)@plt>
    0x212cac2: lea    rbp,[rbx+0x30]
    0x212cac6: lea    rsi,[r13+0x30]
    0x212caca: mov    rdi,rbp
    0x212cacd: call   1e77210 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>&&)@plt>
    0x212cad2: lea    r12,[rbx+0x50]
    0x212cad6: lea    rsi,[r13+0x50]
    0x212cada: mov    rdi,r12
    0x212cadd: mov    QWORD PTR [rsp+0x8],rbp
    0x212cae2: call   1f4cf50 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>&&)@plt>
    0x212cae7: mov    rax,QWORD PTR [r13+0x80]
    0x212caee: mov    QWORD PTR [rbx+0x80],rax
    0x212caf5: movups xmm0,XMMWORD PTR [r13+0x70]
    0x212cafa: movups XMMWORD PTR [rbx+0x70],xmm0
    0x212cafe: lea    rbp,[rbx+0x88]
    0x212cb05: lea    rsi,[r13+0x88]
    0x212cb0c: mov    rdi,rbp
    0x212cb0f: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x212cb14: lea    r14,[rbx+0xa0]
    0x212cb1b: lea    rsi,[r13+0xa0]
    0x212cb22: mov    rdi,r14
    0x212cb25: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x212cb2a: lea    r15,[rbx+0xb8]
    0x212cb31: lea    rsi,[r13+0xb8]
    0x212cb38: mov    rdi,r15
    0x212cb3b: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x212cb40: add    rbx,0xd0
    0x212cb47: add    r13,0xd0
    0x212cb4e: mov    rdi,rbx
    0x212cb51: mov    rsi,r13
    0x212cb54: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x212cb59: add    rsp,0x18
    0x212cb5d: pop    rbx
    0x212cb5e: pop    r12
    0x212cb60: pop    r13
    0x212cb62: pop    r14
    0x212cb64: pop    r15
    0x212cb66: pop    rbp
    0x212cb67: ret
    0x212cb68: mov    rbx,rax
    0x212cb6b: mov    rdi,r15
    0x212cb6e: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212cb73: jmp    212cb78
    0x212cb75: mov    rbx,rax
    0x212cb78: mov    rdi,r14
    0x212cb7b: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212cb80: jmp    212cb85
    0x212cb82: mov    rbx,rax
    0x212cb85: mov    rdi,rbp
    0x212cb88: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212cb8d: jmp    212cb92
    0x212cb8f: mov    rbx,rax
    0x212cb92: mov    rdi,r12
    0x212cb95: call   1f9de40 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::~IndexList()@plt>
    0x212cb9a: jmp    212cb9f
    0x212cb9c: mov    rbx,rax
    0x212cb9f: mov    rdi,QWORD PTR [rsp+0x8]
    0x212cba4: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x212cba9: mov    rdi,QWORD PTR [rsp+0x10]
    0x212cbae: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x212cbb3: mov    rdi,rbx
    0x212cbb6: call   1f76d40 <_Unwind_Resume@plt>
    0x212cbbb: mov    rbx,rax
    0x212cbbe: jmp    212cba9
    */
    throw "TODO: reconstruct 0x212ca90";
}
// XP2 pending 0x2133f70
GameCore::AI::PlotEvaluation::PlotEvaluation(const GameCore::AI::PlotEvaluation &) {
    /* XP2 assembly
    0x2133f70: push   rbp
    0x2133f71: push   r15
    0x2133f73: push   r14
    0x2133f75: push   r13
    0x2133f77: push   r12
    0x2133f79: push   rbx
    0x2133f7a: sub    rsp,0x18
    0x2133f7e: mov    r13,rsi
    0x2133f81: mov    rbx,rdi
    0x2133f84: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2133f89: mov    eax,DWORD PTR [r13+0x8]
    0x2133f8d: mov    DWORD PTR [rbx+0x8],eax
    0x2133f90: lea    rdi,[rbx+0x10]
    0x2133f94: lea    rsi,[r13+0x10]
    0x2133f98: mov    QWORD PTR [rsp+0x10],rdi
    0x2133f9d: call   1ec7d30 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    0x2133fa2: lea    rbp,[rbx+0x30]
    0x2133fa6: lea    rsi,[r13+0x30]
    0x2133faa: mov    rdi,rbp
    0x2133fad: call   1ec7d30 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    0x2133fb2: lea    r12,[rbx+0x50]
    0x2133fb6: lea    rsi,[r13+0x50]
    0x2133fba: mov    rdi,r12
    0x2133fbd: mov    QWORD PTR [rsp+0x8],rbp
    0x2133fc2: call   1ea7830 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void> const&)@plt>
    0x2133fc7: mov    rax,QWORD PTR [r13+0x80]
    0x2133fce: mov    QWORD PTR [rbx+0x80],rax
    0x2133fd5: movups xmm0,XMMWORD PTR [r13+0x70]
    0x2133fda: movups XMMWORD PTR [rbx+0x70],xmm0
    0x2133fde: lea    rbp,[rbx+0x88]
    0x2133fe5: lea    rsi,[r13+0x88]
    0x2133fec: mov    rdi,rbp
    0x2133fef: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2133ff4: lea    r14,[rbx+0xa0]
    0x2133ffb: lea    rsi,[r13+0xa0]
    0x2134002: mov    rdi,r14
    0x2134005: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x213400a: lea    r15,[rbx+0xb8]
    0x2134011: lea    rsi,[r13+0xb8]
    0x2134018: mov    rdi,r15
    0x213401b: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2134020: add    rbx,0xd0
    0x2134027: add    r13,0xd0
    0x213402e: mov    rdi,rbx
    0x2134031: mov    rsi,r13
    0x2134034: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2134039: add    rsp,0x18
    0x213403d: pop    rbx
    0x213403e: pop    r12
    0x2134040: pop    r13
    0x2134042: pop    r14
    0x2134044: pop    r15
    0x2134046: pop    rbp
    0x2134047: ret
    0x2134048: mov    rbx,rax
    0x213404b: mov    rdi,r15
    0x213404e: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2134053: jmp    2134058
    0x2134055: mov    rbx,rax
    0x2134058: mov    rdi,r14
    0x213405b: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2134060: jmp    2134065
    0x2134062: mov    rbx,rax
    0x2134065: mov    rdi,rbp
    0x2134068: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x213406d: jmp    2134072
    0x213406f: mov    rbx,rax
    0x2134072: mov    rdi,r12
    0x2134075: call   1f9de40 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::~IndexList()@plt>
    0x213407a: jmp    213407f
    0x213407c: mov    rbx,rax
    0x213407f: mov    rdi,QWORD PTR [rsp+0x8]
    0x2134084: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x2134089: mov    rdi,QWORD PTR [rsp+0x10]
    0x213408e: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x2134093: mov    rdi,rbx
    0x2134096: call   1f76d40 <_Unwind_Resume@plt>
    0x213409b: mov    rbx,rax
    0x213409e: jmp    2134089
    */
    throw "TODO: reconstruct 0x2133f70";
}
// XP2 pending 0x2195260
GameCore::AI::PlotEvaluation & GameCore::AI::PlotEvaluation::operator=(GameCore::AI::PlotEvaluation &&) {
    /* XP2 assembly
    0x2195260: push   r14
    0x2195262: push   rbx
    0x2195263: push   rax
    0x2195264: mov    rbx,rsi
    0x2195267: mov    r14,rdi
    0x219526a: mov    rax,QWORD PTR [rbx]
    0x219526d: mov    QWORD PTR [r14],rax
    0x2195270: mov    eax,DWORD PTR [rbx+0x8]
    0x2195273: mov    DWORD PTR [r14+0x8],eax
    0x2195277: lea    rdi,[r14+0x10]
    0x219527b: lea    rsi,[rbx+0x10]
    0x219527f: call   1ee6210 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>&&)@plt>
    0x2195284: lea    rdi,[r14+0x30]
    0x2195288: lea    rsi,[rbx+0x30]
    0x219528c: call   1ee6210 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>&&)@plt>
    0x2195291: lea    rdi,[r14+0x50]
    0x2195295: lea    rsi,[rbx+0x50]
    0x2195299: call   1e92820 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>&&)@plt>
    0x219529e: movups xmm0,XMMWORD PTR [rbx+0x70]
    0x21952a2: movups XMMWORD PTR [r14+0x70],xmm0
    0x21952a7: mov    rax,QWORD PTR [rbx+0x80]
    0x21952ae: mov    QWORD PTR [r14+0x80],rax
    0x21952b5: lea    rdi,[r14+0x88]
    0x21952bc: lea    rsi,[rbx+0x88]
    0x21952c3: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x21952c8: lea    rdi,[r14+0xa0]
    0x21952cf: lea    rsi,[rbx+0xa0]
    0x21952d6: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x21952db: lea    rdi,[r14+0xb8]
    0x21952e2: lea    rsi,[rbx+0xb8]
    0x21952e9: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x21952ee: lea    rdi,[r14+0xd0]
    0x21952f5: add    rbx,0xd0
    0x21952fc: mov    rsi,rbx
    0x21952ff: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2195304: mov    rax,r14
    0x2195307: add    rsp,0x8
    0x219530b: pop    rbx
    0x219530c: pop    r14
    0x219530e: ret
    */
    throw "TODO: reconstruct 0x2195260";
}
// XP2 pending 0x2192370
void GameCore::AI::PlotEvaluation::Initialize() {
    /* XP2 assembly
    0x2192370: push   rbp
    0x2192371: push   r14
    0x2192373: push   rbx
    0x2192374: sub    rsp,0x10
    0x2192378: mov    rbx,rdi
    0x219237b: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2192380: mov    rdi,rax
    0x2192383: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x2192388: mov    ebp,eax
    0x219238a: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x219238f: mov    rdi,rax
    0x2192392: call   1ea1ad0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::GetCount() const@plt>
    0x2192397: mov    r14d,eax
    0x219239a: lea    rdi,[rbx+0x88]
    0x21923a1: mov    DWORD PTR [rsp+0xc],0x0
    0x21923a9: lea    rdx,[rsp+0xc]
    0x21923ae: mov    esi,ebp
    0x21923b0: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x21923b5: lea    rdi,[rbx+0xa0]
    0x21923bc: mov    DWORD PTR [rsp+0x8],0x0
    0x21923c4: lea    rdx,[rsp+0x8]
    0x21923c9: mov    esi,ebp
    0x21923cb: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x21923d0: lea    rdi,[rbx+0xb8]
    0x21923d7: mov    DWORD PTR [rsp+0x4],0x0
    0x21923df: lea    rdx,[rsp+0x4]
    0x21923e4: mov    esi,r14d
    0x21923e7: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x21923ec: mov    rdi,rbx
    0x21923ef: call   1eed430 <GameCore::AI::PlotEvaluation::Reset()@plt>
    0x21923f4: add    rsp,0x10
    0x21923f8: pop    rbx
    0x21923f9: pop    r14
    0x21923fb: pop    rbp
    0x21923fc: ret
    */
    throw "TODO: reconstruct 0x2192370";
}
// XP2 pending 0x2192400
void GameCore::AI::PlotEvaluation::Reset() {
    /* XP2 assembly
    0x2192400: push   r15
    0x2192402: push   r14
    0x2192404: push   rbx
    0x2192405: sub    rsp,0x10
    0x2192409: mov    rbx,rdi
    0x219240c: call   1e3dd70 <GameCore::PlotCoord::SetInvalid()@plt>
    0x2192411: mov    DWORD PTR [rbx+0x8],0xffffffff
    0x2192418: lea    rdi,[rbx+0x10]
    0x219241c: mov    DWORD PTR [rsp+0xc],0x0
    0x2192424: lea    rsi,[rsp+0xc]
    0x2192429: call   1e72790 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::Reset(int const&)@plt>
    0x219242e: lea    rdi,[rbx+0x30]
    0x2192432: mov    DWORD PTR [rsp+0x8],0x0
    0x219243a: lea    rsi,[rsp+0x8]
    0x219243f: call   1e72790 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::Reset(int const&)@plt>
    0x2192444: lea    rdi,[rbx+0x50]
    0x2192448: mov    DWORD PTR [rsp+0x4],0x0
    0x2192450: lea    rsi,[rsp+0x4]
    0x2192455: call   1efab40 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::Reset(int const&)@plt>
    0x219245a: mov    DWORD PTR [rbx+0x84],0x0
    0x2192464: lea    r15,[rbx+0x88]
    0x219246b: xorps  xmm0,xmm0
    0x219246e: movups XMMWORD PTR [rbx+0x70],xmm0
    0x2192472: mov    BYTE PTR [rbx+0x82],0x0
    0x2192479: mov    WORD PTR [rbx+0x80],0x0
    0x2192482: mov    rdi,r15
    0x2192485: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219248a: mov    r14,rax
    0x219248d: mov    rdi,r15
    0x2192490: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2192495: sub    rax,r14
    0x2192498: test   rax,rax
    0x219249b: jle    21924aa
    0x219249d: xor    esi,esi
    0x219249f: mov    rdi,r14
    0x21924a2: mov    rdx,rax
    0x21924a5: call   1f59c70 <memset@plt>
    0x21924aa: lea    r15,[rbx+0xa0]
    0x21924b1: mov    rdi,r15
    0x21924b4: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21924b9: mov    r14,rax
    0x21924bc: mov    rdi,r15
    0x21924bf: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21924c4: sub    rax,r14
    0x21924c7: test   rax,rax
    0x21924ca: jle    21924d9
    0x21924cc: xor    esi,esi
    0x21924ce: mov    rdi,r14
    0x21924d1: mov    rdx,rax
    0x21924d4: call   1f59c70 <memset@plt>
    0x21924d9: add    rbx,0xb8
    0x21924e0: mov    rdi,rbx
    0x21924e3: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21924e8: mov    r14,rax
    0x21924eb: mov    rdi,rbx
    0x21924ee: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21924f3: sub    rax,r14
    0x21924f6: test   rax,rax
    0x21924f9: jle    2192508
    0x21924fb: xor    esi,esi
    0x21924fd: mov    rdi,r14
    0x2192500: mov    rdx,rax
    0x2192503: call   1f59c70 <memset@plt>
    0x2192508: add    rsp,0x10
    0x219250c: pop    rbx
    0x219250d: pop    r14
    0x219250f: pop    r15
    0x2192511: ret
    */
    throw "TODO: reconstruct 0x2192400";
}
// XP2 pending 0x21920b0
AutoVariableString GameCore::AI::PlotEvaluation::toString() const {
    /* XP2 assembly
    0x21920b0: push   rbp
    0x21920b1: push   r15
    0x21920b3: push   r14
    0x21920b5: push   r13
    0x21920b7: push   r12
    0x21920b9: push   rbx
    0x21920ba: sub    rsp,0x28
    0x21920be: mov    r14,rsi
    0x21920c1: mov    r13,rdi
    0x21920c4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x21920c9: mov    esi,0x40
    0x21920ce: mov    rdi,r13
    0x21920d1: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x21920d6: mov    eax,DWORD PTR [r14]
    0x21920d9: mov    DWORD PTR [rsp+0xc],eax
    0x21920dd: mov    eax,DWORD PTR [r14+0x4]
    0x21920e1: mov    DWORD PTR [rsp+0x8],eax
    0x21920e5: mov    eax,DWORD PTR [r14+0x8]
    0x21920e9: mov    DWORD PTR [rsp+0x4],eax
    0x21920ed: mov    eax,DWORD PTR [r14+0x70]
    0x21920f1: mov    DWORD PTR [rsp],eax
    0x21920f4: mov    eax,DWORD PTR [r14+0x74]
    0x21920f8: mov    QWORD PTR [rsp+0x20],rax
    0x21920fd: mov    eax,DWORD PTR [r14+0x78]
    0x2192101: mov    QWORD PTR [rsp+0x18],rax
    0x2192106: cmp    BYTE PTR [r14+0x80],0x0
    0x219210e: lea    rax,[rip+0xc6bba3]        # 2dfdcb8 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x188>
    0x2192115: lea    r12,[rip+0xc6bac4]        # 2dfdbe0 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb0>
    0x219211c: mov    rbp,r12
    0x219211f: cmove  rbp,rax
    0x2192123: cmp    BYTE PTR [r14+0x81],0x0
    0x219212b: mov    r15,r12
    0x219212e: cmove  r15,rax
    0x2192132: cmp    BYTE PTR [r14+0x82],0x0
    0x219213a: mov    ecx,DWORD PTR [r14+0x7c]
    0x219213e: mov    QWORD PTR [rsp+0x10],rcx
    0x2192143: cmove  r12,rax
    0x2192147: lea    rdi,[r14+0xd0]
    0x219214e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2192153: mov    r10d,eax
    0x2192156: mov    ebx,DWORD PTR [r14+0x84]
    0x219215d: lea    rsi,[rip+0xc9d5b9]        # 2e2f71d <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x8d>
    0x2192164: mov    eax,0x0
    0x2192169: mov    rdi,r13
    0x219216c: mov    edx,DWORD PTR [rsp+0xc]
    0x2192170: mov    ecx,DWORD PTR [rsp+0x8]
    0x2192174: mov    r8d,DWORD PTR [rsp+0x4]
    0x2192179: mov    r9d,DWORD PTR [rsp]
    0x219217d: push   rbx
    0x219217e: push   r10
    0x2192180: push   r12
    0x2192182: push   r15
    0x2192184: push   rbp
    0x2192185: push   QWORD PTR [rsp+0x38]
    0x2192189: push   QWORD PTR [rsp+0x48]
    0x219218d: push   QWORD PTR [rsp+0x58]
    0x2192191: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2192196: add    rsp,0x40
    0x219219a: mov    rbp,QWORD PTR [rip+0x19896c7]        # 3b1b868 <GameCore::NUM_YIELD_TYPES-0xec0a0>
    0x21921a1: cmp    DWORD PTR [rbp+0x0],0x0
    0x21921a5: jle    21921f2
    0x21921a7: lea    r15,[r14+0x10]
    0x21921ab: lea    r12,[r14+0x30]
    0x21921af: xor    ebx,ebx
    0x21921b1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21921c0: mov    rdi,r15
    0x21921c3: mov    esi,ebx
    0x21921c5: call   1f28f30 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int) const@plt>
    0x21921ca: mov    rdi,r13
    0x21921cd: mov    rsi,rax
    0x21921d0: call   1ef3e00 <operator<<(AutoVariableString&, int const&)@plt>
    0x21921d5: mov    rdi,r12
    0x21921d8: mov    esi,ebx
    0x21921da: call   1f28f30 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int) const@plt>
    0x21921df: mov    rdi,r13
    0x21921e2: mov    rsi,rax
    0x21921e5: call   1ef3e00 <operator<<(AutoVariableString&, int const&)@plt>
    0x21921ea: add    ebx,0x1
    0x21921ed: cmp    ebx,DWORD PTR [rbp+0x0]
    0x21921f0: jl     21921c0
    0x21921f2: lea    rbx,[r14+0x50]
    0x21921f6: mov    rdi,rbx
    0x21921f9: call   1eaf140 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::get() const@plt>
    0x21921fe: mov    rdi,rax
    0x2192201: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2192206: test   eax,eax
    0x2192208: je     219223c
    0x219220a: xor    ebp,ebp
    0x219220c: nop    DWORD PTR [rax+0x0]
    0x2192210: mov    rdi,rbx
    0x2192213: mov    esi,ebp
    0x2192215: call   1f83190 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::operator[](int) const@plt>
    0x219221a: mov    rdi,r13
    0x219221d: mov    rsi,rax
    0x2192220: call   1ef3e00 <operator<<(AutoVariableString&, int const&)@plt>
    0x2192225: add    ebp,0x1
    0x2192228: mov    rdi,rbx
    0x219222b: call   1eaf140 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::get() const@plt>
    0x2192230: mov    rdi,rax
    0x2192233: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2192238: cmp    ebp,eax
    0x219223a: jb     2192210
    0x219223c: lea    rsi,[r14+0x88]
    0x2192243: mov    rdi,r13
    0x2192246: call   1e26ee0 <AutoVariableString& operator<< <int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x219224b: lea    rsi,[r14+0xa0]
    0x2192252: mov    rdi,r13
    0x2192255: call   1e26ee0 <AutoVariableString& operator<< <int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x219225a: add    r14,0xb8
    0x2192261: mov    rdi,r13
    0x2192264: mov    rsi,r14
    0x2192267: call   1e26ee0 <AutoVariableString& operator<< <int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x219226c: mov    rax,r13
    0x219226f: add    rsp,0x28
    0x2192273: pop    rbx
    0x2192274: pop    r12
    0x2192276: pop    r13
    0x2192278: pop    r14
    0x219227a: pop    r15
    0x219227c: pop    rbp
    0x219227d: ret
    0x219227e: jmp    2192282
    0x2192280: jmp    2192282
    0x2192282: mov    rbx,rax
    0x2192285: mov    rdi,r13
    0x2192288: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x219228d: mov    rdi,rbx
    0x2192290: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21920b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>
// XP2 pending 0x212c8d0
GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::RegionEvaluator(GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation> &&) {
    /* XP2 assembly
    0x212c8d0: push   r15
    0x212c8d2: push   r14
    0x212c8d4: push   r12
    0x212c8d6: push   rbx
    0x212c8d7: push   rax
    0x212c8d8: mov    rbx,rsi
    0x212c8db: mov    r14,rdi
    0x212c8de: call   1ea7950 <Platform::Job::Job(Platform::Job const&)@plt>
    0x212c8e3: mov    rax,QWORD PTR [rip+0x19f3cbe]        # 3b205a8 <vtable for GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>+0x103c50>
    0x212c8ea: add    rax,0x10
    0x212c8ee: mov    QWORD PTR [r14],rax
    0x212c8f1: mov    rax,QWORD PTR [rbx+0x28]
    0x212c8f5: mov    QWORD PTR [r14+0x28],rax
    0x212c8f9: lea    r15,[r14+0x30]
    0x212c8fd: lea    rsi,[rbx+0x30]
    0x212c901: mov    rdi,r15
    0x212c904: call   1ef2e10 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x212c909: lea    r12,[r14+0x50]
    0x212c90d: lea    rsi,[rbx+0x50]
    0x212c911: mov    rdi,r12
    0x212c914: call   1f9ad80 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>::function(std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>&&)@plt>
    0x212c919: mov    rdi,r14
    0x212c91c: sub    rdi,0xffffffffffffff80
    0x212c920: mov    rsi,rbx
    0x212c923: sub    rsi,0xffffffffffffff80
    0x212c927: call   1facf30 <GameCore::AI::PlotEvaluation::PlotEvaluation(GameCore::AI::PlotEvaluation&&)@plt>
    0x212c92c: movzx  eax,WORD PTR [rbx+0x158]
    0x212c933: mov    WORD PTR [r14+0x158],ax
    0x212c93b: add    rsp,0x8
    0x212c93f: pop    rbx
    0x212c940: pop    r12
    0x212c942: pop    r14
    0x212c944: pop    r15
    0x212c946: ret
    0x212c947: mov    rbx,rax
    0x212c94a: mov    rdi,r12
    0x212c94d: call   1e75490 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>::~function()@plt>
    0x212c952: mov    rdi,r15
    0x212c955: call   1e91240 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212c95a: jmp    212c95f
    0x212c95c: mov    rbx,rax
    0x212c95f: mov    rdi,r14
    0x212c962: call   1e147b0 <Platform::Job::~Job()@plt>
    0x212c967: mov    rdi,rbx
    0x212c96a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x212c8d0";
}
// XP2 pending 0x212cbf0
GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::~RegionEvaluator() {
    /* XP2 assembly
    0x212cbf0: push   rbx
    0x212cbf1: mov    rbx,rdi
    0x212cbf4: mov    rax,QWORD PTR [rip+0x19f39ad]        # 3b205a8 <vtable for GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>+0x103c50>
    0x212cbfb: add    rax,0x10
    0x212cbff: mov    QWORD PTR [rbx],rax
    0x212cc02: sub    rdi,0xffffffffffffff80
    0x212cc06: call   1ecf480 <GameCore::AI::PlotEvaluation::~PlotEvaluation()@plt>
    0x212cc0b: lea    rdi,[rbx+0x50]
    0x212cc0f: call   1e75490 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>::~function()@plt>
    0x212cc14: lea    rdi,[rbx+0x30]
    0x212cc18: call   1e91240 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212cc1d: mov    rdi,rbx
    0x212cc20: pop    rbx
    0x212cc21: jmp    1e147b0 <Platform::Job::~Job()@plt>
    */
    throw "TODO: reconstruct 0x212cbf0";
}
// XP2 pending 0x212cc30
GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::~RegionEvaluator() {
    /* XP2 assembly
    0x212cc30: push   rbx
    0x212cc31: mov    rbx,rdi
    0x212cc34: call   1e85df0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::~RegionEvaluator()@plt>
    0x212cc39: mov    rdi,rbx
    0x212cc3c: pop    rbx
    0x212cc3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x212cc30";
}
// XP2 pending 0x2134390
GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::RegionEvaluator(const GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation> &) {
    /* XP2 assembly
    0x2134390: push   r15
    0x2134392: push   r14
    0x2134394: push   r12
    0x2134396: push   rbx
    0x2134397: push   rax
    0x2134398: mov    rbx,rsi
    0x213439b: mov    r15,rdi
    0x213439e: call   1ea7950 <Platform::Job::Job(Platform::Job const&)@plt>
    0x21343a3: mov    rax,QWORD PTR [rip+0x19ec1fe]        # 3b205a8 <vtable for GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>+0x103c50>
    0x21343aa: add    rax,0x10
    0x21343ae: mov    QWORD PTR [r15],rax
    0x21343b1: mov    rax,QWORD PTR [rbx+0x28]
    0x21343b5: mov    QWORD PTR [r15+0x28],rax
    0x21343b9: lea    r14,[r15+0x30]
    0x21343bd: lea    rsi,[rbx+0x30]
    0x21343c1: mov    rdi,r14
    0x21343c4: call   1e0a760 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21343c9: lea    r12,[r15+0x50]
    0x21343cd: lea    rsi,[rbx+0x50]
    0x21343d1: mov    rdi,r12
    0x21343d4: call   1f9bc90 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>::function(std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)> const&)@plt>
    0x21343d9: mov    rdi,r15
    0x21343dc: sub    rdi,0xffffffffffffff80
    0x21343e0: mov    rsi,rbx
    0x21343e3: sub    rsi,0xffffffffffffff80
    0x21343e7: call   1f89410 <GameCore::AI::PlotEvaluation::PlotEvaluation(GameCore::AI::PlotEvaluation const&)@plt>
    0x21343ec: movzx  eax,WORD PTR [rbx+0x158]
    0x21343f3: mov    WORD PTR [r15+0x158],ax
    0x21343fb: add    rsp,0x8
    0x21343ff: pop    rbx
    0x2134400: pop    r12
    0x2134402: pop    r14
    0x2134404: pop    r15
    0x2134406: ret
    0x2134407: mov    rbx,rax
    0x213440a: mov    rdi,r12
    0x213440d: call   1e75490 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>::~function()@plt>
    0x2134412: jmp    2134417
    0x2134414: mov    rbx,rax
    0x2134417: mov    rdi,r14
    0x213441a: call   1e91240 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x213441f: jmp    2134424
    0x2134421: mov    rbx,rax
    0x2134424: mov    rdi,r15
    0x2134427: call   1e147b0 <Platform::Job::~Job()@plt>
    0x213442c: mov    rdi,rbx
    0x213442f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2134390";
}
// XP2 pending 0x2131b70
GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::RegionEvaluator() {
    /* XP2 assembly
    0x2131b70: push   r15
    0x2131b72: push   r14
    0x2131b74: push   rbx
    0x2131b75: mov    rbx,rdi
    0x2131b78: call   1f4b010 <Platform::Job::Job()@plt>
    0x2131b7d: mov    rax,QWORD PTR [rip+0x19eea24]        # 3b205a8 <vtable for GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>+0x103c50>
    0x2131b84: add    rax,0x10
    0x2131b88: mov    QWORD PTR [rbx],rax
    0x2131b8b: mov    QWORD PTR [rbx+0x28],0xffffffffffffffff
    0x2131b93: lea    r14,[rbx+0x30]
    0x2131b97: mov    rdi,r14
    0x2131b9a: call   1f87600 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2131b9f: mov    QWORD PTR [rbx+0x70],0x0
    0x2131ba7: mov    rdi,rbx
    0x2131baa: xorps  xmm0,xmm0
    0x2131bad: movaps XMMWORD PTR [rbx+0x140],xmm0
    0x2131bb4: movaps XMMWORD PTR [rbx+0x130],xmm0
    0x2131bbb: movaps XMMWORD PTR [rbx+0x120],xmm0
    0x2131bc2: movaps XMMWORD PTR [rbx+0x110],xmm0
    0x2131bc9: movaps XMMWORD PTR [rbx+0x100],xmm0
    0x2131bd0: movaps XMMWORD PTR [rbx+0xf0],xmm0
    0x2131bd7: movaps XMMWORD PTR [rbx+0xe0],xmm0
    0x2131bde: movaps XMMWORD PTR [rbx+0xd0],xmm0
    0x2131be5: movaps XMMWORD PTR [rbx+0xc0],xmm0
    0x2131bec: movaps XMMWORD PTR [rbx+0xb0],xmm0
    0x2131bf3: movaps XMMWORD PTR [rbx+0xa0],xmm0
    0x2131bfa: movaps XMMWORD PTR [rbx+0x90],xmm0
    0x2131c01: sub    rdi,0xffffffffffffff80
    0x2131c05: movaps XMMWORD PTR [rbx+0x80],xmm0
    0x2131c0c: mov    QWORD PTR [rbx+0x150],0x0
    0x2131c17: call   1e077f0 <GameCore::AI::PlotEvaluation::PlotEvaluation()@plt>
    0x2131c1c: mov    WORD PTR [rbx+0x158],0x0
    0x2131c25: pop    rbx
    0x2131c26: pop    r14
    0x2131c28: pop    r15
    0x2131c2a: ret
    0x2131c2b: mov    r15,rax
    0x2131c2e: lea    rdi,[rbx+0x50]
    0x2131c32: call   1e75490 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>::~function()@plt>
    0x2131c37: mov    rdi,r14
    0x2131c3a: call   1e91240 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2131c3f: jmp    2131c44
    0x2131c41: mov    r15,rax
    0x2131c44: mov    rdi,rbx
    0x2131c47: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2131c4c: mov    rdi,r15
    0x2131c4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2131b70";
}
// XP2 pending 0x2127af0
void GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::Initialize(GameCore::PlayerTypes player, GameCore::IDType region, GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::EvalFcn evaluator, GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::InitFcn initializor) {
    /* XP2 assembly
    0x2127af0: push   rbp
    0x2127af1: push   r14
    0x2127af3: push   rbx
    0x2127af4: mov    rbx,rdi
    0x2127af7: mov    DWORD PTR [rbx+0x28],esi
    0x2127afa: mov    r14,r8
    0x2127afd: mov    ebp,edx
    0x2127aff: mov    DWORD PTR [rbx+0x2c],ebp
    0x2127b02: lea    rdi,[rbx+0x50]
    0x2127b06: mov    rsi,rcx
    0x2127b09: call   1e68690 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>::operator=(std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)> const&)@plt>
    0x2127b0e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2127b13: mov    rcx,QWORD PTR [rax]
    0x2127b16: mov    rdi,rax
    0x2127b19: call   QWORD PTR [rcx+0x110]
    0x2127b1f: mov    rdi,rax
    0x2127b22: mov    esi,ebp
    0x2127b24: call   1f8a410 <GameCore::Map::Region::Container::Get(int) const@plt>
    0x2127b29: test   rax,rax
    0x2127b2c: je     2127b5f
    0x2127b2e: lea    rbp,[rbx+0x30]
    0x2127b32: mov    rdi,rax
    0x2127b35: call   1f6a2d0 <GameCore::Map::Region::Instance::GetPlotCount() const@plt>
    0x2127b3a: movsxd rsi,eax
    0x2127b3d: mov    rdi,rbp
    0x2127b40: call   1e803b0 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2127b45: cmp    QWORD PTR [r14+0x20],0x0
    0x2127b4a: je     2127b5f
    0x2127b4c: mov    rdi,rbx
    0x2127b4f: call   1efbfb0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::Scratchpad()@plt>
    0x2127b54: mov    rdi,r14
    0x2127b57: mov    rsi,rax
    0x2127b5a: call   1ef9200 <std::__1::function<void (GameCore::AI::PlotEvaluation&)>::operator()(GameCore::AI::PlotEvaluation&) const@plt>
    0x2127b5f: mov    WORD PTR [rbx+0x158],0x0
    0x2127b68: pop    rbx
    0x2127b69: pop    r14
    0x2127b6b: pop    rbp
    0x2127b6c: ret
    */
    throw "TODO: reconstruct 0x2127af0";
}
// XP2 pending 0x2128950
void GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::InitializeFromLoad(GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::EvalFcn evaluator) {
    /* XP2 assembly
    0x2128950: add    rdi,0x50
    0x2128954: jmp    1e68690 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>::operator=(std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)> const&)@plt>
    */
    throw "TODO: reconstruct 0x2128950";
}
// XP2 pending 0x21279e0
void GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::Reset() {
    /* XP2 assembly
    0x21279e0: mov    BYTE PTR [rdi+0x159],0x0
    0x21279e7: ret
    */
    throw "TODO: reconstruct 0x21279e0";
}
// XP2 pending 0x212cc50
void GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::Execute(const uint32 nThreadID) {
    /* XP2 assembly
    0x212cc50: push   rbp
    0x212cc51: push   r15
    0x212cc53: push   r14
    0x212cc55: push   r13
    0x212cc57: push   r12
    0x212cc59: push   rbx
    0x212cc5a: sub    rsp,0x28
    0x212cc5e: mov    r15,rdi
    0x212cc61: mov    BYTE PTR [r15+0x158],0x0
    0x212cc69: lea    rbp,[r15+0x30]
    0x212cc6d: mov    rdi,rbp
    0x212cc70: call   1ecdb50 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x212cc75: mov    rbx,rax
    0x212cc78: mov    QWORD PTR [rsp+0x8],rbp
    0x212cc7d: mov    rdi,rbp
    0x212cc80: call   1e79590 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x212cc85: mov    rbp,rax
    0x212cc88: lea    rdi,[rsp+0x18]
    0x212cc8d: call   1ea48d0 <GameCore::AI::CitySettleSiteEvaluation::CitySettleSiteEvaluation()@plt>
    0x212cc92: sub    rbp,rbx
    0x212cc95: test   rbp,rbp
    0x212cc98: jle    212ccd9
    0x212cc9a: movabs rcx,0xaaaaaaaaaaaaaaab
    0x212cca4: mov    rax,rbp
    0x212cca7: mul    rcx
    0x212ccaa: mov    rbp,rdx
    0x212ccad: shr    rbp,0x3
    0x212ccb1: add    rbp,0x1
    0x212ccb5: lea    r12,[rsp+0x18]
    0x212ccba: nop    WORD PTR [rax+rax*1+0x0]
    0x212ccc0: mov    rdi,rbx
    0x212ccc3: mov    rsi,r12
    0x212ccc6: call   1e66030 <GameCore::AI::CitySettleSiteEvaluation::operator=(GameCore::AI::CitySettleSiteEvaluation const&)@plt>
    0x212cccb: add    rbx,0xc
    0x212cccf: add    rbp,0xffffffffffffffff
    0x212ccd3: cmp    rbp,0x1
    0x212ccd7: jg     212ccc0
    0x212ccd9: cmp    DWORD PTR [r15+0x2c],0xffffffff
    0x212ccde: je     212cdb3
    0x212cce4: cmp    QWORD PTR [r15+0x70],0x0
    0x212cce9: je     212cdb3
    0x212ccef: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x212ccf4: mov    r13,rax
    0x212ccf7: mov    rdi,r13
    0x212ccfa: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x212ccff: test   eax,eax
    0x212cd01: jle    212cdb3
    0x212cd07: lea    rax,[r15+0x50]
    0x212cd0b: mov    QWORD PTR [rsp+0x10],rax
    0x212cd10: xor    r14d,r14d
    0x212cd13: xor    ebp,ebp
    0x212cd15: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x212cd20: mov    rax,QWORD PTR [r13+0x0]
    0x212cd24: mov    rdi,r13
    0x212cd27: mov    esi,ebp
    0x212cd29: call   QWORD PTR [rax+0x58]
    0x212cd2c: mov    rbx,rax
    0x212cd2f: test   rbx,rbx
    0x212cd32: je     212cda0
    0x212cd34: mov    rdi,rbx
    0x212cd37: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x212cd3c: test   rax,rax
    0x212cd3f: je     212cda0
    0x212cd41: mov    rdi,rbx
    0x212cd44: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x212cd49: mov    rdi,rax
    0x212cd4c: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x212cd51: cmp    eax,DWORD PTR [r15+0x2c]
    0x212cd55: jne    212cda0
    0x212cd57: mov    rdi,QWORD PTR [rsp+0x8]
    0x212cd5c: call   1e1c720 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x212cd61: cmp    r14d,eax
    0x212cd64: jae    212cdb3
    0x212cd66: mov    esi,r14d
    0x212cd69: add    r14d,0x1
    0x212cd6d: mov    rdi,QWORD PTR [rsp+0x8]
    0x212cd72: call   1f01f80 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x212cd77: mov    r12,rax
    0x212cd7a: mov    rdi,r15
    0x212cd7d: call   1efbfb0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::Scratchpad()@plt>
    0x212cd82: mov    rdi,QWORD PTR [rsp+0x10]
    0x212cd87: mov    rsi,rbx
    0x212cd8a: mov    rdx,r12
    0x212cd8d: mov    rcx,rax
    0x212cd90: call   1f513a0 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>::operator()(GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&) const@plt>
    0x212cd95: or     BYTE PTR [r15+0x158],al
    0x212cd9c: nop    DWORD PTR [rax+0x0]
    0x212cda0: add    ebp,0x1
    0x212cda3: mov    rdi,r13
    0x212cda6: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x212cdab: cmp    ebp,eax
    0x212cdad: jl     212cd20
    0x212cdb3: mov    rbx,QWORD PTR [rsp+0x8]
    0x212cdb8: mov    rdi,rbx
    0x212cdbb: call   1ecdb50 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x212cdc0: mov    r12,rax
    0x212cdc3: mov    rdi,rbx
    0x212cdc6: call   1e79590 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x212cdcb: mov    r14,rax
    0x212cdce: sub    rax,r12
    0x212cdd1: mov    rcx,rax
    0x212cdd4: sar    rcx,0x2
    0x212cdd8: movabs rbp,0xaaaaaaaaaaaaaaab
    0x212cde2: imul   rbp,rcx
    0x212cde6: test   rax,rax
    0x212cde9: jle    212cdfb
    0x212cdeb: mov    rdi,rbp
    0x212cdee: call   1f96780 <std::__1::pair<GameCore::AI::CitySettleSiteEvaluation*, long> std::__1::get_temporary_buffer<GameCore::AI::CitySettleSiteEvaluation>(long)@plt>
    0x212cdf3: mov    rbx,rax
    0x212cdf6: mov    r9,rdx
    0x212cdf9: jmp    212ce00
    0x212cdfb: xor    ebx,ebx
    0x212cdfd: xor    r9d,r9d
    0x212ce00: mov    rdx,rsp
    0x212ce03: mov    rdi,r12
    0x212ce06: mov    rsi,r14
    0x212ce09: mov    rcx,rbp
    0x212ce0c: mov    r8,rbx
    0x212ce0f: call   1fa52a0 <void std::__1::__stable_sort<std::__1::__less<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::CitySettleSiteEvaluation>&, GameCore::AI::CitySettleSiteEvaluation*>(GameCore::AI::CitySettleSiteEvaluation*, GameCore::AI::CitySettleSiteEvaluation*, std::__1::__less<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::CitySettleSiteEvaluation>&, std::__1::iterator_traits<GameCore::AI::CitySettleSiteEvaluation*>::difference_type, std::__1::iterator_traits<GameCore::AI::CitySettleSiteEvaluation*>::value_type*, long)@plt>
    0x212ce14: test   rbx,rbx
    0x212ce17: je     212ce21
    0x212ce19: mov    rdi,rbx
    0x212ce1c: call   1e79f60 <operator delete(void*)@plt>
    0x212ce21: mov    BYTE PTR [r15+0x159],0x1
    0x212ce29: add    rsp,0x28
    0x212ce2d: pop    rbx
    0x212ce2e: pop    r12
    0x212ce30: pop    r13
    0x212ce32: pop    r14
    0x212ce34: pop    r15
    0x212ce36: pop    rbp
    0x212ce37: ret
    0x212ce38: mov    rbp,rax
    0x212ce3b: test   rbx,rbx
    0x212ce3e: je     212ce48
    0x212ce40: mov    rdi,rbx
    0x212ce43: call   1e79f60 <operator delete(void*)@plt>
    0x212ce48: mov    rdi,rbp
    0x212ce4b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x212cc50";
}
// XP2 pending 0x2127ce0
GameCore::IDType GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::GetRegion() const {
    /* XP2 assembly
    0x2127ce0: mov    eax,DWORD PTR [rdi+0x2c]
    0x2127ce3: ret
    */
    throw "TODO: reconstruct 0x2127ce0";
}
// XP2 pending 0x2127ee0
bool GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::IsReady() const {
    /* XP2 assembly
    0x2127ee0: mov    al,BYTE PTR [rdi+0x159]
    0x2127ee6: ret
    */
    throw "TODO: reconstruct 0x2127ee0";
}
// XP2 pending 0x2127ef0
bool GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::HasLocation() const {
    /* XP2 assembly
    0x2127ef0: mov    al,BYTE PTR [rdi+0x158]
    0x2127ef6: ret
    */
    throw "TODO: reconstruct 0x2127ef0";
}
// XP2 pending 0x2127cf0
GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::const_iterator GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::begin() const {
    /* XP2 assembly
    0x2127cf0: add    rdi,0x30
    0x2127cf4: jmp    1ecb760 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    */
    throw "TODO: reconstruct 0x2127cf0";
}
// XP2 pending 0x2127d00
GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::const_iterator GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::end() const {
    /* XP2 assembly
    0x2127d00: add    rdi,0x30
    0x2127d04: jmp    1e32570 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    */
    throw "TODO: reconstruct 0x2127d00";
}
// XP2 pending 0x212bc90
void GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x212bc90: push   r14
    0x212bc92: push   rbx
    0x212bc93: push   rax
    0x212bc94: mov    rbx,rsi
    0x212bc97: mov    r14,rdi
    0x212bc9a: lea    rsi,[rsp+0x4]
    0x212bc9f: mov    rdi,rbx
    0x212bca2: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x212bca7: lea    rsi,[r14+0x28]
    0x212bcab: mov    rdi,rbx
    0x212bcae: call   1faa940 <Serialization::operator>>(Serialization::IStream&, GameCore::PlayerTypes&)@plt>
    0x212bcb3: lea    rsi,[r14+0x2c]
    0x212bcb7: mov    rdi,rbx
    0x212bcba: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x212bcbf: lea    rsi,[r14+0x30]
    0x212bcc3: mov    rdi,rbx
    0x212bcc6: call   1e527b0 <Serialization::IStream& Serialization::operator>><GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x212bccb: mov    rsi,r14
    0x212bcce: sub    rsi,0xffffffffffffff80
    0x212bcd2: mov    rdi,rbx
    0x212bcd5: call   1fac150 <Serialization::operator>>(Serialization::IStream&, GameCore::AI::PlotEvaluation&)@plt>
    0x212bcda: lea    rsi,[r14+0x158]
    0x212bce1: mov    rdi,rbx
    0x212bce4: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x212bce9: add    rsp,0x8
    0x212bced: pop    rbx
    0x212bcee: pop    r14
    0x212bcf0: ret
    */
    throw "TODO: reconstruct 0x212bc90";
}
// XP2 pending 0x212c1f0
void GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x212c1f0: push   r14
    0x212c1f2: push   rbx
    0x212c1f3: push   rax
    0x212c1f4: mov    rbx,rsi
    0x212c1f7: mov    r14,rdi
    0x212c1fa: mov    DWORD PTR [rsp+0x4],0x1
    0x212c202: lea    rsi,[rsp+0x4]
    0x212c207: mov    rdi,rbx
    0x212c20a: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x212c20f: lea    rsi,[r14+0x28]
    0x212c213: mov    rdi,rbx
    0x212c216: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x212c21b: lea    rsi,[r14+0x2c]
    0x212c21f: mov    rdi,rbx
    0x212c222: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x212c227: lea    rsi,[r14+0x30]
    0x212c22b: mov    rdi,rbx
    0x212c22e: call   1f83650 <Serialization::OStream& Serialization::operator<< <GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x212c233: mov    rsi,r14
    0x212c236: sub    rsi,0xffffffffffffff80
    0x212c23a: mov    rdi,rbx
    0x212c23d: call   1f897c0 <Serialization::operator<<(Serialization::OStream&, GameCore::AI::PlotEvaluation const&)@plt>
    0x212c242: lea    rsi,[r14+0x158]
    0x212c249: mov    rdi,rbx
    0x212c24c: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x212c251: add    rsp,0x8
    0x212c255: pop    rbx
    0x212c256: pop    r14
    0x212c258: ret
    */
    throw "TODO: reconstruct 0x212c1f0";
}
// XP2 pending 0x212c4f0
AutoVariableString GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::toString() const {
    /* XP2 assembly
    0x212c4f0: push   rbp
    0x212c4f1: push   r15
    0x212c4f3: push   r14
    0x212c4f5: push   r13
    0x212c4f7: push   r12
    0x212c4f9: push   rbx
    0x212c4fa: push   rax
    0x212c4fb: mov    rbx,rsi
    0x212c4fe: mov    r14,rdi
    0x212c501: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x212c506: mov    esi,0x40
    0x212c50b: mov    rdi,r14
    0x212c50e: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x212c513: mov    r12d,DWORD PTR [rbx+0x28]
    0x212c517: mov    r13d,DWORD PTR [rbx+0x2c]
    0x212c51b: lea    r15,[rbx+0x30]
    0x212c51f: mov    rdi,r15
    0x212c522: call   1e1c720 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x212c527: mov    ebp,eax
    0x212c529: cmp    BYTE PTR [rbx+0x158],0x0
    0x212c530: lea    rax,[rip+0xe70291]        # 2f9c7c8 <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x478>
    0x212c537: lea    r9,[rip+0xcfbd09]        # 2e28247 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x407>
    0x212c53e: cmove  r9,rax
    0x212c542: lea    rsi,[rip+0xcfbcc8]        # 2e28211 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x3d1>
    0x212c549: xor    eax,eax
    0x212c54b: mov    rdi,r14
    0x212c54e: mov    edx,r12d
    0x212c551: mov    ecx,r13d
    0x212c554: mov    r8d,ebp
    0x212c557: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x212c55c: mov    rdi,r14
    0x212c55f: mov    rsi,r15
    0x212c562: call   1e200c0 <AutoVariableString& operator<< <GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x212c567: lea    rsi,[rip+0xcfbcdd]        # 2e2824b <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x40b>
    0x212c56e: mov    rdi,r14
    0x212c571: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x212c576: sub    rbx,0xffffffffffffff80
    0x212c57a: mov    rdi,r14
    0x212c57d: mov    rsi,rbx
    0x212c580: call   1f94d90 <operator<<(AutoVariableString&, GameCore::AI::PlotEvaluation const&)@plt>
    0x212c585: mov    rax,r14
    0x212c588: add    rsp,0x8
    0x212c58c: pop    rbx
    0x212c58d: pop    r12
    0x212c58f: pop    r13
    0x212c591: pop    r14
    0x212c593: pop    r15
    0x212c595: pop    rbp
    0x212c596: ret
    0x212c597: mov    rbx,rax
    0x212c59a: mov    rdi,r14
    0x212c59d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x212c5a2: mov    rdi,rbx
    0x212c5a5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x212c4f0";
}
// XP2 pending 0x212d0a0
GameCore::AI::PlotEvaluation & GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::Scratchpad() {
    /* XP2 assembly
    0x212d0a0: sub    rdi,0xffffffffffffff80
    0x212d0a4: mov    rax,rdi
    0x212d0a7: ret
    */
    throw "TODO: reconstruct 0x212d0a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::SiteEvaluationJob
// XP2 pending 0x2133c50
GameCore::AI::SiteEvaluationJob::SiteEvaluationJob(const GameCore::AI::SiteEvaluationJob &) {
    /* XP2 assembly
    0x2133c50: push   r14
    0x2133c52: push   rbx
    0x2133c53: push   rax
    0x2133c54: mov    r14,rsi
    0x2133c57: mov    rbx,rdi
    0x2133c5a: call   1ea7950 <Platform::Job::Job(Platform::Job const&)@plt>
    0x2133c5f: mov    rax,QWORD PTR [rip+0x19e0f9a]        # 3b14c00 <vtable for GameCore::AI::SiteEvaluationJob+0xf4340>
    0x2133c66: add    rax,0x10
    0x2133c6a: mov    QWORD PTR [rbx],rax
    0x2133c6d: mov    eax,DWORD PTR [r14+0x30]
    0x2133c71: mov    DWORD PTR [rbx+0x30],eax
    0x2133c74: mov    rax,QWORD PTR [r14+0x28]
    0x2133c78: mov    QWORD PTR [rbx+0x28],rax
    0x2133c7c: lea    rdi,[rbx+0x34]
    0x2133c80: lea    rsi,[r14+0x34]
    0x2133c84: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2133c89: lea    rdi,[rbx+0x40]
    0x2133c8d: lea    rsi,[r14+0x40]
    0x2133c91: call   1e68f70 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2133c96: movups xmm0,XMMWORD PTR [r14+0x58]
    0x2133c9b: movups XMMWORD PTR [rbx+0x58],xmm0
    0x2133c9f: add    rsp,0x8
    0x2133ca3: pop    rbx
    0x2133ca4: pop    r14
    0x2133ca6: ret
    0x2133ca7: mov    r14,rax
    0x2133caa: mov    rdi,rbx
    0x2133cad: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2133cb2: mov    rdi,r14
    0x2133cb5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2133c50";
}
// XP2 pending 0x2192860
GameCore::AI::SiteEvaluationJob::SiteEvaluationJob() {
    /* XP2 assembly
    0x2192860: push   r14
    0x2192862: push   rbx
    0x2192863: push   rax
    0x2192864: mov    rbx,rdi
    0x2192867: call   1f4b010 <Platform::Job::Job()@plt>
    0x219286c: mov    rax,QWORD PTR [rip+0x198238d]        # 3b14c00 <vtable for GameCore::AI::SiteEvaluationJob+0xf4340>
    0x2192873: add    rax,0x10
    0x2192877: mov    QWORD PTR [rbx],rax
    0x219287a: mov    eax,0xffffffff
    0x219287f: mov    QWORD PTR [rbx+0x28],rax
    0x2192883: mov    DWORD PTR [rbx+0x30],0xffffffff
    0x219288a: lea    rdi,[rbx+0x34]
    0x219288e: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2192893: lea    rdi,[rbx+0x40]
    0x2192897: call   1f73020 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x219289c: mov    BYTE PTR [rbx+0x59],0x0
    0x21928a0: mov    QWORD PTR [rbx+0x60],0x0
    0x21928a8: add    rsp,0x8
    0x21928ac: pop    rbx
    0x21928ad: pop    r14
    0x21928af: ret
    0x21928b0: mov    r14,rax
    0x21928b3: mov    rdi,rbx
    0x21928b6: call   1e147b0 <Platform::Job::~Job()@plt>
    0x21928bb: mov    rdi,r14
    0x21928be: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2192860";
}
// XP2 pending 0x21928d0
GameCore::AI::SiteEvaluationJob::~SiteEvaluationJob() {
    /* XP2 assembly
    0x21928d0: push   rbx
    0x21928d1: mov    rbx,rdi
    0x21928d4: mov    rax,QWORD PTR [rip+0x1982325]        # 3b14c00 <vtable for GameCore::AI::SiteEvaluationJob+0xf4340>
    0x21928db: add    rax,0x10
    0x21928df: mov    QWORD PTR [rbx],rax
    0x21928e2: call   1e8e920 <GameCore::AI::SiteEvaluationJob::Reset()@plt>
    0x21928e7: lea    rdi,[rbx+0x40]
    0x21928eb: call   1eedbf0 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21928f0: mov    rdi,rbx
    0x21928f3: pop    rbx
    0x21928f4: jmp    1e147b0 <Platform::Job::~Job()@plt>
    */
    throw "TODO: reconstruct 0x21928d0";
}
// XP2 pending 0x2192930
GameCore::AI::SiteEvaluationJob::~SiteEvaluationJob() {
    /* XP2 assembly
    0x2192930: push   rbx
    0x2192931: mov    rbx,rdi
    0x2192934: call   1f00460 <GameCore::AI::SiteEvaluationJob::~SiteEvaluationJob()@plt>
    0x2192939: mov    rdi,rbx
    0x219293c: pop    rbx
    0x219293d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2192930";
}
// XP2 pending 0x2192900
void GameCore::AI::SiteEvaluationJob::Reset() {
    /* XP2 assembly
    0x2192900: push   rbx
    0x2192901: mov    rbx,rdi
    0x2192904: lea    rdi,[rbx+0x40]
    0x2192908: call   1e207e0 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x219290d: movabs rax,0xffffffff00000000
    0x2192917: mov    QWORD PTR [rbx+0x2c],rax
    0x219291b: mov    WORD PTR [rbx+0x58],0x0
    0x2192921: pop    rbx
    0x2192922: ret
    */
    throw "TODO: reconstruct 0x2192900";
}
// XP2 pending 0x2192950
void GameCore::AI::SiteEvaluationJob::ResetTurn() {
    /* XP2 assembly
    0x2192950: mov    WORD PTR [rdi+0x58],0x0
    0x2192956: ret
    */
    throw "TODO: reconstruct 0x2192950";
}
// XP2 pending 0x2192960
void GameCore::AI::SiteEvaluationJob::Initialize(GameCore::PlayerTypes owner, GameCore::IDType regionId) {
    /* XP2 assembly
    0x2192960: push   rbp
    0x2192961: push   r15
    0x2192963: push   r14
    0x2192965: push   r13
    0x2192967: push   r12
    0x2192969: push   rbx
    0x219296a: sub    rsp,0x18
    0x219296e: mov    ebx,edx
    0x2192970: mov    r12,rdi
    0x2192973: mov    DWORD PTR [rsp+0x8],esi
    0x2192977: mov    DWORD PTR [r12+0x28],esi
    0x219297c: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2192981: mov    rcx,QWORD PTR [rax]
    0x2192984: mov    rdi,rax
    0x2192987: call   QWORD PTR [rcx+0x110]
    0x219298d: mov    rdi,rax
    0x2192990: mov    DWORD PTR [rsp+0x4],ebx
    0x2192994: mov    esi,ebx
    0x2192996: call   1f8a410 <GameCore::Map::Region::Container::Get(int) const@plt>
    0x219299b: mov    rbx,rax
    0x219299e: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x21929a3: mov    rdi,rax
    0x21929a6: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x21929ab: mov    ebp,eax
    0x21929ad: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x21929b2: mov    rdi,rax
    0x21929b5: call   1ea1ad0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::GetCount() const@plt>
    0x21929ba: mov    r13d,eax
    0x21929bd: test   rbx,rbx
    0x21929c0: je     2192a86
    0x21929c6: mov    rdi,rbx
    0x21929c9: call   1f6a2d0 <GameCore::Map::Region::Instance::GetPlotCount() const@plt>
    0x21929ce: cmp    eax,DWORD PTR [r12+0x2c]
    0x21929d3: je     2192a86
    0x21929d9: mov    rdi,r12
    0x21929dc: call   1e8e920 <GameCore::AI::SiteEvaluationJob::Reset()@plt>
    0x21929e1: mov    rdi,rbx
    0x21929e4: call   1f6a2d0 <GameCore::Map::Region::Instance::GetPlotCount() const@plt>
    0x21929e9: mov    DWORD PTR [r12+0x2c],eax
    0x21929ee: lea    r14,[r12+0x40]
    0x21929f3: movsxd rsi,eax
    0x21929f6: mov    rdi,r14
    0x21929f9: call   1f9c5b0 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x21929fe: mov    rdi,r14
    0x2192a01: call   1e40580 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2192a06: mov    rbx,rax
    0x2192a09: mov    rdi,r14
    0x2192a0c: call   1eb0950 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2192a11: mov    r14,rax
    0x2192a14: cmp    rbx,r14
    0x2192a17: je     2192a86
    0x2192a19: sub    r14,rbx
    0x2192a1c: add    rbx,0x88
    0x2192a23: lea    r15,[rsp+0xc]
    0x2192a28: nop    DWORD PTR [rax+rax*1+0x0]
    0x2192a30: mov    DWORD PTR [rsp+0x14],0x0
    0x2192a38: mov    rdi,rbx
    0x2192a3b: mov    esi,ebp
    0x2192a3d: lea    rdx,[rsp+0x14]
    0x2192a42: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2192a47: lea    rdi,[rbx+0x18]
    0x2192a4b: mov    DWORD PTR [rsp+0x10],0x0
    0x2192a53: mov    esi,ebp
    0x2192a55: lea    rdx,[rsp+0x10]
    0x2192a5a: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2192a5f: lea    rdi,[rbx+0x30]
    0x2192a63: mov    DWORD PTR [rsp+0xc],0x0
    0x2192a6b: mov    esi,r13d
    0x2192a6e: mov    rdx,r15
    0x2192a71: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2192a76: add    rbx,0xd8
    0x2192a7d: add    r14,0xffffffffffffff28
    0x2192a84: jne    2192a30
    0x2192a86: mov    eax,DWORD PTR [rsp+0x4]
    0x2192a8a: mov    DWORD PTR [r12+0x30],eax
    0x2192a8f: mov    BYTE PTR [r12+0x58],0x0
    0x2192a95: mov    edi,DWORD PTR [rsp+0x8]
    0x2192a99: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2192a9e: mov    rdi,rax
    0x2192aa1: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x2192aa6: mov    rdi,rax
    0x2192aa9: call   1fb5380 <GameCore::AI::GrandStrategic::GetCityPlanner()@plt>
    0x2192aae: mov    QWORD PTR [r12+0x60],rax
    0x2192ab3: add    r12,0x40
    0x2192ab7: mov    rdi,r12
    0x2192aba: call   1e40580 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2192abf: mov    rbx,rax
    0x2192ac2: mov    rdi,r12
    0x2192ac5: call   1eb0950 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2192aca: mov    rbp,rax
    0x2192acd: cmp    rbx,rbp
    0x2192ad0: je     2192af4
    0x2192ad2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2192ae0: mov    rdi,rbx
    0x2192ae3: call   1eed430 <GameCore::AI::PlotEvaluation::Reset()@plt>
    0x2192ae8: add    rbx,0xd8
    0x2192aef: cmp    rbp,rbx
    0x2192af2: jne    2192ae0
    0x2192af4: add    rsp,0x18
    0x2192af8: pop    rbx
    0x2192af9: pop    r12
    0x2192afb: pop    r13
    0x2192afd: pop    r14
    0x2192aff: pop    r15
    0x2192b01: pop    rbp
    0x2192b02: ret
    */
    throw "TODO: reconstruct 0x2192960";
}
// XP2 pending 0x2192b10
void GameCore::AI::SiteEvaluationJob::Execute(const uint32 threadId) {
    /* XP2 assembly
    0x2192b10: push   rbp
    0x2192b11: push   r15
    0x2192b13: push   r14
    0x2192b15: push   r13
    0x2192b17: push   r12
    0x2192b19: push   rbx
    0x2192b1a: sub    rsp,0x78
    0x2192b1e: mov    r14,rdi
    0x2192b21: cmp    DWORD PTR [r14+0x30],0xffffffff
    0x2192b26: je     2192c37
    0x2192b2c: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2192b31: mov    r12,rax
    0x2192b34: mov    rdi,r12
    0x2192b37: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2192b3c: test   eax,eax
    0x2192b3e: jle    2192c37
    0x2192b44: lea    r15,[r14+0x40]
    0x2192b48: xor    r13d,r13d
    0x2192b4b: xor    ebp,ebp
    0x2192b4d: nop    DWORD PTR [rax]
    0x2192b50: mov    rax,QWORD PTR [r12]
    0x2192b54: mov    rdi,r12
    0x2192b57: mov    esi,ebp
    0x2192b59: call   QWORD PTR [rax+0x58]
    0x2192b5c: mov    rbx,rax
    0x2192b5f: test   rbx,rbx
    0x2192b62: je     2192bb0
    0x2192b64: mov    rdi,rbx
    0x2192b67: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x2192b6c: test   rax,rax
    0x2192b6f: je     2192bb0
    0x2192b71: mov    rdi,rbx
    0x2192b74: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x2192b79: mov    rdi,rax
    0x2192b7c: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x2192b81: cmp    eax,DWORD PTR [r14+0x30]
    0x2192b85: jne    2192bb0
    0x2192b87: movsxd rsi,r13d
    0x2192b8a: add    r13d,0x1
    0x2192b8e: mov    rdi,r15
    0x2192b91: call   1f527f0 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2192b96: mov    rdi,r14
    0x2192b99: mov    rsi,rbx
    0x2192b9c: mov    rdx,rax
    0x2192b9f: call   1e916e0 <GameCore::AI::SiteEvaluationJob::EvaluatePlot(GameCore::Map::Plot::Instance const*, GameCore::AI::PlotEvaluation&) const@plt>
    0x2192ba4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2192bb0: add    ebp,0x1
    0x2192bb3: mov    rdi,r12
    0x2192bb6: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2192bbb: cmp    ebp,eax
    0x2192bbd: jl     2192b50
    0x2192bbf: test   r13d,r13d
    0x2192bc2: jle    2192c37
    0x2192bc4: movsxd rax,r13d
    0x2192bc7: mov    QWORD PTR [rsp+0x8],rax
    0x2192bcc: xor    ebx,ebx
    0x2192bce: lea    r13,[rsp+0x18]
    0x2192bd3: lea    r12,[rsp+0x10]
    0x2192bd8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2192be0: mov    rbp,QWORD PTR [r14+0x60]
    0x2192be4: mov    rdi,r15
    0x2192be7: mov    rsi,rbx
    0x2192bea: call   1f527f0 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2192bef: xor    ecx,ecx
    0x2192bf1: mov    rdi,r13
    0x2192bf4: mov    rsi,rbp
    0x2192bf7: mov    rdx,rax
    0x2192bfa: call   1e6e380 <GameCore::AI::CityPlanner::ScorePlot(GameCore::AI::PlotEvaluation const&, GameCore::AI::SettleScoreInformation*) const@plt>
    0x2192bff: mov    rdi,r12
    0x2192c02: mov    rsi,r13
    0x2192c05: call   1f54110 <GameAttribute::Value() const@plt>
    0x2192c0a: mov    rdi,r15
    0x2192c0d: mov    rsi,rbx
    0x2192c10: call   1f527f0 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2192c15: lea    rdi,[rax+0xd0]
    0x2192c1c: mov    rsi,r12
    0x2192c1f: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2192c24: mov    rdi,r13
    0x2192c27: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x2192c2c: add    rbx,0x1
    0x2192c30: cmp    rbx,QWORD PTR [rsp+0x8]
    0x2192c35: jl     2192be0
    0x2192c37: lea    r15,[r14+0x40]
    0x2192c3b: mov    rdi,r15
    0x2192c3e: call   1e40580 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2192c43: mov    r12,rax
    0x2192c46: mov    rdi,r15
    0x2192c49: call   1eb0950 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2192c4e: mov    r13,rax
    0x2192c51: sub    rax,r12
    0x2192c54: mov    rcx,rax
    0x2192c57: sar    rcx,0x3
    0x2192c5b: movabs rbx,0x84bda12f684bda13
    0x2192c65: imul   rbx,rcx
    0x2192c69: test   rax,rax
    0x2192c6c: jle    2192c7e
    0x2192c6e: mov    rdi,rbx
    0x2192c71: call   1f76130 <std::__1::pair<GameCore::AI::PlotEvaluation*, long> std::__1::get_temporary_buffer<GameCore::AI::PlotEvaluation>(long)@plt>
    0x2192c76: mov    rbp,rax
    0x2192c79: mov    r9,rdx
    0x2192c7c: jmp    2192c83
    0x2192c7e: xor    ebp,ebp
    0x2192c80: xor    r9d,r9d
    0x2192c83: lea    rdx,[rsp+0x18]
    0x2192c88: mov    rdi,r12
    0x2192c8b: mov    rsi,r13
    0x2192c8e: mov    rcx,rbx
    0x2192c91: mov    r8,rbp
    0x2192c94: call   21938e0 <void std::__1::__stable_sort<GameCore::AI::SiteEvaluationJob::Execute(unsigned int)::$_0&, GameCore::AI::PlotEvaluation*>(GameCore::AI::PlotEvaluation*, GameCore::AI::PlotEvaluation*, GameCore::AI::SiteEvaluationJob::Execute(unsigned int)::$_0&, std::__1::iterator_traits<GameCore::AI::PlotEvaluation*>::difference_type, std::__1::iterator_traits<GameCore::AI::PlotEvaluation*>::value_type*, long)>
    0x2192c99: test   rbp,rbp
    0x2192c9c: je     2192ca6
    0x2192c9e: mov    rdi,rbp
    0x2192ca1: call   1e79f60 <operator delete(void*)@plt>
    0x2192ca6: xor    esi,esi
    0x2192ca8: mov    rdi,r15
    0x2192cab: call   1f527f0 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2192cb0: cmp    BYTE PTR [rax+0x82],0x0
    0x2192cb7: je     2192cfe
    0x2192cb9: xor    esi,esi
    0x2192cbb: mov    rdi,r15
    0x2192cbe: call   1f527f0 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2192cc3: lea    rbx,[rax+0xd0]
    0x2192cca: lea    rbp,[rsp+0x18]
    0x2192ccf: xor    esi,esi
    0x2192cd1: mov    rdi,rbp
    0x2192cd4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2192cd9: mov    rdi,rbx
    0x2192cdc: mov    rsi,rbp
    0x2192cdf: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x2192ce4: test   al,al
    0x2192ce6: je     2192cfe
    0x2192ce8: mov    BYTE PTR [r14+0x58],0x1
    0x2192ced: xor    esi,esi
    0x2192cef: mov    rdi,r15
    0x2192cf2: call   1f527f0 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2192cf7: mov    rax,QWORD PTR [rax]
    0x2192cfa: mov    QWORD PTR [r14+0x34],rax
    0x2192cfe: mov    BYTE PTR [r14+0x59],0x1
    0x2192d03: add    rsp,0x78
    0x2192d07: pop    rbx
    0x2192d08: pop    r12
    0x2192d0a: pop    r13
    0x2192d0c: pop    r14
    0x2192d0e: pop    r15
    0x2192d10: pop    rbp
    0x2192d11: ret
    0x2192d12: mov    rbx,rax
    0x2192d15: test   rbp,rbp
    0x2192d18: je     2192d37
    0x2192d1a: mov    rdi,rbp
    0x2192d1d: call   1e79f60 <operator delete(void*)@plt>
    0x2192d22: mov    rdi,rbx
    0x2192d25: call   1f76d40 <_Unwind_Resume@plt>
    0x2192d2a: mov    rbx,rax
    0x2192d2d: lea    rdi,[rsp+0x18]
    0x2192d32: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x2192d37: mov    rdi,rbx
    0x2192d3a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2192b10";
}
// XP2 pending 0x21933d0
void GameCore::AI::SiteEvaluationJob::Log() const {
    /* XP2 assembly
    0x21933d0: push   rbp
    0x21933d1: push   r15
    0x21933d3: push   r14
    0x21933d5: push   r13
    0x21933d7: push   r12
    0x21933d9: push   rbx
    0x21933da: sub    rsp,0xe8
    0x21933e1: mov    rbp,rdi
    0x21933e4: lea    rdi,[rip+0xc94c1f]        # 2e2800a <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x1ca>
    0x21933eb: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21933f0: mov    ebx,eax
    0x21933f2: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21933f7: mov    rcx,QWORD PTR [rax]
    0x21933fa: mov    rdi,rax
    0x21933fd: mov    esi,ebx
    0x21933ff: call   QWORD PTR [rcx+0x38]
    0x2193402: test   eax,eax
    0x2193404: je     219384e
    0x219340a: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x219340f: mov    rcx,QWORD PTR [rax]
    0x2193412: mov    rdi,rax
    0x2193415: mov    esi,ebx
    0x2193417: call   QWORD PTR [rcx+0x48]
    0x219341a: mov    rbx,rax
    0x219341d: test   rbx,rbx
    0x2193420: je     219384e
    0x2193426: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x219342b: mov    rdi,rax
    0x219342e: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2193433: mov    DWORD PTR [rsp+0x3c],eax
    0x2193437: lea    rdi,[rsp+0xa8]
    0x219343f: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2193444: lea    rdi,[rsp+0xc8]
    0x219344c: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2193451: lea    rdi,[rsp+0x18]
    0x2193456: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x219345b: lea    rdi,[rsp+0x10]
    0x2193460: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2193465: lea    rdi,[rsp+0x8]
    0x219346a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x219346f: mov    rdi,rsp
    0x2193472: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2193477: lea    rdi,[rsp+0x18]
    0x219347c: mov    esi,0x48
    0x2193481: call   1f07db0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Reserve(unsigned long)@plt>
    0x2193486: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x219348b: mov    rdi,rax
    0x219348e: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x2193493: shl    eax,0x2
    0x2193496: lea    rdi,[rsp+0x10]
    0x219349b: mov    rsi,rax
    0x219349e: call   1f07db0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Reserve(unsigned long)@plt>
    0x21934a3: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x21934a8: mov    rdi,rax
    0x21934ab: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x21934b0: shl    eax,0x2
    0x21934b3: lea    rdi,[rsp+0x8]
    0x21934b8: mov    rsi,rax
    0x21934bb: call   1f07db0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Reserve(unsigned long)@plt>
    0x21934c0: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x21934c5: mov    rdi,rax
    0x21934c8: call   1ea1ad0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::GetCount() const@plt>
    0x21934cd: shl    eax,0x2
    0x21934d0: mov    rdi,rsp
    0x21934d3: mov    rsi,rax
    0x21934d6: call   1f07db0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Reserve(unsigned long)@plt>
    0x21934db: mov    QWORD PTR [rsp+0x40],rbx
    0x21934e0: lea    rdi,[rsp+0x28]
    0x21934e5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21934ea: lea    rbx,[rbp+0x40]
    0x21934ee: mov    rdi,rbx
    0x21934f1: call   1e723b0 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21934f6: mov    r14,rax
    0x21934f9: mov    rdi,rbx
    0x21934fc: call   1f4ef70 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2193501: cmp    r14,rax
    0x2193504: je     2193804
    0x219350a: lea    rcx,[rsp+0xa8]
    0x2193512: lea    r13,[rsp+0x18]
    0x2193517: lea    r15,[rip+0xc9c2fa]        # 2e2f818 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x188>
    0x219351e: lea    r12,[rsp+0x28]
    0x2193523: mov    QWORD PTR [rsp+0xa0],rbp
    0x219352b: mov    QWORD PTR [rsp+0x98],rax
    0x2193533: lea    rsi,[r14+0x10]
    0x2193537: mov    rdi,rcx
    0x219353a: call   1e55d10 <AutoVariableString& operator<< <int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions>(AutoVariableString&, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    0x219353f: lea    rsi,[r14+0x30]
    0x2193543: lea    rdi,[rsp+0xc8]
    0x219354b: call   1e55d10 <AutoVariableString& operator<< <int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions>(AutoVariableString&, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    0x2193550: mov    rdi,r13
    0x2193553: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2193558: lea    rbx,[r14+0x50]
    0x219355c: xor    ebp,ebp
    0x219355e: xchg   ax,ax
    0x2193560: mov    rdi,rbx
    0x2193563: mov    esi,ebp
    0x2193565: call   1f83190 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::operator[](int) const@plt>
    0x219356a: mov    edx,DWORD PTR [rax]
    0x219356c: xor    eax,eax
    0x219356e: mov    rdi,r12
    0x2193571: mov    rsi,r15
    0x2193574: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2193579: mov    rdi,r13
    0x219357c: mov    rsi,r12
    0x219357f: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2193584: add    ebp,0x1
    0x2193587: cmp    ebp,0x12
    0x219358a: jb     2193560
    0x219358c: lea    rdi,[rsp+0x10]
    0x2193591: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2193596: lea    rdi,[rsp+0x8]
    0x219359b: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21935a0: lea    rbp,[r14+0x88]
    0x21935a7: lea    rax,[r14+0xa0]
    0x21935ae: mov    QWORD PTR [rsp+0x20],rax
    0x21935b3: xor    ebx,ebx
    0x21935b5: jmp    21935c4
    0x21935b7: nop    WORD PTR [rax+rax*1+0x0]
    0x21935c0: add    rbx,0x1
    0x21935c4: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x21935c9: mov    rdi,rax
    0x21935cc: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x21935d1: mov    eax,eax
    0x21935d3: cmp    rbx,rax
    0x21935d6: jae    219362a
    0x21935d8: mov    rdi,rbp
    0x21935db: mov    rsi,rbx
    0x21935de: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21935e3: mov    edx,DWORD PTR [rax]
    0x21935e5: xor    eax,eax
    0x21935e7: mov    rdi,r12
    0x21935ea: mov    rsi,r15
    0x21935ed: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21935f2: lea    rdi,[rsp+0x10]
    0x21935f7: mov    rsi,r12
    0x21935fa: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21935ff: mov    rdi,QWORD PTR [rsp+0x20]
    0x2193604: mov    rsi,rbx
    0x2193607: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x219360c: mov    edx,DWORD PTR [rax]
    0x219360e: xor    eax,eax
    0x2193610: mov    rdi,r12
    0x2193613: mov    rsi,r15
    0x2193616: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x219361b: lea    rdi,[rsp+0x8]
    0x2193620: mov    rsi,r12
    0x2193623: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2193628: jmp    21935c0
    0x219362a: mov    rdi,rsp
    0x219362d: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2193632: lea    rbp,[r14+0xb8]
    0x2193639: xor    ebx,ebx
    0x219363b: jmp    2193641
    0x219363d: add    rbx,0x1
    0x2193641: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2193646: mov    rdi,rax
    0x2193649: call   1ea1ad0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::GetCount() const@plt>
    0x219364e: mov    eax,eax
    0x2193650: cmp    rbx,rax
    0x2193653: jae    219367c
    0x2193655: mov    rdi,rbp
    0x2193658: mov    rsi,rbx
    0x219365b: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2193660: mov    edx,DWORD PTR [rax]
    0x2193662: xor    eax,eax
    0x2193664: mov    rdi,r12
    0x2193667: mov    rsi,r15
    0x219366a: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x219366f: mov    rdi,rsp
    0x2193672: mov    rsi,r12
    0x2193675: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x219367a: jmp    219363d
    0x219367c: mov    rax,QWORD PTR [rsp+0x40]
    0x2193681: mov    rax,QWORD PTR [rax]
    0x2193684: mov    rax,QWORD PTR [rax+0x10]
    0x2193688: mov    QWORD PTR [rsp+0x20],rax
    0x219368d: mov    rax,QWORD PTR [rsp+0xa0]
    0x2193695: mov    ecx,DWORD PTR [rax+0x28]
    0x2193698: mov    DWORD PTR [rsp+0x38],ecx
    0x219369c: mov    eax,DWORD PTR [rax+0x30]
    0x219369f: mov    DWORD PTR [rsp+0x34],eax
    0x21936a3: mov    eax,DWORD PTR [r14]
    0x21936a6: mov    DWORD PTR [rsp+0x30],eax
    0x21936aa: mov    eax,DWORD PTR [r14+0x4]
    0x21936ae: mov    QWORD PTR [rsp+0x90],rax
    0x21936b6: lea    rdi,[rsp+0xa8]
    0x21936be: call   1f1d630 <eastl::basic_string<char, eastl::allocator>::c_str() const@plt>
    0x21936c3: mov    QWORD PTR [rsp+0x88],rax
    0x21936cb: lea    rdi,[rsp+0xc8]
    0x21936d3: call   1f1d630 <eastl::basic_string<char, eastl::allocator>::c_str() const@plt>
    0x21936d8: mov    QWORD PTR [rsp+0x80],rax
    0x21936e0: mov    rdi,r13
    0x21936e3: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21936e8: mov    QWORD PTR [rsp+0x78],rax
    0x21936ed: mov    eax,DWORD PTR [r14+0x70]
    0x21936f1: mov    QWORD PTR [rsp+0x70],rax
    0x21936f6: cmp    BYTE PTR [r14+0x80],0x0
    0x21936fe: lea    rbp,[rip+0xc9c159]        # 2e2f85e <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x1ce>
    0x2193705: mov    rdx,rbp
    0x2193708: lea    rax,[rip+0xc9c154]        # 2e2f863 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x1d3>
    0x219370f: cmove  rdx,rax
    0x2193713: mov    QWORD PTR [rsp+0x68],rdx
    0x2193718: cmp    BYTE PTR [r14+0x81],0x0
    0x2193720: mov    rbx,rbp
    0x2193723: cmove  rbx,rax
    0x2193727: cmp    BYTE PTR [r14+0x82],0x0
    0x219372f: mov    edx,DWORD PTR [r14+0x74]
    0x2193733: mov    QWORD PTR [rsp+0x60],rdx
    0x2193738: cmove  rbp,rax
    0x219373c: mov    eax,DWORD PTR [r14+0x84]
    0x2193743: mov    QWORD PTR [rsp+0x58],rax
    0x2193748: lea    rdi,[rsp+0x10]
    0x219374d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2193752: mov    QWORD PTR [rsp+0x50],rax
    0x2193757: lea    rdi,[rsp+0x8]
    0x219375c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2193761: mov    QWORD PTR [rsp+0x48],rax
    0x2193766: mov    rdi,rsp
    0x2193769: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x219376e: mov    r10,rax
    0x2193771: sub    rsp,0x8
    0x2193775: mov    eax,0x0
    0x219377a: mov    rdi,QWORD PTR [rsp+0x48]
    0x219377f: lea    rsi,[rip+0xc9c096]        # 2e2f81c <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x18c>
    0x2193786: mov    edx,DWORD PTR [rsp+0x44]
    0x219378a: mov    ecx,DWORD PTR [rsp+0x40]
    0x219378e: mov    r8d,DWORD PTR [rsp+0x3c]
    0x2193793: mov    r9d,DWORD PTR [rsp+0x38]
    0x2193798: push   r10
    0x219379a: push   QWORD PTR [rsp+0x58]
    0x219379e: push   QWORD PTR [rsp+0x68]
    0x21937a2: push   QWORD PTR [rsp+0x78]
    0x21937a6: push   rbp
    0x21937a7: push   rbx
    0x21937a8: push   QWORD PTR [rsp+0xa0]
    0x21937af: push   QWORD PTR [rsp+0xa0]
    0x21937b6: push   QWORD PTR [rsp+0xb8]
    0x21937bd: push   QWORD PTR [rsp+0xc8]
    0x21937c4: push   QWORD PTR [rsp+0xd8]
    0x21937cb: push   QWORD PTR [rsp+0xe8]
    0x21937d2: push   QWORD PTR [rsp+0xf8]
    0x21937d9: call   QWORD PTR [rsp+0x90]
    0x21937e0: add    rsp,0x70
    0x21937e4: add    r14,0xd8
    0x21937eb: mov    rax,QWORD PTR [rsp+0x98]
    0x21937f3: cmp    r14,rax
    0x21937f6: lea    rcx,[rsp+0xa8]
    0x21937fe: jne    2193533
    0x2193804: lea    rdi,[rsp+0x28]
    0x2193809: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x219380e: mov    rdi,rsp
    0x2193811: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2193816: lea    rdi,[rsp+0x8]
    0x219381b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2193820: lea    rdi,[rsp+0x10]
    0x2193825: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x219382a: lea    rdi,[rsp+0x18]
    0x219382f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2193834: lea    rdi,[rsp+0xc8]
    0x219383c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2193841: lea    rdi,[rsp+0xa8]
    0x2193849: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x219384e: add    rsp,0xe8
    0x2193855: pop    rbx
    0x2193856: pop    r12
    0x2193858: pop    r13
    0x219385a: pop    r14
    0x219385c: pop    r15
    0x219385e: pop    rbp
    0x219385f: ret
    0x2193860: mov    rbx,rax
    0x2193863: jmp    2193896
    0x2193865: mov    rbx,rax
    0x2193868: jmp    219389e
    0x219386a: mov    rbx,rax
    0x219386d: jmp    21938a8
    0x219386f: mov    rbx,rax
    0x2193872: jmp    21938b2
    0x2193874: mov    rbx,rax
    0x2193877: jmp    21938bc
    0x2193879: mov    rbx,rax
    0x219387c: jmp    21938c9
    0x219387e: mov    rbx,rax
    0x2193881: jmp    2193896
    0x2193883: jmp    2193889
    0x2193885: jmp    2193889
    0x2193887: jmp    2193889
    0x2193889: mov    rbx,rax
    0x219388c: lea    rdi,[rsp+0x28]
    0x2193891: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2193896: mov    rdi,rsp
    0x2193899: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x219389e: lea    rdi,[rsp+0x8]
    0x21938a3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21938a8: lea    rdi,[rsp+0x10]
    0x21938ad: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21938b2: lea    rdi,[rsp+0x18]
    0x21938b7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21938bc: lea    rdi,[rsp+0xc8]
    0x21938c4: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21938c9: lea    rdi,[rsp+0xa8]
    0x21938d1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21938d6: mov    rdi,rbx
    0x21938d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21933d0";
}
// XP2 pending 0x21922f0
AutoVariableString GameCore::AI::SiteEvaluationJob::toString() const {
    /* XP2 assembly
    0x21922f0: push   r14
    0x21922f2: push   rbx
    0x21922f3: push   rax
    0x21922f4: mov    rbx,rsi
    0x21922f7: mov    r14,rdi
    0x21922fa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x21922ff: mov    esi,0x40
    0x2192304: mov    rdi,r14
    0x2192307: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x219230c: mov    edx,DWORD PTR [rbx+0x28]
    0x219230f: mov    ecx,DWORD PTR [rbx+0x30]
    0x2192312: cmp    BYTE PTR [rbx+0x58],0x0
    0x2192316: lea    rax,[rip+0xc9d579]        # 2e2f896 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x206>
    0x219231d: lea    r8,[rip+0xc9d56e]        # 2e2f892 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x202>
    0x2192324: cmove  r8,rax
    0x2192328: mov    r9d,DWORD PTR [rbx+0x34]
    0x219232c: mov    eax,DWORD PTR [rbx+0x38]
    0x219232f: mov    DWORD PTR [rsp],eax
    0x2192332: lea    rsi,[rip+0xc9d530]        # 2e2f869 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x1d9>
    0x2192339: xor    eax,eax
    0x219233b: mov    rdi,r14
    0x219233e: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2192343: mov    rax,r14
    0x2192346: add    rsp,0x8
    0x219234a: pop    rbx
    0x219234b: pop    r14
    0x219234d: ret
    0x219234e: mov    rbx,rax
    0x2192351: mov    rdi,r14
    0x2192354: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2192359: mov    rdi,rbx
    0x219235c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21922f0";
}
// XP2 pending 0x2192d40
bool GameCore::AI::SiteEvaluationJob::EvaluatePlot(const GameCore::Map::Plot::Instance * plot, GameCore::AI::PlotEvaluation & eval) const {
    /* XP2 assembly
    0x2192d40: push   rbp
    0x2192d41: push   r15
    0x2192d43: push   r14
    0x2192d45: push   r13
    0x2192d47: push   r12
    0x2192d49: push   rbx
    0x2192d4a: sub    rsp,0x88
    0x2192d51: mov    r12,rdx
    0x2192d54: mov    rbp,rsi
    0x2192d57: mov    rbx,rdi
    0x2192d5a: mov    rdi,r12
    0x2192d5d: call   1eed430 <GameCore::AI::PlotEvaluation::Reset()@plt>
    0x2192d62: mov    rdi,rsp
    0x2192d65: mov    rsi,rbp
    0x2192d68: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2192d6d: mov    rax,QWORD PTR [rsp]
    0x2192d71: mov    QWORD PTR [r12],rax
    0x2192d75: mov    BYTE PTR [r12+0x82],0x1
    0x2192d7e: lea    rdi,[r12+0xa0]
    0x2192d86: mov    QWORD PTR [rsp+0x38],rdi
    0x2192d8b: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2192d90: test   eax,eax
    0x2192d92: je     2193222
    0x2192d98: mov    QWORD PTR [rsp+0x10],rbx
    0x2192d9d: mov    edi,DWORD PTR [rbx+0x28]
    0x2192da0: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2192da5: mov    QWORD PTR [rsp+0x18],rax
    0x2192daa: mov    rdi,rax
    0x2192dad: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2192db2: mov    edi,eax
    0x2192db4: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x2192db9: mov    r14,rax
    0x2192dbc: test   rbp,rbp
    0x2192dbf: je     2193219
    0x2192dc5: mov    rbx,rsp
    0x2192dc8: mov    rdi,rbx
    0x2192dcb: mov    rsi,rbp
    0x2192dce: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2192dd3: mov    rdi,r14
    0x2192dd6: mov    rsi,rbx
    0x2192dd9: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x2192dde: test   al,al
    0x2192de0: je     2193219
    0x2192de6: mov    rdi,QWORD PTR [rsp+0x10]
    0x2192deb: mov    rsi,rbp
    0x2192dee: call   1ea3fd0 <GameCore::AI::SiteEvaluationJob::CanFoundCity(GameCore::Map::Plot::Instance const*) const@plt>
    0x2192df3: test   al,al
    0x2192df5: je     2193219
    0x2192dfb: mov    esi,0xffffffff
    0x2192e00: mov    rdi,rbp
    0x2192e03: call   1fb8ea8 <GameCore::Map::Plot::Instance::IsCoastalLand(int) const@plt>
    0x2192e08: test   al,al
    0x2192e0a: je     2192e15
    0x2192e0c: mov    BYTE PTR [r12+0x80],0x1
    0x2192e15: mov    rdi,rbp
    0x2192e18: call   1fb9270 <GameCore::Map::Plot::Instance::IsFreshWater() const@plt>
    0x2192e1d: test   al,al
    0x2192e1f: je     2192e2a
    0x2192e21: mov    BYTE PTR [r12+0x81],0x1
    0x2192e2a: mov    QWORD PTR [rsp+0x68],r14
    0x2192e2f: lea    rbx,[r12+0x88]
    0x2192e37: mov    rdi,rbx
    0x2192e3a: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2192e3f: mov    r14,rax
    0x2192e42: mov    QWORD PTR [rsp+0x40],rbx
    0x2192e47: mov    rdi,rbx
    0x2192e4a: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2192e4f: sub    rax,r14
    0x2192e52: test   rax,rax
    0x2192e55: jle    2192e64
    0x2192e57: xor    esi,esi
    0x2192e59: mov    rdi,r14
    0x2192e5c: mov    rdx,rax
    0x2192e5f: call   1f59c70 <memset@plt>
    0x2192e64: mov    rbx,QWORD PTR [rsp+0x38]
    0x2192e69: mov    rdi,rbx
    0x2192e6c: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2192e71: mov    r14,rax
    0x2192e74: mov    rdi,rbx
    0x2192e77: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2192e7c: sub    rax,r14
    0x2192e7f: test   rax,rax
    0x2192e82: jle    2192e91
    0x2192e84: xor    esi,esi
    0x2192e86: mov    rdi,r14
    0x2192e89: mov    rdx,rax
    0x2192e8c: call   1f59c70 <memset@plt>
    0x2192e91: mov    QWORD PTR [rsp+0x20],rbp
    0x2192e96: lea    rbp,[r12+0xb8]
    0x2192e9e: mov    rdi,rbp
    0x2192ea1: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2192ea6: mov    rbx,rax
    0x2192ea9: mov    QWORD PTR [rsp+0x48],rbp
    0x2192eae: mov    rdi,rbp
    0x2192eb1: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2192eb6: sub    rax,rbx
    0x2192eb9: test   rax,rax
    0x2192ebc: jle    2192ecb
    0x2192ebe: xor    esi,esi
    0x2192ec0: mov    rdi,rbx
    0x2192ec3: mov    rdx,rax
    0x2192ec6: call   1f59c70 <memset@plt>
    0x2192ecb: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2192ed0: mov    r13,rax
    0x2192ed3: mov    rdi,QWORD PTR [rsp+0x18]
    0x2192ed8: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2192edd: mov    rdi,rax
    0x2192ee0: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x2192ee5: mov    rbx,rax
    0x2192ee8: mov    rdi,rbx
    0x2192eeb: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x2192ef0: mov    QWORD PTR [rsp],rax
    0x2192ef4: mov    rdi,rbx
    0x2192ef7: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x2192efc: mov    QWORD PTR [rsp+0x28],rax
    0x2192f01: mov    rdi,rsp
    0x2192f04: lea    rsi,[rsp+0x28]
    0x2192f09: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2192f0e: test   al,al
    0x2192f10: mov    r14,QWORD PTR [rsp+0x20]
    0x2192f15: je     2192f7a
    0x2192f17: mov    rbx,rsp
    0x2192f1a: lea    r15,[rsp+0x80]
    0x2192f22: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2192f30: mov    rdi,rbx
    0x2192f33: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2192f38: mov    rdi,rax
    0x2192f3b: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2192f40: mov    rbp,rax
    0x2192f43: mov    rdi,r15
    0x2192f46: mov    rsi,r14
    0x2192f49: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2192f4e: mov    rdi,r13
    0x2192f51: mov    rsi,rbp
    0x2192f54: mov    rdx,r15
    0x2192f57: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2192f5c: mov    DWORD PTR [r12+0x70],eax
    0x2192f61: mov    rdi,rbx
    0x2192f64: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2192f69: mov    rdi,rbx
    0x2192f6c: lea    rsi,[rsp+0x28]
    0x2192f71: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2192f76: test   al,al
    0x2192f78: jne    2192f30
    0x2192f7a: lea    rax,[r12+0x50]
    0x2192f7f: mov    QWORD PTR [rsp+0x58],rax
    0x2192f84: lea    rax,[r12+0x30]
    0x2192f89: mov    QWORD PTR [rsp+0x70],rax
    0x2192f8e: mov    QWORD PTR [rsp+0x30],r12
    0x2192f93: lea    rax,[r12+0x10]
    0x2192f98: mov    QWORD PTR [rsp+0x60],rax
    0x2192f9d: mov    DWORD PTR [rsp+0xc],0xfffffffb
    0x2192fa5: mov    r12,QWORD PTR [rsp+0x10]
    0x2192faa: mov    rbx,r13
    0x2192fad: nop    DWORD PTR [rax]
    0x2192fb0: mov    r14d,0xfffffffb
    0x2192fb6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2192fc0: lea    rbp,[rsp+0x78]
    0x2192fc5: mov    rdi,rbp
    0x2192fc8: mov    rsi,QWORD PTR [rsp+0x20]
    0x2192fcd: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2192fd2: mov    r8d,0x5
    0x2192fd8: mov    r13,rbx
    0x2192fdb: mov    rdi,rbx
    0x2192fde: mov    rsi,rbp
    0x2192fe1: mov    edx,DWORD PTR [rsp+0xc]
    0x2192fe5: mov    ecx,r14d
    0x2192fe8: call   1f786b0 <GameCore::Map::IInstance::GetPlotFromDeltaWithRangeCheck(GameCore::PlotCoord, int, int, int) const@plt>
    0x2192fed: mov    rbx,rax
    0x2192ff0: test   rbx,rbx
    0x2192ff3: je     21931f0
    0x2192ff9: mov    rbp,rsp
    0x2192ffc: mov    rdi,rbp
    0x2192fff: mov    rsi,rbx
    0x2193002: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2193007: mov    rdi,QWORD PTR [rsp+0x68]
    0x219300c: mov    rsi,rbp
    0x219300f: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x2193014: test   al,al
    0x2193016: je     21931f0
    0x219301c: mov    r15,rsp
    0x219301f: mov    rdi,r15
    0x2193022: mov    rsi,QWORD PTR [rsp+0x20]
    0x2193027: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219302c: lea    rbp,[rsp+0x28]
    0x2193031: mov    rdi,rbp
    0x2193034: mov    rsi,rbx
    0x2193037: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219303c: mov    rdi,r13
    0x219303f: mov    rsi,r15
    0x2193042: mov    rdx,rbp
    0x2193045: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219304a: mov    r15d,eax
    0x219304d: cmp    r15d,0x5
    0x2193051: jg     21931f0
    0x2193057: mov    rdi,rbx
    0x219305a: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x219305f: mov    rdi,QWORD PTR [rsp+0x58]
    0x2193064: mov    esi,eax
    0x2193066: call   1ee39a0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::operator[](int)@plt>
    0x219306b: add    DWORD PTR [rax],0x1
    0x219306e: mov    rdi,rbx
    0x2193071: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2193076: cmp    eax,0xffffffff
    0x2193079: je     219308e
    0x219307b: mov    rdi,rbx
    0x219307e: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2193083: cmp    eax,DWORD PTR [r12+0x28]
    0x2193088: jne    21931c3
    0x219308e: test   r15d,r15d
    0x2193091: je     21931f0
    0x2193097: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x219309c: mov    rdi,rax
    0x219309f: call   1f48be0 <GameCore::Game::GlobalParameters::CITY_MIN_RANGE() const@plt>
    0x21930a4: cmp    r15d,eax
    0x21930a7: jg     21931f0
    0x21930ad: mov    rax,QWORD PTR [rip+0x19887b4]        # 3b1b868 <GameCore::NUM_YIELD_TYPES-0xec0a0>
    0x21930b4: cmp    DWORD PTR [rax],0x0
    0x21930b7: jle    2193107
    0x21930b9: xor    ebp,ebp
    0x21930bb: nop    DWORD PTR [rax+rax*1+0x0]
    0x21930c0: mov    rdi,r12
    0x21930c3: mov    rsi,rbx
    0x21930c6: mov    edx,ebp
    0x21930c8: call   1e7f300 <GameCore::AI::SiteEvaluationJob::CalculatePotentialYield(GameCore::Map::Plot::Instance const*, GameCore::YieldTypes) const@plt>
    0x21930cd: mov    r12d,eax
    0x21930d0: mov    rdi,QWORD PTR [rsp+0x70]
    0x21930d5: mov    esi,ebp
    0x21930d7: call   1ebc510 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x21930dc: add    DWORD PTR [rax],r12d
    0x21930df: cmp    r15d,0x1
    0x21930e3: jne    21930f4
    0x21930e5: mov    rdi,QWORD PTR [rsp+0x60]
    0x21930ea: mov    esi,ebp
    0x21930ec: call   1ebc510 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x21930f1: add    DWORD PTR [rax],r12d
    0x21930f4: add    ebp,0x1
    0x21930f7: mov    rax,QWORD PTR [rip+0x198876a]        # 3b1b868 <GameCore::NUM_YIELD_TYPES-0xec0a0>
    0x21930fe: cmp    ebp,DWORD PTR [rax]
    0x2193100: mov    r12,QWORD PTR [rsp+0x10]
    0x2193105: jl     21930c0
    0x2193107: mov    rdi,QWORD PTR [rsp+0x18]
    0x219310c: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2193111: mov    rbp,rax
    0x2193114: mov    rdi,rbx
    0x2193117: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x219311c: mov    rdi,rbp
    0x219311f: mov    esi,eax
    0x2193121: call   1e0f770 <GameCore::Player::Resources::GetVisibleResource(GameCore::ResourceTypes) const@plt>
    0x2193126: mov    ebp,eax
    0x2193128: cmp    ebp,0xffffffff
    0x219312b: je     219319e
    0x219312d: mov    rdi,rbx
    0x2193130: call   1fb90e0 <GameCore::Map::Plot::Instance::GetResourceCount() const@plt>
    0x2193135: mov    r12d,eax
    0x2193138: movsxd rsi,ebp
    0x219313b: mov    rdi,QWORD PTR [rsp+0x38]
    0x2193140: mov    QWORD PTR [rsp+0x50],rsi
    0x2193145: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x219314a: add    DWORD PTR [rax],r12d
    0x219314d: mov    r12,QWORD PTR [rsp+0x10]
    0x2193152: cmp    r15d,0x1
    0x2193156: jne    219319e
    0x2193158: mov    rdi,QWORD PTR [rsp+0x18]
    0x219315d: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2193162: xor    edx,edx
    0x2193164: mov    ecx,0x1
    0x2193169: mov    rdi,rax
    0x219316c: mov    esi,ebp
    0x219316e: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x2193173: test   eax,eax
    0x2193175: jne    2193183
    0x2193177: mov    rax,QWORD PTR [rsp+0x30]
    0x219317c: add    DWORD PTR [rax+0x84],0x1
    0x2193183: mov    rdi,rbx
    0x2193186: call   1fb90e0 <GameCore::Map::Plot::Instance::GetResourceCount() const@plt>
    0x219318b: mov    ebp,eax
    0x219318d: mov    rdi,QWORD PTR [rsp+0x40]
    0x2193192: mov    rsi,QWORD PTR [rsp+0x50]
    0x2193197: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x219319c: add    DWORD PTR [rax],ebp
    0x219319e: mov    rdi,rbx
    0x21931a1: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x21931a6: cmp    r15d,0x2
    0x21931aa: jg     21931f0
    0x21931ac: cmp    eax,0xffffffff
    0x21931af: je     21931f0
    0x21931b1: movsxd rsi,eax
    0x21931b4: mov    rdi,QWORD PTR [rsp+0x48]
    0x21931b9: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21931be: add    DWORD PTR [rax],0x1
    0x21931c1: jmp    21931f0
    0x21931c3: mov    rdi,rbx
    0x21931c6: call   1fb8a80 <GameCore::Map::Plot::Instance::IsCity() const@plt>
    0x21931cb: test   al,al
    0x21931cd: je     21931f0
    0x21931cf: mov    rcx,QWORD PTR [rsp+0x30]
    0x21931d4: mov    eax,DWORD PTR [rcx+0x74]
    0x21931d7: cmp    eax,r15d
    0x21931da: cmovle r15d,eax
    0x21931de: mov    DWORD PTR [rcx+0x74],r15d
    0x21931e2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21931f0: add    r14d,0x1
    0x21931f4: cmp    r14d,0x6
    0x21931f8: mov    rbx,r13
    0x21931fb: jne    2192fc0
    0x2193201: mov    eax,DWORD PTR [rsp+0xc]
    0x2193205: add    eax,0x1
    0x2193208: mov    DWORD PTR [rsp+0xc],eax
    0x219320c: cmp    eax,0x6
    0x219320f: jne    2192fb0
    0x2193215: mov    al,0x1
    0x2193217: jmp    2193224
    0x2193219: mov    BYTE PTR [r12+0x82],0x0
    0x2193222: xor    eax,eax
    0x2193224: add    rsp,0x88
    0x219322b: pop    rbx
    0x219322c: pop    r12
    0x219322e: pop    r13
    0x2193230: pop    r14
    0x2193232: pop    r15
    0x2193234: pop    rbp
    0x2193235: ret
    */
    throw "TODO: reconstruct 0x2192d40";
}
// XP2 pending 0x2193240
bool GameCore::AI::SiteEvaluationJob::CanFoundCity(const GameCore::Map::Plot::Instance * plot) const {
    /* XP2 assembly
    0x2193240: push   r14
    0x2193242: push   rbx
    0x2193243: push   rax
    0x2193244: test   rsi,rsi
    0x2193247: je     2193268
    0x2193249: mov    ebx,DWORD PTR [rdi+0x28]
    0x219324c: mov    r14,rsp
    0x219324f: mov    rdi,r14
    0x2193252: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2193257: mov    edi,ebx
    0x2193259: mov    rsi,r14
    0x219325c: call   1ec0cc0 <GameCore::City::Placement::IsValidFoundLocation(GameCore::PlayerTypes, GameCore::PlotCoord const&)@plt>
    0x2193261: test   eax,eax
    0x2193263: setne  al
    0x2193266: jmp    219326a
    0x2193268: xor    eax,eax
    0x219326a: add    rsp,0x8
    0x219326e: pop    rbx
    0x219326f: pop    r14
    0x2193271: ret
    */
    throw "TODO: reconstruct 0x2193240";
}
// XP2 pending 0x21932b0
int GameCore::AI::SiteEvaluationJob::GetBestImprovementFor(GameCore::YieldTypes yield, const GameCore::PlotCoord & coord, GameCore::TerrainTypes terrain, GameCore::FeatureTypes feature, GameCore::ResourceTypes resource) const {
    /* XP2 assembly
    0x21932b0: push   rbp
    0x21932b1: push   r15
    0x21932b3: push   r14
    0x21932b5: push   r13
    0x21932b7: push   r12
    0x21932b9: push   rbx
    0x21932ba: push   rax
    0x21932bb: mov    ebx,r9d
    0x21932be: mov    ebp,ecx
    0x21932c0: mov    r14,rdx
    0x21932c3: mov    r15d,esi
    0x21932c6: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21932cb: mov    rdi,rax
    0x21932ce: call   1f401c0 <GameCore::Map::Instance::GetImprovementYields() const@plt>
    0x21932d3: mov    r12,rax
    0x21932d6: cmp    ebx,0xffffffff
    0x21932d9: je     2193350
    0x21932db: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x21932e0: mov    rdi,rax
    0x21932e3: mov    esi,ebx
    0x21932e5: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x21932ea: mov    rdi,rax
    0x21932ed: call   1e027b0 <GameCore::Definition::Resource::GetImprovementCollection() const@plt>
    0x21932f2: mov    rbp,rax
    0x21932f5: mov    rdi,rbp
    0x21932f8: call   1e4a870 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::begin() const@plt>
    0x21932fd: mov    rbx,rax
    0x2193300: mov    rdi,rbp
    0x2193303: call   1eb9610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::end() const@plt>
    0x2193308: mov    r13,rax
    0x219330b: xor    ebp,ebp
    0x219330d: cmp    rbx,r13
    0x2193310: je     21933be
    0x2193316: cs nop WORD PTR [rax+rax*1+0x0]
    0x2193320: mov    rdi,QWORD PTR [rbx]
    0x2193323: call   1f2eeb0 <GameCore::Definition::Improvement_ValidResource::GetImprovementReference() const@plt>
    0x2193328: mov    rdi,rax
    0x219332b: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x2193330: mov    rdi,r12
    0x2193333: mov    esi,eax
    0x2193335: mov    edx,r15d
    0x2193338: mov    rcx,r14
    0x219333b: call   1e8daf0 <GameCore::Map::Improvement::Yields::GetYieldFrom(GameCore::ImprovementTypes, GameCore::YieldTypes, GameCore::PlotCoord const&) const@plt>
    0x2193340: cmp    eax,ebp
    0x2193342: cmovge ebp,eax
    0x2193345: add    rbx,0x8
    0x2193349: cmp    r13,rbx
    0x219334c: jne    2193320
    0x219334e: jmp    21933be
    0x2193350: call   1f96d00 <GameCore::Definitions::GetTerrainDefinitions()@plt>
    0x2193355: mov    rdi,rax
    0x2193358: mov    esi,ebp
    0x219335a: call   1e2bcd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::At(unsigned int) const@plt>
    0x219335f: mov    rdi,rax
    0x2193362: call   1fb6990 <GameCore::Definition::Terrain::GetImprovementCollection() const@plt>
    0x2193367: mov    rbp,rax
    0x219336a: mov    rdi,rbp
    0x219336d: call   1fb8500 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain>::begin() const@plt>
    0x2193372: mov    rbx,rax
    0x2193375: mov    rdi,rbp
    0x2193378: call   1e1ffa0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain>::end() const@plt>
    0x219337d: mov    r13,rax
    0x2193380: xor    ebp,ebp
    0x2193382: cmp    rbx,r13
    0x2193385: je     21933be
    0x2193387: nop    WORD PTR [rax+rax*1+0x0]
    0x2193390: mov    rdi,QWORD PTR [rbx]
    0x2193393: call   1e64e20 <GameCore::Definition::Improvement_ValidTerrain::GetImprovementReference() const@plt>
    0x2193398: mov    rdi,rax
    0x219339b: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x21933a0: mov    rdi,r12
    0x21933a3: mov    esi,eax
    0x21933a5: mov    edx,r15d
    0x21933a8: mov    rcx,r14
    0x21933ab: call   1e8daf0 <GameCore::Map::Improvement::Yields::GetYieldFrom(GameCore::ImprovementTypes, GameCore::YieldTypes, GameCore::PlotCoord const&) const@plt>
    0x21933b0: cmp    eax,ebp
    0x21933b2: cmovge ebp,eax
    0x21933b5: add    rbx,0x8
    0x21933b9: cmp    r13,rbx
    0x21933bc: jne    2193390
    0x21933be: mov    eax,ebp
    0x21933c0: add    rsp,0x8
    0x21933c4: pop    rbx
    0x21933c5: pop    r12
    0x21933c7: pop    r13
    0x21933c9: pop    r14
    0x21933cb: pop    r15
    0x21933cd: pop    rbp
    0x21933ce: ret
    */
    throw "TODO: reconstruct 0x21932b0";
}
// XP2 pending 0x2193280
int GameCore::AI::SiteEvaluationJob::CalculatePotentialYield(const GameCore::Map::Plot::Instance * plot, GameCore::YieldTypes yield) const {
    /* XP2 assembly
    0x2193280: push   rbp
    0x2193281: push   rbx
    0x2193282: push   rax
    0x2193283: mov    ebp,edx
    0x2193285: mov    rbx,rsi
    0x2193288: mov    edi,DWORD PTR [rdi+0x28]
    0x219328b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2193290: mov    rdi,rax
    0x2193293: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2193298: mov    ecx,0x1
    0x219329d: mov    rdi,rbx
    0x21932a0: mov    esi,ebp
    0x21932a2: mov    edx,eax
    0x21932a4: add    rsp,0x8
    0x21932a8: pop    rbx
    0x21932a9: pop    rbp
    0x21932aa: jmp    1e71110 <GameCore::Map::Plot::Instance::GetYield(GameCore::YieldTypes, GameCore::PlayerTypes, bool) const@plt>
    */
    throw "TODO: reconstruct 0x2193280";
}
#endif // XP2 scaffold
