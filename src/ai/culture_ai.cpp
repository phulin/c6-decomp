
#if 0 // XP2 scaffold
// GameCore::AI::CivicAnalysis
// XP2 pending 0x203c850
GameCore::AI::CivicAnalysis & GameCore::AI::CivicAnalysis::operator=(const GameCore::AI::CivicAnalysis &) {
    /* XP2 assembly
    0x203c850: push   r14
    0x203c852: push   rbx
    0x203c853: push   rax
    0x203c854: mov    rbx,rsi
    0x203c857: mov    r14,rdi
    0x203c85a: movups xmm0,XMMWORD PTR [rbx]
    0x203c85d: movups XMMWORD PTR [r14],xmm0
    0x203c861: lea    rdi,[r14+0x10]
    0x203c865: lea    rsi,[rbx+0x10]
    0x203c869: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x203c86e: lea    rdi,[r14+0x14]
    0x203c872: lea    rsi,[rbx+0x14]
    0x203c876: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x203c87b: mov    rax,QWORD PTR [rbx+0x18]
    0x203c87f: mov    QWORD PTR [r14+0x18],rax
    0x203c883: lea    rdi,[r14+0x20]
    0x203c887: lea    rsi,[rbx+0x20]
    0x203c88b: call   1e873a0 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x203c890: lea    rdi,[r14+0x38]
    0x203c894: add    rbx,0x38
    0x203c898: mov    rsi,rbx
    0x203c89b: call   1e1f040 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x203c8a0: mov    rax,r14
    0x203c8a3: add    rsp,0x8
    0x203c8a7: pop    rbx
    0x203c8a8: pop    r14
    0x203c8aa: ret
    */
    throw "TODO: reconstruct 0x203c850";
}
// XP2 pending 0x2047c60
GameCore::AI::CivicAnalysis::CivicAnalysis(const GameCore::AI::CivicAnalysis &) {
    /* XP2 assembly
    0x2047c60: push   r15
    0x2047c62: push   r14
    0x2047c64: push   rbx
    0x2047c65: mov    r15,rsi
    0x2047c68: mov    rbx,rdi
    0x2047c6b: movups xmm0,XMMWORD PTR [r15]
    0x2047c6f: movups XMMWORD PTR [rbx],xmm0
    0x2047c72: lea    rdi,[rbx+0x10]
    0x2047c76: lea    rsi,[r15+0x10]
    0x2047c7a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2047c7f: lea    rdi,[rbx+0x14]
    0x2047c83: lea    rsi,[r15+0x14]
    0x2047c87: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2047c8c: mov    rax,QWORD PTR [r15+0x18]
    0x2047c90: mov    QWORD PTR [rbx+0x18],rax
    0x2047c94: lea    r14,[rbx+0x20]
    0x2047c98: lea    rsi,[r15+0x20]
    0x2047c9c: mov    rdi,r14
    0x2047c9f: call   1f27660 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2047ca4: add    rbx,0x38
    0x2047ca8: add    r15,0x38
    0x2047cac: mov    rdi,rbx
    0x2047caf: mov    rsi,r15
    0x2047cb2: call   1f31bb0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2047cb7: pop    rbx
    0x2047cb8: pop    r14
    0x2047cba: pop    r15
    0x2047cbc: ret
    0x2047cbd: mov    rbx,rax
    0x2047cc0: mov    rdi,r14
    0x2047cc3: call   1fb8c70 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2047cc8: mov    rdi,rbx
    0x2047ccb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2047c60";
}
// XP2 pending 0x202a7e0
GameCore::AI::CivicAnalysis::CivicAnalysis() {
    /* XP2 assembly
    0x202a7e0: push   r14
    0x202a7e2: push   rbx
    0x202a7e3: push   rax
    0x202a7e4: mov    rbx,rdi
    0x202a7e7: mov    QWORD PTR [rbx],0x0
    0x202a7ee: mov    eax,0xffffffff
    0x202a7f3: mov    QWORD PTR [rbx+0x8],rax
    0x202a7f7: lea    rdi,[rbx+0x10]
    0x202a7fb: xor    esi,esi
    0x202a7fd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202a802: lea    rdi,[rbx+0x14]
    0x202a806: xor    esi,esi
    0x202a808: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202a80d: mov    QWORD PTR [rbx+0x18],0xffffffffffffffff
    0x202a815: lea    r14,[rbx+0x20]
    0x202a819: mov    rdi,r14
    0x202a81c: call   1ef8cd0 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202a821: add    rbx,0x38
    0x202a825: mov    rdi,rbx
    0x202a828: call   1f3f8a0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202a82d: add    rsp,0x8
    0x202a831: pop    rbx
    0x202a832: pop    r14
    0x202a834: ret
    0x202a835: mov    rbx,rax
    0x202a838: mov    rdi,r14
    0x202a83b: call   1fb8c70 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202a840: mov    rdi,rbx
    0x202a843: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x202a7e0";
}
// XP2 pending 0x202a850
GameCore::AI::CivicAnalysis::~CivicAnalysis() {
    /* XP2 assembly
    0x202a850: push   rbx
    0x202a851: mov    rbx,rdi
    0x202a854: lea    rdi,[rbx+0x38]
    0x202a858: call   1fb96b0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202a85d: add    rbx,0x20
    0x202a861: mov    rdi,rbx
    0x202a864: pop    rbx
    0x202a865: jmp    1fb8c70 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x202a850";
}
// XP2 pending 0x20282c0
void GameCore::AI::CivicAnalysis::Initialize(GameCore::CivicTypes civic, const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x20282c0: push   rbp
    0x20282c1: push   r15
    0x20282c3: push   r14
    0x20282c5: push   r13
    0x20282c7: push   r12
    0x20282c9: push   rbx
    0x20282ca: push   rax
    0x20282cb: mov    rbx,rdi
    0x20282ce: mov    QWORD PTR [rbx],rdx
    0x20282d1: mov    ebp,esi
    0x20282d3: mov    DWORD PTR [rbx+0x8],ebp
    0x20282d6: lea    r12,[rbx+0x20]
    0x20282da: mov    rdi,r12
    0x20282dd: call   1ed9e50 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x20282e2: lea    r14,[rbx+0x38]
    0x20282e6: mov    rdi,r14
    0x20282e9: call   1fb57e0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x20282ee: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x20282f3: mov    rdi,rax
    0x20282f6: mov    esi,ebp
    0x20282f8: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x20282fd: mov    rdi,rax
    0x2028300: call   1e45a60 <GameCore::Definition::Civic::IsRepeatable() const@plt>
    0x2028305: mov    BYTE PTR [rbx+0xf],al
    0x2028308: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x202830d: mov    rdi,rax
    0x2028310: mov    esi,ebp
    0x2028312: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x2028317: mov    r15,rax
    0x202831a: mov    rdi,r15
    0x202831d: call   1f70f90 <GameCore::Definition::Civic::GetGovernmentCollection() const@plt>
    0x2028322: mov    rdi,rax
    0x2028325: call   1ea8340 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::GetCount() const@plt>
    0x202832a: mov    esi,eax
    0x202832c: mov    rdi,r12
    0x202832f: call   1f77040 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2028334: mov    rdi,r15
    0x2028337: call   1f70f90 <GameCore::Definition::Civic::GetGovernmentCollection() const@plt>
    0x202833c: mov    rbx,rax
    0x202833f: mov    rdi,rbx
    0x2028342: call   1e01dc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::begin() const@plt>
    0x2028347: mov    rbp,rax
    0x202834a: mov    rdi,rbx
    0x202834d: call   1e4a5f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::end() const@plt>
    0x2028352: mov    rbx,rax
    0x2028355: cmp    rbp,rbx
    0x2028358: je     2028381
    0x202835a: lea    r13,[rsp+0x4]
    0x202835f: nop
    0x2028360: mov    rdi,QWORD PTR [rbp+0x0]
    0x2028364: call   1f527a0 <GameCore::Definition::Government::GetCollectionIndex() const@plt>
    0x2028369: mov    DWORD PTR [rsp+0x4],eax
    0x202836d: mov    rdi,r12
    0x2028370: mov    rsi,r13
    0x2028373: call   1ea2a00 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::GovernmentTypes const&)@plt>
    0x2028378: add    rbp,0x8
    0x202837c: cmp    rbx,rbp
    0x202837f: jne    2028360
    0x2028381: mov    rdi,r15
    0x2028384: call   1eaf970 <GameCore::Definition::Civic::GetPolicyCollection() const@plt>
    0x2028389: mov    rdi,rax
    0x202838c: call   1f52360 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::GetCount() const@plt>
    0x2028391: mov    esi,eax
    0x2028393: mov    rdi,r14
    0x2028396: call   1e56320 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x202839b: mov    rdi,r15
    0x202839e: call   1eaf970 <GameCore::Definition::Civic::GetPolicyCollection() const@plt>
    0x20283a3: mov    rbp,rax
    0x20283a6: mov    rdi,rbp
    0x20283a9: call   1f618b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::begin() const@plt>
    0x20283ae: mov    rbx,rax
    0x20283b1: mov    rdi,rbp
    0x20283b4: call   1edeb90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::end() const@plt>
    0x20283b9: mov    rbp,rax
    0x20283bc: cmp    rbx,rbp
    0x20283bf: je     20283ef
    0x20283c1: mov    r15,rsp
    0x20283c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20283d0: mov    rdi,QWORD PTR [rbx]
    0x20283d3: call   1ef2a50 <GameCore::Definition::Policy::GetCollectionIndex() const@plt>
    0x20283d8: mov    DWORD PTR [rsp],eax
    0x20283db: mov    rdi,r14
    0x20283de: mov    rsi,r15
    0x20283e1: call   1ead870 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PolicyTypes const&)@plt>
    0x20283e6: add    rbx,0x8
    0x20283ea: cmp    rbp,rbx
    0x20283ed: jne    20283d0
    0x20283ef: add    rsp,0x8
    0x20283f3: pop    rbx
    0x20283f4: pop    r12
    0x20283f6: pop    r13
    0x20283f8: pop    r14
    0x20283fa: pop    r15
    0x20283fc: pop    rbp
    0x20283fd: ret
    */
    throw "TODO: reconstruct 0x20282c0";
}
// XP2 pending 0x202a870
void GameCore::AI::CivicAnalysis::Execute(const uint32 nThreadID) {
    /* XP2 assembly
    0x202a870: push   rbp
    0x202a871: push   r15
    0x202a873: push   r14
    0x202a875: push   r13
    0x202a877: push   r12
    0x202a879: push   rbx
    0x202a87a: sub    rsp,0x88
    0x202a881: mov    r12,rdi
    0x202a884: cmp    DWORD PTR [r12+0x8],0xffffffff
    0x202a88a: je     202ac7f
    0x202a890: cmp    QWORD PTR [r12],0x0
    0x202a895: je     202ac7f
    0x202a89b: mov    DWORD PTR [r12+0x18],0xffffffff
    0x202a8a4: mov    BYTE PTR [r12+0xd],0x0
    0x202a8aa: lea    r14,[r12+0x10]
    0x202a8af: xor    esi,esi
    0x202a8b1: mov    rdi,r14
    0x202a8b4: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x202a8b9: mov    eax,DWORD PTR [r12+0x8]
    0x202a8be: mov    DWORD PTR [r12+0x1c],eax
    0x202a8c3: mov    rdi,QWORD PTR [r12]
    0x202a8c7: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x202a8cc: mov    rbp,rax
    0x202a8cf: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x202a8d4: mov    QWORD PTR [rsp+0x40],rax
    0x202a8d9: mov    QWORD PTR [rsp+0x18],rbp
    0x202a8de: mov    rdi,rbp
    0x202a8e1: call   1ed33e0 <GameCore::Player::Culture::GetCivicQueue() const@plt>
    0x202a8e6: mov    rdi,rax
    0x202a8e9: call   1e9f7f0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::Front() const@plt>
    0x202a8ee: test   rax,rax
    0x202a8f1: je     202a8fb
    0x202a8f3: mov    eax,DWORD PTR [rax]
    0x202a8f5: mov    DWORD PTR [rsp+0x24],eax
    0x202a8f9: jmp    202a903
    0x202a8fb: mov    DWORD PTR [rsp+0x24],0xffffffff
    0x202a903: lea    r15,[r12+0x8]
    0x202a908: cmp    BYTE PTR [r12+0xf],0x0
    0x202a90e: je     202ac43
    0x202a914: cmp    BYTE PTR [r12+0xe],0x0
    0x202a91a: jne    202a933
    0x202a91c: mov    esi,DWORD PTR [r15]
    0x202a91f: mov    rdi,QWORD PTR [rsp+0x18]
    0x202a924: call   1fb8a50 <GameCore::Player::Culture::HasBoostBeenTriggered(GameCore::CivicTypes) const@plt>
    0x202a929: test   al,al
    0x202a92b: je     202a933
    0x202a92d: mov    BYTE PTR [r12+0xe],0x1
    0x202a933: lea    rdi,[rsp+0x48]
    0x202a938: call   1faea00 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202a93d: lea    rdi,[rsp+0x70]
    0x202a942: call   1faea00 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202a947: lea    rdi,[rsp+0x48]
    0x202a94c: mov    rsi,r15
    0x202a94f: call   1f697a0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::CivicTypes const&)@plt>
    0x202a954: xor    ebx,ebx
    0x202a956: lea    r13,[rsp+0x48]
    0x202a95b: xor    ebp,ebp
    0x202a95d: mov    QWORD PTR [rsp+0x10],r12
    0x202a962: mov    QWORD PTR [rsp+0x38],r14
    0x202a967: mov    QWORD PTR [rsp+0x60],r15
    0x202a96c: mov    rdi,r13
    0x202a96f: call   1f6dc60 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202a974: test   eax,eax
    0x202a976: je     202ab22
    0x202a97c: mov    DWORD PTR [rsp+0x34],ebp
    0x202a980: mov    rdi,r13
    0x202a983: call   1e825b0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202a988: mov    r15,rax
    0x202a98b: mov    rdi,r13
    0x202a98e: call   1f8b170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202a993: mov    QWORD PTR [rsp+0x68],rax
    0x202a998: cmp    r15,rax
    0x202a99b: je     202aaeb
    0x202a9a1: mov    ebp,DWORD PTR [r15]
    0x202a9a4: mov    rdi,QWORD PTR [r12]
    0x202a9a8: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x202a9ad: mov    rdi,rax
    0x202a9b0: mov    esi,ebp
    0x202a9b2: call   1e19110 <GameCore::Player::Culture::GetTurnsLeft(GameCore::CivicTypes) const@plt>
    0x202a9b7: mov    r13d,eax
    0x202a9ba: test   r13d,r13d
    0x202a9bd: jg     202a9d0
    0x202a9bf: xor    edx,edx
    0x202a9c1: mov    rdi,QWORD PTR [rsp+0x40]
    0x202a9c6: mov    esi,ebp
    0x202a9c8: call   1ed4bd0 <GameCore::Game::Culture::GetCivicCost(GameCore::CivicTypes, bool) const@plt>
    0x202a9cd: mov    r13d,eax
    0x202a9d0: mov    rdi,QWORD PTR [r12]
    0x202a9d4: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x202a9d9: mov    rdi,rax
    0x202a9dc: mov    esi,ebp
    0x202a9de: call   1e04830 <GameCore::Player::Culture::CanProgress(GameCore::CivicTypes) const@plt>
    0x202a9e3: mov    DWORD PTR [rsp+0xc],ebx
    0x202a9e7: test   al,al
    0x202a9e9: jne    202aad0
    0x202a9ef: mov    rdi,QWORD PTR [rsp+0x40]
    0x202a9f4: mov    esi,ebp
    0x202a9f6: call   1e60970 <GameCore::Game::Culture::GetCivicPrerequisites(GameCore::CivicTypes) const@plt>
    0x202a9fb: mov    rbx,rax
    0x202a9fe: mov    rdi,rbx
    0x202aa01: call   1ed7cd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::size() const@plt>
    0x202aa06: mov    esi,eax
    0x202aa08: lea    rdi,[rsp+0x70]
    0x202aa0d: call   1f8b120 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x202aa12: mov    rdi,rbx
    0x202aa15: call   1e6c440 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::begin() const@plt>
    0x202aa1a: mov    rbp,rax
    0x202aa1d: mov    rdi,rbx
    0x202aa20: call   1f493c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::end() const@plt>
    0x202aa25: mov    r12,rax
    0x202aa28: cmp    rbp,r12
    0x202aa2b: lea    rbx,[rsp+0x70]
    0x202aa30: je     202aad0
    0x202aa36: cs nop WORD PTR [rax+rax*1+0x0]
    0x202aa40: mov    esi,DWORD PTR [rbp+0x0]
    0x202aa43: mov    DWORD PTR [rsp+0x8],esi
    0x202aa47: mov    rdi,QWORD PTR [rsp+0x18]
    0x202aa4c: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x202aa51: test   al,al
    0x202aa53: jne    202aac0
    0x202aa55: mov    rdi,rbx
    0x202aa58: call   1e825b0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202aa5d: mov    r14,rax
    0x202aa60: mov    rdi,rbx
    0x202aa63: call   1f8b170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202aa68: cmp    r14,rax
    0x202aa6b: je     202aa8e
    0x202aa6d: mov    ecx,DWORD PTR [rsp+0x8]
    0x202aa71: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x202aa80: cmp    DWORD PTR [r14],ecx
    0x202aa83: je     202aa8e
    0x202aa85: add    r14,0x4
    0x202aa89: cmp    rax,r14
    0x202aa8c: jne    202aa80
    0x202aa8e: mov    rdi,rbx
    0x202aa91: call   1f8b170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202aa96: cmp    r14,rax
    0x202aa99: jne    202aac0
    0x202aa9b: mov    rdi,rbx
    0x202aa9e: lea    rsi,[rsp+0x8]
    0x202aaa3: call   1f697a0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::CivicTypes const&)@plt>
    0x202aaa8: mov    eax,DWORD PTR [rsp+0x8]
    0x202aaac: cmp    eax,DWORD PTR [rsp+0x24]
    0x202aab0: je     202aac0
    0x202aab2: mov    rcx,QWORD PTR [rsp+0x10]
    0x202aab7: mov    DWORD PTR [rcx+0x1c],eax
    0x202aaba: nop    WORD PTR [rax+rax*1+0x0]
    0x202aac0: add    rbp,0x4
    0x202aac4: cmp    rbp,r12
    0x202aac7: jne    202aa40
    0x202aacd: nop    DWORD PTR [rax]
    0x202aad0: mov    ebx,DWORD PTR [rsp+0xc]
    0x202aad4: add    ebx,r13d
    0x202aad7: add    r15,0x4
    0x202aadb: cmp    r15,QWORD PTR [rsp+0x68]
    0x202aae0: mov    r12,QWORD PTR [rsp+0x10]
    0x202aae5: jne    202a9a1
    0x202aaeb: lea    r13,[rsp+0x48]
    0x202aaf0: mov    rdi,r13
    0x202aaf3: lea    r14,[rsp+0x70]
    0x202aaf8: mov    rsi,r14
    0x202aafb: call   1f4a5b0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x202ab00: mov    ebp,DWORD PTR [rsp+0x34]
    0x202ab04: add    ebp,0x1
    0x202ab07: mov    rdi,r14
    0x202ab0a: call   1f54720 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x202ab0f: cmp    ebp,0x3
    0x202ab12: mov    r14,QWORD PTR [rsp+0x38]
    0x202ab17: mov    r15,QWORD PTR [rsp+0x60]
    0x202ab1c: jb     202a96c
    0x202ab22: lea    rdi,[rsp+0x48]
    0x202ab27: call   1f6dc60 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202ab2c: test   eax,eax
    0x202ab2e: jne    202ac2d
    0x202ab34: xor    eax,eax
    0x202ab36: test   ebx,ebx
    0x202ab38: cmovns eax,ebx
    0x202ab3b: mov    DWORD PTR [r12+0x18],eax
    0x202ab40: mov    rbx,r12
    0x202ab43: mov    rdi,QWORD PTR [r12]
    0x202ab47: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x202ab4c: lea    rdi,[rsp+0x8]
    0x202ab51: mov    rsi,rax
    0x202ab54: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x202ab59: mov    eax,DWORD PTR [r15]
    0x202ab5c: mov    DWORD PTR [rsp+0x18],eax
    0x202ab60: lea    rdi,[rsp+0x28]
    0x202ab65: lea    rsi,[rsp+0x8]
    0x202ab6a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x202ab6f: mov    eax,DWORD PTR [rbx+0x18]
    0x202ab72: mov    DWORD PTR [rsp+0xc],eax
    0x202ab76: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x202ab7b: mov    rdi,rax
    0x202ab7e: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x202ab83: mov    esi,0x1
    0x202ab88: mov    rdi,rax
    0x202ab8b: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x202ab90: mov    r12d,eax
    0x202ab93: mov    r15,QWORD PTR [rbx]
    0x202ab96: mov    rdi,r15
    0x202ab99: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x202ab9e: mov    rdi,rax
    0x202aba1: call   1e2b2c0 <GameCore::AI::CultureAi::GetPolicyAnalyzers() const@plt>
    0x202aba6: mov    r13,rax
    0x202aba9: mov    rdi,QWORD PTR [rbx]
    0x202abac: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x202abb1: mov    rdi,rax
    0x202abb4: call   1e8ea10 <GameCore::AI::CultureAi::GetGovernmentAnalyzers() const@plt>
    0x202abb9: mov    r14,rax
    0x202abbc: mov    rdi,QWORD PTR [rbx]
    0x202abbf: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x202abc4: mov    rdi,rax
    0x202abc7: call   1f01cd0 <GameCore::AI::CultureAi::GetCivicAnalyzers() const@plt>
    0x202abcc: movsxd rsi,DWORD PTR [rbx+0x8]
    0x202abd0: mov    rdi,rax
    0x202abd3: call   1f40ef0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x202abd8: mov    rcx,QWORD PTR [rsp+0x10]
    0x202abdd: lea    rbx,[rcx+0x20]
    0x202abe1: mov    rcx,QWORD PTR [rsp+0x10]
    0x202abe6: lea    rbp,[rcx+0x38]
    0x202abea: sub    rsp,0x8
    0x202abee: lea    rdi,[rsp+0x38]
    0x202abf3: lea    rdx,[rsp+0x30]
    0x202abf8: mov    esi,DWORD PTR [rsp+0x20]
    0x202abfc: mov    ecx,DWORD PTR [rsp+0x14]
    0x202ac00: mov    r8d,r12d
    0x202ac03: mov    r9,r15
    0x202ac06: push   rax
    0x202ac07: push   r14
    0x202ac09: push   r13
    0x202ac0b: push   rbx
    0x202ac0c: mov    r12,QWORD PTR [rsp+0x38]
    0x202ac11: push   rbp
    0x202ac12: call   1eab3b0 <GameCore::AI::ValueManager::Value(GameCore::CivicTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x202ac17: add    rsp,0x30
    0x202ac1b: lea    rsi,[rsp+0x30]
    0x202ac20: mov    r14,QWORD PTR [rsp+0x38]
    0x202ac25: mov    rdi,r14
    0x202ac28: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202ac2d: lea    rdi,[rsp+0x70]
    0x202ac32: call   1ee8170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202ac37: lea    rdi,[rsp+0x48]
    0x202ac3c: call   1ee8170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202ac41: jmp    202ac70
    0x202ac43: cmp    BYTE PTR [r12+0xc],0x0
    0x202ac49: jne    202ac60
    0x202ac4b: mov    esi,DWORD PTR [r15]
    0x202ac4e: mov    rdi,QWORD PTR [rsp+0x18]
    0x202ac53: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x202ac58: test   al,al
    0x202ac5a: je     202a914
    0x202ac60: mov    BYTE PTR [r12+0xc],0x1
    0x202ac66: xor    esi,esi
    0x202ac68: mov    rdi,r14
    0x202ac6b: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x202ac70: add    r12,0x14
    0x202ac74: mov    rdi,r12
    0x202ac77: mov    rsi,r14
    0x202ac7a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202ac7f: add    rsp,0x88
    0x202ac86: pop    rbx
    0x202ac87: pop    r12
    0x202ac89: pop    r13
    0x202ac8b: pop    r14
    0x202ac8d: pop    r15
    0x202ac8f: pop    rbp
    0x202ac90: ret
    0x202ac91: jmp    202aca2
    0x202ac93: jmp    202aca2
    0x202ac95: jmp    202aca2
    0x202ac97: mov    rbx,rax
    0x202ac9a: jmp    202acaf
    0x202ac9c: jmp    202aca2
    0x202ac9e: jmp    202aca2
    0x202aca0: jmp    202aca2
    0x202aca2: mov    rbx,rax
    0x202aca5: lea    rdi,[rsp+0x70]
    0x202acaa: call   1ee8170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202acaf: lea    rdi,[rsp+0x48]
    0x202acb4: call   1ee8170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202acb9: mov    rdi,rbx
    0x202acbc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x202a870";
}
// XP2 pending 0x202acd0
void GameCore::AI::CivicAnalysis::CalculateFullValue(const Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1, 0> > & civicAnalysis, bool isFavored) {
    /* XP2 assembly
    0x202acd0: push   rbp
    0x202acd1: push   r15
    0x202acd3: push   r14
    0x202acd5: push   r13
    0x202acd7: push   r12
    0x202acd9: push   rbx
    0x202acda: sub    rsp,0x68
    0x202acde: mov    ebp,edx
    0x202ace0: mov    QWORD PTR [rsp+0x20],rsi
    0x202ace5: mov    rbx,rdi
    0x202ace8: cmp    DWORD PTR [rbx+0x18],0x0
    0x202acec: js     202aef3
    0x202acf2: lea    rdi,[rbx+0x14]
    0x202acf6: xor    esi,esi
    0x202acf8: mov    QWORD PTR [rsp+0x18],rdi
    0x202acfd: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x202ad02: lea    rdi,[rsp+0x38]
    0x202ad07: call   1faea00 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202ad0c: lea    rdi,[rsp+0x50]
    0x202ad11: call   1faea00 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202ad16: add    rbx,0x8
    0x202ad1a: lea    rdi,[rsp+0x38]
    0x202ad1f: mov    rsi,rbx
    0x202ad22: call   1f697a0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::CivicTypes const&)@plt>
    0x202ad27: mov    DWORD PTR [rsp+0x10],ebp
    0x202ad2b: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x202ad30: mov    QWORD PTR [rsp+0x28],rax
    0x202ad35: xor    ebp,ebp
    0x202ad37: lea    rbx,[rsp+0x38]
    0x202ad3c: lea    r15,[rsp+0x50]
    0x202ad41: mov    rdi,rbx
    0x202ad44: call   1f6dc60 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202ad49: test   eax,eax
    0x202ad4b: je     202aeb7
    0x202ad51: mov    DWORD PTR [rsp+0x14],ebp
    0x202ad55: mov    rdi,rbx
    0x202ad58: call   1e825b0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202ad5d: mov    r12,rax
    0x202ad60: mov    rdi,rbx
    0x202ad63: call   1f8b170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202ad68: mov    QWORD PTR [rsp+0x30],rax
    0x202ad6d: cmp    r12,rax
    0x202ad70: lea    rbx,[rsp+0x8]
    0x202ad75: je     202ae8f
    0x202ad7b: nop    DWORD PTR [rax+rax*1+0x0]
    0x202ad80: movsxd rbp,DWORD PTR [r12]
    0x202ad84: cmp    rbp,0xffffffffffffffff
    0x202ad88: je     202ae80
    0x202ad8e: mov    rdi,QWORD PTR [rsp+0x20]
    0x202ad93: call   1fb4770 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202ad98: cmp    ebp,eax
    0x202ad9a: jge    202ae80
    0x202ada0: mov    rdi,QWORD PTR [rsp+0x20]
    0x202ada5: mov    rsi,rbp
    0x202ada8: call   1eaeab0 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x202adad: mov    r14,rbx
    0x202adb0: mov    rbx,rax
    0x202adb3: xor    esi,esi
    0x202adb5: mov    rdi,r14
    0x202adb8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202adbd: add    rbx,0x10
    0x202adc1: mov    rdi,rbx
    0x202adc4: mov    rsi,r14
    0x202adc7: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x202adcc: test   al,al
    0x202adce: cmovne rbx,r14
    0x202add2: mov    rdi,QWORD PTR [rsp+0x18]
    0x202add7: mov    rsi,rbx
    0x202adda: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x202addf: mov    rdi,QWORD PTR [rsp+0x28]
    0x202ade4: mov    esi,ebp
    0x202ade6: call   1e60970 <GameCore::Game::Culture::GetCivicPrerequisites(GameCore::CivicTypes) const@plt>
    0x202adeb: mov    rbp,rax
    0x202adee: mov    rdi,rbp
    0x202adf1: call   1ed7cd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::size() const@plt>
    0x202adf6: mov    esi,eax
    0x202adf8: mov    rdi,r15
    0x202adfb: call   1f8b120 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x202ae00: mov    rdi,rbp
    0x202ae03: call   1e6c440 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::begin() const@plt>
    0x202ae08: mov    r13,rax
    0x202ae0b: mov    rdi,rbp
    0x202ae0e: call   1f493c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::end() const@plt>
    0x202ae13: mov    rbp,rax
    0x202ae16: cmp    r13,rbp
    0x202ae19: lea    rbx,[rsp+0x8]
    0x202ae1e: je     202ae80
    0x202ae20: mov    eax,DWORD PTR [r13+0x0]
    0x202ae24: mov    DWORD PTR [rsp+0x8],eax
    0x202ae28: mov    rdi,r15
    0x202ae2b: call   1e825b0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202ae30: mov    r14,rax
    0x202ae33: mov    rdi,r15
    0x202ae36: call   1f8b170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202ae3b: cmp    r14,rax
    0x202ae3e: je     202ae5e
    0x202ae40: mov    ecx,DWORD PTR [rsp+0x8]
    0x202ae44: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x202ae50: cmp    DWORD PTR [r14],ecx
    0x202ae53: je     202ae5e
    0x202ae55: add    r14,0x4
    0x202ae59: cmp    rax,r14
    0x202ae5c: jne    202ae50
    0x202ae5e: mov    rdi,r15
    0x202ae61: call   1f8b170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202ae66: cmp    r14,rax
    0x202ae69: jne    202ae76
    0x202ae6b: mov    rdi,r15
    0x202ae6e: mov    rsi,rbx
    0x202ae71: call   1f697a0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::CivicTypes const&)@plt>
    0x202ae76: add    r13,0x4
    0x202ae7a: cmp    r13,rbp
    0x202ae7d: jne    202ae20
    0x202ae7f: nop
    0x202ae80: add    r12,0x4
    0x202ae84: cmp    r12,QWORD PTR [rsp+0x30]
    0x202ae89: jne    202ad80
    0x202ae8f: lea    rbx,[rsp+0x38]
    0x202ae94: mov    rdi,rbx
    0x202ae97: mov    rsi,r15
    0x202ae9a: call   1f4a5b0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x202ae9f: mov    ebp,DWORD PTR [rsp+0x14]
    0x202aea3: add    ebp,0x1
    0x202aea6: mov    rdi,r15
    0x202aea9: call   1f54720 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x202aeae: cmp    ebp,0x3
    0x202aeb1: jb     202ad41
    0x202aeb7: cmp    BYTE PTR [rsp+0x10],0x0
    0x202aebc: je     202aedf
    0x202aebe: lea    rdi,[rsp+0x8]
    0x202aec3: movss  xmm0,DWORD PTR [rip+0xdd147d]        # 2dfc348 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x98>
    0x202aecb: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x202aed0: lea    rsi,[rsp+0x8]
    0x202aed5: mov    rdi,QWORD PTR [rsp+0x18]
    0x202aeda: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x202aedf: lea    rdi,[rsp+0x50]
    0x202aee4: call   1ee8170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202aee9: lea    rdi,[rsp+0x38]
    0x202aeee: call   1ee8170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202aef3: add    rsp,0x68
    0x202aef7: pop    rbx
    0x202aef8: pop    r12
    0x202aefa: pop    r13
    0x202aefc: pop    r14
    0x202aefe: pop    r15
    0x202af00: pop    rbp
    0x202af01: ret
    0x202af02: jmp    202af13
    0x202af04: jmp    202af13
    0x202af06: jmp    202af13
    0x202af08: mov    rbx,rax
    0x202af0b: jmp    202af20
    0x202af0d: jmp    202af13
    0x202af0f: jmp    202af13
    0x202af11: jmp    202af13
    0x202af13: mov    rbx,rax
    0x202af16: lea    rdi,[rsp+0x50]
    0x202af1b: call   1ee8170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202af20: lea    rdi,[rsp+0x38]
    0x202af25: call   1ee8170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202af2a: mov    rdi,rbx
    0x202af2d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x202acd0";
}
// XP2 pending 0x2037960
GameCore::CivicTypes GameCore::AI::CivicAnalysis::GoalCivic() const {
    /* XP2 assembly
    0x2037960: mov    eax,DWORD PTR [rdi+0x8]
    0x2037963: ret
    */
    throw "TODO: reconstruct 0x2037960";
}
// XP2 pending 0x2037920
bool GameCore::AI::CivicAnalysis::IsOwned() const {
    /* XP2 assembly
    0x2037920: mov    al,BYTE PTR [rdi+0xc]
    0x2037923: ret
    */
    throw "TODO: reconstruct 0x2037920";
}
// XP2 pending 0x203b700
bool GameCore::AI::CivicAnalysis::HasBoost() const {
    /* XP2 assembly
    0x203b700: mov    al,BYTE PTR [rdi+0xe]
    0x203b703: ret
    */
    throw "TODO: reconstruct 0x203b700";
}
// XP2 pending 0x2037950
GameCore::CivicTypes GameCore::AI::CivicAnalysis::NextCivicNeeded() const {
    /* XP2 assembly
    0x2037950: mov    eax,DWORD PTR [rdi+0x1c]
    0x2037953: ret
    */
    throw "TODO: reconstruct 0x2037950";
}
// XP2 pending 0x2037930
int GameCore::AI::CivicAnalysis::TurnsNeeded() const {
    /* XP2 assembly
    0x2037930: mov    eax,DWORD PTR [rdi+0x18]
    0x2037933: ret
    */
    throw "TODO: reconstruct 0x2037930";
}
// XP2 pending 0x2053150
GameCore::FixedPoint GameCore::AI::CivicAnalysis::SoloValue() const {
    /* XP2 assembly
    0x2053150: push   rbx
    0x2053151: mov    rbx,rdi
    0x2053154: add    rsi,0x10
    0x2053158: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x205315d: mov    rax,rbx
    0x2053160: pop    rbx
    0x2053161: ret
    */
    throw "TODO: reconstruct 0x2053150";
}
// XP2 pending 0x2037970
GameCore::FixedPoint GameCore::AI::CivicAnalysis::Value() const {
    /* XP2 assembly
    0x2037970: push   rbx
    0x2037971: mov    rbx,rdi
    0x2037974: add    rsi,0x14
    0x2037978: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x203797d: mov    rax,rbx
    0x2037980: pop    rbx
    0x2037981: ret
    */
    throw "TODO: reconstruct 0x2037970";
}
// XP2 pending 0x20379b0
void GameCore::AI::CivicAnalysis::Increase(GameCore::FixedPoint value) {
    /* XP2 assembly
    0x20379b0: add    rdi,0x14
    0x20379b4: jmp    1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x20379b0";
}
// XP2 pending 0x202a400
AutoVariableString GameCore::AI::CivicAnalysis::toString() const {
    /* XP2 assembly
    0x202a400: push   rbp
    0x202a401: push   r15
    0x202a403: push   r14
    0x202a405: push   r13
    0x202a407: push   r12
    0x202a409: push   rbx
    0x202a40a: sub    rsp,0x18
    0x202a40e: mov    rbx,rsi
    0x202a411: mov    r14,rdi
    0x202a414: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x202a419: mov    esi,0x80
    0x202a41e: mov    rdi,r14
    0x202a421: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x202a426: cmp    BYTE PTR [rbx+0xc],0x0
    0x202a42a: lea    rax,[rip+0xdd285d]        # 2dfcc8e <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x4be>
    0x202a431: lea    r15,[rip+0xf566a9]        # 2f80ae1 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x321>
    0x202a438: cmove  r15,rax
    0x202a43c: cmp    BYTE PTR [rbx+0xd],0x0
    0x202a440: lea    rax,[rip+0xdd74b3]        # 2e018fa <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xca>
    0x202a447: lea    r12,[rip+0xf5100f]        # 2f7b45d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x1fd>
    0x202a44e: cmove  r12,rax
    0x202a452: cmp    BYTE PTR [rbx+0xe],0x0
    0x202a456: lea    rax,[rip+0xdd74a4]        # 2e01901 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xd1>
    0x202a45d: lea    r13,[rip+0xe70c66]        # 2e9b0ca <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x599a>
    0x202a464: cmove  r13,rax
    0x202a468: mov    eax,DWORD PTR [rbx+0x8]
    0x202a46b: mov    DWORD PTR [rsp+0xc],eax
    0x202a46f: mov    ebp,DWORD PTR [rbx+0x18]
    0x202a472: lea    rdi,[rbx+0x10]
    0x202a476: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x202a47b: cvtss2sd xmm0,xmm0
    0x202a47f: movsd  QWORD PTR [rsp+0x10],xmm0
    0x202a485: add    rbx,0x14
    0x202a489: mov    rdi,rbx
    0x202a48c: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x202a491: cvtss2sd xmm1,xmm0
    0x202a495: mov    DWORD PTR [rsp],ebp
    0x202a498: lea    rsi,[rip+0xdd7422]        # 2e018c1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x91>
    0x202a49f: mov    al,0x2
    0x202a4a1: mov    rdi,r14
    0x202a4a4: mov    edx,DWORD PTR [rsp+0xc]
    0x202a4a8: mov    rcx,r15
    0x202a4ab: mov    r8,r12
    0x202a4ae: mov    r9,r13
    0x202a4b1: movsd  xmm0,QWORD PTR [rsp+0x10]
    0x202a4b7: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x202a4bc: mov    rax,r14
    0x202a4bf: add    rsp,0x18
    0x202a4c3: pop    rbx
    0x202a4c4: pop    r12
    0x202a4c6: pop    r13
    0x202a4c8: pop    r14
    0x202a4ca: pop    r15
    0x202a4cc: pop    rbp
    0x202a4cd: ret
    0x202a4ce: mov    rbx,rax
    0x202a4d1: mov    rdi,r14
    0x202a4d4: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202a4d9: mov    rdi,rbx
    0x202a4dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x202a400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CivicAnalyzer
// XP2 pending 0x203bc20
GameCore::AI::CivicAnalyzer::~CivicAnalyzer() {
    /* XP2 assembly
    0x203bc20: push   rbx
    0x203bc21: mov    rbx,rdi
    0x203bc24: call   1e147b0 <Platform::Job::~Job()@plt>
    0x203bc29: mov    rdi,rbx
    0x203bc2c: pop    rbx
    0x203bc2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x203bc20";
}
// XP2 pending 0x202b490
GameCore::AI::CivicAnalyzer::CivicAnalyzer() {
    /* XP2 assembly
    0x202b490: push   rbx
    0x202b491: mov    rbx,rdi
    0x202b494: call   1f4b010 <Platform::Job::Job()@plt>
    0x202b499: mov    rax,QWORD PTR [rip+0x1ae7bc8]        # 3b13068 <vtable for GameCore::AI::CivicAnalyzer+0x10b990>
    0x202b4a0: add    rax,0x10
    0x202b4a4: mov    QWORD PTR [rbx],rax
    0x202b4a7: mov    QWORD PTR [rbx+0x28],0x0
    0x202b4af: mov    BYTE PTR [rbx+0x30],0x0
    0x202b4b3: pop    rbx
    0x202b4b4: ret
    */
    throw "TODO: reconstruct 0x202b490";
}
// XP2 pending 0x202b4c0
void GameCore::AI::CivicAnalyzer::Initialize(Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers) {
    /* XP2 assembly
    0x202b4c0: mov    QWORD PTR [rdi+0x28],rsi
    0x202b4c4: ret
    */
    throw "TODO: reconstruct 0x202b4c0";
}
// XP2 pending 0x202b4d0
void GameCore::AI::CivicAnalyzer::Execute(const uint32 nThreadID) {
    /* XP2 assembly
    0x202b4d0: push   r15
    0x202b4d2: push   r14
    0x202b4d4: push   rbx
    0x202b4d5: mov    r14,rdi
    0x202b4d8: mov    r15,QWORD PTR [r14+0x28]
    0x202b4dc: test   r15,r15
    0x202b4df: je     202b511
    0x202b4e1: mov    rdi,r15
    0x202b4e4: call   1f17b40 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202b4e9: mov    rbx,rax
    0x202b4ec: mov    rdi,r15
    0x202b4ef: call   1f9b8c0 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202b4f4: mov    r15,rax
    0x202b4f7: cmp    rbx,r15
    0x202b4fa: je     202b511
    0x202b4fc: nop    DWORD PTR [rax+0x0]
    0x202b500: mov    rdi,rbx
    0x202b503: call   1e938f0 <GameCore::AI::CivicAnalysis::Execute(unsigned int)@plt>
    0x202b508: add    rbx,0x50
    0x202b50c: cmp    r15,rbx
    0x202b50f: jne    202b500
    0x202b511: mov    BYTE PTR [r14+0x30],0x1
    0x202b516: pop    rbx
    0x202b517: pop    r14
    0x202b519: pop    r15
    0x202b51b: ret
    */
    throw "TODO: reconstruct 0x202b4d0";
}
// XP2 pending 0x2036270
void GameCore::AI::CivicAnalyzer::ResetTurn() {
    /* XP2 assembly
    0x2036270: mov    BYTE PTR [rdi+0x30],0x0
    0x2036274: ret
    */
    throw "TODO: reconstruct 0x2036270";
}
// XP2 pending 0x203bd60
bool GameCore::AI::CivicAnalyzer::IsUpdated() const {
    /* XP2 assembly
    0x203bd60: mov    al,BYTE PTR [rdi+0x30]
    0x203bd63: ret
    */
    throw "TODO: reconstruct 0x203bd60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CultureAi
// XP2 pending 0x202bd40
GameCore::AI::CultureAi::CultureAi() {
    /* XP2 assembly
    0x202bd40: push   rbp
    0x202bd41: push   r15
    0x202bd43: push   r14
    0x202bd45: push   r13
    0x202bd47: push   r12
    0x202bd49: push   rbx
    0x202bd4a: sub    rsp,0x138
    0x202bd51: mov    rbx,rdi
    0x202bd54: lea    rsi,[rip+0xdd5c5b]        # 2e019b6 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x186>
    0x202bd5b: lea    rdi,[rsp+0x8]
    0x202bd60: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x202bd65: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x202bd6a: lea    rdx,[rsp+0x8]
    0x202bd6f: mov    rdi,rbx
    0x202bd72: mov    rsi,rbx
    0x202bd75: mov    rcx,rax
    0x202bd78: call   1ecad50 <FAutoArchiveClassContainer<GameCore::AI::CultureAi>::FAutoArchiveClassContainer(GameCore::AI::CultureAi&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x202bd7d: lea    rdi,[rsp+0x8]
    0x202bd82: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202bd87: lea    rdi,[rbx+0x98]
    0x202bd8e: xor    esi,esi
    0x202bd90: mov    QWORD PTR [rsp+0x130],rdi
    0x202bd98: call   1f18c60 <GameCore::ParentPtr<GameCore::Player::Instance>::ParentPtr(GameCore::Player::Instance*)@plt>
    0x202bd9d: lea    r14,[rbx+0xa0]
    0x202bda4: mov    rdi,r14
    0x202bda7: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x202bdac: lea    r15,[rbx+0xb0]
    0x202bdb3: mov    rdi,r15
    0x202bdb6: mov    QWORD PTR [rsp+0x128],r14
    0x202bdbe: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x202bdc3: lea    r12,[rbx+0xc0]
    0x202bdca: mov    rdi,r12
    0x202bdcd: mov    QWORD PTR [rsp+0x120],r15
    0x202bdd5: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x202bdda: lea    rbp,[rbx+0xd0]
    0x202bde1: mov    rdi,rbp
    0x202bde4: mov    QWORD PTR [rsp+0x118],r12
    0x202bdec: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x202bdf1: lea    r13,[rbx+0xe0]
    0x202bdf8: mov    rdi,r13
    0x202bdfb: mov    QWORD PTR [rsp+0x110],rbp
    0x202be03: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x202be08: lea    rdi,[rbx+0xf0]
    0x202be0f: mov    QWORD PTR [rsp+0x100],rdi
    0x202be17: mov    QWORD PTR [rsp+0x108],r13
    0x202be1f: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x202be24: lea    rdi,[rbx+0x100]
    0x202be2b: mov    QWORD PTR [rsp+0xf8],rdi
    0x202be33: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x202be38: lea    rdi,[rbx+0x110]
    0x202be3f: mov    QWORD PTR [rsp+0xf0],rdi
    0x202be47: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x202be4c: lea    rdi,[rbx+0x120]
    0x202be53: mov    QWORD PTR [rsp+0xe8],rdi
    0x202be5b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x202be60: lea    rdi,[rbx+0x130]
    0x202be67: mov    QWORD PTR [rsp+0xe0],rdi
    0x202be6f: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x202be74: lea    rdi,[rbx+0x140]
    0x202be7b: mov    QWORD PTR [rsp+0xd8],rdi
    0x202be83: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x202be88: lea    rsi,[rip+0xdd0a38]        # 2dfc8c7 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xf7>
    0x202be8f: lea    rdi,[rsp+0x8]
    0x202be94: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x202be99: lea    rdi,[rbx+0x150]
    0x202bea0: mov    BYTE PTR [rsp+0x2c],0x0
    0x202bea5: lea    rsi,[rsp+0x8]
    0x202beaa: lea    rcx,[rsp+0x2c]
    0x202beaf: xor    r8d,r8d
    0x202beb2: mov    QWORD PTR [rsp+0xd0],rdi
    0x202beba: mov    rdx,rbx
    0x202bebd: call   1f4e6b0 <FAutoVariable<bool, GameCore::AI::CultureAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x202bec2: lea    rdi,[rsp+0x8]
    0x202bec7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202becc: lea    rsi,[rip+0xdd09e9]        # 2dfc8bc <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xec>
    0x202bed3: lea    rdi,[rsp+0x8]
    0x202bed8: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x202bedd: lea    rdi,[rbx+0x168]
    0x202bee4: mov    DWORD PTR [rsp+0x2c],0x2
    0x202beec: lea    rsi,[rsp+0x8]
    0x202bef1: lea    rcx,[rsp+0x2c]
    0x202bef6: xor    r8d,r8d
    0x202bef9: mov    QWORD PTR [rsp+0xc8],rdi
    0x202bf01: mov    rdx,rbx
    0x202bf04: call   1e1f550 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::CultureAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::Control::ControlPriority&&, bool)@plt>
    0x202bf09: lea    rdi,[rsp+0x8]
    0x202bf0e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202bf13: lea    rsi,[rip+0xdd5aaa]        # 2e019c4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x194>
    0x202bf1a: lea    rdi,[rsp+0x8]
    0x202bf1f: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x202bf24: lea    rdi,[rbx+0x180]
    0x202bf2b: lea    rsi,[rsp+0x8]
    0x202bf30: mov    QWORD PTR [rsp+0xc0],rdi
    0x202bf38: mov    rdx,rbx
    0x202bf3b: call   1e09240 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x202bf40: lea    rdi,[rsp+0x8]
    0x202bf45: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202bf4a: lea    rsi,[rip+0xdd5a83]        # 2e019d4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x1a4>
    0x202bf51: lea    rdi,[rsp+0x8]
    0x202bf56: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x202bf5b: lea    rdi,[rbx+0x1a8]
    0x202bf62: lea    rsi,[rsp+0x8]
    0x202bf67: mov    QWORD PTR [rsp+0xb8],rdi
    0x202bf6f: mov    rdx,rbx
    0x202bf72: call   1e09240 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x202bf77: lea    rdi,[rsp+0x8]
    0x202bf7c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202bf81: lea    rsi,[rip+0xdd5a5e]        # 2e019e6 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x1b6>
    0x202bf88: lea    rdi,[rsp+0x8]
    0x202bf8d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x202bf92: lea    rdi,[rbx+0x1d0]
    0x202bf99: lea    rsi,[rsp+0x8]
    0x202bf9e: mov    QWORD PTR [rsp+0xb0],rdi
    0x202bfa6: mov    rdx,rbx
    0x202bfa9: call   1f6a0b0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x202bfae: lea    rdi,[rsp+0x8]
    0x202bfb3: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202bfb8: lea    rsi,[rip+0xdd5a3c]        # 2e019fb <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x1cb>
    0x202bfbf: lea    rdi,[rsp+0x8]
    0x202bfc4: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x202bfc9: lea    rdi,[rbx+0x1f8]
    0x202bfd0: lea    rsi,[rsp+0x8]
    0x202bfd5: mov    QWORD PTR [rsp+0xa8],rdi
    0x202bfdd: mov    rdx,rbx
    0x202bfe0: call   1f6a0b0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x202bfe5: lea    rdi,[rsp+0x8]
    0x202bfea: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202bfef: lea    rsi,[rip+0xdd08b3]        # 2dfc8a9 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xd9>
    0x202bff6: lea    rdi,[rsp+0x8]
    0x202bffb: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x202c000: lea    rdi,[rbx+0x220]
    0x202c007: lea    rsi,[rsp+0x8]
    0x202c00c: mov    QWORD PTR [rsp+0xa0],rdi
    0x202c014: mov    rdx,rbx
    0x202c017: call   1f7ed60 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x202c01c: lea    rdi,[rsp+0x8]
    0x202c021: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c026: lea    rsi,[rip+0xdd59e3]        # 2e01a10 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x1e0>
    0x202c02d: lea    rdi,[rsp+0x8]
    0x202c032: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x202c037: lea    rdi,[rbx+0x248]
    0x202c03e: lea    rsi,[rsp+0x8]
    0x202c043: mov    QWORD PTR [rsp+0x98],rdi
    0x202c04b: mov    rdx,rbx
    0x202c04e: call   1e0dd90 <FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::CultureAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x202c053: lea    rdi,[rsp+0x8]
    0x202c058: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c05d: lea    rsi,[rip+0xdd59bb]        # 2e01a1f <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x1ef>
    0x202c064: lea    rdi,[rsp+0x8]
    0x202c069: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x202c06e: lea    rdi,[rbx+0x298]
    0x202c075: lea    rsi,[rsp+0x8]
    0x202c07a: mov    QWORD PTR [rsp+0x90],rdi
    0x202c082: mov    rdx,rbx
    0x202c085: call   1ebdb80 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x202c08a: lea    rdi,[rsp+0x8]
    0x202c08f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c094: lea    rsi,[rip+0xdd59a5]        # 2e01a40 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x210>
    0x202c09b: lea    rdi,[rsp+0x8]
    0x202c0a0: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x202c0a5: lea    rdi,[rbx+0x2c0]
    0x202c0ac: lea    rsi,[rsp+0x8]
    0x202c0b1: mov    QWORD PTR [rsp+0x88],rdi
    0x202c0b9: mov    rdx,rbx
    0x202c0bc: call   1ebdb80 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x202c0c1: lea    rdi,[rsp+0x8]
    0x202c0c6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c0cb: lea    rsi,[rip+0xdd5987]        # 2e01a59 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x229>
    0x202c0d2: lea    rdi,[rsp+0x8]
    0x202c0d7: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x202c0dc: lea    rdi,[rbx+0x2e8]
    0x202c0e3: lea    rsi,[rsp+0x8]
    0x202c0e8: mov    QWORD PTR [rsp+0x80],rdi
    0x202c0f0: mov    rdx,rbx
    0x202c0f3: call   1ebdb80 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x202c0f8: lea    rdi,[rsp+0x8]
    0x202c0fd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c102: lea    rsi,[rip+0xdd5967]        # 2e01a70 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x240>
    0x202c109: lea    rdi,[rsp+0x8]
    0x202c10e: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x202c113: lea    rdi,[rbx+0x310]
    0x202c11a: lea    rsi,[rsp+0x8]
    0x202c11f: mov    QWORD PTR [rsp+0x78],rdi
    0x202c124: mov    rdx,rbx
    0x202c127: call   1ea6750 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::AI::CultureAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x202c12c: lea    rdi,[rsp+0x8]
    0x202c131: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c136: lea    rsi,[rip+0xdd5947]        # 2e01a84 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x254>
    0x202c13d: lea    rdi,[rsp+0x8]
    0x202c142: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x202c147: lea    rdi,[rbx+0x340]
    0x202c14e: mov    DWORD PTR [rsp+0x2c],0x0
    0x202c156: lea    rsi,[rsp+0x8]
    0x202c15b: lea    rcx,[rsp+0x2c]
    0x202c160: xor    r8d,r8d
    0x202c163: mov    QWORD PTR [rsp+0x70],rdi
    0x202c168: mov    rdx,rbx
    0x202c16b: call   1eb1ee0 <FAutoVariable<int, GameCore::AI::CultureAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x202c170: lea    rdi,[rsp+0x8]
    0x202c175: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c17a: lea    rsi,[rip+0xdd5914]        # 2e01a95 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x265>
    0x202c181: lea    rdi,[rsp+0x8]
    0x202c186: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x202c18b: lea    rdi,[rbx+0x358]
    0x202c192: mov    BYTE PTR [rsp+0x2c],0x0
    0x202c197: lea    rsi,[rsp+0x8]
    0x202c19c: lea    rcx,[rsp+0x2c]
    0x202c1a1: xor    r8d,r8d
    0x202c1a4: mov    QWORD PTR [rsp+0x68],rdi
    0x202c1a9: mov    rdx,rbx
    0x202c1ac: call   1f4e6b0 <FAutoVariable<bool, GameCore::AI::CultureAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x202c1b1: lea    rdi,[rsp+0x8]
    0x202c1b6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c1bb: lea    rsi,[rip+0xdd58e8]        # 2e01aaa <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x27a>
    0x202c1c2: lea    rdi,[rsp+0x8]
    0x202c1c7: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x202c1cc: lea    rdi,[rbx+0x370]
    0x202c1d3: lea    rsi,[rsp+0x8]
    0x202c1d8: mov    QWORD PTR [rsp+0x60],rdi
    0x202c1dd: mov    rdx,rbx
    0x202c1e0: call   1f40850 <FAutoVariable<GameCore::AI::CultureAi_GreatWorks, GameCore::AI::CultureAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x202c1e5: lea    rdi,[rsp+0x8]
    0x202c1ea: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c1ef: lea    rdi,[rbx+0x400]
    0x202c1f6: mov    QWORD PTR [rsp+0x58],rdi
    0x202c1fb: call   1e1b950 <GameCore::AI::CivicAnalyzer::CivicAnalyzer()@plt>
    0x202c200: lea    rdi,[rbx+0x438]
    0x202c207: mov    QWORD PTR [rsp+0x50],rdi
    0x202c20c: call   1fb73c0 <GameCore::AI::PolicyAnalyzer::PolicyAnalyzer()@plt>
    0x202c211: lea    rdi,[rbx+0x470]
    0x202c218: mov    QWORD PTR [rsp+0x48],rdi
    0x202c21d: call   1eb8470 <GameCore::AI::ResolutionAnalyzer::ResolutionAnalyzer()@plt>
    0x202c222: lea    rdi,[rbx+0x4a8]
    0x202c229: mov    QWORD PTR [rsp+0x40],rdi
    0x202c22e: call   1e5ff30 <GameCore::AI::RockBandAnalyzer::RockBandAnalyzer()@plt>
    0x202c233: mov    BYTE PTR [rbx+0x4e0],0x0
    0x202c23a: lea    rsi,[rip+0xdd587c]        # 2e01abd <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x28d>
    0x202c241: lea    rdi,[rsp+0x8]
    0x202c246: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x202c24b: lea    rdi,[rbx+0x4e8]
    0x202c252: lea    rsi,[rsp+0x8]
    0x202c257: mov    QWORD PTR [rsp+0x38],rdi
    0x202c25c: mov    rdx,rbx
    0x202c25f: call   1e10aa0 <FAutoVariable<Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x202c264: lea    rdi,[rsp+0x8]
    0x202c269: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c26e: lea    rsi,[rip+0xdd5859]        # 2e01ace <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x29e>
    0x202c275: lea    rdi,[rsp+0x8]
    0x202c27a: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x202c27f: lea    rdi,[rbx+0x510]
    0x202c286: lea    rsi,[rsp+0x8]
    0x202c28b: mov    QWORD PTR [rsp+0x30],rdi
    0x202c290: mov    rdx,rbx
    0x202c293: call   1f6d930 <FAutoVariable<Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x202c298: lea    rdi,[rsp+0x8]
    0x202c29d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c2a2: lea    rsi,[rip+0xdd5837]        # 2e01ae0 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x2b0>
    0x202c2a9: lea    rdi,[rsp+0x8]
    0x202c2ae: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x202c2b3: lea    r13,[rbx+0x538]
    0x202c2ba: lea    rsi,[rsp+0x8]
    0x202c2bf: mov    rdi,r13
    0x202c2c2: mov    rdx,rbx
    0x202c2c5: call   1f08dd0 <FAutoVariable<Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x202c2ca: lea    rdi,[rsp+0x8]
    0x202c2cf: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c2d4: lea    rsi,[rip+0xdd581b]        # 2e01af6 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x2c6>
    0x202c2db: lea    rdi,[rsp+0x8]
    0x202c2e0: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x202c2e5: lea    rbp,[rbx+0x560]
    0x202c2ec: lea    rsi,[rsp+0x8]
    0x202c2f1: mov    rdi,rbp
    0x202c2f4: mov    rdx,rbx
    0x202c2f7: call   1f21ad0 <FAutoVariable<Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x202c2fc: lea    rdi,[rsp+0x8]
    0x202c301: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c306: lea    rsi,[rip+0xdd57fd]        # 2e01b0a <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x2da>
    0x202c30d: lea    rdi,[rsp+0x8]
    0x202c312: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x202c317: lea    r14,[rbx+0x588]
    0x202c31e: lea    rsi,[rsp+0x8]
    0x202c323: mov    rdi,r14
    0x202c326: mov    rdx,rbx
    0x202c329: call   1ebdb80 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x202c32e: lea    rdi,[rsp+0x8]
    0x202c333: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c338: lea    r15,[rbx+0x5b0]
    0x202c33f: mov    rdi,r15
    0x202c342: call   1ed41f0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202c347: lea    r12,[rbx+0x5c8]
    0x202c34e: mov    rdi,r12
    0x202c351: call   1ed41f0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202c356: lea    rdi,[rbx+0x5e0]
    0x202c35d: call   1ed41f0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202c362: add    rsp,0x138
    0x202c369: pop    rbx
    0x202c36a: pop    r12
    0x202c36c: pop    r13
    0x202c36e: pop    r14
    0x202c370: pop    r15
    0x202c372: pop    rbp
    0x202c373: ret
    0x202c374: mov    QWORD PTR [rsp],rax
    0x202c378: mov    rdi,r12
    0x202c37b: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202c380: jmp    202c386
    0x202c382: mov    QWORD PTR [rsp],rax
    0x202c386: mov    rdi,r15
    0x202c389: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202c38e: jmp    202c394
    0x202c390: mov    QWORD PTR [rsp],rax
    0x202c394: mov    rdi,r14
    0x202c397: call   1f73350 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c39c: jmp    202c3b2
    0x202c39e: mov    QWORD PTR [rsp],rax
    0x202c3a2: lea    rdi,[rsp+0x8]
    0x202c3a7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c3ac: jmp    202c3b2
    0x202c3ae: mov    QWORD PTR [rsp],rax
    0x202c3b2: mov    rdi,rbp
    0x202c3b5: call   1f94c60 <FAutoVariable<Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c3ba: mov    rdi,r13
    0x202c3bd: call   1fa5960 <FAutoVariable<Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c3c2: mov    rdi,QWORD PTR [rsp+0x30]
    0x202c3c7: call   1eb1ff0 <FAutoVariable<Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c3cc: mov    rdi,QWORD PTR [rsp+0x38]
    0x202c3d1: call   1fa3150 <FAutoVariable<Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c3d6: mov    rdi,QWORD PTR [rsp+0x40]
    0x202c3db: call   1e147b0 <Platform::Job::~Job()@plt>
    0x202c3e0: mov    rdi,QWORD PTR [rsp+0x48]
    0x202c3e5: call   1e147b0 <Platform::Job::~Job()@plt>
    0x202c3ea: mov    rdi,QWORD PTR [rsp+0x50]
    0x202c3ef: call   1e147b0 <Platform::Job::~Job()@plt>
    0x202c3f4: mov    rdi,QWORD PTR [rsp+0x58]
    0x202c3f9: call   1e147b0 <Platform::Job::~Job()@plt>
    0x202c3fe: mov    rdi,QWORD PTR [rsp+0x60]
    0x202c403: call   1eca8c0 <FAutoVariable<GameCore::AI::CultureAi_GreatWorks, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c408: mov    rdi,QWORD PTR [rsp+0x68]
    0x202c40d: call   1f6a310 <FAutoVariable<bool, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c412: mov    rdi,QWORD PTR [rsp+0x70]
    0x202c417: call   1f9cd30 <FAutoVariable<int, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c41c: mov    rdi,QWORD PTR [rsp+0x78]
    0x202c421: call   1e78500 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c426: mov    rdi,QWORD PTR [rsp+0x80]
    0x202c42e: call   1f73350 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c433: mov    rdi,QWORD PTR [rsp+0x88]
    0x202c43b: call   1f73350 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c440: mov    rdi,QWORD PTR [rsp+0x90]
    0x202c448: call   1f73350 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c44d: mov    rdi,QWORD PTR [rsp+0x98]
    0x202c455: call   1e78240 <FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c45a: mov    rdi,QWORD PTR [rsp+0xa0]
    0x202c462: call   1edc8a0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c467: mov    rdi,QWORD PTR [rsp+0xa8]
    0x202c46f: call   1e29ba0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c474: mov    rdi,QWORD PTR [rsp+0xb0]
    0x202c47c: call   1e29ba0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c481: mov    rdi,QWORD PTR [rsp+0xb8]
    0x202c489: call   1e455b0 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c48e: mov    rdi,QWORD PTR [rsp+0xc0]
    0x202c496: call   1e455b0 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c49b: mov    rdi,QWORD PTR [rsp+0xc8]
    0x202c4a3: call   1fb8380 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c4a8: mov    rdi,QWORD PTR [rsp+0xd0]
    0x202c4b0: call   1f6a310 <FAutoVariable<bool, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c4b5: mov    rdi,QWORD PTR [rsp+0xd8]
    0x202c4bd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202c4c2: mov    rdi,QWORD PTR [rsp+0xe0]
    0x202c4ca: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202c4cf: mov    rdi,QWORD PTR [rsp+0xe8]
    0x202c4d7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202c4dc: mov    rdi,QWORD PTR [rsp+0xf0]
    0x202c4e4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202c4e9: mov    rdi,QWORD PTR [rsp+0xf8]
    0x202c4f1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202c4f6: mov    rdi,QWORD PTR [rsp+0x100]
    0x202c4fe: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202c503: mov    rdi,QWORD PTR [rsp+0x108]
    0x202c50b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202c510: mov    rdi,QWORD PTR [rsp+0x110]
    0x202c518: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202c51d: mov    rdi,QWORD PTR [rsp+0x118]
    0x202c525: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202c52a: mov    rdi,QWORD PTR [rsp+0x120]
    0x202c532: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202c537: mov    rdi,QWORD PTR [rsp+0x128]
    0x202c53f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202c544: mov    rdi,QWORD PTR [rsp+0x130]
    0x202c54c: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x202c551: mov    rdi,rbx
    0x202c554: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x202c559: mov    rdi,QWORD PTR [rsp]
    0x202c55d: call   1f76d40 <_Unwind_Resume@plt>
    0x202c562: mov    QWORD PTR [rsp],rax
    0x202c566: lea    rdi,[rsp+0x8]
    0x202c56b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c570: jmp    202c3ba
    0x202c575: mov    QWORD PTR [rsp],rax
    0x202c579: jmp    202c3ba
    0x202c57e: mov    QWORD PTR [rsp],rax
    0x202c582: lea    rdi,[rsp+0x8]
    0x202c587: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c58c: jmp    202c3c2
    0x202c591: mov    QWORD PTR [rsp],rax
    0x202c595: jmp    202c3c2
    0x202c59a: mov    QWORD PTR [rsp],rax
    0x202c59e: lea    rdi,[rsp+0x8]
    0x202c5a3: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c5a8: jmp    202c3cc
    0x202c5ad: mov    QWORD PTR [rsp],rax
    0x202c5b1: jmp    202c3cc
    0x202c5b6: mov    QWORD PTR [rsp],rax
    0x202c5ba: lea    rdi,[rsp+0x8]
    0x202c5bf: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c5c4: jmp    202c3d6
    0x202c5c9: mov    QWORD PTR [rsp],rax
    0x202c5cd: jmp    202c3d6
    0x202c5d2: mov    QWORD PTR [rsp],rax
    0x202c5d6: jmp    202c3e0
    0x202c5db: mov    QWORD PTR [rsp],rax
    0x202c5df: jmp    202c3ea
    0x202c5e4: mov    QWORD PTR [rsp],rax
    0x202c5e8: jmp    202c3f4
    0x202c5ed: mov    QWORD PTR [rsp],rax
    0x202c5f1: jmp    202c3fe
    0x202c5f6: mov    QWORD PTR [rsp],rax
    0x202c5fa: lea    rdi,[rsp+0x8]
    0x202c5ff: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c604: jmp    202c408
    0x202c609: mov    QWORD PTR [rsp],rax
    0x202c60d: jmp    202c408
    0x202c612: mov    QWORD PTR [rsp],rax
    0x202c616: lea    rdi,[rsp+0x8]
    0x202c61b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c620: jmp    202c412
    0x202c625: mov    QWORD PTR [rsp],rax
    0x202c629: jmp    202c412
    0x202c62e: mov    QWORD PTR [rsp],rax
    0x202c632: lea    rdi,[rsp+0x8]
    0x202c637: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c63c: jmp    202c41c
    0x202c641: mov    QWORD PTR [rsp],rax
    0x202c645: jmp    202c41c
    0x202c64a: mov    QWORD PTR [rsp],rax
    0x202c64e: lea    rdi,[rsp+0x8]
    0x202c653: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c658: jmp    202c426
    0x202c65d: mov    QWORD PTR [rsp],rax
    0x202c661: jmp    202c426
    0x202c666: mov    QWORD PTR [rsp],rax
    0x202c66a: lea    rdi,[rsp+0x8]
    0x202c66f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c674: jmp    202c433
    0x202c679: mov    QWORD PTR [rsp],rax
    0x202c67d: jmp    202c433
    0x202c682: mov    QWORD PTR [rsp],rax
    0x202c686: lea    rdi,[rsp+0x8]
    0x202c68b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c690: jmp    202c440
    0x202c695: mov    QWORD PTR [rsp],rax
    0x202c699: jmp    202c440
    0x202c69e: mov    QWORD PTR [rsp],rax
    0x202c6a2: lea    rdi,[rsp+0x8]
    0x202c6a7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c6ac: jmp    202c44d
    0x202c6b1: mov    QWORD PTR [rsp],rax
    0x202c6b5: jmp    202c44d
    0x202c6ba: mov    QWORD PTR [rsp],rax
    0x202c6be: lea    rdi,[rsp+0x8]
    0x202c6c3: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c6c8: jmp    202c45a
    0x202c6cd: mov    QWORD PTR [rsp],rax
    0x202c6d1: jmp    202c45a
    0x202c6d6: mov    QWORD PTR [rsp],rax
    0x202c6da: lea    rdi,[rsp+0x8]
    0x202c6df: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c6e4: jmp    202c467
    0x202c6e9: mov    QWORD PTR [rsp],rax
    0x202c6ed: jmp    202c467
    0x202c6f2: mov    QWORD PTR [rsp],rax
    0x202c6f6: lea    rdi,[rsp+0x8]
    0x202c6fb: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c700: jmp    202c474
    0x202c705: mov    QWORD PTR [rsp],rax
    0x202c709: jmp    202c474
    0x202c70e: mov    QWORD PTR [rsp],rax
    0x202c712: lea    rdi,[rsp+0x8]
    0x202c717: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c71c: jmp    202c481
    0x202c721: mov    QWORD PTR [rsp],rax
    0x202c725: jmp    202c481
    0x202c72a: mov    QWORD PTR [rsp],rax
    0x202c72e: lea    rdi,[rsp+0x8]
    0x202c733: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c738: jmp    202c48e
    0x202c73d: mov    QWORD PTR [rsp],rax
    0x202c741: jmp    202c48e
    0x202c746: mov    QWORD PTR [rsp],rax
    0x202c74a: lea    rdi,[rsp+0x8]
    0x202c74f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c754: jmp    202c49b
    0x202c759: mov    QWORD PTR [rsp],rax
    0x202c75d: jmp    202c49b
    0x202c762: mov    QWORD PTR [rsp],rax
    0x202c766: lea    rdi,[rsp+0x8]
    0x202c76b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c770: jmp    202c4a8
    0x202c775: mov    QWORD PTR [rsp],rax
    0x202c779: jmp    202c4a8
    0x202c77e: mov    QWORD PTR [rsp],rax
    0x202c782: lea    rdi,[rsp+0x8]
    0x202c787: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c78c: jmp    202c4b5
    0x202c791: mov    QWORD PTR [rsp],rax
    0x202c795: jmp    202c4b5
    0x202c79a: mov    QWORD PTR [rsp],rax
    0x202c79e: jmp    202c4c2
    0x202c7a3: mov    QWORD PTR [rsp],rax
    0x202c7a7: jmp    202c4cf
    0x202c7ac: mov    QWORD PTR [rsp],rax
    0x202c7b0: jmp    202c4dc
    0x202c7b5: mov    QWORD PTR [rsp],rax
    0x202c7b9: jmp    202c4e9
    0x202c7be: mov    QWORD PTR [rsp],rax
    0x202c7c2: jmp    202c4f6
    0x202c7c7: mov    QWORD PTR [rsp],rax
    0x202c7cb: jmp    202c503
    0x202c7d0: mov    QWORD PTR [rsp],rax
    0x202c7d4: jmp    202c510
    0x202c7d9: mov    QWORD PTR [rsp],rax
    0x202c7dd: jmp    202c51d
    0x202c7e2: mov    QWORD PTR [rsp],rax
    0x202c7e6: jmp    202c52a
    0x202c7eb: mov    QWORD PTR [rsp],rax
    0x202c7ef: jmp    202c537
    0x202c7f4: mov    QWORD PTR [rsp],rax
    0x202c7f8: jmp    202c544
    0x202c7fd: mov    QWORD PTR [rsp],rax
    0x202c801: lea    rdi,[rsp+0x8]
    0x202c806: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202c80b: mov    rdi,QWORD PTR [rsp]
    0x202c80f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x202bd40";
}
// XP2 pending 0x202c820
GameCore::AI::CultureAi::~CultureAi() {
    /* XP2 assembly
    0x202c820: push   r14
    0x202c822: push   rbx
    0x202c823: push   rax
    0x202c824: mov    rbx,rdi
    0x202c827: call   1f2ccf0 <GameCore::AI::CultureAi::Uninitialize()@plt>
    0x202c82c: lea    rdi,[rbx+0x5e0]
    0x202c833: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202c838: lea    rdi,[rbx+0x5c8]
    0x202c83f: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202c844: lea    rdi,[rbx+0x5b0]
    0x202c84b: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202c850: lea    rdi,[rbx+0x588]
    0x202c857: call   1f73350 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c85c: lea    rdi,[rbx+0x560]
    0x202c863: call   1f94c60 <FAutoVariable<Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c868: lea    rdi,[rbx+0x538]
    0x202c86f: call   1fa5960 <FAutoVariable<Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c874: lea    rdi,[rbx+0x510]
    0x202c87b: call   1eb1ff0 <FAutoVariable<Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c880: lea    rdi,[rbx+0x4e8]
    0x202c887: call   1fa3150 <FAutoVariable<Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c88c: lea    rdi,[rbx+0x4a8]
    0x202c893: call   1e147b0 <Platform::Job::~Job()@plt>
    0x202c898: lea    rdi,[rbx+0x470]
    0x202c89f: call   1e147b0 <Platform::Job::~Job()@plt>
    0x202c8a4: lea    rdi,[rbx+0x438]
    0x202c8ab: call   1e147b0 <Platform::Job::~Job()@plt>
    0x202c8b0: lea    rdi,[rbx+0x400]
    0x202c8b7: call   1e147b0 <Platform::Job::~Job()@plt>
    0x202c8bc: lea    rdi,[rbx+0x370]
    0x202c8c3: call   1eca8c0 <FAutoVariable<GameCore::AI::CultureAi_GreatWorks, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c8c8: lea    rdi,[rbx+0x358]
    0x202c8cf: call   1f6a310 <FAutoVariable<bool, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c8d4: lea    rdi,[rbx+0x340]
    0x202c8db: call   1f9cd30 <FAutoVariable<int, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c8e0: lea    rdi,[rbx+0x310]
    0x202c8e7: call   1e78500 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c8ec: lea    rdi,[rbx+0x2e8]
    0x202c8f3: call   1f73350 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c8f8: lea    rdi,[rbx+0x2c0]
    0x202c8ff: call   1f73350 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c904: lea    rdi,[rbx+0x298]
    0x202c90b: call   1f73350 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c910: lea    rdi,[rbx+0x248]
    0x202c917: call   1e78240 <FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c91c: lea    rdi,[rbx+0x220]
    0x202c923: call   1edc8a0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c928: lea    rdi,[rbx+0x1f8]
    0x202c92f: call   1e29ba0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c934: lea    rdi,[rbx+0x1d0]
    0x202c93b: call   1e29ba0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c940: lea    rdi,[rbx+0x1a8]
    0x202c947: call   1e455b0 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c94c: lea    rdi,[rbx+0x180]
    0x202c953: call   1e455b0 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c958: lea    rdi,[rbx+0x168]
    0x202c95f: call   1fb8380 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c964: lea    rdi,[rbx+0x150]
    0x202c96b: call   1f6a310 <FAutoVariable<bool, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202c970: lea    rdi,[rbx+0x140]
    0x202c977: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202c97c: lea    rdi,[rbx+0x130]
    0x202c983: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202c988: lea    rdi,[rbx+0x120]
    0x202c98f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202c994: lea    rdi,[rbx+0x110]
    0x202c99b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202c9a0: lea    rdi,[rbx+0x100]
    0x202c9a7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202c9ac: lea    rdi,[rbx+0xf0]
    0x202c9b3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202c9b8: lea    rdi,[rbx+0xe0]
    0x202c9bf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202c9c4: lea    rdi,[rbx+0xd0]
    0x202c9cb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202c9d0: lea    rdi,[rbx+0xc0]
    0x202c9d7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202c9dc: lea    rdi,[rbx+0xb0]
    0x202c9e3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202c9e8: lea    rdi,[rbx+0xa0]
    0x202c9ef: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202c9f4: lea    rdi,[rbx+0x98]
    0x202c9fb: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x202ca00: mov    rdi,rbx
    0x202ca03: add    rsp,0x8
    0x202ca07: pop    rbx
    0x202ca08: pop    r14
    0x202ca0a: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x202ca0f: mov    r14,rax
    0x202ca12: lea    rdi,[rbx+0x5e0]
    0x202ca19: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202ca1e: lea    rdi,[rbx+0x5c8]
    0x202ca25: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202ca2a: lea    rdi,[rbx+0x5b0]
    0x202ca31: call   1e673c0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202ca36: lea    rdi,[rbx+0x588]
    0x202ca3d: call   1f73350 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202ca42: lea    rdi,[rbx+0x560]
    0x202ca49: call   1f94c60 <FAutoVariable<Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202ca4e: lea    rdi,[rbx+0x538]
    0x202ca55: call   1fa5960 <FAutoVariable<Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202ca5a: lea    rdi,[rbx+0x510]
    0x202ca61: call   1eb1ff0 <FAutoVariable<Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202ca66: lea    rdi,[rbx+0x4e8]
    0x202ca6d: call   1fa3150 <FAutoVariable<Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202ca72: lea    rdi,[rbx+0x4a8]
    0x202ca79: call   1e147b0 <Platform::Job::~Job()@plt>
    0x202ca7e: lea    rdi,[rbx+0x470]
    0x202ca85: call   1e147b0 <Platform::Job::~Job()@plt>
    0x202ca8a: lea    rdi,[rbx+0x438]
    0x202ca91: call   1e147b0 <Platform::Job::~Job()@plt>
    0x202ca96: lea    rdi,[rbx+0x400]
    0x202ca9d: call   1e147b0 <Platform::Job::~Job()@plt>
    0x202caa2: lea    rdi,[rbx+0x370]
    0x202caa9: call   1eca8c0 <FAutoVariable<GameCore::AI::CultureAi_GreatWorks, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202caae: lea    rdi,[rbx+0x358]
    0x202cab5: call   1f6a310 <FAutoVariable<bool, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202caba: lea    rdi,[rbx+0x340]
    0x202cac1: call   1f9cd30 <FAutoVariable<int, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202cac6: lea    rdi,[rbx+0x310]
    0x202cacd: call   1e78500 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202cad2: lea    rdi,[rbx+0x2e8]
    0x202cad9: call   1f73350 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202cade: lea    rdi,[rbx+0x2c0]
    0x202cae5: call   1f73350 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202caea: lea    rdi,[rbx+0x298]
    0x202caf1: call   1f73350 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202caf6: lea    rdi,[rbx+0x248]
    0x202cafd: call   1e78240 <FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202cb02: lea    rdi,[rbx+0x220]
    0x202cb09: call   1edc8a0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202cb0e: lea    rdi,[rbx+0x1f8]
    0x202cb15: call   1e29ba0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202cb1a: lea    rdi,[rbx+0x1d0]
    0x202cb21: call   1e29ba0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202cb26: lea    rdi,[rbx+0x1a8]
    0x202cb2d: call   1e455b0 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202cb32: lea    rdi,[rbx+0x180]
    0x202cb39: call   1e455b0 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202cb3e: lea    rdi,[rbx+0x168]
    0x202cb45: call   1fb8380 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202cb4a: lea    rdi,[rbx+0x150]
    0x202cb51: call   1f6a310 <FAutoVariable<bool, GameCore::AI::CultureAi>::~FAutoVariable()@plt>
    0x202cb56: lea    rdi,[rbx+0x140]
    0x202cb5d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202cb62: lea    rdi,[rbx+0x130]
    0x202cb69: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202cb6e: lea    rdi,[rbx+0x120]
    0x202cb75: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202cb7a: lea    rdi,[rbx+0x110]
    0x202cb81: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202cb86: lea    rdi,[rbx+0x100]
    0x202cb8d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202cb92: lea    rdi,[rbx+0xf0]
    0x202cb99: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202cb9e: lea    rdi,[rbx+0xe0]
    0x202cba5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202cbaa: lea    rdi,[rbx+0xd0]
    0x202cbb1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202cbb6: lea    rdi,[rbx+0xc0]
    0x202cbbd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202cbc2: lea    rdi,[rbx+0xb0]
    0x202cbc9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202cbce: lea    rdi,[rbx+0xa0]
    0x202cbd5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202cbda: lea    rdi,[rbx+0x98]
    0x202cbe1: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x202cbe6: mov    rdi,rbx
    0x202cbe9: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x202cbee: mov    rdi,r14
    0x202cbf1: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x202c820";
}
// XP2 pending 0x202ce70
void GameCore::AI::CultureAi::Initialize(GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x202ce70: push   r15
    0x202ce72: push   r14
    0x202ce74: push   rbx
    0x202ce75: sub    rsp,0x10
    0x202ce79: mov    r14,rsi
    0x202ce7c: mov    rbx,rdi
    0x202ce7f: lea    r15,[rsp+0x8]
    0x202ce84: mov    rdi,r15
    0x202ce87: call   1f18c60 <GameCore::ParentPtr<GameCore::Player::Instance>::ParentPtr(GameCore::Player::Instance*)@plt>
    0x202ce8c: lea    rdi,[rbx+0x98]
    0x202ce93: mov    rsi,r15
    0x202ce96: call   1efe620 <GameCore::ParentPtr<GameCore::Player::Instance>::operator=(GameCore::ParentPtr<GameCore::Player::Instance> const&)@plt>
    0x202ce9b: mov    rdi,r15
    0x202ce9e: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x202cea3: lea    rdi,[rbx+0x220]
    0x202ceaa: call   1f5f3a0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202ceaf: mov    rdi,rax
    0x202ceb2: call   1f6e790 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x202ceb7: lea    rdi,[rbx+0x310]
    0x202cebe: call   1e05f70 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::AI::CultureAi>::edit()@plt>
    0x202cec3: mov    rdi,rax
    0x202cec6: call   1e47a60 <eastl::vector<int, eastl::allocator>::clear()@plt>
    0x202cecb: mov    DWORD PTR [rsp+0x4],0x0
    0x202ced3: lea    rdi,[rbx+0x340]
    0x202ceda: lea    rsi,[rsp+0x4]
    0x202cedf: call   1ea6ed0 <FAutoVariable<int, GameCore::AI::CultureAi>::operator=(int&&)@plt>
    0x202cee4: mov    BYTE PTR [rsp+0x3],0x0
    0x202cee9: lea    rdi,[rbx+0x358]
    0x202cef0: lea    rsi,[rsp+0x3]
    0x202cef5: call   1f7ca80 <FAutoVariable<bool, GameCore::AI::CultureAi>::operator=(bool&&)@plt>
    0x202cefa: mov    BYTE PTR [rbx+0x4e0],0x0
    0x202cf01: lea    rdi,[rbx+0x370]
    0x202cf08: call   1f00c10 <FAutoVariable<GameCore::AI::CultureAi_GreatWorks, GameCore::AI::CultureAi>::edit()@plt>
    0x202cf0d: mov    rdi,rax
    0x202cf10: mov    rsi,r14
    0x202cf13: call   1e881f0 <GameCore::AI::CultureAi_GreatWorks::Initialize(GameCore::Player::Instance*)@plt>
    0x202cf18: mov    rdi,rbx
    0x202cf1b: call   1ea8b10 <GameCore::AI::CultureAi::InitArchive()@plt>
    0x202cf20: mov    rdi,rbx
    0x202cf23: call   1ed25b0 <GameCore::AI::CultureAi::InitializeLists()@plt>
    0x202cf28: add    rsp,0x10
    0x202cf2c: pop    rbx
    0x202cf2d: pop    r14
    0x202cf2f: pop    r15
    0x202cf31: ret
    */
    throw "TODO: reconstruct 0x202ce70";
}
// XP2 pending 0x20310b0
void GameCore::AI::CultureAi::InitializePostLoad() {
    /* XP2 assembly
    0x20310b0: push   r14
    0x20310b2: push   rbx
    0x20310b3: push   rax
    0x20310b4: add    rdi,0x220
    0x20310bb: call   1f5f3a0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x20310c0: mov    r14,rax
    0x20310c3: mov    rdi,r14
    0x20310c6: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20310cb: mov    rbx,rax
    0x20310ce: mov    rdi,r14
    0x20310d1: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20310d6: mov    r14,rax
    0x20310d9: cmp    rbx,r14
    0x20310dc: je     20310f1
    0x20310de: xchg   ax,ax
    0x20310e0: mov    rdi,rbx
    0x20310e3: call   1e08150 <GameCore::AI::Control::Handle::InitializePostLoad()@plt>
    0x20310e8: add    rbx,0x10
    0x20310ec: cmp    r14,rbx
    0x20310ef: jne    20310e0
    0x20310f1: add    rsp,0x8
    0x20310f5: pop    rbx
    0x20310f6: pop    r14
    0x20310f8: ret
    */
    throw "TODO: reconstruct 0x20310b0";
}
// XP2 pending 0x2031100
void GameCore::AI::CultureAi::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    /* XP2 assembly
    0x2031100: push   rbp
    0x2031101: push   r15
    0x2031103: push   r14
    0x2031105: push   r13
    0x2031107: push   r12
    0x2031109: push   rbx
    0x203110a: sub    rsp,0x18
    0x203110e: mov    r12d,esi
    0x2031111: mov    r13,rdi
    0x2031114: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2031119: mov    rdi,rax
    0x203111c: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2031121: mov    rdi,rax
    0x2031124: call   1f66540 <GameCore::AI::GlobalAi::GetCivicsHandler()@plt>
    0x2031129: mov    r14,rax
    0x203112c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2031131: mov    rdi,rax
    0x2031134: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2031139: mov    rdi,rax
    0x203113c: call   1e82b50 <GameCore::AI::GlobalAi::GetPoliciesHandler()@plt>
    0x2031141: mov    QWORD PTR [rsp],rax
    0x2031145: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x203114a: mov    rdi,rax
    0x203114d: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2031152: mov    rdi,rax
    0x2031155: call   1f8ab00 <GameCore::AI::GlobalAi::GetResolutionHandler()@plt>
    0x203115a: mov    QWORD PTR [rsp+0x8],rax
    0x203115f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2031164: mov    rdi,rax
    0x2031167: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x203116c: mov    rdi,rax
    0x203116f: call   1edcff0 <GameCore::AI::GlobalAi::GetDiscussionHandler()@plt>
    0x2031174: mov    QWORD PTR [rsp+0x10],rax
    0x2031179: lea    rdi,[r13+0x180]
    0x2031180: call   1f10750 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x2031185: mov    r15,rax
    0x2031188: lea    rbp,[r13+0x98]
    0x203118f: mov    rdi,rbp
    0x2031192: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2031197: mov    rdi,rax
    0x203119a: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x203119f: mov    rdi,r14
    0x20311a2: mov    rsi,r15
    0x20311a5: mov    edx,r12d
    0x20311a8: mov    ecx,eax
    0x20311aa: call   1ea06f0 <GameCore::AI::Lists::Handler<bool>::ExecuteAgendaQuery(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    0x20311af: lea    rdi,[r13+0x1a8]
    0x20311b6: call   1f10750 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x20311bb: mov    rbx,rax
    0x20311be: mov    rdi,rbp
    0x20311c1: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x20311c6: mov    rdi,rax
    0x20311c9: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x20311ce: mov    rdi,QWORD PTR [rsp]
    0x20311d2: mov    rsi,rbx
    0x20311d5: mov    edx,r12d
    0x20311d8: mov    ecx,eax
    0x20311da: call   1ea06f0 <GameCore::AI::Lists::Handler<bool>::ExecuteAgendaQuery(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    0x20311df: lea    rdi,[r13+0x1d0]
    0x20311e6: call   1fad140 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x20311eb: mov    rbx,rax
    0x20311ee: mov    rdi,rbp
    0x20311f1: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x20311f6: mov    rdi,rax
    0x20311f9: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x20311fe: mov    rdi,QWORD PTR [rsp+0x8]
    0x2031203: mov    rsi,rbx
    0x2031206: mov    edx,r12d
    0x2031209: mov    ecx,eax
    0x203120b: call   1ee0eb0 <GameCore::AI::Lists::Handler<int>::ExecuteAgendaQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    0x2031210: lea    rdi,[r13+0x1f8]
    0x2031217: call   1fad140 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x203121c: mov    rbx,rax
    0x203121f: mov    rdi,rbp
    0x2031222: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2031227: mov    rdi,rax
    0x203122a: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x203122f: mov    rdi,QWORD PTR [rsp+0x10]
    0x2031234: mov    rsi,rbx
    0x2031237: mov    edx,r12d
    0x203123a: mov    ecx,eax
    0x203123c: call   1ee0eb0 <GameCore::AI::Lists::Handler<int>::ExecuteAgendaQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::AgendaTypes, GameCore::HandicapTypes)@plt>
    0x2031241: add    r13,0x248
    0x2031248: mov    rdi,r13
    0x203124b: call   1ecab30 <FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::CultureAi>::edit()@plt>
    0x2031250: mov    rdi,rax
    0x2031253: mov    esi,r12d
    0x2031256: add    rsp,0x18
    0x203125a: pop    rbx
    0x203125b: pop    r12
    0x203125d: pop    r13
    0x203125f: pop    r14
    0x2031261: pop    r15
    0x2031263: pop    rbp
    0x2031264: jmp    1f53310 <GameCore::AI::BoostManager::AddPlayerAgenda(GameCore::AgendaTypes)@plt>
    */
    throw "TODO: reconstruct 0x2031100";
}
// XP2 pending 0x202cc00
void GameCore::AI::CultureAi::Uninitialize() {
    /* XP2 assembly
    0x202cc00: push   rbp
    0x202cc01: push   r15
    0x202cc03: push   r14
    0x202cc05: push   rbx
    0x202cc06: push   rax
    0x202cc07: mov    rbx,rdi
    0x202cc0a: mov    esi,0xffffffff
    0x202cc0f: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x202cc14: lea    r14,[rbx+0x98]
    0x202cc1b: mov    r15,rsp
    0x202cc1e: xor    esi,esi
    0x202cc20: mov    rdi,r15
    0x202cc23: call   1f18c60 <GameCore::ParentPtr<GameCore::Player::Instance>::ParentPtr(GameCore::Player::Instance*)@plt>
    0x202cc28: mov    rdi,r14
    0x202cc2b: mov    rsi,r15
    0x202cc2e: call   1e12e40 <GameCore::ParentPtr<GameCore::Player::Instance>::operator!=(GameCore::ParentPtr<GameCore::Player::Instance> const&) const@plt>
    0x202cc33: mov    ebp,eax
    0x202cc35: mov    rdi,r15
    0x202cc38: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x202cc3d: test   bpl,bpl
    0x202cc40: je     202cd10
    0x202cc46: mov    rdi,r14
    0x202cc49: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202cc4e: mov    rdi,rax
    0x202cc51: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x202cc56: lea    rdi,[rax+0x1f8]
    0x202cc5d: lea    rsi,[rbx+0xa0]
    0x202cc64: call   1e2fe60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x202cc69: mov    rdi,r14
    0x202cc6c: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202cc71: mov    rdi,rax
    0x202cc74: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x202cc79: lea    rdi,[rax+0x1e0]
    0x202cc80: lea    rsi,[rbx+0xb0]
    0x202cc87: call   1e51620 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x202cc8c: mov    rdi,r14
    0x202cc8f: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202cc94: mov    rdi,rax
    0x202cc97: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x202cc9c: lea    rdi,[rax+0x258]
    0x202cca3: lea    rsi,[rbx+0xc0]
    0x202ccaa: call   1f5abb0 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x202ccaf: mov    rdi,r14
    0x202ccb2: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202ccb7: mov    rdi,rax
    0x202ccba: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x202ccbf: lea    rsi,[rbx+0xd0]
    0x202ccc6: mov    rdi,rax
    0x202ccc9: call   1f6b5e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x202ccce: mov    rdi,r14
    0x202ccd1: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202ccd6: mov    rdi,rax
    0x202ccd9: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x202ccde: lea    rsi,[rbx+0xe0]
    0x202cce5: mov    rdi,rax
    0x202cce8: call   1f6b5e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x202cced: mov    rdi,r14
    0x202ccf0: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202ccf5: mov    rdi,rax
    0x202ccf8: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x202ccfd: lea    rdi,[rax+0x270]
    0x202cd04: lea    rsi,[rbx+0xf0]
    0x202cd0b: call   1e5c5c0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle&), GameCore::Message::CollectorOr<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x202cd10: lea    rdi,[rbx+0x100]
    0x202cd17: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x202cd1c: lea    rdi,[rbx+0x110]
    0x202cd23: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x202cd28: lea    rdi,[rbx+0x120]
    0x202cd2f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x202cd34: lea    rdi,[rbx+0x130]
    0x202cd3b: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x202cd40: lea    rdi,[rbx+0x140]
    0x202cd47: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x202cd4c: lea    rdi,[rbx+0x248]
    0x202cd53: call   1ecab30 <FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::CultureAi>::edit()@plt>
    0x202cd58: mov    rdi,rax
    0x202cd5b: call   1f8eea0 <GameCore::AI::BoostManager::Uninitialize()@plt>
    0x202cd60: lea    rdi,[rbx+0x298]
    0x202cd67: call   1f3d980 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202cd6c: mov    rdi,rax
    0x202cd6f: call   1f5e730 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x202cd74: lea    rdi,[rbx+0x2c0]
    0x202cd7b: call   1f3d980 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202cd80: mov    rdi,rax
    0x202cd83: call   1f5e730 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x202cd88: lea    rdi,[rbx+0x2e8]
    0x202cd8f: call   1f3d980 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202cd94: mov    rdi,rax
    0x202cd97: call   1f5e730 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x202cd9c: lea    rdi,[rbx+0x310]
    0x202cda3: call   1e05f70 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::AI::CultureAi>::edit()@plt>
    0x202cda8: mov    rdi,rax
    0x202cdab: call   1e47a60 <eastl::vector<int, eastl::allocator>::clear()@plt>
    0x202cdb0: lea    rdi,[rbx+0x4e8]
    0x202cdb7: call   1f60150 <FAutoVariable<Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202cdbc: mov    rdi,rax
    0x202cdbf: call   1f669a0 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x202cdc4: lea    rdi,[rbx+0x510]
    0x202cdcb: call   1f81430 <FAutoVariable<Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202cdd0: mov    rdi,rax
    0x202cdd3: call   1f59e40 <Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x202cdd8: lea    rdi,[rbx+0x538]
    0x202cddf: call   1e9cc50 <FAutoVariable<Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202cde4: mov    rdi,rax
    0x202cde7: call   1e6e5c0 <Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x202cdec: lea    rdi,[rbx+0x560]
    0x202cdf3: call   1f2d040 <FAutoVariable<Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202cdf8: mov    rdi,rax
    0x202cdfb: call   1fb0f50 <Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x202ce00: lea    rdi,[rbx+0x588]
    0x202ce07: call   1f3d980 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202ce0c: mov    rdi,rax
    0x202ce0f: call   1f5e730 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x202ce14: lea    rdi,[rbx+0x370]
    0x202ce1b: call   1f00c10 <FAutoVariable<GameCore::AI::CultureAi_GreatWorks, GameCore::AI::CultureAi>::edit()@plt>
    0x202ce20: xor    esi,esi
    0x202ce22: mov    rdi,rax
    0x202ce25: call   1e881f0 <GameCore::AI::CultureAi_GreatWorks::Initialize(GameCore::Player::Instance*)@plt>
    0x202ce2a: mov    rbp,rsp
    0x202ce2d: xor    esi,esi
    0x202ce2f: mov    rdi,rbp
    0x202ce32: call   1f18c60 <GameCore::ParentPtr<GameCore::Player::Instance>::ParentPtr(GameCore::Player::Instance*)@plt>
    0x202ce37: mov    rdi,r14
    0x202ce3a: mov    rsi,rbp
    0x202ce3d: call   1efe620 <GameCore::ParentPtr<GameCore::Player::Instance>::operator=(GameCore::ParentPtr<GameCore::Player::Instance> const&)@plt>
    0x202ce42: mov    rdi,rbp
    0x202ce45: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x202ce4a: add    rbx,0x220
    0x202ce51: mov    rdi,rbx
    0x202ce54: call   1f5f3a0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202ce59: mov    rdi,rax
    0x202ce5c: call   1f6e790 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x202ce61: add    rsp,0x8
    0x202ce65: pop    rbx
    0x202ce66: pop    r14
    0x202ce68: pop    r15
    0x202ce6a: pop    rbp
    0x202ce6b: ret
    */
    throw "TODO: reconstruct 0x202cc00";
}
// XP2 pending 0x202cf40
GameCore::Player::Culture & GameCore::AI::CultureAi::GetCulture() {
    /* XP2 assembly
    0x202cf40: push   rax
    0x202cf41: add    rdi,0x98
    0x202cf48: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202cf4d: mov    rdi,rax
    0x202cf50: call   1ebd660 <GameCore::Player::Instance::EditCulture()@plt>
    0x202cf55: pop    rcx
    0x202cf56: ret
    */
    throw "TODO: reconstruct 0x202cf40";
}
// XP2 pending 0x202cf60
const GameCore::Player::Culture & GameCore::AI::CultureAi::GetCulture() const {
    /* XP2 assembly
    0x202cf60: push   rax
    0x202cf61: add    rdi,0x98
    0x202cf68: call   1f00a90 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->() const@plt>
    0x202cf6d: mov    rdi,rax
    0x202cf70: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x202cf75: pop    rcx
    0x202cf76: ret
    */
    throw "TODO: reconstruct 0x202cf60";
}
// XP2 pending 0x202cf80
int GameCore::AI::CultureAi::EstimatedTimeToResearch(GameCore::CivicTypes civic) const {
    /* XP2 assembly
    0x202cf80: push   rbp
    0x202cf81: push   r15
    0x202cf83: push   r14
    0x202cf85: push   r12
    0x202cf87: push   rbx
    0x202cf88: mov    r14,rdi
    0x202cf8b: xor    ebx,ebx
    0x202cf8d: cmp    esi,0xffffffff
    0x202cf90: je     202d05f
    0x202cf96: lea    r15,[r14+0x4f8]
    0x202cf9d: movsxd r12,esi
    0x202cfa0: mov    rdi,r15
    0x202cfa3: mov    rsi,r12
    0x202cfa6: call   1eaeab0 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x202cfab: mov    rdi,rax
    0x202cfae: call   1e87f00 <GameCore::AI::CivicAnalysis::IsOwned() const@plt>
    0x202cfb3: test   al,al
    0x202cfb5: jne    202d05f
    0x202cfbb: mov    rdi,r15
    0x202cfbe: mov    rsi,r12
    0x202cfc1: call   1eaeab0 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x202cfc6: mov    rdi,rax
    0x202cfc9: call   1fa1ec0 <GameCore::AI::CivicAnalysis::TurnsNeeded() const@plt>
    0x202cfce: test   eax,eax
    0x202cfd0: jle    202cfe9
    0x202cfd2: mov    rdi,r15
    0x202cfd5: mov    rsi,r12
    0x202cfd8: call   1eaeab0 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x202cfdd: mov    rdi,rax
    0x202cfe0: call   1fa1ec0 <GameCore::AI::CivicAnalysis::TurnsNeeded() const@plt>
    0x202cfe5: mov    ebx,eax
    0x202cfe7: jmp    202cfee
    0x202cfe9: mov    ebx,0x1f4
    0x202cfee: add    r14,0x98
    0x202cff5: mov    rdi,r14
    0x202cff8: call   1e3da60 <GameCore::ParentPtr<GameCore::Player::Instance>::get() const@plt>
    0x202cffd: mov    rdi,rax
    0x202d000: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x202d005: mov    rdi,rax
    0x202d008: call   1fb8a68 <GameCore::Player::Culture::GetProgressingCivic() const@plt>
    0x202d00d: mov    ebp,eax
    0x202d00f: cmp    ebx,0x1f3
    0x202d015: jg     202d05f
    0x202d017: mov    rdi,r15
    0x202d01a: mov    rsi,r12
    0x202d01d: call   1eaeab0 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x202d022: mov    rdi,rax
    0x202d025: call   1e27060 <GameCore::AI::CivicAnalysis::NextCivicNeeded() const@plt>
    0x202d02a: cmp    eax,ebp
    0x202d02c: je     202d05f
    0x202d02e: mov    rdi,r15
    0x202d031: mov    rsi,r12
    0x202d034: call   1eaeab0 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x202d039: mov    rdi,rax
    0x202d03c: call   1f56140 <GameCore::AI::CivicAnalysis::GoalCivic() const@plt>
    0x202d041: cmp    eax,ebp
    0x202d043: je     202d05f
    0x202d045: mov    rdi,r14
    0x202d048: call   1e3da60 <GameCore::ParentPtr<GameCore::Player::Instance>::get() const@plt>
    0x202d04d: mov    rdi,rax
    0x202d050: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x202d055: mov    rdi,rax
    0x202d058: call   1fb90e8 <GameCore::Player::Culture::GetTurnsLeftOnCurrentCivic() const@plt>
    0x202d05d: add    ebx,eax
    0x202d05f: mov    eax,ebx
    0x202d061: pop    rbx
    0x202d062: pop    r12
    0x202d064: pop    r14
    0x202d066: pop    r15
    0x202d068: pop    rbp
    0x202d069: ret
    */
    throw "TODO: reconstruct 0x202cf80";
}
// XP2 pending 0x202b230
GameCore::FixedPoint GameCore::AI::CultureAi::CivicValue(GameCore::CivicTypes civic) const {
    /* XP2 assembly
    0x202b230: push   rbx
    0x202b231: mov    rbx,rdi
    0x202b234: cmp    edx,0xffffffff
    0x202b237: je     202b25b
    0x202b239: add    rsi,0x4f8
    0x202b240: movsxd rax,edx
    0x202b243: mov    rdi,rsi
    0x202b246: mov    rsi,rax
    0x202b249: call   1eaeab0 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x202b24e: mov    rdi,rbx
    0x202b251: mov    rsi,rax
    0x202b254: call   1eafeb0 <GameCore::AI::CivicAnalysis::Value() const@plt>
    0x202b259: jmp    202b26a
    0x202b25b: mov    rsi,QWORD PTR [rip+0x1ae1126]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x202b262: mov    rdi,rbx
    0x202b265: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x202b26a: mov    rax,rbx
    0x202b26d: pop    rbx
    0x202b26e: ret
    */
    throw "TODO: reconstruct 0x202b230";
}
// XP2 pending 0x202d070
void GameCore::AI::CultureAi::IncreasePriority(GameCore::CivicTypes civic, GameCore::FixedPoint amount) {
    /* XP2 assembly
    0x202d070: push   r15
    0x202d072: push   r14
    0x202d074: push   r13
    0x202d076: push   r12
    0x202d078: push   rbx
    0x202d079: sub    rsp,0x20
    0x202d07d: mov    r14,rdx
    0x202d080: mov    rbx,rdi
    0x202d083: lea    rdi,[rbx+0x4f8]
    0x202d08a: movsxd r15,esi
    0x202d08d: mov    rsi,r15
    0x202d090: call   1eaeab0 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x202d095: lea    r12,[rsp+0x18]
    0x202d09a: mov    rdi,r12
    0x202d09d: mov    rsi,rax
    0x202d0a0: call   1eafeb0 <GameCore::AI::CivicAnalysis::Value() const@plt>
    0x202d0a5: lea    r13,[rsp+0x10]
    0x202d0aa: xor    esi,esi
    0x202d0ac: mov    rdi,r13
    0x202d0af: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202d0b4: mov    rdi,r12
    0x202d0b7: mov    rsi,r13
    0x202d0ba: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x202d0bf: test   al,al
    0x202d0c1: je     202d0fb
    0x202d0c3: add    rbx,0x4e8
    0x202d0ca: mov    rdi,rbx
    0x202d0cd: call   1f60150 <FAutoVariable<Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202d0d2: mov    rdi,rax
    0x202d0d5: mov    rsi,r15
    0x202d0d8: call   1e561d0 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x202d0dd: mov    rbx,rax
    0x202d0e0: lea    r15,[rsp+0x8]
    0x202d0e5: mov    rdi,r15
    0x202d0e8: mov    rsi,r14
    0x202d0eb: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x202d0f0: mov    rdi,rbx
    0x202d0f3: mov    rsi,r15
    0x202d0f6: call   1efb910 <GameCore::AI::CivicAnalysis::Increase(FixedPointT<8u>)@plt>
    0x202d0fb: add    rsp,0x20
    0x202d0ff: pop    rbx
    0x202d100: pop    r12
    0x202d102: pop    r13
    0x202d104: pop    r14
    0x202d106: pop    r15
    0x202d108: ret
    */
    throw "TODO: reconstruct 0x202d070";
}
// XP2 pending 0x203b850
bool GameCore::AI::CultureAi::HasAnalyzedCivicTree() const {
    /* XP2 assembly
    0x203b850: add    rdi,0x400
    0x203b857: jmp    1f50d90 <GameCore::AI::CivicAnalyzer::IsUpdated() const@plt>
    */
    throw "TODO: reconstruct 0x203b850";
}
// XP2 pending 0x1fe50e0
bool GameCore::AI::CultureAi::HasAnalyzedPolicyTree() const {
    /* XP2 assembly
    0x1fe50e0: push   rbx
    0x1fe50e1: mov    rbx,rdi
    0x1fe50e4: lea    rdi,[rbx+0x438]
    0x1fe50eb: call   1e62230 <GameCore::AI::PolicyAnalyzer::IsUpdated() const@plt>
    0x1fe50f0: test   al,al
    0x1fe50f2: je     1fe5100
    0x1fe50f4: cmp    BYTE PTR [rbx+0x160],0x0
    0x1fe50fb: setne  al
    0x1fe50fe: jmp    1fe5102
    0x1fe5100: xor    eax,eax
    0x1fe5102: pop    rbx
    0x1fe5103: ret
    */
    throw "TODO: reconstruct 0x1fe50e0";
}
// XP2 pending 0x202d110
GameCore::FixedPoint GameCore::AI::CultureAi::GetValueOfPolicy(GameCore::PolicyTypes policy) const {
    /* XP2 assembly
    0x202d110: push   rbx
    0x202d111: mov    rbx,rdi
    0x202d114: cmp    edx,0xffffffff
    0x202d117: je     202d13b
    0x202d119: add    rsi,0x520
    0x202d120: movsxd rax,edx
    0x202d123: mov    rdi,rsi
    0x202d126: mov    rsi,rax
    0x202d129: call   1e2fc60 <Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x202d12e: mov    rdi,rbx
    0x202d131: mov    rsi,rax
    0x202d134: call   1e9fe30 <GameCore::AI::PolicyAnalysis::Value() const@plt>
    0x202d139: jmp    202d145
    0x202d13b: xor    esi,esi
    0x202d13d: mov    rdi,rbx
    0x202d140: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202d145: mov    rax,rbx
    0x202d148: pop    rbx
    0x202d149: ret
    */
    throw "TODO: reconstruct 0x202d110";
}
// XP2 pending 0x21d5580
GameCore::FixedPoint GameCore::AI::CultureAi::GetValueOfGovt(GameCore::GovernmentTypes govt) const {
    /* XP2 assembly
    0x21d5580: push   rbx
    0x21d5581: mov    rbx,rdi
    0x21d5584: lea    rdi,[rsi+0x598]
    0x21d558b: movsxd rsi,edx
    0x21d558e: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21d5593: mov    rdi,rbx
    0x21d5596: mov    rsi,rax
    0x21d5599: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d559e: mov    rax,rbx
    0x21d55a1: pop    rbx
    0x21d55a2: ret
    */
    throw "TODO: reconstruct 0x21d5580";
}
// XP2 pending 0x202d150
int GameCore::AI::CultureAi::GetBestParkSpot() const {
    /* XP2 assembly
    0x202d150: push   rbx
    0x202d151: mov    rbx,rdi
    0x202d154: add    rbx,0x320
    0x202d15b: mov    rdi,rbx
    0x202d15e: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x202d163: test   eax,eax
    0x202d165: je     202d175
    0x202d167: xor    esi,esi
    0x202d169: mov    rdi,rbx
    0x202d16c: call   1ee5c40 <eastl::vector<int, eastl::allocator>::at(unsigned int) const@plt>
    0x202d171: mov    eax,DWORD PTR [rax]
    0x202d173: pop    rbx
    0x202d174: ret
    0x202d175: mov    eax,0xffffffff
    0x202d17a: pop    rbx
    0x202d17b: ret
    */
    throw "TODO: reconstruct 0x202d150";
}
// XP2 pending 0x202d180
int GameCore::AI::CultureAi::GetBestParkTourism() const {
    /* XP2 assembly
    0x202d180: push   r14
    0x202d182: push   rbx
    0x202d183: push   rax
    0x202d184: mov    rbx,rdi
    0x202d187: add    rbx,0x320
    0x202d18e: mov    rdi,rbx
    0x202d191: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x202d196: test   eax,eax
    0x202d198: je     202d1bd
    0x202d19a: call   1f04e80 <GameCore::Game::NationalParks::Get()@plt>
    0x202d19f: mov    r14,rax
    0x202d1a2: xor    esi,esi
    0x202d1a4: mov    rdi,rbx
    0x202d1a7: call   1ee5c40 <eastl::vector<int, eastl::allocator>::at(unsigned int) const@plt>
    0x202d1ac: mov    esi,DWORD PTR [rax]
    0x202d1ae: mov    rdi,r14
    0x202d1b1: add    rsp,0x8
    0x202d1b5: pop    rbx
    0x202d1b6: pop    r14
    0x202d1b8: jmp    1fb1af0 <GameCore::Game::NationalParks::GetTourismFromParkAt(int) const@plt>
    0x202d1bd: xor    eax,eax
    0x202d1bf: add    rsp,0x8
    0x202d1c3: pop    rbx
    0x202d1c4: pop    r14
    0x202d1c6: ret
    */
    throw "TODO: reconstruct 0x202d180";
}
// XP2 pending 0x21d65a0
bool GameCore::AI::CultureAi::HasNaturalist() const {
    /* XP2 assembly
    0x21d65a0: cmp    DWORD PTR [rdi+0x350],0x0
    0x21d65a7: setg   al
    0x21d65aa: ret
    */
    throw "TODO: reconstruct 0x21d65a0";
}
// XP2 pending 0x202ef80
void GameCore::AI::CultureAi::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    /* XP2 assembly
    0x202ef80: push   rbp
    0x202ef81: push   r15
    0x202ef83: push   r14
    0x202ef85: push   r13
    0x202ef87: push   r12
    0x202ef89: push   rbx
    0x202ef8a: sub    rsp,0x218
    0x202ef91: cmp    DWORD PTR [rdi+0x178],esi
    0x202ef97: jne    202ff50
    0x202ef9d: test   dl,dl
    0x202ef9f: je     202ff50
    0x202efa5: mov    QWORD PTR [rsp+0x8],rdi
    0x202efaa: lea    rdi,[rdi+0x4e8]
    0x202efb1: mov    QWORD PTR [rsp+0x48],rdi
    0x202efb6: call   1f60150 <FAutoVariable<Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202efbb: mov    rbp,rax
    0x202efbe: mov    rdi,rbp
    0x202efc1: call   1f17b40 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202efc6: mov    rbx,rax
    0x202efc9: mov    rdi,rbp
    0x202efcc: call   1f9b8c0 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202efd1: mov    r14,rax
    0x202efd4: cmp    rbx,r14
    0x202efd7: je     202f01a
    0x202efd9: mov    rax,QWORD PTR [rsp+0x8]
    0x202efde: lea    r15,[rax+0x4f8]
    0x202efe5: lea    rbp,[rax+0x190]
    0x202efec: nop    DWORD PTR [rax+0x0]
    0x202eff0: mov    rdi,rbx
    0x202eff3: call   1f56140 <GameCore::AI::CivicAnalysis::GoalCivic() const@plt>
    0x202eff8: movsxd rsi,eax
    0x202effb: mov    rdi,rbp
    0x202effe: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x202f003: movzx  edx,BYTE PTR [rax]
    0x202f006: mov    rdi,rbx
    0x202f009: mov    rsi,r15
    0x202f00c: call   1eb6a60 <GameCore::AI::CivicAnalysis::CalculateFullValue(Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> > const&, bool)@plt>
    0x202f011: add    rbx,0x50
    0x202f015: cmp    r14,rbx
    0x202f018: jne    202eff0
    0x202f01a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x202f01f: mov    rdi,rax
    0x202f022: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x202f027: mov    r13,rax
    0x202f02a: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x202f02f: mov    rbx,rax
    0x202f032: mov    rdi,rbx
    0x202f035: call   1ebacd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::begin() const@plt>
    0x202f03a: mov    rbp,rax
    0x202f03d: mov    rdi,rbx
    0x202f040: call   1f1b4c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::end() const@plt>
    0x202f045: cmp    rbp,rax
    0x202f048: je     202f14a
    0x202f04e: mov    rcx,QWORD PTR [rsp+0x8]
    0x202f053: lea    rdx,[rcx+0x98]
    0x202f05a: mov    QWORD PTR [rsp+0x20],rdx
    0x202f05f: lea    rcx,[rcx+0x588]
    0x202f066: mov    QWORD PTR [rsp+0x28],rcx
    0x202f06b: mov    QWORD PTR [rsp+0x18],rax
    0x202f070: mov    rdi,QWORD PTR [rbp+0x0]
    0x202f074: call   1f527a0 <GameCore::Definition::Government::GetCollectionIndex() const@plt>
    0x202f079: mov    DWORD PTR [rsp+0x10],eax
    0x202f07d: mov    rbx,QWORD PTR [rsp+0x20]
    0x202f082: mov    rdi,rbx
    0x202f085: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202f08a: mov    rdi,rax
    0x202f08d: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x202f092: lea    rcx,[rsp+0x78]
    0x202f097: mov    rdi,rcx
    0x202f09a: mov    rsi,rax
    0x202f09d: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x202f0a2: mov    esi,0x1
    0x202f0a7: mov    rdi,r13
    0x202f0aa: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x202f0af: mov    r14d,eax
    0x202f0b2: mov    rdi,rbx
    0x202f0b5: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x202f0ba: mov    r12,rax
    0x202f0bd: mov    rdi,QWORD PTR [rsp+0x8]
    0x202f0c2: call   1e8ea10 <GameCore::AI::CultureAi::GetGovernmentAnalyzers() const@plt>
    0x202f0c7: mov    r15,rax
    0x202f0ca: mov    rdi,QWORD PTR [rbp+0x0]
    0x202f0ce: call   1f527a0 <GameCore::Definition::Government::GetCollectionIndex() const@plt>
    0x202f0d3: mov    esi,eax
    0x202f0d5: mov    rdi,r15
    0x202f0d8: call   1f72c80 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x202f0dd: sub    rsp,0x8
    0x202f0e1: mov    ecx,0x0
    0x202f0e6: lea    r15,[rsp+0x140]
    0x202f0ee: mov    rdi,r15
    0x202f0f1: mov    esi,DWORD PTR [rsp+0x18]
    0x202f0f5: lea    rdx,[rsp+0x80]
    0x202f0fd: mov    r8d,r14d
    0x202f100: mov    r9,r12
    0x202f103: push   rax
    0x202f104: call   1f245c0 <GameCore::AI::ValueManager::Value(GameCore::GovernmentTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x202f109: add    rsp,0x10
    0x202f10d: mov    rdi,QWORD PTR [rsp+0x28]
    0x202f112: call   1f3d980 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202f117: mov    rbx,rax
    0x202f11a: mov    rdi,QWORD PTR [rbp+0x0]
    0x202f11e: call   1f527a0 <GameCore::Definition::Government::GetCollectionIndex() const@plt>
    0x202f123: mov    esi,eax
    0x202f125: mov    rdi,rbx
    0x202f128: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x202f12d: mov    rdi,rax
    0x202f130: mov    rsi,r15
    0x202f133: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202f138: mov    rax,QWORD PTR [rsp+0x18]
    0x202f13d: add    rbp,0x8
    0x202f141: cmp    rax,rbp
    0x202f144: jne    202f070
    0x202f14a: call   1e74ef0 <GameCore::Definitions::GetGovernmentSlotDefinitions()@plt>
    0x202f14f: mov    rdi,rax
    0x202f152: call   1e3e3a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::GetCount() const@plt>
    0x202f157: test   eax,eax
    0x202f159: je     202f2ab
    0x202f15f: mov    rax,QWORD PTR [rsp+0x8]
    0x202f164: lea    rbx,[rax+0x520]
    0x202f16b: lea    rax,[rax+0x2e8]
    0x202f172: mov    QWORD PTR [rsp+0x18],rax
    0x202f177: xor    r13d,r13d
    0x202f17a: lea    r14,[rsp+0x138]
    0x202f182: mov    QWORD PTR [rsp+0x10],rbx
    0x202f187: nop    WORD PTR [rax+rax*1+0x0]
    0x202f190: call   1e74ef0 <GameCore::Definitions::GetGovernmentSlotDefinitions()@plt>
    0x202f195: mov    rdi,rax
    0x202f198: mov    esi,r13d
    0x202f19b: call   1f41240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::At(unsigned int) const@plt>
    0x202f1a0: mov    rdi,rax
    0x202f1a3: call   1e059e0 <GameCore::Definition::GovernmentSlot::IsAllowsAnyPolicy() const@plt>
    0x202f1a8: mov    r15d,eax
    0x202f1ab: mov    rdi,rbx
    0x202f1ae: call   1f4dba0 <Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x202f1b3: mov    rbp,rax
    0x202f1b6: mov    rdi,rbx
    0x202f1b9: call   1e71f60 <Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x202f1be: mov    rbx,rax
    0x202f1c1: movzx  eax,r15b
    0x202f1c5: shl    rax,0x20
    0x202f1c9: or     rax,r13
    0x202f1cc: mov    QWORD PTR [rsp+0x138],rax
    0x202f1d4: cmp    rbp,rbx
    0x202f1d7: je     202f220
    0x202f1d9: mov    r15,rbp
    0x202f1dc: add    r15,0x50
    0x202f1e0: cmp    r15,rbx
    0x202f1e3: je     202f220
    0x202f1e5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x202f1f0: mov    rdi,r14
    0x202f1f3: mov    rsi,rbp
    0x202f1f6: mov    rdx,r15
    0x202f1f9: call   20317d0 <GameCore::AI::CultureAi::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_0::operator()(GameCore::AI::PolicyAnalysis const&, GameCore::AI::PolicyAnalysis const&) const>
    0x202f1fe: mov    r12,r15
    0x202f201: test   al,al
    0x202f203: jne    202f208
    0x202f205: mov    r12,rbp
    0x202f208: add    r15,0x50
    0x202f20c: mov    rbp,r12
    0x202f20f: cmp    rbx,r15
    0x202f212: jne    202f1f0
    0x202f214: jmp    202f223
    0x202f216: cs nop WORD PTR [rax+rax*1+0x0]
    0x202f220: mov    r12,rbp
    0x202f223: mov    rbx,QWORD PTR [rsp+0x10]
    0x202f228: mov    rdi,rbx
    0x202f22b: call   1e71f60 <Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x202f230: cmp    r12,rax
    0x202f233: je     202f270
    0x202f235: mov    rdi,r14
    0x202f238: mov    rsi,r12
    0x202f23b: call   1e9fe30 <GameCore::AI::PolicyAnalysis::Value() const@plt>
    0x202f240: mov    rdi,QWORD PTR [rsp+0x18]
    0x202f245: call   1f3d980 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202f24a: mov    rdi,rax
    0x202f24d: mov    rsi,r13
    0x202f250: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x202f255: mov    rdi,rax
    0x202f258: mov    rsi,r14
    0x202f25b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202f260: jmp    202f28f
    0x202f262: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x202f270: mov    rdi,QWORD PTR [rsp+0x18]
    0x202f275: call   1f3d980 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202f27a: mov    rdi,rax
    0x202f27d: mov    rsi,r13
    0x202f280: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x202f285: xor    esi,esi
    0x202f287: mov    rdi,rax
    0x202f28a: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x202f28f: add    r13,0x1
    0x202f293: call   1e74ef0 <GameCore::Definitions::GetGovernmentSlotDefinitions()@plt>
    0x202f298: mov    rdi,rax
    0x202f29b: call   1e3e3a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::GetCount() const@plt>
    0x202f2a0: mov    eax,eax
    0x202f2a2: cmp    r13,rax
    0x202f2a5: jb     202f190
    0x202f2ab: mov    r14,QWORD PTR [rsp+0x8]
    0x202f2b0: lea    rbx,[r14+0x370]
    0x202f2b7: mov    rdi,rbx
    0x202f2ba: call   1f00c10 <FAutoVariable<GameCore::AI::CultureAi_GreatWorks, GameCore::AI::CultureAi>::edit()@plt>
    0x202f2bf: mov    rdi,rax
    0x202f2c2: call   1ee2ae0 <GameCore::AI::CultureAi_GreatWorks::DoTurnActivate()@plt>
    0x202f2c7: lea    r13,[r14+0x98]
    0x202f2ce: mov    rdi,r13
    0x202f2d1: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202f2d6: mov    rdi,rax
    0x202f2d9: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x202f2de: test   al,al
    0x202f2e0: jne    202f2f2
    0x202f2e2: mov    rdi,rbx
    0x202f2e5: call   1f00c10 <FAutoVariable<GameCore::AI::CultureAi_GreatWorks, GameCore::AI::CultureAi>::edit()@plt>
    0x202f2ea: mov    rdi,rax
    0x202f2ed: call   1f4b630 <GameCore::AI::CultureAi_GreatWorks::ExecuteRequests()@plt>
    0x202f2f2: lea    r12,[r14+0x220]
    0x202f2f9: mov    rdi,r12
    0x202f2fc: call   1f5f3a0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202f301: mov    rbp,rax
    0x202f304: mov    rdi,rbp
    0x202f307: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202f30c: mov    rbx,rax
    0x202f30f: mov    rdi,rbp
    0x202f312: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202f317: mov    rbp,rax
    0x202f31a: cmp    rbx,rbp
    0x202f31d: je     202f3e6
    0x202f323: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x202f330: mov    rdi,rbx
    0x202f333: call   1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    0x202f338: test   rax,rax
    0x202f33b: je     202f3b0
    0x202f33d: mov    rdi,rbx
    0x202f340: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x202f345: mov    rdi,rax
    0x202f348: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x202f34d: cmp    eax,0x5
    0x202f350: je     202f367
    0x202f352: mov    rdi,rbx
    0x202f355: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x202f35a: mov    rdi,rax
    0x202f35d: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x202f362: cmp    eax,0x3
    0x202f365: jne    202f3b0
    0x202f367: mov    rdi,rbx
    0x202f36a: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x202f36f: mov    rcx,QWORD PTR [rax]
    0x202f372: mov    rdi,rax
    0x202f375: mov    rsi,r14
    0x202f378: call   QWORD PTR [rcx+0x80]
    0x202f37e: test   al,al
    0x202f380: je     202f3b0
    0x202f382: mov    rdi,rbx
    0x202f385: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x202f38a: mov    rcx,QWORD PTR [rax]
    0x202f38d: mov    rdi,rax
    0x202f390: mov    rsi,r14
    0x202f393: call   QWORD PTR [rcx+0x50]
    0x202f396: mov    rdi,rbx
    0x202f399: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x202f39e: mov    rcx,QWORD PTR [rax]
    0x202f3a1: mov    rdi,rax
    0x202f3a4: mov    rsi,r14
    0x202f3a7: call   QWORD PTR [rcx+0x20]
    0x202f3aa: jmp    202f3d9
    0x202f3ac: nop    DWORD PTR [rax+0x0]
    0x202f3b0: mov    rdi,rbx
    0x202f3b3: call   1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    0x202f3b8: test   rax,rax
    0x202f3bb: je     202f3d1
    0x202f3bd: mov    rdi,rbx
    0x202f3c0: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x202f3c5: mov    rcx,QWORD PTR [rax]
    0x202f3c8: mov    rdi,rax
    0x202f3cb: mov    rsi,r14
    0x202f3ce: call   QWORD PTR [rcx+0x50]
    0x202f3d1: mov    rdi,rbx
    0x202f3d4: call   1ef7d80 <GameCore::AI::Control::Handle::Release()@plt>
    0x202f3d9: add    rbx,0x10
    0x202f3dd: cmp    rbp,rbx
    0x202f3e0: jne    202f330
    0x202f3e6: mov    rdi,r12
    0x202f3e9: call   1f5f3a0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202f3ee: mov    rbx,rax
    0x202f3f1: mov    rdi,r12
    0x202f3f4: call   1f5f3a0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202f3f9: mov    rdi,rax
    0x202f3fc: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202f401: mov    rbp,rax
    0x202f404: mov    rdi,r12
    0x202f407: call   1f5f3a0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202f40c: mov    rdi,rax
    0x202f40f: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202f414: mov    QWORD PTR [rsp+0x138],0x0
    0x202f420: lea    rdx,[rsp+0x138]
    0x202f428: mov    rdi,rbp
    0x202f42b: mov    rsi,rax
    0x202f42e: call   1e27390 <GameCore::AI::Control::Handle* std::__1::remove<GameCore::AI::Control::Handle*, decltype(nullptr)>(GameCore::AI::Control::Handle*, GameCore::AI::Control::Handle*, decltype(nullptr) const&)@plt>
    0x202f433: mov    rbp,rax
    0x202f436: mov    rdi,r12
    0x202f439: call   1f5f3a0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202f43e: mov    rdi,rax
    0x202f441: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202f446: mov    rdi,rbx
    0x202f449: mov    rsi,rbp
    0x202f44c: mov    rdx,rax
    0x202f44f: call   1f02870 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::Control::Handle*, GameCore::AI::Control::Handle*)@plt>
    0x202f454: cmp    BYTE PTR [r14+0x368],0x0
    0x202f45c: je     202f49b
    0x202f45e: lea    rdi,[r14+0x358]
    0x202f465: mov    BYTE PTR [rsp+0x138],0x0
    0x202f46d: lea    rsi,[rsp+0x138]
    0x202f475: call   1f7ca80 <FAutoVariable<bool, GameCore::AI::CultureAi>::operator=(bool&&)@plt>
    0x202f47a: mov    rdi,r13
    0x202f47d: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202f482: mov    rdi,rax
    0x202f485: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x202f48a: test   al,al
    0x202f48c: jne    202f49b
    0x202f48e: mov    esi,0xffffffff
    0x202f493: mov    rdi,r14
    0x202f496: call   1fb8860 <GameCore::AI::CultureAi::PurchaseAndSlotPolicies(GameCore::CivicTypes)@plt>
    0x202f49b: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x202f4a0: mov    rdi,rax
    0x202f4a3: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x202f4a8: mov    rdi,r14
    0x202f4ab: call   1f07de0 <GameCore::AI::CultureAi::LogPolicyScores()@plt>
    0x202f4b0: mov    rdi,r13
    0x202f4b3: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202f4b8: mov    rdi,rax
    0x202f4bb: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x202f4c0: test   al,al
    0x202f4c2: je     202f6d2
    0x202f4c8: call   1f04e80 <GameCore::Game::NationalParks::Get()@plt>
    0x202f4cd: mov    r15,r14
    0x202f4d0: mov    r14,rax
    0x202f4d3: mov    rdi,r13
    0x202f4d6: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202f4db: mov    rdi,rax
    0x202f4de: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202f4e3: lea    rbx,[rsp+0x138]
    0x202f4eb: mov    rdi,rbx
    0x202f4ee: mov    rsi,r14
    0x202f4f1: mov    edx,eax
    0x202f4f3: call   1f56680 <GameCore::Game::NationalParks::GetPossibleParks(GameCore::PlayerTypes) const@plt>
    0x202f4f8: lea    rbp,[r15+0x310]
    0x202f4ff: mov    rdi,rbp
    0x202f502: mov    rsi,rbx
    0x202f505: call   1e6a250 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::AI::CultureAi>::operator=(eastl::vector<int, eastl::allocator>&&)@plt>
    0x202f50a: lea    rdi,[rsp+0x138]
    0x202f512: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x202f517: mov    rdi,rbp
    0x202f51a: call   1e05f70 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::AI::CultureAi>::edit()@plt>
    0x202f51f: mov    rdi,rax
    0x202f522: call   1ed2ec0 <eastl::vector<int, eastl::allocator>::begin()@plt>
    0x202f527: mov    rbx,rax
    0x202f52a: mov    rdi,rbp
    0x202f52d: call   1e05f70 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::AI::CultureAi>::edit()@plt>
    0x202f532: mov    rdi,rax
    0x202f535: call   1f22de0 <eastl::vector<int, eastl::allocator>::end()@plt>
    0x202f53a: mov    rdi,rbx
    0x202f53d: mov    rsi,rax
    0x202f540: mov    rdx,r14
    0x202f543: call   20314e0 <void ASL::StdLib::Sort::sort<int*, GameCore::AI::CultureAi::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_13>(int*, int*, GameCore::AI::CultureAi::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_13)>
    0x202f548: mov    DWORD PTR [rsp+0x138],0x0
    0x202f553: lea    r14,[r15+0x340]
    0x202f55a: lea    rsi,[rsp+0x138]
    0x202f562: mov    rdi,r14
    0x202f565: call   1ea6ed0 <FAutoVariable<int, GameCore::AI::CultureAi>::operator=(int&&)@plt>
    0x202f56a: mov    rdi,r13
    0x202f56d: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202f572: mov    rdi,rax
    0x202f575: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x202f57a: mov    rbx,rax
    0x202f57d: mov    rdi,rbx
    0x202f580: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x202f585: mov    QWORD PTR [rsp+0xa0],rax
    0x202f58d: mov    rdi,rbx
    0x202f590: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x202f595: mov    QWORD PTR [rsp+0xf0],rax
    0x202f59d: lea    rdi,[rsp+0xa0]
    0x202f5a5: lea    rsi,[rsp+0xf0]
    0x202f5ad: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x202f5b2: test   al,al
    0x202f5b4: je     202f647
    0x202f5ba: lea    rbp,[rsp+0xa0]
    0x202f5c2: lea    r15,[rsp+0x138]
    0x202f5ca: lea    rbx,[rsp+0xf0]
    0x202f5d2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x202f5e0: mov    rdi,rbp
    0x202f5e3: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x202f5e8: mov    rdi,rax
    0x202f5eb: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x202f5f0: mov    rdi,rax
    0x202f5f3: call   1ed3200 <GameCore::Definition::Unit::GetParkCharges() const@plt>
    0x202f5f8: test   eax,eax
    0x202f5fa: jle    202f630
    0x202f5fc: mov    rax,QWORD PTR [rsp+0x8]
    0x202f601: mov    rdi,QWORD PTR [rax+0x348]
    0x202f608: test   rdi,rdi
    0x202f60b: je     202f624
    0x202f60d: mov    QWORD PTR [rsp+0x138],r14
    0x202f615: add    rdi,0x38
    0x202f619: mov    rsi,r15
    0x202f61c: mov    rdx,r15
    0x202f61f: call   1eb3dc0 <std::__1::pair<std::__1::__tree_iterator<FAutoVariableBase*, std::__1::__tree_node<FAutoVariableBase*, void*>*, long>, bool> std::__1::__tree<FAutoVariableBase*, std::__1::less<FAutoVariableBase*>, std::__1::allocator<FAutoVariableBase*> >::__emplace_unique_key_args<FAutoVariableBase*, FAutoVariableBase*>(FAutoVariableBase* const&, FAutoVariableBase*&&)@plt>
    0x202f624: mov    rax,QWORD PTR [rsp+0x8]
    0x202f629: add    DWORD PTR [rax+0x350],0x1
    0x202f630: mov    rdi,rbp
    0x202f633: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x202f638: mov    rdi,rbp
    0x202f63b: mov    rsi,rbx
    0x202f63e: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x202f643: test   al,al
    0x202f645: jne    202f5e0
    0x202f647: mov    rdi,r13
    0x202f64a: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202f64f: mov    rdi,rax
    0x202f652: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x202f657: mov    rdi,rax
    0x202f65a: call   1fb8a68 <GameCore::Player::Culture::GetProgressingCivic() const@plt>
    0x202f65f: cmp    eax,0xffffffff
    0x202f662: jne    202f673
    0x202f664: mov    esi,0xffffffff
    0x202f669: mov    rdi,QWORD PTR [rsp+0x8]
    0x202f66e: call   1e58450 <GameCore::AI::CultureAi::QueueNextCivic(GameCore::CivicTypes)@plt>
    0x202f673: mov    rbx,QWORD PTR [rsp+0x48]
    0x202f678: mov    rdi,rbx
    0x202f67b: call   1f60150 <FAutoVariable<Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202f680: mov    rdi,rax
    0x202f683: call   1f17b40 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202f688: mov    r14,rax
    0x202f68b: mov    rdi,rbx
    0x202f68e: call   1f60150 <FAutoVariable<Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202f693: mov    rdi,rax
    0x202f696: call   1f9b8c0 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202f69b: mov    r15,rax
    0x202f69e: sub    rax,r14
    0x202f6a1: mov    rbx,rax
    0x202f6a4: sar    rbx,0x4
    0x202f6a8: movabs r12,0xcccccccccccccccd
    0x202f6b2: imul   rbx,r12
    0x202f6b6: test   rax,rax
    0x202f6b9: jle    202fa7d
    0x202f6bf: mov    rdi,rbx
    0x202f6c2: call   1ef05a0 <std::__1::pair<GameCore::AI::CivicAnalysis*, long> std::__1::get_temporary_buffer<GameCore::AI::CivicAnalysis>(long)@plt>
    0x202f6c7: mov    rbp,rax
    0x202f6ca: mov    r9,rdx
    0x202f6cd: jmp    202fa82
    0x202f6d2: call   1e202e0 <GameCore::Emergency::Manager::Get()@plt>
    0x202f6d7: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202f6dc: mov    rbx,rax
    0x202f6df: mov    rdi,r13
    0x202f6e2: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202f6e7: mov    rdi,rax
    0x202f6ea: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202f6ef: mov    edi,eax
    0x202f6f1: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x202f6f6: mov    r12,rax
    0x202f6f9: lea    rdi,[rsp+0x30]
    0x202f6fe: call   1ec2210 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202f703: lea    rdi,[rsp+0x60]
    0x202f708: call   1e99540 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202f70d: lea    rdi,[rsp+0x80]
    0x202f715: call   1e0e210 <Types::Vector<GameCore::ProposalRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202f71a: mov    rdi,r13
    0x202f71d: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202f722: mov    rdi,rax
    0x202f725: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202f72a: lea    rsi,[rsp+0x30]
    0x202f72f: lea    rdx,[rsp+0x60]
    0x202f734: lea    rcx,[rsp+0x80]
    0x202f73c: mov    rdi,rbx
    0x202f73f: mov    r8d,eax
    0x202f742: call   1ec6ba0 <GameCore::Congress::Manager::GetDiscussionsToDecideOn(Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::ProposalRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::PlayerTypes) const@plt>
    0x202f747: lea    rdi,[rsp+0x30]
    0x202f74c: call   1efdd50 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202f751: mov    ebx,eax
    0x202f753: lea    rdi,[rsp+0x60]
    0x202f758: call   1e9e720 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202f75d: cmp    ebx,eax
    0x202f75f: jne    202fa57
    0x202f765: lea    rdi,[rsp+0x30]
    0x202f76a: call   1efdd50 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202f76f: mov    ebx,eax
    0x202f771: lea    rdi,[rsp+0x80]
    0x202f779: call   1f38b60 <Types::Vector<GameCore::ProposalRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202f77e: cmp    ebx,eax
    0x202f780: jne    202fa57
    0x202f786: mov    QWORD PTR [rsp+0x10],r13
    0x202f78b: mov    rdi,r13
    0x202f78e: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202f793: mov    rdi,rax
    0x202f796: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x202f79b: lea    rdi,[rsp+0x58]
    0x202f7a0: mov    rsi,rax
    0x202f7a3: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x202f7a8: lea    rdi,[rsp+0x30]
    0x202f7ad: call   1efdd50 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202f7b2: test   eax,eax
    0x202f7b4: je     202fa27
    0x202f7ba: xor    ebp,ebp
    0x202f7bc: lea    r14,[rsp+0x30]
    0x202f7c1: lea    r15,[rsp+0x98]
    0x202f7c9: lea    r13,[rsp+0x80]
    0x202f7d1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x202f7e0: call   1f7a0b0 <GameCore::Definitions::GetDiscussionDefinitions()@plt>
    0x202f7e5: mov    rbx,rax
    0x202f7e8: mov    rdi,r14
    0x202f7eb: mov    rsi,rbp
    0x202f7ee: call   1e485a0 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x202f7f3: mov    esi,DWORD PTR [rax]
    0x202f7f5: mov    rdi,rbx
    0x202f7f8: call   1f5d950 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::Find(unsigned int) const@plt>
    0x202f7fd: mov    rbx,rax
    0x202f800: xor    esi,esi
    0x202f802: mov    rdi,r15
    0x202f805: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202f80a: mov    BYTE PTR [rsp+0x7],0x0
    0x202f80f: test   rbx,rbx
    0x202f812: je     202f89e
    0x202f818: mov    rdi,rbx
    0x202f81b: call   1f109b0 <GameCore::Definition::Discussion::GetEmergencyReference() const@plt>
    0x202f820: test   rax,rax
    0x202f823: je     202f89e
    0x202f825: mov    rdi,rax
    0x202f828: call   1e90320 <GameCore::Definition::EmergencyAlliance::GetCollectionIndex() const@plt>
    0x202f82d: mov    ebx,eax
    0x202f82f: lea    rax,[rsp+0x50]
    0x202f834: mov    rdi,rax
    0x202f837: lea    rsi,[rsp+0x58]
    0x202f83c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x202f841: mov    rdi,QWORD PTR [rsp+0x10]
    0x202f846: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x202f84b: mov    QWORD PTR [rsp+0x18],rax
    0x202f850: lea    rdi,[rsp+0x60]
    0x202f855: mov    rsi,rbp
    0x202f858: call   1eda1f0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x202f85d: mov    eax,DWORD PTR [rax]
    0x202f85f: mov    ecx,0x0
    0x202f864: mov    r8d,0x1e
    0x202f86a: lea    rdi,[rsp+0x138]
    0x202f872: mov    esi,ebx
    0x202f874: lea    rdx,[rsp+0x50]
    0x202f879: mov    r9,QWORD PTR [rsp+0x18]
    0x202f87e: lea    rbx,[rsp+0x7]
    0x202f883: push   rbx
    0x202f884: push   rax
    0x202f885: call   1e08280 <GameCore::AI::ValueManager::Value(GameCore::EmergencyTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool&)@plt>
    0x202f88a: add    rsp,0x10
    0x202f88e: mov    rdi,r15
    0x202f891: lea    rsi,[rsp+0x138]
    0x202f899: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202f89e: mov    rdi,r13
    0x202f8a1: mov    rsi,rbp
    0x202f8a4: call   1ebd5a0 <Types::Vector<GameCore::ProposalRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x202f8a9: cmp    DWORD PTR [rax],0xffffffff
    0x202f8ac: jne    202fa10
    0x202f8b2: mov    rdi,r12
    0x202f8b5: call   1f83fa0 <GameCore::Player::Congress::GetDiplomaticFavor() const@plt>
    0x202f8ba: mov    ebx,eax
    0x202f8bc: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x202f8c1: mov    rdi,rax
    0x202f8c4: call   1f0a8a0 <GameCore::Game::GlobalParameters::FAVOR_COST_FOR_EMERGENCY() const@plt>
    0x202f8c9: cmp    ebx,eax
    0x202f8cb: jl     202fa10
    0x202f8d1: cmp    BYTE PTR [rsp+0x7],0x0
    0x202f8d6: jne    202f90b
    0x202f8d8: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x202f8dd: mov    rdi,rax
    0x202f8e0: call   1f0a8a0 <GameCore::Game::GlobalParameters::FAVOR_COST_FOR_EMERGENCY() const@plt>
    0x202f8e5: lea    esi,[rax+rax*4]
    0x202f8e8: lea    rbx,[rsp+0x138]
    0x202f8f0: mov    rdi,rbx
    0x202f8f3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202f8f8: mov    rdi,r15
    0x202f8fb: mov    rsi,rbx
    0x202f8fe: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x202f903: test   al,al
    0x202f905: je     202fa10
    0x202f90b: lea    rdi,[rsp+0xa0]
    0x202f913: call   1fa2790 <GameCore::Player::Operations::Request::Request()@plt>
    0x202f918: lea    rbx,[rsp+0xf0]
    0x202f920: mov    rdi,rbx
    0x202f923: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x202f928: lea    rdi,[rsp+0x60]
    0x202f92d: mov    rsi,rbp
    0x202f930: call   1eda1f0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x202f935: mov    edx,DWORD PTR [rax]
    0x202f937: mov    esi,0xba2f6c9f
    0x202f93c: mov    rdi,rbx
    0x202f93f: call   1ed1320 <Data::TypedVariantVectorMap::SetVariant(unsigned int, int)@plt>
    0x202f944: lea    rbx,[rsp+0x138]
    0x202f94c: mov    rdi,r14
    0x202f94f: mov    rsi,rbp
    0x202f952: call   1e485a0 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x202f957: mov    edx,DWORD PTR [rax]
    0x202f959: mov    esi,0xfb44138c
    0x202f95e: lea    rdi,[rsp+0xf0]
    0x202f966: call   1ed1320 <Data::TypedVariantVectorMap::SetVariant(unsigned int, int)@plt>
    0x202f96b: mov    rdi,QWORD PTR [rsp+0x10]
    0x202f970: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202f975: mov    rdi,rax
    0x202f978: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202f97d: mov    esi,0xe4d75de3
    0x202f982: mov    edi,eax
    0x202f984: lea    rdx,[rsp+0xf0]
    0x202f98c: lea    rcx,[rsp+0xa0]
    0x202f994: call   1f8f820 <GameCore::Player::Operations::Manager::MakeRequest(GameCore::PlayerTypes, GameCore::Player::Operations::Types::TypeHash, Data::TypedVariantVectorMap const&, GameCore::Player::Operations::Request*)@plt>
    0x202f999: mov    rdi,QWORD PTR [rsp+0x10]
    0x202f99e: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202f9a3: mov    rdi,rax
    0x202f9a6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202f9ab: xor    edx,edx
    0x202f9ad: xor    ecx,ecx
    0x202f9af: mov    edi,eax
    0x202f9b1: lea    rsi,[rsp+0xa0]
    0x202f9b9: call   1ed2590 <GameCore::Player::Operations::Manager::CanStart(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&, bool, Data::TypedVariantMap*)@plt>
    0x202f9be: test   al,al
    0x202f9c0: je     202f9f6
    0x202f9c2: mov    rdi,QWORD PTR [rsp+0x10]
    0x202f9c7: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202f9cc: mov    rdi,rax
    0x202f9cf: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202f9d4: mov    rdi,rbx
    0x202f9d7: mov    esi,eax
    0x202f9d9: lea    rdx,[rsp+0xa0]
    0x202f9e1: call   1eb60f0 <GameCore::Messages::PlayerOperation::PlayerOperation(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&)@plt>
    0x202f9e6: mov    rdi,rbx
    0x202f9e9: call   1e56fe0 <GameCore::Messages::PlayerOperation::Execute() const@plt>
    0x202f9ee: mov    rdi,rbx
    0x202f9f1: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x202f9f6: lea    rdi,[rsp+0xf0]
    0x202f9fe: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x202fa03: lea    rdi,[rsp+0xa0]
    0x202fa0b: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x202fa10: add    rbp,0x1
    0x202fa14: mov    rdi,r14
    0x202fa17: call   1efdd50 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202fa1c: mov    eax,eax
    0x202fa1e: cmp    rbp,rax
    0x202fa21: jb     202f7e0
    0x202fa27: lea    rdi,[rsp+0x80]
    0x202fa2f: call   1f0e9c0 <Types::Vector<GameCore::ProposalRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202fa34: lea    rdi,[rsp+0x60]
    0x202fa39: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202fa3e: lea    rdi,[rsp+0x30]
    0x202fa43: call   1e02e40 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202fa48: mov    r13,QWORD PTR [rsp+0x10]
    0x202fa4d: mov    r14,QWORD PTR [rsp+0x8]
    0x202fa52: jmp    202f4c8
    0x202fa57: lea    rdi,[rsp+0x80]
    0x202fa5f: call   1f0e9c0 <Types::Vector<GameCore::ProposalRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202fa64: lea    rdi,[rsp+0x60]
    0x202fa69: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202fa6e: lea    rdi,[rsp+0x30]
    0x202fa73: call   1e02e40 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202fa78: jmp    202ff50
    0x202fa7d: xor    ebp,ebp
    0x202fa7f: xor    r9d,r9d
    0x202fa82: lea    rdx,[rsp+0x138]
    0x202fa8a: mov    rdi,r14
    0x202fa8d: mov    rsi,r15
    0x202fa90: mov    rcx,rbx
    0x202fa93: mov    r8,rbp
    0x202fa96: call   2033800 <void std::__1::__stable_sort<GameCore::AI::CultureAi::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_14&, GameCore::AI::CivicAnalysis*>(GameCore::AI::CivicAnalysis*, GameCore::AI::CivicAnalysis*, GameCore::AI::CultureAi::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_14&, std::__1::iterator_traits<GameCore::AI::CivicAnalysis*>::difference_type, std::__1::iterator_traits<GameCore::AI::CivicAnalysis*>::value_type*, long)>
    0x202fa9b: test   rbp,rbp
    0x202fa9e: mov    rbx,QWORD PTR [rsp+0x8]
    0x202faa3: je     202faad
    0x202faa5: mov    rdi,rbp
    0x202faa8: call   1e79f60 <operator delete(void*)@plt>
    0x202faad: lea    r14,[rsp+0xa0]
    0x202fab5: mov    rdi,r14
    0x202fab8: call   1faea00 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202fabd: lea    rbp,[rbx+0x4f8]
    0x202fac4: mov    rdi,rbp
    0x202fac7: call   1fb4770 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202facc: mov    esi,eax
    0x202face: mov    rdi,r14
    0x202fad1: call   1f8b120 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x202fad6: mov    rdi,rbp
    0x202fad9: call   1e31740 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x202fade: mov    rbx,rax
    0x202fae1: mov    rdi,rbp
    0x202fae4: call   1e6ae60 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x202fae9: mov    rbp,rax
    0x202faec: cmp    rbx,rbp
    0x202faef: je     202fb4b
    0x202faf1: lea    r14,[rsp+0xa0]
    0x202faf9: lea    r15,[rsp+0x138]
    0x202fb01: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x202fb10: mov    rdi,rbx
    0x202fb13: call   1fa1ec0 <GameCore::AI::CivicAnalysis::TurnsNeeded() const@plt>
    0x202fb18: test   eax,eax
    0x202fb1a: js     202fb42
    0x202fb1c: mov    rdi,rbx
    0x202fb1f: call   1ec2aa0 <GameCore::AI::CivicAnalysis::HasBoost() const@plt>
    0x202fb24: test   al,al
    0x202fb26: jne    202fb42
    0x202fb28: mov    rdi,rbx
    0x202fb2b: call   1f56140 <GameCore::AI::CivicAnalysis::GoalCivic() const@plt>
    0x202fb30: mov    DWORD PTR [rsp+0x138],eax
    0x202fb37: mov    rdi,r14
    0x202fb3a: mov    rsi,r15
    0x202fb3d: call   1ecd120 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::CivicTypes&&)@plt>
    0x202fb42: add    rbx,0x50
    0x202fb46: cmp    rbp,rbx
    0x202fb49: jne    202fb10
    0x202fb4b: mov    rdi,QWORD PTR [rsp+0x8]
    0x202fb50: add    rdi,0x248
    0x202fb57: call   1ecab30 <FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::CultureAi>::edit()@plt>
    0x202fb5c: lea    rdx,[rip+0xdd2031]        # 2e01b94 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x364>
    0x202fb63: lea    rsi,[rsp+0xa0]
    0x202fb6b: mov    rdi,rax
    0x202fb6e: call   1e36800 <GameCore::AI::BoostManager::ManageBoosts(Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> > const&, char const*)@plt>
    0x202fb73: mov    rdi,QWORD PTR [rsp+0x48]
    0x202fb78: call   1f60150 <FAutoVariable<Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202fb7d: mov    rdi,rax
    0x202fb80: call   1f17b40 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202fb85: mov    r14,rax
    0x202fb88: mov    rdi,QWORD PTR [rsp+0x48]
    0x202fb8d: call   1f60150 <FAutoVariable<Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202fb92: mov    rdi,rax
    0x202fb95: call   1f9b8c0 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202fb9a: mov    r15,rax
    0x202fb9d: sub    rax,r14
    0x202fba0: mov    rbx,rax
    0x202fba3: sar    rbx,0x4
    0x202fba7: imul   rbx,r12
    0x202fbab: test   rax,rax
    0x202fbae: jle    202fbc0
    0x202fbb0: mov    rdi,rbx
    0x202fbb3: call   1ef05a0 <std::__1::pair<GameCore::AI::CivicAnalysis*, long> std::__1::get_temporary_buffer<GameCore::AI::CivicAnalysis>(long)@plt>
    0x202fbb8: mov    rbp,rax
    0x202fbbb: mov    r9,rdx
    0x202fbbe: jmp    202fbc5
    0x202fbc0: xor    ebp,ebp
    0x202fbc2: xor    r9d,r9d
    0x202fbc5: lea    rdx,[rsp+0x138]
    0x202fbcd: mov    rdi,r14
    0x202fbd0: mov    rsi,r15
    0x202fbd3: mov    rcx,rbx
    0x202fbd6: mov    r8,rbp
    0x202fbd9: call   2034640 <void std::__1::__stable_sort<GameCore::AI::CultureAi::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_15&, GameCore::AI::CivicAnalysis*>(GameCore::AI::CivicAnalysis*, GameCore::AI::CivicAnalysis*, GameCore::AI::CultureAi::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_15&, std::__1::iterator_traits<GameCore::AI::CivicAnalysis*>::difference_type, std::__1::iterator_traits<GameCore::AI::CivicAnalysis*>::value_type*, long)>
    0x202fbde: test   rbp,rbp
    0x202fbe1: je     202fbeb
    0x202fbe3: mov    rdi,rbp
    0x202fbe6: call   1e79f60 <operator delete(void*)@plt>
    0x202fbeb: mov    rdi,r13
    0x202fbee: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202fbf3: mov    rdi,rax
    0x202fbf6: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x202fbfb: mov    rbx,rax
    0x202fbfe: mov    rdi,rbx
    0x202fc01: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x202fc06: mov    r14,r13
    0x202fc09: mov    QWORD PTR [rsp+0xf0],rax
    0x202fc11: mov    rdi,rbx
    0x202fc14: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x202fc19: mov    QWORD PTR [rsp+0x30],rax
    0x202fc1e: lea    rdi,[rsp+0xf0]
    0x202fc26: lea    rsi,[rsp+0x30]
    0x202fc2b: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x202fc30: test   al,al
    0x202fc32: je     202ff43
    0x202fc38: lea    rbp,[rsp+0xf0]
    0x202fc40: lea    r15,[rsp+0x60]
    0x202fc45: lea    r12,[rsp+0x30]
    0x202fc4a: jmp    202ff10
    0x202fc4f: nop
    0x202fc50: mov    rdi,r13
    0x202fc53: call   1ee1ba0 <GameCore::Unit::Instance::GetArchaeology() const@plt>
    0x202fc58: mov    rdi,rax
    0x202fc5b: call   1f225c0 <GameCore::Unit::Archaeology::GetHomeCityID() const@plt>
    0x202fc60: cmp    eax,0xffffffff
    0x202fc63: je     202ff2c
    0x202fc69: mov    rdi,r14
    0x202fc6c: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202fc71: mov    rdi,rax
    0x202fc74: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x202fc79: mov    rbx,rax
    0x202fc7c: mov    rdi,r13
    0x202fc7f: call   1ee1ba0 <GameCore::Unit::Instance::GetArchaeology() const@plt>
    0x202fc84: mov    rdi,rax
    0x202fc87: call   1f225c0 <GameCore::Unit::Archaeology::GetHomeCityID() const@plt>
    0x202fc8c: mov    rdi,rbx
    0x202fc8f: mov    esi,eax
    0x202fc91: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x202fc96: test   rax,rax
    0x202fc99: je     202ff2c
    0x202fc9f: mov    rdi,r13
    0x202fca2: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x202fca7: mov    QWORD PTR [rsp+0x18],rax
    0x202fcac: mov    QWORD PTR [rsp+0x10],r14
    0x202fcb1: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x202fcb6: mov    rbp,rax
    0x202fcb9: mov    rdi,r15
    0x202fcbc: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x202fcc1: call   1f66f30 <GameCore::Game::Archaeology::Get()@plt>
    0x202fcc6: mov    rbx,rax
    0x202fcc9: mov    rdi,QWORD PTR [rsp+0x10]
    0x202fcce: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202fcd3: mov    rdi,rax
    0x202fcd6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202fcdb: mov    edi,eax
    0x202fcdd: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x202fce2: mov    r14,rax
    0x202fce5: mov    rdi,rbx
    0x202fce8: call   1e9bf10 <GameCore::Game::Archaeology::GetArchaeologyList() const@plt>
    0x202fced: mov    rbx,rax
    0x202fcf0: mov    rdi,rbx
    0x202fcf3: call   1e4cce0 <eastl::vector<GameCore::Game::ArchaeologicalRecord, eastl::allocator>::begin() const@plt>
    0x202fcf8: mov    r12,rax
    0x202fcfb: mov    rdi,rbx
    0x202fcfe: call   1e44380 <eastl::vector<GameCore::Game::ArchaeologicalRecord, eastl::allocator>::end() const@plt>
    0x202fd03: mov    rbx,rax
    0x202fd06: cmp    r12,rbx
    0x202fd09: mov    QWORD PTR [rsp+0x8],rbp
    0x202fd0e: je     202fe5e
    0x202fd14: sub    rbx,r12
    0x202fd17: add    r12,0x4
    0x202fd1b: mov    DWORD PTR [rsp+0x28],0x0
    0x202fd23: mov    QWORD PTR [rsp+0x20],r14
    0x202fd28: nop    DWORD PTR [rax+rax*1+0x0]
    0x202fd30: mov    rdi,r14
    0x202fd33: mov    rsi,r12
    0x202fd36: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x202fd3b: test   al,al
    0x202fd3d: je     202fe50
    0x202fd43: mov    rax,QWORD PTR [rbp+0x0]
    0x202fd47: mov    rdi,rbp
    0x202fd4a: mov    rsi,r12
    0x202fd4d: call   QWORD PTR [rax+0x78]
    0x202fd50: mov    rdi,rax
    0x202fd53: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x202fd58: cmp    eax,0xffffffff
    0x202fd5b: je     202fe50
    0x202fd61: mov    rax,QWORD PTR [rbp+0x0]
    0x202fd65: mov    rdi,rbp
    0x202fd68: mov    rsi,r12
    0x202fd6b: call   QWORD PTR [rax+0x78]
    0x202fd6e: mov    r15,rax
    0x202fd71: mov    rdi,r15
    0x202fd74: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x202fd79: cmp    eax,0xffffffff
    0x202fd7c: je     202fdd8
    0x202fd7e: mov    rdi,r15
    0x202fd81: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x202fd86: mov    r14d,eax
    0x202fd89: mov    rdi,QWORD PTR [rsp+0x10]
    0x202fd8e: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202fd93: mov    rdi,rax
    0x202fd96: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202fd9b: cmp    r14d,eax
    0x202fd9e: je     202fdd8
    0x202fda0: mov    rdi,QWORD PTR [rsp+0x10]
    0x202fda5: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202fdaa: mov    rdi,rax
    0x202fdad: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x202fdb2: mov    r14,rax
    0x202fdb5: mov    rdi,r15
    0x202fdb8: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x202fdbd: mov    edx,0x1347b09f
    0x202fdc2: xor    ecx,ecx
    0x202fdc4: xor    r8d,r8d
    0x202fdc7: xor    r9d,r9d
    0x202fdca: mov    rdi,r14
    0x202fdcd: mov    esi,eax
    0x202fdcf: call   1eef7c0 <GameCore::Player::Diplomacy::IsPromiseMade(GameCore::PlayerTypes, GameCore::PromiseTypes, int*, bool*, bool*) const@plt>
    0x202fdd4: test   al,al
    0x202fdd6: jne    202fe3a
    0x202fdd8: mov    rdi,r15
    0x202fddb: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x202fde0: test   al,al
    0x202fde2: je     202fdf8
    0x202fde4: mov    rdi,r13
    0x202fde7: call   1ee1ba0 <GameCore::Unit::Instance::GetArchaeology() const@plt>
    0x202fdec: mov    rdi,rax
    0x202fdef: call   1e1e6e0 <GameCore::Unit::Archaeology::IsCanExtractSeaArtifacts() const@plt>
    0x202fdf4: test   al,al
    0x202fdf6: je     202fe3a
    0x202fdf8: mov    rbp,QWORD PTR [rsp+0x8]
    0x202fdfd: mov    rdi,rbp
    0x202fe00: mov    rsi,QWORD PTR [rsp+0x18]
    0x202fe05: mov    rdx,r12
    0x202fe08: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x202fe0d: mov    r15d,eax
    0x202fe10: lea    rdi,[rsp+0x60]
    0x202fe15: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x202fe1a: cmp    r15d,DWORD PTR [rsp+0x28]
    0x202fe1f: mov    r14,QWORD PTR [rsp+0x20]
    0x202fe24: jl     202fe2a
    0x202fe26: test   al,al
    0x202fe28: jne    202fe50
    0x202fe2a: mov    rax,QWORD PTR [r12]
    0x202fe2e: mov    QWORD PTR [rsp+0x60],rax
    0x202fe33: mov    DWORD PTR [rsp+0x28],r15d
    0x202fe38: jmp    202fe50
    0x202fe3a: mov    rbp,QWORD PTR [rsp+0x8]
    0x202fe3f: mov    r14,QWORD PTR [rsp+0x20]
    0x202fe44: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x202fe50: add    r12,0x1c
    0x202fe54: add    rbx,0xffffffffffffffe4
    0x202fe58: jne    202fd30
    0x202fe5e: lea    r15,[rsp+0x60]
    0x202fe63: mov    rdi,r15
    0x202fe66: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x202fe6b: test   al,al
    0x202fe6d: lea    rbx,[rsp+0x1d0]
    0x202fe75: lea    rbp,[rsp+0xf0]
    0x202fe7d: lea    r14,[rsp+0x138]
    0x202fe85: lea    r12,[rsp+0x80]
    0x202fe8d: je     202fef9
    0x202fe8f: mov    rdi,r14
    0x202fe92: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x202fe97: mov    rdi,r13
    0x202fe9a: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x202fe9f: mov    DWORD PTR [rsp+0x80],eax
    0x202fea6: mov    rdi,rbx
    0x202fea9: mov    rsi,r12
    0x202feac: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x202feb1: mov    rdi,QWORD PTR [rsp+0x8]
    0x202feb6: mov    rax,QWORD PTR [rdi]
    0x202feb9: mov    rsi,r15
    0x202febc: call   QWORD PTR [rax+0x78]
    0x202febf: mov    QWORD PTR [rsp+0x1c0],rax
    0x202fec7: mov    rdi,QWORD PTR [rsp+0x10]
    0x202fecc: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202fed1: mov    rdi,rax
    0x202fed4: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x202fed9: lea    rdi,[rax+0x2b8]
    0x202fee0: mov    rax,QWORD PTR [rip+0x1ae00f1]        # 3b0ffd8 <GameCore::AI::AI_EVENT_MANAGE_ARCHAEOLOGIST-0xf07c0>
    0x202fee7: mov    esi,DWORD PTR [rax]
    0x202fee9: mov    rdx,r14
    0x202feec: call   1e70430 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::AI::AiEvent, GameCore::AI::GameModifierAnalysis*)@plt>
    0x202fef1: mov    rdi,r14
    0x202fef4: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x202fef9: mov    r14,QWORD PTR [rsp+0x10]
    0x202fefe: lea    r12,[rsp+0x30]
    0x202ff03: jmp    202ff2c
    0x202ff05: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x202ff10: mov    rdi,rbp
    0x202ff13: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x202ff18: mov    r13,rax
    0x202ff1b: mov    rdi,r13
    0x202ff1e: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x202ff23: cmp    eax,0xffffffff
    0x202ff26: je     202fc50
    0x202ff2c: mov    rdi,rbp
    0x202ff2f: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x202ff34: mov    rdi,rbp
    0x202ff37: mov    rsi,r12
    0x202ff3a: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x202ff3f: test   al,al
    0x202ff41: jne    202ff10
    0x202ff43: lea    rdi,[rsp+0xa0]
    0x202ff4b: call   1ee8170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202ff50: add    rsp,0x218
    0x202ff57: pop    rbx
    0x202ff58: pop    r12
    0x202ff5a: pop    r13
    0x202ff5c: pop    r14
    0x202ff5e: pop    r15
    0x202ff60: pop    rbp
    0x202ff61: ret
    0x202ff62: jmp    2030037
    0x202ff67: jmp    2030063
    0x202ff6c: jmp    2030063
    0x202ff71: mov    rbx,rax
    0x202ff74: test   rbp,rbp
    0x202ff77: je     2030066
    0x202ff7d: mov    rdi,rbp
    0x202ff80: call   1e79f60 <operator delete(void*)@plt>
    0x202ff85: jmp    2030066
    0x202ff8a: mov    rbx,rax
    0x202ff8d: jmp    2030047
    0x202ff92: mov    rbx,rax
    0x202ff95: jmp    2030051
    0x202ff9a: mov    rbx,rax
    0x202ff9d: test   rbp,rbp
    0x202ffa0: je     2030073
    0x202ffa6: mov    rdi,rbp
    0x202ffa9: call   1e79f60 <operator delete(void*)@plt>
    0x202ffae: jmp    2030073
    0x202ffb3: mov    rbx,rax
    0x202ffb6: lea    rdi,[rsp+0x138]
    0x202ffbe: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x202ffc3: jmp    2030073
    0x202ffc8: jmp    2030037
    0x202ffca: jmp    2030063
    0x202ffcf: mov    rbx,rax
    0x202ffd2: lea    rdi,[rsp+0x138]
    0x202ffda: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x202ffdf: jmp    2030013
    0x202ffe1: jmp    2030037
    0x202ffe3: jmp    2030063
    0x202ffe5: jmp    2030010
    0x202ffe7: mov    rbx,rax
    0x202ffea: jmp    2030020
    0x202ffec: jmp    2030037
    0x202ffee: jmp    202fff0
    0x202fff0: mov    rbx,rax
    0x202fff3: lea    rdi,[rsp+0x138]
    0x202fffb: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x2030000: jmp    2030066
    0x2030002: jmp    2030063
    0x2030004: jmp    2030037
    0x2030006: jmp    2030063
    0x2030008: jmp    2030063
    0x203000a: jmp    2030063
    0x203000c: jmp    2030063
    0x203000e: jmp    2030063
    0x2030010: mov    rbx,rax
    0x2030013: lea    rdi,[rsp+0xf0]
    0x203001b: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2030020: lea    rdi,[rsp+0xa0]
    0x2030028: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x203002d: jmp    203003a
    0x203002f: jmp    2030037
    0x2030031: jmp    2030063
    0x2030033: jmp    2030037
    0x2030035: jmp    2030063
    0x2030037: mov    rbx,rax
    0x203003a: lea    rdi,[rsp+0x80]
    0x2030042: call   1f0e9c0 <Types::Vector<GameCore::ProposalRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2030047: lea    rdi,[rsp+0x60]
    0x203004c: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2030051: lea    rdi,[rsp+0x30]
    0x2030056: call   1e02e40 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x203005b: jmp    2030073
    0x203005d: jmp    2030063
    0x203005f: jmp    2030063
    0x2030061: jmp    2030063
    0x2030063: mov    rbx,rax
    0x2030066: lea    rdi,[rsp+0xa0]
    0x203006e: call   1ee8170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2030073: mov    rdi,rbx
    0x2030076: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x202ef80";
}
// XP2 pending 0x202d1d0
GameCore::FixedPoint GameCore::AI::CultureAi::GetGreatWorkValue(GameCore::GreatWorkListIndex gw, bool fromMe) const {
    /* XP2 assembly
    0x202d1d0: push   rbp
    0x202d1d1: push   r15
    0x202d1d3: push   r14
    0x202d1d5: push   rbx
    0x202d1d6: sub    rsp,0x18
    0x202d1da: mov    r14d,ecx
    0x202d1dd: mov    rbx,rdi
    0x202d1e0: add    rsi,0x380
    0x202d1e7: lea    r15,[rsp+0x8]
    0x202d1ec: mov    rdi,r15
    0x202d1ef: call   1ea15f0 <GameCore::AI::CultureAi_GreatWorks::GetGreatWorkValue(GameCore::GreatWorkListIndex) const@plt>
    0x202d1f4: lea    rbp,[rsp+0x10]
    0x202d1f9: mov    esi,0x1388
    0x202d1fe: mov    rdi,rbp
    0x202d201: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202d206: mov    rdi,r15
    0x202d209: mov    rsi,rbp
    0x202d20c: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x202d211: test   al,al
    0x202d213: je     202d226
    0x202d215: test   r14b,r14b
    0x202d218: jne    202d226
    0x202d21a: xor    esi,esi
    0x202d21c: mov    rdi,rbx
    0x202d21f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202d224: jmp    202d233
    0x202d226: lea    rsi,[rsp+0x8]
    0x202d22b: mov    rdi,rbx
    0x202d22e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x202d233: mov    rax,rbx
    0x202d236: add    rsp,0x18
    0x202d23a: pop    rbx
    0x202d23b: pop    r14
    0x202d23d: pop    r15
    0x202d23f: pop    rbp
    0x202d240: ret
    */
    throw "TODO: reconstruct 0x202d1d0";
}
// XP2 pending 0x21d5bc0
GameCore::FixedPoint GameCore::AI::CultureAi::BestPolicyValue(GameCore::GovernmentSlotTypes slotType) const {
    /* XP2 assembly
    0x21d5bc0: push   rbx
    0x21d5bc1: mov    rbx,rdi
    0x21d5bc4: lea    rdi,[rsi+0x2f8]
    0x21d5bcb: movsxd rsi,edx
    0x21d5bce: call   1f8eb80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x21d5bd3: mov    rdi,rbx
    0x21d5bd6: mov    rsi,rax
    0x21d5bd9: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21d5bde: mov    rax,rbx
    0x21d5be1: pop    rbx
    0x21d5be2: ret
    */
    throw "TODO: reconstruct 0x21d5bc0";
}
// XP2 pending 0x2036770
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::CultureAi::GetCivicAnalyzers() const {
    /* XP2 assembly
    0x2036770: lea    rax,[rdi+0x5b0]
    0x2036777: ret
    */
    throw "TODO: reconstruct 0x2036770";
}
// XP2 pending 0x2036760
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::CultureAi::GetGovernmentAnalyzers() const {
    /* XP2 assembly
    0x2036760: lea    rax,[rdi+0x5c8]
    0x2036767: ret
    */
    throw "TODO: reconstruct 0x2036760";
}
// XP2 pending 0x2036750
const Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::CultureAi::GetPolicyAnalyzers() const {
    /* XP2 assembly
    0x2036750: lea    rax,[rdi+0x5e0]
    0x2036757: ret
    */
    throw "TODO: reconstruct 0x2036750";
}
// XP2 pending 0x213d030
const Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::CultureAi::GetRockBandDestinations() const {
    /* XP2 assembly
    0x213d030: lea    rax,[rdi+0x570]
    0x213d037: ret
    */
    throw "TODO: reconstruct 0x213d030";
}
// XP2 pending 0x202d250
void GameCore::AI::CultureAi::VoteForWorldCongressResolution(GameCore::Congress::Manager & congress) {
    /* XP2 assembly
    0x202d250: push   rbp
    0x202d251: push   r15
    0x202d253: push   r14
    0x202d255: push   r13
    0x202d257: push   r12
    0x202d259: push   rbx
    0x202d25a: sub    rsp,0x168
    0x202d261: mov    r14,rsi
    0x202d264: mov    rbp,rdi
    0x202d267: lea    rbx,[rbp+0x98]
    0x202d26e: mov    rdi,rbx
    0x202d271: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d276: mov    rdi,rax
    0x202d279: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x202d27e: test   al,al
    0x202d280: jne    202ddf3
    0x202d286: mov    rdi,rbx
    0x202d289: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d28e: mov    rdi,rax
    0x202d291: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x202d296: test   al,al
    0x202d298: je     202ddf3
    0x202d29e: mov    rdi,rbx
    0x202d2a1: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d2a6: mov    rdi,rax
    0x202d2a9: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x202d2ae: test   al,al
    0x202d2b0: je     202ddf3
    0x202d2b6: lea    rdi,[rsp+0x68]
    0x202d2bb: call   1e61100 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202d2c0: mov    rdi,rbx
    0x202d2c3: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d2c8: mov    rdi,rax
    0x202d2cb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d2d0: lea    rsi,[rsp+0x68]
    0x202d2d5: mov    rdi,r14
    0x202d2d8: mov    edx,eax
    0x202d2da: call   1e07730 <GameCore::Congress::Manager::GetResolutionsToVoteOn(Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::PlayerTypes) const@plt>
    0x202d2df: mov    QWORD PTR [rsp+0x18],r14
    0x202d2e4: lea    r14,[rsp+0x68]
    0x202d2e9: mov    rdi,r14
    0x202d2ec: call   1f6d6f0 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202d2f1: mov    r15,rax
    0x202d2f4: mov    rdi,r14
    0x202d2f7: call   1ee5170 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202d2fc: mov    rdi,r15
    0x202d2ff: mov    rsi,rax
    0x202d302: mov    rdx,rbp
    0x202d305: call   202de60 <void ASL::StdLib::Sort::sort<GameCore::ResolutionTypes*, GameCore::AI::CultureAi::VoteForWorldCongressResolution(GameCore::Congress::Manager&)::$_9>(GameCore::ResolutionTypes*, GameCore::ResolutionTypes*, GameCore::AI::CultureAi::VoteForWorldCongressResolution(GameCore::Congress::Manager&)::$_9)>
    0x202d30a: mov    rdi,rbx
    0x202d30d: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d312: mov    rdi,rax
    0x202d315: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d31a: mov    edi,eax
    0x202d31c: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x202d321: mov    rdi,rax
    0x202d324: call   1f83fa0 <GameCore::Player::Congress::GetDiplomaticFavor() const@plt>
    0x202d329: mov    DWORD PTR [rsp+0x2c],eax
    0x202d32d: mov    QWORD PTR [rsp+0x8],rbx
    0x202d332: mov    QWORD PTR [rsp+0x50],rbp
    0x202d337: lea    rdi,[rsp+0x28]
    0x202d33c: xor    r15d,r15d
    0x202d33f: xor    esi,esi
    0x202d341: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202d346: lea    rbx,[rsp+0x68]
    0x202d34b: mov    rdi,rbx
    0x202d34e: call   1f6d6f0 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202d353: mov    r14,rax
    0x202d356: mov    rdi,rbx
    0x202d359: call   1ee5170 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202d35e: mov    QWORD PTR [rsp+0x10],rax
    0x202d363: cmp    r14,rax
    0x202d366: je     202d41f
    0x202d36c: mov    rax,QWORD PTR [rsp+0x50]
    0x202d371: lea    rax,[rax+0x548]
    0x202d378: mov    QWORD PTR [rsp+0x30],rax
    0x202d37d: xor    r15d,r15d
    0x202d380: lea    r12,[rsp+0x88]
    0x202d388: lea    rbp,[rsp+0x40]
    0x202d38d: nop    DWORD PTR [rax]
    0x202d390: movsxd r13,DWORD PTR [r14]
    0x202d393: mov    rdi,QWORD PTR [rsp+0x30]
    0x202d398: mov    rsi,r13
    0x202d39b: call   1f62840 <Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x202d3a0: mov    rdi,r12
    0x202d3a3: mov    rsi,rax
    0x202d3a6: call   1fac230 <GameCore::AI::ResolutionAnalysis::Value() const@plt>
    0x202d3ab: mov    rdi,r12
    0x202d3ae: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x202d3b3: mov    ebx,eax
    0x202d3b5: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x202d3ba: mov    esi,ebx
    0x202d3bc: shr    esi,0x1f
    0x202d3bf: add    esi,ebx
    0x202d3c1: sar    esi,1
    0x202d3c3: mov    rdi,rax
    0x202d3c6: call   1e23e30 <GameCore::Rules::Economic::Instance::GetFavorCostOfVotes(int)@plt>
    0x202d3cb: mov    ebx,eax
    0x202d3cd: mov    rdi,QWORD PTR [rsp+0x30]
    0x202d3d2: mov    rsi,r13
    0x202d3d5: call   1f62840 <Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x202d3da: mov    rdi,r12
    0x202d3dd: mov    rsi,rax
    0x202d3e0: call   1fac230 <GameCore::AI::ResolutionAnalysis::Value() const@plt>
    0x202d3e5: xor    esi,esi
    0x202d3e7: mov    rdi,rbp
    0x202d3ea: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202d3ef: add    r15d,ebx
    0x202d3f2: mov    rdi,r12
    0x202d3f5: mov    rsi,rbp
    0x202d3f8: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x202d3fd: test   al,al
    0x202d3ff: mov    rsi,r12
    0x202d402: cmovne rsi,rbp
    0x202d406: lea    rdi,[rsp+0x28]
    0x202d40b: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x202d410: add    r14,0x4
    0x202d414: cmp    QWORD PTR [rsp+0x10],r14
    0x202d419: jne    202d390
    0x202d41f: lea    rbx,[rsp+0x88]
    0x202d427: mov    r14d,0x1
    0x202d42d: mov    esi,0x1
    0x202d432: mov    rdi,rbx
    0x202d435: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202d43a: test   r15d,r15d
    0x202d43d: cmovg  r14d,r15d
    0x202d441: lea    rbp,[rsp+0x28]
    0x202d446: mov    rdi,rbp
    0x202d449: mov    rsi,rbx
    0x202d44c: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x202d451: test   al,al
    0x202d453: cmove  rbx,rbp
    0x202d457: mov    rdi,rbp
    0x202d45a: mov    rsi,rbx
    0x202d45d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202d462: imul   esi,DWORD PTR [rsp+0x2c],0x64
    0x202d467: lea    rdi,[rsp+0x58]
    0x202d46c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202d471: lea    rdi,[rsp+0x40]
    0x202d476: lea    rsi,[rsp+0x58]
    0x202d47b: lea    rdx,[rsp+0x28]
    0x202d480: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x202d485: lea    rbx,[rsp+0x68]
    0x202d48a: mov    rdi,rbx
    0x202d48d: call   1f6d6f0 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202d492: mov    rbp,rax
    0x202d495: mov    rdi,rbx
    0x202d498: call   1ee5170 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202d49d: mov    QWORD PTR [rsp+0x80],rax
    0x202d4a5: cmp    rbp,rax
    0x202d4a8: mov    rbx,QWORD PTR [rsp+0x18]
    0x202d4ad: je     202dddc
    0x202d4b3: mov    rax,QWORD PTR [rsp+0x50]
    0x202d4b8: lea    r15,[rax+0x548]
    0x202d4bf: lea    r13,[rsp+0x20]
    0x202d4c4: mov    eax,DWORD PTR [rsp+0x2c]
    0x202d4c8: mov    DWORD PTR [rsp+0x30],eax
    0x202d4cc: mov    DWORD PTR [rsp+0x44],r14d
    0x202d4d1: mov    QWORD PTR [rsp+0x48],r15
    0x202d4d6: movsxd r12,DWORD PTR [rbp+0x0]
    0x202d4da: mov    rdi,r15
    0x202d4dd: mov    rsi,r12
    0x202d4e0: call   1f62840 <Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x202d4e5: mov    rdi,r13
    0x202d4e8: mov    rsi,rax
    0x202d4eb: call   1fac230 <GameCore::AI::ResolutionAnalysis::Value() const@plt>
    0x202d4f0: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x202d4f5: mov    ecx,DWORD PTR [rsp+0x30]
    0x202d4f9: test   ecx,ecx
    0x202d4fb: mov    esi,0x0
    0x202d500: cmovns esi,ecx
    0x202d503: mov    rdi,rax
    0x202d506: call   1eb5cd0 <GameCore::Rules::Economic::Instance::GetMaxVoteswithFavor(int)@plt>
    0x202d50b: mov    ebx,eax
    0x202d50d: test   ebx,ebx
    0x202d50f: mov    eax,0x0
    0x202d514: cmovs  ebx,eax
    0x202d517: mov    DWORD PTR [rsp+0x64],ebx
    0x202d51b: mov    esi,0x2
    0x202d520: lea    r13,[rsp+0x88]
    0x202d528: mov    rdi,r13
    0x202d52b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202d530: lea    rdi,[rsp+0x38]
    0x202d535: lea    rsi,[rsp+0x20]
    0x202d53a: mov    rdx,r13
    0x202d53d: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x202d542: mov    QWORD PTR [rsp+0x10],rbp
    0x202d547: cmp    r14d,DWORD PTR [rsp+0x2c]
    0x202d54c: jle    202d588
    0x202d54e: xor    ecx,ecx
    0x202d550: mov    rdi,r13
    0x202d553: lea    rsi,[rsp+0x20]
    0x202d558: lea    rdx,[rsp+0x40]
    0x202d55d: call   1e7c870 <FixedPointT<8u>::ScaleByPercentage(FixedPointT<8u> const&, bool*) const@plt>
    0x202d562: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x202d567: mov    rbp,rax
    0x202d56a: mov    rdi,r13
    0x202d56d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x202d572: mov    rdi,rbp
    0x202d575: mov    esi,eax
    0x202d577: call   1eb5cd0 <GameCore::Rules::Economic::Instance::GetMaxVoteswithFavor(int)@plt>
    0x202d57c: lea    rdi,[rsp+0x38]
    0x202d581: mov    esi,eax
    0x202d583: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x202d588: lea    rdi,[rsp+0x38]
    0x202d58d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x202d592: mov    ebp,eax
    0x202d594: cmp    ebp,ebx
    0x202d596: jl     202d59c
    0x202d598: mov    ebp,DWORD PTR [rsp+0x64]
    0x202d59c: test   ebp,ebp
    0x202d59e: mov    eax,0x1
    0x202d5a3: cmovle ebp,eax
    0x202d5a6: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d5ab: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d5b0: mov    rdi,rax
    0x202d5b3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d5b8: mov    rbx,QWORD PTR [rsp+0x18]
    0x202d5bd: mov    rdi,rbx
    0x202d5c0: mov    esi,eax
    0x202d5c2: mov    edx,r12d
    0x202d5c5: mov    ecx,ebp
    0x202d5c7: call   1e846b0 <GameCore::Congress::Manager::SubmitResolutionVotes(GameCore::PlayerTypes, GameCore::ResolutionTypes, int)@plt>
    0x202d5cc: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x202d5d1: mov    rdi,rax
    0x202d5d4: mov    esi,ebp
    0x202d5d6: call   1e23e30 <GameCore::Rules::Economic::Instance::GetFavorCostOfVotes(int)@plt>
    0x202d5db: mov    ebp,eax
    0x202d5dd: mov    rdi,r15
    0x202d5e0: mov    rsi,r12
    0x202d5e3: call   1f62840 <Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x202d5e8: mov    rdi,rax
    0x202d5eb: call   1fab060 <GameCore::AI::ResolutionAnalysis::BestOption() const@plt>
    0x202d5f0: mov    rdi,r15
    0x202d5f3: mov    r15d,eax
    0x202d5f6: add    eax,0xffffffff
    0x202d5f9: cmp    eax,0x1
    0x202d5fc: mov    DWORD PTR [rsp+0x60],ebp
    0x202d600: ja     202d9dc
    0x202d606: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x202d60b: mov    rdi,rax
    0x202d60e: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x202d613: mov    rdi,rax
    0x202d616: call   1f58e50 <GameCore::AI::GlobalAi::GetCongressSupport() const@plt>
    0x202d61b: mov    rbp,rax
    0x202d61e: mov    rdi,r13
    0x202d621: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x202d626: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x202d62b: mov    rdi,rax
    0x202d62e: mov    esi,r12d
    0x202d631: call   1ef09f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::At(unsigned int) const@plt>
    0x202d636: mov    rdi,rax
    0x202d639: call   1f7edb0 <GameCore::Definition::Resolution::GetAITargetChooserHash() const@plt>
    0x202d63e: mov    ebx,eax
    0x202d640: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d645: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x202d64a: mov    rdi,rbp
    0x202d64d: mov    esi,ebx
    0x202d64f: mov    rbx,QWORD PTR [rsp+0x18]
    0x202d654: mov    rdx,rax
    0x202d657: mov    ecx,r15d
    0x202d65a: mov    r8,r13
    0x202d65d: call   1e9f360 <GameCore::AI::CongressSupport::FindTarget(unsigned int, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&) const@plt>
    0x202d662: cmp    DWORD PTR [rsp+0xa4],0xffffffff
    0x202d66a: je     202d69b
    0x202d66c: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d671: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d676: mov    rdi,rax
    0x202d679: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d67e: mov    r8d,DWORD PTR [rsp+0xa4]
    0x202d686: mov    rdi,rbx
    0x202d689: mov    esi,eax
    0x202d68b: mov    edx,r12d
    0x202d68e: mov    ecx,r15d
    0x202d691: call   1e23de0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::DistrictTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::DistrictTypes)@plt>
    0x202d696: jmp    202d7e6
    0x202d69b: cmp    DWORD PTR [rsp+0xa8],0xffffffff
    0x202d6a3: je     202d6d4
    0x202d6a5: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d6aa: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d6af: mov    rdi,rax
    0x202d6b2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d6b7: mov    r8d,DWORD PTR [rsp+0xa8]
    0x202d6bf: mov    rdi,rbx
    0x202d6c2: mov    esi,eax
    0x202d6c4: mov    edx,r12d
    0x202d6c7: mov    ecx,r15d
    0x202d6ca: call   1fafb30 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::FeatureTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::FeatureTypes)@plt>
    0x202d6cf: jmp    202d7e6
    0x202d6d4: cmp    DWORD PTR [rsp+0xb0],0xffffffff
    0x202d6dc: je     202d70d
    0x202d6de: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d6e3: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d6e8: mov    rdi,rax
    0x202d6eb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d6f0: mov    r8d,DWORD PTR [rsp+0xb0]
    0x202d6f8: mov    rdi,rbx
    0x202d6fb: mov    esi,eax
    0x202d6fd: mov    edx,r12d
    0x202d700: mov    ecx,r15d
    0x202d703: call   1e16230 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::GovernmentTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::GovernmentTypes)@plt>
    0x202d708: jmp    202d7e6
    0x202d70d: cmp    DWORD PTR [rsp+0xf4],0xffffffff
    0x202d715: je     202d746
    0x202d717: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d71c: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d721: mov    rdi,rax
    0x202d724: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d729: mov    r8d,DWORD PTR [rsp+0xf4]
    0x202d731: mov    rdi,rbx
    0x202d734: mov    esi,eax
    0x202d736: mov    edx,r12d
    0x202d739: mov    ecx,r15d
    0x202d73c: call   1ec7ac0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::GreatPersonClassTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::GreatPersonClassTypes)@plt>
    0x202d741: jmp    202d7e6
    0x202d746: cmp    DWORD PTR [rsp+0xb8],0xffffffff
    0x202d74e: je     202d77c
    0x202d750: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d755: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d75a: mov    rdi,rax
    0x202d75d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d762: mov    r8d,DWORD PTR [rsp+0xb8]
    0x202d76a: mov    rdi,rbx
    0x202d76d: mov    esi,eax
    0x202d76f: mov    edx,r12d
    0x202d772: mov    ecx,r15d
    0x202d775: call   1ea02f0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::GreatWorkObjectTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::GreatWorkObjectTypes)@plt>
    0x202d77a: jmp    202d7e6
    0x202d77c: cmp    DWORD PTR [rsp+0xc4],0xffffffff
    0x202d784: je     202d7b2
    0x202d786: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d78b: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d790: mov    rdi,rax
    0x202d793: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d798: mov    r8d,DWORD PTR [rsp+0xc4]
    0x202d7a0: mov    rdi,rbx
    0x202d7a3: mov    esi,eax
    0x202d7a5: mov    edx,r12d
    0x202d7a8: mov    ecx,r15d
    0x202d7ab: call   1e36950 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::MinorCivBonusTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::MinorCivBonusTypes)@plt>
    0x202d7b0: jmp    202d7e6
    0x202d7b2: cmp    DWORD PTR [rsp+0xc8],0xffffffff
    0x202d7ba: je     202d821
    0x202d7bc: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d7c1: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d7c6: mov    rdi,rax
    0x202d7c9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d7ce: mov    r8d,DWORD PTR [rsp+0xc8]
    0x202d7d6: mov    rdi,rbx
    0x202d7d9: mov    esi,eax
    0x202d7db: mov    edx,r12d
    0x202d7de: mov    ecx,r15d
    0x202d7e1: call   1f11db0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::PlayerTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::PlayerTypes)@plt>
    0x202d7e6: mov    rdi,r13
    0x202d7e9: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x202d7ee: mov    rbp,QWORD PTR [rsp+0x10]
    0x202d7f3: mov    r14d,DWORD PTR [rsp+0x44]
    0x202d7f8: mov    r15,QWORD PTR [rsp+0x48]
    0x202d7fd: mov    eax,DWORD PTR [rsp+0x60]
    0x202d801: sub    DWORD PTR [rsp+0x30],eax
    0x202d805: add    rbp,0x4
    0x202d809: cmp    QWORD PTR [rsp+0x80],rbp
    0x202d811: lea    r13,[rsp+0x20]
    0x202d816: jne    202d4d6
    0x202d81c: jmp    202dddc
    0x202d821: cmp    DWORD PTR [rsp+0xcc],0xffffffff
    0x202d829: je     202d867
    0x202d82b: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d830: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d835: mov    rdi,rax
    0x202d838: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d83d: mov    rbx,QWORD PTR [rsp+0x18]
    0x202d842: lea    rbp,[rsp+0x88]
    0x202d84a: mov    r8d,DWORD PTR [rsp+0xcc]
    0x202d852: mov    rdi,rbx
    0x202d855: mov    esi,eax
    0x202d857: mov    edx,r12d
    0x202d85a: mov    ecx,r15d
    0x202d85d: call   1efa7f0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::PolicyTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::PolicyTypes)@plt>
    0x202d862: jmp    202d9bd
    0x202d867: cmp    DWORD PTR [rsp+0xf0],0xffffffff
    0x202d86f: je     202d8ad
    0x202d871: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d876: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d87b: mov    rdi,rax
    0x202d87e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d883: mov    rbx,QWORD PTR [rsp+0x18]
    0x202d888: lea    rbp,[rsp+0x88]
    0x202d890: mov    r8d,DWORD PTR [rsp+0xf0]
    0x202d898: mov    rdi,rbx
    0x202d89b: mov    esi,eax
    0x202d89d: mov    edx,r12d
    0x202d8a0: mov    ecx,r15d
    0x202d8a3: call   1e7c300 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::ProjectTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::ProjectTypes)@plt>
    0x202d8a8: jmp    202d9bd
    0x202d8ad: cmp    DWORD PTR [rsp+0xd0],0xffffffff
    0x202d8b5: je     202d8f3
    0x202d8b7: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d8bc: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d8c1: mov    rdi,rax
    0x202d8c4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d8c9: mov    rbx,QWORD PTR [rsp+0x18]
    0x202d8ce: lea    rbp,[rsp+0x88]
    0x202d8d6: mov    r8d,DWORD PTR [rsp+0xd0]
    0x202d8de: mov    rdi,rbx
    0x202d8e1: mov    esi,eax
    0x202d8e3: mov    edx,r12d
    0x202d8e6: mov    ecx,r15d
    0x202d8e9: call   1f0e3b0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::ReligionTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::ReligionTypes)@plt>
    0x202d8ee: jmp    202d9bd
    0x202d8f3: cmp    DWORD PTR [rsp+0xd4],0xffffffff
    0x202d8fb: je     202d939
    0x202d8fd: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d902: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d907: mov    rdi,rax
    0x202d90a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d90f: mov    rbx,QWORD PTR [rsp+0x18]
    0x202d914: lea    rbp,[rsp+0x88]
    0x202d91c: mov    r8d,DWORD PTR [rsp+0xd4]
    0x202d924: mov    rdi,rbx
    0x202d927: mov    esi,eax
    0x202d929: mov    edx,r12d
    0x202d92c: mov    ecx,r15d
    0x202d92f: call   1e7aab0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::ResourceTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::ResourceTypes)@plt>
    0x202d934: jmp    202d9bd
    0x202d939: cmp    DWORD PTR [rsp+0xec],0xffffffff
    0x202d941: je     202d97c
    0x202d943: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d948: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d94d: mov    rdi,rax
    0x202d950: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d955: mov    rbx,QWORD PTR [rsp+0x18]
    0x202d95a: lea    rbp,[rsp+0x88]
    0x202d962: mov    r8d,DWORD PTR [rsp+0xec]
    0x202d96a: mov    rdi,rbx
    0x202d96d: mov    esi,eax
    0x202d96f: mov    edx,r12d
    0x202d972: mov    ecx,r15d
    0x202d975: call   1e6b2e0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::YieldTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::YieldTypes)@plt>
    0x202d97a: jmp    202d9bd
    0x202d97c: cmp    DWORD PTR [rsp+0xe0],0xffffffff
    0x202d984: je     202d9c5
    0x202d986: mov    rdi,QWORD PTR [rsp+0x8]
    0x202d98b: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202d990: mov    rdi,rax
    0x202d993: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202d998: mov    rbx,QWORD PTR [rsp+0x18]
    0x202d99d: lea    rbp,[rsp+0x88]
    0x202d9a5: mov    r8d,DWORD PTR [rsp+0xe0]
    0x202d9ad: mov    rdi,rbx
    0x202d9b0: mov    esi,eax
    0x202d9b2: mov    edx,r12d
    0x202d9b5: mov    ecx,r15d
    0x202d9b8: call   1e31710 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::UnitPromotionClassTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::UnitPromotionClassTypes)@plt>
    0x202d9bd: mov    rdi,rbp
    0x202d9c0: jmp    202d7e9
    0x202d9c5: lea    rdi,[rsp+0x88]
    0x202d9cd: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x202d9d2: mov    rbx,QWORD PTR [rsp+0x18]
    0x202d9d7: mov    rdi,QWORD PTR [rsp+0x48]
    0x202d9dc: mov    rsi,r12
    0x202d9df: call   1f62840 <Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x202d9e4: mov    rdi,rax
    0x202d9e7: call   1fab060 <GameCore::AI::ResolutionAnalysis::BestOption() const@plt>
    0x202d9ec: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x202d9f1: mov    r14d,DWORD PTR [rsp+0x44]
    0x202d9f6: mov    rdi,rax
    0x202d9f9: mov    esi,r12d
    0x202d9fc: call   1f47b40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::Find(unsigned int) const@plt>
    0x202da01: mov    rdi,rax
    0x202da04: call   1f3c0e0 <GameCore::Definition::Resolution::GetTargetKindHash() const@plt>
    0x202da09: cmp    eax,0xdf6d7482
    0x202da0e: jg     202da6e
    0x202da10: cmp    eax,0xa0ac91eb
    0x202da15: mov    rbp,QWORD PTR [rsp+0x10]
    0x202da1a: jg     202dacc
    0x202da20: cmp    eax,0x9bccf484
    0x202da25: jg     202db68
    0x202da2b: cmp    eax,0x855d97a5
    0x202da30: je     202dc74
    0x202da36: cmp    eax,0x971e421c
    0x202da3b: jne    202d7f8
    0x202da41: mov    rdi,QWORD PTR [rsp+0x8]
    0x202da46: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202da4b: mov    rdi,rax
    0x202da4e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202da53: mov    r8d,0xffffffff
    0x202da59: mov    rdi,rbx
    0x202da5c: mov    esi,eax
    0x202da5e: mov    edx,r12d
    0x202da61: mov    ecx,r15d
    0x202da64: call   1f11db0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::PlayerTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::PlayerTypes)@plt>
    0x202da69: jmp    202d7f8
    0x202da6e: cmp    eax,0x12739663
    0x202da73: mov    rbp,QWORD PTR [rsp+0x10]
    0x202da78: jg     202db1a
    0x202da7e: cmp    eax,0xff7a3d6e
    0x202da83: jg     202dbab
    0x202da89: cmp    eax,0xdf6d7483
    0x202da8e: je     202dca1
    0x202da94: cmp    eax,0xef09d10b
    0x202da99: jne    202d7f8
    0x202da9f: mov    rdi,QWORD PTR [rsp+0x8]
    0x202daa4: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202daa9: mov    rdi,rax
    0x202daac: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202dab1: mov    r8d,0xffffffff
    0x202dab7: mov    rdi,rbx
    0x202daba: mov    esi,eax
    0x202dabc: mov    edx,r12d
    0x202dabf: mov    ecx,r15d
    0x202dac2: call   1e7c300 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::ProjectTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::ProjectTypes)@plt>
    0x202dac7: jmp    202d7f8
    0x202dacc: cmp    eax,0xb1ee7843
    0x202dad1: jg     202dbee
    0x202dad7: cmp    eax,0xa0ac91ec
    0x202dadc: je     202dcce
    0x202dae2: cmp    eax,0xa886d6d0
    0x202dae7: jne    202d7f8
    0x202daed: mov    rdi,QWORD PTR [rsp+0x8]
    0x202daf2: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202daf7: mov    rdi,rax
    0x202dafa: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202daff: mov    r8d,0xffffffff
    0x202db05: mov    rdi,rbx
    0x202db08: mov    esi,eax
    0x202db0a: mov    edx,r12d
    0x202db0d: mov    ecx,r15d
    0x202db10: call   1ef8b10 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::GovernorTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::GovernorTypes)@plt>
    0x202db15: jmp    202d7f8
    0x202db1a: cmp    eax,0x3fb57bda
    0x202db1f: jg     202dc31
    0x202db25: cmp    eax,0x12739664
    0x202db2a: je     202dcfb
    0x202db30: cmp    eax,0x2999974a
    0x202db35: jne    202d7f8
    0x202db3b: mov    rdi,QWORD PTR [rsp+0x8]
    0x202db40: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202db45: mov    rdi,rax
    0x202db48: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202db4d: mov    r8d,0xffffffff
    0x202db53: mov    rdi,rbx
    0x202db56: mov    esi,eax
    0x202db58: mov    edx,r12d
    0x202db5b: mov    ecx,r15d
    0x202db5e: call   1f0e3b0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::ReligionTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::ReligionTypes)@plt>
    0x202db63: jmp    202d7f8
    0x202db68: cmp    eax,0x9bccf485
    0x202db6d: je     202dd28
    0x202db73: cmp    eax,0x9ecbb9d8
    0x202db78: jne    202d7f8
    0x202db7e: mov    rdi,QWORD PTR [rsp+0x8]
    0x202db83: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202db88: mov    rdi,rax
    0x202db8b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202db90: mov    r8d,0xffffffff
    0x202db96: mov    rdi,rbx
    0x202db99: mov    esi,eax
    0x202db9b: mov    edx,r12d
    0x202db9e: mov    ecx,r15d
    0x202dba1: call   1ea02f0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::GreatWorkObjectTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::GreatWorkObjectTypes)@plt>
    0x202dba6: jmp    202d7f8
    0x202dbab: cmp    eax,0xff7a3d6f
    0x202dbb0: je     202dd55
    0x202dbb6: cmp    eax,0x80d3734
    0x202dbbb: jne    202d7f8
    0x202dbc1: mov    rdi,QWORD PTR [rsp+0x8]
    0x202dbc6: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202dbcb: mov    rdi,rax
    0x202dbce: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202dbd3: mov    r8d,0xffffffff
    0x202dbd9: mov    rdi,rbx
    0x202dbdc: mov    esi,eax
    0x202dbde: mov    edx,r12d
    0x202dbe1: mov    ecx,r15d
    0x202dbe4: call   1e23de0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::DistrictTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::DistrictTypes)@plt>
    0x202dbe9: jmp    202d7f8
    0x202dbee: cmp    eax,0xb1ee7844
    0x202dbf3: je     202dd82
    0x202dbf9: cmp    eax,0xd8a30267
    0x202dbfe: jne    202d7f8
    0x202dc04: mov    rdi,QWORD PTR [rsp+0x8]
    0x202dc09: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202dc0e: mov    rdi,rax
    0x202dc11: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202dc16: mov    r8d,0xffffffff
    0x202dc1c: mov    rdi,rbx
    0x202dc1f: mov    esi,eax
    0x202dc21: mov    edx,r12d
    0x202dc24: mov    ecx,r15d
    0x202dc27: call   1e36fd0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::BuildingTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::BuildingTypes)@plt>
    0x202dc2c: jmp    202d7f8
    0x202dc31: cmp    eax,0x3fb57bdb
    0x202dc36: je     202ddaf
    0x202dc3c: cmp    eax,0x5f149060
    0x202dc41: jne    202d7f8
    0x202dc47: mov    rdi,QWORD PTR [rsp+0x8]
    0x202dc4c: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202dc51: mov    rdi,rax
    0x202dc54: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202dc59: mov    r8d,0xffffffff
    0x202dc5f: mov    rdi,rbx
    0x202dc62: mov    esi,eax
    0x202dc64: mov    edx,r12d
    0x202dc67: mov    ecx,r15d
    0x202dc6a: call   1e16230 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::GovernmentTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::GovernmentTypes)@plt>
    0x202dc6f: jmp    202d7f8
    0x202dc74: mov    rdi,QWORD PTR [rsp+0x8]
    0x202dc79: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202dc7e: mov    rdi,rax
    0x202dc81: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202dc86: mov    r8d,0xffffffff
    0x202dc8c: mov    rdi,rbx
    0x202dc8f: mov    esi,eax
    0x202dc91: mov    edx,r12d
    0x202dc94: mov    ecx,r15d
    0x202dc97: call   1e7aab0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::ResourceTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::ResourceTypes)@plt>
    0x202dc9c: jmp    202d7f8
    0x202dca1: mov    rdi,QWORD PTR [rsp+0x8]
    0x202dca6: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202dcab: mov    rdi,rax
    0x202dcae: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202dcb3: mov    r8d,0xffffffff
    0x202dcb9: mov    rdi,rbx
    0x202dcbc: mov    esi,eax
    0x202dcbe: mov    edx,r12d
    0x202dcc1: mov    ecx,r15d
    0x202dcc4: call   1fafb30 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::FeatureTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::FeatureTypes)@plt>
    0x202dcc9: jmp    202d7f8
    0x202dcce: mov    rdi,QWORD PTR [rsp+0x8]
    0x202dcd3: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202dcd8: mov    rdi,rax
    0x202dcdb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202dce0: mov    r8d,0xffffffff
    0x202dce6: mov    rdi,rbx
    0x202dce9: mov    esi,eax
    0x202dceb: mov    edx,r12d
    0x202dcee: mov    ecx,r15d
    0x202dcf1: call   1ec7ac0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::GreatPersonClassTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::GreatPersonClassTypes)@plt>
    0x202dcf6: jmp    202d7f8
    0x202dcfb: mov    rdi,QWORD PTR [rsp+0x8]
    0x202dd00: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202dd05: mov    rdi,rax
    0x202dd08: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202dd0d: mov    r8d,0xffffffff
    0x202dd13: mov    rdi,rbx
    0x202dd16: mov    esi,eax
    0x202dd18: mov    edx,r12d
    0x202dd1b: mov    ecx,r15d
    0x202dd1e: call   1e36950 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::MinorCivBonusTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::MinorCivBonusTypes)@plt>
    0x202dd23: jmp    202d7f8
    0x202dd28: mov    rdi,QWORD PTR [rsp+0x8]
    0x202dd2d: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202dd32: mov    rdi,rax
    0x202dd35: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202dd3a: mov    r8d,0xffffffff
    0x202dd40: mov    rdi,rbx
    0x202dd43: mov    esi,eax
    0x202dd45: mov    edx,r12d
    0x202dd48: mov    ecx,r15d
    0x202dd4b: call   1ea5f40 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::UnitOperationTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::UnitOperationTypes)@plt>
    0x202dd50: jmp    202d7f8
    0x202dd55: mov    rdi,QWORD PTR [rsp+0x8]
    0x202dd5a: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202dd5f: mov    rdi,rax
    0x202dd62: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202dd67: mov    r8d,0xffffffff
    0x202dd6d: mov    rdi,rbx
    0x202dd70: mov    esi,eax
    0x202dd72: mov    edx,r12d
    0x202dd75: mov    ecx,r15d
    0x202dd78: call   1efa7f0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::PolicyTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::PolicyTypes)@plt>
    0x202dd7d: jmp    202d7f8
    0x202dd82: mov    rdi,QWORD PTR [rsp+0x8]
    0x202dd87: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202dd8c: mov    rdi,rax
    0x202dd8f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202dd94: mov    r8d,0xffffffff
    0x202dd9a: mov    rdi,rbx
    0x202dd9d: mov    esi,eax
    0x202dd9f: mov    edx,r12d
    0x202dda2: mov    ecx,r15d
    0x202dda5: call   1e6b2e0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::YieldTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::YieldTypes)@plt>
    0x202ddaa: jmp    202d7f8
    0x202ddaf: mov    rdi,QWORD PTR [rsp+0x8]
    0x202ddb4: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202ddb9: mov    rdi,rax
    0x202ddbc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202ddc1: mov    r8d,0xffffffff
    0x202ddc7: mov    rdi,rbx
    0x202ddca: mov    esi,eax
    0x202ddcc: mov    edx,r12d
    0x202ddcf: mov    ecx,r15d
    0x202ddd2: call   1e31710 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::UnitPromotionClassTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::UnitPromotionClassTypes)@plt>
    0x202ddd7: jmp    202d7f8
    0x202dddc: mov    rdi,QWORD PTR [rsp+0x50]
    0x202dde1: mov    rsi,rbx
    0x202dde4: call   1fb97a0 <GameCore::AI::CultureAi::BidOnWorldCongressResolution(GameCore::Congress::Manager&)@plt>
    0x202dde9: lea    rdi,[rsp+0x68]
    0x202ddee: call   1ed71a0 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202ddf3: add    rsp,0x168
    0x202ddfa: pop    rbx
    0x202ddfb: pop    r12
    0x202ddfd: pop    r13
    0x202ddff: pop    r14
    0x202de01: pop    r15
    0x202de03: pop    rbp
    0x202de04: ret
    0x202de05: jmp    202de3d
    0x202de07: jmp    202de3d
    0x202de09: jmp    202de3d
    0x202de0b: jmp    202de3d
    0x202de0d: jmp    202de3d
    0x202de0f: jmp    202de3d
    0x202de11: jmp    202de3d
    0x202de13: jmp    202de3d
    0x202de15: jmp    202de3d
    0x202de17: jmp    202de3d
    0x202de19: jmp    202de3d
    0x202de1b: jmp    202de3d
    0x202de1d: jmp    202de3d
    0x202de1f: jmp    202de3d
    0x202de21: mov    rbx,rax
    0x202de24: lea    rdi,[rsp+0x88]
    0x202de2c: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x202de31: jmp    202de40
    0x202de33: jmp    202de3d
    0x202de35: jmp    202de3d
    0x202de37: jmp    202de3d
    0x202de39: jmp    202de3d
    0x202de3b: jmp    202de3d
    0x202de3d: mov    rbx,rax
    0x202de40: lea    rdi,[rsp+0x68]
    0x202de45: call   1ed71a0 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202de4a: mov    rdi,rbx
    0x202de4d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x202d250";
}
// XP2 pending 0x202de80
void GameCore::AI::CultureAi::BidOnWorldCongressResolution(GameCore::Congress::Manager & congress) {
    /* XP2 assembly
    0x202de80: push   rbp
    0x202de81: push   r15
    0x202de83: push   r14
    0x202de85: push   r13
    0x202de87: push   r12
    0x202de89: push   rbx
    0x202de8a: sub    rsp,0x98
    0x202de91: mov    rbx,rsi
    0x202de94: mov    rbp,rdi
    0x202de97: lea    r12,[rbp+0x98]
    0x202de9e: mov    rdi,r12
    0x202dea1: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202dea6: mov    rdi,rax
    0x202dea9: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x202deae: test   al,al
    0x202deb0: jne    202e4ca
    0x202deb6: mov    rdi,r12
    0x202deb9: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202debe: mov    rdi,rax
    0x202dec1: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x202dec6: test   al,al
    0x202dec8: je     202e4ca
    0x202dece: mov    rdi,r12
    0x202ded1: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202ded6: mov    rdi,rax
    0x202ded9: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x202dede: test   al,al
    0x202dee0: je     202e4ca
    0x202dee6: lea    rdi,[rsp+0x80]
    0x202deee: call   1ea01e0 <Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202def3: lea    rdi,[rsp+0x68]
    0x202def8: call   1e98340 <Types::Vector<GameCore::VotingRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202defd: mov    rdi,r12
    0x202df00: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202df05: mov    rdi,rax
    0x202df08: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202df0d: lea    rsi,[rsp+0x80]
    0x202df15: lea    rdx,[rsp+0x68]
    0x202df1a: mov    rdi,rbx
    0x202df1d: mov    ecx,eax
    0x202df1f: call   1f20d50 <GameCore::Congress::Manager::GetDiscussionsToVoteOn(Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::VotingRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::PlayerTypes) const@plt>
    0x202df24: mov    rdi,r12
    0x202df27: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202df2c: mov    rdi,rax
    0x202df2f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202df34: mov    edi,eax
    0x202df36: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x202df3b: mov    rdi,rax
    0x202df3e: call   1f83fa0 <GameCore::Player::Congress::GetDiplomaticFavor() const@plt>
    0x202df43: mov    DWORD PTR [rsp+0x14],eax
    0x202df47: mov    QWORD PTR [rsp+0x50],rbp
    0x202df4c: mov    QWORD PTR [rsp+0x30],rbx
    0x202df51: mov    rdi,r12
    0x202df54: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202df59: mov    rdi,rax
    0x202df5c: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x202df61: lea    rdi,[rsp+0x48]
    0x202df66: mov    rsi,rax
    0x202df69: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x202df6e: lea    rbx,[rsp+0x80]
    0x202df76: mov    rdi,rbx
    0x202df79: call   1f2eb90 <Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202df7e: mov    r14,rax
    0x202df81: mov    rdi,rbx
    0x202df84: call   1f489c0 <Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202df89: mov    QWORD PTR [rsp+0x58],rax
    0x202df8e: cmp    r14,rax
    0x202df91: je     202e4b3
    0x202df97: xor    ebp,ebp
    0x202df99: lea    rbx,[rsp+0x8]
    0x202df9e: lea    r15,[rsp+0x10]
    0x202dfa3: lea    r13,[rsp+0x18]
    0x202dfa8: mov    QWORD PTR [rsp+0x40],r12
    0x202dfad: mov    DWORD PTR [rsp+0x2c],ebp
    0x202dfb1: call   1f7a0b0 <GameCore::Definitions::GetDiscussionDefinitions()@plt>
    0x202dfb6: mov    rbp,rax
    0x202dfb9: mov    rdi,QWORD PTR [r14]
    0x202dfbc: call   1e696f0 <GameCore::Congress::Discussion::GetDiscussionType() const@plt>
    0x202dfc1: mov    rdi,rbp
    0x202dfc4: mov    esi,eax
    0x202dfc6: call   1f5d950 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::Find(unsigned int) const@plt>
    0x202dfcb: mov    rbp,rax
    0x202dfce: xor    esi,esi
    0x202dfd0: mov    rdi,rbx
    0x202dfd3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202dfd8: mov    BYTE PTR [rsp+0x7],0x0
    0x202dfdd: test   rbp,rbp
    0x202dfe0: je     202e04f
    0x202dfe2: mov    rdi,rbp
    0x202dfe5: call   1f109b0 <GameCore::Definition::Discussion::GetEmergencyReference() const@plt>
    0x202dfea: test   rax,rax
    0x202dfed: je     202e04f
    0x202dfef: mov    rdi,rax
    0x202dff2: call   1e90320 <GameCore::Definition::EmergencyAlliance::GetCollectionIndex() const@plt>
    0x202dff7: mov    ebp,eax
    0x202dff9: mov    rdi,r15
    0x202dffc: lea    rsi,[rsp+0x48]
    0x202e001: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x202e006: mov    rdi,r12
    0x202e009: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x202e00e: mov    rbx,rax
    0x202e011: mov    rdi,QWORD PTR [r14]
    0x202e014: call   1e70310 <GameCore::Congress::Policy::GetTarget() const@plt>
    0x202e019: mov    ecx,0x0
    0x202e01e: mov    r8d,0x1e
    0x202e024: mov    rdi,r13
    0x202e027: mov    esi,ebp
    0x202e029: mov    rdx,r15
    0x202e02c: mov    r9,rbx
    0x202e02f: lea    rbp,[rsp+0x7]
    0x202e034: push   rbp
    0x202e035: push   rax
    0x202e036: call   1e08280 <GameCore::AI::ValueManager::Value(GameCore::EmergencyTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool&)@plt>
    0x202e03b: add    rsp,0x10
    0x202e03f: lea    rbx,[rsp+0x8]
    0x202e044: mov    rdi,rbx
    0x202e047: mov    rsi,r13
    0x202e04a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202e04f: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x202e054: mov    ecx,DWORD PTR [rsp+0x14]
    0x202e058: mov    esi,ecx
    0x202e05a: test   ecx,ecx
    0x202e05c: jns    202e060
    0x202e05e: xor    esi,esi
    0x202e060: mov    rdi,rax
    0x202e063: call   1eb5cd0 <GameCore::Rules::Economic::Instance::GetMaxVoteswithFavor(int)@plt>
    0x202e068: mov    r13d,eax
    0x202e06b: test   r13d,r13d
    0x202e06e: jns    202e073
    0x202e070: xor    r13d,r13d
    0x202e073: mov    DWORD PTR [rsp+0x18],r13d
    0x202e078: mov    DWORD PTR [rsp+0x20],0x1
    0x202e080: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x202e085: mov    rbp,rax
    0x202e088: mov    r12,r15
    0x202e08b: lea    r15,[rsp+0x60]
    0x202e090: mov    rdi,r15
    0x202e093: mov    rsi,rbx
    0x202e096: call   1e461b0 <FixedPointT<8u>::Abs() const@plt>
    0x202e09b: mov    rdi,r15
    0x202e09e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x202e0a3: mov    ecx,eax
    0x202e0a5: shr    ecx,0x1f
    0x202e0a8: lea    esi,[rcx+rax*1]
    0x202e0ab: sar    esi,1
    0x202e0ad: mov    rdi,rbp
    0x202e0b0: call   1eb5cd0 <GameCore::Rules::Economic::Instance::GetMaxVoteswithFavor(int)@plt>
    0x202e0b5: mov    ebp,eax
    0x202e0b7: cmp    ebp,r13d
    0x202e0ba: jl     202e0c0
    0x202e0bc: mov    ebp,DWORD PTR [rsp+0x18]
    0x202e0c0: cmp    ebp,0x1
    0x202e0c3: cmovle ebp,DWORD PTR [rsp+0x20]
    0x202e0c8: xor    esi,esi
    0x202e0ca: lea    r15,[rsp+0x20]
    0x202e0cf: mov    rdi,r15
    0x202e0d2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202e0d7: mov    QWORD PTR [rsp+0x38],r14
    0x202e0dc: mov    rdi,rbx
    0x202e0df: mov    rsi,r15
    0x202e0e2: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x202e0e7: mov    r14d,eax
    0x202e0ea: xor    esi,esi
    0x202e0ec: mov    rdi,r15
    0x202e0ef: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202e0f4: mov    rdi,rbx
    0x202e0f7: mov    rsi,r15
    0x202e0fa: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x202e0ff: test   al,al
    0x202e101: mov    r15,rbx
    0x202e104: je     202e13b
    0x202e106: mov    rdi,QWORD PTR [rsp+0x40]
    0x202e10b: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e110: mov    rdi,rax
    0x202e113: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e118: mov    ebx,eax
    0x202e11a: mov    rax,QWORD PTR [rsp+0x38]
    0x202e11f: mov    rdi,QWORD PTR [rax]
    0x202e122: call   1e70310 <GameCore::Congress::Policy::GetTarget() const@plt>
    0x202e127: cmp    ebx,eax
    0x202e129: je     202e136
    0x202e12b: cmp    ebp,0x2
    0x202e12e: mov    eax,0x1
    0x202e133: cmovge ebp,eax
    0x202e136: lea    r15,[rsp+0x8]
    0x202e13b: xor    esi,esi
    0x202e13d: lea    rbx,[rsp+0x20]
    0x202e142: mov    rdi,rbx
    0x202e145: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202e14a: mov    rdi,r15
    0x202e14d: mov    rsi,rbx
    0x202e150: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x202e155: test   al,al
    0x202e157: je     202e1af
    0x202e159: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x202e15e: mov    r15,r12
    0x202e161: mov    esi,0x2
    0x202e166: mov    rdi,rax
    0x202e169: lea    rdx,[rip+0xdd39a7]        # 2e01b17 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x2e7>
    0x202e170: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x202e175: mov    ebp,eax
    0x202e177: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x202e17c: mov    esi,0x3
    0x202e181: mov    rdi,rax
    0x202e184: lea    rdx,[rip+0xdd39b2]        # 2e01b3d <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x30d>
    0x202e18b: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x202e190: movzx  eax,ax
    0x202e193: add    eax,0x1
    0x202e196: cmp    r13d,eax
    0x202e199: jle    202e19e
    0x202e19b: mov    r13d,eax
    0x202e19e: movzx  eax,bp
    0x202e1a1: mov    DWORD PTR [rsp+0x28],eax
    0x202e1a5: mov    ebp,r13d
    0x202e1a8: mov    r14,QWORD PTR [rsp+0x38]
    0x202e1ad: jmp    202e1bf
    0x202e1af: movzx  eax,r14b
    0x202e1b3: mov    DWORD PTR [rsp+0x28],eax
    0x202e1b7: mov    r14,QWORD PTR [rsp+0x38]
    0x202e1bc: mov    r15,r12
    0x202e1bf: mov    r12,QWORD PTR [rsp+0x40]
    0x202e1c4: call   1f7a0b0 <GameCore::Definitions::GetDiscussionDefinitions()@plt>
    0x202e1c9: mov    rbx,rax
    0x202e1cc: lea    r13,[rsp+0x18]
    0x202e1d1: mov    rdi,QWORD PTR [r14]
    0x202e1d4: call   1e696f0 <GameCore::Congress::Discussion::GetDiscussionType() const@plt>
    0x202e1d9: mov    rdi,rbx
    0x202e1dc: mov    esi,eax
    0x202e1de: call   1f5d950 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::Find(unsigned int) const@plt>
    0x202e1e3: test   rax,rax
    0x202e1e6: je     202e200
    0x202e1e8: mov    rdi,rax
    0x202e1eb: call   1ecab70 <GameCore::Definition::Discussion::GetCollectionIndex() const@plt>
    0x202e1f0: mov    r14d,eax
    0x202e1f3: cmp    BYTE PTR [rsp+0x7],0x0
    0x202e1f8: je     202e20e
    0x202e1fa: mov    ebx,DWORD PTR [rsp+0x28]
    0x202e1fe: jmp    202e237
    0x202e200: mov    ebp,DWORD PTR [rsp+0x2c]
    0x202e204: lea    rbx,[rsp+0x8]
    0x202e209: jmp    202e4a4
    0x202e20e: mov    rdi,QWORD PTR [rsp+0x50]
    0x202e213: mov    esi,r14d
    0x202e216: call   1e8e170 <GameCore::AI::CultureAi::IsDiscussionFavored(GameCore::DiscussionTypes) const@plt>
    0x202e21b: mov    ebx,0x1
    0x202e220: test   al,al
    0x202e222: jne    202e237
    0x202e224: mov    rdi,QWORD PTR [rsp+0x50]
    0x202e229: mov    esi,r14d
    0x202e22c: call   1e085e0 <GameCore::AI::CultureAi::IsDiscussionDisfavored(GameCore::DiscussionTypes) const@plt>
    0x202e231: xor    ebx,ebx
    0x202e233: test   al,al
    0x202e235: je     202e1fa
    0x202e237: xor    eax,eax
    0x202e239: test   ebx,ebx
    0x202e23b: setne  al
    0x202e23e: lea    r13d,[rax+rax*1]
    0x202e242: add    r13d,0xffffffff
    0x202e246: imul   r13d,ebp
    0x202e24a: test   r13d,r13d
    0x202e24d: je     202e30c
    0x202e253: call   1f439c0 <GameCore::Definitions::GetVotingBlockerDefinitions()@plt>
    0x202e258: mov    rbp,rax
    0x202e25b: mov    r15,QWORD PTR [rsp+0x38]
    0x202e260: mov    r14d,DWORD PTR [rsp+0x2c]
    0x202e265: movsxd rsi,r14d
    0x202e268: lea    rdi,[rsp+0x68]
    0x202e26d: call   1ee1a40 <Types::Vector<GameCore::VotingRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x202e272: mov    esi,DWORD PTR [rax]
    0x202e274: mov    rdi,rbp
    0x202e277: call   1ee2ee0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>::Find(unsigned int) const@plt>
    0x202e27c: mov    rbp,rax
    0x202e27f: test   rbp,rbp
    0x202e282: je     202e324
    0x202e288: test   ebx,ebx
    0x202e28a: je     202e37e
    0x202e290: mov    rdi,rbp
    0x202e293: call   1ee4590 <GameCore::Definition::VotingBlocker::IsNoUpvote() const@plt>
    0x202e298: test   al,al
    0x202e29a: lea    rbx,[rsp+0x8]
    0x202e29f: je     202e3fa
    0x202e2a5: mov    rdi,rbp
    0x202e2a8: call   1e446c0 <GameCore::Definition::VotingBlocker::IsNoDownvote() const@plt>
    0x202e2ad: test   al,al
    0x202e2af: mov    ebp,r14d
    0x202e2b2: mov    r14,r15
    0x202e2b5: lea    r15,[rsp+0x10]
    0x202e2ba: jne    202e49c
    0x202e2c0: mov    rdi,r12
    0x202e2c3: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e2c8: mov    rdi,rax
    0x202e2cb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e2d0: mov    rdi,QWORD PTR [rsp+0x30]
    0x202e2d5: mov    rdx,QWORD PTR [r14]
    0x202e2d8: mov    ecx,0xffffffff
    0x202e2dd: mov    esi,eax
    0x202e2df: call   1eb7a20 <GameCore::Congress::Manager::SubmitVotes(GameCore::PlayerTypes, GameCore::Congress::Policy const&, int)@plt>
    0x202e2e4: mov    rdi,r12
    0x202e2e7: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e2ec: mov    rdi,rax
    0x202e2ef: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e2f4: mov    edi,eax
    0x202e2f6: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x202e2fb: mov    rdi,rax
    0x202e2fe: call   1f83fa0 <GameCore::Player::Congress::GetDiplomaticFavor() const@plt>
    0x202e303: mov    DWORD PTR [rsp+0x14],eax
    0x202e307: jmp    202e49c
    0x202e30c: mov    r14,QWORD PTR [rsp+0x38]
    0x202e311: mov    ebp,DWORD PTR [rsp+0x2c]
    0x202e315: lea    rbx,[rsp+0x8]
    0x202e31a: lea    r15,[rsp+0x10]
    0x202e31f: jmp    202e49c
    0x202e324: mov    rdi,r12
    0x202e327: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e32c: mov    rdi,rax
    0x202e32f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e334: mov    rdi,QWORD PTR [rsp+0x30]
    0x202e339: lea    rbx,[rsp+0x8]
    0x202e33e: mov    ebp,r14d
    0x202e341: mov    r14,r15
    0x202e344: lea    r15,[rsp+0x10]
    0x202e349: mov    rdx,QWORD PTR [r14]
    0x202e34c: mov    esi,eax
    0x202e34e: mov    ecx,r13d
    0x202e351: call   1eb7a20 <GameCore::Congress::Manager::SubmitVotes(GameCore::PlayerTypes, GameCore::Congress::Policy const&, int)@plt>
    0x202e356: mov    rdi,r12
    0x202e359: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e35e: mov    rdi,rax
    0x202e361: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e366: mov    edi,eax
    0x202e368: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x202e36d: mov    rdi,rax
    0x202e370: call   1f83fa0 <GameCore::Player::Congress::GetDiplomaticFavor() const@plt>
    0x202e375: mov    DWORD PTR [rsp+0x14],eax
    0x202e379: jmp    202e49c
    0x202e37e: mov    rdi,rbp
    0x202e381: call   1e446c0 <GameCore::Definition::VotingBlocker::IsNoDownvote() const@plt>
    0x202e386: test   al,al
    0x202e388: lea    rbx,[rsp+0x8]
    0x202e38d: je     202e44c
    0x202e393: mov    rdi,rbp
    0x202e396: call   1ee4590 <GameCore::Definition::VotingBlocker::IsNoUpvote() const@plt>
    0x202e39b: test   al,al
    0x202e39d: mov    ebp,r14d
    0x202e3a0: mov    r14,r15
    0x202e3a3: lea    r15,[rsp+0x10]
    0x202e3a8: jne    202e49c
    0x202e3ae: mov    rdi,r12
    0x202e3b1: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e3b6: mov    rdi,rax
    0x202e3b9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e3be: mov    rdi,QWORD PTR [rsp+0x30]
    0x202e3c3: mov    rdx,QWORD PTR [r14]
    0x202e3c6: mov    ecx,0x1
    0x202e3cb: mov    esi,eax
    0x202e3cd: call   1eb7a20 <GameCore::Congress::Manager::SubmitVotes(GameCore::PlayerTypes, GameCore::Congress::Policy const&, int)@plt>
    0x202e3d2: mov    rdi,r12
    0x202e3d5: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e3da: mov    rdi,rax
    0x202e3dd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e3e2: mov    edi,eax
    0x202e3e4: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x202e3e9: mov    rdi,rax
    0x202e3ec: call   1f83fa0 <GameCore::Player::Congress::GetDiplomaticFavor() const@plt>
    0x202e3f1: mov    DWORD PTR [rsp+0x14],eax
    0x202e3f5: jmp    202e49c
    0x202e3fa: mov    rdi,r12
    0x202e3fd: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e402: mov    rdi,rax
    0x202e405: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e40a: mov    rdi,QWORD PTR [rsp+0x30]
    0x202e40f: mov    ebp,r14d
    0x202e412: mov    r14,r15
    0x202e415: lea    r15,[rsp+0x10]
    0x202e41a: mov    rdx,QWORD PTR [r14]
    0x202e41d: mov    esi,eax
    0x202e41f: mov    ecx,r13d
    0x202e422: call   1eb7a20 <GameCore::Congress::Manager::SubmitVotes(GameCore::PlayerTypes, GameCore::Congress::Policy const&, int)@plt>
    0x202e427: mov    rdi,r12
    0x202e42a: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e42f: mov    rdi,rax
    0x202e432: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e437: mov    edi,eax
    0x202e439: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x202e43e: mov    rdi,rax
    0x202e441: call   1f83fa0 <GameCore::Player::Congress::GetDiplomaticFavor() const@plt>
    0x202e446: mov    DWORD PTR [rsp+0x14],eax
    0x202e44a: jmp    202e49c
    0x202e44c: mov    rdi,r12
    0x202e44f: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e454: mov    rdi,rax
    0x202e457: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e45c: mov    rdi,QWORD PTR [rsp+0x30]
    0x202e461: mov    ebp,r14d
    0x202e464: mov    r14,r15
    0x202e467: lea    r15,[rsp+0x10]
    0x202e46c: mov    rdx,QWORD PTR [r14]
    0x202e46f: mov    esi,eax
    0x202e471: mov    ecx,r13d
    0x202e474: call   1eb7a20 <GameCore::Congress::Manager::SubmitVotes(GameCore::PlayerTypes, GameCore::Congress::Policy const&, int)@plt>
    0x202e479: mov    rdi,r12
    0x202e47c: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e481: mov    rdi,rax
    0x202e484: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e489: mov    edi,eax
    0x202e48b: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x202e490: mov    rdi,rax
    0x202e493: call   1f83fa0 <GameCore::Player::Congress::GetDiplomaticFavor() const@plt>
    0x202e498: mov    DWORD PTR [rsp+0x14],eax
    0x202e49c: add    ebp,0x1
    0x202e49f: lea    r13,[rsp+0x18]
    0x202e4a4: add    r14,0x8
    0x202e4a8: cmp    QWORD PTR [rsp+0x58],r14
    0x202e4ad: jne    202dfad
    0x202e4b3: lea    rdi,[rsp+0x68]
    0x202e4b8: call   1e4b9e0 <Types::Vector<GameCore::VotingRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202e4bd: lea    rdi,[rsp+0x80]
    0x202e4c5: call   1f0a860 <Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202e4ca: add    rsp,0x98
    0x202e4d1: pop    rbx
    0x202e4d2: pop    r12
    0x202e4d4: pop    r13
    0x202e4d6: pop    r14
    0x202e4d8: pop    r15
    0x202e4da: pop    rbp
    0x202e4db: ret
    0x202e4dc: jmp    202e501
    0x202e4de: mov    rbx,rax
    0x202e4e1: jmp    202e50e
    0x202e4e3: jmp    202e501
    0x202e4e5: jmp    202e501
    0x202e4e7: jmp    202e501
    0x202e4e9: jmp    202e501
    0x202e4eb: jmp    202e501
    0x202e4ed: jmp    202e501
    0x202e4ef: jmp    202e501
    0x202e4f1: jmp    202e501
    0x202e4f3: jmp    202e501
    0x202e4f5: jmp    202e501
    0x202e4f7: jmp    202e501
    0x202e4f9: jmp    202e501
    0x202e4fb: jmp    202e501
    0x202e4fd: jmp    202e501
    0x202e4ff: jmp    202e501
    0x202e501: mov    rbx,rax
    0x202e504: lea    rdi,[rsp+0x68]
    0x202e509: call   1e4b9e0 <Types::Vector<GameCore::VotingRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202e50e: lea    rdi,[rsp+0x80]
    0x202e516: call   1f0a860 <Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202e51b: mov    rdi,rbx
    0x202e51e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x202de80";
}
// XP2 pending 0x202e530
void GameCore::AI::CultureAi::ChooseWorldCongressResolutionOptions(GameCore::Congress::Manager & congress) {
    /* XP2 assembly
    0x202e530: push   rbp
    0x202e531: push   r15
    0x202e533: push   r14
    0x202e535: push   r13
    0x202e537: push   r12
    0x202e539: push   rbx
    0x202e53a: sub    rsp,0x108
    0x202e541: mov    r14,rsi
    0x202e544: mov    r15,rdi
    0x202e547: lea    r12,[r15+0x98]
    0x202e54e: mov    rdi,r12
    0x202e551: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e556: mov    rdi,rax
    0x202e559: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x202e55e: test   al,al
    0x202e560: jne    202ec4e
    0x202e566: mov    rdi,r12
    0x202e569: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e56e: mov    rdi,rax
    0x202e571: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x202e576: test   al,al
    0x202e578: je     202ec4e
    0x202e57e: mov    rdi,r12
    0x202e581: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e586: mov    rdi,rax
    0x202e589: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x202e58e: test   al,al
    0x202e590: je     202ec4e
    0x202e596: lea    rdi,[rsp+0xf0]
    0x202e59e: call   1e61100 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202e5a3: mov    rdi,r12
    0x202e5a6: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e5ab: mov    rdi,rax
    0x202e5ae: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e5b3: lea    rsi,[rsp+0xf0]
    0x202e5bb: mov    rdi,r14
    0x202e5be: mov    edx,eax
    0x202e5c0: call   1edb960 <GameCore::Congress::Manager::GetResolutionsToDecideOn(Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::PlayerTypes) const@plt>
    0x202e5c5: lea    rbp,[rsp+0xf0]
    0x202e5cd: mov    rdi,rbp
    0x202e5d0: call   1f6d6f0 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202e5d5: mov    rbx,rax
    0x202e5d8: mov    rdi,rbp
    0x202e5db: call   1ee5170 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202e5e0: mov    r13,rax
    0x202e5e3: cmp    rbx,r13
    0x202e5e6: je     202ec41
    0x202e5ec: add    r15,0x548
    0x202e5f3: mov    QWORD PTR [rsp+0x8],r15
    0x202e5f8: mov    QWORD PTR [rsp],r13
    0x202e5fc: nop    DWORD PTR [rax+0x0]
    0x202e600: movsxd rsi,DWORD PTR [rbx]
    0x202e603: mov    rdi,r15
    0x202e606: call   1f62840 <Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x202e60b: mov    rdi,rax
    0x202e60e: call   1fab060 <GameCore::AI::ResolutionAnalysis::BestOption() const@plt>
    0x202e613: mov    ebp,eax
    0x202e615: lea    eax,[rbp-0x1]
    0x202e618: cmp    eax,0x1
    0x202e61b: ja     202e7c7
    0x202e621: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x202e626: mov    rdi,rax
    0x202e629: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x202e62e: mov    rdi,rax
    0x202e631: call   1f58e50 <GameCore::AI::GlobalAi::GetCongressSupport() const@plt>
    0x202e636: mov    r13,rax
    0x202e639: lea    rdi,[rsp+0x10]
    0x202e63e: call   1eb9b30 <GameCore::AI::GameModifierAnalysis::GameModifierAnalysis()@plt>
    0x202e643: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x202e648: mov    esi,DWORD PTR [rbx]
    0x202e64a: mov    rdi,rax
    0x202e64d: call   1ef09f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::At(unsigned int) const@plt>
    0x202e652: mov    rdi,rax
    0x202e655: call   1f7edb0 <GameCore::Definition::Resolution::GetAITargetChooserHash() const@plt>
    0x202e65a: mov    r15,r14
    0x202e65d: mov    r14d,eax
    0x202e660: mov    rdi,r12
    0x202e663: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x202e668: mov    rdi,r13
    0x202e66b: mov    esi,r14d
    0x202e66e: mov    r14,r15
    0x202e671: mov    rdx,rax
    0x202e674: mov    ecx,ebp
    0x202e676: lea    r8,[rsp+0x10]
    0x202e67b: call   1e9f360 <GameCore::AI::CongressSupport::FindTarget(unsigned int, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&) const@plt>
    0x202e680: cmp    DWORD PTR [rsp+0x50],0xffffffff
    0x202e685: je     202e6af
    0x202e687: mov    rdi,r12
    0x202e68a: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e68f: mov    rdi,rax
    0x202e692: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e697: mov    edx,DWORD PTR [rbx]
    0x202e699: mov    r8d,DWORD PTR [rsp+0x50]
    0x202e69e: mov    rdi,r14
    0x202e6a1: mov    esi,eax
    0x202e6a3: mov    ecx,ebp
    0x202e6a5: call   1f11db0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::PlayerTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::PlayerTypes)@plt>
    0x202e6aa: jmp    202e78f
    0x202e6af: cmp    DWORD PTR [rsp+0x5c],0xffffffff
    0x202e6b4: je     202e6de
    0x202e6b6: mov    rdi,r12
    0x202e6b9: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e6be: mov    rdi,rax
    0x202e6c1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e6c6: mov    edx,DWORD PTR [rbx]
    0x202e6c8: mov    r8d,DWORD PTR [rsp+0x5c]
    0x202e6cd: mov    rdi,r14
    0x202e6d0: mov    esi,eax
    0x202e6d2: mov    ecx,ebp
    0x202e6d4: call   1e7aab0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::ResourceTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::ResourceTypes)@plt>
    0x202e6d9: jmp    202e78f
    0x202e6de: cmp    DWORD PTR [rsp+0x58],0xffffffff
    0x202e6e3: je     202e70d
    0x202e6e5: mov    rdi,r12
    0x202e6e8: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e6ed: mov    rdi,rax
    0x202e6f0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e6f5: mov    edx,DWORD PTR [rbx]
    0x202e6f7: mov    r8d,DWORD PTR [rsp+0x58]
    0x202e6fc: mov    rdi,r14
    0x202e6ff: mov    esi,eax
    0x202e701: mov    ecx,ebp
    0x202e703: call   1f0e3b0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::ReligionTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::ReligionTypes)@plt>
    0x202e708: jmp    202e78f
    0x202e70d: cmp    DWORD PTR [rsp+0x40],0xffffffff
    0x202e712: je     202e739
    0x202e714: mov    rdi,r12
    0x202e717: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e71c: mov    rdi,rax
    0x202e71f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e724: mov    edx,DWORD PTR [rbx]
    0x202e726: mov    r8d,DWORD PTR [rsp+0x40]
    0x202e72b: mov    rdi,r14
    0x202e72e: mov    esi,eax
    0x202e730: mov    ecx,ebp
    0x202e732: call   1ea02f0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::GreatWorkObjectTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::GreatWorkObjectTypes)@plt>
    0x202e737: jmp    202e78f
    0x202e739: cmp    DWORD PTR [rsp+0x54],0xffffffff
    0x202e73e: je     202e765
    0x202e740: mov    rdi,r12
    0x202e743: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e748: mov    rdi,rax
    0x202e74b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e750: mov    edx,DWORD PTR [rbx]
    0x202e752: mov    r8d,DWORD PTR [rsp+0x54]
    0x202e757: mov    rdi,r14
    0x202e75a: mov    esi,eax
    0x202e75c: mov    ecx,ebp
    0x202e75e: call   1efa7f0 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::PolicyTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::PolicyTypes)@plt>
    0x202e763: jmp    202e78f
    0x202e765: cmp    DWORD PTR [rsp+0x38],0xffffffff
    0x202e76a: je     202e7b4
    0x202e76c: mov    rdi,r12
    0x202e76f: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e774: mov    rdi,rax
    0x202e777: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e77c: mov    edx,DWORD PTR [rbx]
    0x202e77e: mov    r8d,DWORD PTR [rsp+0x38]
    0x202e783: mov    rdi,r14
    0x202e786: mov    esi,eax
    0x202e788: mov    ecx,ebp
    0x202e78a: call   1e16230 <bool GameCore::AI::TryToSubmitChoiceAndOption<GameCore::GovernmentTypes>(GameCore::Congress::Manager&, GameCore::PlayerTypes, GameCore::ResolutionTypes, int, GameCore::GovernmentTypes)@plt>
    0x202e78f: lea    rdi,[rsp+0x10]
    0x202e794: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x202e799: mov    r15,QWORD PTR [rsp+0x8]
    0x202e79e: mov    r13,QWORD PTR [rsp]
    0x202e7a2: add    rbx,0x4
    0x202e7a6: cmp    r13,rbx
    0x202e7a9: jne    202e600
    0x202e7af: jmp    202ec41
    0x202e7b4: lea    rdi,[rsp+0x10]
    0x202e7b9: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x202e7be: mov    r15,QWORD PTR [rsp+0x8]
    0x202e7c3: mov    r13,QWORD PTR [rsp]
    0x202e7c7: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x202e7cc: mov    esi,DWORD PTR [rbx]
    0x202e7ce: mov    rdi,rax
    0x202e7d1: call   1f47b40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::Find(unsigned int) const@plt>
    0x202e7d6: mov    rdi,rax
    0x202e7d9: call   1f3c0e0 <GameCore::Definition::Resolution::GetTargetKindHash() const@plt>
    0x202e7de: cmp    eax,0xdf6d7482
    0x202e7e3: jle    202e849
    0x202e7e5: cmp    eax,0x12739663
    0x202e7ea: jg     202e8b1
    0x202e7f0: cmp    eax,0xff7a3d6e
    0x202e7f5: jg     202e96b
    0x202e7fb: cmp    eax,0xdf6d7483
    0x202e800: je     202ea61
    0x202e806: cmp    eax,0xef09d10b
    0x202e80b: jne    202e7a2
    0x202e80d: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202e812: mov    rbp,rax
    0x202e815: mov    rdi,r12
    0x202e818: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e81d: mov    rdi,rax
    0x202e820: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e825: mov    edx,DWORD PTR [rbx]
    0x202e827: mov    DWORD PTR [rsp+0x10],0x0
    0x202e82f: mov    r8d,0x1
    0x202e835: mov    rdi,rbp
    0x202e838: mov    esi,eax
    0x202e83a: lea    rcx,[rsp+0x10]
    0x202e83f: call   1fb4820 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::ProjectTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::ProjectTypes const&, int)@plt>
    0x202e844: jmp    202e7a2
    0x202e849: cmp    eax,0xa0ac91eb
    0x202e84e: jle    202e90e
    0x202e854: cmp    eax,0xb1ee7843
    0x202e859: jg     202e9bd
    0x202e85f: cmp    eax,0xa0ac91ec
    0x202e864: je     202ea9d
    0x202e86a: cmp    eax,0xa886d6d0
    0x202e86f: jne    202e7a2
    0x202e875: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202e87a: mov    rbp,rax
    0x202e87d: mov    rdi,r12
    0x202e880: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e885: mov    rdi,rax
    0x202e888: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e88d: mov    edx,DWORD PTR [rbx]
    0x202e88f: mov    DWORD PTR [rsp+0x10],0x0
    0x202e897: mov    r8d,0x1
    0x202e89d: mov    rdi,rbp
    0x202e8a0: mov    esi,eax
    0x202e8a2: lea    rcx,[rsp+0x10]
    0x202e8a7: call   1e21d30 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::GovernorTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GovernorTypes const&, int)@plt>
    0x202e8ac: jmp    202e7a2
    0x202e8b1: cmp    eax,0x3fb57bda
    0x202e8b6: jg     202ea0f
    0x202e8bc: cmp    eax,0x12739664
    0x202e8c1: je     202ead9
    0x202e8c7: cmp    eax,0x2999974a
    0x202e8cc: jne    202e7a2
    0x202e8d2: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202e8d7: mov    rbp,rax
    0x202e8da: mov    rdi,r12
    0x202e8dd: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e8e2: mov    rdi,rax
    0x202e8e5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e8ea: mov    edx,DWORD PTR [rbx]
    0x202e8ec: mov    DWORD PTR [rsp+0x10],0x0
    0x202e8f4: mov    r8d,0x1
    0x202e8fa: mov    rdi,rbp
    0x202e8fd: mov    esi,eax
    0x202e8ff: lea    rcx,[rsp+0x10]
    0x202e904: call   1e7dda0 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::ReligionTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::ReligionTypes const&, int)@plt>
    0x202e909: jmp    202e7a2
    0x202e90e: cmp    eax,0x855d97a5
    0x202e913: je     202eb15
    0x202e919: cmp    eax,0x971e421c
    0x202e91e: je     202eb51
    0x202e924: cmp    eax,0x9ecbb9d8
    0x202e929: jne    202e7a2
    0x202e92f: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202e934: mov    rbp,rax
    0x202e937: mov    rdi,r12
    0x202e93a: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e93f: mov    rdi,rax
    0x202e942: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e947: mov    edx,DWORD PTR [rbx]
    0x202e949: mov    DWORD PTR [rsp+0x10],0x0
    0x202e951: mov    r8d,0x1
    0x202e957: mov    rdi,rbp
    0x202e95a: mov    esi,eax
    0x202e95c: lea    rcx,[rsp+0x10]
    0x202e961: call   1eba790 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::GreatWorkObjectTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GreatWorkObjectTypes const&, int)@plt>
    0x202e966: jmp    202e7a2
    0x202e96b: cmp    eax,0xff7a3d6f
    0x202e970: je     202eb8d
    0x202e976: cmp    eax,0x80d3734
    0x202e97b: jne    202e7a2
    0x202e981: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202e986: mov    rbp,rax
    0x202e989: mov    rdi,r12
    0x202e98c: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e991: mov    rdi,rax
    0x202e994: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e999: mov    edx,DWORD PTR [rbx]
    0x202e99b: mov    DWORD PTR [rsp+0x10],0x0
    0x202e9a3: mov    r8d,0x1
    0x202e9a9: mov    rdi,rbp
    0x202e9ac: mov    esi,eax
    0x202e9ae: lea    rcx,[rsp+0x10]
    0x202e9b3: call   1f7a940 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::DistrictTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::DistrictTypes const&, int)@plt>
    0x202e9b8: jmp    202e7a2
    0x202e9bd: cmp    eax,0xb1ee7844
    0x202e9c2: je     202ebc9
    0x202e9c8: cmp    eax,0xd8a30267
    0x202e9cd: jne    202e7a2
    0x202e9d3: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202e9d8: mov    rbp,rax
    0x202e9db: mov    rdi,r12
    0x202e9de: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202e9e3: mov    rdi,rax
    0x202e9e6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202e9eb: mov    edx,DWORD PTR [rbx]
    0x202e9ed: mov    DWORD PTR [rsp+0x10],0x0
    0x202e9f5: mov    r8d,0x1
    0x202e9fb: mov    rdi,rbp
    0x202e9fe: mov    esi,eax
    0x202ea00: lea    rcx,[rsp+0x10]
    0x202ea05: call   1fb73d0 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::BuildingTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::BuildingTypes const&, int)@plt>
    0x202ea0a: jmp    202e7a2
    0x202ea0f: cmp    eax,0x3fb57bdb
    0x202ea14: je     202ec05
    0x202ea1a: cmp    eax,0x5f149060
    0x202ea1f: jne    202e7a2
    0x202ea25: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202ea2a: mov    rbp,rax
    0x202ea2d: mov    rdi,r12
    0x202ea30: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202ea35: mov    rdi,rax
    0x202ea38: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202ea3d: mov    edx,DWORD PTR [rbx]
    0x202ea3f: mov    DWORD PTR [rsp+0x10],0x0
    0x202ea47: mov    r8d,0x1
    0x202ea4d: mov    rdi,rbp
    0x202ea50: mov    esi,eax
    0x202ea52: lea    rcx,[rsp+0x10]
    0x202ea57: call   1e38640 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::GovernmentTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GovernmentTypes const&, int)@plt>
    0x202ea5c: jmp    202e7a2
    0x202ea61: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202ea66: mov    rbp,rax
    0x202ea69: mov    rdi,r12
    0x202ea6c: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202ea71: mov    rdi,rax
    0x202ea74: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202ea79: mov    edx,DWORD PTR [rbx]
    0x202ea7b: mov    DWORD PTR [rsp+0x10],0x0
    0x202ea83: mov    r8d,0x1
    0x202ea89: mov    rdi,rbp
    0x202ea8c: mov    esi,eax
    0x202ea8e: lea    rcx,[rsp+0x10]
    0x202ea93: call   1e46ea0 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::FeatureTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::FeatureTypes const&, int)@plt>
    0x202ea98: jmp    202e7a2
    0x202ea9d: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202eaa2: mov    rbp,rax
    0x202eaa5: mov    rdi,r12
    0x202eaa8: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202eaad: mov    rdi,rax
    0x202eab0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202eab5: mov    edx,DWORD PTR [rbx]
    0x202eab7: mov    DWORD PTR [rsp+0x10],0x0
    0x202eabf: mov    r8d,0x1
    0x202eac5: mov    rdi,rbp
    0x202eac8: mov    esi,eax
    0x202eaca: lea    rcx,[rsp+0x10]
    0x202eacf: call   1e6ec70 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::GreatPersonClassTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GreatPersonClassTypes const&, int)@plt>
    0x202ead4: jmp    202e7a2
    0x202ead9: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202eade: mov    rbp,rax
    0x202eae1: mov    rdi,r12
    0x202eae4: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202eae9: mov    rdi,rax
    0x202eaec: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202eaf1: mov    edx,DWORD PTR [rbx]
    0x202eaf3: mov    DWORD PTR [rsp+0x10],0x0
    0x202eafb: mov    r8d,0x1
    0x202eb01: mov    rdi,rbp
    0x202eb04: mov    esi,eax
    0x202eb06: lea    rcx,[rsp+0x10]
    0x202eb0b: call   1ed7570 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::MinorCivBonusTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::MinorCivBonusTypes const&, int)@plt>
    0x202eb10: jmp    202e7a2
    0x202eb15: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202eb1a: mov    rbp,rax
    0x202eb1d: mov    rdi,r12
    0x202eb20: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202eb25: mov    rdi,rax
    0x202eb28: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202eb2d: mov    edx,DWORD PTR [rbx]
    0x202eb2f: mov    DWORD PTR [rsp+0x10],0x0
    0x202eb37: mov    r8d,0x1
    0x202eb3d: mov    rdi,rbp
    0x202eb40: mov    esi,eax
    0x202eb42: lea    rcx,[rsp+0x10]
    0x202eb47: call   1f460a0 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::ResourceTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::ResourceTypes const&, int)@plt>
    0x202eb4c: jmp    202e7a2
    0x202eb51: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202eb56: mov    rbp,rax
    0x202eb59: mov    rdi,r12
    0x202eb5c: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202eb61: mov    rdi,rax
    0x202eb64: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202eb69: mov    edx,DWORD PTR [rbx]
    0x202eb6b: mov    DWORD PTR [rsp+0x10],0x0
    0x202eb73: mov    r8d,0x1
    0x202eb79: mov    rdi,rbp
    0x202eb7c: mov    esi,eax
    0x202eb7e: lea    rcx,[rsp+0x10]
    0x202eb83: call   1e25060 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::PlayerTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::PlayerTypes const&, int)@plt>
    0x202eb88: jmp    202e7a2
    0x202eb8d: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202eb92: mov    rbp,rax
    0x202eb95: mov    rdi,r12
    0x202eb98: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202eb9d: mov    rdi,rax
    0x202eba0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202eba5: mov    edx,DWORD PTR [rbx]
    0x202eba7: mov    DWORD PTR [rsp+0x10],0x0
    0x202ebaf: mov    r8d,0x1
    0x202ebb5: mov    rdi,rbp
    0x202ebb8: mov    esi,eax
    0x202ebba: lea    rcx,[rsp+0x10]
    0x202ebbf: call   1fa27f0 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::PolicyTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::PolicyTypes const&, int)@plt>
    0x202ebc4: jmp    202e7a2
    0x202ebc9: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202ebce: mov    rbp,rax
    0x202ebd1: mov    rdi,r12
    0x202ebd4: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202ebd9: mov    rdi,rax
    0x202ebdc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202ebe1: mov    edx,DWORD PTR [rbx]
    0x202ebe3: mov    DWORD PTR [rsp+0x10],0x0
    0x202ebeb: mov    r8d,0x1
    0x202ebf1: mov    rdi,rbp
    0x202ebf4: mov    esi,eax
    0x202ebf6: lea    rcx,[rsp+0x10]
    0x202ebfb: call   1e56740 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::YieldTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::YieldTypes const&, int)@plt>
    0x202ec00: jmp    202e7a2
    0x202ec05: call   1e99cd0 <GameCore::Congress::Manager::Edit()@plt>
    0x202ec0a: mov    rbp,rax
    0x202ec0d: mov    rdi,r12
    0x202ec10: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202ec15: mov    rdi,rax
    0x202ec18: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202ec1d: mov    edx,DWORD PTR [rbx]
    0x202ec1f: mov    DWORD PTR [rsp+0x10],0x0
    0x202ec27: mov    r8d,0x1
    0x202ec2d: mov    rdi,rbp
    0x202ec30: mov    esi,eax
    0x202ec32: lea    rcx,[rsp+0x10]
    0x202ec37: call   1faa530 <bool GameCore::Congress::Manager::SubmitResolutionDecisionFromUi<GameCore::UnitPromotionClassTypes>(GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::UnitPromotionClassTypes const&, int)@plt>
    0x202ec3c: jmp    202e7a2
    0x202ec41: lea    rdi,[rsp+0xf0]
    0x202ec49: call   1ed71a0 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202ec4e: add    rsp,0x108
    0x202ec55: pop    rbx
    0x202ec56: pop    r12
    0x202ec58: pop    r13
    0x202ec5a: pop    r14
    0x202ec5c: pop    r15
    0x202ec5e: pop    rbp
    0x202ec5f: ret
    0x202ec60: jmp    202ec86
    0x202ec62: jmp    202ec86
    0x202ec64: jmp    202ec86
    0x202ec66: jmp    202ec86
    0x202ec68: jmp    202ec86
    0x202ec6a: jmp    202ec86
    0x202ec6c: jmp    202ec86
    0x202ec6e: jmp    202ec86
    0x202ec70: jmp    202ec86
    0x202ec72: jmp    202ec86
    0x202ec74: jmp    202ec86
    0x202ec76: jmp    202ec86
    0x202ec78: jmp    202ec86
    0x202ec7a: jmp    202ec86
    0x202ec7c: jmp    202ec86
    0x202ec7e: jmp    202ec86
    0x202ec80: jmp    202ec86
    0x202ec82: jmp    202ec86
    0x202ec84: jmp    202ec86
    0x202ec86: mov    rbx,rax
    0x202ec89: jmp    202ec98
    0x202ec8b: mov    rbx,rax
    0x202ec8e: lea    rdi,[rsp+0x10]
    0x202ec93: call   1ef10a0 <GameCore::AI::GameModifierAnalysis::~GameModifierAnalysis()@plt>
    0x202ec98: lea    rdi,[rsp+0xf0]
    0x202eca0: call   1ed71a0 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202eca5: mov    rdi,rbx
    0x202eca8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x202e530";
}
// XP2 pending 0x210e430
Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::CultureAi::EditFavoredResolutions() {
    /* XP2 assembly
    0x210e430: add    rdi,0x1d0
    0x210e437: jmp    1fad140 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    */
    throw "TODO: reconstruct 0x210e430";
}
// XP2 pending 0x2036970
bool GameCore::AI::CultureAi::IsResolutionFavored(GameCore::ResolutionTypes res) const {
    /* XP2 assembly
    0x2036970: push   rax
    0x2036971: add    rdi,0x1e0
    0x2036978: movsxd rsi,esi
    0x203697b: call   1f83530 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x2036980: cmp    DWORD PTR [rax],0x0
    0x2036983: setg   al
    0x2036986: pop    rcx
    0x2036987: ret
    */
    throw "TODO: reconstruct 0x2036970";
}
// XP2 pending 0x2036990
bool GameCore::AI::CultureAi::IsResolutionDisfavored(GameCore::ResolutionTypes res) const {
    /* XP2 assembly
    0x2036990: push   rax
    0x2036991: add    rdi,0x1e0
    0x2036998: movsxd rsi,esi
    0x203699b: call   1f83530 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x20369a0: mov    eax,DWORD PTR [rax]
    0x20369a2: shr    eax,0x1f
    0x20369a5: pop    rcx
    0x20369a6: ret
    */
    throw "TODO: reconstruct 0x2036990";
}
// XP2 pending 0x210e4c0
Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GameCore::AI::CultureAi::EditFavoredDiscussions() {
    /* XP2 assembly
    0x210e4c0: add    rdi,0x1f8
    0x210e4c7: jmp    1fad140 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    */
    throw "TODO: reconstruct 0x210e4c0";
}
// XP2 pending 0x2038e10
bool GameCore::AI::CultureAi::IsDiscussionFavored(GameCore::DiscussionTypes res) const {
    /* XP2 assembly
    0x2038e10: push   rax
    0x2038e11: add    rdi,0x208
    0x2038e18: movsxd rsi,esi
    0x2038e1b: call   1f83530 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x2038e20: cmp    DWORD PTR [rax],0x0
    0x2038e23: setg   al
    0x2038e26: pop    rcx
    0x2038e27: ret
    */
    throw "TODO: reconstruct 0x2038e10";
}
// XP2 pending 0x2038e30
bool GameCore::AI::CultureAi::IsDiscussionDisfavored(GameCore::DiscussionTypes res) const {
    /* XP2 assembly
    0x2038e30: push   rax
    0x2038e31: add    rdi,0x208
    0x2038e38: movsxd rsi,esi
    0x2038e3b: call   1f83530 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x2038e40: mov    eax,DWORD PTR [rax]
    0x2038e42: shr    eax,0x1f
    0x2038e45: pop    rcx
    0x2038e46: ret
    */
    throw "TODO: reconstruct 0x2038e30";
}
// XP2 pending 0x202ecb0
void GameCore::AI::CultureAi::GetBestCivicsToResearch(uint numCivics, GameCore::FixedPoint minScore, Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> > & civics, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & scores) const {
    /* XP2 assembly
    0x202ecb0: push   rbp
    0x202ecb1: push   r15
    0x202ecb3: push   r14
    0x202ecb5: push   r13
    0x202ecb7: push   r12
    0x202ecb9: push   rbx
    0x202ecba: sub    rsp,0x38
    0x202ecbe: mov    r15,r8
    0x202ecc1: mov    r12,rdx
    0x202ecc4: mov    r14d,esi
    0x202ecc7: mov    rbp,rdi
    0x202ecca: mov    QWORD PTR [rsp+0x28],rcx
    0x202eccf: mov    rdi,rcx
    0x202ecd2: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x202ecd7: mov    rdi,r15
    0x202ecda: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x202ecdf: lea    rdi,[rsp+0x8]
    0x202ece4: mov    rsi,r12
    0x202ece7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x202ecec: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x202ecf1: mov    QWORD PTR [rsp+0x30],rbp
    0x202ecf6: lea    rbp,[rbp+0x4f8]
    0x202ecfd: mov    rdi,rbp
    0x202ed00: call   1e31740 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x202ed05: mov    r13,rax
    0x202ed08: mov    rdi,rbp
    0x202ed0b: call   1e6ae60 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x202ed10: mov    rbx,rax
    0x202ed13: cmp    r13,rbx
    0x202ed16: je     202ef6d
    0x202ed1c: add    QWORD PTR [rsp+0x30],0x98
    0x202ed25: mov    QWORD PTR [rsp+0x18],r12
    0x202ed2a: mov    DWORD PTR [rsp+0x4],r14d
    0x202ed2f: mov    QWORD PTR [rsp+0x10],rbx
    0x202ed34: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x202ed40: mov    rdi,r13
    0x202ed43: call   1f56140 <GameCore::AI::CivicAnalysis::GoalCivic() const@plt>
    0x202ed48: cmp    eax,0xffffffff
    0x202ed4b: je     202ef60
    0x202ed51: mov    rdi,QWORD PTR [rsp+0x30]
    0x202ed56: call   1f00a90 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->() const@plt>
    0x202ed5b: mov    rdi,rax
    0x202ed5e: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x202ed63: mov    rbp,rax
    0x202ed66: mov    rdi,r13
    0x202ed69: call   1f56140 <GameCore::AI::CivicAnalysis::GoalCivic() const@plt>
    0x202ed6e: mov    rdi,rbp
    0x202ed71: mov    esi,eax
    0x202ed73: call   1e04830 <GameCore::Player::Culture::CanProgress(GameCore::CivicTypes) const@plt>
    0x202ed78: test   al,al
    0x202ed7a: je     202ef60
    0x202ed80: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x202ed85: mov    rbp,rax
    0x202ed88: mov    rdi,r13
    0x202ed8b: call   1f56140 <GameCore::AI::CivicAnalysis::GoalCivic() const@plt>
    0x202ed90: mov    rdi,rbp
    0x202ed93: mov    esi,eax
    0x202ed95: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x202ed9a: mov    rdi,rax
    0x202ed9d: call   1f45e00 <GameCore::Definition::Civic::GetTypeHash() const@plt>
    0x202eda2: mov    DWORD PTR [rsp+0xc],eax
    0x202eda6: mov    rbp,rsp
    0x202eda9: mov    rdi,rbp
    0x202edac: mov    rsi,r13
    0x202edaf: call   1eafeb0 <GameCore::AI::CivicAnalysis::Value() const@plt>
    0x202edb4: mov    rdi,rbp
    0x202edb7: mov    rsi,r12
    0x202edba: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x202edbf: test   al,al
    0x202edc1: lea    rbp,[rsp+0x8]
    0x202edc6: jne    202ef6d
    0x202edcc: mov    rdi,r15
    0x202edcf: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202edd4: cmp    eax,r14d
    0x202edd7: jb     202edec
    0x202edd9: mov    rdi,rsp
    0x202eddc: mov    rsi,rbp
    0x202eddf: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x202ede4: test   al,al
    0x202ede6: jne    202ef6d
    0x202edec: mov    rdi,r15
    0x202edef: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202edf4: cmp    eax,r14d
    0x202edf7: jae    202ee5f
    0x202edf9: mov    rbx,r12
    0x202edfc: mov    rdi,r15
    0x202edff: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202ee04: mov    r12,rsp
    0x202ee07: mov    rsi,r12
    0x202ee0a: test   eax,eax
    0x202ee0c: je     202ee22
    0x202ee0e: mov    rdi,r12
    0x202ee11: mov    rsi,rbp
    0x202ee14: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x202ee19: test   al,al
    0x202ee1b: mov    rsi,rbp
    0x202ee1e: cmovne rsi,r12
    0x202ee22: mov    rdi,rbp
    0x202ee25: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202ee2a: mov    rdi,QWORD PTR [rsp+0x28]
    0x202ee2f: lea    rsi,[rsp+0xc]
    0x202ee34: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x202ee39: mov    rdi,r12
    0x202ee3c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x202ee41: mov    DWORD PTR [rsp+0x24],eax
    0x202ee45: mov    rdi,r15
    0x202ee48: lea    rsi,[rsp+0x24]
    0x202ee4d: call   1e4e1f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int&&)@plt>
    0x202ee52: mov    r12,rbx
    0x202ee55: mov    rbx,QWORD PTR [rsp+0x10]
    0x202ee5a: jmp    202ef60
    0x202ee5f: mov    rdi,r15
    0x202ee62: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202ee67: mov    r12,rax
    0x202ee6a: mov    rdi,r15
    0x202ee6d: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202ee72: cmp    r12,rax
    0x202ee75: je     202eeac
    0x202ee77: mov    rcx,r12
    0x202ee7a: add    rcx,0x4
    0x202ee7e: cmp    rcx,rax
    0x202ee81: je     202eeac
    0x202ee83: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x202ee90: mov    edx,DWORD PTR [rcx]
    0x202ee92: mov    rbx,rcx
    0x202ee95: cmp    edx,DWORD PTR [r12]
    0x202ee99: jl     202ee9e
    0x202ee9b: mov    rbx,r12
    0x202ee9e: add    rcx,0x4
    0x202eea2: mov    r12,rbx
    0x202eea5: cmp    rax,rcx
    0x202eea8: jne    202ee90
    0x202eeaa: jmp    202eeaf
    0x202eeac: mov    rbx,r12
    0x202eeaf: mov    rdi,r15
    0x202eeb2: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202eeb7: sub    rbx,rax
    0x202eeba: mov    r12d,DWORD PTR [rsp+0xc]
    0x202eebf: shr    rbx,0x2
    0x202eec3: movsxd rbp,ebx
    0x202eec6: mov    rdi,QWORD PTR [rsp+0x28]
    0x202eecb: mov    rsi,rbp
    0x202eece: call   1f2b4b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x202eed3: mov    DWORD PTR [rax],r12d
    0x202eed6: mov    rdi,rsp
    0x202eed9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x202eede: mov    ebx,eax
    0x202eee0: mov    rdi,r15
    0x202eee3: mov    rsi,rbp
    0x202eee6: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x202eeeb: mov    DWORD PTR [rax],ebx
    0x202eeed: mov    rdi,r15
    0x202eef0: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202eef5: mov    rbp,rax
    0x202eef8: mov    rdi,r15
    0x202eefb: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202ef00: cmp    rbp,rax
    0x202ef03: je     202ef3b
    0x202ef05: mov    rcx,rbp
    0x202ef08: add    rcx,0x4
    0x202ef0c: cmp    rcx,rax
    0x202ef0f: je     202ef3b
    0x202ef11: mov    r12,QWORD PTR [rsp+0x18]
    0x202ef16: mov    r14d,DWORD PTR [rsp+0x4]
    0x202ef1b: mov    rbx,QWORD PTR [rsp+0x10]
    0x202ef20: mov    esi,DWORD PTR [rcx]
    0x202ef22: mov    rdx,rcx
    0x202ef25: cmp    esi,DWORD PTR [rbp+0x0]
    0x202ef28: jl     202ef2d
    0x202ef2a: mov    rdx,rbp
    0x202ef2d: add    rcx,0x4
    0x202ef31: mov    rbp,rdx
    0x202ef34: cmp    rax,rcx
    0x202ef37: jne    202ef20
    0x202ef39: jmp    202ef4d
    0x202ef3b: mov    rdx,rbp
    0x202ef3e: mov    r12,QWORD PTR [rsp+0x18]
    0x202ef43: mov    r14d,DWORD PTR [rsp+0x4]
    0x202ef48: mov    rbx,QWORD PTR [rsp+0x10]
    0x202ef4d: mov    esi,DWORD PTR [rdx]
    0x202ef4f: lea    rdi,[rsp+0x8]
    0x202ef54: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x202ef59: nop    DWORD PTR [rax+0x0]
    0x202ef60: add    r13,0x50
    0x202ef64: cmp    r13,rbx
    0x202ef67: jne    202ed40
    0x202ef6d: add    rsp,0x38
    0x202ef71: pop    rbx
    0x202ef72: pop    r12
    0x202ef74: pop    r13
    0x202ef76: pop    r14
    0x202ef78: pop    r15
    0x202ef7a: pop    rbp
    0x202ef7b: ret
    */
    throw "TODO: reconstruct 0x202ecb0";
}
// XP2 pending 0x20292f0
void GameCore::AI::CultureAi::InitArchive() {
    /* XP2 assembly
    0x20292f0: push   r14
    0x20292f2: push   rbx
    0x20292f3: push   rax
    0x20292f4: mov    r14,rdi
    0x20292f7: lea    rbx,[r14+0x98]
    0x20292fe: mov    rdi,rbx
    0x2029301: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2029306: mov    rdi,rax
    0x2029309: call   1f76070 <GameCore::Player::Instance::IsParticipant() const@plt>
    0x202930e: test   al,al
    0x2029310: je     2029346
    0x2029312: mov    rdi,rbx
    0x2029315: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202931a: mov    rdi,rax
    0x202931d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2029322: mov    rbx,rsp
    0x2029325: xor    edx,edx
    0x2029327: mov    ecx,0x2f
    0x202932c: mov    rdi,rbx
    0x202932f: mov    esi,eax
    0x2029331: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2029336: mov    rdi,rbx
    0x2029339: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x202933e: mov    rdi,r14
    0x2029341: mov    rsi,rax
    0x2029344: jmp    202934e
    0x2029346: mov    esi,0xffffffff
    0x202934b: mov    rdi,r14
    0x202934e: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x2029353: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2029358: mov    rbx,QWORD PTR [rax]
    0x202935b: lea    rdx,[rip+0xdd8986]        # 2e01ce8 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x4b8>
    0x2029362: lea    r8,[rip+0xdd87fb]        # 2e01b64 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x334>
    0x2029369: mov    esi,0xbbf4c665
    0x202936e: xor    ecx,ecx
    0x2029370: mov    rdi,rax
    0x2029373: call   QWORD PTR [rbx+0x40]
    0x2029376: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x202937b: mov    rbx,rax
    0x202937e: mov    rax,QWORD PTR [rbx]
    0x2029381: mov    r14,QWORD PTR [rax+0x28]
    0x2029385: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x202938a: mov    rcx,QWORD PTR [rax]
    0x202938d: mov    esi,0x10b39140
    0x2029392: mov    rdi,rax
    0x2029395: call   QWORD PTR [rcx+0x20]
    0x2029398: movzx  edx,al
    0x202939b: mov    esi,0xbbf4c665
    0x20293a0: mov    rdi,rbx
    0x20293a3: call   r14
    0x20293a6: add    rsp,0x8
    0x20293aa: pop    rbx
    0x20293ab: pop    r14
    0x20293ad: ret
    */
    throw "TODO: reconstruct 0x20292f0";
}
// XP2 pending 0x20293b0
void GameCore::AI::CultureAi::InitializeLists() {
    /* XP2 assembly
    0x20293b0: push   rbp
    0x20293b1: push   r15
    0x20293b3: push   r14
    0x20293b5: push   r13
    0x20293b7: push   r12
    0x20293b9: push   rbx
    0x20293ba: sub    rsp,0x2d8
    0x20293c1: mov    r14,rdi
    0x20293c4: lea    r12,[r14+0x98]
    0x20293cb: mov    rdi,r12
    0x20293ce: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x20293d3: mov    rdi,rax
    0x20293d6: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x20293db: lea    rbx,[rax+0x1f8]
    0x20293e2: mov    rdx,QWORD PTR [rip+0x1ae9c1f]        # 3b13008 <GameCore::AI::CultureAi::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x1ae4088>
    0x20293e9: lea    rbp,[rsp+0x2a0]
    0x20293f1: xor    ecx,ecx
    0x20293f3: mov    rdi,rbp
    0x20293f6: mov    rsi,r14
    0x20293f9: call   1e90c70 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::CultureAi, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::CultureAi*, void (GameCore::AI::CultureAi::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x20293fe: lea    rdi,[rsp+0x10]
    0x2029403: mov    rsi,rbx
    0x2029406: mov    rdx,rbp
    0x2029409: call   1e24950 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>)@plt>
    0x202940e: lea    rdi,[r14+0xa0]
    0x2029415: lea    rsi,[rsp+0x10]
    0x202941a: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x202941f: lea    rdi,[rsp+0x10]
    0x2029424: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2029429: lea    rdi,[rsp+0x2a0]
    0x2029431: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x2029436: mov    rdi,r12
    0x2029439: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202943e: mov    rdi,rax
    0x2029441: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2029446: lea    rbx,[rax+0x1e0]
    0x202944d: lea    rbp,[rsp+0x270]
    0x2029455: mov    rdi,rbp
    0x2029458: mov    rsi,r14
    0x202945b: call   2030080 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function<GameCore::AI::CultureAi::InitializeLists()::$_10, void>(GameCore::AI::CultureAi::InitializeLists()::$_10)>
    0x2029460: lea    rdi,[rsp+0x10]
    0x2029465: mov    rsi,rbx
    0x2029468: mov    rdx,rbp
    0x202946b: call   1e488c0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>)@plt>
    0x2029470: lea    rdi,[r14+0xb0]
    0x2029477: lea    rsi,[rsp+0x10]
    0x202947c: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2029481: lea    rdi,[rsp+0x10]
    0x2029486: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202948b: lea    rdi,[rsp+0x270]
    0x2029493: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2029498: mov    rdi,r12
    0x202949b: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x20294a0: mov    rdi,rax
    0x20294a3: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x20294a8: mov    rbx,rax
    0x20294ab: lea    rbp,[rsp+0x240]
    0x20294b3: mov    rdi,rbp
    0x20294b6: mov    rsi,r14
    0x20294b9: call   20300a0 <std::__1::function<void (GameCore::CivicTypes)>::function<GameCore::AI::CultureAi::InitializeLists()::$_11, void>(GameCore::AI::CultureAi::InitializeLists()::$_11)>
    0x20294be: lea    rdi,[rsp+0x10]
    0x20294c3: mov    rsi,rbx
    0x20294c6: mov    rdx,rbp
    0x20294c9: call   1e3cd40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::CivicTypes)>)@plt>
    0x20294ce: lea    rdi,[r14+0xd0]
    0x20294d5: lea    rsi,[rsp+0x10]
    0x20294da: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20294df: lea    rdi,[rsp+0x10]
    0x20294e4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20294e9: lea    rdi,[rsp+0x240]
    0x20294f1: call   1eb9290 <std::__1::function<void (GameCore::CivicTypes)>::~function()@plt>
    0x20294f6: mov    rdi,r12
    0x20294f9: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x20294fe: mov    rdi,rax
    0x2029501: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2029506: lea    rbx,[rax+0x198]
    0x202950d: mov    rdx,QWORD PTR [rip+0x1addbe4]        # 3b070f8 <GameCore::AI::CultureAi::PurchaseAndSlotPolicies(GameCore::CivicTypes)+0x1ad7038>
    0x2029514: lea    rbp,[rsp+0x210]
    0x202951c: xor    ecx,ecx
    0x202951e: mov    rdi,rbp
    0x2029521: mov    rsi,r14
    0x2029524: call   1f4f910 <std::__1::function<void (GameCore::CivicTypes)> GameCore::Message::Slot<GameCore::AI::CultureAi, void, GameCore::CivicTypes>(GameCore::AI::CultureAi*, void (GameCore::AI::CultureAi::*)(GameCore::CivicTypes))@plt>
    0x2029529: lea    rdi,[rsp+0x10]
    0x202952e: mov    rsi,rbx
    0x2029531: mov    rdx,rbp
    0x2029534: call   1e3cd40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::CivicTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::CivicTypes)>)@plt>
    0x2029539: lea    rdi,[r14+0xe0]
    0x2029540: lea    rsi,[rsp+0x10]
    0x2029545: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x202954a: lea    rdi,[rsp+0x10]
    0x202954f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2029554: lea    rdi,[rsp+0x210]
    0x202955c: call   1eb9290 <std::__1::function<void (GameCore::CivicTypes)>::~function()@plt>
    0x2029561: mov    rdi,r12
    0x2029564: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2029569: mov    rdi,rax
    0x202956c: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2029571: lea    rbx,[rax+0x270]
    0x2029578: mov    rdx,QWORD PTR [rip+0x1adc8f9]        # 3b05e78 <GameCore::AI::CultureAi::ReceiveContract(GameCore::AI::Control::Handle&)+0x1ad56b8>
    0x202957f: lea    rbp,[rsp+0x1e0]
    0x2029587: xor    ecx,ecx
    0x2029589: mov    rdi,rbp
    0x202958c: mov    rsi,r14
    0x202958f: call   1f07410 <std::__1::function<bool (GameCore::AI::Control::Handle&)> GameCore::Message::Slot<GameCore::AI::CultureAi, bool, GameCore::AI::Control::Handle&>(GameCore::AI::CultureAi*, bool (GameCore::AI::CultureAi::*)(GameCore::AI::Control::Handle&))@plt>
    0x2029594: lea    rdi,[rsp+0x10]
    0x2029599: mov    rsi,rbx
    0x202959c: mov    rdx,rbp
    0x202959f: call   1e33b80 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle&), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::Handle&)>)@plt>
    0x20295a4: lea    rdi,[r14+0xf0]
    0x20295ab: lea    rsi,[rsp+0x10]
    0x20295b0: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20295b5: lea    rdi,[rsp+0x10]
    0x20295ba: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20295bf: lea    rdi,[rsp+0x1e0]
    0x20295c7: call   1f332e0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::~function()@plt>
    0x20295cc: mov    rdi,r12
    0x20295cf: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x20295d4: mov    rdi,rax
    0x20295d7: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x20295dc: mov    rdi,r12
    0x20295df: test   al,al
    0x20295e1: je     202963f
    0x20295e3: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x20295e8: mov    rdi,rax
    0x20295eb: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x20295f0: lea    rbx,[rax+0x258]
    0x20295f7: lea    rbp,[rsp+0x180]
    0x20295ff: mov    rdi,rbp
    0x2029602: mov    rsi,r14
    0x2029605: call   2030dd0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::function<GameCore::AI::CultureAi::InitializeLists()::$_12, void>(GameCore::AI::CultureAi::InitializeLists()::$_12)>
    0x202960a: lea    rdi,[rsp+0x10]
    0x202960f: mov    rsi,rbx
    0x2029612: mov    rdx,rbp
    0x2029615: call   1e1e000 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Subscribe(std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>)@plt>
    0x202961a: lea    rdi,[r14+0xc0]
    0x2029621: lea    rsi,[rsp+0x10]
    0x2029626: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x202962b: lea    rdi,[rsp+0x10]
    0x2029630: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2029635: lea    rdi,[rsp+0x180]
    0x202963d: jmp    20296a2
    0x202963f: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2029644: mov    rdi,rax
    0x2029647: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x202964c: lea    rbx,[rax+0x258]
    0x2029653: mov    rdx,QWORD PTR [rip+0x1aef516]        # 3b18b70 <GameCore::AI::CultureAi::DoOffTurn(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)+0x1ae8360>
    0x202965a: lea    rbp,[rsp+0x1b0]
    0x2029662: xor    ecx,ecx
    0x2029664: mov    rdi,rbp
    0x2029667: mov    rsi,r14
    0x202966a: call   1f14280 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)> GameCore::Message::Slot<GameCore::AI::CultureAi, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CultureAi*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CultureAi::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))@plt>
    0x202966f: lea    rdi,[rsp+0x10]
    0x2029674: mov    rsi,rbx
    0x2029677: mov    rdx,rbp
    0x202967a: call   1e1e000 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Subscribe(std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>)@plt>
    0x202967f: lea    rdi,[r14+0xc0]
    0x2029686: lea    rsi,[rsp+0x10]
    0x202968b: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2029690: lea    rdi,[rsp+0x10]
    0x2029695: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202969a: lea    rdi,[rsp+0x1b0]
    0x20296a2: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x20296a7: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x20296ac: mov    rdi,rax
    0x20296af: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x20296b4: lea    rbx,[rax+0xb40]
    0x20296bb: mov    rdx,QWORD PTR [rip+0x1aef2e6]        # 3b189a8 <GameCore::AI::CultureAi::VoteForWorldCongressResolution(GameCore::Congress::Manager&)+0x1aeb758>
    0x20296c2: lea    rbp,[rsp+0x150]
    0x20296ca: xor    ecx,ecx
    0x20296cc: mov    rdi,rbp
    0x20296cf: mov    rsi,r14
    0x20296d2: call   1e4c780 <std::__1::function<void (GameCore::Congress::Manager&)> GameCore::Message::Slot<GameCore::AI::CultureAi, void, GameCore::Congress::Manager&>(GameCore::AI::CultureAi*, void (GameCore::AI::CultureAi::*)(GameCore::Congress::Manager&))@plt>
    0x20296d7: lea    rdi,[rsp+0x10]
    0x20296dc: mov    rsi,rbx
    0x20296df: mov    rdx,rbp
    0x20296e2: call   1f507b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager&), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Congress::Manager&)>)@plt>
    0x20296e7: lea    rdi,[r14+0x100]
    0x20296ee: lea    rsi,[rsp+0x10]
    0x20296f3: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20296f8: lea    rdi,[rsp+0x10]
    0x20296fd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2029702: lea    rdi,[rsp+0x150]
    0x202970a: call   1e3f4d0 <std::__1::function<void (GameCore::Congress::Manager&)>::~function()@plt>
    0x202970f: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2029714: mov    rdi,rax
    0x2029717: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x202971c: lea    rbx,[rax+0xb58]
    0x2029723: mov    rdx,QWORD PTR [rip+0x1af859e]        # 3b21cc8 <GameCore::AI::CultureAi::BidOnWorldCongressResolution(GameCore::Congress::Manager&)+0x1af3e48>
    0x202972a: lea    rbp,[rsp+0x120]
    0x2029732: xor    ecx,ecx
    0x2029734: mov    rdi,rbp
    0x2029737: mov    rsi,r14
    0x202973a: call   1e4c780 <std::__1::function<void (GameCore::Congress::Manager&)> GameCore::Message::Slot<GameCore::AI::CultureAi, void, GameCore::Congress::Manager&>(GameCore::AI::CultureAi*, void (GameCore::AI::CultureAi::*)(GameCore::Congress::Manager&))@plt>
    0x202973f: lea    rdi,[rsp+0x10]
    0x2029744: mov    rsi,rbx
    0x2029747: mov    rdx,rbp
    0x202974a: call   1f507b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager&), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Congress::Manager&)>)@plt>
    0x202974f: lea    rdi,[r14+0x110]
    0x2029756: lea    rsi,[rsp+0x10]
    0x202975b: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2029760: lea    rdi,[rsp+0x10]
    0x2029765: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202976a: lea    rdi,[rsp+0x120]
    0x2029772: call   1e3f4d0 <std::__1::function<void (GameCore::Congress::Manager&)>::~function()@plt>
    0x2029777: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x202977c: mov    rdi,rax
    0x202977f: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2029784: lea    rbx,[rax+0xb70]
    0x202978b: mov    rdx,QWORD PTR [rip+0x1af5016]        # 3b1e7a8 <GameCore::AI::CultureAi::ChooseWorldCongressResolutionOptions(GameCore::Congress::Manager&)+0x1af0278>
    0x2029792: lea    rbp,[rsp+0xf0]
    0x202979a: xor    ecx,ecx
    0x202979c: mov    rdi,rbp
    0x202979f: mov    rsi,r14
    0x20297a2: call   1e4c780 <std::__1::function<void (GameCore::Congress::Manager&)> GameCore::Message::Slot<GameCore::AI::CultureAi, void, GameCore::Congress::Manager&>(GameCore::AI::CultureAi*, void (GameCore::AI::CultureAi::*)(GameCore::Congress::Manager&))@plt>
    0x20297a7: lea    rdi,[rsp+0x10]
    0x20297ac: mov    rsi,rbx
    0x20297af: mov    rdx,rbp
    0x20297b2: call   1f507b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Congress::Manager&), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::Congress::Manager&)>)@plt>
    0x20297b7: lea    rdi,[r14+0x120]
    0x20297be: lea    rsi,[rsp+0x10]
    0x20297c3: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x20297c8: lea    rdi,[rsp+0x10]
    0x20297cd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20297d2: lea    rdi,[rsp+0xf0]
    0x20297da: call   1e3f4d0 <std::__1::function<void (GameCore::Congress::Manager&)>::~function()@plt>
    0x20297df: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x20297e4: mov    rdi,rax
    0x20297e7: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x20297ec: lea    rbx,[rax+0xab0]
    0x20297f3: mov    rdx,QWORD PTR [rip+0x1ae759e]        # 3b10d98 <GameCore::AI::CultureAi::OnEmergencyStarts(GameCore::PlayerTypes, GameCore::EmergencyTypes, int)+0x1adffa8>
    0x20297fa: lea    rbp,[rsp+0xc0]
    0x2029802: xor    ecx,ecx
    0x2029804: mov    rdi,rbp
    0x2029807: mov    rsi,r14
    0x202980a: call   1f0b920 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> GameCore::Message::Slot<GameCore::AI::CultureAi, void, GameCore::PlayerTypes, GameCore::EmergencyTypes, int>(GameCore::AI::CultureAi*, void (GameCore::AI::CultureAi::*)(GameCore::PlayerTypes, GameCore::EmergencyTypes, int))@plt>
    0x202980f: lea    rdi,[rsp+0x10]
    0x2029814: mov    rsi,rbx
    0x2029817: mov    rdx,rbp
    0x202981a: call   1ec5740 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>)@plt>
    0x202981f: lea    rdi,[r14+0x130]
    0x2029826: lea    rsi,[rsp+0x10]
    0x202982b: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2029830: lea    rdi,[rsp+0x10]
    0x2029835: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202983a: lea    rdi,[rsp+0xc0]
    0x2029842: call   1e62920 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::~function()@plt>
    0x2029847: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x202984c: mov    rdi,rax
    0x202984f: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2029854: lea    rbx,[rax+0xac8]
    0x202985b: mov    rdx,QWORD PTR [rip+0x1adfeb6]        # 3b09718 <GameCore::AI::CultureAi::OnEmergencyEnds(GameCore::PlayerTypes, GameCore::EmergencyTypes, int)+0x1ad87c8>
    0x2029862: lea    rbp,[rsp+0x90]
    0x202986a: xor    ecx,ecx
    0x202986c: mov    rdi,rbp
    0x202986f: mov    rsi,r14
    0x2029872: call   1f0b920 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> GameCore::Message::Slot<GameCore::AI::CultureAi, void, GameCore::PlayerTypes, GameCore::EmergencyTypes, int>(GameCore::AI::CultureAi*, void (GameCore::AI::CultureAi::*)(GameCore::PlayerTypes, GameCore::EmergencyTypes, int))@plt>
    0x2029877: lea    rdi,[rsp+0x10]
    0x202987c: mov    rsi,rbx
    0x202987f: mov    rdx,rbp
    0x2029882: call   1ec5740 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>)@plt>
    0x2029887: lea    rdi,[r14+0x140]
    0x202988e: lea    rsi,[rsp+0x10]
    0x2029893: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2029898: lea    rdi,[rsp+0x10]
    0x202989d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x20298a2: lea    rdi,[rsp+0x90]
    0x20298aa: call   1e62920 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::~function()@plt>
    0x20298af: lea    rdi,[r14+0x248]
    0x20298b6: call   1ecab30 <FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::CultureAi>::edit()@plt>
    0x20298bb: mov    rbx,rax
    0x20298be: mov    rdi,r12
    0x20298c1: call   1e2ed00 <GameCore::ParentPtr<GameCore::Player::Instance>::edit()@plt>
    0x20298c6: mov    edx,0x3
    0x20298cb: mov    rdi,rbx
    0x20298ce: mov    rsi,rax
    0x20298d1: call   1ede0a0 <GameCore::AI::BoostManager::Initialize(GameCore::Player::Instance*, unsigned int)@plt>
    0x20298d6: lea    rdi,[r14+0x298]
    0x20298dd: call   1f3d980 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x20298e2: mov    rbx,rax
    0x20298e5: call   1e3cf10 <GameCore::Definitions::GetPseudoYieldDefinitions()@plt>
    0x20298ea: mov    rdi,rax
    0x20298ed: call   1f47810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::GetCount() const@plt>
    0x20298f2: mov    ebp,eax
    0x20298f4: lea    r15,[rsp+0x10]
    0x20298f9: xor    esi,esi
    0x20298fb: mov    rdi,r15
    0x20298fe: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2029903: mov    rdi,rbx
    0x2029906: mov    esi,ebp
    0x2029908: mov    rdx,r15
    0x202990b: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2029910: lea    rdi,[r14+0x2c0]
    0x2029917: call   1f3d980 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202991c: mov    rbx,rax
    0x202991f: call   1e3cf10 <GameCore::Definitions::GetPseudoYieldDefinitions()@plt>
    0x2029924: mov    rdi,rax
    0x2029927: call   1f47810 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PseudoYield>::GetCount() const@plt>
    0x202992c: mov    ebp,eax
    0x202992e: lea    r15,[rsp+0x10]
    0x2029933: xor    esi,esi
    0x2029935: mov    rdi,r15
    0x2029938: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202993d: mov    rdi,rbx
    0x2029940: mov    esi,ebp
    0x2029942: mov    rdx,r15
    0x2029945: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x202994a: lea    rdi,[r14+0x2e8]
    0x2029951: call   1f3d980 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x2029956: mov    rbx,rax
    0x2029959: call   1e74ef0 <GameCore::Definitions::GetGovernmentSlotDefinitions()@plt>
    0x202995e: mov    rdi,rax
    0x2029961: call   1e3e3a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::GetCount() const@plt>
    0x2029966: mov    ebp,eax
    0x2029968: lea    r15,[rsp+0x10]
    0x202996d: xor    esi,esi
    0x202996f: mov    rdi,r15
    0x2029972: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2029977: mov    rdi,rbx
    0x202997a: mov    esi,ebp
    0x202997c: mov    rdx,r15
    0x202997f: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2029984: lea    rdi,[r14+0x4e8]
    0x202998b: mov    QWORD PTR [rsp+0x88],rdi
    0x2029993: call   1f60150 <FAutoVariable<Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x2029998: mov    rbx,rax
    0x202999b: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x20299a0: mov    rdi,rax
    0x20299a3: call   1f1c6d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::GetCount() const@plt>
    0x20299a8: mov    ebp,eax
    0x20299aa: lea    r15,[rsp+0x10]
    0x20299af: mov    rdi,r15
    0x20299b2: call   1f112d0 <GameCore::AI::CivicAnalysis::CivicAnalysis()@plt>
    0x20299b7: mov    rdi,rbx
    0x20299ba: mov    esi,ebp
    0x20299bc: mov    rdx,r15
    0x20299bf: call   1f305c0 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, GameCore::AI::CivicAnalysis const&)@plt>
    0x20299c4: lea    rdi,[rsp+0x10]
    0x20299c9: call   1fa4580 <GameCore::AI::CivicAnalysis::~CivicAnalysis()@plt>
    0x20299ce: lea    rdi,[r14+0x510]
    0x20299d5: mov    QWORD PTR [rsp+0x80],rdi
    0x20299dd: call   1f81430 <FAutoVariable<Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x20299e2: mov    rbx,rax
    0x20299e5: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x20299ea: mov    rdi,rax
    0x20299ed: call   1e16a70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::GetCount() const@plt>
    0x20299f2: mov    ebp,eax
    0x20299f4: lea    r15,[rsp+0x10]
    0x20299f9: mov    rdi,r15
    0x20299fc: call   1e07250 <GameCore::AI::PolicyAnalysis::PolicyAnalysis()@plt>
    0x2029a01: mov    rdi,rbx
    0x2029a04: mov    esi,ebp
    0x2029a06: mov    rdx,r15
    0x2029a09: call   1fa2000 <Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, GameCore::AI::PolicyAnalysis const&)@plt>
    0x2029a0e: lea    rdi,[rsp+0x10]
    0x2029a13: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2029a18: lea    rdi,[r14+0x538]
    0x2029a1f: mov    QWORD PTR [rsp+0x78],rdi
    0x2029a24: call   1e9cc50 <FAutoVariable<Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x2029a29: mov    rbx,rax
    0x2029a2c: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x2029a31: mov    rdi,rax
    0x2029a34: call   1f9d5a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::GetCount() const@plt>
    0x2029a39: mov    ebp,eax
    0x2029a3b: lea    r15,[rsp+0x10]
    0x2029a40: mov    rdi,r15
    0x2029a43: call   1f94020 <GameCore::AI::ResolutionAnalysis::ResolutionAnalysis()@plt>
    0x2029a48: mov    rdi,rbx
    0x2029a4b: mov    esi,ebp
    0x2029a4d: mov    rdx,r15
    0x2029a50: call   1f28ec0 <Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, GameCore::AI::ResolutionAnalysis const&)@plt>
    0x2029a55: lea    rdi,[r14+0x588]
    0x2029a5c: call   1f3d980 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x2029a61: mov    rbx,rax
    0x2029a64: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2029a69: mov    rdi,rax
    0x2029a6c: call   1e68150 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::GetCount() const@plt>
    0x2029a71: mov    ebp,eax
    0x2029a73: lea    r15,[rsp+0x10]
    0x2029a78: xor    esi,esi
    0x2029a7a: mov    rdi,r15
    0x2029a7d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2029a82: mov    rdi,rbx
    0x2029a85: mov    esi,ebp
    0x2029a87: mov    rdx,r15
    0x2029a8a: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2029a8f: mov    rdi,r12
    0x2029a92: call   1e3da60 <GameCore::ParentPtr<GameCore::Player::Instance>::get() const@plt>
    0x2029a97: mov    rdi,rax
    0x2029a9a: call   1f7cfc0 <GameCore::AI::GlobalAi::HasAiPersonality(GameCore::Player::Instance const*)@plt>
    0x2029a9f: test   al,al
    0x2029aa1: je     202a0ea
    0x2029aa7: mov    rdi,r12
    0x2029aaa: call   1e3da60 <GameCore::ParentPtr<GameCore::Player::Instance>::get() const@plt>
    0x2029aaf: mov    rdi,rax
    0x2029ab2: call   1f82820 <GameCore::AI::GlobalAi::GetLeaderType(GameCore::Player::Instance const*)@plt>
    0x2029ab7: mov    ebp,eax
    0x2029ab9: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2029abe: mov    rdi,rax
    0x2029ac1: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2029ac6: mov    rdi,rax
    0x2029ac9: call   1f66540 <GameCore::AI::GlobalAi::GetCivicsHandler()@plt>
    0x2029ace: mov    r13,rax
    0x2029ad1: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2029ad6: mov    rdi,rax
    0x2029ad9: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2029ade: mov    rdi,rax
    0x2029ae1: call   1e82b50 <GameCore::AI::GlobalAi::GetPoliciesHandler()@plt>
    0x2029ae6: mov    r15,rax
    0x2029ae9: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2029aee: mov    rdi,rax
    0x2029af1: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2029af6: mov    rdi,rax
    0x2029af9: call   1f8ab00 <GameCore::AI::GlobalAi::GetResolutionHandler()@plt>
    0x2029afe: mov    rbx,rax
    0x2029b01: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2029b06: mov    rdi,rax
    0x2029b09: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2029b0e: mov    rdi,rax
    0x2029b11: call   1edcff0 <GameCore::AI::GlobalAi::GetDiscussionHandler()@plt>
    0x2029b16: cmp    ebp,0xffffffff
    0x2029b19: je     2029c63
    0x2029b1f: mov    QWORD PTR [rsp+0x70],rax
    0x2029b24: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x2029b29: mov    rdi,rax
    0x2029b2c: mov    esi,ebp
    0x2029b2e: call   1f8e8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::At(unsigned int) const@plt>
    0x2029b33: mov    rdi,rax
    0x2029b36: call   1e61160 <GameCore::Definition::Leader::GetLeaderType() const@plt>
    0x2029b3b: mov    rbp,r13
    0x2029b3e: mov    r13,rax
    0x2029b41: lea    rdi,[r14+0x180]
    0x2029b48: call   1f10750 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x2029b4d: mov    QWORD PTR [rsp+0x68],rbx
    0x2029b52: mov    rbx,rax
    0x2029b55: mov    rdi,r12
    0x2029b58: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2029b5d: mov    rdi,rax
    0x2029b60: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2029b65: mov    QWORD PTR [rsp+0x8],r15
    0x2029b6a: mov    r15d,eax
    0x2029b6d: mov    rdi,r12
    0x2029b70: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2029b75: mov    rdi,rax
    0x2029b78: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2029b7d: mov    rdi,rbp
    0x2029b80: mov    rsi,rbx
    0x2029b83: mov    rdx,r13
    0x2029b86: mov    ecx,r15d
    0x2029b89: mov    r8d,eax
    0x2029b8c: call   1f16000 <GameCore::AI::Lists::Handler<bool>::ExecuteLeaderQuery(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x2029b91: lea    rdi,[r14+0x1a8]
    0x2029b98: call   1f10750 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x2029b9d: mov    rbx,rax
    0x2029ba0: mov    rdi,r12
    0x2029ba3: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2029ba8: mov    rdi,rax
    0x2029bab: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2029bb0: mov    ebp,eax
    0x2029bb2: mov    rdi,r12
    0x2029bb5: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2029bba: mov    rdi,rax
    0x2029bbd: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2029bc2: mov    rdi,QWORD PTR [rsp+0x8]
    0x2029bc7: mov    rsi,rbx
    0x2029bca: mov    rdx,r13
    0x2029bcd: mov    ecx,ebp
    0x2029bcf: mov    r8d,eax
    0x2029bd2: call   1f16000 <GameCore::AI::Lists::Handler<bool>::ExecuteLeaderQuery(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x2029bd7: lea    rdi,[r14+0x1d0]
    0x2029bde: call   1fad140 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x2029be3: mov    rbx,rax
    0x2029be6: mov    rdi,r12
    0x2029be9: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2029bee: mov    rdi,rax
    0x2029bf1: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2029bf6: mov    ebp,eax
    0x2029bf8: mov    rdi,r12
    0x2029bfb: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2029c00: mov    rdi,rax
    0x2029c03: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2029c08: mov    rdi,QWORD PTR [rsp+0x68]
    0x2029c0d: mov    rsi,rbx
    0x2029c10: mov    rdx,r13
    0x2029c13: mov    ecx,ebp
    0x2029c15: mov    r8d,eax
    0x2029c18: call   1eb4050 <GameCore::AI::Lists::Handler<int>::ExecuteLeaderQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x2029c1d: lea    rdi,[r14+0x1f8]
    0x2029c24: call   1fad140 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x2029c29: mov    rbx,rax
    0x2029c2c: mov    rdi,r12
    0x2029c2f: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2029c34: mov    rdi,rax
    0x2029c37: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x2029c3c: mov    ebp,eax
    0x2029c3e: mov    rdi,r12
    0x2029c41: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2029c46: mov    rdi,rax
    0x2029c49: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x2029c4e: mov    rdi,QWORD PTR [rsp+0x70]
    0x2029c53: mov    rsi,rbx
    0x2029c56: mov    rdx,r13
    0x2029c59: mov    ecx,ebp
    0x2029c5b: mov    r8d,eax
    0x2029c5e: call   1eb4050 <GameCore::AI::Lists::Handler<int>::ExecuteLeaderQuery(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&, char const*, GameCore::CivilizationTypes, GameCore::HandicapTypes)@plt>
    0x2029c63: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x2029c68: mov    rdi,rax
    0x2029c6b: call   1f1c6d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::GetCount() const@plt>
    0x2029c70: test   eax,eax
    0x2029c72: mov    r15,QWORD PTR [rsp+0x88]
    0x2029c7a: je     2029cc3
    0x2029c7c: xor    ebx,ebx
    0x2029c7e: xchg   ax,ax
    0x2029c80: mov    rdi,r15
    0x2029c83: call   1f60150 <FAutoVariable<Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x2029c88: mov    rdi,rax
    0x2029c8b: mov    rsi,rbx
    0x2029c8e: call   1e561d0 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2029c93: mov    rbp,rax
    0x2029c96: mov    rdi,r12
    0x2029c99: call   1e3da60 <GameCore::ParentPtr<GameCore::Player::Instance>::get() const@plt>
    0x2029c9e: mov    rdi,rbp
    0x2029ca1: mov    esi,ebx
    0x2029ca3: mov    rdx,rax
    0x2029ca6: call   1f5f260 <GameCore::AI::CivicAnalysis::Initialize(GameCore::CivicTypes, GameCore::Player::Instance const*)@plt>
    0x2029cab: add    rbx,0x1
    0x2029caf: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x2029cb4: mov    rdi,rax
    0x2029cb7: call   1f1c6d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::GetCount() const@plt>
    0x2029cbc: mov    eax,eax
    0x2029cbe: cmp    rbx,rax
    0x2029cc1: jb     2029c80
    0x2029cc3: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2029cc8: mov    rdi,rax
    0x2029ccb: call   1e16a70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::GetCount() const@plt>
    0x2029cd0: test   eax,eax
    0x2029cd2: mov    r15,QWORD PTR [rsp+0x80]
    0x2029cda: je     2029d23
    0x2029cdc: xor    ebx,ebx
    0x2029cde: xchg   ax,ax
    0x2029ce0: mov    rdi,r15
    0x2029ce3: call   1f81430 <FAutoVariable<Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x2029ce8: mov    rdi,rax
    0x2029ceb: mov    rsi,rbx
    0x2029cee: call   1f2d500 <Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2029cf3: mov    rbp,rax
    0x2029cf6: mov    rdi,r12
    0x2029cf9: call   1e3da60 <GameCore::ParentPtr<GameCore::Player::Instance>::get() const@plt>
    0x2029cfe: mov    rdi,rbp
    0x2029d01: mov    esi,ebx
    0x2029d03: mov    rdx,rax
    0x2029d06: call   1f31050 <GameCore::AI::PolicyAnalysis::Initialize(GameCore::PolicyTypes, GameCore::Player::Instance const*)@plt>
    0x2029d0b: add    rbx,0x1
    0x2029d0f: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2029d14: mov    rdi,rax
    0x2029d17: call   1e16a70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::GetCount() const@plt>
    0x2029d1c: mov    eax,eax
    0x2029d1e: cmp    rbx,rax
    0x2029d21: jb     2029ce0
    0x2029d23: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x2029d28: mov    rdi,rax
    0x2029d2b: call   1f9d5a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::GetCount() const@plt>
    0x2029d30: test   eax,eax
    0x2029d32: mov    r15,QWORD PTR [rsp+0x78]
    0x2029d37: je     2029d83
    0x2029d39: xor    ebx,ebx
    0x2029d3b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2029d40: mov    rdi,r15
    0x2029d43: call   1e9cc50 <FAutoVariable<Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x2029d48: mov    rdi,rax
    0x2029d4b: mov    rsi,rbx
    0x2029d4e: call   1e02ac0 <Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2029d53: mov    rbp,rax
    0x2029d56: mov    rdi,r12
    0x2029d59: call   1e3da60 <GameCore::ParentPtr<GameCore::Player::Instance>::get() const@plt>
    0x2029d5e: mov    rdi,rbp
    0x2029d61: mov    esi,ebx
    0x2029d63: mov    rdx,rax
    0x2029d66: call   1e8a9f0 <GameCore::AI::ResolutionAnalysis::Initialize(GameCore::ResolutionTypes, GameCore::Player::Instance const*)@plt>
    0x2029d6b: add    rbx,0x1
    0x2029d6f: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x2029d74: mov    rdi,rax
    0x2029d77: call   1f9d5a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::GetCount() const@plt>
    0x2029d7c: mov    eax,eax
    0x2029d7e: cmp    rbx,rax
    0x2029d81: jb     2029d40
    0x2029d83: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2029d88: mov    rdi,rax
    0x2029d8b: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2029d90: mov    rdi,rax
    0x2029d93: call   1f8b130 <GameCore::AI::GlobalAi::GetEffectAnalyzer()@plt>
    0x2029d98: mov    QWORD PTR [rsp+0x70],rax
    0x2029d9d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2029da2: mov    rdi,rax
    0x2029da5: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x2029daa: mov    rdi,rax
    0x2029dad: call   1e02540 <GameEffects::Instance::GetDatabaseUtility()@plt>
    0x2029db2: mov    QWORD PTR [rsp+0x68],rax
    0x2029db7: lea    r15,[r14+0x5c8]
    0x2029dbe: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2029dc3: mov    rdi,rax
    0x2029dc6: call   1e68150 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::GetCount() const@plt>
    0x2029dcb: mov    esi,eax
    0x2029dcd: mov    rdi,r15
    0x2029dd0: call   1e9c760 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2029dd5: call   1e75610 <GameEffects::DatabaseUtility::GetGovernmentModifiersSql()@plt>
    0x2029dda: mov    r13,rax
    0x2029ddd: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2029de2: mov    rbx,rax
    0x2029de5: mov    rdi,rbx
    0x2029de8: call   1ebacd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::begin() const@plt>
    0x2029ded: mov    rbp,rax
    0x2029df0: mov    rdi,rbx
    0x2029df3: call   1f1b4c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::end() const@plt>
    0x2029df8: mov    QWORD PTR [rsp+0x8],rax
    0x2029dfd: cmp    rbp,rax
    0x2029e00: je     2029eca
    0x2029e06: lea    rbx,[rsp+0x10]
    0x2029e0b: mov    QWORD PTR [rsp+0x60],r13
    0x2029e10: mov    rdi,QWORD PTR [rbp+0x0]
    0x2029e14: call   1f527a0 <GameCore::Definition::Government::GetCollectionIndex() const@plt>
    0x2029e19: mov    rdi,QWORD PTR [rbp+0x0]
    0x2029e1d: call   1f2c3c0 <GameCore::Definition::Government::GetGovernmentType() const@plt>
    0x2029e22: mov    rdi,rbx
    0x2029e25: mov    rsi,QWORD PTR [rsp+0x68]
    0x2029e2a: mov    rdx,r13
    0x2029e2d: mov    rcx,rax
    0x2029e30: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x2029e35: mov    rdi,r15
    0x2029e38: call   1f37070 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x2029e3d: mov    rdi,r15
    0x2029e40: call   1ee21a0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2029e45: mov    rcx,QWORD PTR [rsp+0x18]
    0x2029e4a: sub    rcx,QWORD PTR [rsp+0x10]
    0x2029e4f: shr    rcx,0x4
    0x2029e53: mov    esi,ecx
    0x2029e55: mov    rdi,rax
    0x2029e58: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2029e5d: mov    r13,QWORD PTR [rsp+0x10]
    0x2029e62: mov    rbx,QWORD PTR [rsp+0x18]
    0x2029e67: cmp    r13,rbx
    0x2029e6a: je     2029ea9
    0x2029e6c: nop    DWORD PTR [rax+0x0]
    0x2029e70: mov    rdi,r15
    0x2029e73: call   1ee21a0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2029e78: mov    rdi,rax
    0x2029e7b: call   1e02d50 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x2029e80: mov    rdi,r15
    0x2029e83: call   1ee21a0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2029e88: mov    rdi,rax
    0x2029e8b: call   1f2fe20 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2029e90: mov    rdi,QWORD PTR [rsp+0x70]
    0x2029e95: mov    rsi,r13
    0x2029e98: mov    rdx,rax
    0x2029e9b: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x2029ea0: add    r13,0x10
    0x2029ea4: cmp    rbx,r13
    0x2029ea7: jne    2029e70
    0x2029ea9: lea    rbx,[rsp+0x10]
    0x2029eae: mov    rdi,rbx
    0x2029eb1: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x2029eb6: add    rbp,0x8
    0x2029eba: cmp    rbp,QWORD PTR [rsp+0x8]
    0x2029ebf: mov    r13,QWORD PTR [rsp+0x60]
    0x2029ec4: jne    2029e10
    0x2029eca: lea    r13,[r14+0x5e0]
    0x2029ed1: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2029ed6: mov    rdi,rax
    0x2029ed9: call   1e16a70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::GetCount() const@plt>
    0x2029ede: mov    esi,eax
    0x2029ee0: mov    rdi,r13
    0x2029ee3: call   1e9c760 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2029ee8: call   1e9d530 <GameEffects::DatabaseUtility::GetPolicyModifiersSql()@plt>
    0x2029eed: mov    rbp,rax
    0x2029ef0: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2029ef5: mov    rbx,rax
    0x2029ef8: mov    rdi,rbx
    0x2029efb: call   1e0e7d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::begin() const@plt>
    0x2029f00: mov    r15,rax
    0x2029f03: mov    rdi,rbx
    0x2029f06: call   1ecadc0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::end() const@plt>
    0x2029f0b: mov    QWORD PTR [rsp+0x8],rax
    0x2029f10: cmp    r15,rax
    0x2029f13: je     2029fda
    0x2029f19: lea    rbx,[rsp+0x10]
    0x2029f1e: mov    QWORD PTR [rsp+0x60],rbp
    0x2029f23: mov    rdi,QWORD PTR [r15]
    0x2029f26: call   1ef2a50 <GameCore::Definition::Policy::GetCollectionIndex() const@plt>
    0x2029f2b: mov    rdi,QWORD PTR [r15]
    0x2029f2e: call   1ed1190 <GameCore::Definition::Policy::GetPolicyType() const@plt>
    0x2029f33: mov    rdi,rbx
    0x2029f36: mov    rsi,QWORD PTR [rsp+0x68]
    0x2029f3b: mov    rdx,rbp
    0x2029f3e: mov    rcx,rax
    0x2029f41: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x2029f46: mov    rdi,r13
    0x2029f49: call   1f37070 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x2029f4e: mov    rdi,r13
    0x2029f51: call   1ee21a0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2029f56: mov    rcx,QWORD PTR [rsp+0x18]
    0x2029f5b: sub    rcx,QWORD PTR [rsp+0x10]
    0x2029f60: shr    rcx,0x4
    0x2029f64: mov    esi,ecx
    0x2029f66: mov    rdi,rax
    0x2029f69: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2029f6e: mov    rbx,QWORD PTR [rsp+0x10]
    0x2029f73: mov    rbp,QWORD PTR [rsp+0x18]
    0x2029f78: cmp    rbx,rbp
    0x2029f7b: je     2029fb9
    0x2029f7d: nop    DWORD PTR [rax]
    0x2029f80: mov    rdi,r13
    0x2029f83: call   1ee21a0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2029f88: mov    rdi,rax
    0x2029f8b: call   1e02d50 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x2029f90: mov    rdi,r13
    0x2029f93: call   1ee21a0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2029f98: mov    rdi,rax
    0x2029f9b: call   1f2fe20 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2029fa0: mov    rdi,QWORD PTR [rsp+0x70]
    0x2029fa5: mov    rsi,rbx
    0x2029fa8: mov    rdx,rax
    0x2029fab: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x2029fb0: add    rbx,0x10
    0x2029fb4: cmp    rbp,rbx
    0x2029fb7: jne    2029f80
    0x2029fb9: lea    rbx,[rsp+0x10]
    0x2029fbe: mov    rdi,rbx
    0x2029fc1: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x2029fc6: add    r15,0x8
    0x2029fca: cmp    r15,QWORD PTR [rsp+0x8]
    0x2029fcf: mov    rbp,QWORD PTR [rsp+0x60]
    0x2029fd4: jne    2029f23
    0x2029fda: lea    r13,[r14+0x5b0]
    0x2029fe1: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x2029fe6: mov    rdi,rax
    0x2029fe9: call   1f1c6d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::GetCount() const@plt>
    0x2029fee: mov    esi,eax
    0x2029ff0: mov    rdi,r13
    0x2029ff3: call   1e9c760 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2029ff8: call   1f982b0 <GameEffects::DatabaseUtility::GetCivicModifiersSql()@plt>
    0x2029ffd: mov    rbp,rax
    0x202a000: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x202a005: mov    rbx,rax
    0x202a008: mov    rdi,rbx
    0x202a00b: call   1f847e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::begin() const@plt>
    0x202a010: mov    r15,rax
    0x202a013: mov    rdi,rbx
    0x202a016: call   1e6b380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::end() const@plt>
    0x202a01b: mov    QWORD PTR [rsp+0x8],rax
    0x202a020: cmp    r15,rax
    0x202a023: je     202a0ea
    0x202a029: lea    rbx,[rsp+0x10]
    0x202a02e: mov    QWORD PTR [rsp+0x60],rbp
    0x202a033: mov    rdi,QWORD PTR [r15]
    0x202a036: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x202a03b: mov    rdi,QWORD PTR [r15]
    0x202a03e: call   1e2ccc0 <GameCore::Definition::Civic::GetCivicType() const@plt>
    0x202a043: mov    rdi,rbx
    0x202a046: mov    rsi,QWORD PTR [rsp+0x68]
    0x202a04b: mov    rdx,rbp
    0x202a04e: mov    rcx,rax
    0x202a051: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x202a056: mov    rdi,r13
    0x202a059: call   1f37070 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x202a05e: mov    rdi,r13
    0x202a061: call   1ee21a0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x202a066: mov    rcx,QWORD PTR [rsp+0x18]
    0x202a06b: sub    rcx,QWORD PTR [rsp+0x10]
    0x202a070: shr    rcx,0x4
    0x202a074: mov    esi,ecx
    0x202a076: mov    rdi,rax
    0x202a079: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x202a07e: mov    rbx,QWORD PTR [rsp+0x10]
    0x202a083: mov    rbp,QWORD PTR [rsp+0x18]
    0x202a088: cmp    rbx,rbp
    0x202a08b: je     202a0c9
    0x202a08d: nop    DWORD PTR [rax]
    0x202a090: mov    rdi,r13
    0x202a093: call   1ee21a0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x202a098: mov    rdi,rax
    0x202a09b: call   1e02d50 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x202a0a0: mov    rdi,r13
    0x202a0a3: call   1ee21a0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x202a0a8: mov    rdi,rax
    0x202a0ab: call   1f2fe20 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x202a0b0: mov    rdi,QWORD PTR [rsp+0x70]
    0x202a0b5: mov    rsi,rbx
    0x202a0b8: mov    rdx,rax
    0x202a0bb: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x202a0c0: add    rbx,0x10
    0x202a0c4: cmp    rbp,rbx
    0x202a0c7: jne    202a090
    0x202a0c9: lea    rbx,[rsp+0x10]
    0x202a0ce: mov    rdi,rbx
    0x202a0d1: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x202a0d6: add    r15,0x8
    0x202a0da: cmp    r15,QWORD PTR [rsp+0x8]
    0x202a0df: mov    rbp,QWORD PTR [rsp+0x60]
    0x202a0e4: jne    202a033
    0x202a0ea: lea    rbx,[r14+0x400]
    0x202a0f1: mov    rdi,QWORD PTR [rsp+0x88]
    0x202a0f9: call   1f60150 <FAutoVariable<Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202a0fe: mov    rdi,rbx
    0x202a101: mov    rsi,rax
    0x202a104: call   1f36770 <GameCore::AI::CivicAnalyzer::Initialize(Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x202a109: lea    rbx,[r14+0x438]
    0x202a110: mov    rdi,QWORD PTR [rsp+0x80]
    0x202a118: call   1f81430 <FAutoVariable<Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202a11d: mov    rdi,rbx
    0x202a120: mov    rsi,rax
    0x202a123: call   1efb7e0 <GameCore::AI::PolicyAnalyzer::Initialize(Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x202a128: lea    rbx,[r14+0x470]
    0x202a12f: mov    rdi,QWORD PTR [rsp+0x78]
    0x202a134: call   1e9cc50 <FAutoVariable<Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202a139: mov    rdi,rbx
    0x202a13c: mov    rsi,rax
    0x202a13f: call   1e9b030 <GameCore::AI::ResolutionAnalyzer::Initialize(Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x202a144: lea    rbx,[r14+0x4a8]
    0x202a14b: add    r14,0x560
    0x202a152: mov    rdi,r14
    0x202a155: call   1f2d040 <FAutoVariable<Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x202a15a: mov    rbp,rax
    0x202a15d: mov    rdi,r12
    0x202a160: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x202a165: mov    rdi,rax
    0x202a168: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x202a16d: mov    rdi,rbx
    0x202a170: mov    rsi,rbp
    0x202a173: mov    edx,eax
    0x202a175: call   1f3d2d0 <GameCore::AI::RockBandAnalyzer::Initialize(Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::PlayerTypes)@plt>
    0x202a17a: add    rsp,0x2d8
    0x202a181: pop    rbx
    0x202a182: pop    r12
    0x202a184: pop    r13
    0x202a186: pop    r14
    0x202a188: pop    r15
    0x202a18a: pop    rbp
    0x202a18b: ret
    0x202a18c: mov    rbx,rax
    0x202a18f: lea    rdi,[rsp+0x10]
    0x202a194: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202a199: jmp    202a19e
    0x202a19b: mov    rbx,rax
    0x202a19e: lea    rdi,[rsp+0x1b0]
    0x202a1a6: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x202a1ab: mov    rdi,rbx
    0x202a1ae: call   1f76d40 <_Unwind_Resume@plt>
    0x202a1b3: mov    rbx,rax
    0x202a1b6: lea    rdi,[rsp+0x10]
    0x202a1bb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202a1c0: jmp    202a1c5
    0x202a1c2: mov    rbx,rax
    0x202a1c5: lea    rdi,[rsp+0x180]
    0x202a1cd: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x202a1d2: mov    rdi,rbx
    0x202a1d5: call   1f76d40 <_Unwind_Resume@plt>
    0x202a1da: mov    rbx,rax
    0x202a1dd: lea    rdi,[rsp+0x10]
    0x202a1e2: call   1e147b0 <Platform::Job::~Job()@plt>
    0x202a1e7: mov    rdi,rbx
    0x202a1ea: call   1f76d40 <_Unwind_Resume@plt>
    0x202a1ef: mov    rbx,rax
    0x202a1f2: lea    rdi,[rsp+0x10]
    0x202a1f7: call   1fa4580 <GameCore::AI::CivicAnalysis::~CivicAnalysis()@plt>
    0x202a1fc: mov    rdi,rbx
    0x202a1ff: call   1f76d40 <_Unwind_Resume@plt>
    0x202a204: mov    rbx,rax
    0x202a207: lea    rdi,[rsp+0x10]
    0x202a20c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202a211: jmp    202a216
    0x202a213: mov    rbx,rax
    0x202a216: lea    rdi,[rsp+0x90]
    0x202a21e: call   1e62920 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::~function()@plt>
    0x202a223: mov    rdi,rbx
    0x202a226: call   1f76d40 <_Unwind_Resume@plt>
    0x202a22b: mov    rbx,rax
    0x202a22e: lea    rdi,[rsp+0x10]
    0x202a233: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202a238: jmp    202a23d
    0x202a23a: mov    rbx,rax
    0x202a23d: lea    rdi,[rsp+0xc0]
    0x202a245: call   1e62920 <std::__1::function<void (GameCore::PlayerTypes, GameCore::EmergencyTypes, int)>::~function()@plt>
    0x202a24a: mov    rdi,rbx
    0x202a24d: call   1f76d40 <_Unwind_Resume@plt>
    0x202a252: mov    rbx,rax
    0x202a255: lea    rdi,[rsp+0x10]
    0x202a25a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202a25f: jmp    202a264
    0x202a261: mov    rbx,rax
    0x202a264: lea    rdi,[rsp+0xf0]
    0x202a26c: call   1e3f4d0 <std::__1::function<void (GameCore::Congress::Manager&)>::~function()@plt>
    0x202a271: mov    rdi,rbx
    0x202a274: call   1f76d40 <_Unwind_Resume@plt>
    0x202a279: mov    rbx,rax
    0x202a27c: lea    rdi,[rsp+0x10]
    0x202a281: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202a286: jmp    202a28b
    0x202a288: mov    rbx,rax
    0x202a28b: lea    rdi,[rsp+0x120]
    0x202a293: call   1e3f4d0 <std::__1::function<void (GameCore::Congress::Manager&)>::~function()@plt>
    0x202a298: mov    rdi,rbx
    0x202a29b: call   1f76d40 <_Unwind_Resume@plt>
    0x202a2a0: mov    rbx,rax
    0x202a2a3: lea    rdi,[rsp+0x10]
    0x202a2a8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202a2ad: jmp    202a2b2
    0x202a2af: mov    rbx,rax
    0x202a2b2: lea    rdi,[rsp+0x150]
    0x202a2ba: call   1e3f4d0 <std::__1::function<void (GameCore::Congress::Manager&)>::~function()@plt>
    0x202a2bf: mov    rdi,rbx
    0x202a2c2: call   1f76d40 <_Unwind_Resume@plt>
    0x202a2c7: mov    rbx,rax
    0x202a2ca: lea    rdi,[rsp+0x10]
    0x202a2cf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202a2d4: jmp    202a2d9
    0x202a2d6: mov    rbx,rax
    0x202a2d9: lea    rdi,[rsp+0x1e0]
    0x202a2e1: call   1f332e0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::~function()@plt>
    0x202a2e6: mov    rdi,rbx
    0x202a2e9: call   1f76d40 <_Unwind_Resume@plt>
    0x202a2ee: mov    rbx,rax
    0x202a2f1: lea    rdi,[rsp+0x10]
    0x202a2f6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202a2fb: jmp    202a300
    0x202a2fd: mov    rbx,rax
    0x202a300: lea    rdi,[rsp+0x210]
    0x202a308: call   1eb9290 <std::__1::function<void (GameCore::CivicTypes)>::~function()@plt>
    0x202a30d: mov    rdi,rbx
    0x202a310: call   1f76d40 <_Unwind_Resume@plt>
    0x202a315: mov    rbx,rax
    0x202a318: lea    rdi,[rsp+0x10]
    0x202a31d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202a322: jmp    202a327
    0x202a324: mov    rbx,rax
    0x202a327: lea    rdi,[rsp+0x240]
    0x202a32f: call   1eb9290 <std::__1::function<void (GameCore::CivicTypes)>::~function()@plt>
    0x202a334: mov    rdi,rbx
    0x202a337: call   1f76d40 <_Unwind_Resume@plt>
    0x202a33c: mov    rbx,rax
    0x202a33f: lea    rdi,[rsp+0x10]
    0x202a344: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202a349: jmp    202a34e
    0x202a34b: mov    rbx,rax
    0x202a34e: lea    rdi,[rsp+0x270]
    0x202a356: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x202a35b: mov    rdi,rbx
    0x202a35e: call   1f76d40 <_Unwind_Resume@plt>
    0x202a363: mov    rbx,rax
    0x202a366: lea    rdi,[rsp+0x10]
    0x202a36b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x202a370: jmp    202a375
    0x202a372: mov    rbx,rax
    0x202a375: lea    rdi,[rsp+0x2a0]
    0x202a37d: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x202a382: mov    rdi,rbx
    0x202a385: call   1f76d40 <_Unwind_Resume@plt>
    0x202a38a: jmp    202a394
    0x202a38c: jmp    202a394
    0x202a38e: jmp    202a394
    0x202a390: jmp    202a394
    0x202a392: jmp    202a394
    0x202a394: mov    rbx,rax
    0x202a397: lea    rdi,[rsp+0x10]
    0x202a39c: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x202a3a1: mov    rdi,rbx
    0x202a3a4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20293b0";
}
// XP2 pending 0x2030810
GameCore::AI::OffTurnProcessingStatus GameCore::AI::CultureAi::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    /* XP2 assembly
    0x2030810: push   rbp
    0x2030811: push   r15
    0x2030813: push   r14
    0x2030815: push   r13
    0x2030817: push   r12
    0x2030819: push   rbx
    0x203081a: sub    rsp,0x58
    0x203081e: mov    r14,rsi
    0x2030821: mov    rbp,rdi
    0x2030824: cmp    BYTE PTR [rbp+0x160],0x0
    0x203082b: je     203084d
    0x203082d: mov    rdi,rbp
    0x2030830: call   1eee130 <GameCore::AI::CultureAi::HasAnalyzedCivicTree() const@plt>
    0x2030835: test   al,al
    0x2030837: je     203084d
    0x2030839: mov    rdi,rbp
    0x203083c: call   1e22ff0 <GameCore::AI::CultureAi::HasAnalyzedPolicyTree() const@plt>
    0x2030841: mov    ecx,eax
    0x2030843: xor    eax,eax
    0x2030845: test   cl,cl
    0x2030847: jne    2030dbb
    0x203084d: lea    r15,[rbp+0x98]
    0x2030854: mov    rdi,r15
    0x2030857: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x203085c: mov    rdi,rax
    0x203085f: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x2030864: mov    rdi,rax
    0x2030867: call   1ee9f70 <GameCore::AI::GrandStrategic::GetUnitProduction()@plt>
    0x203086c: mov    rdi,rax
    0x203086f: call   1e12130 <GameCore::AI::UnitProduction::IsReady() const@plt>
    0x2030874: mov    ecx,eax
    0x2030876: xor    eax,eax
    0x2030878: test   cl,cl
    0x203087a: je     2030dbb
    0x2030880: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2030885: mov    rdi,rax
    0x2030888: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x203088d: mov    rbx,rax
    0x2030890: mov    rdi,rbp
    0x2030893: call   1eee130 <GameCore::AI::CultureAi::HasAnalyzedCivicTree() const@plt>
    0x2030898: test   al,al
    0x203089a: jne    2030cf5
    0x20308a0: mov    rdi,rbp
    0x20308a3: call   1e22ff0 <GameCore::AI::CultureAi::HasAnalyzedPolicyTree() const@plt>
    0x20308a8: test   al,al
    0x20308aa: jne    2030cf5
    0x20308b0: mov    QWORD PTR [rsp+0x38],rbx
    0x20308b5: mov    QWORD PTR [rsp+0x40],r14
    0x20308ba: mov    QWORD PTR [rsp+0x18],rbp
    0x20308bf: lea    rbp,[rbp+0x2c0]
    0x20308c6: mov    rdi,rbp
    0x20308c9: call   1f3d980 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x20308ce: mov    rdi,rax
    0x20308d1: call   1e8fa70 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x20308d6: mov    rbx,rax
    0x20308d9: mov    QWORD PTR [rsp+0x30],rbp
    0x20308de: mov    rdi,rbp
    0x20308e1: call   1f3d980 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x20308e6: mov    rdi,rax
    0x20308e9: call   1f3c9e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x20308ee: mov    rbp,rax
    0x20308f1: lea    rdi,[rsp+0x8]
    0x20308f6: xor    esi,esi
    0x20308f8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20308fd: sub    rbp,rbx
    0x2030900: test   rbp,rbp
    0x2030903: jle    2030939
    0x2030905: shr    rbp,0x2
    0x2030909: add    rbp,0x1
    0x203090d: lea    r14,[rsp+0x8]
    0x2030912: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2030920: mov    rdi,rbx
    0x2030923: mov    rsi,r14
    0x2030926: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x203092b: add    rbx,0x4
    0x203092f: add    rbp,0xffffffffffffffff
    0x2030933: cmp    rbp,0x1
    0x2030937: jg     2030920
    0x2030939: mov    QWORD PTR [rsp+0x28],r15
    0x203093e: mov    rdi,r15
    0x2030941: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2030946: mov    rdi,rax
    0x2030949: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x203094e: mov    rbx,rax
    0x2030951: mov    rdi,rbx
    0x2030954: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x2030959: mov    QWORD PTR [rsp+0x8],rax
    0x203095e: mov    rdi,rbx
    0x2030961: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x2030966: mov    QWORD PTR [rsp+0x10],rax
    0x203096b: lea    rdi,[rsp+0x8]
    0x2030970: lea    rsi,[rsp+0x10]
    0x2030975: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x203097a: test   al,al
    0x203097c: je     2030ad2
    0x2030982: mov    rax,QWORD PTR [rsp+0x18]
    0x2030987: lea    r15,[rax+0x2d0]
    0x203098e: lea    rbx,[rsp+0x8]
    0x2030993: lea    r13,[rsp+0x20]
    0x2030998: nop    DWORD PTR [rax+rax*1+0x0]
    0x20309a0: mov    rdi,rbx
    0x20309a3: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x20309a8: mov    rbx,rax
    0x20309ab: mov    rdi,rbx
    0x20309ae: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x20309b3: mov    rdi,rax
    0x20309b6: call   1e934a0 <GameCore::Unit::GreatPerson::IsGreatPerson() const@plt>
    0x20309bb: test   al,al
    0x20309bd: je     2030ab0
    0x20309c3: mov    rdi,rbx
    0x20309c6: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x20309cb: mov    rdi,rax
    0x20309ce: call   1f03bd0 <GameCore::Unit::GreatPerson::GetIndividualDefinition() const@plt>
    0x20309d3: mov    rdi,rax
    0x20309d6: call   1f9ad70 <GameCore::Definition::GreatPersonIndividual::GetGreatWorkCollection() const@plt>
    0x20309db: mov    rdi,rax
    0x20309de: call   1e2dc90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::GetCount() const@plt>
    0x20309e3: test   eax,eax
    0x20309e5: je     2030ab0
    0x20309eb: mov    rdi,rbx
    0x20309ee: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x20309f3: mov    rdi,rax
    0x20309f6: call   1f03bd0 <GameCore::Unit::GreatPerson::GetIndividualDefinition() const@plt>
    0x20309fb: mov    rdi,rax
    0x20309fe: call   1f9ad70 <GameCore::Definition::GreatPersonIndividual::GetGreatWorkCollection() const@plt>
    0x2030a03: mov    rbp,rax
    0x2030a06: mov    rdi,rbp
    0x2030a09: call   1e7a320 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::begin() const@plt>
    0x2030a0e: mov    rbx,rax
    0x2030a11: mov    rdi,rbp
    0x2030a14: call   1e59a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::end() const@plt>
    0x2030a19: mov    rbp,rax
    0x2030a1c: cmp    rbx,rbp
    0x2030a1f: je     2030ab0
    0x2030a25: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2030a30: mov    rdi,QWORD PTR [rbx]
    0x2030a33: test   rdi,rdi
    0x2030a36: je     2030a9c
    0x2030a38: call   1f45150 <GameCore::Definition::GreatWork::GetGreatWorkObjectReference() const@plt>
    0x2030a3d: mov    rdi,rax
    0x2030a40: call   1e5f250 <GameCore::Definition::GreatWorkObjectType::GetPseudoYieldReference() const@plt>
    0x2030a45: mov    rdi,rax
    0x2030a48: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x2030a4d: movsxd r12,eax
    0x2030a50: mov    rdi,r15
    0x2030a53: mov    rsi,r12
    0x2030a56: call   1f8eb80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x2030a5b: mov    r14,rax
    0x2030a5e: xor    esi,esi
    0x2030a60: mov    rdi,r13
    0x2030a63: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2030a68: mov    rdi,r14
    0x2030a6b: mov    rsi,r13
    0x2030a6e: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x2030a73: test   al,al
    0x2030a75: je     2030a9c
    0x2030a77: mov    rdi,QWORD PTR [rsp+0x30]
    0x2030a7c: call   1f3d980 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x2030a81: mov    rdi,rax
    0x2030a84: mov    rsi,r12
    0x2030a87: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2030a8c: mov    rdi,rax
    0x2030a8f: movss  xmm0,DWORD PTR [rip+0xdcb8bd]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2030a97: call   1f49130 <FixedPointT<8u>::operator=(float)@plt>
    0x2030a9c: add    rbx,0x8
    0x2030aa0: cmp    rbp,rbx
    0x2030aa3: jne    2030a30
    0x2030aa5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2030ab0: lea    rbx,[rsp+0x8]
    0x2030ab5: mov    rdi,rbx
    0x2030ab8: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2030abd: mov    rdi,rbx
    0x2030ac0: lea    rsi,[rsp+0x10]
    0x2030ac5: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2030aca: test   al,al
    0x2030acc: jne    20309a0
    0x2030ad2: mov    rdi,QWORD PTR [rsp+0x28]
    0x2030ad7: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2030adc: mov    rdi,rax
    0x2030adf: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2030ae4: mov    rbx,rax
    0x2030ae7: mov    rdi,rbx
    0x2030aea: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x2030aef: mov    QWORD PTR [rsp+0x8],rax
    0x2030af4: mov    rdi,rbx
    0x2030af7: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x2030afc: mov    QWORD PTR [rsp+0x10],rax
    0x2030b01: lea    rdi,[rsp+0x8]
    0x2030b06: lea    rsi,[rsp+0x10]
    0x2030b0b: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2030b10: test   al,al
    0x2030b12: je     2030ce1
    0x2030b18: mov    rax,QWORD PTR [rsp+0x18]
    0x2030b1d: lea    rax,[rax+0x2d0]
    0x2030b24: mov    QWORD PTR [rsp+0x50],rax
    0x2030b29: lea    rbx,[rsp+0x8]
    0x2030b2e: lea    r12,[rsp+0x20]
    0x2030b33: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2030b40: mov    rdi,rbx
    0x2030b43: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2030b48: mov    rdi,rax
    0x2030b4b: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x2030b50: mov    rdi,rax
    0x2030b53: call   1f4b490 <GameCore::City::Buildings::GetGreatWorkBuildings() const@plt>
    0x2030b58: mov    rbx,rax
    0x2030b5b: mov    rdi,rbx
    0x2030b5e: call   1f5e8f0 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2030b63: mov    r15,rax
    0x2030b66: mov    rdi,rbx
    0x2030b69: call   1f81130 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2030b6e: mov    QWORD PTR [rsp+0x48],rax
    0x2030b73: cmp    r15,rax
    0x2030b76: je     2030cbf
    0x2030b7c: nop    DWORD PTR [rax+0x0]
    0x2030b80: lea    rbx,[r15+0x8]
    0x2030b84: mov    rdi,rbx
    0x2030b87: call   1e65700 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2030b8c: mov    rbp,rax
    0x2030b8f: mov    rdi,rbx
    0x2030b92: call   1e87de0 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2030b97: cmp    rbp,rax
    0x2030b9a: je     2030cb0
    0x2030ba0: add    rbp,0x8
    0x2030ba4: xor    ecx,ecx
    0x2030ba6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2030bb0: lea    rsi,[rbp+0x8]
    0x2030bb4: cmp    DWORD PTR [rbp-0x4],0xffffffff
    0x2030bb8: mov    dl,0x1
    0x2030bba: je     2030bbe
    0x2030bbc: mov    edx,ecx
    0x2030bbe: je     2030bca
    0x2030bc0: cmp    rax,rbp
    0x2030bc3: mov    rbp,rsi
    0x2030bc6: mov    ecx,edx
    0x2030bc8: jne    2030bb0
    0x2030bca: test   dl,0x1
    0x2030bcd: je     2030cb0
    0x2030bd3: mov    rdi,rbx
    0x2030bd6: call   1e65700 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2030bdb: mov    r14,rax
    0x2030bde: mov    rdi,rbx
    0x2030be1: call   1e87de0 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2030be6: mov    rbx,rax
    0x2030be9: cmp    r14,rbx
    0x2030bec: je     2030cb0
    0x2030bf2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2030c00: cmp    DWORD PTR [r14+0x4],0xffffffff
    0x2030c05: je     2030ca1
    0x2030c0b: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x2030c10: mov    rdi,rax
    0x2030c13: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x2030c18: mov    esi,DWORD PTR [r14+0x4]
    0x2030c1c: mov    rdi,rax
    0x2030c1f: call   1e35300 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::at(unsigned int) const@plt>
    0x2030c24: mov    ebp,DWORD PTR [rax]
    0x2030c26: call   1f25880 <GameCore::Definitions::GetGreatWorkDefinitions()@plt>
    0x2030c2b: mov    rdi,rax
    0x2030c2e: mov    esi,ebp
    0x2030c30: call   1edea40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::At(unsigned int) const@plt>
    0x2030c35: mov    rdi,rax
    0x2030c38: call   1f45150 <GameCore::Definition::GreatWork::GetGreatWorkObjectReference() const@plt>
    0x2030c3d: mov    rdi,rax
    0x2030c40: call   1e7abc0 <GameCore::Definition::GreatWorkObjectType::GetCollectionIndex() const@plt>
    0x2030c45: mov    r13d,eax
    0x2030c48: mov    rdi,QWORD PTR [rsp+0x50]
    0x2030c4d: mov    rsi,r13
    0x2030c50: call   1f8eb80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x2030c55: mov    rbp,rax
    0x2030c58: xor    esi,esi
    0x2030c5a: mov    rdi,r12
    0x2030c5d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2030c62: mov    rdi,rbp
    0x2030c65: mov    rsi,r12
    0x2030c68: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x2030c6d: test   al,al
    0x2030c6f: je     2030ca1
    0x2030c71: mov    rdi,r12
    0x2030c74: movss  xmm0,DWORD PTR [rip+0xdcb6d8]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x2030c7c: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x2030c81: mov    rdi,QWORD PTR [rsp+0x30]
    0x2030c86: call   1f3d980 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x2030c8b: mov    rdi,rax
    0x2030c8e: mov    rsi,r13
    0x2030c91: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2030c96: mov    rdi,rax
    0x2030c99: mov    rsi,r12
    0x2030c9c: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2030ca1: add    r14,0x8
    0x2030ca5: cmp    rbx,r14
    0x2030ca8: jne    2030c00
    0x2030cae: xchg   ax,ax
    0x2030cb0: add    r15,0x20
    0x2030cb4: cmp    r15,QWORD PTR [rsp+0x48]
    0x2030cb9: jne    2030b80
    0x2030cbf: lea    rbx,[rsp+0x8]
    0x2030cc4: mov    rdi,rbx
    0x2030cc7: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2030ccc: mov    rdi,rbx
    0x2030ccf: lea    rsi,[rsp+0x10]
    0x2030cd4: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2030cd9: test   al,al
    0x2030cdb: jne    2030b40
    0x2030ce1: mov    r14,QWORD PTR [rsp+0x40]
    0x2030ce6: mov    rbp,QWORD PTR [rsp+0x18]
    0x2030ceb: mov    rbx,QWORD PTR [rsp+0x38]
    0x2030cf0: mov    r15,QWORD PTR [rsp+0x28]
    0x2030cf5: mov    rdi,rbp
    0x2030cf8: call   1eee130 <GameCore::AI::CultureAi::HasAnalyzedCivicTree() const@plt>
    0x2030cfd: test   al,al
    0x2030cff: je     2030d52
    0x2030d01: mov    rdi,r15
    0x2030d04: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2030d09: mov    rdi,rax
    0x2030d0c: call   1ed0390 <GameCore::Player::Instance::GetResearchAI()@plt>
    0x2030d11: mov    rdi,rax
    0x2030d14: call   1f032c0 <GameCore::AI::Research::HasAnalyzedTechTree() const@plt>
    0x2030d19: test   al,al
    0x2030d1b: je     2030dab
    0x2030d21: lea    rdi,[rbp+0x150]
    0x2030d28: mov    BYTE PTR [rsp+0x8],0x1
    0x2030d2d: lea    rsi,[rsp+0x8]
    0x2030d32: call   1f7ca80 <FAutoVariable<bool, GameCore::AI::CultureAi>::operator=(bool&&)@plt>
    0x2030d37: add    rbp,0x438
    0x2030d3e: lea    rdx,[rip+0xdd0e60]        # 2e01ba5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x375>
    0x2030d45: mov    rdi,rbx
    0x2030d48: mov    rsi,rbp
    0x2030d4b: call   1f5f3f0 <GameCore::AI::GlobalAi::SubmitJob(Platform::Job&, char const*)@plt>
    0x2030d50: jmp    2030dab
    0x2030d52: lea    rsi,[rbp+0x400]
    0x2030d59: lea    rdx,[rip+0xdd0e5a]        # 2e01bba <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x38a>
    0x2030d60: mov    rdi,rbx
    0x2030d63: call   1f5f3f0 <GameCore::AI::GlobalAi::SubmitJob(Platform::Job&, char const*)@plt>
    0x2030d68: lea    rdi,[rbp+0x370]
    0x2030d6f: call   1f00c10 <FAutoVariable<GameCore::AI::CultureAi_GreatWorks, GameCore::AI::CultureAi>::edit()@plt>
    0x2030d74: lea    rdx,[rip+0xdd0e53]        # 2e01bce <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x39e>
    0x2030d7b: mov    rdi,rbx
    0x2030d7e: mov    rsi,rax
    0x2030d81: call   1f5f3f0 <GameCore::AI::GlobalAi::SubmitJob(Platform::Job&, char const*)@plt>
    0x2030d86: lea    rsi,[rbp+0x4a8]
    0x2030d8d: lea    rdx,[rip+0xdd0e59]        # 2e01bed <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x3bd>
    0x2030d94: mov    rdi,rbx
    0x2030d97: call   1f5f3f0 <GameCore::AI::GlobalAi::SubmitJob(Platform::Job&, char const*)@plt>
    0x2030d9c: add    rbp,0x470
    0x2030da3: mov    rdi,rbp
    0x2030da6: call   1e038b0 <GameCore::AI::ResolutionAnalyzer::Execute(unsigned int)@plt>
    0x2030dab: mov    rdi,rbx
    0x2030dae: call   1f564d0 <GameCore::AI::GlobalAi::RunJobs()@plt>
    0x2030db3: mov    rdi,r14
    0x2030db6: call   1ec3120 <std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>::operator()() const@plt>
    0x2030dbb: add    rsp,0x58
    0x2030dbf: pop    rbx
    0x2030dc0: pop    r12
    0x2030dc2: pop    r13
    0x2030dc4: pop    r14
    0x2030dc6: pop    r15
    0x2030dc8: pop    rbp
    0x2030dc9: ret
    */
    throw "TODO: reconstruct 0x2030810";
}
// XP2 pending 0x20307c0
bool GameCore::AI::CultureAi::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    /* XP2 assembly
    0x20307c0: push   r14
    0x20307c2: push   rbx
    0x20307c3: push   rax
    0x20307c4: mov    r14,rsi
    0x20307c7: mov    rbx,rdi
    0x20307ca: mov    rdi,r14
    0x20307cd: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x20307d2: mov    rcx,QWORD PTR [rax]
    0x20307d5: mov    rdi,rax
    0x20307d8: mov    rsi,rbx
    0x20307db: call   QWORD PTR [rcx+0x80]
    0x20307e1: test   al,al
    0x20307e3: je     2030803
    0x20307e5: add    rbx,0x220
    0x20307ec: mov    rdi,rbx
    0x20307ef: call   1f5f3a0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x20307f4: mov    rdi,rax
    0x20307f7: mov    rsi,r14
    0x20307fa: call   1e06740 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Control::Handle const&)@plt>
    0x20307ff: mov    al,0x1
    0x2030801: jmp    2030805
    0x2030803: xor    eax,eax
    0x2030805: add    rsp,0x8
    0x2030809: pop    rbx
    0x203080a: pop    r14
    0x203080c: ret
    */
    throw "TODO: reconstruct 0x20307c0";
}
// XP2 pending 0x2031500
void GameCore::AI::CultureAi::QueueNextCivic(GameCore::CivicTypes completedCivic) {
    /* XP2 assembly
    0x2031500: push   rbp
    0x2031501: push   r15
    0x2031503: push   r14
    0x2031505: push   r13
    0x2031507: push   r12
    0x2031509: push   rbx
    0x203150a: sub    rsp,0xa8
    0x2031511: mov    ebp,esi
    0x2031513: mov    r13,rdi
    0x2031516: lea    rbx,[r13+0x98]
    0x203151d: mov    rdi,rbx
    0x2031520: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2031525: mov    rdi,rax
    0x2031528: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x203152d: test   al,al
    0x203152f: jne    203179b
    0x2031535: mov    rdi,rbx
    0x2031538: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x203153d: mov    rdi,rax
    0x2031540: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x2031545: test   al,al
    0x2031547: jne    203179b
    0x203154d: mov    QWORD PTR [rsp+0x10],rbx
    0x2031552: mov    rdi,rbx
    0x2031555: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x203155a: mov    rdi,rax
    0x203155d: call   1ebd660 <GameCore::Player::Instance::EditCulture()@plt>
    0x2031562: mov    QWORD PTR [rsp+0x8],rax
    0x2031567: add    r13,0x4f8
    0x203156e: mov    rdi,r13
    0x2031571: call   1e31740 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2031576: mov    rbx,rax
    0x2031579: mov    rdi,r13
    0x203157c: call   1e6ae60 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2031581: mov    r14,rax
    0x2031584: mov    DWORD PTR [rsp+0x18],ebp
    0x2031588: cmp    rbx,r14
    0x203158b: mov    DWORD PTR [rsp+0x4],ebp
    0x203158f: je     20315d6
    0x2031591: mov    r15,rbx
    0x2031594: add    r15,0x50
    0x2031598: cmp    r15,r14
    0x203159b: je     20315d6
    0x203159d: lea    r12,[rsp+0x18]
    0x20315a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20315b0: mov    rdi,r12
    0x20315b3: mov    rsi,rbx
    0x20315b6: mov    rdx,r15
    0x20315b9: call   2031880 <GameCore::AI::CultureAi::QueueNextCivic(GameCore::CivicTypes)::$_1::operator()(GameCore::AI::CivicAnalysis const&, GameCore::AI::CivicAnalysis const&) const>
    0x20315be: mov    rbp,r15
    0x20315c1: test   al,al
    0x20315c3: jne    20315c8
    0x20315c5: mov    rbp,rbx
    0x20315c8: add    r15,0x50
    0x20315cc: mov    rbx,rbp
    0x20315cf: cmp    r14,r15
    0x20315d2: jne    20315b0
    0x20315d4: jmp    20315d9
    0x20315d6: mov    rbp,rbx
    0x20315d9: mov    rdi,r13
    0x20315dc: call   1e6ae60 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20315e1: cmp    rbp,rax
    0x20315e4: mov    rbx,QWORD PTR [rsp+0x8]
    0x20315e9: je     203162a
    0x20315eb: mov    rdi,rbp
    0x20315ee: call   1e27060 <GameCore::AI::CivicAnalysis::NextCivicNeeded() const@plt>
    0x20315f3: mov    rdi,rbx
    0x20315f6: mov    esi,eax
    0x20315f8: call   1e04830 <GameCore::Player::Culture::CanProgress(GameCore::CivicTypes) const@plt>
    0x20315fd: test   al,al
    0x20315ff: je     203162a
    0x2031601: mov    rdi,rbx
    0x2031604: call   1f99020 <GameCore::Player::Culture::EditCivicQueue()@plt>
    0x2031609: mov    rbx,rax
    0x203160c: mov    rdi,rbp
    0x203160f: call   1e27060 <GameCore::AI::CivicAnalysis::NextCivicNeeded() const@plt>
    0x2031614: mov    DWORD PTR [rsp+0x18],eax
    0x2031618: lea    rsi,[rsp+0x18]
    0x203161d: mov    rdi,rbx
    0x2031620: call   1e734d0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::PushBack(GameCore::CivicTypes const&)@plt>
    0x2031625: jmp    203179b
    0x203162a: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x203162f: mov    rdi,rax
    0x2031632: call   1f1c6d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::GetCount() const@plt>
    0x2031637: mov    r14d,eax
    0x203163a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x203163f: mov    rdx,QWORD PTR [rip+0x1aeb002]        # 3b1c648 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)+0x1b37408>
    0x2031646: lea    rdi,[rsp+0x90]
    0x203164e: xor    ecx,ecx
    0x2031650: mov    rsi,rax
    0x2031653: call   1f03f80 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short> fastdelegate::MakeDelegate<GameCore::Game::Instance, GameCore::Game::Instance, unsigned short, char const*, unsigned short>(GameCore::Game::Instance*, unsigned short (GameCore::Game::Instance::*)(unsigned short, char const*))@plt>
    0x2031658: lea    rbp,[rsp+0x18]
    0x203165d: mov    rdi,rbp
    0x2031660: call   1f19a00 <GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::WeightedVector()@plt>
    0x2031665: mov    rdi,rbp
    0x2031668: mov    esi,r14d
    0x203166b: call   1e62300 <GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::reserve(unsigned int)@plt>
    0x2031670: test   r14d,r14d
    0x2031673: jle    20316b8
    0x2031675: xor    ebp,ebp
    0x2031677: lea    r15,[rsp+0x18]
    0x203167c: mov    r13,rsp
    0x203167f: nop
    0x2031680: mov    DWORD PTR [rsp],ebp
    0x2031683: mov    rdi,rbx
    0x2031686: mov    esi,ebp
    0x2031688: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x203168d: test   al,al
    0x203168f: jne    20316b0
    0x2031691: mov    esi,DWORD PTR [rsp]
    0x2031694: mov    rdi,rbx
    0x2031697: call   1e04830 <GameCore::Player::Culture::CanProgress(GameCore::CivicTypes) const@plt>
    0x203169c: test   al,al
    0x203169e: je     20316b0
    0x20316a0: mov    edx,0x1
    0x20316a5: mov    rdi,r15
    0x20316a8: mov    rsi,r13
    0x20316ab: call   1eb9260 <GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::push_back(GameCore::CivicTypes const&, int)@plt>
    0x20316b0: add    ebp,0x1
    0x20316b3: cmp    ebp,r14d
    0x20316b6: jl     2031680
    0x20316b8: lea    rdi,[rsp+0x18]
    0x20316bd: call   1ebac20 <GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::size() const@plt>
    0x20316c2: test   eax,eax
    0x20316c4: jle    2031791
    0x20316ca: lea    rdx,[rip+0xdd052f]        # 2e01c00 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x3d0>
    0x20316d1: lea    rdi,[rsp+0x18]
    0x20316d6: lea    rsi,[rsp+0x90]
    0x20316de: call   1ed30c0 <GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::ChooseAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)@plt>
    0x20316e3: mov    DWORD PTR [rsp],eax
    0x20316e6: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x20316eb: mov    rcx,QWORD PTR [rax]
    0x20316ee: mov    esi,0xbbf4c665
    0x20316f3: mov    rdi,rax
    0x20316f6: call   QWORD PTR [rcx+0x48]
    0x20316f9: mov    rbx,rax
    0x20316fc: test   rbx,rbx
    0x20316ff: je     203177c
    0x2031701: mov    rax,QWORD PTR [rbx]
    0x2031704: mov    rdi,rbx
    0x2031707: call   QWORD PTR [rax+0x38]
    0x203170a: cmp    DWORD PTR [rsp+0x4],0xffffffff
    0x203170f: setne  cl
    0x2031712: and    cl,al
    0x2031714: cmp    cl,0x1
    0x2031717: jne    203177c
    0x2031719: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x203171e: mov    rbp,rax
    0x2031721: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2031726: mov    rdi,rax
    0x2031729: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x203172e: mov    r14d,eax
    0x2031731: mov    rax,QWORD PTR [rbx]
    0x2031734: mov    r15,QWORD PTR [rax+0x10]
    0x2031738: mov    rdi,QWORD PTR [rsp+0x10]
    0x203173d: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2031742: mov    rdi,rax
    0x2031745: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x203174a: mov    r12d,eax
    0x203174d: mov    rdi,rbp
    0x2031750: mov    esi,DWORD PTR [rsp+0x4]
    0x2031754: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x2031759: mov    rdi,rax
    0x203175c: call   1e2ccc0 <GameCore::Definition::Civic::GetCivicType() const@plt>
    0x2031761: mov    rbp,rax
    0x2031764: lea    rsi,[rip+0xdd04a9]        # 2e01c14 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x3e4>
    0x203176b: xor    eax,eax
    0x203176d: mov    rdi,rbx
    0x2031770: mov    edx,r14d
    0x2031773: mov    ecx,r12d
    0x2031776: mov    r8,rbp
    0x2031779: call   r15
    0x203177c: mov    rdi,QWORD PTR [rsp+0x8]
    0x2031781: call   1f99020 <GameCore::Player::Culture::EditCivicQueue()@plt>
    0x2031786: mov    rsi,rsp
    0x2031789: mov    rdi,rax
    0x203178c: call   1e734d0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::PushBack(GameCore::CivicTypes const&)@plt>
    0x2031791: lea    rdi,[rsp+0x18]
    0x2031796: call   1f67110 <GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::~WeightedVector()@plt>
    0x203179b: add    rsp,0xa8
    0x20317a2: pop    rbx
    0x20317a3: pop    r12
    0x20317a5: pop    r13
    0x20317a7: pop    r14
    0x20317a9: pop    r15
    0x20317ab: pop    rbp
    0x20317ac: ret
    0x20317ad: jmp    20317b7
    0x20317af: jmp    20317b7
    0x20317b1: jmp    20317b7
    0x20317b3: jmp    20317b7
    0x20317b5: jmp    20317b7
    0x20317b7: mov    rbx,rax
    0x20317ba: lea    rdi,[rsp+0x18]
    0x20317bf: call   1f67110 <GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 10>::~WeightedVector()@plt>
    0x20317c4: mov    rdi,rbx
    0x20317c7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2031500";
}
// XP2 pending 0x20300c0
void GameCore::AI::CultureAi::PurchaseAndSlotPolicies(GameCore::CivicTypes completedCivic) {
    /* XP2 assembly
    0x20300c0: push   rbp
    0x20300c1: push   r15
    0x20300c3: push   r14
    0x20300c5: push   r13
    0x20300c7: push   r12
    0x20300c9: push   rbx
    0x20300ca: sub    rsp,0xd8
    0x20300d1: mov    ebp,esi
    0x20300d3: mov    rbx,rdi
    0x20300d6: lea    r13,[rbx+0x98]
    0x20300dd: mov    rdi,r13
    0x20300e0: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x20300e5: mov    rdi,rax
    0x20300e8: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x20300ed: test   al,al
    0x20300ef: jne    203078d
    0x20300f5: mov    rdi,r13
    0x20300f8: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x20300fd: mov    rdi,rax
    0x2030100: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2030105: test   al,al
    0x2030107: je     203078d
    0x203010d: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2030112: mov    rcx,QWORD PTR [rax]
    0x2030115: mov    esi,0xbbf4c665
    0x203011a: mov    rdi,rax
    0x203011d: call   QWORD PTR [rcx+0x48]
    0x2030120: mov    QWORD PTR [rsp+0x18],rax
    0x2030125: test   rax,rax
    0x2030128: mov    QWORD PTR [rsp+0x28],rbx
    0x203012d: je     20301b9
    0x2030133: mov    rdi,QWORD PTR [rsp+0x18]
    0x2030138: mov    rax,QWORD PTR [rdi]
    0x203013b: call   QWORD PTR [rax+0x38]
    0x203013e: cmp    ebp,0xffffffff
    0x2030141: je     20301b9
    0x2030143: test   al,al
    0x2030145: je     20301b9
    0x2030147: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x203014c: mov    rbx,rax
    0x203014f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2030154: mov    rdi,rax
    0x2030157: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x203015c: mov    r14d,eax
    0x203015f: mov    r12,QWORD PTR [rsp+0x18]
    0x2030164: mov    rax,QWORD PTR [r12]
    0x2030168: mov    rax,QWORD PTR [rax+0x10]
    0x203016c: mov    QWORD PTR [rsp+0x30],rax
    0x2030171: mov    rdi,r13
    0x2030174: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2030179: mov    rdi,rax
    0x203017c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2030181: mov    r15d,eax
    0x2030184: mov    rdi,rbx
    0x2030187: mov    esi,ebp
    0x2030189: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x203018e: mov    rdi,rax
    0x2030191: call   1e2ccc0 <GameCore::Definition::Civic::GetCivicType() const@plt>
    0x2030196: mov    rbp,rax
    0x2030199: lea    rsi,[rip+0xdd1a96]        # 2e01c36 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x406>
    0x20301a0: xor    eax,eax
    0x20301a2: mov    rdi,r12
    0x20301a5: mov    edx,r14d
    0x20301a8: mov    ecx,r15d
    0x20301ab: mov    rbx,QWORD PTR [rsp+0x28]
    0x20301b0: mov    r8,rbp
    0x20301b3: call   QWORD PTR [rsp+0x30]
    0x20301b7: jmp    20301c2
    0x20301b9: cmp    ebp,0xffffffff
    0x20301bc: je     203027d
    0x20301c2: lea    r14,[rbx+0x520]
    0x20301c9: mov    rdi,r14
    0x20301cc: call   1f4dba0 <Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20301d1: mov    rbp,rax
    0x20301d4: mov    rdi,r14
    0x20301d7: call   1e71f60 <Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20301dc: mov    r15,rax
    0x20301df: cmp    rbp,r15
    0x20301e2: je     2030213
    0x20301e4: mov    rbx,rbp
    0x20301e7: add    rbx,0x50
    0x20301eb: cmp    rbx,r15
    0x20301ee: je     2030213
    0x20301f0: mov    rdi,rbp
    0x20301f3: mov    rsi,rbx
    0x20301f6: call   2031980 <GameCore::AI::CultureAi::PurchaseAndSlotPolicies(GameCore::CivicTypes)::$_2::operator()(GameCore::AI::PolicyAnalysis const&, GameCore::AI::PolicyAnalysis const&) const>
    0x20301fb: mov    r12,rbx
    0x20301fe: test   al,al
    0x2030200: jne    2030205
    0x2030202: mov    r12,rbp
    0x2030205: add    rbx,0x50
    0x2030209: mov    rbp,r12
    0x203020c: cmp    r15,rbx
    0x203020f: jne    20301f0
    0x2030211: jmp    2030216
    0x2030213: mov    r12,rbp
    0x2030216: mov    rdi,r14
    0x2030219: call   1e71f60 <Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x203021e: cmp    r12,rax
    0x2030221: mov    rbx,QWORD PTR [rsp+0x28]
    0x2030226: je     2030259
    0x2030228: lea    r14,[rsp+0x78]
    0x203022d: mov    rdi,r14
    0x2030230: mov    rsi,r12
    0x2030233: call   1e9fe30 <GameCore::AI::PolicyAnalysis::Value() const@plt>
    0x2030238: lea    rbp,[rsp+0x80]
    0x2030240: xor    esi,esi
    0x2030242: mov    rdi,rbp
    0x2030245: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x203024a: mov    rdi,r14
    0x203024d: mov    rsi,rbp
    0x2030250: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2030255: test   al,al
    0x2030257: je     203027d
    0x2030259: mov    BYTE PTR [rsp+0x80],0x1
    0x2030261: add    rbx,0x358
    0x2030268: lea    rsi,[rsp+0x80]
    0x2030270: mov    rdi,rbx
    0x2030273: call   1f7ca80 <FAutoVariable<bool, GameCore::AI::CultureAi>::operator=(bool&&)@plt>
    0x2030278: jmp    203078d
    0x203027d: cmp    BYTE PTR [rbx+0x4e0],0x0
    0x2030284: jne    203078d
    0x203028a: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x203028f: mov    QWORD PTR [rsp+0x10],rax
    0x2030294: mov    rdi,rax
    0x2030297: call   1e68150 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::GetCount() const@plt>
    0x203029c: mov    ebp,eax
    0x203029e: lea    rdi,[rsp+0x40]
    0x20302a3: xor    esi,esi
    0x20302a5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20302aa: mov    QWORD PTR [rsp+0x48],r13
    0x20302af: mov    rdi,r13
    0x20302b2: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x20302b7: mov    rdi,rax
    0x20302ba: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x20302bf: lea    rdi,[rsp+0x50]
    0x20302c4: mov    rsi,rax
    0x20302c7: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x20302cc: mov    BYTE PTR [rbx+0x4e0],0x1
    0x20302d3: mov    rdi,rbx
    0x20302d6: call   1f90a20 <GameCore::AI::CultureAi::GetCulture()@plt>
    0x20302db: test   ebp,ebp
    0x20302dd: jle    20303ee
    0x20302e3: lea    rcx,[rbx+0x5c8]
    0x20302ea: mov    QWORD PTR [rsp+0x38],rcx
    0x20302ef: mov    ecx,ebp
    0x20302f1: mov    QWORD PTR [rsp+0x30],rcx
    0x20302f6: mov    r12d,0xffffffff
    0x20302fc: xor    ebp,ebp
    0x20302fe: lea    r13,[rsp+0x80]
    0x2030306: cs nop WORD PTR [rax+rax*1+0x0]
    0x2030310: mov    rdi,rax
    0x2030313: mov    esi,ebp
    0x2030315: call   1fb4d60 <GameCore::Player::Culture::CanChangeGovernment(GameCore::GovernmentTypes) const@plt>
    0x203031a: test   al,al
    0x203031c: jne    2030339
    0x203031e: mov    rdi,rbx
    0x2030321: call   1f90a20 <GameCore::AI::CultureAi::GetCulture()@plt>
    0x2030326: mov    rdi,rax
    0x2030329: call   1eac820 <GameCore::Player::Culture::GetCurrentGovernment() const@plt>
    0x203032e: mov    eax,eax
    0x2030330: cmp    rbp,rax
    0x2030333: jne    20303d5
    0x2030339: mov    rdi,QWORD PTR [rsp+0x10]
    0x203033e: mov    esi,ebp
    0x2030340: call   1f527e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::At(unsigned int) const@plt>
    0x2030345: mov    r14d,r12d
    0x2030348: lea    r12,[rsp+0x70]
    0x203034d: mov    rdi,r12
    0x2030350: lea    rsi,[rsp+0x50]
    0x2030355: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x203035a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x203035f: mov    rdi,rax
    0x2030362: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2030367: xor    esi,esi
    0x2030369: mov    rdi,rax
    0x203036c: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x2030371: mov    ebx,eax
    0x2030373: mov    rdi,QWORD PTR [rsp+0x48]
    0x2030378: call   1f374d0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator*()@plt>
    0x203037d: mov    r15,rax
    0x2030380: mov    rdi,QWORD PTR [rsp+0x38]
    0x2030385: mov    rsi,rbp
    0x2030388: call   1f9f920 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x203038d: mov    QWORD PTR [rsp],rax
    0x2030391: xor    ecx,ecx
    0x2030393: mov    rdi,r13
    0x2030396: mov    esi,ebp
    0x2030398: mov    rdx,r12
    0x203039b: mov    r12d,r14d
    0x203039e: mov    r8d,ebx
    0x20303a1: mov    r9,r15
    0x20303a4: call   1f245c0 <GameCore::AI::ValueManager::Value(GameCore::GovernmentTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x20303a9: cmp    r12d,0xffffffff
    0x20303ad: je     20303c0
    0x20303af: mov    rdi,r13
    0x20303b2: lea    rsi,[rsp+0x40]
    0x20303b7: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20303bc: test   al,al
    0x20303be: je     20303d0
    0x20303c0: lea    rdi,[rsp+0x40]
    0x20303c5: mov    rsi,r13
    0x20303c8: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x20303cd: mov    r12d,ebp
    0x20303d0: mov    rbx,QWORD PTR [rsp+0x28]
    0x20303d5: add    rbp,0x1
    0x20303d9: mov    rdi,rbx
    0x20303dc: call   1f90a20 <GameCore::AI::CultureAi::GetCulture()@plt>
    0x20303e1: cmp    QWORD PTR [rsp+0x30],rbp
    0x20303e6: jne    2030310
    0x20303ec: jmp    20303f4
    0x20303ee: mov    r12d,0xffffffff
    0x20303f4: mov    rdi,rax
    0x20303f7: call   1eac820 <GameCore::Player::Culture::GetCurrentGovernment() const@plt>
    0x20303fc: cmp    r12d,eax
    0x20303ff: je     20304cf
    0x2030405: mov    rbp,QWORD PTR [rsp+0x48]
    0x203040a: mov    rdi,rbp
    0x203040d: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2030412: mov    rdi,rax
    0x2030415: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x203041a: lea    rbx,[rsp+0x80]
    0x2030422: mov    edx,0x1
    0x2030427: xor    r8d,r8d
    0x203042a: mov    rdi,rbx
    0x203042d: mov    esi,eax
    0x203042f: mov    ecx,r12d
    0x2030432: call   1f3acf0 <GameCore::Messages::CivicsCommand::CivicsCommand(GameCore::PlayerTypes, GameCore::Messages::CivicsCommand::CivicsCommandType, int, int)@plt>
    0x2030437: mov    rdi,rbx
    0x203043a: call   1e758d0 <GameCore::Messages::CivicsCommand::Execute() const@plt>
    0x203043f: cmp    QWORD PTR [rsp+0x18],0x0
    0x2030445: je     20304bd
    0x2030447: mov    rdi,QWORD PTR [rsp+0x18]
    0x203044c: mov    rax,QWORD PTR [rdi]
    0x203044f: call   QWORD PTR [rax+0x38]
    0x2030452: test   al,al
    0x2030454: je     20304bd
    0x2030456: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x203045b: mov    rbx,rax
    0x203045e: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2030463: mov    rdi,rax
    0x2030466: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x203046b: mov    r14d,eax
    0x203046e: mov    rax,QWORD PTR [rsp+0x18]
    0x2030473: mov    rax,QWORD PTR [rax]
    0x2030476: mov    r15,QWORD PTR [rax+0x10]
    0x203047a: mov    rdi,rbp
    0x203047d: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2030482: mov    rdi,rax
    0x2030485: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x203048a: mov    r13d,eax
    0x203048d: mov    rdi,rbx
    0x2030490: mov    esi,r12d
    0x2030493: call   1f527e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::At(unsigned int) const@plt>
    0x2030498: mov    rdi,rax
    0x203049b: call   1f2c3c0 <GameCore::Definition::Government::GetGovernmentType() const@plt>
    0x20304a0: mov    rbp,rax
    0x20304a3: lea    rsi,[rip+0xdd17a8]        # 2e01c52 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x422>
    0x20304aa: xor    eax,eax
    0x20304ac: mov    rdi,QWORD PTR [rsp+0x18]
    0x20304b1: mov    edx,r14d
    0x20304b4: mov    ecx,r13d
    0x20304b7: mov    r8,rbp
    0x20304ba: call   r15
    0x20304bd: lea    rdi,[rsp+0x80]
    0x20304c5: call   1e4e6e0 <GameCore::Messages::CivicsCommand::~CivicsCommand()@plt>
    0x20304ca: mov    rbx,QWORD PTR [rsp+0x28]
    0x20304cf: mov    rdi,rbx
    0x20304d2: call   1f90a20 <GameCore::AI::CultureAi::GetCulture()@plt>
    0x20304d7: mov    rdi,rax
    0x20304da: call   1fb89b0 <GameCore::Player::Culture::GetNumPolicySlots() const@plt>
    0x20304df: mov    ebx,eax
    0x20304e1: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x20304e6: mov    rdi,rax
    0x20304e9: call   1e16a70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::GetCount() const@plt>
    0x20304ee: mov    DWORD PTR [rsp+0x44],eax
    0x20304f2: mov    DWORD PTR [rsp+0x5c],ebx
    0x20304f6: test   ebx,ebx
    0x20304f8: jle    2030781
    0x20304fe: mov    rax,QWORD PTR [rsp+0x28]
    0x2030503: lea    r14,[rax+0x520]
    0x203050a: mov    r15d,DWORD PTR [rsp+0x44]
    0x203050f: lea    r12,[rsp+0x20]
    0x2030514: lea    r13,[rsp+0x68]
    0x2030519: xor    ebp,ebp
    0x203051b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2030520: mov    rbx,QWORD PTR [rsp+0x28]
    0x2030525: mov    rdi,rbx
    0x2030528: call   1f90a20 <GameCore::AI::CultureAi::GetCulture()@plt>
    0x203052d: mov    rdi,rax
    0x2030530: mov    DWORD PTR [rsp+0x30],ebp
    0x2030534: mov    esi,ebp
    0x2030536: call   1fb8ab0 <GameCore::Player::Culture::GetSlotPolicy(int) const@plt>
    0x203053b: cmp    eax,0xffffffff
    0x203053e: mov    DWORD PTR [rsp+0x38],eax
    0x2030542: je     20305a0
    0x2030544: movsxd rsi,eax
    0x2030547: mov    rdi,r14
    0x203054a: mov    ebp,eax
    0x203054c: call   1e2fc60 <Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2030551: mov    rdi,r12
    0x2030554: mov    rsi,rax
    0x2030557: call   1e9fe30 <GameCore::AI::PolicyAnalysis::Value() const@plt>
    0x203055c: mov    rdi,rbx
    0x203055f: call   1f90a20 <GameCore::AI::CultureAi::GetCulture()@plt>
    0x2030564: mov    rdi,rax
    0x2030567: mov    esi,ebp
    0x2030569: call   1fb94d8 <GameCore::Player::Culture::IsPolicyObsolete(GameCore::PolicyTypes) const@plt>
    0x203056e: mov    DWORD PTR [rsp+0x10],ebp
    0x2030572: test   al,al
    0x2030574: je     203058b
    0x2030576: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x203057e: mov    esi,0xffffffff
    0x2030583: mov    rdi,r12
    0x2030586: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x203058b: cmp    DWORD PTR [rsp+0x44],0x0
    0x2030590: jg     20305c0
    0x2030592: jmp    2030672
    0x2030597: nop    WORD PTR [rax+rax*1+0x0]
    0x20305a0: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x20305a8: mov    esi,0xffffffff
    0x20305ad: mov    rdi,r12
    0x20305b0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20305b5: cmp    DWORD PTR [rsp+0x44],0x0
    0x20305ba: jle    2030672
    0x20305c0: xor    ebx,ebx
    0x20305c2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20305d0: mov    rdi,r14
    0x20305d3: mov    rsi,rbx
    0x20305d6: call   1e2fc60 <Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x20305db: mov    rdi,r13
    0x20305de: mov    rsi,rax
    0x20305e1: call   1e9fe30 <GameCore::AI::PolicyAnalysis::Value() const@plt>
    0x20305e6: mov    rdi,r13
    0x20305e9: mov    rsi,r12
    0x20305ec: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x20305f1: test   al,al
    0x20305f3: je     2030665
    0x20305f5: mov    r12,QWORD PTR [rsp+0x28]
    0x20305fa: mov    rdi,r12
    0x20305fd: call   1f90a20 <GameCore::AI::CultureAi::GetCulture()@plt>
    0x2030602: mov    rdi,rax
    0x2030605: mov    esi,ebx
    0x2030607: mov    edx,DWORD PTR [rsp+0x30]
    0x203060b: call   1e643e0 <GameCore::Player::Culture::CanSlotPolicy(GameCore::PolicyTypes, int) const@plt>
    0x2030610: test   al,al
    0x2030612: je     2030660
    0x2030614: mov    rdi,r12
    0x2030617: call   1f90a20 <GameCore::AI::CultureAi::GetCulture()@plt>
    0x203061c: mov    rdi,rax
    0x203061f: mov    esi,ebx
    0x2030621: call   1fb94d8 <GameCore::Player::Culture::IsPolicyObsolete(GameCore::PolicyTypes) const@plt>
    0x2030626: test   al,al
    0x2030628: lea    r12,[rsp+0x20]
    0x203062d: jne    2030665
    0x203062f: mov    rdi,r14
    0x2030632: mov    rsi,rbx
    0x2030635: call   1e2fc60 <Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x203063a: lea    rbp,[rsp+0x80]
    0x2030642: mov    rdi,rbp
    0x2030645: mov    rsi,rax
    0x2030648: call   1e9fe30 <GameCore::AI::PolicyAnalysis::Value() const@plt>
    0x203064d: mov    rdi,r12
    0x2030650: mov    rsi,rbp
    0x2030653: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2030658: mov    eax,ebx
    0x203065a: mov    DWORD PTR [rsp+0x10],eax
    0x203065e: jmp    2030665
    0x2030660: lea    r12,[rsp+0x20]
    0x2030665: add    rbx,0x1
    0x2030669: cmp    r15,rbx
    0x203066c: jne    20305d0
    0x2030672: cmp    DWORD PTR [rsp+0x10],0xffffffff
    0x2030677: lea    rbx,[rsp+0x80]
    0x203067f: je     2030770
    0x2030685: mov    eax,DWORD PTR [rsp+0x38]
    0x2030689: cmp    DWORD PTR [rsp+0x10],eax
    0x203068d: je     20306c6
    0x203068f: mov    rdi,QWORD PTR [rsp+0x48]
    0x2030694: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2030699: mov    rdi,rax
    0x203069c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20306a1: xor    edx,edx
    0x20306a3: mov    rdi,rbx
    0x20306a6: mov    esi,eax
    0x20306a8: mov    ecx,DWORD PTR [rsp+0x10]
    0x20306ac: mov    r8d,DWORD PTR [rsp+0x30]
    0x20306b1: call   1f3acf0 <GameCore::Messages::CivicsCommand::CivicsCommand(GameCore::PlayerTypes, GameCore::Messages::CivicsCommand::CivicsCommandType, int, int)@plt>
    0x20306b6: mov    rdi,rbx
    0x20306b9: call   1e758d0 <GameCore::Messages::CivicsCommand::Execute() const@plt>
    0x20306be: mov    rdi,rbx
    0x20306c1: call   1e4e6e0 <GameCore::Messages::CivicsCommand::~CivicsCommand()@plt>
    0x20306c6: cmp    QWORD PTR [rsp+0x18],0x0
    0x20306cc: je     2030770
    0x20306d2: mov    rdi,QWORD PTR [rsp+0x18]
    0x20306d7: mov    rax,QWORD PTR [rdi]
    0x20306da: call   QWORD PTR [rax+0x38]
    0x20306dd: test   al,al
    0x20306df: je     2030770
    0x20306e5: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x20306ea: mov    rbx,rax
    0x20306ed: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20306f2: mov    rdi,rax
    0x20306f5: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20306fa: mov    DWORD PTR [rsp+0x38],eax
    0x20306fe: mov    r12,QWORD PTR [rsp+0x18]
    0x2030703: mov    rax,QWORD PTR [r12]
    0x2030707: mov    rax,QWORD PTR [rax+0x10]
    0x203070b: mov    QWORD PTR [rsp+0x60],rax
    0x2030710: mov    rdi,QWORD PTR [rsp+0x48]
    0x2030715: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x203071a: mov    rdi,rax
    0x203071d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2030722: mov    DWORD PTR [rsp+0x58],eax
    0x2030726: mov    rdi,rbx
    0x2030729: mov    esi,DWORD PTR [rsp+0x10]
    0x203072d: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x2030732: mov    rdi,rax
    0x2030735: call   1ed1190 <GameCore::Definition::Policy::GetPolicyType() const@plt>
    0x203073a: mov    QWORD PTR [rsp+0x10],rax
    0x203073f: lea    rdi,[rsp+0x20]
    0x2030744: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2030749: mov    ebx,eax
    0x203074b: xor    eax,eax
    0x203074d: mov    rdi,r12
    0x2030750: lea    r12,[rsp+0x20]
    0x2030755: lea    rsi,[rip+0xdd1514]        # 2e01c70 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x440>
    0x203075c: mov    edx,DWORD PTR [rsp+0x38]
    0x2030760: mov    ecx,DWORD PTR [rsp+0x58]
    0x2030764: mov    r8,QWORD PTR [rsp+0x10]
    0x2030769: mov    r9d,ebx
    0x203076c: call   QWORD PTR [rsp+0x60]
    0x2030770: mov    ebp,DWORD PTR [rsp+0x30]
    0x2030774: add    ebp,0x1
    0x2030777: cmp    ebp,DWORD PTR [rsp+0x5c]
    0x203077b: jl     2030520
    0x2030781: mov    rax,QWORD PTR [rsp+0x28]
    0x2030786: mov    BYTE PTR [rax+0x4e0],0x0
    0x203078d: add    rsp,0xd8
    0x2030794: pop    rbx
    0x2030795: pop    r12
    0x2030797: pop    r13
    0x2030799: pop    r14
    0x203079b: pop    r15
    0x203079d: pop    rbp
    0x203079e: ret
    0x203079f: jmp    20307a5
    0x20307a1: jmp    20307a5
    0x20307a3: jmp    20307a5
    0x20307a5: mov    rbx,rax
    0x20307a8: lea    rdi,[rsp+0x80]
    0x20307b0: call   1e4e6e0 <GameCore::Messages::CivicsCommand::~CivicsCommand()@plt>
    0x20307b5: mov    rdi,rbx
    0x20307b8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20300c0";
}
// XP2 pending 0x2030df0
void GameCore::AI::CultureAi::OnEmergencyStarts(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergency, int startingTurn) {
    /* XP2 assembly
    0x2030df0: push   rbp
    0x2030df1: push   r15
    0x2030df3: push   r14
    0x2030df5: push   r13
    0x2030df7: push   r12
    0x2030df9: push   rbx
    0x2030dfa: sub    rsp,0x18
    0x2030dfe: mov    ebx,edx
    0x2030e00: mov    QWORD PTR [rsp],rdi
    0x2030e04: call   1f1b9a0 <GameCore::Definitions::GetEmergencyAllianceDefinitions()@plt>
    0x2030e09: mov    rdi,rax
    0x2030e0c: mov    esi,ebx
    0x2030e0e: call   1e71cf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::At(unsigned int) const@plt>
    0x2030e13: mov    rbx,rax
    0x2030e16: call   1e32a90 <GameCore::Definitions::GetEmergencyAlliance_XP2Definitions()@plt>
    0x2030e1b: mov    rbp,rax
    0x2030e1e: mov    rdi,rbx
    0x2030e21: call   1e325c0 <GameCore::Definition::EmergencyAlliance::GetEmergencyTypeHash() const@plt>
    0x2030e26: mov    rdi,rbp
    0x2030e29: mov    esi,eax
    0x2030e2b: call   1efb480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::Find(unsigned int) const@plt>
    0x2030e30: test   rax,rax
    0x2030e33: je     2030f3a
    0x2030e39: mov    rdi,rax
    0x2030e3c: call   1eaf360 <GameCore::Definition::EmergencyAlliance_XP2::GetDiscussionCollectionReference() const@plt>
    0x2030e41: mov    rbp,rax
    0x2030e44: mov    rdi,rbp
    0x2030e47: call   1e05250 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion>::begin() const@plt>
    0x2030e4c: mov    rbx,rax
    0x2030e4f: mov    rdi,rbp
    0x2030e52: call   1f8dd10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion>::end() const@plt>
    0x2030e57: mov    QWORD PTR [rsp+0x8],rax
    0x2030e5c: cmp    rbx,rax
    0x2030e5f: je     2030f3a
    0x2030e65: mov    rax,QWORD PTR [rsp]
    0x2030e69: lea    r12,[rax+0x298]
    0x2030e70: lea    r13,[rsp+0x10]
    0x2030e75: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2030e80: mov    rdi,QWORD PTR [rbx]
    0x2030e83: call   1ecab70 <GameCore::Definition::Discussion::GetCollectionIndex() const@plt>
    0x2030e88: mov    rdi,QWORD PTR [rsp]
    0x2030e8c: mov    esi,eax
    0x2030e8e: call   1e8e170 <GameCore::AI::CultureAi::IsDiscussionFavored(GameCore::DiscussionTypes) const@plt>
    0x2030e93: test   al,al
    0x2030e95: je     2030f2b
    0x2030e9b: mov    rdi,QWORD PTR [rbx]
    0x2030e9e: call   1e77ff0 <GameCore::Definition::Discussion::GetAiChangeCollectionReference() const@plt>
    0x2030ea3: mov    r14,rax
    0x2030ea6: mov    rdi,r14
    0x2030ea9: call   1f99c30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::begin() const@plt>
    0x2030eae: mov    rbp,rax
    0x2030eb1: mov    rdi,r14
    0x2030eb4: call   1f92f70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::end() const@plt>
    0x2030eb9: mov    r14,rax
    0x2030ebc: cmp    rbp,r14
    0x2030ebf: je     2030f2b
    0x2030ec1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2030ed0: mov    rdi,QWORD PTR [rbp+0x0]
    0x2030ed4: call   1f35170 <GameCore::Definition::CongressAiChange::GetPseudoYieldReference() const@plt>
    0x2030ed9: test   rax,rax
    0x2030edc: je     2030f22
    0x2030ede: mov    rdi,QWORD PTR [rbp+0x0]
    0x2030ee2: call   1e03720 <GameCore::Definition::CongressAiChange::GetValue() const@plt>
    0x2030ee7: mov    rdi,r13
    0x2030eea: mov    esi,eax
    0x2030eec: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2030ef1: mov    rdi,r12
    0x2030ef4: call   1f3d980 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x2030ef9: mov    r15,rax
    0x2030efc: mov    rdi,QWORD PTR [rbp+0x0]
    0x2030f00: call   1f35170 <GameCore::Definition::CongressAiChange::GetPseudoYieldReference() const@plt>
    0x2030f05: mov    rdi,rax
    0x2030f08: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x2030f0d: mov    esi,eax
    0x2030f0f: mov    rdi,r15
    0x2030f12: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2030f17: mov    rdi,rax
    0x2030f1a: mov    rsi,r13
    0x2030f1d: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x2030f22: add    rbp,0x8
    0x2030f26: cmp    r14,rbp
    0x2030f29: jne    2030ed0
    0x2030f2b: add    rbx,0x8
    0x2030f2f: cmp    rbx,QWORD PTR [rsp+0x8]
    0x2030f34: jne    2030e80
    0x2030f3a: add    rsp,0x18
    0x2030f3e: pop    rbx
    0x2030f3f: pop    r12
    0x2030f41: pop    r13
    0x2030f43: pop    r14
    0x2030f45: pop    r15
    0x2030f47: pop    rbp
    0x2030f48: ret
    */
    throw "TODO: reconstruct 0x2030df0";
}
// XP2 pending 0x2030f50
void GameCore::AI::CultureAi::OnEmergencyEnds(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergency, int startingTurn) {
    /* XP2 assembly
    0x2030f50: push   rbp
    0x2030f51: push   r15
    0x2030f53: push   r14
    0x2030f55: push   r13
    0x2030f57: push   r12
    0x2030f59: push   rbx
    0x2030f5a: sub    rsp,0x18
    0x2030f5e: mov    ebx,edx
    0x2030f60: mov    QWORD PTR [rsp],rdi
    0x2030f64: call   1f1b9a0 <GameCore::Definitions::GetEmergencyAllianceDefinitions()@plt>
    0x2030f69: mov    rdi,rax
    0x2030f6c: mov    esi,ebx
    0x2030f6e: call   1e71cf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance>::At(unsigned int) const@plt>
    0x2030f73: mov    rbx,rax
    0x2030f76: call   1e32a90 <GameCore::Definitions::GetEmergencyAlliance_XP2Definitions()@plt>
    0x2030f7b: mov    rbp,rax
    0x2030f7e: mov    rdi,rbx
    0x2030f81: call   1e325c0 <GameCore::Definition::EmergencyAlliance::GetEmergencyTypeHash() const@plt>
    0x2030f86: mov    rdi,rbp
    0x2030f89: mov    esi,eax
    0x2030f8b: call   1efb480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::EmergencyAlliance_XP2>::Find(unsigned int) const@plt>
    0x2030f90: test   rax,rax
    0x2030f93: je     203109a
    0x2030f99: mov    rdi,rax
    0x2030f9c: call   1eaf360 <GameCore::Definition::EmergencyAlliance_XP2::GetDiscussionCollectionReference() const@plt>
    0x2030fa1: mov    rbp,rax
    0x2030fa4: mov    rdi,rbp
    0x2030fa7: call   1e05250 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion>::begin() const@plt>
    0x2030fac: mov    rbx,rax
    0x2030faf: mov    rdi,rbp
    0x2030fb2: call   1f8dd10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion>::end() const@plt>
    0x2030fb7: mov    QWORD PTR [rsp+0x8],rax
    0x2030fbc: cmp    rbx,rax
    0x2030fbf: je     203109a
    0x2030fc5: mov    rax,QWORD PTR [rsp]
    0x2030fc9: lea    r12,[rax+0x298]
    0x2030fd0: lea    r13,[rsp+0x10]
    0x2030fd5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2030fe0: mov    rdi,QWORD PTR [rbx]
    0x2030fe3: call   1ecab70 <GameCore::Definition::Discussion::GetCollectionIndex() const@plt>
    0x2030fe8: mov    rdi,QWORD PTR [rsp]
    0x2030fec: mov    esi,eax
    0x2030fee: call   1e8e170 <GameCore::AI::CultureAi::IsDiscussionFavored(GameCore::DiscussionTypes) const@plt>
    0x2030ff3: test   al,al
    0x2030ff5: je     203108b
    0x2030ffb: mov    rdi,QWORD PTR [rbx]
    0x2030ffe: call   1e77ff0 <GameCore::Definition::Discussion::GetAiChangeCollectionReference() const@plt>
    0x2031003: mov    r14,rax
    0x2031006: mov    rdi,r14
    0x2031009: call   1f99c30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::begin() const@plt>
    0x203100e: mov    rbp,rax
    0x2031011: mov    rdi,r14
    0x2031014: call   1f92f70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::end() const@plt>
    0x2031019: mov    r14,rax
    0x203101c: cmp    rbp,r14
    0x203101f: je     203108b
    0x2031021: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2031030: mov    rdi,QWORD PTR [rbp+0x0]
    0x2031034: call   1f35170 <GameCore::Definition::CongressAiChange::GetPseudoYieldReference() const@plt>
    0x2031039: test   rax,rax
    0x203103c: je     2031082
    0x203103e: mov    rdi,QWORD PTR [rbp+0x0]
    0x2031042: call   1e03720 <GameCore::Definition::CongressAiChange::GetValue() const@plt>
    0x2031047: mov    rdi,r13
    0x203104a: mov    esi,eax
    0x203104c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2031051: mov    rdi,r12
    0x2031054: call   1f3d980 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::CultureAi>::edit()@plt>
    0x2031059: mov    r15,rax
    0x203105c: mov    rdi,QWORD PTR [rbp+0x0]
    0x2031060: call   1f35170 <GameCore::Definition::CongressAiChange::GetPseudoYieldReference() const@plt>
    0x2031065: mov    rdi,rax
    0x2031068: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x203106d: mov    esi,eax
    0x203106f: mov    rdi,r15
    0x2031072: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2031077: mov    rdi,rax
    0x203107a: mov    rsi,r13
    0x203107d: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x2031082: add    rbp,0x8
    0x2031086: cmp    r14,rbp
    0x2031089: jne    2031030
    0x203108b: add    rbx,0x8
    0x203108f: cmp    rbx,QWORD PTR [rsp+0x8]
    0x2031094: jne    2030fe0
    0x203109a: add    rsp,0x18
    0x203109e: pop    rbx
    0x203109f: pop    r12
    0x20310a1: pop    r13
    0x20310a3: pop    r14
    0x20310a5: pop    r15
    0x20310a7: pop    rbp
    0x20310a8: ret
    */
    throw "TODO: reconstruct 0x2030f50";
}
// XP2 pending 0x2031270
void GameCore::AI::CultureAi::LogPolicyScores() {
    /* XP2 assembly
    0x2031270: push   rbp
    0x2031271: push   r15
    0x2031273: push   r14
    0x2031275: push   r13
    0x2031277: push   r12
    0x2031279: push   rbx
    0x203127a: sub    rsp,0x48
    0x203127e: mov    QWORD PTR [rsp],rdi
    0x2031282: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2031287: mov    rcx,QWORD PTR [rax]
    0x203128a: mov    esi,0xbbf4c665
    0x203128f: mov    rdi,rax
    0x2031292: call   QWORD PTR [rcx+0x48]
    0x2031295: mov    QWORD PTR [rsp+0x18],rax
    0x203129a: test   rax,rax
    0x203129d: je     20314c5
    0x20312a3: mov    rdi,QWORD PTR [rsp+0x18]
    0x20312a8: mov    rax,QWORD PTR [rdi]
    0x20312ab: call   QWORD PTR [rax+0x38]
    0x20312ae: test   al,al
    0x20312b0: je     20314c5
    0x20312b6: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x20312bb: mov    rbx,rax
    0x20312be: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x20312c3: mov    QWORD PTR [rsp+0x38],rax
    0x20312c8: mov    QWORD PTR [rsp+0x28],rbx
    0x20312cd: mov    rdi,rbx
    0x20312d0: call   1e16a70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::GetCount() const@plt>
    0x20312d5: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x20312da: mov    rdi,rax
    0x20312dd: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x20312e2: mov    DWORD PTR [rsp+0xc],eax
    0x20312e6: mov    rax,QWORD PTR [rsp]
    0x20312ea: lea    rbx,[rax+0x4f8]
    0x20312f1: mov    rdi,rbx
    0x20312f4: call   1e31740 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20312f9: mov    rbp,rax
    0x20312fc: mov    rdi,rbx
    0x20312ff: call   1e6ae60 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2031304: mov    QWORD PTR [rsp+0x40],rax
    0x2031309: cmp    rbp,rax
    0x203130c: je     20313d9
    0x2031312: mov    rax,QWORD PTR [rsp]
    0x2031316: lea    rax,[rax+0x98]
    0x203131d: mov    QWORD PTR [rsp+0x30],rax
    0x2031322: mov    r12,QWORD PTR [rsp+0x18]
    0x2031327: nop    WORD PTR [rax+rax*1+0x0]
    0x2031330: mov    rdi,rbp
    0x2031333: call   1fa1ec0 <GameCore::AI::CivicAnalysis::TurnsNeeded() const@plt>
    0x2031338: test   eax,eax
    0x203133a: js     20313ca
    0x2031340: mov    rax,QWORD PTR [r12]
    0x2031344: mov    r15,QWORD PTR [rax+0x10]
    0x2031348: mov    rdi,QWORD PTR [rsp+0x30]
    0x203134d: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2031352: mov    rdi,rax
    0x2031355: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x203135a: mov    r13d,eax
    0x203135d: mov    rdi,rbp
    0x2031360: call   1f56140 <GameCore::AI::CivicAnalysis::GoalCivic() const@plt>
    0x2031365: mov    rdi,QWORD PTR [rsp+0x38]
    0x203136a: mov    esi,eax
    0x203136c: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x2031371: mov    rdi,rax
    0x2031374: call   1e2ccc0 <GameCore::Definition::Civic::GetCivicType() const@plt>
    0x2031379: mov    r14,rax
    0x203137c: lea    rbx,[rsp+0x8]
    0x2031381: mov    rdi,rbx
    0x2031384: mov    rsi,rbp
    0x2031387: call   1eafeb0 <GameCore::AI::CivicAnalysis::Value() const@plt>
    0x203138c: mov    rdi,rbx
    0x203138f: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2031394: cvtss2sd xmm0,xmm0
    0x2031398: movsd  QWORD PTR [rsp+0x10],xmm0
    0x203139e: mov    rdi,rbp
    0x20313a1: call   1fa1ec0 <GameCore::AI::CivicAnalysis::TurnsNeeded() const@plt>
    0x20313a6: mov    ebx,eax
    0x20313a8: mov    al,0x1
    0x20313aa: mov    rdi,r12
    0x20313ad: lea    rsi,[rip+0xdd08d8]        # 2e01c8c <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x45c>
    0x20313b4: mov    r8,r14
    0x20313b7: mov    edx,DWORD PTR [rsp+0xc]
    0x20313bb: mov    ecx,r13d
    0x20313be: movsd  xmm0,QWORD PTR [rsp+0x10]
    0x20313c4: mov    r9d,ebx
    0x20313c7: call   r15
    0x20313ca: add    rbp,0x50
    0x20313ce: cmp    QWORD PTR [rsp+0x40],rbp
    0x20313d3: jne    2031330
    0x20313d9: mov    rax,QWORD PTR [rsp]
    0x20313dd: lea    rbx,[rax+0x520]
    0x20313e4: mov    rdi,rbx
    0x20313e7: call   1f4dba0 <Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x20313ec: mov    rbp,rax
    0x20313ef: mov    rdi,rbx
    0x20313f2: call   1e71f60 <Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x20313f7: mov    r12,rax
    0x20313fa: cmp    rbp,r12
    0x20313fd: je     20314c5
    0x2031403: add    QWORD PTR [rsp],0x98
    0x203140b: lea    r15,[rsp+0x20]
    0x2031410: mov    rdi,r15
    0x2031413: mov    rsi,rbp
    0x2031416: call   1e9fe30 <GameCore::AI::PolicyAnalysis::Value() const@plt>
    0x203141b: xor    esi,esi
    0x203141d: lea    rbx,[rsp+0x8]
    0x2031422: mov    rdi,rbx
    0x2031425: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x203142a: mov    rdi,r15
    0x203142d: mov    rsi,rbx
    0x2031430: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2031435: test   al,al
    0x2031437: je     20314b8
    0x2031439: mov    r15,QWORD PTR [rsp+0x18]
    0x203143e: mov    rax,QWORD PTR [r15]
    0x2031441: mov    rax,QWORD PTR [rax+0x10]
    0x2031445: mov    QWORD PTR [rsp+0x10],rax
    0x203144a: mov    rdi,QWORD PTR [rsp]
    0x203144e: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2031453: mov    rdi,rax
    0x2031456: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x203145b: mov    r14d,eax
    0x203145e: mov    rdi,rbp
    0x2031461: call   1f88660 <GameCore::AI::PolicyAnalysis::Policy() const@plt>
    0x2031466: mov    rdi,QWORD PTR [rsp+0x28]
    0x203146b: mov    esi,eax
    0x203146d: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x2031472: mov    rdi,rax
    0x2031475: call   1ed1190 <GameCore::Definition::Policy::GetPolicyType() const@plt>
    0x203147a: mov    r13,rax
    0x203147d: lea    rbx,[rsp+0x8]
    0x2031482: mov    rdi,rbx
    0x2031485: mov    rsi,rbp
    0x2031488: call   1e9fe30 <GameCore::AI::PolicyAnalysis::Value() const@plt>
    0x203148d: mov    rdi,rbx
    0x2031490: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2031495: cvtss2sd xmm0,xmm0
    0x2031499: mov    al,0x1
    0x203149b: mov    rdi,r15
    0x203149e: lea    r15,[rsp+0x20]
    0x20314a3: lea    rsi,[rip+0xdd07ff]        # 2e01ca9 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x479>
    0x20314aa: mov    edx,DWORD PTR [rsp+0xc]
    0x20314ae: mov    ecx,r14d
    0x20314b1: mov    r8,r13
    0x20314b4: call   QWORD PTR [rsp+0x10]
    0x20314b8: add    rbp,0x50
    0x20314bc: cmp    r12,rbp
    0x20314bf: jne    2031410
    0x20314c5: add    rsp,0x48
    0x20314c9: pop    rbx
    0x20314ca: pop    r12
    0x20314cc: pop    r13
    0x20314ce: pop    r14
    0x20314d0: pop    r15
    0x20314d2: pop    rbp
    0x20314d3: ret
    */
    throw "TODO: reconstruct 0x2031270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GreatWorkAnalyzer
// XP2 pending 0x203bca0
GameCore::AI::GreatWorkAnalyzer::~GreatWorkAnalyzer() {
    /* XP2 assembly
    0x203bca0: ud2
    */
    throw "TODO: reconstruct 0x203bca0";
}
// XP2 pending 0x202b520
GameCore::AI::GreatWorkAnalyzer::GreatWorkAnalyzer() {
    /* XP2 assembly
    0x202b520: push   rbx
    0x202b521: mov    rbx,rdi
    0x202b524: call   1f4b010 <Platform::Job::Job()@plt>
    0x202b529: mov    rax,QWORD PTR [rip+0x1aef068]        # 3b1a598 <vtable for GameCore::AI::GreatWorkAnalyzer+0x112900>
    0x202b530: add    rax,0x10
    0x202b534: mov    QWORD PTR [rbx],rax
    0x202b537: mov    QWORD PTR [rbx+0x28],0x0
    0x202b53f: mov    BYTE PTR [rbx+0x30],0x0
    0x202b543: pop    rbx
    0x202b544: ret
    */
    throw "TODO: reconstruct 0x202b520";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GreatWorkCollectionAnalysis
// XP2 pending 0x203d0f0
GameCore::AI::GreatWorkCollectionAnalysis::~GreatWorkCollectionAnalysis() {
    /* XP2 assembly
    0x203d0f0: push   rbx
    0x203d0f1: mov    rbx,rdi
    0x203d0f4: lea    rdi,[rbx+0x50]
    0x203d0f8: call   1f72b10 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x203d0fd: add    rbx,0x38
    0x203d101: mov    rdi,rbx
    0x203d104: pop    rbx
    0x203d105: jmp    1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x203d0f0";
}
// XP2 pending 0x203d2f0
GameCore::AI::GreatWorkCollectionAnalysis::GreatWorkCollectionAnalysis(const GameCore::AI::GreatWorkCollectionAnalysis &) {
    /* XP2 assembly
    0x203d2f0: push   r15
    0x203d2f2: push   r14
    0x203d2f4: push   rbx
    0x203d2f5: mov    r14,rsi
    0x203d2f8: mov    rbx,rdi
    0x203d2fb: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x203d300: mov    al,BYTE PTR [r14+0x10]
    0x203d304: mov    BYTE PTR [rbx+0x10],al
    0x203d307: mov    rax,QWORD PTR [r14+0x8]
    0x203d30b: mov    QWORD PTR [rbx+0x8],rax
    0x203d30f: lea    rdi,[rbx+0x18]
    0x203d313: lea    rsi,[r14+0x18]
    0x203d317: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x203d31c: mov    eax,DWORD PTR [r14+0x20]
    0x203d320: mov    DWORD PTR [rbx+0x20],eax
    0x203d323: lea    rdi,[rbx+0x28]
    0x203d327: lea    rsi,[r14+0x28]
    0x203d32b: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x203d330: mov    rax,QWORD PTR [r14+0x30]
    0x203d334: mov    QWORD PTR [rbx+0x30],rax
    0x203d338: lea    r15,[rbx+0x38]
    0x203d33c: lea    rsi,[r14+0x38]
    0x203d340: mov    rdi,r15
    0x203d343: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x203d348: lea    rdi,[rbx+0x50]
    0x203d34c: lea    rsi,[r14+0x50]
    0x203d350: call   1f6e9d0 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x203d355: mov    al,BYTE PTR [r14+0x68]
    0x203d359: mov    BYTE PTR [rbx+0x68],al
    0x203d35c: pop    rbx
    0x203d35d: pop    r14
    0x203d35f: pop    r15
    0x203d361: ret
    0x203d362: mov    rbx,rax
    0x203d365: mov    rdi,r15
    0x203d368: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x203d36d: mov    rdi,rbx
    0x203d370: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x203d2f0";
}
// XP2 pending 0x203d3f0
GameCore::AI::GreatWorkCollectionAnalysis::GreatWorkCollectionAnalysis(GameCore::AI::GreatWorkCollectionAnalysis &&) {
    /* XP2 assembly
    0x203d3f0: push   r15
    0x203d3f2: push   r14
    0x203d3f4: push   rbx
    0x203d3f5: mov    r14,rsi
    0x203d3f8: mov    rbx,rdi
    0x203d3fb: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x203d400: mov    al,BYTE PTR [r14+0x10]
    0x203d404: mov    BYTE PTR [rbx+0x10],al
    0x203d407: mov    rax,QWORD PTR [r14+0x8]
    0x203d40b: mov    QWORD PTR [rbx+0x8],rax
    0x203d40f: lea    rdi,[rbx+0x18]
    0x203d413: lea    rsi,[r14+0x18]
    0x203d417: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x203d41c: mov    eax,DWORD PTR [r14+0x20]
    0x203d420: mov    DWORD PTR [rbx+0x20],eax
    0x203d423: lea    rdi,[rbx+0x28]
    0x203d427: lea    rsi,[r14+0x28]
    0x203d42b: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x203d430: mov    rax,QWORD PTR [r14+0x30]
    0x203d434: mov    QWORD PTR [rbx+0x30],rax
    0x203d438: lea    r15,[rbx+0x38]
    0x203d43c: lea    rsi,[r14+0x38]
    0x203d440: mov    rdi,r15
    0x203d443: call   1f13020 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x203d448: lea    rdi,[rbx+0x50]
    0x203d44c: lea    rsi,[r14+0x50]
    0x203d450: call   1f8b2d0 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x203d455: mov    al,BYTE PTR [r14+0x68]
    0x203d459: mov    BYTE PTR [rbx+0x68],al
    0x203d45c: pop    rbx
    0x203d45d: pop    r14
    0x203d45f: pop    r15
    0x203d461: ret
    0x203d462: mov    rbx,rax
    0x203d465: mov    rdi,r15
    0x203d468: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x203d46d: mov    rdi,rbx
    0x203d470: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x203d3f0";
}
// XP2 pending 0x202af40
GameCore::AI::GreatWorkCollectionAnalysis::GreatWorkCollectionAnalysis() {
    /* XP2 assembly
    0x202af40: push   r14
    0x202af42: push   rbx
    0x202af43: push   rax
    0x202af44: mov    rbx,rdi
    0x202af47: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x202af4c: mov    QWORD PTR [rbx+0x8],0xffffffffffffffff
    0x202af54: mov    BYTE PTR [rbx+0x10],0x0
    0x202af58: lea    rdi,[rbx+0x18]
    0x202af5c: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x202af61: mov    DWORD PTR [rbx+0x20],0xffffffff
    0x202af68: lea    rdi,[rbx+0x28]
    0x202af6c: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x202af71: mov    QWORD PTR [rbx+0x30],0xffffffffffffffff
    0x202af79: lea    r14,[rbx+0x38]
    0x202af7d: mov    rdi,r14
    0x202af80: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202af85: lea    rdi,[rbx+0x50]
    0x202af89: call   1e92f20 <Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202af8e: mov    BYTE PTR [rbx+0x68],0x0
    0x202af92: add    rsp,0x8
    0x202af96: pop    rbx
    0x202af97: pop    r14
    0x202af99: ret
    0x202af9a: mov    rbx,rax
    0x202af9d: mov    rdi,r14
    0x202afa0: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202afa5: mov    rdi,rbx
    0x202afa8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x202af40";
}
// XP2 pending 0x202a540
AutoVariableString GameCore::AI::GreatWorkCollectionAnalysis::toString() const {
    /* XP2 assembly
    0x202a540: push   r14
    0x202a542: push   rbx
    0x202a543: push   rax
    0x202a544: mov    rbx,rsi
    0x202a547: mov    r14,rdi
    0x202a54a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x202a54f: mov    esi,0x40
    0x202a554: mov    rdi,r14
    0x202a557: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x202a55c: mov    rdi,rbx
    0x202a55f: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x202a564: mov    edx,eax
    0x202a566: mov    ecx,DWORD PTR [rbx+0x8]
    0x202a569: mov    r8d,DWORD PTR [rbx+0xc]
    0x202a56d: lea    rsi,[rip+0xdd7397]        # 2e0190b <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xdb>
    0x202a574: xor    eax,eax
    0x202a576: mov    rdi,r14
    0x202a579: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x202a57e: mov    rax,r14
    0x202a581: add    rsp,0x8
    0x202a585: pop    rbx
    0x202a586: pop    r14
    0x202a588: ret
    0x202a589: mov    rbx,rax
    0x202a58c: mov    rdi,r14
    0x202a58f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202a594: mov    rdi,rbx
    0x202a597: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x202a540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PolicyAnalysis
// XP2 pending 0x203bc00
GameCore::AI::PolicyAnalysis::~PolicyAnalysis() {
    /* XP2 assembly
    0x203bc00: push   rbx
    0x203bc01: mov    rbx,rdi
    0x203bc04: call   1e147b0 <Platform::Job::~Job()@plt>
    0x203bc09: mov    rdi,rbx
    0x203bc0c: pop    rbx
    0x203bc0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x203bc00";
}
// XP2 pending 0x203cf00
GameCore::AI::PolicyAnalysis & GameCore::AI::PolicyAnalysis::operator=(const GameCore::AI::PolicyAnalysis &) {
    /* XP2 assembly
    0x203cf00: push   r14
    0x203cf02: push   rbx
    0x203cf03: push   rax
    0x203cf04: mov    rbx,rsi
    0x203cf07: mov    r14,rdi
    0x203cf0a: call   1e8ae10 <Platform::Job::operator=(Platform::Job const&)@plt>
    0x203cf0f: movups xmm0,XMMWORD PTR [rbx+0x28]
    0x203cf13: movups xmm1,XMMWORD PTR [rbx+0x38]
    0x203cf17: movups XMMWORD PTR [r14+0x28],xmm0
    0x203cf1c: movups XMMWORD PTR [r14+0x38],xmm1
    0x203cf21: lea    rdi,[r14+0x48]
    0x203cf25: add    rbx,0x48
    0x203cf29: mov    rsi,rbx
    0x203cf2c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x203cf31: mov    rax,r14
    0x203cf34: add    rsp,0x8
    0x203cf38: pop    rbx
    0x203cf39: pop    r14
    0x203cf3b: ret
    */
    throw "TODO: reconstruct 0x203cf00";
}
// XP2 pending 0x2048f00
GameCore::AI::PolicyAnalysis::PolicyAnalysis(GameCore::AI::PolicyAnalysis &&) {
    /* XP2 assembly
    0x2048f00: push   r14
    0x2048f02: push   rbx
    0x2048f03: push   rax
    0x2048f04: mov    rbx,rsi
    0x2048f07: mov    r14,rdi
    0x2048f0a: call   1ea7950 <Platform::Job::Job(Platform::Job const&)@plt>
    0x2048f0f: mov    rax,QWORD PTR [rip+0x1ac5472]        # 3b0e388 <vtable for GameCore::AI::PolicyAnalysis+0x106cd8>
    0x2048f16: add    rax,0x10
    0x2048f1a: mov    QWORD PTR [r14],rax
    0x2048f1d: movups xmm0,XMMWORD PTR [rbx+0x28]
    0x2048f21: movups xmm1,XMMWORD PTR [rbx+0x38]
    0x2048f25: movups XMMWORD PTR [r14+0x38],xmm1
    0x2048f2a: movups XMMWORD PTR [r14+0x28],xmm0
    0x2048f2f: lea    rdi,[r14+0x48]
    0x2048f33: add    rbx,0x48
    0x2048f37: mov    rsi,rbx
    0x2048f3a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2048f3f: add    rsp,0x8
    0x2048f43: pop    rbx
    0x2048f44: pop    r14
    0x2048f46: ret
    0x2048f47: mov    rbx,rax
    0x2048f4a: mov    rdi,r14
    0x2048f4d: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2048f52: mov    rdi,rbx
    0x2048f55: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2048f00";
}
// XP2 pending 0x20525b0
GameCore::AI::PolicyAnalysis::PolicyAnalysis(const GameCore::AI::PolicyAnalysis &) {
    /* XP2 assembly
    0x20525b0: push   r14
    0x20525b2: push   rbx
    0x20525b3: push   rax
    0x20525b4: mov    rbx,rsi
    0x20525b7: mov    r14,rdi
    0x20525ba: call   1ea7950 <Platform::Job::Job(Platform::Job const&)@plt>
    0x20525bf: mov    rax,QWORD PTR [rip+0x1abbdc2]        # 3b0e388 <vtable for GameCore::AI::PolicyAnalysis+0x106cd8>
    0x20525c6: add    rax,0x10
    0x20525ca: mov    QWORD PTR [r14],rax
    0x20525cd: movups xmm0,XMMWORD PTR [rbx+0x28]
    0x20525d1: movups xmm1,XMMWORD PTR [rbx+0x38]
    0x20525d5: movups XMMWORD PTR [r14+0x38],xmm1
    0x20525da: movups XMMWORD PTR [r14+0x28],xmm0
    0x20525df: lea    rdi,[r14+0x48]
    0x20525e3: add    rbx,0x48
    0x20525e7: mov    rsi,rbx
    0x20525ea: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20525ef: add    rsp,0x8
    0x20525f3: pop    rbx
    0x20525f4: pop    r14
    0x20525f6: ret
    0x20525f7: mov    rbx,rax
    0x20525fa: mov    rdi,r14
    0x20525fd: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2052602: mov    rdi,rbx
    0x2052605: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x20525b0";
}
// XP2 pending 0x202afb0
GameCore::AI::PolicyAnalysis::PolicyAnalysis() {
    /* XP2 assembly
    0x202afb0: push   r14
    0x202afb2: push   rbx
    0x202afb3: push   rax
    0x202afb4: mov    rbx,rdi
    0x202afb7: call   1f4b010 <Platform::Job::Job()@plt>
    0x202afbc: mov    rax,QWORD PTR [rip+0x1ae33c5]        # 3b0e388 <vtable for GameCore::AI::PolicyAnalysis+0x106cd8>
    0x202afc3: add    rax,0x10
    0x202afc7: mov    QWORD PTR [rbx],rax
    0x202afca: mov    DWORD PTR [rbx+0x28],0xffffffff
    0x202afd1: mov    WORD PTR [rbx+0x30],0x0
    0x202afd7: mov    QWORD PTR [rbx+0x34],0xffffffffffffffff
    0x202afdf: mov    QWORD PTR [rbx+0x40],0x0
    0x202afe7: lea    rdi,[rbx+0x48]
    0x202afeb: mov    esi,0xffffffff
    0x202aff0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202aff5: add    rsp,0x8
    0x202aff9: pop    rbx
    0x202affa: pop    r14
    0x202affc: ret
    0x202affd: mov    r14,rax
    0x202b000: mov    rdi,rbx
    0x202b003: call   1e147b0 <Platform::Job::~Job()@plt>
    0x202b008: mov    rdi,r14
    0x202b00b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x202afb0";
}
// XP2 pending 0x20379e0
GameCore::FixedPoint GameCore::AI::PolicyAnalysis::Value() const {
    /* XP2 assembly
    0x20379e0: push   rbx
    0x20379e1: mov    rbx,rdi
    0x20379e4: add    rsi,0x48
    0x20379e8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20379ed: mov    rax,rbx
    0x20379f0: pop    rbx
    0x20379f1: ret
    */
    throw "TODO: reconstruct 0x20379e0";
}
// XP2 pending 0x2028880
void GameCore::AI::PolicyAnalysis::Initialize(GameCore::PolicyTypes policy, const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x2028880: push   rbp
    0x2028881: push   r15
    0x2028883: push   r14
    0x2028885: push   rbx
    0x2028886: push   rax
    0x2028887: mov    r14,rdx
    0x202888a: mov    ebp,esi
    0x202888c: mov    rbx,rdi
    0x202888f: cmp    ebp,0xffffffff
    0x2028892: je     2028922
    0x2028898: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x202889d: mov    rdi,rax
    0x20288a0: mov    esi,ebp
    0x20288a2: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x20288a7: mov    r15,rax
    0x20288aa: mov    DWORD PTR [rbx+0x28],ebp
    0x20288ad: mov    rdi,r15
    0x20288b0: call   1f77df0 <GameCore::Definition::Policy::GetSlotReference() const@plt>
    0x20288b5: mov    rdi,rax
    0x20288b8: call   1e31510 <GameCore::Definition::GovernmentSlot::GetCollectionIndex() const@plt>
    0x20288bd: mov    DWORD PTR [rbx+0x2c],eax
    0x20288c0: test   r15,r15
    0x20288c3: je     202892c
    0x20288c5: call   1f5c3d0 <GameCore::Definitions::GetPolicy_XP1Definitions()@plt>
    0x20288ca: mov    rbp,rax
    0x20288cd: mov    rdi,r15
    0x20288d0: call   1f40060 <GameCore::Definition::Policy::GetTypeHash() const@plt>
    0x20288d5: mov    rdi,rbp
    0x20288d8: mov    esi,eax
    0x20288da: call   1ed55c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy_XP1>::Find(unsigned int) const@plt>
    0x20288df: mov    r15,rax
    0x20288e2: test   r15,r15
    0x20288e5: je     202892c
    0x20288e7: mov    rdi,r15
    0x20288ea: call   1e9cf30 <GameCore::Definition::Policy_XP1::IsRequiresDarkAge() const@plt>
    0x20288ef: mov    BYTE PTR [rbx+0x30],al
    0x20288f2: mov    rdi,r15
    0x20288f5: call   1f86e40 <GameCore::Definition::Policy_XP1::IsRequiresGoldenAge() const@plt>
    0x20288fa: mov    BYTE PTR [rbx+0x31],al
    0x20288fd: mov    rdi,r15
    0x2028900: call   1f2f4e0 <GameCore::Definition::Policy_XP1::GetMinimumGameEraReference() const@plt>
    0x2028905: mov    rdi,rax
    0x2028908: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x202890d: mov    DWORD PTR [rbx+0x34],eax
    0x2028910: mov    rdi,r15
    0x2028913: call   1e62350 <GameCore::Definition::Policy_XP1::GetMaximumGameEraReference() const@plt>
    0x2028918: mov    rdi,rax
    0x202891b: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x2028920: jmp    202893e
    0x2028922: mov    DWORD PTR [rbx+0x28],ebp
    0x2028925: mov    DWORD PTR [rbx+0x2c],0xffffffff
    0x202892c: mov    WORD PTR [rbx+0x30],0x0
    0x2028932: mov    DWORD PTR [rbx+0x34],0xffffffff
    0x2028939: mov    eax,0xffffffff
    0x202893e: mov    DWORD PTR [rbx+0x38],eax
    0x2028941: mov    QWORD PTR [rbx+0x40],r14
    0x2028945: add    rsp,0x8
    0x2028949: pop    rbx
    0x202894a: pop    r14
    0x202894c: pop    r15
    0x202894e: pop    rbp
    0x202894f: ret
    */
    throw "TODO: reconstruct 0x2028880";
}
// XP2 pending 0x202b010
void GameCore::AI::PolicyAnalysis::Execute(const uint32 threadId) {
    /* XP2 assembly
    0x202b010: push   rbp
    0x202b011: push   r15
    0x202b013: push   r14
    0x202b015: push   r13
    0x202b017: push   r12
    0x202b019: push   rbx
    0x202b01a: sub    rsp,0x28
    0x202b01e: mov    rbx,rdi
    0x202b021: cmp    QWORD PTR [rbx+0x40],0x0
    0x202b026: je     202b21d
    0x202b02c: cmp    DWORD PTR [rbx+0x28],0xffffffff
    0x202b030: je     202b21d
    0x202b036: lea    r14,[rbx+0x48]
    0x202b03a: mov    ebp,0xffffffff
    0x202b03f: mov    esi,0xffffffff
    0x202b044: mov    rdi,r14
    0x202b047: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x202b04c: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x202b051: mov    esi,DWORD PTR [rbx+0x28]
    0x202b054: mov    rdi,rax
    0x202b057: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x202b05c: mov    rdi,rax
    0x202b05f: call   1e57aa0 <GameCore::Definition::Policy::GetPrereqCivicReference() const@plt>
    0x202b064: test   rax,rax
    0x202b067: je     202b08b
    0x202b069: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x202b06e: mov    esi,DWORD PTR [rbx+0x28]
    0x202b071: mov    rdi,rax
    0x202b074: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x202b079: mov    rdi,rax
    0x202b07c: call   1e57aa0 <GameCore::Definition::Policy::GetPrereqCivicReference() const@plt>
    0x202b081: mov    rdi,rax
    0x202b084: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x202b089: mov    ebp,eax
    0x202b08b: cmp    BYTE PTR [rbx+0x30],0x0
    0x202b08f: je     202b1c0
    0x202b095: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x202b09a: mov    esi,DWORD PTR [rbx+0x28]
    0x202b09d: mov    rdi,rax
    0x202b0a0: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x202b0a5: mov    rdi,QWORD PTR [rbx+0x40]
    0x202b0a9: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x202b0ae: lea    rdi,[rsp+0x8]
    0x202b0b3: mov    rsi,rax
    0x202b0b6: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x202b0bb: call   1f0c300 <GameCore::Definitions::GetEraDefinitions()@plt>
    0x202b0c0: mov    rbp,rax
    0x202b0c3: mov    rdi,QWORD PTR [rbx+0x40]
    0x202b0c7: call   1e03540 <GameCore::Player::Instance::GetEras() const@plt>
    0x202b0cc: mov    rdi,rax
    0x202b0cf: call   1e76e80 <GameCore::Player::Eras::GetGameEra() const@plt>
    0x202b0d4: mov    rdi,rbp
    0x202b0d7: mov    esi,eax
    0x202b0d9: call   1e4cae0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>::At(unsigned int) const@plt>
    0x202b0de: mov    rdi,rax
    0x202b0e1: call   1e563b0 <GameCore::Definition::Era::GetChronologyIndex() const@plt>
    0x202b0e6: mov    ebp,eax
    0x202b0e8: cmp    BYTE PTR [rbx+0x30],0x0
    0x202b0ec: je     202b107
    0x202b0ee: mov    rdi,QWORD PTR [rbx+0x40]
    0x202b0f2: call   1e03540 <GameCore::Player::Instance::GetEras() const@plt>
    0x202b0f7: mov    rdi,rax
    0x202b0fa: call   1e64440 <GameCore::Player::Eras::HasDarkAge() const@plt>
    0x202b0ff: test   al,al
    0x202b101: je     202b21d
    0x202b107: cmp    BYTE PTR [rbx+0x31],0x0
    0x202b10b: je     202b126
    0x202b10d: mov    rdi,QWORD PTR [rbx+0x40]
    0x202b111: call   1e03540 <GameCore::Player::Instance::GetEras() const@plt>
    0x202b116: mov    rdi,rax
    0x202b119: call   1e4c550 <GameCore::Player::Eras::HasGoldenAge() const@plt>
    0x202b11e: test   al,al
    0x202b120: je     202b21d
    0x202b126: mov    eax,DWORD PTR [rbx+0x34]
    0x202b129: test   eax,eax
    0x202b12b: js     202b135
    0x202b12d: cmp    ebp,eax
    0x202b12f: jl     202b21d
    0x202b135: mov    eax,DWORD PTR [rbx+0x38]
    0x202b138: test   eax,eax
    0x202b13a: js     202b144
    0x202b13c: cmp    ebp,eax
    0x202b13e: jg     202b21d
    0x202b144: mov    r12d,DWORD PTR [rbx+0x28]
    0x202b148: lea    r15,[rsp+0x10]
    0x202b14d: lea    rsi,[rsp+0x8]
    0x202b152: mov    rdi,r15
    0x202b155: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x202b15a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x202b15f: mov    rdi,rax
    0x202b162: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x202b167: xor    esi,esi
    0x202b169: mov    rdi,rax
    0x202b16c: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x202b171: mov    r13d,eax
    0x202b174: mov    rbp,QWORD PTR [rbx+0x40]
    0x202b178: mov    rdi,rbp
    0x202b17b: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x202b180: mov    rdi,rax
    0x202b183: call   1e2b2c0 <GameCore::AI::CultureAi::GetPolicyAnalyzers() const@plt>
    0x202b188: movsxd rsi,DWORD PTR [rbx+0x28]
    0x202b18c: mov    rdi,rax
    0x202b18f: call   1f40ef0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x202b194: mov    QWORD PTR [rsp],rax
    0x202b198: lea    rbx,[rsp+0x18]
    0x202b19d: xor    ecx,ecx
    0x202b19f: mov    esi,r12d
    0x202b1a2: mov    rdi,rbx
    0x202b1a5: mov    rdx,r15
    0x202b1a8: mov    r8d,r13d
    0x202b1ab: mov    r9,rbp
    0x202b1ae: call   1eb1790 <GameCore::AI::ValueManager::Value(GameCore::PolicyTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x202b1b3: mov    rdi,r14
    0x202b1b6: mov    rsi,rbx
    0x202b1b9: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202b1be: jmp    202b21d
    0x202b1c0: cmp    ebp,0xffffffff
    0x202b1c3: je     202b21d
    0x202b1c5: mov    rdi,QWORD PTR [rbx+0x40]
    0x202b1c9: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x202b1ce: mov    rdi,rax
    0x202b1d1: mov    esi,ebp
    0x202b1d3: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x202b1d8: test   al,al
    0x202b1da: jne    202b095
    0x202b1e0: mov    rdi,QWORD PTR [rbx+0x40]
    0x202b1e4: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x202b1e9: lea    r15,[rsp+0x20]
    0x202b1ee: mov    rdi,r15
    0x202b1f1: mov    rsi,rax
    0x202b1f4: mov    edx,ebp
    0x202b1f6: call   1ed2420 <GameCore::AI::CultureAi::CivicValue(GameCore::CivicTypes) const@plt>
    0x202b1fb: lea    rbp,[rsp+0x8]
    0x202b200: xor    esi,esi
    0x202b202: mov    rdi,rbp
    0x202b205: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202b20a: mov    rdi,r15
    0x202b20d: mov    rsi,rbp
    0x202b210: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x202b215: test   al,al
    0x202b217: je     202b095
    0x202b21d: add    rsp,0x28
    0x202b221: pop    rbx
    0x202b222: pop    r12
    0x202b224: pop    r13
    0x202b226: pop    r14
    0x202b228: pop    r15
    0x202b22a: pop    rbp
    0x202b22b: ret
    */
    throw "TODO: reconstruct 0x202b010";
}
// XP2 pending 0x203bbf0
GameCore::PolicyTypes GameCore::AI::PolicyAnalysis::Policy() const {
    /* XP2 assembly
    0x203bbf0: mov    eax,DWORD PTR [rdi+0x28]
    0x203bbf3: ret
    */
    throw "TODO: reconstruct 0x203bbf0";
}
// XP2 pending 0x203bd40
GameCore::GovernmentSlotTypes GameCore::AI::PolicyAnalysis::SlotType() const {
    /* XP2 assembly
    0x203bd40: mov    eax,DWORD PTR [rdi+0x2c]
    0x203bd43: ret
    */
    throw "TODO: reconstruct 0x203bd40";
}
// XP2 pending 0x202a5f0
AutoVariableString GameCore::AI::PolicyAnalysis::toString() const {
    /* XP2 assembly
    0x202a5f0: push   rbp
    0x202a5f1: push   r14
    0x202a5f3: push   rbx
    0x202a5f4: mov    rbx,rsi
    0x202a5f7: mov    r14,rdi
    0x202a5fa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x202a5ff: mov    esi,0x80
    0x202a604: mov    rdi,r14
    0x202a607: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x202a60c: mov    ebp,DWORD PTR [rbx+0x28]
    0x202a60f: add    rbx,0x48
    0x202a613: mov    rdi,rbx
    0x202a616: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x202a61b: cvtss2sd xmm0,xmm0
    0x202a61f: lea    rsi,[rip+0xdd7325]        # 2e0194b <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x11b>
    0x202a626: mov    al,0x1
    0x202a628: mov    rdi,r14
    0x202a62b: mov    edx,ebp
    0x202a62d: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x202a632: mov    rax,r14
    0x202a635: pop    rbx
    0x202a636: pop    r14
    0x202a638: pop    rbp
    0x202a639: ret
    0x202a63a: mov    rbx,rax
    0x202a63d: mov    rdi,r14
    0x202a640: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202a645: mov    rdi,rbx
    0x202a648: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x202a5f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::PolicyAnalyzer
// XP2 pending 0x203bc40
GameCore::AI::PolicyAnalyzer::~PolicyAnalyzer() {
    /* XP2 assembly
    0x203bc40: push   rbx
    0x203bc41: mov    rbx,rdi
    0x203bc44: call   1e147b0 <Platform::Job::~Job()@plt>
    0x203bc49: mov    rdi,rbx
    0x203bc4c: pop    rbx
    0x203bc4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x203bc40";
}
// XP2 pending 0x202b550
GameCore::AI::PolicyAnalyzer::PolicyAnalyzer() {
    /* XP2 assembly
    0x202b550: push   rbx
    0x202b551: mov    rbx,rdi
    0x202b554: call   1f4b010 <Platform::Job::Job()@plt>
    0x202b559: mov    rax,QWORD PTR [rip+0x1ae66e0]        # 3b11c40 <vtable for GameCore::AI::PolicyAnalyzer+0x10a540>
    0x202b560: add    rax,0x10
    0x202b564: mov    QWORD PTR [rbx],rax
    0x202b567: mov    QWORD PTR [rbx+0x28],0x0
    0x202b56f: mov    BYTE PTR [rbx+0x30],0x0
    0x202b573: pop    rbx
    0x202b574: ret
    */
    throw "TODO: reconstruct 0x202b550";
}
// XP2 pending 0x202b580
void GameCore::AI::PolicyAnalyzer::Initialize(Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers) {
    /* XP2 assembly
    0x202b580: mov    QWORD PTR [rdi+0x28],rsi
    0x202b584: ret
    */
    throw "TODO: reconstruct 0x202b580";
}
// XP2 pending 0x202b590
void GameCore::AI::PolicyAnalyzer::Execute(const uint32 nThreadID) {
    /* XP2 assembly
    0x202b590: push   rbp
    0x202b591: push   r15
    0x202b593: push   r14
    0x202b595: push   rbx
    0x202b596: push   rax
    0x202b597: mov    r15d,esi
    0x202b59a: mov    r14,rdi
    0x202b59d: mov    rbp,QWORD PTR [r14+0x28]
    0x202b5a1: test   rbp,rbp
    0x202b5a4: je     202b5e5
    0x202b5a6: mov    rdi,rbp
    0x202b5a9: call   1e47590 <Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202b5ae: mov    rbx,rax
    0x202b5b1: mov    rdi,rbp
    0x202b5b4: call   1fae1b0 <Types::Vector<GameCore::AI::PolicyAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202b5b9: mov    rbp,rax
    0x202b5bc: cmp    rbx,rbp
    0x202b5bf: je     202b5e5
    0x202b5c1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x202b5d0: mov    rax,QWORD PTR [rbx]
    0x202b5d3: mov    rdi,rbx
    0x202b5d6: mov    esi,r15d
    0x202b5d9: call   QWORD PTR [rax+0x10]
    0x202b5dc: add    rbx,0x50
    0x202b5e0: cmp    rbp,rbx
    0x202b5e3: jne    202b5d0
    0x202b5e5: mov    BYTE PTR [r14+0x30],0x1
    0x202b5ea: add    rsp,0x8
    0x202b5ee: pop    rbx
    0x202b5ef: pop    r14
    0x202b5f1: pop    r15
    0x202b5f3: pop    rbp
    0x202b5f4: ret
    */
    throw "TODO: reconstruct 0x202b590";
}
// XP2 pending 0x2036280
void GameCore::AI::PolicyAnalyzer::ResetTurn() {
    /* XP2 assembly
    0x2036280: mov    BYTE PTR [rdi+0x30],0x0
    0x2036284: ret
    */
    throw "TODO: reconstruct 0x2036280";
}
// XP2 pending 0x1fe7220
bool GameCore::AI::PolicyAnalyzer::IsUpdated() const {
    /* XP2 assembly
    0x1fe7220: mov    al,BYTE PTR [rdi+0x30]
    0x1fe7223: ret
    */
    throw "TODO: reconstruct 0x1fe7220";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ResolutionAnalysis
// XP2 pending 0x203d650
GameCore::AI::ResolutionAnalysis & GameCore::AI::ResolutionAnalysis::operator=(const GameCore::AI::ResolutionAnalysis &) {
    /* XP2 assembly
    0x203d650: push   r14
    0x203d652: push   rbx
    0x203d653: push   rax
    0x203d654: mov    rbx,rsi
    0x203d657: mov    r14,rdi
    0x203d65a: movups xmm0,XMMWORD PTR [rbx]
    0x203d65d: movups XMMWORD PTR [r14],xmm0
    0x203d661: lea    rdi,[r14+0x10]
    0x203d665: lea    rsi,[rbx+0x10]
    0x203d669: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x203d66e: mov    eax,DWORD PTR [rbx+0x14]
    0x203d671: mov    DWORD PTR [r14+0x14],eax
    0x203d675: lea    rdi,[r14+0x18]
    0x203d679: lea    rsi,[rbx+0x18]
    0x203d67d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x203d682: lea    rdi,[r14+0x1c]
    0x203d686: add    rbx,0x1c
    0x203d68a: mov    rsi,rbx
    0x203d68d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x203d692: mov    rax,r14
    0x203d695: add    rsp,0x8
    0x203d699: pop    rbx
    0x203d69a: pop    r14
    0x203d69c: ret
    */
    throw "TODO: reconstruct 0x203d650";
}
// XP2 pending 0x204a100
GameCore::AI::ResolutionAnalysis::ResolutionAnalysis(GameCore::AI::ResolutionAnalysis &&) {
    /* XP2 assembly
    0x204a100: push   r14
    0x204a102: push   rbx
    0x204a103: push   rax
    0x204a104: mov    r14,rsi
    0x204a107: mov    rbx,rdi
    0x204a10a: movups xmm0,XMMWORD PTR [r14]
    0x204a10e: movups XMMWORD PTR [rbx],xmm0
    0x204a111: lea    rdi,[rbx+0x10]
    0x204a115: lea    rsi,[r14+0x10]
    0x204a119: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x204a11e: mov    eax,DWORD PTR [r14+0x14]
    0x204a122: mov    DWORD PTR [rbx+0x14],eax
    0x204a125: lea    rdi,[rbx+0x18]
    0x204a129: lea    rsi,[r14+0x18]
    0x204a12d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x204a132: add    rbx,0x1c
    0x204a136: add    r14,0x1c
    0x204a13a: mov    rdi,rbx
    0x204a13d: mov    rsi,r14
    0x204a140: add    rsp,0x8
    0x204a144: pop    rbx
    0x204a145: pop    r14
    0x204a147: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x204a100";
}
// XP2 pending 0x20526b0
GameCore::AI::ResolutionAnalysis::ResolutionAnalysis(const GameCore::AI::ResolutionAnalysis &) {
    /* XP2 assembly
    0x20526b0: push   r14
    0x20526b2: push   rbx
    0x20526b3: push   rax
    0x20526b4: mov    r14,rsi
    0x20526b7: mov    rbx,rdi
    0x20526ba: movups xmm0,XMMWORD PTR [r14]
    0x20526be: movups XMMWORD PTR [rbx],xmm0
    0x20526c1: lea    rdi,[rbx+0x10]
    0x20526c5: lea    rsi,[r14+0x10]
    0x20526c9: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20526ce: mov    eax,DWORD PTR [r14+0x14]
    0x20526d2: mov    DWORD PTR [rbx+0x14],eax
    0x20526d5: lea    rdi,[rbx+0x18]
    0x20526d9: lea    rsi,[r14+0x18]
    0x20526dd: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x20526e2: add    rbx,0x1c
    0x20526e6: add    r14,0x1c
    0x20526ea: mov    rdi,rbx
    0x20526ed: mov    rsi,r14
    0x20526f0: add    rsp,0x8
    0x20526f4: pop    rbx
    0x20526f5: pop    r14
    0x20526f7: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    throw "TODO: reconstruct 0x20526b0";
}
// XP2 pending 0x202b270
GameCore::AI::ResolutionAnalysis::ResolutionAnalysis() {
    /* XP2 assembly
    0x202b270: push   rbx
    0x202b271: mov    rbx,rdi
    0x202b274: mov    DWORD PTR [rbx],0xffffffff
    0x202b27a: mov    QWORD PTR [rbx+0x8],0x0
    0x202b282: lea    rdi,[rbx+0x10]
    0x202b286: mov    esi,0xffffffff
    0x202b28b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202b290: mov    DWORD PTR [rbx+0x14],0xffffffff
    0x202b297: lea    rdi,[rbx+0x18]
    0x202b29b: xor    esi,esi
    0x202b29d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202b2a2: add    rbx,0x1c
    0x202b2a6: xor    esi,esi
    0x202b2a8: mov    rdi,rbx
    0x202b2ab: pop    rbx
    0x202b2ac: jmp    1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    */
    throw "TODO: reconstruct 0x202b270";
}
// XP2 pending 0x2037ab0
GameCore::FixedPoint GameCore::AI::ResolutionAnalysis::Value() const {
    /* XP2 assembly
    0x2037ab0: push   rbx
    0x2037ab1: mov    rbx,rdi
    0x2037ab4: add    rsi,0x10
    0x2037ab8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2037abd: mov    rax,rbx
    0x2037ac0: pop    rbx
    0x2037ac1: ret
    */
    throw "TODO: reconstruct 0x2037ab0";
}
// XP2 pending 0x2037ad0
int GameCore::AI::ResolutionAnalysis::BestOption() const {
    /* XP2 assembly
    0x2037ad0: mov    eax,DWORD PTR [rdi+0x14]
    0x2037ad3: ret
    */
    throw "TODO: reconstruct 0x2037ad0";
}
// XP2 pending 0x2028af0
void GameCore::AI::ResolutionAnalysis::Initialize(GameCore::ResolutionTypes resolution, const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x2028af0: push   rbp
    0x2028af1: push   r14
    0x2028af3: push   rbx
    0x2028af4: mov    r14,rdx
    0x2028af7: mov    ebp,esi
    0x2028af9: mov    rbx,rdi
    0x2028afc: cmp    ebp,0xffffffff
    0x2028aff: je     2028b10
    0x2028b01: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x2028b06: mov    rdi,rax
    0x2028b09: mov    esi,ebp
    0x2028b0b: call   1ef09f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::At(unsigned int) const@plt>
    0x2028b10: mov    DWORD PTR [rbx],ebp
    0x2028b12: mov    QWORD PTR [rbx+0x8],r14
    0x2028b16: lea    rdi,[rbx+0x10]
    0x2028b1a: xor    esi,esi
    0x2028b1c: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2028b21: mov    DWORD PTR [rbx+0x14],0xffffffff
    0x2028b28: lea    rdi,[rbx+0x18]
    0x2028b2c: xor    esi,esi
    0x2028b2e: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2028b33: add    rbx,0x1c
    0x2028b37: xor    esi,esi
    0x2028b39: mov    rdi,rbx
    0x2028b3c: pop    rbx
    0x2028b3d: pop    r14
    0x2028b3f: pop    rbp
    0x2028b40: jmp    1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    */
    throw "TODO: reconstruct 0x2028af0";
}
// XP2 pending 0x202b2c0
void GameCore::AI::ResolutionAnalysis::Execute() {
    /* XP2 assembly
    0x202b2c0: push   rbp
    0x202b2c1: push   r15
    0x202b2c3: push   r14
    0x202b2c5: push   r13
    0x202b2c7: push   r12
    0x202b2c9: push   rbx
    0x202b2ca: sub    rsp,0x28
    0x202b2ce: mov    rbx,rdi
    0x202b2d1: mov    rdi,QWORD PTR [rbx+0x8]
    0x202b2d5: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x202b2da: lea    r15,[rsp+0x20]
    0x202b2df: mov    rdi,r15
    0x202b2e2: mov    rsi,rax
    0x202b2e5: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x202b2ea: mov    ebp,DWORD PTR [rbx]
    0x202b2ec: lea    r14,[rsp+0x18]
    0x202b2f1: mov    rdi,r14
    0x202b2f4: mov    rsi,r15
    0x202b2f7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x202b2fc: mov    rax,QWORD PTR [rbx+0x8]
    0x202b300: mov    QWORD PTR [rsp],rax
    0x202b304: lea    r12,[rsp+0x8]
    0x202b309: mov    edx,0x1
    0x202b30e: xor    r8d,r8d
    0x202b311: mov    r9d,0x1e
    0x202b317: mov    esi,ebp
    0x202b319: mov    rdi,r12
    0x202b31c: mov    rcx,r14
    0x202b31f: call   1f19020 <GameCore::AI::ValueManager::Value(GameCore::ResolutionTypes, int, FixedPointT<8u>, int, int, GameCore::Player::Instance const&)@plt>
    0x202b324: lea    r14,[rbx+0x18]
    0x202b328: mov    rdi,r14
    0x202b32b: mov    rsi,r12
    0x202b32e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202b333: mov    ebp,DWORD PTR [rbx]
    0x202b335: lea    r12,[rsp+0x10]
    0x202b33a: mov    rdi,r12
    0x202b33d: mov    rsi,r15
    0x202b340: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x202b345: mov    rax,QWORD PTR [rbx+0x8]
    0x202b349: mov    QWORD PTR [rsp],rax
    0x202b34d: lea    r13,[rsp+0x8]
    0x202b352: mov    edx,0x2
    0x202b357: xor    r8d,r8d
    0x202b35a: mov    r9d,0x1e
    0x202b360: mov    esi,ebp
    0x202b362: mov    rdi,r13
    0x202b365: mov    rcx,r12
    0x202b368: call   1f19020 <GameCore::AI::ValueManager::Value(GameCore::ResolutionTypes, int, FixedPointT<8u>, int, int, GameCore::Player::Instance const&)@plt>
    0x202b36d: lea    r15,[rbx+0x1c]
    0x202b371: mov    rdi,r15
    0x202b374: mov    rsi,r13
    0x202b377: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202b37c: mov    rdi,QWORD PTR [rbx+0x8]
    0x202b380: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x202b385: mov    esi,DWORD PTR [rbx]
    0x202b387: mov    rdi,rax
    0x202b38a: call   1e93260 <GameCore::AI::CultureAi::IsResolutionFavored(GameCore::ResolutionTypes) const@plt>
    0x202b38f: test   al,al
    0x202b391: je     202b39c
    0x202b393: mov    DWORD PTR [rbx+0x14],0x1
    0x202b39a: jmp    202b3ef
    0x202b39c: mov    rdi,QWORD PTR [rbx+0x8]
    0x202b3a0: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x202b3a5: mov    esi,DWORD PTR [rbx]
    0x202b3a7: mov    rdi,rax
    0x202b3aa: call   1ec4640 <GameCore::AI::CultureAi::IsResolutionDisfavored(GameCore::ResolutionTypes) const@plt>
    0x202b3af: test   al,al
    0x202b3b1: je     202b3c6
    0x202b3b3: mov    DWORD PTR [rbx+0x14],0x2
    0x202b3ba: add    rbx,0x10
    0x202b3be: mov    rdi,rbx
    0x202b3c1: mov    rsi,r15
    0x202b3c4: jmp    202b3f9
    0x202b3c6: mov    rdi,r14
    0x202b3c9: mov    rsi,r15
    0x202b3cc: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x202b3d1: movzx  eax,al
    0x202b3d4: mov    ecx,0x2
    0x202b3d9: sub    ecx,eax
    0x202b3db: mov    DWORD PTR [rbx+0x14],ecx
    0x202b3de: mov    rdi,r14
    0x202b3e1: mov    rsi,r15
    0x202b3e4: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x202b3e9: test   al,al
    0x202b3eb: cmovne r14,r15
    0x202b3ef: add    rbx,0x10
    0x202b3f3: mov    rdi,rbx
    0x202b3f6: mov    rsi,r14
    0x202b3f9: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202b3fe: add    rsp,0x28
    0x202b402: pop    rbx
    0x202b403: pop    r12
    0x202b405: pop    r13
    0x202b407: pop    r14
    0x202b409: pop    r15
    0x202b40b: pop    rbp
    0x202b40c: ret
    */
    throw "TODO: reconstruct 0x202b2c0";
}
// XP2 pending 0x202a6a0
AutoVariableString GameCore::AI::ResolutionAnalysis::toString() const {
    /* XP2 assembly
    0x202a6a0: push   rbp
    0x202a6a1: push   r14
    0x202a6a3: push   rbx
    0x202a6a4: mov    rbx,rsi
    0x202a6a7: mov    r14,rdi
    0x202a6aa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x202a6af: mov    esi,0x80
    0x202a6b4: mov    rdi,r14
    0x202a6b7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x202a6bc: mov    ebp,DWORD PTR [rbx]
    0x202a6be: add    rbx,0x10
    0x202a6c2: mov    rdi,rbx
    0x202a6c5: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x202a6ca: cvtss2sd xmm0,xmm0
    0x202a6ce: lea    rsi,[rip+0xdd728d]        # 2e01962 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x132>
    0x202a6d5: mov    al,0x1
    0x202a6d7: mov    rdi,r14
    0x202a6da: mov    edx,ebp
    0x202a6dc: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x202a6e1: mov    rax,r14
    0x202a6e4: pop    rbx
    0x202a6e5: pop    r14
    0x202a6e7: pop    rbp
    0x202a6e8: ret
    0x202a6e9: mov    rbx,rax
    0x202a6ec: mov    rdi,r14
    0x202a6ef: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202a6f4: mov    rdi,rbx
    0x202a6f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x202a6a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::ResolutionAnalyzer
// XP2 pending 0x203bc60
GameCore::AI::ResolutionAnalyzer::~ResolutionAnalyzer() {
    /* XP2 assembly
    0x203bc60: push   rbx
    0x203bc61: mov    rbx,rdi
    0x203bc64: call   1e147b0 <Platform::Job::~Job()@plt>
    0x203bc69: mov    rdi,rbx
    0x203bc6c: pop    rbx
    0x203bc6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x203bc60";
}
// XP2 pending 0x202b600
GameCore::AI::ResolutionAnalyzer::ResolutionAnalyzer() {
    /* XP2 assembly
    0x202b600: push   rbx
    0x202b601: mov    rbx,rdi
    0x202b604: call   1f4b010 <Platform::Job::Job()@plt>
    0x202b609: mov    rax,QWORD PTR [rip+0x1adbd88]        # 3b07398 <vtable for GameCore::AI::ResolutionAnalyzer+0xffc70>
    0x202b610: add    rax,0x10
    0x202b614: mov    QWORD PTR [rbx],rax
    0x202b617: mov    QWORD PTR [rbx+0x28],0x0
    0x202b61f: mov    BYTE PTR [rbx+0x30],0x0
    0x202b623: pop    rbx
    0x202b624: ret
    */
    throw "TODO: reconstruct 0x202b600";
}
// XP2 pending 0x202b630
void GameCore::AI::ResolutionAnalyzer::Initialize(Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers) {
    /* XP2 assembly
    0x202b630: mov    QWORD PTR [rdi+0x28],rsi
    0x202b634: ret
    */
    throw "TODO: reconstruct 0x202b630";
}
// XP2 pending 0x202b640
void GameCore::AI::ResolutionAnalyzer::Execute(const uint32 nThreadID) {
    /* XP2 assembly
    0x202b640: push   r15
    0x202b642: push   r14
    0x202b644: push   rbx
    0x202b645: mov    r14,rdi
    0x202b648: mov    r15,QWORD PTR [r14+0x28]
    0x202b64c: test   r15,r15
    0x202b64f: je     202b681
    0x202b651: mov    rdi,r15
    0x202b654: call   1e3d470 <Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202b659: mov    rbx,rax
    0x202b65c: mov    rdi,r15
    0x202b65f: call   1f4fb30 <Types::Vector<GameCore::AI::ResolutionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202b664: mov    r15,rax
    0x202b667: cmp    rbx,r15
    0x202b66a: je     202b681
    0x202b66c: nop    DWORD PTR [rax+0x0]
    0x202b670: mov    rdi,rbx
    0x202b673: call   1e2d9c0 <GameCore::AI::ResolutionAnalysis::Execute()@plt>
    0x202b678: add    rbx,0x20
    0x202b67c: cmp    r15,rbx
    0x202b67f: jne    202b670
    0x202b681: mov    BYTE PTR [r14+0x30],0x1
    0x202b686: pop    rbx
    0x202b687: pop    r14
    0x202b689: pop    r15
    0x202b68b: ret
    */
    throw "TODO: reconstruct 0x202b640";
}
// XP2 pending 0x2036290
void GameCore::AI::ResolutionAnalyzer::ResetTurn() {
    /* XP2 assembly
    0x2036290: mov    BYTE PTR [rdi+0x30],0x0
    0x2036294: ret
    */
    throw "TODO: reconstruct 0x2036290";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::RockBandAnalysis
// XP2 pending 0x203dc10
GameCore::AI::RockBandAnalysis::RockBandAnalysis(const GameCore::AI::RockBandAnalysis &) {
    /* XP2 assembly
    0x203dc10: push   r14
    0x203dc12: push   rbx
    0x203dc13: push   rax
    0x203dc14: mov    rbx,rsi
    0x203dc17: mov    r14,rdi
    0x203dc1a: mov    eax,DWORD PTR [rbx]
    0x203dc1c: mov    DWORD PTR [r14],eax
    0x203dc1f: lea    rdi,[r14+0x4]
    0x203dc23: lea    rsi,[rbx+0x4]
    0x203dc27: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x203dc2c: mov    al,BYTE PTR [rbx+0x10]
    0x203dc2f: mov    BYTE PTR [r14+0x10],al
    0x203dc33: mov    rax,QWORD PTR [rbx+0x8]
    0x203dc37: mov    QWORD PTR [r14+0x8],rax
    0x203dc3b: lea    rdi,[r14+0x14]
    0x203dc3f: lea    rsi,[rbx+0x14]
    0x203dc43: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x203dc48: mov    eax,DWORD PTR [rbx+0x1c]
    0x203dc4b: mov    DWORD PTR [r14+0x1c],eax
    0x203dc4f: add    rsp,0x8
    0x203dc53: pop    rbx
    0x203dc54: pop    r14
    0x203dc56: ret
    */
    throw "TODO: reconstruct 0x203dc10";
}
// XP2 pending 0x203dce0
GameCore::AI::RockBandAnalysis::RockBandAnalysis(GameCore::AI::RockBandAnalysis &&) {
    /* XP2 assembly
    0x203dce0: push   r14
    0x203dce2: push   rbx
    0x203dce3: push   rax
    0x203dce4: mov    rbx,rsi
    0x203dce7: mov    r14,rdi
    0x203dcea: mov    eax,DWORD PTR [rbx]
    0x203dcec: mov    DWORD PTR [r14],eax
    0x203dcef: lea    rdi,[r14+0x4]
    0x203dcf3: lea    rsi,[rbx+0x4]
    0x203dcf7: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x203dcfc: mov    al,BYTE PTR [rbx+0x10]
    0x203dcff: mov    BYTE PTR [r14+0x10],al
    0x203dd03: mov    rax,QWORD PTR [rbx+0x8]
    0x203dd07: mov    QWORD PTR [r14+0x8],rax
    0x203dd0b: lea    rdi,[r14+0x14]
    0x203dd0f: lea    rsi,[rbx+0x14]
    0x203dd13: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x203dd18: mov    eax,DWORD PTR [rbx+0x1c]
    0x203dd1b: mov    DWORD PTR [r14+0x1c],eax
    0x203dd1f: add    rsp,0x8
    0x203dd23: pop    rbx
    0x203dd24: pop    r14
    0x203dd26: ret
    */
    throw "TODO: reconstruct 0x203dce0";
}
// XP2 pending 0x202b410
GameCore::AI::RockBandAnalysis::RockBandAnalysis() {
    /* XP2 assembly
    0x202b410: push   rbx
    0x202b411: mov    rbx,rdi
    0x202b414: mov    DWORD PTR [rbx],0xffffffff
    0x202b41a: lea    rdi,[rbx+0x4]
    0x202b41e: xor    esi,esi
    0x202b420: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202b425: mov    QWORD PTR [rbx+0x8],0xffffffffffffffff
    0x202b42d: mov    BYTE PTR [rbx+0x10],0x0
    0x202b431: add    rbx,0x14
    0x202b435: mov    rdi,rbx
    0x202b438: pop    rbx
    0x202b439: jmp    1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    */
    throw "TODO: reconstruct 0x202b410";
}
// XP2 pending 0x203f050
GameCore::PlayerTypes GameCore::AI::RockBandAnalysis::Opponent() const {
    /* XP2 assembly
    0x203f050: mov    eax,DWORD PTR [rdi]
    0x203f052: ret
    */
    throw "TODO: reconstruct 0x203f050";
}
// XP2 pending 0x203ef90
GameCore::FixedPoint GameCore::AI::RockBandAnalysis::BaseValue() const {
    /* XP2 assembly
    0x203ef90: push   rbx
    0x203ef91: mov    rbx,rdi
    0x203ef94: add    rsi,0x4
    0x203ef98: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x203ef9d: mov    rax,rbx
    0x203efa0: pop    rbx
    0x203efa1: ret
    */
    throw "TODO: reconstruct 0x203ef90";
}
// XP2 pending 0x203efb0
GameCore::DistrictTypes GameCore::AI::RockBandAnalysis::District() const {
    /* XP2 assembly
    0x203efb0: mov    eax,DWORD PTR [rdi+0x8]
    0x203efb3: ret
    */
    throw "TODO: reconstruct 0x203efb0";
}
// XP2 pending 0x203eff0
GameCore::ImprovementTypes GameCore::AI::RockBandAnalysis::Improvement() const {
    /* XP2 assembly
    0x203eff0: mov    eax,DWORD PTR [rdi+0xc]
    0x203eff3: ret
    */
    throw "TODO: reconstruct 0x203eff0";
}
// XP2 pending 0x203f020
bool GameCore::AI::RockBandAnalysis::IsNationalPark() const {
    /* XP2 assembly
    0x203f020: mov    al,BYTE PTR [rdi+0x10]
    0x203f023: ret
    */
    throw "TODO: reconstruct 0x203f020";
}
// XP2 pending 0x203ef70
GameCore::PlotCoord GameCore::AI::RockBandAnalysis::Location() const {
    /* XP2 assembly
    0x203ef70: push   rbx
    0x203ef71: mov    rbx,rdi
    0x203ef74: add    rsi,0x14
    0x203ef78: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x203ef7d: mov    rax,rbx
    0x203ef80: pop    rbx
    0x203ef81: ret
    */
    throw "TODO: reconstruct 0x203ef70";
}
// XP2 pending 0x203f0a0
GameCore::IDType & GameCore::AI::RockBandAnalysis::BestUnit() {
    /* XP2 assembly
    0x203f0a0: lea    rax,[rdi+0x1c]
    0x203f0a4: ret
    */
    throw "TODO: reconstruct 0x203f0a0";
}
// XP2 pending 0x213d040
const GameCore::IDType & GameCore::AI::RockBandAnalysis::BestUnit() const {
    /* XP2 assembly
    0x213d040: lea    rax,[rdi+0x1c]
    0x213d044: ret
    */
    throw "TODO: reconstruct 0x213d040";
}
// XP2 pending 0x202b440
void GameCore::AI::RockBandAnalysis::Initialize(GameCore::PlayerTypes player, const GameCore::PlotCoord & plot, GameCore::FixedPoint baseValue, GameCore::DistrictTypes district, GameCore::ImprovementTypes improvement, bool isPark) {
    /* XP2 assembly
    0x202b440: push   rbp
    0x202b441: push   r15
    0x202b443: push   r14
    0x202b445: push   rbx
    0x202b446: push   rax
    0x202b447: mov    r14d,r9d
    0x202b44a: mov    ebp,r8d
    0x202b44d: mov    rbx,rdi
    0x202b450: mov    r15b,BYTE PTR [rsp+0x30]
    0x202b455: mov    DWORD PTR [rbx],esi
    0x202b457: mov    rax,QWORD PTR [rdx]
    0x202b45a: mov    QWORD PTR [rbx+0x14],rax
    0x202b45e: lea    rdi,[rbx+0x4]
    0x202b462: mov    rsi,rcx
    0x202b465: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202b46a: mov    DWORD PTR [rbx+0x8],ebp
    0x202b46d: mov    DWORD PTR [rbx+0xc],r14d
    0x202b471: mov    BYTE PTR [rbx+0x10],r15b
    0x202b475: mov    DWORD PTR [rbx+0x1c],0xffffffff
    0x202b47c: add    rsp,0x8
    0x202b480: pop    rbx
    0x202b481: pop    r14
    0x202b483: pop    r15
    0x202b485: pop    rbp
    0x202b486: ret
    */
    throw "TODO: reconstruct 0x202b440";
}
// XP2 pending 0x202a750
AutoVariableString GameCore::AI::RockBandAnalysis::toString() const {
    /* XP2 assembly
    0x202a750: push   rbp
    0x202a751: push   r15
    0x202a753: push   r14
    0x202a755: push   r12
    0x202a757: push   rbx
    0x202a758: sub    rsp,0x10
    0x202a75c: mov    rbx,rsi
    0x202a75f: mov    r14,rdi
    0x202a762: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x202a767: mov    esi,0x80
    0x202a76c: mov    rdi,r14
    0x202a76f: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x202a774: mov    r15d,DWORD PTR [rbx]
    0x202a777: mov    r12d,DWORD PTR [rbx+0x14]
    0x202a77b: mov    ebp,DWORD PTR [rbx+0x18]
    0x202a77e: lea    rdi,[rbx+0x4]
    0x202a782: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x202a787: cvtss2sd xmm0,xmm0
    0x202a78b: mov    r9d,DWORD PTR [rbx+0x8]
    0x202a78f: mov    eax,DWORD PTR [rbx+0xc]
    0x202a792: mov    DWORD PTR [rsp],eax
    0x202a795: lea    rsi,[rip+0xdd71e1]        # 2e0197d <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x14d>
    0x202a79c: mov    al,0x1
    0x202a79e: mov    rdi,r14
    0x202a7a1: mov    edx,r15d
    0x202a7a4: mov    ecx,r12d
    0x202a7a7: mov    r8d,ebp
    0x202a7aa: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x202a7af: mov    rax,r14
    0x202a7b2: add    rsp,0x10
    0x202a7b6: pop    rbx
    0x202a7b7: pop    r12
    0x202a7b9: pop    r14
    0x202a7bb: pop    r15
    0x202a7bd: pop    rbp
    0x202a7be: ret
    0x202a7bf: mov    rbx,rax
    0x202a7c2: mov    rdi,r14
    0x202a7c5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202a7ca: mov    rdi,rbx
    0x202a7cd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x202a750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::RockBandAnalyzer
// XP2 pending 0x203bc80
GameCore::AI::RockBandAnalyzer::~RockBandAnalyzer() {
    /* XP2 assembly
    0x203bc80: push   rbx
    0x203bc81: mov    rbx,rdi
    0x203bc84: call   1e147b0 <Platform::Job::~Job()@plt>
    0x203bc89: mov    rdi,rbx
    0x203bc8c: pop    rbx
    0x203bc8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x203bc80";
}
// XP2 pending 0x202b690
GameCore::AI::RockBandAnalyzer::RockBandAnalyzer() {
    /* XP2 assembly
    0x202b690: push   rbx
    0x202b691: mov    rbx,rdi
    0x202b694: call   1f4b010 <Platform::Job::Job()@plt>
    0x202b699: mov    rax,QWORD PTR [rip+0x1ae7068]        # 3b12708 <vtable for GameCore::AI::RockBandAnalyzer+0x10afb8>
    0x202b6a0: add    rax,0x10
    0x202b6a4: mov    QWORD PTR [rbx],rax
    0x202b6a7: mov    QWORD PTR [rbx+0x28],0x0
    0x202b6af: mov    BYTE PTR [rbx+0x34],0x0
    0x202b6b3: pop    rbx
    0x202b6b4: ret
    */
    throw "TODO: reconstruct 0x202b690";
}
// XP2 pending 0x202b6c0
void GameCore::AI::RockBandAnalyzer::Initialize(Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1, 0> > & analyzers, GameCore::PlayerTypes owner) {
    /* XP2 assembly
    0x202b6c0: mov    QWORD PTR [rdi+0x28],rsi
    0x202b6c4: mov    DWORD PTR [rdi+0x30],edx
    0x202b6c7: ret
    */
    throw "TODO: reconstruct 0x202b6c0";
}
// XP2 pending 0x202b6d0
void GameCore::AI::RockBandAnalyzer::Execute(const uint32 nThreadID) {
    /* XP2 assembly
    0x202b6d0: push   rbp
    0x202b6d1: push   r15
    0x202b6d3: push   r14
    0x202b6d5: push   r13
    0x202b6d7: push   r12
    0x202b6d9: push   rbx
    0x202b6da: sub    rsp,0x1c8
    0x202b6e1: mov    r14,rdi
    0x202b6e4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x202b6e9: mov    r15,rax
    0x202b6ec: mov    rdi,QWORD PTR [r14+0x28]
    0x202b6f0: test   rdi,rdi
    0x202b6f3: je     202bbff
    0x202b6f9: call   1fb0f50 <Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x202b6fe: mov    esi,DWORD PTR [r14+0x30]
    0x202b702: mov    rdi,r15
    0x202b705: call   1ef20f0 <GameCore::Map::Instance::GetPlayerVisibility(GameCore::PlayerTypes) const@plt>
    0x202b70a: mov    r13,rax
    0x202b70d: mov    rdi,r15
    0x202b710: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x202b715: test   eax,eax
    0x202b717: mov    QWORD PTR [rsp+0x20],r14
    0x202b71c: jle    202b9c3
    0x202b722: xor    ebp,ebp
    0x202b724: mov    QWORD PTR [rsp+0x28],r13
    0x202b729: nop    DWORD PTR [rax+0x0]
    0x202b730: mov    rdi,r13
    0x202b733: mov    esi,ebp
    0x202b735: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x202b73a: test   al,al
    0x202b73c: je     202b9b0
    0x202b742: mov    rax,QWORD PTR [r15]
    0x202b745: mov    rdi,r15
    0x202b748: mov    esi,ebp
    0x202b74a: call   QWORD PTR [rax+0x48]
    0x202b74d: mov    r12,rax
    0x202b750: mov    rdi,r12
    0x202b753: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x202b758: cmp    eax,0xffffffff
    0x202b75b: je     202b9b0
    0x202b761: mov    rdi,r12
    0x202b764: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x202b769: cmp    eax,DWORD PTR [r14+0x30]
    0x202b76d: je     202b9b0
    0x202b773: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x202b778: mov    rbx,rax
    0x202b77b: mov    rdi,r12
    0x202b77e: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x202b783: mov    rdi,rbx
    0x202b786: lea    rbx,[rsp+0x30]
    0x202b78b: mov    esi,eax
    0x202b78d: call   1f01190 <GameCore::Player::Manager::IsMajor(GameCore::PlayerTypes) const@plt>
    0x202b792: test   al,al
    0x202b794: je     202b9b0
    0x202b79a: xor    esi,esi
    0x202b79c: lea    rdi,[rsp+0x8]
    0x202b7a1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202b7a6: lea    rdi,[rsp+0x48]
    0x202b7ab: call   1e32900 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202b7b0: mov    rax,QWORD PTR [r12]
    0x202b7b4: mov    rdi,r12
    0x202b7b7: call   QWORD PTR [rax+0x38]
    0x202b7ba: mov    rdi,rbx
    0x202b7bd: mov    rsi,rax
    0x202b7c0: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x202b7c5: mov    rdi,rbx
    0x202b7c8: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x202b7cd: mov    rbx,rax
    0x202b7d0: test   rbx,rbx
    0x202b7d3: je     202b98d
    0x202b7d9: mov    rdi,rbx
    0x202b7dc: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x202b7e1: mov    rdi,rax
    0x202b7e4: mov    esi,ebp
    0x202b7e6: lea    rdx,[rsp+0x48]
    0x202b7eb: call   1ec94d0 <GameCore::City::Buildings::GetBuildingsAtLocation(int, Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x202b7f0: mov    QWORD PTR [rsp+0x10],rbx
    0x202b7f5: lea    rbx,[rsp+0x48]
    0x202b7fa: mov    rdi,rbx
    0x202b7fd: call   1ea5e00 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202b802: mov    r14,rax
    0x202b805: mov    rdi,rbx
    0x202b808: lea    rbx,[rsp+0x30]
    0x202b80d: call   1ee0740 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202b812: mov    r13,rax
    0x202b815: cmp    r14,r13
    0x202b818: je     202b848
    0x202b81a: nop    WORD PTR [rax+rax*1+0x0]
    0x202b820: mov    edi,DWORD PTR [r14]
    0x202b823: call   1f3b340 <GameCore::Rules::Tourism::GetTourismBombValueBuilding(GameCore::BuildingTypes)@plt>
    0x202b828: mov    rdi,rbx
    0x202b82b: mov    esi,eax
    0x202b82d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202b832: lea    rdi,[rsp+0x8]
    0x202b837: mov    rsi,rbx
    0x202b83a: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x202b83f: add    r14,0x4
    0x202b843: cmp    r13,r14
    0x202b846: jne    202b820
    0x202b848: mov    rax,QWORD PTR [r12]
    0x202b84c: mov    rdi,r12
    0x202b84f: call   QWORD PTR [rax+0x38]
    0x202b852: mov    r14,QWORD PTR [rsp+0x10]
    0x202b857: mov    rdi,rax
    0x202b85a: call   1f1f810 <GameCore::Map::Plot::CityAttributes::IsDistrictPillaged() const@plt>
    0x202b85f: test   al,al
    0x202b861: jne    202b895
    0x202b863: mov    rax,QWORD PTR [r12]
    0x202b867: mov    rdi,r12
    0x202b86a: call   QWORD PTR [rax+0x38]
    0x202b86d: mov    rdi,rax
    0x202b870: call   1f19bc0 <GameCore::Map::Plot::CityAttributes::IsWonderComplete() const@plt>
    0x202b875: test   al,al
    0x202b877: je     202b895
    0x202b879: call   1eb9450 <GameCore::Rules::Tourism::GetTourismBombValueWonders()@plt>
    0x202b87e: mov    rdi,rbx
    0x202b881: mov    esi,eax
    0x202b883: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202b888: lea    rdi,[rsp+0x8]
    0x202b88d: mov    rsi,rbx
    0x202b890: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x202b895: mov    rdi,r14
    0x202b898: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x202b89d: mov    rdi,rax
    0x202b8a0: mov    esi,ebp
    0x202b8a2: call   1e90040 <GameCore::City::Districts::GetDistrictAt(int) const@plt>
    0x202b8a7: test   rax,rax
    0x202b8aa: je     202b8ba
    0x202b8ac: mov    rdi,rax
    0x202b8af: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x202b8b4: mov    DWORD PTR [rsp+0x10],eax
    0x202b8b8: jmp    202b8c2
    0x202b8ba: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x202b8c2: mov    rdi,r12
    0x202b8c5: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x202b8ca: mov    DWORD PTR [rsp+0x1c],eax
    0x202b8ce: call   1f04e80 <GameCore::Game::NationalParks::Get()@plt>
    0x202b8d3: mov    r14,rax
    0x202b8d6: lea    rdi,[rsp+0x80]
    0x202b8de: mov    rsi,r12
    0x202b8e1: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x202b8e6: mov    rdi,r14
    0x202b8e9: lea    rsi,[rsp+0x80]
    0x202b8f1: call   1f528e0 <GameCore::Game::NationalParks::IsNationalPark(GameCore::PlotCoord) const@plt>
    0x202b8f6: mov    r13d,eax
    0x202b8f9: xor    esi,esi
    0x202b8fb: mov    rdi,rbx
    0x202b8fe: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202b903: lea    rdi,[rsp+0x8]
    0x202b908: mov    rsi,rbx
    0x202b90b: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x202b910: mov    ecx,DWORD PTR [rsp+0x1c]
    0x202b914: and    ecx,DWORD PTR [rsp+0x10]
    0x202b918: cmp    ecx,0xffffffff
    0x202b91b: setne  cl
    0x202b91e: or     cl,al
    0x202b920: or     cl,r13b
    0x202b923: cmp    cl,0x1
    0x202b926: jne    202b98d
    0x202b928: mov    rax,QWORD PTR [rsp+0x20]
    0x202b92d: mov    rdi,QWORD PTR [rax+0x28]
    0x202b931: call   1e4c9b0 <Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x202b936: mov    QWORD PTR [rsp+0x68],rax
    0x202b93b: mov    rdi,r12
    0x202b93e: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x202b943: mov    r14d,eax
    0x202b946: mov    rdi,rbx
    0x202b949: mov    rsi,r12
    0x202b94c: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x202b951: lea    r12,[rsp+0x78]
    0x202b956: mov    rdi,r12
    0x202b959: lea    rsi,[rsp+0x8]
    0x202b95e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x202b963: sub    rsp,0x8
    0x202b967: movzx  eax,r13b
    0x202b96b: mov    rdi,QWORD PTR [rsp+0x70]
    0x202b970: mov    esi,r14d
    0x202b973: mov    rdx,rbx
    0x202b976: mov    rcx,r12
    0x202b979: mov    r8d,DWORD PTR [rsp+0x18]
    0x202b97e: mov    r9d,DWORD PTR [rsp+0x24]
    0x202b983: push   rax
    0x202b984: call   1f12fa0 <GameCore::AI::RockBandAnalysis::Initialize(GameCore::PlayerTypes, GameCore::PlotCoord const&, FixedPointT<8u>, GameCore::DistrictTypes, GameCore::ImprovementTypes, bool)@plt>
    0x202b989: add    rsp,0x10
    0x202b98d: lea    rdi,[rsp+0x48]
    0x202b992: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202b997: mov    r14,QWORD PTR [rsp+0x20]
    0x202b99c: mov    r13,QWORD PTR [rsp+0x28]
    0x202b9a1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x202b9b0: add    ebp,0x1
    0x202b9b3: mov    rdi,r15
    0x202b9b6: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x202b9bb: cmp    ebp,eax
    0x202b9bd: jl     202b730
    0x202b9c3: mov    rbx,QWORD PTR [r14+0x28]
    0x202b9c7: mov    rdi,rbx
    0x202b9ca: call   1f69810 <Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202b9cf: mov    esi,eax
    0x202b9d1: mov    rdi,rbx
    0x202b9d4: call   1e532d0 <Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x202b9d9: lea    rdi,[rsp+0x30]
    0x202b9de: call   1f691f0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202b9e3: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x202b9e8: mov    esi,DWORD PTR [r14+0x30]
    0x202b9ec: mov    rdi,rax
    0x202b9ef: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x202b9f4: mov    rbp,rax
    0x202b9f7: mov    rdi,rbp
    0x202b9fa: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x202b9ff: mov    rdi,rax
    0x202ba02: call   1f135f0 <GameCore::Player::Units::GetCount() const@plt>
    0x202ba07: mov    esi,eax
    0x202ba09: lea    rdi,[rsp+0x30]
    0x202ba0e: call   1e1ce10 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x202ba13: mov    rdi,rbp
    0x202ba16: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x202ba1b: mov    rbp,rax
    0x202ba1e: mov    rdi,rbp
    0x202ba21: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x202ba26: mov    QWORD PTR [rsp+0x48],rax
    0x202ba2b: mov    rdi,rbp
    0x202ba2e: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x202ba33: mov    QWORD PTR [rsp+0x8],rax
    0x202ba38: lea    rdi,[rsp+0x48]
    0x202ba3d: lea    rsi,[rsp+0x8]
    0x202ba42: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x202ba47: test   al,al
    0x202ba49: je     202ba9e
    0x202ba4b: lea    rbp,[rsp+0x48]
    0x202ba50: lea    r14,[rsp+0x30]
    0x202ba55: lea    r12,[rsp+0x70]
    0x202ba5a: lea    r13,[rsp+0x8]
    0x202ba5f: nop
    0x202ba60: mov    rdi,rbp
    0x202ba63: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x202ba68: mov    rbx,rax
    0x202ba6b: mov    rdi,rbx
    0x202ba6e: call   1ef2310 <GameCore::Rules::Tourism::CanEverTourismBomb(GameCore::Unit::Instance const*)@plt>
    0x202ba73: test   al,al
    0x202ba75: je     202ba87
    0x202ba77: mov    QWORD PTR [rsp+0x70],rbx
    0x202ba7c: mov    rdi,r14
    0x202ba7f: mov    rsi,r12
    0x202ba82: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x202ba87: mov    rdi,rbp
    0x202ba8a: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x202ba8f: mov    rdi,rbp
    0x202ba92: mov    rsi,r13
    0x202ba95: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x202ba9a: test   al,al
    0x202ba9c: jne    202ba60
    0x202ba9e: lea    rbp,[rsp+0x30]
    0x202baa3: mov    rdi,rbp
    0x202baa6: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202baab: test   eax,eax
    0x202baad: je     202bbf0
    0x202bab3: mov    rdi,rbp
    0x202bab6: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202babb: mov    DWORD PTR [rsp+0x28],eax
    0x202babf: mov    r13,QWORD PTR [rsp+0x20]
    0x202bac4: mov    rdi,QWORD PTR [r13+0x28]
    0x202bac8: call   1f69810 <Types::Vector<GameCore::AI::RockBandAnalysis, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202bacd: mov    r12d,eax
    0x202bad0: lea    rdi,[rsp+0xd0]
    0x202bad8: call   202bcb0 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::function<GameCore::AI::RockBandAnalyzer::Execute(unsigned int)::$_3, void>(GameCore::AI::RockBandAnalyzer::Execute(unsigned int)::$_3)>
    0x202badd: mov    QWORD PTR [rsp+0x88],rbp
    0x202bae5: mov    QWORD PTR [rsp+0x90],r13
    0x202baed: mov    QWORD PTR [rsp+0x98],r15
    0x202baf5: sub    rsp,0x20
    0x202baf9: mov    rax,QWORD PTR [rsp+0xb8]
    0x202bb01: mov    QWORD PTR [rsp+0x10],rax
    0x202bb06: movups xmm0,XMMWORD PTR [rsp+0xa8]
    0x202bb0e: movups XMMWORD PTR [rsp],xmm0
    0x202bb12: lea    rdi,[rsp+0xc0]
    0x202bb1a: call   202bcc0 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::function<GameCore::AI::RockBandAnalyzer::Execute(unsigned int)::$_4, void>(GameCore::AI::RockBandAnalyzer::Execute(unsigned int)::$_4)>
    0x202bb1f: add    rsp,0x20
    0x202bb23: lea    rbx,[rsp+0x190]
    0x202bb2b: mov    rdi,rbx
    0x202bb2e: call   202bcf0 <std::__1::function<unsigned int (unsigned int, unsigned int)>::function<GameCore::AI::RockBandAnalyzer::Execute(unsigned int)::$_5, void>(GameCore::AI::RockBandAnalyzer::Execute(unsigned int)::$_5)>
    0x202bb33: lea    r15,[rsp+0x160]
    0x202bb3b: mov    rdi,r15
    0x202bb3e: call   202bd00 <std::__1::function<unsigned int (unsigned int)>::function<GameCore::AI::RockBandAnalyzer::Execute(unsigned int)::$_6, void>(GameCore::AI::RockBandAnalyzer::Execute(unsigned int)::$_6)>
    0x202bb43: lea    r14,[rsp+0x130]
    0x202bb4b: mov    rdi,r14
    0x202bb4e: mov    rsi,rbp
    0x202bb51: mov    rdx,r13
    0x202bb54: call   202bd10 <std::__1::function<int (unsigned int, int, int, int)>::function<GameCore::AI::RockBandAnalyzer::Execute(unsigned int)::$_7, void>(GameCore::AI::RockBandAnalyzer::Execute(unsigned int)::$_7)>
    0x202bb59: lea    rbp,[rsp+0x100]
    0x202bb61: mov    rdi,rbp
    0x202bb64: call   202bd30 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::function<GameCore::AI::RockBandAnalyzer::Execute(unsigned int)::$_8, void>(GameCore::AI::RockBandAnalyzer::Execute(unsigned int)::$_8)>
    0x202bb69: lea    rdi,[rsp+0x48]
    0x202bb6e: mov    esi,DWORD PTR [rsp+0x28]
    0x202bb72: mov    edx,r12d
    0x202bb75: lea    rcx,[rsp+0xd0]
    0x202bb7d: lea    r8,[rsp+0xa0]
    0x202bb85: mov    r9,rbx
    0x202bb88: push   0x1
    0x202bb8a: push   rbp
    0x202bb8b: push   r14
    0x202bb8d: push   r15
    0x202bb8f: call   1e75030 <GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::generalized_assignment(unsigned int, unsigned int, std::__1::function<void (eastl::vector<int, eastl::allocator>&)>, std::__1::function<unsigned int (unsigned int, unsigned int, int)>, std::__1::function<unsigned int (unsigned int, unsigned int)>, std::__1::function<unsigned int (unsigned int)>, std::__1::function<int (unsigned int, int, int, int)>, std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>, unsigned int)@plt>
    0x202bb94: add    rsp,0x20
    0x202bb98: lea    rdi,[rsp+0x100]
    0x202bba0: call   1e26890 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::~function()@plt>
    0x202bba5: lea    rdi,[rsp+0x130]
    0x202bbad: call   1edd2d0 <std::__1::function<int (unsigned int, int, int, int)>::~function()@plt>
    0x202bbb2: lea    rdi,[rsp+0x160]
    0x202bbba: call   1ebd1e0 <std::__1::function<unsigned int (unsigned int)>::~function()@plt>
    0x202bbbf: lea    rdi,[rsp+0x190]
    0x202bbc7: call   1ea8130 <std::__1::function<unsigned int (unsigned int, unsigned int)>::~function()@plt>
    0x202bbcc: lea    rdi,[rsp+0xa0]
    0x202bbd4: call   1eebaf0 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::~function()@plt>
    0x202bbd9: lea    rdi,[rsp+0xd0]
    0x202bbe1: call   1f9f950 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::~function()@plt>
    0x202bbe6: lea    rdi,[rsp+0x48]
    0x202bbeb: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x202bbf0: lea    rdi,[rsp+0x30]
    0x202bbf5: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202bbfa: mov    r14,QWORD PTR [rsp+0x20]
    0x202bbff: mov    BYTE PTR [r14+0x34],0x1
    0x202bc04: add    rsp,0x1c8
    0x202bc0b: pop    rbx
    0x202bc0c: pop    r12
    0x202bc0e: pop    r13
    0x202bc10: pop    r14
    0x202bc12: pop    r15
    0x202bc14: pop    rbp
    0x202bc15: ret
    0x202bc16: mov    rbx,rax
    0x202bc19: lea    rdi,[rsp+0x100]
    0x202bc21: call   1e26890 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::~function()@plt>
    0x202bc26: lea    rdi,[rsp+0x130]
    0x202bc2e: call   1edd2d0 <std::__1::function<int (unsigned int, int, int, int)>::~function()@plt>
    0x202bc33: lea    rdi,[rsp+0x160]
    0x202bc3b: call   1ebd1e0 <std::__1::function<unsigned int (unsigned int)>::~function()@plt>
    0x202bc40: lea    rdi,[rsp+0x190]
    0x202bc48: call   1ea8130 <std::__1::function<unsigned int (unsigned int, unsigned int)>::~function()@plt>
    0x202bc4d: lea    rdi,[rsp+0xa0]
    0x202bc55: call   1eebaf0 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::~function()@plt>
    0x202bc5a: lea    rdi,[rsp+0xd0]
    0x202bc62: call   1f9f950 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::~function()@plt>
    0x202bc67: jmp    202bc80
    0x202bc69: jmp    202bc7d
    0x202bc6b: jmp    202bc7d
    0x202bc6d: jmp    202bc7d
    0x202bc6f: jmp    202bc8c
    0x202bc71: jmp    202bc8c
    0x202bc73: jmp    202bc8c
    0x202bc75: jmp    202bc8c
    0x202bc77: jmp    202bc8c
    0x202bc79: jmp    202bc7d
    0x202bc7b: jmp    202bc8c
    0x202bc7d: mov    rbx,rax
    0x202bc80: lea    rdi,[rsp+0x30]
    0x202bc85: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202bc8a: jmp    202bc99
    0x202bc8c: mov    rbx,rax
    0x202bc8f: lea    rdi,[rsp+0x48]
    0x202bc94: call   1fb9150 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202bc99: mov    rdi,rbx
    0x202bc9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x202b6d0";
}
// XP2 pending 0x20362a0
void GameCore::AI::RockBandAnalyzer::ResetTurn() {
    /* XP2 assembly
    0x20362a0: mov    BYTE PTR [rdi+0x34],0x0
    0x20362a4: ret
    */
    throw "TODO: reconstruct 0x20362a0";
}
#endif // XP2 scaffold
