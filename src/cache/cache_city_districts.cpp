
#if 0 // XP2 scaffold
// GameCore::Cache::City::Districts
// XP2 pending 0x2715630
GameCore::Cache::City::Districts::Districts(GameCore::Cache::City::Instance * pkParent) {
    /* XP2 assembly
    0x2715630: mov    QWORD PTR [rdi],rsi
    0x2715633: add    rdi,0x8
    0x2715637: jmp    1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    throw "TODO: reconstruct 0x2715630";
}
// XP2 pending 0x2715640
GameCore::Cache::City::Districts::~Districts() {
    /* XP2 assembly
    0x2715640: add    rdi,0x8
    0x2715644: jmp    1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2715640";
}
// XP2 pending 0x2715650
void GameCore::Cache::City::Districts::Initialize(const GameCore::City::Districts * pkCityDistricts, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2715650: push   r14
    0x2715652: push   rbx
    0x2715653: push   rax
    0x2715654: mov    r14,rsi
    0x2715657: mov    rbx,rdi
    0x271565a: mov    rdi,r14
    0x271565d: call   1e69580 <GameCore::City::Districts::GetList() const@plt>
    0x2715662: lea    rdi,[rbx+0x8]
    0x2715666: mov    rsi,rax
    0x2715669: call   1e8f5a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x271566e: lea    rsi,[rbx+0x20]
    0x2715672: mov    rdi,r14
    0x2715675: add    rsp,0x8
    0x2715679: pop    rbx
    0x271567a: pop    r14
    0x271567c: jmp    1fb1150 <GameCore::Cache::City::Districts::Fill(GameCore::City::Districts const*, GameCore::Cache::City::Districts::Values&)@plt>
    */
    throw "TODO: reconstruct 0x2715650";
}
// XP2 pending 0x27156d0
void GameCore::Cache::City::Districts::Uninitialize() {
    /* XP2 assembly
    0x27156d0: add    rdi,0x8
    0x27156d4: jmp    1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    */
    throw "TODO: reconstruct 0x27156d0";
}
// XP2 pending 0x27156e0
void GameCore::Cache::City::Districts::Update(const GameCore::City::Districts * pkCityDistricts, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27156e0: push   r14
    0x27156e2: push   rbx
    0x27156e3: push   rax
    0x27156e4: mov    r14,rsi
    0x27156e7: mov    rbx,rdi
    0x27156ea: mov    rdi,r14
    0x27156ed: call   1e69580 <GameCore::City::Districts::GetList() const@plt>
    0x27156f2: lea    rdi,[rbx+0x8]
    0x27156f6: mov    rsi,rax
    0x27156f9: call   1e8f5a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27156fe: lea    rsi,[rbx+0x20]
    0x2715702: mov    rdi,r14
    0x2715705: add    rsp,0x8
    0x2715709: pop    rbx
    0x271570a: pop    r14
    0x271570c: jmp    1fb1150 <GameCore::Cache::City::Districts::Fill(GameCore::City::Districts const*, GameCore::Cache::City::Districts::Values&)@plt>
    */
    throw "TODO: reconstruct 0x27156e0";
}
// XP2 pending 0x2715720
void GameCore::Cache::City::Districts::Update(const GameCore::Cache::District::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2715720: push   r15
    0x2715722: push   r14
    0x2715724: push   rbx
    0x2715725: mov    r14,rsi
    0x2715728: mov    r15,rdi
    0x271572b: mov    eax,DWORD PTR [r14]
    0x271572e: cmp    eax,0x2
    0x2715731: je     2715740
    0x2715733: cmp    eax,0x1
    0x2715736: je     271579a
    0x2715738: test   eax,eax
    0x271573a: jne    27157d9
    0x2715740: add    r15,0x8
    0x2715744: mov    rdi,r15
    0x2715747: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x271574c: mov    rbx,rax
    0x271574f: mov    rdi,r15
    0x2715752: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2715757: add    r14,0x4
    0x271575b: cmp    rbx,rax
    0x271575e: je     271577d
    0x2715760: mov    ecx,DWORD PTR [r14]
    0x2715763: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2715770: cmp    DWORD PTR [rbx],ecx
    0x2715772: je     271577d
    0x2715774: add    rbx,0x4
    0x2715778: cmp    rax,rbx
    0x271577b: jne    2715770
    0x271577d: mov    rdi,r15
    0x2715780: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2715785: cmp    rbx,rax
    0x2715788: jne    27157d9
    0x271578a: mov    rdi,r15
    0x271578d: mov    rsi,r14
    0x2715790: pop    rbx
    0x2715791: pop    r14
    0x2715793: pop    r15
    0x2715795: jmp    1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x271579a: add    r15,0x8
    0x271579e: mov    rdi,r15
    0x27157a1: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x27157a6: mov    rbx,rax
    0x27157a9: jmp    27157b4
    0x27157ab: nop    DWORD PTR [rax+rax*1+0x0]
    0x27157b0: add    rbx,0x4
    0x27157b4: mov    rdi,r15
    0x27157b7: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x27157bc: cmp    rbx,rax
    0x27157bf: je     27157d9
    0x27157c1: mov    eax,DWORD PTR [rbx]
    0x27157c3: cmp    eax,DWORD PTR [r14+0x4]
    0x27157c7: jne    27157b0
    0x27157c9: mov    rdi,r15
    0x27157cc: mov    rsi,rbx
    0x27157cf: pop    rbx
    0x27157d0: pop    r14
    0x27157d2: pop    r15
    0x27157d4: jmp    1ebf5c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::erase(unsigned int*)@plt>
    0x27157d9: pop    rbx
    0x27157da: pop    r14
    0x27157dc: pop    r15
    0x27157de: ret
    */
    throw "TODO: reconstruct 0x2715720";
}
// XP2 pending 0x27157e0
void GameCore::Cache::City::Districts::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    /* XP2 assembly
    0x27157e0: cmp    DWORD PTR [rsi+0x1c8],0x3
    0x27157e7: jne    27157f4
    0x27157e9: mov    rax,QWORD PTR [rsi+0x1cc]
    0x27157f0: mov    QWORD PTR [rdi+0x20],rax
    0x27157f4: ret
    */
    throw "TODO: reconstruct 0x27157e0";
}
// XP2 pending 0x2715800
GameCore::Cache::District::Instance * GameCore::Cache::City::Districts::Find(GameCore::IDType id) const {
    /* XP2 assembly
    0x2715800: push   rbp
    0x2715801: push   r14
    0x2715803: push   rbx
    0x2715804: mov    r14d,esi
    0x2715807: mov    rbx,rdi
    0x271580a: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x271580f: mov    rbp,rax
    0x2715812: mov    rdi,QWORD PTR [rbx]
    0x2715815: call   1fb9558 <GameCore::Cache::City::Instance::GetOwner() const@plt>
    0x271581a: mov    rdi,rbp
    0x271581d: mov    esi,eax
    0x271581f: call   1e516c0 <GameCore::Cache::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2715824: test   rax,rax
    0x2715827: je     2715840
    0x2715829: mov    rdi,rax
    0x271582c: call   1ede8c0 <GameCore::Cache::Player::Instance::GetDistricts() const@plt>
    0x2715831: mov    rdi,rax
    0x2715834: mov    esi,r14d
    0x2715837: pop    rbx
    0x2715838: pop    r14
    0x271583a: pop    rbp
    0x271583b: jmp    1ec0720 <GameCore::Cache::Player::Districts::Find(unsigned int) const@plt>
    0x2715840: xor    eax,eax
    0x2715842: pop    rbx
    0x2715843: pop    r14
    0x2715845: pop    rbp
    0x2715846: ret
    */
    throw "TODO: reconstruct 0x2715800";
}
// XP2 pending 0x277a700
const GameCore::Cache::City::Districts::DistrictIDList & GameCore::Cache::City::Districts::GetList() const {
    /* XP2 assembly
    0x277a700: lea    rax,[rdi+0x8]
    0x277a704: ret
    */
    throw "TODO: reconstruct 0x277a700";
}
// XP2 pending 0x2715850
bool GameCore::Cache::City::Districts::HasDistrict(GameCore::DistrictTypes eDistrictType, bool bMustBeComplete, bool bAllowReplacements) const {
    /* XP2 assembly
    0x2715850: push   rbp
    0x2715851: push   r15
    0x2715853: push   r14
    0x2715855: push   r13
    0x2715857: push   r12
    0x2715859: push   rbx
    0x271585a: sub    rsp,0x18
    0x271585e: mov    r12d,ecx
    0x2715861: mov    DWORD PTR [rsp+0x14],edx
    0x2715865: mov    r13,rdi
    0x2715868: mov    edi,esi
    0x271586a: call   1e28220 <GameCore::Types::GetIndex(GameCore::DistrictTypes)@plt>
    0x271586f: mov    DWORD PTR [rsp+0xc],eax
    0x2715873: lea    rbp,[r13+0x8]
    0x2715877: mov    rdi,rbp
    0x271587a: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x271587f: mov    rbx,rax
    0x2715882: mov    rdi,rbp
    0x2715885: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x271588a: cmp    rbx,rax
    0x271588d: je     2715925
    0x2715893: mov    DWORD PTR [rsp+0x10],r12d
    0x2715898: nop    DWORD PTR [rax+rax*1+0x0]
    0x27158a0: mov    esi,DWORD PTR [rbx]
    0x27158a2: mov    rdi,r13
    0x27158a5: call   1fb58e0 <GameCore::Cache::City::Districts::Find(unsigned int) const@plt>
    0x27158aa: mov    r15,rax
    0x27158ad: test   r15,r15
    0x27158b0: je     2715910
    0x27158b2: mov    rdi,r15
    0x27158b5: call   1fb88d0 <GameCore::Cache::District::Instance::GetType() const@plt>
    0x27158ba: cmp    eax,DWORD PTR [rsp+0xc]
    0x27158be: jne    2715910
    0x27158c0: mov    r14b,0x1
    0x27158c3: cmp    BYTE PTR [rsp+0x14],0x0
    0x27158c8: je     2715928
    0x27158ca: mov    rdi,r15
    0x27158cd: call   1fb87f8 <GameCore::Cache::District::Instance::IsComplete() const@plt>
    0x27158d2: test   al,al
    0x27158d4: jne    2715928
    0x27158d6: test   r12b,r12b
    0x27158d9: je     2715910
    0x27158db: call   1ecd900 <GameCore::Rules::Districts::Get()@plt>
    0x27158e0: mov    r12,rax
    0x27158e3: mov    rdi,r15
    0x27158e6: call   1fb88d0 <GameCore::Cache::District::Instance::GetType() const@plt>
    0x27158eb: mov    rdi,r12
    0x27158ee: mov    r12d,DWORD PTR [rsp+0x10]
    0x27158f3: mov    esi,eax
    0x27158f5: mov    edx,DWORD PTR [rsp+0xc]
    0x27158f9: call   1e0fad0 <GameCore::Rules::Districts::Shared::Instance::AreSameOrReplacement(GameCore::DistrictTypes, GameCore::DistrictTypes)@plt>
    0x27158fe: test   al,al
    0x2715900: je     2715910
    0x2715902: mov    rdi,r15
    0x2715905: call   1fb87f8 <GameCore::Cache::District::Instance::IsComplete() const@plt>
    0x271590a: test   al,al
    0x271590c: jne    2715928
    0x271590e: xchg   ax,ax
    0x2715910: add    rbx,0x4
    0x2715914: mov    rdi,rbp
    0x2715917: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x271591c: cmp    rbx,rax
    0x271591f: jne    27158a0
    0x2715925: xor    r14d,r14d
    0x2715928: mov    eax,r14d
    0x271592b: add    rsp,0x18
    0x271592f: pop    rbx
    0x2715930: pop    r12
    0x2715932: pop    r13
    0x2715934: pop    r14
    0x2715936: pop    r15
    0x2715938: pop    rbp
    0x2715939: ret
    */
    throw "TODO: reconstruct 0x2715850";
}
// XP2 pending 0x27159b0
int GameCore::Cache::City::Districts::GetNumDistricts(bool bIgnoreInternal, bool bMustBeComplete, bool bMustHavePopulationRequirement, bool bMustBeSpecialty) const {
    /* XP2 assembly
    0x27159b0: push   rbp
    0x27159b1: push   r15
    0x27159b3: push   r14
    0x27159b5: push   r12
    0x27159b7: push   rbx
    0x27159b8: sub    rsp,0x10
    0x27159bc: mov    r14d,r8d
    0x27159bf: mov    r15d,ecx
    0x27159c2: mov    r12d,edx
    0x27159c5: mov    ebp,esi
    0x27159c7: mov    rsi,QWORD PTR [rdi]
    0x27159ca: lea    rbx,[rsp+0x8]
    0x27159cf: mov    rdi,rbx
    0x27159d2: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x27159d7: mov    rdi,rbx
    0x27159da: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x27159df: test   rax,rax
    0x27159e2: je     2715a09
    0x27159e4: mov    rdi,rax
    0x27159e7: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x27159ec: movzx  esi,bpl
    0x27159f0: movzx  edx,r12b
    0x27159f4: movzx  ecx,r15b
    0x27159f8: movzx  r8d,r14b
    0x27159fc: xor    r9d,r9d
    0x27159ff: mov    rdi,rax
    0x2715a02: call   1fb89f0 <GameCore::City::Districts::GetNumDistricts(bool, bool, bool, bool, bool) const@plt>
    0x2715a07: jmp    2715a0b
    0x2715a09: xor    eax,eax
    0x2715a0b: add    rsp,0x10
    0x2715a0f: pop    rbx
    0x2715a10: pop    r12
    0x2715a12: pop    r14
    0x2715a14: pop    r15
    0x2715a16: pop    rbp
    0x2715a17: ret
    */
    throw "TODO: reconstruct 0x27159b0";
}
// XP2 pending 0x2715a20
bool GameCore::Cache::City::Districts::IsComplete(GameCore::DistrictTypes eDistrictType, int iPlotIndex) const {
    /* XP2 assembly
    0x2715a20: push   rbp
    0x2715a21: push   r15
    0x2715a23: push   r14
    0x2715a25: push   r12
    0x2715a27: push   rbx
    0x2715a28: mov    ebx,edx
    0x2715a2a: mov    r15,rdi
    0x2715a2d: mov    edi,esi
    0x2715a2f: call   1e28220 <GameCore::Types::GetIndex(GameCore::DistrictTypes)@plt>
    0x2715a34: mov    r14d,eax
    0x2715a37: test   ebx,ebx
    0x2715a39: js     2715a5a
    0x2715a3b: mov    rdi,r15
    0x2715a3e: mov    esi,ebx
    0x2715a40: call   1e8a3d0 <GameCore::Cache::City::Districts::GetDistrictAt(int) const@plt>
    0x2715a45: test   rax,rax
    0x2715a48: je     2715ab0
    0x2715a4a: mov    rdi,rax
    0x2715a4d: pop    rbx
    0x2715a4e: pop    r12
    0x2715a50: pop    r14
    0x2715a52: pop    r15
    0x2715a54: pop    rbp
    0x2715a55: jmp    1fb87f8 <GameCore::Cache::District::Instance::IsComplete() const@plt>
    0x2715a5a: lea    r12,[r15+0x8]
    0x2715a5e: mov    rdi,r12
    0x2715a61: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2715a66: mov    rbx,rax
    0x2715a69: jmp    2715a74
    0x2715a6b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2715a70: add    rbx,0x4
    0x2715a74: mov    rdi,r12
    0x2715a77: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2715a7c: cmp    rbx,rax
    0x2715a7f: je     2715ab0
    0x2715a81: mov    esi,DWORD PTR [rbx]
    0x2715a83: mov    rdi,r15
    0x2715a86: call   1fb58e0 <GameCore::Cache::City::Districts::Find(unsigned int) const@plt>
    0x2715a8b: mov    rbp,rax
    0x2715a8e: test   rbp,rbp
    0x2715a91: je     2715a70
    0x2715a93: mov    rdi,rbp
    0x2715a96: call   1fb88d0 <GameCore::Cache::District::Instance::GetType() const@plt>
    0x2715a9b: cmp    eax,r14d
    0x2715a9e: jne    2715a70
    0x2715aa0: mov    rdi,rbp
    0x2715aa3: call   1fb87f8 <GameCore::Cache::District::Instance::IsComplete() const@plt>
    0x2715aa8: test   al,al
    0x2715aaa: je     2715a70
    0x2715aac: mov    al,0x1
    0x2715aae: jmp    2715ab2
    0x2715ab0: xor    eax,eax
    0x2715ab2: pop    rbx
    0x2715ab3: pop    r12
    0x2715ab5: pop    r14
    0x2715ab7: pop    r15
    0x2715ab9: pop    rbp
    0x2715aba: ret
    */
    throw "TODO: reconstruct 0x2715a20";
}
// XP2 pending 0x2715b70
bool GameCore::Cache::City::Districts::IsPillaged(GameCore::DistrictTypes eDistrictType, int iPlotIndex) const {
    /* XP2 assembly
    0x2715b70: push   rbp
    0x2715b71: push   r15
    0x2715b73: push   r14
    0x2715b75: push   r12
    0x2715b77: push   rbx
    0x2715b78: mov    ebx,edx
    0x2715b7a: mov    r15,rdi
    0x2715b7d: mov    edi,esi
    0x2715b7f: call   1e28220 <GameCore::Types::GetIndex(GameCore::DistrictTypes)@plt>
    0x2715b84: mov    r14d,eax
    0x2715b87: test   ebx,ebx
    0x2715b89: js     2715baa
    0x2715b8b: mov    rdi,r15
    0x2715b8e: mov    esi,ebx
    0x2715b90: call   1e8a3d0 <GameCore::Cache::City::Districts::GetDistrictAt(int) const@plt>
    0x2715b95: test   rax,rax
    0x2715b98: je     2715c00
    0x2715b9a: mov    rdi,rax
    0x2715b9d: pop    rbx
    0x2715b9e: pop    r12
    0x2715ba0: pop    r14
    0x2715ba2: pop    r15
    0x2715ba4: pop    rbp
    0x2715ba5: jmp    1fb9418 <GameCore::Cache::District::Instance::IsPillaged() const@plt>
    0x2715baa: lea    r12,[r15+0x8]
    0x2715bae: mov    rdi,r12
    0x2715bb1: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2715bb6: mov    rbx,rax
    0x2715bb9: jmp    2715bc4
    0x2715bbb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2715bc0: add    rbx,0x4
    0x2715bc4: mov    rdi,r12
    0x2715bc7: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2715bcc: cmp    rbx,rax
    0x2715bcf: je     2715c00
    0x2715bd1: mov    esi,DWORD PTR [rbx]
    0x2715bd3: mov    rdi,r15
    0x2715bd6: call   1fb58e0 <GameCore::Cache::City::Districts::Find(unsigned int) const@plt>
    0x2715bdb: mov    rbp,rax
    0x2715bde: test   rbp,rbp
    0x2715be1: je     2715bc0
    0x2715be3: mov    rdi,rbp
    0x2715be6: call   1fb88d0 <GameCore::Cache::District::Instance::GetType() const@plt>
    0x2715beb: cmp    eax,r14d
    0x2715bee: jne    2715bc0
    0x2715bf0: mov    rdi,rbp
    0x2715bf3: call   1fb9418 <GameCore::Cache::District::Instance::IsPillaged() const@plt>
    0x2715bf8: test   al,al
    0x2715bfa: je     2715bc0
    0x2715bfc: mov    al,0x1
    0x2715bfe: jmp    2715c02
    0x2715c00: xor    eax,eax
    0x2715c02: pop    rbx
    0x2715c03: pop    r12
    0x2715c05: pop    r14
    0x2715c07: pop    r15
    0x2715c09: pop    rbp
    0x2715c0a: ret
    */
    throw "TODO: reconstruct 0x2715b70";
}
// XP2 pending 0x2715c10
bool GameCore::Cache::City::Districts::IsContaminated(GameCore::DistrictTypes eDistrictType) const {
    /* XP2 assembly
    0x2715c10: push   rbp
    0x2715c11: push   rbx
    0x2715c12: push   rax
    0x2715c13: mov    rbx,rdi
    0x2715c16: mov    edi,esi
    0x2715c18: call   1e28220 <GameCore::Types::GetIndex(GameCore::DistrictTypes)@plt>
    0x2715c1d: mov    ebp,eax
    0x2715c1f: mov    rsi,QWORD PTR [rbx]
    0x2715c22: mov    rbx,rsp
    0x2715c25: mov    rdi,rbx
    0x2715c28: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x2715c2d: mov    rdi,rbx
    0x2715c30: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2715c35: test   rax,rax
    0x2715c38: je     2715c4e
    0x2715c3a: mov    rdi,rax
    0x2715c3d: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x2715c42: mov    rdi,rax
    0x2715c45: mov    esi,ebp
    0x2715c47: call   1e4a360 <GameCore::City::Districts::IsContaminated(GameCore::DistrictTypes) const@plt>
    0x2715c4c: jmp    2715c50
    0x2715c4e: xor    eax,eax
    0x2715c50: add    rsp,0x8
    0x2715c54: pop    rbx
    0x2715c55: pop    rbp
    0x2715c56: ret
    */
    throw "TODO: reconstruct 0x2715c10";
}
// XP2 pending 0x2715ac0
const GameCore::Cache::District::Instance * GameCore::Cache::City::Districts::GetDistrictAt(int plotid) const {
    /* XP2 assembly
    0x2715ac0: push   rbp
    0x2715ac1: push   r15
    0x2715ac3: push   r14
    0x2715ac5: push   r13
    0x2715ac7: push   r12
    0x2715ac9: push   rbx
    0x2715aca: sub    rsp,0x18
    0x2715ace: mov    ebx,esi
    0x2715ad0: mov    r14,rdi
    0x2715ad3: call   1e24740 <GameCore::Cache::Map::GetInstance()@plt>
    0x2715ad8: lea    rdi,[rsp+0x8]
    0x2715add: mov    rsi,rax
    0x2715ae0: mov    edx,ebx
    0x2715ae2: call   1e36b60 <GameCore::Map::IInstance::GetPlotXY(int) const@plt>
    0x2715ae7: lea    r15,[r14+0x8]
    0x2715aeb: mov    rdi,r15
    0x2715aee: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2715af3: mov    rbx,rax
    0x2715af6: mov    rdi,r15
    0x2715af9: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2715afe: cmp    rbx,rax
    0x2715b01: je     2715b4d
    0x2715b03: lea    r12,[rsp+0x10]
    0x2715b08: lea    r13,[rsp+0x8]
    0x2715b0d: nop    DWORD PTR [rax]
    0x2715b10: mov    esi,DWORD PTR [rbx]
    0x2715b12: mov    rdi,r14
    0x2715b15: call   1fb58e0 <GameCore::Cache::City::Districts::Find(unsigned int) const@plt>
    0x2715b1a: mov    rbp,rax
    0x2715b1d: test   rbp,rbp
    0x2715b20: je     2715b3c
    0x2715b22: mov    rdi,r12
    0x2715b25: mov    rsi,rbp
    0x2715b28: call   1eadfa0 <GameCore::Cache::District::Instance::GetLocation() const@plt>
    0x2715b2d: mov    rdi,r12
    0x2715b30: mov    rsi,r13
    0x2715b33: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2715b38: test   al,al
    0x2715b3a: jne    2715b4f
    0x2715b3c: add    rbx,0x4
    0x2715b40: mov    rdi,r15
    0x2715b43: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2715b48: cmp    rbx,rax
    0x2715b4b: jne    2715b10
    0x2715b4d: xor    ebp,ebp
    0x2715b4f: mov    rax,rbp
    0x2715b52: add    rsp,0x18
    0x2715b56: pop    rbx
    0x2715b57: pop    r12
    0x2715b59: pop    r13
    0x2715b5b: pop    r14
    0x2715b5d: pop    r15
    0x2715b5f: pop    rbp
    0x2715b60: ret
    */
    throw "TODO: reconstruct 0x2715ac0";
}
// XP2 pending 0x2715940
const GameCore::Cache::District::Instance * GameCore::Cache::City::Districts::GetDistrict(GameCore::DistrictTypes eDistrictType) const {
    /* XP2 assembly
    0x2715940: push   rbp
    0x2715941: push   r15
    0x2715943: push   r14
    0x2715945: push   r12
    0x2715947: push   rbx
    0x2715948: mov    r15,rdi
    0x271594b: mov    edi,esi
    0x271594d: call   1e28220 <GameCore::Types::GetIndex(GameCore::DistrictTypes)@plt>
    0x2715952: mov    r14d,eax
    0x2715955: lea    r12,[r15+0x8]
    0x2715959: mov    rdi,r12
    0x271595c: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2715961: mov    rbx,rax
    0x2715964: jmp    2715974
    0x2715966: cs nop WORD PTR [rax+rax*1+0x0]
    0x2715970: add    rbx,0x4
    0x2715974: mov    rdi,r12
    0x2715977: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x271597c: cmp    rbx,rax
    0x271597f: je     27159a2
    0x2715981: mov    esi,DWORD PTR [rbx]
    0x2715983: mov    rdi,r15
    0x2715986: call   1fb58e0 <GameCore::Cache::City::Districts::Find(unsigned int) const@plt>
    0x271598b: mov    rbp,rax
    0x271598e: test   rbp,rbp
    0x2715991: je     2715970
    0x2715993: mov    rdi,rbp
    0x2715996: call   1fb88d0 <GameCore::Cache::District::Instance::GetType() const@plt>
    0x271599b: cmp    eax,r14d
    0x271599e: jne    2715970
    0x27159a0: jmp    27159a4
    0x27159a2: xor    ebp,ebp
    0x27159a4: mov    rax,rbp
    0x27159a7: pop    rbx
    0x27159a8: pop    r12
    0x27159aa: pop    r14
    0x27159ac: pop    r15
    0x27159ae: pop    rbp
    0x27159af: ret
    */
    throw "TODO: reconstruct 0x2715940";
}
// XP2 pending 0x2715c60
int GameCore::Cache::City::Districts::GetNumZonedDistrictsRequiringPopulation() const {
    /* XP2 assembly
    0x2715c60: mov    eax,DWORD PTR [rdi+0x20]
    0x2715c63: ret
    */
    throw "TODO: reconstruct 0x2715c60";
}
// XP2 pending 0x2715c70
int GameCore::Cache::City::Districts::GetNumAllowedDistrictsRequiringPopulation() const {
    /* XP2 assembly
    0x2715c70: mov    eax,DWORD PTR [rdi+0x24]
    0x2715c73: ret
    */
    throw "TODO: reconstruct 0x2715c70";
}
// XP2 pending 0x2715690
void GameCore::Cache::City::Districts::Fill(const GameCore::City::Districts * pkCityDistricts, GameCore::Cache::City::Districts::Values & kValues) {
    /* XP2 assembly
    0x2715690: push   r14
    0x2715692: push   rbx
    0x2715693: push   rax
    0x2715694: mov    r14,rsi
    0x2715697: mov    rbx,rdi
    0x271569a: mov    esi,0x1
    0x271569f: xor    edx,edx
    0x27156a1: mov    ecx,0x1
    0x27156a6: xor    r8d,r8d
    0x27156a9: xor    r9d,r9d
    0x27156ac: call   1fb89f0 <GameCore::City::Districts::GetNumDistricts(bool, bool, bool, bool, bool) const@plt>
    0x27156b1: mov    DWORD PTR [r14],eax
    0x27156b4: mov    rdi,rbx
    0x27156b7: call   1ece160 <GameCore::City::Districts::GetNumAllowedDistricts() const@plt>
    0x27156bc: mov    DWORD PTR [r14+0x4],eax
    0x27156c0: add    rsp,0x8
    0x27156c4: pop    rbx
    0x27156c5: pop    r14
    0x27156c7: ret
    */
    throw "TODO: reconstruct 0x2715690";
}
// XP2 pending 0x2715c80
void GameCore::Cache::City::Districts::Check(const GameCore::City::Districts * pkCityDistricts, const GameCore::Cache::City::Districts::Values & kValues) {
    /* XP2 assembly
    0x2715c80: push   rax
    0x2715c81: mov    rsi,rsp
    0x2715c84: call   1fb1150 <GameCore::Cache::City::Districts::Fill(GameCore::City::Districts const*, GameCore::Cache::City::Districts::Values&)@plt>
    0x2715c89: pop    rax
    0x2715c8a: ret
    */
    throw "TODO: reconstruct 0x2715c80";
}
#endif // XP2 scaffold
