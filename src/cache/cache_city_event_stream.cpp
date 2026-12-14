
#if 0 // XP2 scaffold
// GameCore::Cache::City::EventStream::Entry
// XP2 pending 0x2717e00
GameCore::Cache::City::EventStream::Entry::Entry() {
    /* XP2 assembly
    0x2717e00: push   rbp
    0x2717e01: push   r15
    0x2717e03: push   r14
    0x2717e05: push   r13
    0x2717e07: push   r12
    0x2717e09: push   rbx
    0x2717e0a: push   rax
    0x2717e0b: mov    rbx,rdi
    0x2717e0e: call   1f25180 <GameCore::Cache::City::EventStream::Entry::Common::Common()@plt>
    0x2717e13: lea    rdi,[rbx+0xa0]
    0x2717e1a: call   1f8b5f0 <GameCore::Cache::City::EventStream::Entry::Growth::Growth()@plt>
    0x2717e1f: lea    rdi,[rbx+0x140]
    0x2717e26: call   1e93c10 <GameCore::Cache::City::EventStream::Entry::Culture::Culture()@plt>
    0x2717e2b: lea    rdi,[rbx+0x15c]
    0x2717e32: call   1f53030 <GameCore::Cache::City::EventStream::Entry::Gold::Gold()@plt>
    0x2717e37: lea    r14,[rbx+0x168]
    0x2717e3e: mov    rdi,r14
    0x2717e41: call   1e241b0 <GameCore::Cache::City::EventStream::Entry::Religion::Religion()@plt>
    0x2717e46: lea    rdi,[rbx+0x1c8]
    0x2717e4d: call   1f8e5d0 <GameCore::Cache::City::EventStream::Entry::Districts::Districts()@plt>
    0x2717e52: lea    r15,[rbx+0x1d8]
    0x2717e59: mov    rdi,r15
    0x2717e5c: call   1effcc0 <GameCore::Cache::City::EventStream::Entry::Trade::Trade()@plt>
    0x2717e61: lea    r12,[rbx+0x2a0]
    0x2717e68: mov    rdi,r12
    0x2717e6b: call   1f11be0 <GameCore::Cache::City::EventStream::Entry::CulturalIdentity::CulturalIdentity()@plt>
    0x2717e70: lea    rbp,[rbx+0x388]
    0x2717e77: mov    rdi,rbp
    0x2717e7a: call   1f56c30 <GameCore::Cache::City::EventStream::Entry::Power::Power()@plt>
    0x2717e7f: lea    r13,[rbx+0x420]
    0x2717e86: mov    rdi,r13
    0x2717e89: call   1f46380 <GameCore::Cache::City::EventStream::Entry::CityAi::CityAi()@plt>
    0x2717e8e: lea    rdi,[rbx+0x4d8]
    0x2717e95: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x2717e9a: add    rsp,0x8
    0x2717e9e: pop    rbx
    0x2717e9f: pop    r12
    0x2717ea1: pop    r13
    0x2717ea3: pop    r14
    0x2717ea5: pop    r15
    0x2717ea7: pop    rbp
    0x2717ea8: ret
    0x2717ea9: mov    QWORD PTR [rsp],rax
    0x2717ead: mov    rdi,r13
    0x2717eb0: call   1efe0d0 <GameCore::Cache::City::EventStream::Entry::CityAi::~CityAi()@plt>
    0x2717eb5: jmp    2717ebb
    0x2717eb7: mov    QWORD PTR [rsp],rax
    0x2717ebb: mov    rdi,rbp
    0x2717ebe: call   1f1c440 <GameCore::Cache::City::EventStream::Entry::Power::~Power()@plt>
    0x2717ec3: jmp    2717ec9
    0x2717ec5: mov    QWORD PTR [rsp],rax
    0x2717ec9: mov    rdi,r12
    0x2717ecc: call   1e8c1b0 <GameCore::Cache::City::EventStream::Entry::CulturalIdentity::~CulturalIdentity()@plt>
    0x2717ed1: jmp    2717ed7
    0x2717ed3: mov    QWORD PTR [rsp],rax
    0x2717ed7: mov    rdi,r15
    0x2717eda: call   1e808c0 <GameCore::Cache::City::EventStream::Entry::Trade::~Trade()@plt>
    0x2717edf: jmp    2717ee5
    0x2717ee1: mov    QWORD PTR [rsp],rax
    0x2717ee5: mov    rdi,r14
    0x2717ee8: call   1e0e0f0 <GameCore::Cache::City::EventStream::Entry::Religion::~Religion()@plt>
    0x2717eed: jmp    2717ef3
    0x2717eef: mov    QWORD PTR [rsp],rax
    0x2717ef3: mov    rdi,rbx
    0x2717ef6: call   1ee5090 <GameCore::Cache::City::EventStream::Entry::Common::~Common()@plt>
    0x2717efb: mov    rdi,QWORD PTR [rsp]
    0x2717eff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2717e00";
}
// XP2 pending 0x2719130
GameCore::Cache::City::EventStream::Entry::~Entry() {
    /* XP2 assembly
    0x2719130: push   rbx
    0x2719131: mov    rbx,rdi
    0x2719134: lea    rdi,[rbx+0x4d8]
    0x271913b: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x2719140: lea    rdi,[rbx+0x420]
    0x2719147: call   1efe0d0 <GameCore::Cache::City::EventStream::Entry::CityAi::~CityAi()@plt>
    0x271914c: lea    rdi,[rbx+0x388]
    0x2719153: call   1f1c440 <GameCore::Cache::City::EventStream::Entry::Power::~Power()@plt>
    0x2719158: lea    rdi,[rbx+0x2a0]
    0x271915f: call   1e8c1b0 <GameCore::Cache::City::EventStream::Entry::CulturalIdentity::~CulturalIdentity()@plt>
    0x2719164: lea    rdi,[rbx+0x1d8]
    0x271916b: call   1e808c0 <GameCore::Cache::City::EventStream::Entry::Trade::~Trade()@plt>
    0x2719170: lea    rdi,[rbx+0x168]
    0x2719177: call   1e0e0f0 <GameCore::Cache::City::EventStream::Entry::Religion::~Religion()@plt>
    0x271917c: mov    rdi,rbx
    0x271917f: pop    rbx
    0x2719180: jmp    1ee5090 <GameCore::Cache::City::EventStream::Entry::Common::~Common()@plt>
    */
    throw "TODO: reconstruct 0x2719130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::EventStream::Entry::CityAi
// XP2 pending 0x2717fb0
GameCore::Cache::City::EventStream::Entry::CityAi::~CityAi() {
    /* XP2 assembly
    0x2717fb0: add    rdi,0x8
    0x2717fb4: jmp    1e1a930 <GameCore::Cache::AI::CityBuild::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x2717fb0";
}
// XP2 pending 0x2717fa0
GameCore::Cache::City::EventStream::Entry::CityAi::CityAi() {
    /* XP2 assembly
    0x2717fa0: mov    DWORD PTR [rdi],0x0
    0x2717fa6: add    rdi,0x8
    0x2717faa: jmp    1e208d0 <GameCore::Cache::AI::CityBuild::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2717fa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::EventStream::Entry::Common
// XP2 pending 0x2718000
GameCore::Cache::City::EventStream::Entry::Common::~Common() {
    /* XP2 assembly
    0x2718000: add    rdi,0x8
    0x2718004: jmp    1f07560 <GameCore::Cache::City::Instance::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x2718000";
}
// XP2 pending 0x2717f10
GameCore::Cache::City::EventStream::Entry::Common::Common() {
    /* XP2 assembly
    0x2717f10: mov    DWORD PTR [rdi],0x0
    0x2717f16: add    rdi,0x8
    0x2717f1a: jmp    1e7d090 <GameCore::Cache::City::Instance::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2717f10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::EventStream::Entry::CulturalIdentity
// XP2 pending 0x2717fd0
GameCore::Cache::City::EventStream::Entry::CulturalIdentity::~CulturalIdentity() {
    /* XP2 assembly
    0x2717fd0: add    rdi,0x8
    0x2717fd4: jmp    1e342c0 <GameCore::Cache::City::CulturalIdentity::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x2717fd0";
}
// XP2 pending 0x2717f80
GameCore::Cache::City::EventStream::Entry::CulturalIdentity::CulturalIdentity() {
    /* XP2 assembly
    0x2717f80: mov    DWORD PTR [rdi],0x0
    0x2717f86: add    rdi,0x8
    0x2717f8a: jmp    1e32d00 <GameCore::Cache::City::CulturalIdentity::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2717f80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::EventStream::Entry::Culture
// XP2 pending 0x2717f30
GameCore::Cache::City::EventStream::Entry::Culture::Culture() {
    /* XP2 assembly
    0x2717f30: mov    DWORD PTR [rdi],0x0
    0x2717f36: add    rdi,0x4
    0x2717f3a: jmp    1f35380 <GameCore::Cache::City::Culture::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2717f30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::EventStream::Entry::Districts
// XP2 pending 0x2717f60
GameCore::Cache::City::EventStream::Entry::Districts::Districts() {
    /* XP2 assembly
    0x2717f60: mov    DWORD PTR [rdi],0x0
    0x2717f66: ret
    */
    throw "TODO: reconstruct 0x2717f60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::EventStream::Entry::Gold
// XP2 pending 0x2717f40
GameCore::Cache::City::EventStream::Entry::Gold::Gold() {
    /* XP2 assembly
    0x2717f40: mov    DWORD PTR [rdi],0x0
    0x2717f46: ret
    */
    throw "TODO: reconstruct 0x2717f40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::EventStream::Entry::Growth
// XP2 pending 0x2717f20
GameCore::Cache::City::EventStream::Entry::Growth::Growth() {
    /* XP2 assembly
    0x2717f20: mov    DWORD PTR [rdi],0x0
    0x2717f26: add    rdi,0x4
    0x2717f2a: jmp    1e99350 <GameCore::Cache::City::Growth::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2717f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::EventStream::Entry::Power
// XP2 pending 0x2717fc0
GameCore::Cache::City::EventStream::Entry::Power::~Power() {
    /* XP2 assembly
    0x2717fc0: add    rdi,0x8
    0x2717fc4: jmp    1f58670 <GameCore::Cache::City::Power::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x2717fc0";
}
// XP2 pending 0x2717f90
GameCore::Cache::City::EventStream::Entry::Power::Power() {
    /* XP2 assembly
    0x2717f90: mov    DWORD PTR [rdi],0x0
    0x2717f96: add    rdi,0x8
    0x2717f9a: jmp    1f7c0b0 <GameCore::Cache::City::Power::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2717f90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::EventStream::Entry::Religion
// XP2 pending 0x2717ff0
GameCore::Cache::City::EventStream::Entry::Religion::~Religion() {
    /* XP2 assembly
    0x2717ff0: add    rdi,0x8
    0x2717ff4: jmp    1e435d0 <GameCore::Cache::City::Religion::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x2717ff0";
}
// XP2 pending 0x2717f50
GameCore::Cache::City::EventStream::Entry::Religion::Religion() {
    /* XP2 assembly
    0x2717f50: mov    DWORD PTR [rdi],0x0
    0x2717f56: add    rdi,0x8
    0x2717f5a: jmp    1f36db0 <GameCore::Cache::City::Religion::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2717f50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::EventStream::Entry::Trade
// XP2 pending 0x2717fe0
GameCore::Cache::City::EventStream::Entry::Trade::~Trade() {
    /* XP2 assembly
    0x2717fe0: add    rdi,0x8
    0x2717fe4: jmp    1e09c00 <GameCore::Cache::City::Trade::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x2717fe0";
}
// XP2 pending 0x2717f70
GameCore::Cache::City::EventStream::Entry::Trade::Trade() {
    /* XP2 assembly
    0x2717f70: mov    DWORD PTR [rdi],0x0
    0x2717f76: add    rdi,0x8
    0x2717f7a: jmp    1e70be0 <GameCore::Cache::City::Trade::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2717f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::EventStream::Manager
// XP2 pending 0x2717850
GameCore::Cache::City::EventStream::Manager::Manager() {
    /* XP2 assembly
    0x2717850: push   rbx
    0x2717851: mov    rbx,rdi
    0x2717854: call   1e81950 <GameCore::Cache::System::EventStream::IComponentManager::IComponentManager()@plt>
    0x2717859: mov    rax,QWORD PTR [rip+0x13efd00]        # 3b07560 <vtable for GameCore::Cache::City::EventStream::Manager+0x52b10>
    0x2717860: add    rax,0x10
    0x2717864: mov    QWORD PTR [rbx],rax
    0x2717867: pop    rbx
    0x2717868: ret
    */
    throw "TODO: reconstruct 0x2717850";
}
// XP2 pending 0x2716a60
uint GameCore::Cache::City::EventStream::Manager::Add(GameCore::Cache::City::EventStream::Command eCommand, const GameCore::City::Instance * pkCity, bool bChildObjects) {
    /* XP2 assembly
    0x2716a60: push   rbp
    0x2716a61: push   r15
    0x2716a63: push   r14
    0x2716a65: push   rbx
    0x2716a66: push   rax
    0x2716a67: mov    rbx,rsi
    0x2716a6a: mov    r15d,edi
    0x2716a6d: test   rbx,rbx
    0x2716a70: je     2716bfb
    0x2716a76: lea    rbp,[rip+0x14eb1c3]        # 3c01c40 <GameCore::Cache::City::EventStream::ms_aEventInstances>
    0x2716a7d: mov    rdi,rbp
    0x2716a80: call   1ec7420 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::Alloc()@plt>
    0x2716a85: mov    r14d,eax
    0x2716a88: mov    rdi,rbp
    0x2716a8b: mov    esi,r14d
    0x2716a8e: call   1e52ff0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::operator[](unsigned int)@plt>
    0x2716a93: mov    rbp,rax
    0x2716a96: lea    rsi,[rbp+0x8]
    0x2716a9a: mov    rdi,rbx
    0x2716a9d: call   1f31c10 <GameCore::Cache::City::Instance::Fill(GameCore::City::Instance const*, GameCore::Cache::City::Instance::Values&)@plt>
    0x2716aa2: mov    DWORD PTR [rbp+0x0],r15d
    0x2716aa6: mov    rdi,rbx
    0x2716aa9: call   1e792a0 <GameCore::City::Instance::GetGrowth() const@plt>
    0x2716aae: lea    rsi,[rbp+0xa4]
    0x2716ab5: mov    rdi,rax
    0x2716ab8: call   1ef4020 <GameCore::Cache::City::Growth::Fill(GameCore::City::Growth const*, GameCore::Cache::City::Growth::Values&)@plt>
    0x2716abd: mov    DWORD PTR [rbp+0xa0],0x3
    0x2716ac7: mov    rdi,rbx
    0x2716aca: call   1f3c170 <GameCore::City::Instance::GetCulture() const@plt>
    0x2716acf: lea    rsi,[rbp+0x144]
    0x2716ad6: mov    rdi,rax
    0x2716ad9: call   1ef5370 <GameCore::Cache::City::Culture::Fill(GameCore::City::Culture const*, GameCore::Cache::City::Culture::Values&)@plt>
    0x2716ade: mov    DWORD PTR [rbp+0x140],0x3
    0x2716ae8: mov    rdi,rbx
    0x2716aeb: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x2716af0: lea    rsi,[rbp+0x160]
    0x2716af7: mov    rdi,rax
    0x2716afa: call   1e35700 <GameCore::Cache::City::Gold::Fill(GameCore::City::Gold const*, GameCore::Cache::City::Gold::Values&)@plt>
    0x2716aff: mov    DWORD PTR [rbp+0x15c],0x3
    0x2716b09: mov    rdi,rbx
    0x2716b0c: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x2716b11: lea    rsi,[rbp+0x170]
    0x2716b18: mov    rdi,rax
    0x2716b1b: call   1e4a850 <GameCore::Cache::City::Religion::Fill(GameCore::City::Religion const*, GameCore::Cache::City::Religion::Values&)@plt>
    0x2716b20: mov    DWORD PTR [rbp+0x168],0x3
    0x2716b2a: mov    rdi,rbx
    0x2716b2d: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x2716b32: lea    rsi,[rbp+0x1cc]
    0x2716b39: mov    rdi,rax
    0x2716b3c: call   1fb1150 <GameCore::Cache::City::Districts::Fill(GameCore::City::Districts const*, GameCore::Cache::City::Districts::Values&)@plt>
    0x2716b41: mov    DWORD PTR [rbp+0x1c8],0x3
    0x2716b4b: mov    rdi,rbx
    0x2716b4e: call   1f19420 <GameCore::City::Instance::GetTrade() const@plt>
    0x2716b53: lea    rsi,[rbp+0x1e0]
    0x2716b5a: mov    rdi,rax
    0x2716b5d: call   1e4db00 <GameCore::Cache::City::Trade::Fill(GameCore::City::Trade const*, GameCore::Cache::City::Trade::Values&)@plt>
    0x2716b62: mov    DWORD PTR [rbp+0x1d8],0x3
    0x2716b6c: mov    rdi,rbx
    0x2716b6f: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x2716b74: lea    rsi,[rbp+0x2a8]
    0x2716b7b: mov    rdi,rax
    0x2716b7e: call   1faf6d0 <GameCore::Cache::City::CulturalIdentity::Fill(GameCore::City::CulturalIdentity const*, GameCore::Cache::City::CulturalIdentity::Values&)@plt>
    0x2716b83: mov    DWORD PTR [rbp+0x2a0],0x3
    0x2716b8d: mov    rdi,rbx
    0x2716b90: call   1f22fe0 <GameCore::City::Instance::GetPower() const@plt>
    0x2716b95: lea    rsi,[rbp+0x390]
    0x2716b9c: mov    rdi,rax
    0x2716b9f: call   1fb62c0 <GameCore::Cache::City::Power::Fill(GameCore::City::Power const*, GameCore::Cache::City::Power::Values&)@plt>
    0x2716ba4: mov    DWORD PTR [rbp+0x388],0x3
    0x2716bae: mov    rdi,rbx
    0x2716bb1: call   1e4fe50 <GameCore::City::Instance::HasCityBuildAI() const@plt>
    0x2716bb6: test   al,al
    0x2716bb8: je     2716bdb
    0x2716bba: mov    rdi,rbx
    0x2716bbd: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x2716bc2: lea    rsi,[rbp+0x428]
    0x2716bc9: mov    rdi,rax
    0x2716bcc: call   1ee6f50 <GameCore::Cache::AI::CityBuild::Fill(GameCore::AI::CityBuild const*, GameCore::Cache::AI::CityBuild::Values&)@plt>
    0x2716bd1: mov    DWORD PTR [rbp+0x420],0x3
    0x2716bdb: add    rbp,0x4d8
    0x2716be2: mov    rdi,rbx
    0x2716be5: call   1f4be80 <GameCore::City::IInstance::GetDynamicProperties() const@plt>
    0x2716bea: xor    edx,edx
    0x2716bec: xor    ecx,ecx
    0x2716bee: mov    rdi,rbp
    0x2716bf1: mov    rsi,rax
    0x2716bf4: call   1e73580 <Data::TypedVariantMap::Copy(Data::TypedVariantMap const&, Types::ArrayMap<unsigned int, bool, 128u, 1u, 0u, Platform::StaticHeapAllocator> const*, bool)@plt>
    0x2716bf9: jmp    2716c01
    0x2716bfb: mov    r14d,0xffffffff
    0x2716c01: mov    eax,r14d
    0x2716c04: add    rsp,0x8
    0x2716c08: pop    rbx
    0x2716c09: pop    r14
    0x2716c0b: pop    r15
    0x2716c0d: pop    rbp
    0x2716c0e: ret
    */
    throw "TODO: reconstruct 0x2716a60";
}
// XP2 pending 0x2716c10
void GameCore::Cache::City::EventStream::Manager::Process(uint uiID) {
    /* XP2 assembly
    0x2716c10: push   r14
    0x2716c12: push   rbx
    0x2716c13: push   rax
    0x2716c14: mov    ebx,edi
    0x2716c16: lea    rdi,[rip+0x14eb023]        # 3c01c40 <GameCore::Cache::City::EventStream::ms_aEventInstances>
    0x2716c1d: mov    esi,ebx
    0x2716c1f: call   1f02390 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::is_element_valid(unsigned int) const@plt>
    0x2716c24: test   al,al
    0x2716c26: je     2716c68
    0x2716c28: lea    rdi,[rip+0x14eb011]        # 3c01c40 <GameCore::Cache::City::EventStream::ms_aEventInstances>
    0x2716c2f: mov    esi,ebx
    0x2716c31: call   1e52ff0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::operator[](unsigned int)@plt>
    0x2716c36: mov    r14,rax
    0x2716c39: mov    edi,DWORD PTR [r14+0x20]
    0x2716c3d: call   1f0f740 <GameCore::Cache::Context::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2716c42: mov    rdi,rax
    0x2716c45: call   1e3e210 <GameCore::Cache::Player::Instance::EditCities()@plt>
    0x2716c4a: mov    edx,0x1
    0x2716c4f: mov    rdi,rax
    0x2716c52: mov    rsi,r14
    0x2716c55: call   1f8cac0 <GameCore::Cache::Player::Cities::Update(GameCore::Cache::City::EventStream::Entry const&, bool)@plt>
    0x2716c5a: mov    edi,ebx
    0x2716c5c: add    rsp,0x8
    0x2716c60: pop    rbx
    0x2716c61: pop    r14
    0x2716c63: jmp    1e386e0 <GameCore::Cache::City::EventStream::Manager::Destroy(unsigned int)@plt>
    0x2716c68: add    rsp,0x8
    0x2716c6c: pop    rbx
    0x2716c6d: pop    r14
    0x2716c6f: ret
    */
    throw "TODO: reconstruct 0x2716c10";
}
// XP2 pending 0x2716c70
void GameCore::Cache::City::EventStream::Manager::Destroy(uint uiID) {
    /* XP2 assembly
    0x2716c70: mov    eax,edi
    0x2716c72: lea    rdi,[rip+0x14eafc7]        # 3c01c40 <GameCore::Cache::City::EventStream::ms_aEventInstances>
    0x2716c79: mov    esi,eax
    0x2716c7b: jmp    1f12e40 <void GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504> >(GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>&, unsigned int)@plt>
    */
    throw "TODO: reconstruct 0x2716c70";
}
// XP2 pending 0x2716c80
void GameCore::Cache::City::EventStream::Manager::Clear() {
    /* XP2 assembly
    0x2716c80: lea    rdi,[rip+0x14eafb9]        # 3c01c40 <GameCore::Cache::City::EventStream::ms_aEventInstances>
    0x2716c87: jmp    1eb5f70 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::clear()@plt>
    */
    throw "TODO: reconstruct 0x2716c80";
}
// XP2 pending 0x2715d30
void GameCore::Cache::City::EventStream::Manager::Initialize() {
    /* XP2 assembly
    0x2715d30: push   rbx
    0x2715d31: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2715d36: lea    rdx,[rip+0x7f2028]        # 2f07d65 <typeinfo name for GameCore::Cache::CityCitizens::EventStream::Manager+0x35>
    0x2715d3d: mov    edi,0x8
    0x2715d42: mov    ecx,0x2c
    0x2715d47: mov    r8d,0x33
    0x2715d4d: xor    r9d,r9d
    0x2715d50: mov    esi,eax
    0x2715d52: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2715d57: mov    rbx,rax
    0x2715d5a: mov    rdi,rbx
    0x2715d5d: call   1e1d910 <GameCore::Cache::City::EventStream::Manager::Manager()@plt>
    0x2715d62: mov    rdi,rbx
    0x2715d65: call   1f1ca70 <GameCore::Cache::Dispatcher::Register(GameCore::Cache::System::EventStream::IComponentManager*)@plt>
    0x2715d6a: lea    rdi,[rip+0x7157c6]        # 2e2b537 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x377>
    0x2715d71: call   1eed6b0 <GameCore::Cache::Dispatcher::RegisterEntryType(char const*)@plt>
    0x2715d76: pop    rbx
    0x2715d77: jmp    1e5f8c0 <GameCore::Cache::City::EventStream::Manager::RegisterEvents()@plt>
    */
    throw "TODO: reconstruct 0x2715d30";
}
// XP2 pending 0x2716990
void GameCore::Cache::City::EventStream::Manager::Uninitialize() {
    /* XP2 assembly
    0x2716990: lea    rdi,[rip+0x14eb2a9]        # 3c01c40 <GameCore::Cache::City::EventStream::ms_aEventInstances>
    0x2716997: jmp    1f4a910 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::destroy()@plt>
    */
    throw "TODO: reconstruct 0x2716990";
}
// XP2 pending 0x27169b0
const char * GameCore::Cache::City::EventStream::Manager::GetName() const {
    /* XP2 assembly
    0x27169b0: lea    rax,[rip+0x83c4ca]        # 2f52e81 <typeinfo name for GameCore::Game::Religion+0x1d1>
    0x27169b7: ret
    */
    throw "TODO: reconstruct 0x27169b0";
}
// XP2 pending 0x27169c0
void GameCore::Cache::City::EventStream::Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    /* XP2 assembly
    0x27169c0: push   rbp
    0x27169c1: push   r14
    0x27169c3: push   rbx
    0x27169c4: sub    rsp,0x20
    0x27169c8: mov    rbx,rsi
    0x27169cb: lea    r14,[rsp+0x8]
    0x27169d0: mov    rdi,r14
    0x27169d3: call   1f6c580 <GameCore::Cache::System::EventStream::EntryStatus::EntryStatus()@plt>
    0x27169d8: mov    rdi,rbx
    0x27169db: mov    rsi,r14
    0x27169de: call   1e3fda0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::push_back(GameCore::Cache::System::EventStream::EntryStatus const&)@plt>
    0x27169e3: mov    rdi,rbx
    0x27169e6: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x27169eb: mov    DWORD PTR [rax],0xe431107f
    0x27169f1: lea    r14,[rip+0x14eb248]        # 3c01c40 <GameCore::Cache::City::EventStream::ms_aEventInstances>
    0x27169f8: mov    rdi,r14
    0x27169fb: call   1ee5fe0 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::size() const@plt>
    0x2716a00: mov    ebp,eax
    0x2716a02: mov    rdi,rbx
    0x2716a05: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2716a0a: mov    DWORD PTR [rax+0x4],ebp
    0x2716a0d: mov    rdi,r14
    0x2716a10: call   1f9b080 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::capacity() const@plt>
    0x2716a15: mov    ebp,eax
    0x2716a17: mov    rdi,rbx
    0x2716a1a: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2716a1f: mov    DWORD PTR [rax+0x8],ebp
    0x2716a22: mov    rdi,r14
    0x2716a25: call   1ec3760 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::entry_size() const@plt>
    0x2716a2a: mov    ebp,eax
    0x2716a2c: mov    rdi,rbx
    0x2716a2f: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2716a34: mov    DWORD PTR [rax+0x14],ebp
    0x2716a37: mov    rdi,r14
    0x2716a3a: call   1e17b20 <GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::City::EventStream::Entry>, 21504>::max_allocated() const@plt>
    0x2716a3f: mov    ebp,eax
    0x2716a41: mov    rdi,rbx
    0x2716a44: call   1e78dc0 <eastl::list<GameCore::Cache::System::EventStream::EntryStatus, eastl::allocator>::back()@plt>
    0x2716a49: mov    DWORD PTR [rax+0xc],ebp
    0x2716a4c: add    rsp,0x20
    0x2716a50: pop    rbx
    0x2716a51: pop    r14
    0x2716a53: pop    rbp
    0x2716a54: ret
    */
    throw "TODO: reconstruct 0x27169c0";
}
// XP2 pending 0x2717590
void GameCore::Cache::City::EventStream::Manager::PublishDestroy(uint hEvent, const GameCore::Player::ComponentID & kID) {
    /* XP2 assembly
    0x2717590: push   rbp
    0x2717591: push   r15
    0x2717593: push   r14
    0x2717595: push   rbx
    0x2717596: push   rax
    0x2717597: mov    r14d,edi
    0x271759a: mov    rdi,rsi
    0x271759d: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x27175a2: mov    edi,0x2
    0x27175a7: xor    edx,edx
    0x27175a9: mov    rsi,rax
    0x27175ac: call   1efe230 <GameCore::Cache::City::EventStream::Manager::Add(GameCore::Cache::City::EventStream::Command, GameCore::City::Instance const*, bool)@plt>
    0x27175b1: mov    ebp,eax
    0x27175b3: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x27175b8: mov    rbx,rax
    0x27175bb: mov    rax,QWORD PTR [rbx]
    0x27175be: mov    r15,QWORD PTR [rax+0xb8]
    0x27175c5: mov    rdi,rsp
    0x27175c8: mov    esi,0xe431107f
    0x27175cd: mov    edx,ebp
    0x27175cf: call   1f5e640 <GameCore::Events::CacheEventStreamID::CacheEventStreamID(unsigned int, unsigned int)@plt>
    0x27175d4: mov    rdx,QWORD PTR [rsp]
    0x27175d8: mov    rdi,rbx
    0x27175db: mov    esi,r14d
    0x27175de: call   r15
    0x27175e1: add    rsp,0x8
    0x27175e5: pop    rbx
    0x27175e6: pop    r14
    0x27175e8: pop    r15
    0x27175ea: pop    rbp
    0x27175eb: ret
    */
    throw "TODO: reconstruct 0x2717590";
}
// XP2 pending 0x2715d80
void GameCore::Cache::City::EventStream::Manager::RegisterEvents() {
    /* XP2 assembly
    0x2715d80: push   r15
    0x2715d82: push   r14
    0x2715d84: push   r12
    0x2715d86: push   rbx
    0x2715d87: sub    rsp,0x9f8
    0x2715d8e: mov    rsi,QWORD PTR [rip+0x14066cb]        # 3b1c460 <GameCore::Cache::City::EventStream::Manager::OnBuildingChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x14057d0>
    0x2715d95: lea    r14,[rsp+0x9e0]
    0x2715d9d: mov    rdi,r14
    0x2715da0: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2715da5: mov    r15,QWORD PTR [rip+0x14098dc]        # 3b1f688 <GameCore::Cache::City::EventStream::Manager::OnCityCacheUpdate(GameCore::Events::CacheEventData const&)+0x14089a8>
    0x2715dac: lea    rbx,[rsp+0x9c8]
    0x2715db4: mov    rdi,rbx
    0x2715db7: mov    rsi,r15
    0x2715dba: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2715dbf: mov    edi,0xe66012a7
    0x2715dc4: mov    rsi,r14
    0x2715dc7: mov    rdx,rbx
    0x2715dca: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2715dcf: mov    r14,QWORD PTR [rip+0x13f7ea2]        # 3b0dc78 <GameCore::Cache::City::EventStream::Manager::OnBuildingAddedToMap(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13f6f78>
    0x2715dd6: lea    r12,[rsp+0x9b0]
    0x2715dde: mov    rdi,r12
    0x2715de1: mov    rsi,r14
    0x2715de4: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2715de9: lea    rbx,[rsp+0x998]
    0x2715df1: mov    rdi,rbx
    0x2715df4: mov    rsi,r15
    0x2715df7: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2715dfc: mov    edi,0x7c83dae
    0x2715e01: mov    rsi,r12
    0x2715e04: mov    rdx,rbx
    0x2715e07: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2715e0c: lea    r12,[rsp+0x980]
    0x2715e14: mov    rdi,r12
    0x2715e17: mov    rsi,r14
    0x2715e1a: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2715e1f: lea    rbx,[rsp+0x968]
    0x2715e27: mov    rdi,rbx
    0x2715e2a: mov    rsi,r15
    0x2715e2d: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2715e32: mov    edi,0xe074eef4
    0x2715e37: mov    rsi,r12
    0x2715e3a: mov    rdx,rbx
    0x2715e3d: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2715e42: mov    rsi,QWORD PTR [rip+0x1402647]        # 3b18490 <GameCore::Cache::City::EventStream::Manager::OnCityAddedToMap(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1401700>
    0x2715e49: lea    r14,[rsp+0x950]
    0x2715e51: mov    rdi,r14
    0x2715e54: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2715e59: lea    rbx,[rsp+0x938]
    0x2715e61: mov    rdi,rbx
    0x2715e64: mov    rsi,r15
    0x2715e67: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2715e6c: mov    edi,0xfa5b1159
    0x2715e71: mov    rsi,r14
    0x2715e74: mov    rdx,rbx
    0x2715e77: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2715e7c: mov    r14,QWORD PTR [rip+0x13f4a3d]        # 3b0a8c0 <GameCore::Cache::City::EventStream::Manager::OnCityFocusChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13f3b00>
    0x2715e83: lea    r12,[rsp+0x920]
    0x2715e8b: mov    rdi,r12
    0x2715e8e: mov    rsi,r14
    0x2715e91: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2715e96: lea    rbx,[rsp+0x908]
    0x2715e9e: mov    rdi,rbx
    0x2715ea1: mov    rsi,r15
    0x2715ea4: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2715ea9: mov    edi,0x2b1ba0f8
    0x2715eae: mov    rsi,r12
    0x2715eb1: mov    rdx,rbx
    0x2715eb4: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2715eb9: mov    rsi,QWORD PTR [rip+0x13f29c8]        # 3b08888 <GameCore::Cache::City::EventStream::Manager::OnCityRemovedFromMap(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13f1a98>
    0x2715ec0: lea    r12,[rsp+0x8f0]
    0x2715ec8: mov    rdi,r12
    0x2715ecb: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2715ed0: lea    rbx,[rsp+0x8d8]
    0x2715ed8: mov    rdi,rbx
    0x2715edb: mov    rsi,r15
    0x2715ede: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2715ee3: mov    edi,0x53f22816
    0x2715ee8: mov    rsi,r12
    0x2715eeb: mov    rdx,rbx
    0x2715eee: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2715ef3: lea    r12,[rsp+0x8c0]
    0x2715efb: mov    rdi,r12
    0x2715efe: mov    rsi,r14
    0x2715f01: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2715f06: lea    rbx,[rsp+0x8a8]
    0x2715f0e: mov    rdi,rbx
    0x2715f11: mov    rsi,r15
    0x2715f14: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2715f19: mov    edi,0xe808a01e
    0x2715f1e: mov    rsi,r12
    0x2715f21: mov    rdx,rbx
    0x2715f24: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2715f29: mov    rsi,QWORD PTR [rip+0x14073b0]        # 3b1d2e0 <GameCore::Cache::City::EventStream::Manager::OnCityWorkerChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x14064e0>
    0x2715f30: lea    r14,[rsp+0x890]
    0x2715f38: mov    rdi,r14
    0x2715f3b: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2715f40: lea    rbx,[rsp+0x878]
    0x2715f48: mov    rdi,rbx
    0x2715f4b: mov    rsi,r15
    0x2715f4e: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2715f53: mov    edi,0xc2f385c0
    0x2715f58: mov    rsi,r14
    0x2715f5b: mov    rdx,rbx
    0x2715f5e: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2715f63: mov    rsi,QWORD PTR [rip+0x14085c6]        # 3b1e530 <GameCore::Cache::City::EventStream::Manager::OnCityNameChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1407700>
    0x2715f6a: lea    r14,[rsp+0x860]
    0x2715f72: mov    rdi,r14
    0x2715f75: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2715f7a: lea    rbx,[rsp+0x848]
    0x2715f82: mov    rdi,rbx
    0x2715f85: mov    rsi,r15
    0x2715f88: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2715f8d: mov    edi,0xd4820ab3
    0x2715f92: mov    rsi,r14
    0x2715f95: mov    rdx,rbx
    0x2715f98: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2715f9d: mov    rsi,QWORD PTR [rip+0x1408784]        # 3b1e728 <GameCore::Cache::City::EventStream::Manager::OnCityPropertyChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x14078c8>
    0x2715fa4: lea    r14,[rsp+0x830]
    0x2715fac: mov    rdi,r14
    0x2715faf: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2715fb4: lea    rbx,[rsp+0x818]
    0x2715fbc: mov    rdi,rbx
    0x2715fbf: mov    rsi,r15
    0x2715fc2: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2715fc7: mov    edi,0x30fbf8d2
    0x2715fcc: mov    rsi,r14
    0x2715fcf: mov    rdx,rbx
    0x2715fd2: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2715fd7: mov    rsi,QWORD PTR [rip+0x1404c12]        # 3b1abf0 <GameCore::Cache::City::EventStream::Manager::OnCityPopulationChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1403d60>
    0x2715fde: lea    r14,[rsp+0x800]
    0x2715fe6: mov    rdi,r14
    0x2715fe9: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2715fee: lea    rbx,[rsp+0x7e8]
    0x2715ff6: mov    rdi,rbx
    0x2715ff9: mov    rsi,r15
    0x2715ffc: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2716001: mov    edi,0x10419f1f
    0x2716006: mov    rsi,r14
    0x2716009: mov    rdx,rbx
    0x271600c: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2716011: mov    rsi,QWORD PTR [rip+0x13f0de8]        # 3b06e00 <GameCore::Cache::City::EventStream::Manager::OnReligionChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13eff40>
    0x2716018: lea    r14,[rsp+0x7d0]
    0x2716020: mov    rdi,r14
    0x2716023: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2716028: lea    rbx,[rsp+0x7b8]
    0x2716030: mov    rdi,rbx
    0x2716033: mov    rsi,r15
    0x2716036: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x271603b: mov    edi,0x51c84cba
    0x2716040: mov    rsi,r14
    0x2716043: mov    rdx,rbx
    0x2716046: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x271604b: mov    rsi,QWORD PTR [rip+0x13efff6]        # 3b06048 <GameCore::Cache::City::EventStream::Manager::OnReligionFollowersChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13ef158>
    0x2716052: lea    r14,[rsp+0x7a0]
    0x271605a: mov    rdi,r14
    0x271605d: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2716062: lea    rbx,[rsp+0x788]
    0x271606a: mov    rdi,rbx
    0x271606d: mov    rsi,r15
    0x2716070: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2716075: mov    edi,0x99e85ec6
    0x271607a: mov    rsi,r14
    0x271607d: mov    rdx,rbx
    0x2716080: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2716085: mov    rsi,QWORD PTR [rip+0x140a4a4]        # 3b20530 <GameCore::Cache::City::EventStream::Manager::OnCityMadePurchase(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1409610>
    0x271608c: lea    r14,[rsp+0x770]
    0x2716094: mov    rdi,r14
    0x2716097: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x271609c: lea    rbx,[rsp+0x758]
    0x27160a4: mov    rdi,rbx
    0x27160a7: mov    rsi,r15
    0x27160aa: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27160af: mov    edi,0x418bc436
    0x27160b4: mov    rsi,r14
    0x27160b7: mov    rdx,rbx
    0x27160ba: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27160bf: mov    rsi,QWORD PTR [rip+0x13fd612]        # 3b136d8 <GameCore::Cache::City::EventStream::Manager::OnCityYieldModifiersChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13fc788>
    0x27160c6: lea    r14,[rsp+0x740]
    0x27160ce: mov    rdi,r14
    0x27160d1: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27160d6: lea    rbx,[rsp+0x728]
    0x27160de: mov    rdi,rbx
    0x27160e1: mov    rsi,r15
    0x27160e4: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27160e9: mov    edi,0xef1e2348
    0x27160ee: mov    rsi,r14
    0x27160f1: mov    rdx,rbx
    0x27160f4: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27160f9: mov    r14,QWORD PTR [rip+0x1401fd0]        # 3b180d0 <GameCore::Cache::City::EventStream::Manager::OnImprovementChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1401150>
    0x2716100: lea    r12,[rsp+0x710]
    0x2716108: mov    rdi,r12
    0x271610b: mov    rsi,r14
    0x271610e: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2716113: lea    rbx,[rsp+0x6f8]
    0x271611b: mov    rdi,rbx
    0x271611e: mov    rsi,r15
    0x2716121: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2716126: mov    edi,0xe5b20b82
    0x271612b: mov    rsi,r12
    0x271612e: mov    rdx,rbx
    0x2716131: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2716136: lea    r12,[rsp+0x6e0]
    0x271613e: mov    rdi,r12
    0x2716141: mov    rsi,r14
    0x2716144: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2716149: lea    rbx,[rsp+0x6c8]
    0x2716151: mov    rdi,rbx
    0x2716154: mov    rsi,r15
    0x2716157: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x271615c: mov    edi,0x30ae2a3d
    0x2716161: mov    rsi,r12
    0x2716164: mov    rdx,rbx
    0x2716167: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x271616c: lea    r12,[rsp+0x6b0]
    0x2716174: mov    rdi,r12
    0x2716177: mov    rsi,r14
    0x271617a: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x271617f: lea    rbx,[rsp+0x698]
    0x2716187: mov    rdi,rbx
    0x271618a: mov    rsi,r15
    0x271618d: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2716192: mov    edi,0xb1a27578
    0x2716197: mov    rsi,r12
    0x271619a: mov    rdx,rbx
    0x271619d: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27161a2: mov    rsi,QWORD PTR [rip+0x13f61b7]        # 3b0c360 <GameCore::Cache::City::EventStream::Manager::OnDistrictChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13f5340>
    0x27161a9: lea    r14,[rsp+0x680]
    0x27161b1: mov    rdi,r14
    0x27161b4: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27161b9: lea    rbx,[rsp+0x668]
    0x27161c1: mov    rdi,rbx
    0x27161c4: mov    rsi,r15
    0x27161c7: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27161cc: mov    edi,0xc3183902
    0x27161d1: mov    rsi,r14
    0x27161d4: mov    rdx,rbx
    0x27161d7: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27161dc: mov    rsi,QWORD PTR [rip+0x13f77a5]        # 3b0d988 <GameCore::Cache::City::EventStream::Manager::OnCapitalCityChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13f68f8>
    0x27161e3: lea    r14,[rsp+0x650]
    0x27161eb: mov    rdi,r14
    0x27161ee: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27161f3: lea    rbx,[rsp+0x638]
    0x27161fb: mov    rdi,rbx
    0x27161fe: mov    rsi,r15
    0x2716201: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2716206: mov    edi,0x7bbbe6e0
    0x271620b: mov    rsi,r14
    0x271620e: mov    rdx,rbx
    0x2716211: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2716216: mov    rsi,QWORD PTR [rip+0x13f5b6b]        # 3b0bd88 <GameCore::Cache::City::EventStream::Manager::OnCityCommandStarted(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13f4cc8>
    0x271621d: lea    r14,[rsp+0x620]
    0x2716225: mov    rdi,r14
    0x2716228: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x271622d: lea    rbx,[rsp+0x608]
    0x2716235: mov    rdi,rbx
    0x2716238: mov    rsi,r15
    0x271623b: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2716240: mov    edi,0x1d103404
    0x2716245: mov    rsi,r14
    0x2716248: mov    rdx,rbx
    0x271624b: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2716250: mov    r14,QWORD PTR [rip+0x140a419]        # 3b20670 <GameCore::Cache::City::EventStream::Manager::OnTradeRouteActivityChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1409580>
    0x2716257: lea    r12,[rsp+0x5f0]
    0x271625f: mov    rdi,r12
    0x2716262: mov    rsi,r14
    0x2716265: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x271626a: lea    rbx,[rsp+0x5d8]
    0x2716272: mov    rdi,rbx
    0x2716275: mov    rsi,r15
    0x2716278: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x271627d: mov    edi,0x5d706996
    0x2716282: mov    rsi,r12
    0x2716285: mov    rdx,rbx
    0x2716288: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x271628d: lea    r12,[rsp+0x5c0]
    0x2716295: mov    rdi,r12
    0x2716298: mov    rsi,r14
    0x271629b: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27162a0: lea    rbx,[rsp+0x5a8]
    0x27162a8: mov    rdi,rbx
    0x27162ab: mov    rsi,r15
    0x27162ae: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27162b3: mov    edi,0x14deda5a
    0x27162b8: mov    rsi,r12
    0x27162bb: mov    rdx,rbx
    0x27162be: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27162c3: mov    rsi,QWORD PTR [rip+0x13fe196]        # 3b14460 <GameCore::Cache::City::EventStream::Manager::OnWarDeclared(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13fd320>
    0x27162ca: lea    r14,[rsp+0x590]
    0x27162d2: mov    rdi,r14
    0x27162d5: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27162da: lea    rbx,[rsp+0x578]
    0x27162e2: mov    rdi,rbx
    0x27162e5: mov    rsi,r15
    0x27162e8: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27162ed: mov    edi,0x7dddaff1
    0x27162f2: mov    rsi,r14
    0x27162f5: mov    rdx,rbx
    0x27162f8: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27162fd: mov    rsi,QWORD PTR [rip+0x13fe9dc]        # 3b14ce0 <GameCore::Cache::City::EventStream::Manager::OnPeaceMade(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13fdb80>
    0x2716304: lea    r14,[rsp+0x560]
    0x271630c: mov    rdi,r14
    0x271630f: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2716314: lea    rbx,[rsp+0x548]
    0x271631c: mov    rdi,rbx
    0x271631f: mov    rsi,r15
    0x2716322: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2716327: mov    edi,0x41d2c9c0
    0x271632c: mov    rsi,r14
    0x271632f: mov    rdx,rbx
    0x2716332: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2716337: mov    rsi,QWORD PTR [rip+0x13f4d62]        # 3b0b0a0 <GameCore::Cache::City::EventStream::Manager::OnResearchCompleted(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13f3f20>
    0x271633e: lea    r14,[rsp+0x530]
    0x2716346: mov    rdi,r14
    0x2716349: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x271634e: lea    rbx,[rsp+0x518]
    0x2716356: mov    rdi,rbx
    0x2716359: mov    rsi,r15
    0x271635c: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2716361: mov    edi,0xf621c5ac
    0x2716366: mov    rsi,r14
    0x2716369: mov    rdx,rbx
    0x271636c: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2716371: mov    r14,QWORD PTR [rip+0x13fa858]        # 3b10bd0 <GameCore::Cache::City::EventStream::Manager::OnPolicyChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13f9a40>
    0x2716378: lea    r12,[rsp+0x500]
    0x2716380: mov    rdi,r12
    0x2716383: mov    rsi,r14
    0x2716386: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x271638b: lea    rbx,[rsp+0x4e8]
    0x2716393: mov    rdi,rbx
    0x2716396: mov    rsi,r15
    0x2716399: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x271639e: mov    edi,0x44855c91
    0x27163a3: mov    rsi,r12
    0x27163a6: mov    rdx,rbx
    0x27163a9: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27163ae: lea    r12,[rsp+0x4d0]
    0x27163b6: mov    rdi,r12
    0x27163b9: mov    rsi,r14
    0x27163bc: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27163c1: lea    rbx,[rsp+0x4b8]
    0x27163c9: mov    rdi,rbx
    0x27163cc: mov    rsi,r15
    0x27163cf: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27163d4: mov    edi,0xd127ff37
    0x27163d9: mov    rsi,r12
    0x27163dc: mov    rdx,rbx
    0x27163df: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27163e4: lea    r12,[rsp+0x4a0]
    0x27163ec: mov    rdi,r12
    0x27163ef: mov    rsi,r14
    0x27163f2: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27163f7: lea    rbx,[rsp+0x488]
    0x27163ff: mov    rdi,rbx
    0x2716402: mov    rsi,r15
    0x2716405: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x271640a: mov    edi,0xd559f80d
    0x271640f: mov    rsi,r12
    0x2716412: mov    rdx,rbx
    0x2716415: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x271641a: mov    rsi,QWORD PTR [rip+0x13fdaf7]        # 3b13f18 <GameCore::Cache::City::EventStream::Manager::OnGreatPersonActivated(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13fcd48>
    0x2716421: lea    r14,[rsp+0x470]
    0x2716429: mov    rdi,r14
    0x271642c: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2716431: lea    rbx,[rsp+0x458]
    0x2716439: mov    rdi,rbx
    0x271643c: mov    rsi,r15
    0x271643f: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2716444: mov    edi,0x379681d
    0x2716449: mov    rsi,r14
    0x271644c: mov    rdx,rbx
    0x271644f: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2716454: mov    rsi,QWORD PTR [rip+0x13f8a2d]        # 3b0ee88 <GameCore::Cache::City::EventStream::Manager::OnAiAdvisorUpdated(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13f7c98>
    0x271645b: lea    r14,[rsp+0x440]
    0x2716463: mov    rdi,r14
    0x2716466: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x271646b: lea    rbx,[rsp+0x428]
    0x2716473: mov    rdi,rbx
    0x2716476: mov    rsi,r15
    0x2716479: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x271647e: mov    edi,0xa235ddf7
    0x2716483: mov    rsi,r14
    0x2716486: mov    rdx,rbx
    0x2716489: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x271648e: mov    rsi,QWORD PTR [rip+0x13fe8db]        # 3b14d70 <GameCore::Cache::City::EventStream::Manager::OnGoodyHutReward(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13fdb70>
    0x2716495: lea    r14,[rsp+0x410]
    0x271649d: mov    rdi,r14
    0x27164a0: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27164a5: lea    rbx,[rsp+0x3f8]
    0x27164ad: mov    rdi,rbx
    0x27164b0: mov    rsi,r15
    0x27164b3: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27164b8: mov    edi,0xc08fc0f9
    0x27164bd: mov    rsi,r14
    0x27164c0: mov    rdx,rbx
    0x27164c3: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27164c8: mov    rsi,QWORD PTR [rip+0x13f4ca1]        # 3b0b170 <GameCore::Cache::City::EventStream::Manager::OnCityOccupationChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13f3f30>
    0x27164cf: lea    r14,[rsp+0x3e0]
    0x27164d7: mov    rdi,r14
    0x27164da: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27164df: lea    rbx,[rsp+0x3c8]
    0x27164e7: mov    rdi,rbx
    0x27164ea: mov    rsi,r15
    0x27164ed: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27164f2: mov    edi,0xde2d2813
    0x27164f7: mov    rsi,r14
    0x27164fa: mov    rdx,rbx
    0x27164fd: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2716502: mov    rsi,QWORD PTR [rip+0x13fa81f]        # 3b10d28 <GameCore::Cache::City::EventStream::Manager::OnPlayerResourceChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13f9aa8>
    0x2716509: lea    r14,[rsp+0x3b0]
    0x2716511: mov    rdi,r14
    0x2716514: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2716519: lea    rbx,[rsp+0x398]
    0x2716521: mov    rdi,rbx
    0x2716524: mov    rsi,r15
    0x2716527: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x271652c: mov    edi,0x1153df52
    0x2716531: mov    rsi,r14
    0x2716534: mov    rdx,rbx
    0x2716537: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x271653c: mov    rsi,QWORD PTR [rip+0x13fe645]        # 3b14b88 <GameCore::Cache::City::EventStream::Manager::OnCityTransfered(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13fd8c8>
    0x2716543: lea    r14,[rsp+0x380]
    0x271654b: mov    rdi,r14
    0x271654e: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2716553: lea    rbx,[rsp+0x368]
    0x271655b: mov    rdi,rbx
    0x271655e: mov    rsi,r15
    0x2716561: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2716566: mov    edi,0xe05ec908
    0x271656b: mov    rsi,r14
    0x271656e: mov    rdx,rbx
    0x2716571: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2716576: mov    rsi,QWORD PTR [rip+0x13f7973]        # 3b0def0 <GameCore::Cache::City::EventStream::Manager::OnGovernorAssigned(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13f6bd0>
    0x271657d: lea    r14,[rsp+0x350]
    0x2716585: mov    rdi,r14
    0x2716588: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x271658d: lea    rbx,[rsp+0x338]
    0x2716595: mov    rdi,rbx
    0x2716598: mov    rsi,r15
    0x271659b: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27165a0: mov    edi,0xcf9c73f1
    0x27165a5: mov    rsi,r14
    0x27165a8: mov    rdx,rbx
    0x27165ab: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27165b0: mov    rsi,QWORD PTR [rip+0x13f1d09]        # 3b082c0 <GameCore::Cache::City::EventStream::Manager::OnGovernorEstablished(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13f0f60>
    0x27165b7: lea    r14,[rsp+0x320]
    0x27165bf: mov    rdi,r14
    0x27165c2: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27165c7: lea    rbx,[rsp+0x308]
    0x27165cf: mov    rdi,rbx
    0x27165d2: mov    rsi,r15
    0x27165d5: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27165da: mov    edi,0xdb0807b6
    0x27165df: mov    rsi,r14
    0x27165e2: mov    rdx,rbx
    0x27165e5: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27165ea: mov    rsi,QWORD PTR [rip+0x13f828f]        # 3b0e880 <GameCore::Cache::City::EventStream::Manager::OnGovernorChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13f74e0>
    0x27165f1: lea    r14,[rsp+0x2f0]
    0x27165f9: mov    rdi,r14
    0x27165fc: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2716601: lea    rbx,[rsp+0x2d8]
    0x2716609: mov    rdi,rbx
    0x271660c: mov    rsi,r15
    0x271660f: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2716614: mov    edi,0xcb6c9e05
    0x2716619: mov    rsi,r14
    0x271661c: mov    rdx,rbx
    0x271661f: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2716624: mov    rsi,QWORD PTR [rip+0x1401315]        # 3b17940 <GameCore::Cache::City::EventStream::Manager::OnGovernorPromoted(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1400590>
    0x271662b: lea    r14,[rsp+0x2c0]
    0x2716633: mov    rdi,r14
    0x2716636: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x271663b: lea    rbx,[rsp+0x2a8]
    0x2716643: mov    rdi,rbx
    0x2716646: mov    rsi,r15
    0x2716649: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x271664e: mov    edi,0x8c6b2399
    0x2716653: mov    rsi,r14
    0x2716656: mov    rdx,rbx
    0x2716659: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x271665e: mov    rsi,QWORD PTR [rip+0x13febab]        # 3b15210 <GameCore::Cache::City::EventStream::Manager::OnCityLoyaltyChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13fde50>
    0x2716665: lea    r14,[rsp+0x290]
    0x271666d: mov    rdi,r14
    0x2716670: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2716675: lea    rbx,[rsp+0x278]
    0x271667d: mov    rdi,rbx
    0x2716680: mov    rsi,r15
    0x2716683: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2716688: mov    edi,0x89de2474
    0x271668d: mov    rsi,r14
    0x2716690: mov    rdx,rbx
    0x2716693: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2716698: mov    rsi,QWORD PTR [rip+0x1407b39]        # 3b1e1d8 <GameCore::Cache::City::EventStream::Manager::OnCulturalIdentityConversionOutcomeChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1406dd8>
    0x271669f: lea    r14,[rsp+0x260]
    0x27166a7: mov    rdi,r14
    0x27166aa: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27166af: lea    rbx,[rsp+0x248]
    0x27166b7: mov    rdi,rbx
    0x27166ba: mov    rsi,r15
    0x27166bd: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27166c2: mov    edi,0x242e68c
    0x27166c7: mov    rsi,r14
    0x27166ca: mov    rdx,rbx
    0x27166cd: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27166d2: mov    rsi,QWORD PTR [rip+0x140534f]        # 3b1ba28 <GameCore::Cache::City::EventStream::Manager::OnCulturalIdentityPerturnFromModifiersChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x14045e8>
    0x27166d9: lea    r14,[rsp+0x230]
    0x27166e1: mov    rdi,r14
    0x27166e4: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27166e9: lea    rbx,[rsp+0x218]
    0x27166f1: mov    rdi,rbx
    0x27166f4: mov    rsi,r15
    0x27166f7: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27166fc: mov    edi,0x312df0f6
    0x2716701: mov    rsi,r14
    0x2716704: mov    rdx,rbx
    0x2716707: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x271670c: mov    rsi,QWORD PTR [rip+0x1409fd5]        # 3b206e8 <GameCore::Cache::City::EventStream::Manager::OnPlayerAgeChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1409268>
    0x2716713: lea    r14,[rsp+0x200]
    0x271671b: mov    rdi,r14
    0x271671e: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2716723: lea    rbx,[rsp+0x1e8]
    0x271672b: mov    rdi,rbx
    0x271672e: mov    rsi,r15
    0x2716731: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2716736: mov    edi,0x2c333ac8
    0x271673b: mov    rsi,r14
    0x271673e: mov    rdx,rbx
    0x2716741: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2716746: mov    rsi,QWORD PTR [rip+0x13f8643]        # 3b0ed90 <GameCore::Cache::City::EventStream::Manager::OnPlayerDarkAgeChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13f7900>
    0x271674d: lea    r14,[rsp+0x1d0]
    0x2716755: mov    rdi,r14
    0x2716758: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x271675d: lea    rbx,[rsp+0x1b8]
    0x2716765: mov    rdi,rbx
    0x2716768: mov    rsi,r15
    0x271676b: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2716770: mov    edi,0xa7e78c7a
    0x2716775: mov    rsi,r14
    0x2716778: mov    rdx,rbx
    0x271677b: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2716780: mov    r14,QWORD PTR [rip+0x13f1c01]        # 3b08388 <GameCore::Cache::City::EventStream::Manager::OnEmergencyUpdate(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13f0ee8>
    0x2716787: lea    r12,[rsp+0x1a0]
    0x271678f: mov    rdi,r12
    0x2716792: mov    rsi,r14
    0x2716795: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x271679a: lea    rbx,[rsp+0x188]
    0x27167a2: mov    rdi,rbx
    0x27167a5: mov    rsi,r15
    0x27167a8: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27167ad: mov    edi,0x5a1081ff
    0x27167b2: mov    rsi,r12
    0x27167b5: mov    rdx,rbx
    0x27167b8: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27167bd: lea    r12,[rsp+0x170]
    0x27167c5: mov    rdi,r12
    0x27167c8: mov    rsi,r14
    0x27167cb: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27167d0: lea    rbx,[rsp+0x158]
    0x27167d8: mov    rdi,rbx
    0x27167db: mov    rsi,r15
    0x27167de: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27167e3: mov    edi,0xe0e14d36
    0x27167e8: mov    rsi,r12
    0x27167eb: mov    rdx,rbx
    0x27167ee: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27167f3: lea    r12,[rsp+0x140]
    0x27167fb: mov    rdi,r12
    0x27167fe: mov    rsi,r14
    0x2716801: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2716806: lea    rbx,[rsp+0x128]
    0x271680e: mov    rdi,rbx
    0x2716811: mov    rsi,r15
    0x2716814: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2716819: mov    edi,0x697de853
    0x271681e: mov    rsi,r12
    0x2716821: mov    rdx,rbx
    0x2716824: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2716829: mov    rsi,QWORD PTR [rip+0x13f74f0]        # 3b0dd20 <GameCore::Cache::City::EventStream::Manager::OnRandomEvent(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13f6870>
    0x2716830: lea    r14,[rsp+0x110]
    0x2716838: mov    rdi,r14
    0x271683b: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2716840: lea    rbx,[rsp+0xf8]
    0x2716848: mov    rdi,rbx
    0x271684b: mov    rsi,r15
    0x271684e: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2716853: mov    edi,0xe869c8ff
    0x2716858: mov    rsi,r14
    0x271685b: mov    rdx,rbx
    0x271685e: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2716863: mov    rsi,QWORD PTR [rip+0x13f2466]        # 3b08cd0 <GameCore::Cache::City::EventStream::Manager::OnCityPowerChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13f1800>
    0x271686a: lea    r14,[rsp+0xe0]
    0x2716872: mov    rdi,r14
    0x2716875: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x271687a: lea    rbx,[rsp+0xc8]
    0x2716882: mov    rdi,rbx
    0x2716885: mov    rsi,r15
    0x2716888: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x271688d: mov    edi,0xd210fbfb
    0x2716892: mov    rsi,r14
    0x2716895: mov    rdx,rbx
    0x2716898: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x271689d: mov    r14,QWORD PTR [rip+0x140058c]        # 3b16e30 <GameCore::Cache::City::EventStream::Manager::OnGreatWorkChanged(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x13ff930>
    0x27168a4: lea    r12,[rsp+0xb0]
    0x27168ac: mov    rdi,r12
    0x27168af: mov    rsi,r14
    0x27168b2: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27168b7: lea    rbx,[rsp+0x98]
    0x27168bf: mov    rdi,rbx
    0x27168c2: mov    rsi,r15
    0x27168c5: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27168ca: mov    edi,0x1a71e9f0
    0x27168cf: mov    rsi,r12
    0x27168d2: mov    rdx,rbx
    0x27168d5: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x27168da: lea    r12,[rsp+0x80]
    0x27168e2: mov    rdi,r12
    0x27168e5: mov    rsi,r14
    0x27168e8: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x27168ed: lea    rbx,[rsp+0x68]
    0x27168f2: mov    rdi,rbx
    0x27168f5: mov    rsi,r15
    0x27168f8: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x27168fd: mov    edi,0x9648f000
    0x2716902: mov    rsi,r12
    0x2716905: mov    rdx,rbx
    0x2716908: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x271690d: mov    r14,QWORD PTR [rip+0x140abd4]        # 3b214e8 <GameCore::Cache::City::EventStream::Manager::OnPlayerTurnEnd(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*)+0x1409f68>
    0x2716914: lea    r12,[rsp+0x50]
    0x2716919: mov    rdi,r12
    0x271691c: mov    rsi,r14
    0x271691f: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2716924: lea    rbx,[rsp+0x38]
    0x2716929: mov    rdi,rbx
    0x271692c: mov    rsi,r15
    0x271692f: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2716934: mov    edi,0x6e63a083
    0x2716939: mov    rsi,r12
    0x271693c: mov    rdx,rbx
    0x271693f: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2716944: lea    r12,[rsp+0x20]
    0x2716949: mov    rdi,r12
    0x271694c: mov    rsi,r14
    0x271694f: call   1f37180 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(void (*)(unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*))@plt>
    0x2716954: lea    rbx,[rsp+0x8]
    0x2716959: mov    rdi,rbx
    0x271695c: mov    rsi,r15
    0x271695f: call   1efdab0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(void (*)(GameCore::Events::CacheEventData const&))@plt>
    0x2716964: mov    edi,0xf16721cf
    0x2716969: mov    rsi,r12
    0x271696c: mov    rdx,rbx
    0x271696f: call   1e41a80 <GameCore::Cache::Dispatcher::Register(unsigned int, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>, fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>)@plt>
    0x2716974: add    rsp,0x9f8
    0x271697b: pop    rbx
    0x271697c: pop    r12
    0x271697e: pop    r14
    0x2716980: pop    r15
    0x2716982: ret
    */
    throw "TODO: reconstruct 0x2715d80";
}
// XP2 pending 0x27169a0
void GameCore::Cache::City::EventStream::Manager::UnregisterEvents() {
    /* XP2 assembly
    0x27169a0: ret
    */
    throw "TODO: reconstruct 0x27169a0";
}
// XP2 pending 0x2716d90
void GameCore::Cache::City::EventStream::Manager::OnCityAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2716d90: push   rbx
    0x2716d91: sub    rsp,0x10
    0x2716d95: add    rsi,0x18
    0x2716d99: lea    rbx,[rsp+0x8]
    0x2716d9e: mov    rdi,rbx
    0x2716da1: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2716da6: mov    rdi,rbx
    0x2716da9: call   27175f0 <GameCore::Cache::City::EventStream::PublishCityCacheCreate(GameCore::Player::ComponentID)>
    0x2716dae: add    rsp,0x10
    0x2716db2: pop    rbx
    0x2716db3: ret
    */
    throw "TODO: reconstruct 0x2716d90";
}
// XP2 pending 0x2716df0
void GameCore::Cache::City::EventStream::Manager::OnCityRemovedFromMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2716df0: add    rsi,0x18
    0x2716df4: jmp    1f28b40 <GameCore::Cache::City::EventStream::Manager::PublishDestroy(unsigned int, GameCore::Player::ComponentID const&)@plt>
    */
    throw "TODO: reconstruct 0x2716df0";
}
// XP2 pending 0x2716dc0
void GameCore::Cache::City::EventStream::Manager::OnCityFocusChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2716dc0: push   r14
    0x2716dc2: push   rbx
    0x2716dc3: push   rax
    0x2716dc4: mov    ebx,edi
    0x2716dc6: add    rsi,0x18
    0x2716dca: mov    r14,rsp
    0x2716dcd: mov    rdi,r14
    0x2716dd0: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2716dd5: mov    edi,ebx
    0x2716dd7: mov    rsi,r14
    0x2716dda: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x2716ddf: add    rsp,0x8
    0x2716de3: pop    rbx
    0x2716de4: pop    r14
    0x2716de6: ret
    */
    throw "TODO: reconstruct 0x2716dc0";
}
// XP2 pending 0x2716e30
void GameCore::Cache::City::EventStream::Manager::OnCityNameChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2716e30: push   r14
    0x2716e32: push   rbx
    0x2716e33: push   rax
    0x2716e34: mov    ebx,edi
    0x2716e36: add    rsi,0x18
    0x2716e3a: mov    r14,rsp
    0x2716e3d: mov    rdi,r14
    0x2716e40: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2716e45: mov    edi,ebx
    0x2716e47: mov    rsi,r14
    0x2716e4a: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x2716e4f: add    rsp,0x8
    0x2716e53: pop    rbx
    0x2716e54: pop    r14
    0x2716e56: ret
    */
    throw "TODO: reconstruct 0x2716e30";
}
// XP2 pending 0x2716e60
void GameCore::Cache::City::EventStream::Manager::OnCityPropertyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2716e60: push   r14
    0x2716e62: push   rbx
    0x2716e63: push   rax
    0x2716e64: mov    ebx,edi
    0x2716e66: add    rsi,0x18
    0x2716e6a: mov    r14,rsp
    0x2716e6d: mov    rdi,r14
    0x2716e70: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2716e75: mov    edi,ebx
    0x2716e77: mov    rsi,r14
    0x2716e7a: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x2716e7f: add    rsp,0x8
    0x2716e83: pop    rbx
    0x2716e84: pop    r14
    0x2716e86: ret
    */
    throw "TODO: reconstruct 0x2716e60";
}
// XP2 pending 0x2716e00
void GameCore::Cache::City::EventStream::Manager::OnCityWorkerChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2716e00: push   r14
    0x2716e02: push   rbx
    0x2716e03: push   rax
    0x2716e04: mov    ebx,edi
    0x2716e06: add    rsi,0x18
    0x2716e0a: mov    r14,rsp
    0x2716e0d: mov    rdi,r14
    0x2716e10: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2716e15: mov    edi,ebx
    0x2716e17: mov    rsi,r14
    0x2716e1a: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x2716e1f: add    rsp,0x8
    0x2716e23: pop    rbx
    0x2716e24: pop    r14
    0x2716e26: ret
    */
    throw "TODO: reconstruct 0x2716e00";
}
// XP2 pending 0x2716e90
void GameCore::Cache::City::EventStream::Manager::OnCityPopulationChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2716e90: push   r14
    0x2716e92: push   rbx
    0x2716e93: push   rax
    0x2716e94: mov    ebx,edi
    0x2716e96: add    rsi,0x18
    0x2716e9a: mov    r14,rsp
    0x2716e9d: mov    rdi,r14
    0x2716ea0: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2716ea5: mov    edi,ebx
    0x2716ea7: mov    rsi,r14
    0x2716eaa: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x2716eaf: add    rsp,0x8
    0x2716eb3: pop    rbx
    0x2716eb4: pop    r14
    0x2716eb6: ret
    */
    throw "TODO: reconstruct 0x2716e90";
}
// XP2 pending 0x2716f20
void GameCore::Cache::City::EventStream::Manager::OnCityMadePurchase(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2716f20: push   r14
    0x2716f22: push   rbx
    0x2716f23: push   rax
    0x2716f24: mov    ebx,edi
    0x2716f26: add    rsi,0x18
    0x2716f2a: mov    r14,rsp
    0x2716f2d: mov    rdi,r14
    0x2716f30: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2716f35: mov    edi,ebx
    0x2716f37: mov    rsi,r14
    0x2716f3a: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x2716f3f: add    rsp,0x8
    0x2716f43: pop    rbx
    0x2716f44: pop    r14
    0x2716f46: ret
    */
    throw "TODO: reconstruct 0x2716f20";
}
// XP2 pending 0x2716f50
void GameCore::Cache::City::EventStream::Manager::OnCityYieldModifiersChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2716f50: push   r14
    0x2716f52: push   rbx
    0x2716f53: push   rax
    0x2716f54: mov    ebx,edi
    0x2716f56: add    rsi,0x18
    0x2716f5a: mov    r14,rsp
    0x2716f5d: mov    rdi,r14
    0x2716f60: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2716f65: mov    edi,ebx
    0x2716f67: mov    rsi,r14
    0x2716f6a: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x2716f6f: add    rsp,0x8
    0x2716f73: pop    rbx
    0x2716f74: pop    r14
    0x2716f76: ret
    */
    throw "TODO: reconstruct 0x2716f50";
}
// XP2 pending 0x2716c90
void GameCore::Cache::City::EventStream::Manager::OnBuildingChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2716c90: push   rbp
    0x2716c91: push   r14
    0x2716c93: push   rbx
    0x2716c94: sub    rsp,0x10
    0x2716c98: mov    rbx,rsi
    0x2716c9b: mov    ebp,edi
    0x2716c9d: mov    edi,0xe05ec908
    0x2716ca2: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x2716ca7: test   al,al
    0x2716ca9: jne    2716cc9
    0x2716cab: add    rbx,0x18
    0x2716caf: lea    r14,[rsp+0x8]
    0x2716cb4: mov    rdi,r14
    0x2716cb7: mov    rsi,rbx
    0x2716cba: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2716cbf: mov    edi,ebp
    0x2716cc1: mov    rsi,r14
    0x2716cc4: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x2716cc9: add    rsp,0x10
    0x2716ccd: pop    rbx
    0x2716cce: pop    r14
    0x2716cd0: pop    rbp
    0x2716cd1: ret
    */
    throw "TODO: reconstruct 0x2716c90";
}
// XP2 pending 0x2716d00
void GameCore::Cache::City::EventStream::Manager::OnBuildingAddedToMap(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2716d00: push   rbp
    0x2716d01: push   r14
    0x2716d03: push   rbx
    0x2716d04: sub    rsp,0x10
    0x2716d08: mov    rbx,rsi
    0x2716d0b: mov    ebp,edi
    0x2716d0d: mov    edi,0xe05ec908
    0x2716d12: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x2716d17: test   al,al
    0x2716d19: jne    2716d81
    0x2716d1b: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2716d20: mov    rcx,QWORD PTR [rax]
    0x2716d23: add    rbx,0x48
    0x2716d27: mov    rdi,rax
    0x2716d2a: mov    rsi,rbx
    0x2716d2d: call   QWORD PTR [rcx+0x78]
    0x2716d30: test   rax,rax
    0x2716d33: je     2716d81
    0x2716d35: mov    rcx,QWORD PTR [rax]
    0x2716d38: mov    rdi,rax
    0x2716d3b: call   QWORD PTR [rcx+0x38]
    0x2716d3e: mov    rbx,rsp
    0x2716d41: mov    rdi,rbx
    0x2716d44: mov    rsi,rax
    0x2716d47: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2716d4c: mov    rdi,rbx
    0x2716d4f: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2716d54: test   rax,rax
    0x2716d57: je     2716d81
    0x2716d59: mov    r14,rsp
    0x2716d5c: mov    rdi,r14
    0x2716d5f: mov    rsi,rax
    0x2716d62: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2716d67: lea    rbx,[rsp+0x8]
    0x2716d6c: mov    rdi,rbx
    0x2716d6f: mov    rsi,r14
    0x2716d72: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2716d77: mov    edi,ebp
    0x2716d79: mov    rsi,rbx
    0x2716d7c: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x2716d81: add    rsp,0x10
    0x2716d85: pop    rbx
    0x2716d86: pop    r14
    0x2716d88: pop    rbp
    0x2716d89: ret
    */
    throw "TODO: reconstruct 0x2716d00";
}
// XP2 pending 0x2716ec0
void GameCore::Cache::City::EventStream::Manager::OnReligionChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2716ec0: push   r14
    0x2716ec2: push   rbx
    0x2716ec3: push   rax
    0x2716ec4: mov    ebx,edi
    0x2716ec6: add    rsi,0x18
    0x2716eca: mov    r14,rsp
    0x2716ecd: mov    rdi,r14
    0x2716ed0: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2716ed5: mov    edi,ebx
    0x2716ed7: mov    rsi,r14
    0x2716eda: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x2716edf: add    rsp,0x8
    0x2716ee3: pop    rbx
    0x2716ee4: pop    r14
    0x2716ee6: ret
    */
    throw "TODO: reconstruct 0x2716ec0";
}
// XP2 pending 0x2716ef0
void GameCore::Cache::City::EventStream::Manager::OnReligionFollowersChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2716ef0: push   r14
    0x2716ef2: push   rbx
    0x2716ef3: push   rax
    0x2716ef4: mov    ebx,edi
    0x2716ef6: add    rsi,0x18
    0x2716efa: mov    r14,rsp
    0x2716efd: mov    rdi,r14
    0x2716f00: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2716f05: mov    edi,ebx
    0x2716f07: mov    rsi,r14
    0x2716f0a: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x2716f0f: add    rsp,0x8
    0x2716f13: pop    rbx
    0x2716f14: pop    r14
    0x2716f16: ret
    */
    throw "TODO: reconstruct 0x2716ef0";
}
// XP2 pending 0x2716f80
void GameCore::Cache::City::EventStream::Manager::OnImprovementChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2716f80: push   rbp
    0x2716f81: push   r14
    0x2716f83: push   rbx
    0x2716f84: sub    rsp,0x20
    0x2716f88: mov    ebp,edi
    0x2716f8a: add    rsi,0x48
    0x2716f8e: lea    rbx,[rsp+0x10]
    0x2716f93: mov    rdi,rbx
    0x2716f96: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2716f9b: mov    rdi,rbx
    0x2716f9e: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2716fa3: test   al,al
    0x2716fa5: je     271700a
    0x2716fa7: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2716fac: mov    rcx,QWORD PTR [rax]
    0x2716faf: lea    rsi,[rsp+0x10]
    0x2716fb4: mov    rdi,rax
    0x2716fb7: call   QWORD PTR [rcx+0x78]
    0x2716fba: mov    rcx,QWORD PTR [rax]
    0x2716fbd: mov    rdi,rax
    0x2716fc0: call   QWORD PTR [rcx+0x38]
    0x2716fc3: lea    rbx,[rsp+0x8]
    0x2716fc8: mov    rdi,rbx
    0x2716fcb: mov    rsi,rax
    0x2716fce: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x2716fd3: mov    rdi,rbx
    0x2716fd6: call   1eae990 <GameCore::Cache::City::Manager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2716fdb: test   rax,rax
    0x2716fde: je     271700a
    0x2716fe0: lea    r14,[rsp+0x8]
    0x2716fe5: mov    rdi,r14
    0x2716fe8: mov    rsi,rax
    0x2716feb: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x2716ff0: lea    rbx,[rsp+0x18]
    0x2716ff5: mov    rdi,rbx
    0x2716ff8: mov    rsi,r14
    0x2716ffb: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2717000: mov    edi,ebp
    0x2717002: mov    rsi,rbx
    0x2717005: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x271700a: add    rsp,0x20
    0x271700e: pop    rbx
    0x271700f: pop    r14
    0x2717011: pop    rbp
    0x2717012: ret
    */
    throw "TODO: reconstruct 0x2716f80";
}
// XP2 pending 0x2717020
void GameCore::Cache::City::EventStream::Manager::OnDistrictChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2717020: push   rbp
    0x2717021: push   r14
    0x2717023: push   rbx
    0x2717024: sub    rsp,0x20
    0x2717028: mov    ebp,edi
    0x271702a: add    rsi,0x48
    0x271702e: lea    rbx,[rsp+0x8]
    0x2717033: mov    rdi,rbx
    0x2717036: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x271703b: mov    rdi,rbx
    0x271703e: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2717043: test   al,al
    0x2717045: je     2717080
    0x2717047: lea    rdi,[rsp+0x8]
    0x271704c: call   1f66370 <GameCore::City::CManager::GetCityAt(GameCore::PlotCoord const&)@plt>
    0x2717051: test   rax,rax
    0x2717054: je     2717080
    0x2717056: lea    r14,[rsp+0x10]
    0x271705b: mov    rdi,r14
    0x271705e: mov    rsi,rax
    0x2717061: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2717066: lea    rbx,[rsp+0x18]
    0x271706b: mov    rdi,rbx
    0x271706e: mov    rsi,r14
    0x2717071: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2717076: mov    edi,ebp
    0x2717078: mov    rsi,rbx
    0x271707b: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x2717080: add    rsp,0x20
    0x2717084: pop    rbx
    0x2717085: pop    r14
    0x2717087: pop    rbp
    0x2717088: ret
    */
    throw "TODO: reconstruct 0x2717020";
}
// XP2 pending 0x2717580
void GameCore::Cache::City::EventStream::Manager::OnPlayerTurnEnd(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2717580: mov    esi,DWORD PTR [rsi+0x50]
    0x2717583: jmp    2717700 <GameCore::Cache::City::EventStream::PublishPlayerCityCacheUpdate(unsigned int, GameCore::PlayerTypes)>
    */
    throw "TODO: reconstruct 0x2717580";
}
// XP2 pending 0x2717090
void GameCore::Cache::City::EventStream::Manager::OnCapitalCityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2717090: push   r14
    0x2717092: push   rbx
    0x2717093: push   rax
    0x2717094: mov    ebx,edi
    0x2717096: add    rsi,0x18
    0x271709a: mov    r14,rsp
    0x271709d: mov    rdi,r14
    0x27170a0: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x27170a5: mov    edi,ebx
    0x27170a7: mov    rsi,r14
    0x27170aa: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x27170af: add    rsp,0x8
    0x27170b3: pop    rbx
    0x27170b4: pop    r14
    0x27170b6: ret
    */
    throw "TODO: reconstruct 0x2717090";
}
// XP2 pending 0x27170c0
void GameCore::Cache::City::EventStream::Manager::OnCityCommandStarted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27170c0: push   r14
    0x27170c2: push   rbx
    0x27170c3: push   rax
    0x27170c4: mov    ebx,edi
    0x27170c6: add    rsi,0x18
    0x27170ca: mov    r14,rsp
    0x27170cd: mov    rdi,r14
    0x27170d0: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x27170d5: mov    edi,ebx
    0x27170d7: mov    rsi,r14
    0x27170da: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x27170df: add    rsp,0x8
    0x27170e3: pop    rbx
    0x27170e4: pop    r14
    0x27170e6: ret
    */
    throw "TODO: reconstruct 0x27170c0";
}
// XP2 pending 0x27170f0
void GameCore::Cache::City::EventStream::Manager::OnTradeRouteActivityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27170f0: push   rbp
    0x27170f1: push   r14
    0x27170f3: push   rbx
    0x27170f4: sub    rsp,0x10
    0x27170f8: mov    rbx,rsi
    0x27170fb: mov    ebp,edi
    0x27170fd: lea    rsi,[rbx+0x18]
    0x2717101: lea    r14,[rsp+0x8]
    0x2717106: mov    rdi,r14
    0x2717109: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x271710e: mov    edi,ebp
    0x2717110: mov    rsi,r14
    0x2717113: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x2717118: add    rbx,0x20
    0x271711c: mov    r14,rsp
    0x271711f: mov    rdi,r14
    0x2717122: mov    rsi,rbx
    0x2717125: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x271712a: mov    edi,ebp
    0x271712c: mov    rsi,r14
    0x271712f: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x2717134: add    rsp,0x10
    0x2717138: pop    rbx
    0x2717139: pop    r14
    0x271713b: pop    rbp
    0x271713c: ret
    */
    throw "TODO: reconstruct 0x27170f0";
}
// XP2 pending 0x2717140
void GameCore::Cache::City::EventStream::Manager::OnWarDeclared(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2717140: push   rbp
    0x2717141: push   rbx
    0x2717142: push   rax
    0x2717143: mov    rbx,rsi
    0x2717146: mov    ebp,edi
    0x2717148: mov    esi,DWORD PTR [rbx+0x50]
    0x271714b: call   2717700 <GameCore::Cache::City::EventStream::PublishPlayerCityCacheUpdate(unsigned int, GameCore::PlayerTypes)>
    0x2717150: mov    esi,DWORD PTR [rbx+0x54]
    0x2717153: mov    edi,ebp
    0x2717155: add    rsp,0x8
    0x2717159: pop    rbx
    0x271715a: pop    rbp
    0x271715b: jmp    2717700 <GameCore::Cache::City::EventStream::PublishPlayerCityCacheUpdate(unsigned int, GameCore::PlayerTypes)>
    */
    throw "TODO: reconstruct 0x2717140";
}
// XP2 pending 0x2717160
void GameCore::Cache::City::EventStream::Manager::OnPeaceMade(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2717160: push   rbp
    0x2717161: push   rbx
    0x2717162: push   rax
    0x2717163: mov    rbx,rsi
    0x2717166: mov    ebp,edi
    0x2717168: mov    esi,DWORD PTR [rbx+0x50]
    0x271716b: call   2717700 <GameCore::Cache::City::EventStream::PublishPlayerCityCacheUpdate(unsigned int, GameCore::PlayerTypes)>
    0x2717170: mov    esi,DWORD PTR [rbx+0x54]
    0x2717173: mov    edi,ebp
    0x2717175: add    rsp,0x8
    0x2717179: pop    rbx
    0x271717a: pop    rbp
    0x271717b: jmp    2717700 <GameCore::Cache::City::EventStream::PublishPlayerCityCacheUpdate(unsigned int, GameCore::PlayerTypes)>
    */
    throw "TODO: reconstruct 0x2717160";
}
// XP2 pending 0x2717180
void GameCore::Cache::City::EventStream::Manager::OnResearchCompleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2717180: mov    esi,DWORD PTR [rsi+0x50]
    0x2717183: jmp    2717700 <GameCore::Cache::City::EventStream::PublishPlayerCityCacheUpdate(unsigned int, GameCore::PlayerTypes)>
    */
    throw "TODO: reconstruct 0x2717180";
}
// XP2 pending 0x2717190
void GameCore::Cache::City::EventStream::Manager::OnPolicyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2717190: push   r14
    0x2717192: push   rbx
    0x2717193: push   rax
    0x2717194: mov    r14,rsi
    0x2717197: mov    ebx,edi
    0x2717199: mov    edi,0xe05ec908
    0x271719e: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x27171a3: test   al,al
    0x27171a5: jne    27171b5
    0x27171a7: mov    edi,0xd559f80d
    0x27171ac: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x27171b1: test   al,al
    0x27171b3: je     27171bd
    0x27171b5: add    rsp,0x8
    0x27171b9: pop    rbx
    0x27171ba: pop    r14
    0x27171bc: ret
    0x27171bd: mov    esi,DWORD PTR [r14+0x50]
    0x27171c1: mov    edi,ebx
    0x27171c3: add    rsp,0x8
    0x27171c7: pop    rbx
    0x27171c8: pop    r14
    0x27171ca: jmp    2717700 <GameCore::Cache::City::EventStream::PublishPlayerCityCacheUpdate(unsigned int, GameCore::PlayerTypes)>
    */
    throw "TODO: reconstruct 0x2717190";
}
// XP2 pending 0x27171d0
void GameCore::Cache::City::EventStream::Manager::OnGreatPersonActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27171d0: push   rbx
    0x27171d1: mov    ebx,edi
    0x27171d3: lea    rdi,[rsi+0x8]
    0x27171d7: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x27171dc: mov    edi,ebx
    0x27171de: mov    esi,eax
    0x27171e0: pop    rbx
    0x27171e1: jmp    2717700 <GameCore::Cache::City::EventStream::PublishPlayerCityCacheUpdate(unsigned int, GameCore::PlayerTypes)>
    */
    throw "TODO: reconstruct 0x27171d0";
}
// XP2 pending 0x27171f0
void GameCore::Cache::City::EventStream::Manager::OnAiAdvisorUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27171f0: mov    esi,DWORD PTR [rsi+0x50]
    0x27171f3: jmp    2717700 <GameCore::Cache::City::EventStream::PublishPlayerCityCacheUpdate(unsigned int, GameCore::PlayerTypes)>
    */
    throw "TODO: reconstruct 0x27171f0";
}
// XP2 pending 0x2717200
void GameCore::Cache::City::EventStream::Manager::OnGoodyHutReward(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2717200: push   rbp
    0x2717201: push   r14
    0x2717203: push   rbx
    0x2717204: sub    rsp,0x10
    0x2717208: mov    rbx,rsi
    0x271720b: mov    ebp,edi
    0x271720d: add    rbx,0x18
    0x2717211: mov    rdi,rbx
    0x2717214: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2717219: test   al,al
    0x271721b: je     2717237
    0x271721d: lea    r14,[rsp+0x8]
    0x2717222: mov    rdi,r14
    0x2717225: mov    rsi,rbx
    0x2717228: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x271722d: mov    edi,ebp
    0x271722f: mov    rsi,r14
    0x2717232: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x2717237: add    rsp,0x10
    0x271723b: pop    rbx
    0x271723c: pop    r14
    0x271723e: pop    rbp
    0x271723f: ret
    */
    throw "TODO: reconstruct 0x2717200";
}
// XP2 pending 0x2717240
void GameCore::Cache::City::EventStream::Manager::OnCityOccupationChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2717240: push   rbp
    0x2717241: push   r14
    0x2717243: push   rbx
    0x2717244: sub    rsp,0x10
    0x2717248: mov    rbx,rsi
    0x271724b: mov    ebp,edi
    0x271724d: add    rbx,0x18
    0x2717251: mov    rdi,rbx
    0x2717254: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2717259: test   al,al
    0x271725b: je     2717277
    0x271725d: lea    r14,[rsp+0x8]
    0x2717262: mov    rdi,r14
    0x2717265: mov    rsi,rbx
    0x2717268: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x271726d: mov    edi,ebp
    0x271726f: mov    rsi,r14
    0x2717272: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x2717277: add    rsp,0x10
    0x271727b: pop    rbx
    0x271727c: pop    r14
    0x271727e: pop    rbp
    0x271727f: ret
    */
    throw "TODO: reconstruct 0x2717240";
}
// XP2 pending 0x2717280
void GameCore::Cache::City::EventStream::Manager::OnPlayerResourceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2717280: push   r14
    0x2717282: push   rbx
    0x2717283: push   rax
    0x2717284: mov    r14,rsi
    0x2717287: mov    ebx,edi
    0x2717289: mov    edi,0xe05ec908
    0x271728e: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x2717293: test   al,al
    0x2717295: jne    27172a5
    0x2717297: mov    edi,0x1153df52
    0x271729c: call   1f02940 <GameCore::Reporting::Event::IsInBlock(unsigned int)@plt>
    0x27172a1: test   al,al
    0x27172a3: je     27172ad
    0x27172a5: add    rsp,0x8
    0x27172a9: pop    rbx
    0x27172aa: pop    r14
    0x27172ac: ret
    0x27172ad: mov    esi,DWORD PTR [r14+0x50]
    0x27172b1: mov    edi,ebx
    0x27172b3: add    rsp,0x8
    0x27172b7: pop    rbx
    0x27172b8: pop    r14
    0x27172ba: jmp    2717700 <GameCore::Cache::City::EventStream::PublishPlayerCityCacheUpdate(unsigned int, GameCore::PlayerTypes)>
    */
    throw "TODO: reconstruct 0x2717280";
}
// XP2 pending 0x27172c0
void GameCore::Cache::City::EventStream::Manager::OnCityTransfered(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27172c0: push   rbp
    0x27172c1: push   r14
    0x27172c3: push   rbx
    0x27172c4: mov    r14d,edi
    0x27172c7: lea    rdi,[rsi+0x18]
    0x27172cb: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27172d0: test   al,al
    0x27172d2: je     2717313
    0x27172d4: call   1ed7de0 <GameCore::Cache::Player::Manager::GetInstance()@plt>
    0x27172d9: mov    rdi,rax
    0x27172dc: call   1f63650 <GameCore::Cache::Player::Manager::GetAliveIDs() const@plt>
    0x27172e1: mov    rbp,rax
    0x27172e4: mov    rdi,rbp
    0x27172e7: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27172ec: mov    rbx,rax
    0x27172ef: mov    rdi,rbp
    0x27172f2: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27172f7: mov    rbp,rax
    0x27172fa: cmp    rbx,rbp
    0x27172fd: je     2717313
    0x27172ff: nop
    0x2717300: mov    esi,DWORD PTR [rbx]
    0x2717302: mov    edi,r14d
    0x2717305: call   2717700 <GameCore::Cache::City::EventStream::PublishPlayerCityCacheUpdate(unsigned int, GameCore::PlayerTypes)>
    0x271730a: add    rbx,0x4
    0x271730e: cmp    rbp,rbx
    0x2717311: jne    2717300
    0x2717313: pop    rbx
    0x2717314: pop    r14
    0x2717316: pop    rbp
    0x2717317: ret
    */
    throw "TODO: reconstruct 0x27172c0";
}
// XP2 pending 0x2717320
void GameCore::Cache::City::EventStream::Manager::OnGovernorAssigned(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2717320: push   rbp
    0x2717321: push   rbx
    0x2717322: push   rax
    0x2717323: mov    rbx,rsi
    0x2717326: mov    ebp,edi
    0x2717328: lea    rdi,[rbx+0x18]
    0x271732c: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2717331: test   al,al
    0x2717333: je     271734a
    0x2717335: mov    esi,DWORD PTR [rbx+0x50]
    0x2717338: cmp    esi,0xffffffff
    0x271733b: je     271734a
    0x271733d: mov    edi,ebp
    0x271733f: add    rsp,0x8
    0x2717343: pop    rbx
    0x2717344: pop    rbp
    0x2717345: jmp    2717700 <GameCore::Cache::City::EventStream::PublishPlayerCityCacheUpdate(unsigned int, GameCore::PlayerTypes)>
    0x271734a: add    rsp,0x8
    0x271734e: pop    rbx
    0x271734f: pop    rbp
    0x2717350: ret
    */
    throw "TODO: reconstruct 0x2717320";
}
// XP2 pending 0x27173a0
void GameCore::Cache::City::EventStream::Manager::OnGovernorChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27173a0: mov    esi,DWORD PTR [rsi+0x50]
    0x27173a3: jmp    2717700 <GameCore::Cache::City::EventStream::PublishPlayerCityCacheUpdate(unsigned int, GameCore::PlayerTypes)>
    */
    throw "TODO: reconstruct 0x27173a0";
}
// XP2 pending 0x27173b0
void GameCore::Cache::City::EventStream::Manager::OnGovernorPromoted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27173b0: mov    esi,DWORD PTR [rsi+0x50]
    0x27173b3: jmp    2717700 <GameCore::Cache::City::EventStream::PublishPlayerCityCacheUpdate(unsigned int, GameCore::PlayerTypes)>
    */
    throw "TODO: reconstruct 0x27173b0";
}
// XP2 pending 0x2717360
void GameCore::Cache::City::EventStream::Manager::OnGovernorEstablished(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2717360: push   rbp
    0x2717361: push   rbx
    0x2717362: push   rax
    0x2717363: mov    rbx,rsi
    0x2717366: mov    ebp,edi
    0x2717368: lea    rdi,[rbx+0x18]
    0x271736c: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2717371: test   al,al
    0x2717373: je     271738a
    0x2717375: mov    esi,DWORD PTR [rbx+0x50]
    0x2717378: cmp    esi,0xffffffff
    0x271737b: je     271738a
    0x271737d: mov    edi,ebp
    0x271737f: add    rsp,0x8
    0x2717383: pop    rbx
    0x2717384: pop    rbp
    0x2717385: jmp    2717700 <GameCore::Cache::City::EventStream::PublishPlayerCityCacheUpdate(unsigned int, GameCore::PlayerTypes)>
    0x271738a: add    rsp,0x8
    0x271738e: pop    rbx
    0x271738f: pop    rbp
    0x2717390: ret
    */
    throw "TODO: reconstruct 0x2717360";
}
// XP2 pending 0x27173c0
void GameCore::Cache::City::EventStream::Manager::OnCityLoyaltyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27173c0: push   rbp
    0x27173c1: push   r14
    0x27173c3: push   rbx
    0x27173c4: sub    rsp,0x10
    0x27173c8: mov    rbx,rsi
    0x27173cb: mov    ebp,edi
    0x27173cd: add    rbx,0x18
    0x27173d1: mov    rdi,rbx
    0x27173d4: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27173d9: test   al,al
    0x27173db: je     27173f7
    0x27173dd: lea    r14,[rsp+0x8]
    0x27173e2: mov    rdi,r14
    0x27173e5: mov    rsi,rbx
    0x27173e8: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x27173ed: mov    edi,ebp
    0x27173ef: mov    rsi,r14
    0x27173f2: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x27173f7: add    rsp,0x10
    0x27173fb: pop    rbx
    0x27173fc: pop    r14
    0x27173fe: pop    rbp
    0x27173ff: ret
    */
    throw "TODO: reconstruct 0x27173c0";
}
// XP2 pending 0x2717400
void GameCore::Cache::City::EventStream::Manager::OnCulturalIdentityConversionOutcomeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2717400: push   rbp
    0x2717401: push   r14
    0x2717403: push   rbx
    0x2717404: sub    rsp,0x10
    0x2717408: mov    rbx,rsi
    0x271740b: mov    ebp,edi
    0x271740d: add    rbx,0x18
    0x2717411: mov    rdi,rbx
    0x2717414: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2717419: test   al,al
    0x271741b: je     2717437
    0x271741d: lea    r14,[rsp+0x8]
    0x2717422: mov    rdi,r14
    0x2717425: mov    rsi,rbx
    0x2717428: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x271742d: mov    edi,ebp
    0x271742f: mov    rsi,r14
    0x2717432: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x2717437: add    rsp,0x10
    0x271743b: pop    rbx
    0x271743c: pop    r14
    0x271743e: pop    rbp
    0x271743f: ret
    */
    throw "TODO: reconstruct 0x2717400";
}
// XP2 pending 0x2717440
void GameCore::Cache::City::EventStream::Manager::OnCulturalIdentityPerturnFromModifiersChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2717440: push   rbp
    0x2717441: push   r14
    0x2717443: push   rbx
    0x2717444: sub    rsp,0x10
    0x2717448: mov    rbx,rsi
    0x271744b: mov    ebp,edi
    0x271744d: add    rbx,0x18
    0x2717451: mov    rdi,rbx
    0x2717454: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2717459: test   al,al
    0x271745b: je     2717477
    0x271745d: lea    r14,[rsp+0x8]
    0x2717462: mov    rdi,r14
    0x2717465: mov    rsi,rbx
    0x2717468: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x271746d: mov    edi,ebp
    0x271746f: mov    rsi,r14
    0x2717472: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x2717477: add    rsp,0x10
    0x271747b: pop    rbx
    0x271747c: pop    r14
    0x271747e: pop    rbp
    0x271747f: ret
    */
    throw "TODO: reconstruct 0x2717440";
}
// XP2 pending 0x2717480
void GameCore::Cache::City::EventStream::Manager::OnPlayerAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2717480: mov    esi,DWORD PTR [rsi+0x50]
    0x2717483: jmp    2717700 <GameCore::Cache::City::EventStream::PublishPlayerCityCacheUpdate(unsigned int, GameCore::PlayerTypes)>
    */
    throw "TODO: reconstruct 0x2717480";
}
// XP2 pending 0x2717490
void GameCore::Cache::City::EventStream::Manager::OnPlayerDarkAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2717490: mov    esi,DWORD PTR [rsi+0x50]
    0x2717493: jmp    2717700 <GameCore::Cache::City::EventStream::PublishPlayerCityCacheUpdate(unsigned int, GameCore::PlayerTypes)>
    */
    throw "TODO: reconstruct 0x2717490";
}
// XP2 pending 0x27174a0
void GameCore::Cache::City::EventStream::Manager::OnEmergencyUpdate(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27174a0: mov    esi,DWORD PTR [rsi+0x50]
    0x27174a3: jmp    2717700 <GameCore::Cache::City::EventStream::PublishPlayerCityCacheUpdate(unsigned int, GameCore::PlayerTypes)>
    */
    throw "TODO: reconstruct 0x27174a0";
}
// XP2 pending 0x27174b0
void GameCore::Cache::City::EventStream::Manager::OnRandomEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27174b0: push   rbx
    0x27174b1: mov    ebx,edi
    0x27174b3: call   1f4e460 <GameCore::Cache::Context::GetLocalPlayer()@plt>
    0x27174b8: mov    edi,ebx
    0x27174ba: mov    esi,eax
    0x27174bc: pop    rbx
    0x27174bd: jmp    2717700 <GameCore::Cache::City::EventStream::PublishPlayerCityCacheUpdate(unsigned int, GameCore::PlayerTypes)>
    */
    throw "TODO: reconstruct 0x27174b0";
}
// XP2 pending 0x27174d0
void GameCore::Cache::City::EventStream::Manager::OnCityPowerChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x27174d0: push   r14
    0x27174d2: push   rbx
    0x27174d3: push   rax
    0x27174d4: mov    ebx,edi
    0x27174d6: add    rsi,0x18
    0x27174da: mov    r14,rsp
    0x27174dd: mov    rdi,r14
    0x27174e0: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x27174e5: mov    edi,ebx
    0x27174e7: mov    rsi,r14
    0x27174ea: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x27174ef: add    rsp,0x8
    0x27174f3: pop    rbx
    0x27174f4: pop    r14
    0x27174f6: ret
    */
    throw "TODO: reconstruct 0x27174d0";
}
// XP2 pending 0x2717500
void GameCore::Cache::City::EventStream::Manager::OnGreatWorkChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap) {
    /* XP2 assembly
    0x2717500: push   rbp
    0x2717501: push   r15
    0x2717503: push   r14
    0x2717505: push   rbx
    0x2717506: sub    rsp,0x18
    0x271750a: mov    rbx,rsi
    0x271750d: mov    r14d,edi
    0x2717510: lea    rbp,[rbx+0x18]
    0x2717514: mov    rdi,rbp
    0x2717517: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x271751c: test   al,al
    0x271751e: je     271753b
    0x2717520: lea    r15,[rsp+0x10]
    0x2717525: mov    rdi,r15
    0x2717528: mov    rsi,rbp
    0x271752b: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x2717530: mov    edi,r14d
    0x2717533: mov    rsi,r15
    0x2717536: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x271753b: add    rbx,0x20
    0x271753f: mov    rdi,rbx
    0x2717542: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x2717547: test   al,al
    0x2717549: je     2717566
    0x271754b: lea    rbp,[rsp+0x8]
    0x2717550: mov    rdi,rbp
    0x2717553: mov    rsi,rbx
    0x2717556: call   1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    0x271755b: mov    edi,r14d
    0x271755e: mov    rsi,rbp
    0x2717561: call   2717690 <GameCore::Cache::City::EventStream::PublishCityCacheUpdate(unsigned int, GameCore::Player::ComponentID)>
    0x2717566: add    rsp,0x18
    0x271756a: pop    rbx
    0x271756b: pop    r14
    0x271756d: pop    r15
    0x271756f: pop    rbp
    0x2717570: ret
    */
    throw "TODO: reconstruct 0x2717500";
}
// XP2 pending 0x2716ce0
void GameCore::Cache::City::EventStream::Manager::OnCityCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x2716ce0: cmp    DWORD PTR [rdi+0x8],0xe431107f
    0x2716ce7: jne    2716cf1
    0x2716ce9: mov    edi,DWORD PTR [rdi+0xc]
    0x2716cec: jmp    1f7d180 <GameCore::Cache::City::EventStream::Manager::Process(unsigned int)@plt>
    0x2716cf1: ret
    */
    throw "TODO: reconstruct 0x2716ce0";
}
#endif // XP2 scaffold
