
#if 0 // XP2 scaffold
// GameCore::Cache::City::Instance
// XP2 pending 0x27c9ff0
GameCore::Cache::City::Instance::~Instance() {
    /* XP2 assembly
    0x27c9ff0: push   rbx
    0x27c9ff1: mov    rbx,rdi
    0x27c9ff4: lea    rdi,[rbx+0x910]
    0x27c9ffb: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27ca000: lea    rdi,[rbx+0x858]
    0x27ca007: call   1e97300 <GameCore::Cache::AI::CityBuild::~CityBuild()@plt>
    0x27ca00c: lea    rdi,[rbx+0x7c0]
    0x27ca013: call   1e9bce0 <GameCore::Cache::City::Power::~Power()@plt>
    0x27ca018: lea    rdi,[rbx+0x6d8]
    0x27ca01f: call   1f95df0 <GameCore::Cache::City::CulturalIdentity::~CulturalIdentity()@plt>
    0x27ca024: lea    rdi,[rbx+0x610]
    0x27ca02b: call   1f376f0 <GameCore::Cache::City::Trade::~Trade()@plt>
    0x27ca030: lea    rdi,[rbx+0x5b0]
    0x27ca037: call   1e9fa70 <GameCore::Cache::City::Religion::~Religion()@plt>
    0x27ca03c: lea    rdi,[rbx+0x4b0]
    0x27ca043: call   1f9a790 <GameCore::Cache::City::Districts::~Districts()@plt>
    0x27ca048: lea    rdi,[rbx+0x448]
    0x27ca04f: call   1f738d0 <GameCore::Cache::City::Citizens::~Citizens()@plt>
    0x27ca054: lea    rdi,[rbx+0xd8]
    0x27ca05b: call   1e1aeb0 <GameCore::Cache::City::BuildQueue::~BuildQueue()@plt>
    0x27ca060: lea    rdi,[rbx+0x98]
    0x27ca067: call   1f36870 <GameCore::Cache::City::Buildings::~Buildings()@plt>
    0x27ca06c: mov    rdi,rbx
    0x27ca06f: pop    rbx
    0x27ca070: jmp    1f07560 <GameCore::Cache::City::Instance::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x27c9ff0";
}
// XP2 pending 0x271a440
GameCore::Cache::City::Instance::Instance() {
    /* XP2 assembly
    0x271a440: push   rbp
    0x271a441: push   r15
    0x271a443: push   r14
    0x271a445: push   r13
    0x271a447: push   r12
    0x271a449: push   rbx
    0x271a44a: sub    rsp,0x28
    0x271a44e: mov    rbx,rdi
    0x271a451: call   1e7d090 <GameCore::Cache::City::Instance::Values::Values()@plt>
    0x271a456: lea    r14,[rbx+0x98]
    0x271a45d: mov    rdi,r14
    0x271a460: mov    rsi,rbx
    0x271a463: call   1f9c080 <GameCore::Cache::City::Buildings::Buildings(GameCore::Cache::City::Instance*)@plt>
    0x271a468: lea    rbp,[rbx+0xd8]
    0x271a46f: mov    rdi,rbp
    0x271a472: mov    rsi,rbx
    0x271a475: mov    QWORD PTR [rsp+0x20],r14
    0x271a47a: call   1ef26a0 <GameCore::Cache::City::BuildQueue::BuildQueue(GameCore::Cache::City::Instance*)@plt>
    0x271a47f: lea    r15,[rbx+0x448]
    0x271a486: mov    rdi,r15
    0x271a489: mov    rsi,rbx
    0x271a48c: mov    QWORD PTR [rsp+0x18],rbp
    0x271a491: call   1fa20a0 <GameCore::Cache::City::Citizens::Citizens(GameCore::Cache::City::Instance*)@plt>
    0x271a496: lea    r12,[rbx+0x4b0]
    0x271a49d: mov    rdi,r12
    0x271a4a0: mov    rsi,rbx
    0x271a4a3: mov    QWORD PTR [rsp+0x10],r15
    0x271a4a8: call   1e6af20 <GameCore::Cache::City::Districts::Districts(GameCore::Cache::City::Instance*)@plt>
    0x271a4ad: lea    rdi,[rbx+0x4d8]
    0x271a4b4: mov    rsi,rbx
    0x271a4b7: mov    QWORD PTR [rsp+0x8],r12
    0x271a4bc: call   1ee4aa0 <GameCore::Cache::City::Growth::Growth(GameCore::Cache::City::Instance*)@plt>
    0x271a4c1: lea    rdi,[rbx+0x580]
    0x271a4c8: mov    rsi,rbx
    0x271a4cb: call   1ec9c10 <GameCore::Cache::City::Culture::Culture(GameCore::Cache::City::Instance*)@plt>
    0x271a4d0: lea    rdi,[rbx+0x5a0]
    0x271a4d7: mov    rsi,rbx
    0x271a4da: call   1f57b30 <GameCore::Cache::City::Gold::Gold(GameCore::Cache::City::Instance*)@plt>
    0x271a4df: lea    rbp,[rbx+0x5b0]
    0x271a4e6: mov    rdi,rbp
    0x271a4e9: mov    rsi,rbx
    0x271a4ec: call   1ececa0 <GameCore::Cache::City::Religion::Religion(GameCore::Cache::City::Instance*)@plt>
    0x271a4f1: lea    r14,[rbx+0x610]
    0x271a4f8: mov    rdi,r14
    0x271a4fb: mov    rsi,rbx
    0x271a4fe: call   1ea0fc0 <GameCore::Cache::City::Trade::Trade(GameCore::Cache::City::Instance*)@plt>
    0x271a503: lea    r15,[rbx+0x6d8]
    0x271a50a: mov    rdi,r15
    0x271a50d: mov    rsi,rbx
    0x271a510: call   1e99e20 <GameCore::Cache::City::CulturalIdentity::CulturalIdentity(GameCore::Cache::City::Instance*)@plt>
    0x271a515: lea    r12,[rbx+0x7c0]
    0x271a51c: mov    rdi,r12
    0x271a51f: mov    rsi,rbx
    0x271a522: call   1ee8590 <GameCore::Cache::City::Power::Power(GameCore::Cache::City::Instance*)@plt>
    0x271a527: lea    r13,[rbx+0x858]
    0x271a52e: mov    rdi,r13
    0x271a531: mov    rsi,rbx
    0x271a534: call   1efa380 <GameCore::Cache::AI::CityBuild::CityBuild(GameCore::Cache::City::Instance*)@plt>
    0x271a539: lea    rdi,[rbx+0x910]
    0x271a540: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x271a545: add    rsp,0x28
    0x271a549: pop    rbx
    0x271a54a: pop    r12
    0x271a54c: pop    r13
    0x271a54e: pop    r14
    0x271a550: pop    r15
    0x271a552: pop    rbp
    0x271a553: ret
    0x271a554: mov    QWORD PTR [rsp],rax
    0x271a558: mov    rdi,r13
    0x271a55b: call   1e97300 <GameCore::Cache::AI::CityBuild::~CityBuild()@plt>
    0x271a560: jmp    271a566
    0x271a562: mov    QWORD PTR [rsp],rax
    0x271a566: mov    rdi,r12
    0x271a569: call   1e9bce0 <GameCore::Cache::City::Power::~Power()@plt>
    0x271a56e: jmp    271a574
    0x271a570: mov    QWORD PTR [rsp],rax
    0x271a574: mov    rdi,r15
    0x271a577: call   1f95df0 <GameCore::Cache::City::CulturalIdentity::~CulturalIdentity()@plt>
    0x271a57c: jmp    271a582
    0x271a57e: mov    QWORD PTR [rsp],rax
    0x271a582: mov    rdi,r14
    0x271a585: call   1f376f0 <GameCore::Cache::City::Trade::~Trade()@plt>
    0x271a58a: jmp    271a590
    0x271a58c: mov    QWORD PTR [rsp],rax
    0x271a590: mov    rdi,rbp
    0x271a593: call   1e9fa70 <GameCore::Cache::City::Religion::~Religion()@plt>
    0x271a598: jmp    271a5b6
    0x271a59a: mov    QWORD PTR [rsp],rax
    0x271a59e: jmp    271a5c0
    0x271a5a0: mov    QWORD PTR [rsp],rax
    0x271a5a4: jmp    271a5ca
    0x271a5a6: mov    QWORD PTR [rsp],rax
    0x271a5aa: jmp    271a5d4
    0x271a5ac: mov    QWORD PTR [rsp],rax
    0x271a5b0: jmp    271a5de
    0x271a5b2: mov    QWORD PTR [rsp],rax
    0x271a5b6: mov    rdi,QWORD PTR [rsp+0x8]
    0x271a5bb: call   1f9a790 <GameCore::Cache::City::Districts::~Districts()@plt>
    0x271a5c0: mov    rdi,QWORD PTR [rsp+0x10]
    0x271a5c5: call   1f738d0 <GameCore::Cache::City::Citizens::~Citizens()@plt>
    0x271a5ca: mov    rdi,QWORD PTR [rsp+0x18]
    0x271a5cf: call   1e1aeb0 <GameCore::Cache::City::BuildQueue::~BuildQueue()@plt>
    0x271a5d4: mov    rdi,QWORD PTR [rsp+0x20]
    0x271a5d9: call   1f36870 <GameCore::Cache::City::Buildings::~Buildings()@plt>
    0x271a5de: mov    rdi,rbx
    0x271a5e1: call   1f07560 <GameCore::Cache::City::Instance::Values::~Values()@plt>
    0x271a5e6: mov    rdi,QWORD PTR [rsp]
    0x271a5ea: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x271a440";
}
// XP2 pending 0x271a5f0
void GameCore::Cache::City::Instance::Initialize(const GameCore::City::Instance * pkCity, bool bInitializeChildObjects) {
    /* XP2 assembly
    0x271a5f0: push   rbp
    0x271a5f1: push   r14
    0x271a5f3: push   rbx
    0x271a5f4: mov    ebp,edx
    0x271a5f6: mov    r14,rsi
    0x271a5f9: mov    rbx,rdi
    0x271a5fc: mov    rdi,r14
    0x271a5ff: mov    rsi,rbx
    0x271a602: call   1f31c10 <GameCore::Cache::City::Instance::Fill(GameCore::City::Instance const*, GameCore::Cache::City::Instance::Values&)@plt>
    0x271a607: test   ebp,ebp
    0x271a609: je     271a7b1
    0x271a60f: lea    rbp,[rbx+0x98]
    0x271a616: mov    rdi,r14
    0x271a619: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x271a61e: mov    edx,0x1
    0x271a623: mov    rdi,rbp
    0x271a626: mov    rsi,rax
    0x271a629: call   1e5d9b0 <GameCore::Cache::City::Buildings::Initialize(GameCore::City::Buildings const*, bool)@plt>
    0x271a62e: lea    rbp,[rbx+0x448]
    0x271a635: mov    rdi,r14
    0x271a638: call   1f30eb0 <GameCore::City::Instance::GetCitizens() const@plt>
    0x271a63d: mov    edx,0x1
    0x271a642: mov    rdi,rbp
    0x271a645: mov    rsi,rax
    0x271a648: call   1e2d4a0 <GameCore::Cache::City::Citizens::Initialize(GameCore::City::Citizens const*, bool)@plt>
    0x271a64d: lea    rbp,[rbx+0x4b0]
    0x271a654: mov    rdi,r14
    0x271a657: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x271a65c: mov    edx,0x1
    0x271a661: mov    rdi,rbp
    0x271a664: mov    rsi,rax
    0x271a667: call   1f6a510 <GameCore::Cache::City::Districts::Initialize(GameCore::City::Districts const*, bool)@plt>
    0x271a66c: lea    rbp,[rbx+0x4d8]
    0x271a673: mov    rdi,r14
    0x271a676: call   1e792a0 <GameCore::City::Instance::GetGrowth() const@plt>
    0x271a67b: mov    edx,0x1
    0x271a680: mov    rdi,rbp
    0x271a683: mov    rsi,rax
    0x271a686: call   1e09400 <GameCore::Cache::City::Growth::Initialize(GameCore::City::Growth const*, bool)@plt>
    0x271a68b: lea    rbp,[rbx+0x580]
    0x271a692: mov    rdi,r14
    0x271a695: call   1f3c170 <GameCore::City::Instance::GetCulture() const@plt>
    0x271a69a: mov    edx,0x1
    0x271a69f: mov    rdi,rbp
    0x271a6a2: mov    rsi,rax
    0x271a6a5: call   1e77b10 <GameCore::Cache::City::Culture::Initialize(GameCore::City::Culture const*, bool)@plt>
    0x271a6aa: lea    rbp,[rbx+0x5a0]
    0x271a6b1: mov    rdi,r14
    0x271a6b4: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x271a6b9: mov    edx,0x1
    0x271a6be: mov    rdi,rbp
    0x271a6c1: mov    rsi,rax
    0x271a6c4: call   1ecb020 <GameCore::Cache::City::Gold::Initialize(GameCore::City::Gold const*, bool)@plt>
    0x271a6c9: lea    rbp,[rbx+0xd8]
    0x271a6d0: mov    rdi,r14
    0x271a6d3: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x271a6d8: mov    edx,0x1
    0x271a6dd: mov    rdi,rbp
    0x271a6e0: mov    rsi,rax
    0x271a6e3: call   1eb38a0 <GameCore::Cache::City::BuildQueue::Initialize(GameCore::City::BuildQueue const*, bool)@plt>
    0x271a6e8: lea    rbp,[rbx+0x5b0]
    0x271a6ef: mov    rdi,r14
    0x271a6f2: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x271a6f7: mov    edx,0x1
    0x271a6fc: mov    rdi,rbp
    0x271a6ff: mov    rsi,rax
    0x271a702: call   1f2b090 <GameCore::Cache::City::Religion::Initialize(GameCore::City::Religion const*, bool)@plt>
    0x271a707: lea    rbp,[rbx+0x610]
    0x271a70e: mov    rdi,r14
    0x271a711: call   1f19420 <GameCore::City::Instance::GetTrade() const@plt>
    0x271a716: mov    edx,0x1
    0x271a71b: mov    rdi,rbp
    0x271a71e: mov    rsi,rax
    0x271a721: call   1e2a6f0 <GameCore::Cache::City::Trade::Initialize(GameCore::City::Trade const*, bool)@plt>
    0x271a726: lea    rbp,[rbx+0x6d8]
    0x271a72d: mov    rdi,r14
    0x271a730: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x271a735: mov    edx,0x1
    0x271a73a: mov    rdi,rbp
    0x271a73d: mov    rsi,rax
    0x271a740: call   1e604b0 <GameCore::Cache::City::CulturalIdentity::Initialize(GameCore::City::CulturalIdentity const*, bool)@plt>
    0x271a745: lea    rbp,[rbx+0x7c0]
    0x271a74c: mov    rdi,r14
    0x271a74f: call   1f22fe0 <GameCore::City::Instance::GetPower() const@plt>
    0x271a754: mov    edx,0x1
    0x271a759: mov    rdi,rbp
    0x271a75c: mov    rsi,rax
    0x271a75f: call   1e84d20 <GameCore::Cache::City::Power::Initialize(GameCore::City::Power const*, bool)@plt>
    0x271a764: mov    rdi,r14
    0x271a767: call   1e4fe50 <GameCore::City::Instance::HasCityBuildAI() const@plt>
    0x271a76c: test   al,al
    0x271a76e: je     271a78f
    0x271a770: lea    rbp,[rbx+0x858]
    0x271a777: mov    rdi,r14
    0x271a77a: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x271a77f: mov    edx,0x1
    0x271a784: mov    rdi,rbp
    0x271a787: mov    rsi,rax
    0x271a78a: call   1e951e0 <GameCore::Cache::AI::CityBuild::Initialize(GameCore::AI::CityBuild const*, bool)@plt>
    0x271a78f: add    rbx,0x910
    0x271a796: mov    rdi,r14
    0x271a799: call   1f4be80 <GameCore::City::IInstance::GetDynamicProperties() const@plt>
    0x271a79e: xor    edx,edx
    0x271a7a0: xor    ecx,ecx
    0x271a7a2: mov    rdi,rbx
    0x271a7a5: mov    rsi,rax
    0x271a7a8: pop    rbx
    0x271a7a9: pop    r14
    0x271a7ab: pop    rbp
    0x271a7ac: jmp    1e73580 <Data::TypedVariantMap::Copy(Data::TypedVariantMap const&, Types::ArrayMap<unsigned int, bool, 128u, 1u, 0u, Platform::StaticHeapAllocator> const*, bool)@plt>
    0x271a7b1: pop    rbx
    0x271a7b2: pop    r14
    0x271a7b4: pop    rbp
    0x271a7b5: ret
    */
    throw "TODO: reconstruct 0x271a5f0";
}
// XP2 pending 0x271a830
void GameCore::Cache::City::Instance::Update(const GameCore::City::Instance * pkCity, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x271a830: push   rbp
    0x271a831: push   r15
    0x271a833: push   r14
    0x271a835: push   r13
    0x271a837: push   r12
    0x271a839: push   rbx
    0x271a83a: push   rax
    0x271a83b: mov    ebp,ecx
    0x271a83d: mov    r12d,edx
    0x271a840: mov    rbx,rsi
    0x271a843: mov    r14,rdi
    0x271a846: test   ebp,ebp
    0x271a848: je     271a852
    0x271a84a: mov    rdi,rbx
    0x271a84d: call   1e9f700 <GameCore::Cache::City::Instance::Check(GameCore::City::Instance const*, GameCore::Cache::City::Instance::Values const&)@plt>
    0x271a852: mov    rdi,rbx
    0x271a855: mov    rsi,r14
    0x271a858: call   1f31c10 <GameCore::Cache::City::Instance::Fill(GameCore::City::Instance const*, GameCore::Cache::City::Instance::Values&)@plt>
    0x271a85d: test   r12b,r12b
    0x271a860: je     271aa16
    0x271a866: lea    r13,[r14+0x98]
    0x271a86d: mov    rdi,rbx
    0x271a870: call   1f64d60 <GameCore::City::Instance::GetBuildings() const@plt>
    0x271a875: movzx  r15d,bpl
    0x271a879: xor    ecx,ecx
    0x271a87b: mov    rdi,r13
    0x271a87e: mov    rsi,rax
    0x271a881: mov    edx,r15d
    0x271a884: call   1e52340 <GameCore::Cache::City::Buildings::Update(GameCore::City::Buildings const*, bool, bool)@plt>
    0x271a889: lea    rbp,[r14+0x448]
    0x271a890: mov    rdi,rbx
    0x271a893: call   1f30eb0 <GameCore::City::Instance::GetCitizens() const@plt>
    0x271a898: movzx  edx,r12b
    0x271a89c: mov    rdi,rbp
    0x271a89f: mov    rsi,rax
    0x271a8a2: mov    ecx,r15d
    0x271a8a5: call   1e5e200 <GameCore::Cache::City::Citizens::Update(GameCore::City::Citizens const*, bool, bool)@plt>
    0x271a8aa: lea    rbp,[r14+0x4b0]
    0x271a8b1: mov    rdi,rbx
    0x271a8b4: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x271a8b9: xor    ecx,ecx
    0x271a8bb: mov    rdi,rbp
    0x271a8be: mov    rsi,rax
    0x271a8c1: mov    edx,r15d
    0x271a8c4: call   1fb6b10 <GameCore::Cache::City::Districts::Update(GameCore::City::Districts const*, bool, bool)@plt>
    0x271a8c9: lea    rbp,[r14+0x4d8]
    0x271a8d0: mov    rdi,rbx
    0x271a8d3: call   1e792a0 <GameCore::City::Instance::GetGrowth() const@plt>
    0x271a8d8: xor    ecx,ecx
    0x271a8da: mov    rdi,rbp
    0x271a8dd: mov    rsi,rax
    0x271a8e0: mov    edx,r15d
    0x271a8e3: call   1e25040 <GameCore::Cache::City::Growth::Update(GameCore::City::Growth const*, bool, bool)@plt>
    0x271a8e8: lea    rbp,[r14+0x580]
    0x271a8ef: mov    rdi,rbx
    0x271a8f2: call   1f3c170 <GameCore::City::Instance::GetCulture() const@plt>
    0x271a8f7: xor    ecx,ecx
    0x271a8f9: mov    rdi,rbp
    0x271a8fc: mov    rsi,rax
    0x271a8ff: mov    edx,r15d
    0x271a902: call   1f95e20 <GameCore::Cache::City::Culture::Update(GameCore::City::Culture const*, bool, bool)@plt>
    0x271a907: lea    rbp,[r14+0x5a0]
    0x271a90e: mov    rdi,rbx
    0x271a911: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x271a916: xor    ecx,ecx
    0x271a918: mov    rdi,rbp
    0x271a91b: mov    rsi,rax
    0x271a91e: mov    edx,r15d
    0x271a921: call   1e53990 <GameCore::Cache::City::Gold::Update(GameCore::City::Gold const*, bool, bool)@plt>
    0x271a926: lea    rbp,[r14+0xd8]
    0x271a92d: mov    rdi,rbx
    0x271a930: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x271a935: xor    ecx,ecx
    0x271a937: mov    rdi,rbp
    0x271a93a: mov    rsi,rax
    0x271a93d: mov    edx,r15d
    0x271a940: call   1f3b780 <GameCore::Cache::City::BuildQueue::Update(GameCore::City::BuildQueue const*, bool, bool)@plt>
    0x271a945: lea    rbp,[r14+0x5b0]
    0x271a94c: mov    rdi,rbx
    0x271a94f: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x271a954: xor    ecx,ecx
    0x271a956: mov    rdi,rbp
    0x271a959: mov    rsi,rax
    0x271a95c: mov    edx,r15d
    0x271a95f: call   1f78ec0 <GameCore::Cache::City::Religion::Update(GameCore::City::Religion const*, bool, bool)@plt>
    0x271a964: lea    rbp,[r14+0x610]
    0x271a96b: mov    rdi,rbx
    0x271a96e: call   1f19420 <GameCore::City::Instance::GetTrade() const@plt>
    0x271a973: xor    ecx,ecx
    0x271a975: mov    rdi,rbp
    0x271a978: mov    rsi,rax
    0x271a97b: mov    edx,r15d
    0x271a97e: call   1eaaf00 <GameCore::Cache::City::Trade::Update(GameCore::City::Trade const*, bool, bool)@plt>
    0x271a983: lea    rbp,[r14+0x6d8]
    0x271a98a: mov    rdi,rbx
    0x271a98d: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x271a992: xor    ecx,ecx
    0x271a994: mov    rdi,rbp
    0x271a997: mov    rsi,rax
    0x271a99a: mov    edx,r15d
    0x271a99d: call   1e30160 <GameCore::Cache::City::CulturalIdentity::Update(GameCore::City::CulturalIdentity const*, bool, bool)@plt>
    0x271a9a2: lea    rbp,[r14+0x7c0]
    0x271a9a9: mov    rdi,rbx
    0x271a9ac: call   1f22fe0 <GameCore::City::Instance::GetPower() const@plt>
    0x271a9b1: xor    ecx,ecx
    0x271a9b3: mov    rdi,rbp
    0x271a9b6: mov    rsi,rax
    0x271a9b9: mov    edx,r15d
    0x271a9bc: call   1e23500 <GameCore::Cache::City::Power::Update(GameCore::City::Power const*, bool, bool)@plt>
    0x271a9c1: mov    rdi,rbx
    0x271a9c4: call   1e4fe50 <GameCore::City::Instance::HasCityBuildAI() const@plt>
    0x271a9c9: test   al,al
    0x271a9cb: je     271a9ea
    0x271a9cd: lea    rbp,[r14+0x858]
    0x271a9d4: mov    rdi,rbx
    0x271a9d7: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x271a9dc: mov    rdi,rbp
    0x271a9df: mov    rsi,rax
    0x271a9e2: mov    edx,r15d
    0x271a9e5: call   1ea0fa0 <GameCore::Cache::AI::CityBuild::Update(GameCore::AI::CityBuild const*, bool)@plt>
    0x271a9ea: add    r14,0x910
    0x271a9f1: mov    rdi,rbx
    0x271a9f4: call   1f4be80 <GameCore::City::IInstance::GetDynamicProperties() const@plt>
    0x271a9f9: xor    edx,edx
    0x271a9fb: xor    ecx,ecx
    0x271a9fd: mov    rdi,r14
    0x271aa00: mov    rsi,rax
    0x271aa03: add    rsp,0x8
    0x271aa07: pop    rbx
    0x271aa08: pop    r12
    0x271aa0a: pop    r13
    0x271aa0c: pop    r14
    0x271aa0e: pop    r15
    0x271aa10: pop    rbp
    0x271aa11: jmp    1e73580 <Data::TypedVariantMap::Copy(Data::TypedVariantMap const&, Types::ArrayMap<unsigned int, bool, 128u, 1u, 0u, Platform::StaticHeapAllocator> const*, bool)@plt>
    0x271aa16: add    rsp,0x8
    0x271aa1a: pop    rbx
    0x271aa1b: pop    r12
    0x271aa1d: pop    r13
    0x271aa1f: pop    r14
    0x271aa21: pop    r15
    0x271aa23: pop    rbp
    0x271aa24: ret
    */
    throw "TODO: reconstruct 0x271a830";
}
// XP2 pending 0x271aa80
void GameCore::Cache::City::Instance::Update(const GameCore::Cache::City::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x271aa80: push   r14
    0x271aa82: push   rbx
    0x271aa83: push   rax
    0x271aa84: mov    r14,rsi
    0x271aa87: mov    rbx,rdi
    0x271aa8a: lea    rsi,[r14+0x8]
    0x271aa8e: call   1f5bf10 <GameCore::Cache::City::Instance::Values::operator=(GameCore::Cache::City::Instance::Values const&)@plt>
    0x271aa93: lea    rdi,[rbx+0x580]
    0x271aa9a: mov    rsi,r14
    0x271aa9d: call   1f0a120 <GameCore::Cache::City::Culture::Update(GameCore::Cache::City::EventStream::Entry const&)@plt>
    0x271aaa2: lea    rdi,[rbx+0x4b0]
    0x271aaa9: mov    rsi,r14
    0x271aaac: call   1fa2cc0 <GameCore::Cache::City::Districts::Update(GameCore::Cache::City::EventStream::Entry const&)@plt>
    0x271aab1: lea    rdi,[rbx+0x4d8]
    0x271aab8: mov    rsi,r14
    0x271aabb: call   1f6fed0 <GameCore::Cache::City::Growth::Update(GameCore::Cache::City::EventStream::Entry const&)@plt>
    0x271aac0: lea    rdi,[rbx+0x5a0]
    0x271aac7: mov    rsi,r14
    0x271aaca: call   1e4c900 <GameCore::Cache::City::Gold::Update(GameCore::Cache::City::EventStream::Entry const&)@plt>
    0x271aacf: lea    rdi,[rbx+0x5b0]
    0x271aad6: mov    rsi,r14
    0x271aad9: call   1e050d0 <GameCore::Cache::City::Religion::Update(GameCore::Cache::City::EventStream::Entry const&)@plt>
    0x271aade: lea    rdi,[rbx+0x610]
    0x271aae5: mov    rsi,r14
    0x271aae8: call   1f5e8e0 <GameCore::Cache::City::Trade::Update(GameCore::Cache::City::EventStream::Entry const&)@plt>
    0x271aaed: lea    rdi,[rbx+0x6d8]
    0x271aaf4: mov    rsi,r14
    0x271aaf7: call   1e92ec0 <GameCore::Cache::City::CulturalIdentity::Update(GameCore::Cache::City::EventStream::Entry const&)@plt>
    0x271aafc: lea    rdi,[rbx+0x7c0]
    0x271ab03: mov    rsi,r14
    0x271ab06: call   1f23130 <GameCore::Cache::City::Power::Update(GameCore::Cache::City::EventStream::Entry const&)@plt>
    0x271ab0b: lea    rdi,[rbx+0x858]
    0x271ab12: mov    edx,0x1
    0x271ab17: mov    rsi,r14
    0x271ab1a: call   1e09840 <GameCore::Cache::AI::CityBuild::Update(GameCore::Cache::City::EventStream::Entry const&, bool)@plt>
    0x271ab1f: add    rbx,0x910
    0x271ab26: add    r14,0x4d8
    0x271ab2d: xor    edx,edx
    0x271ab2f: xor    ecx,ecx
    0x271ab31: mov    rdi,rbx
    0x271ab34: mov    rsi,r14
    0x271ab37: add    rsp,0x8
    0x271ab3b: pop    rbx
    0x271ab3c: pop    r14
    0x271ab3e: jmp    1e73580 <Data::TypedVariantMap::Copy(Data::TypedVariantMap const&, Types::ArrayMap<unsigned int, bool, 128u, 1u, 0u, Platform::StaticHeapAllocator> const*, bool)@plt>
    */
    throw "TODO: reconstruct 0x271aa80";
}
// XP2 pending 0x271ab50
void GameCore::Cache::City::Instance::Update(const GameCore::Cache::CityBuildings::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x271ab50: add    rdi,0x98
    0x271ab57: mov    edx,0x1
    0x271ab5c: jmp    1f87af0 <GameCore::Cache::City::Buildings::Update(GameCore::Cache::CityBuildings::EventStream::Entry const&, bool)@plt>
    */
    throw "TODO: reconstruct 0x271ab50";
}
// XP2 pending 0x271ab70
void GameCore::Cache::City::Instance::Update(const GameCore::Cache::CityBuildQueue::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x271ab70: add    rdi,0xd8
    0x271ab77: mov    edx,0x1
    0x271ab7c: jmp    1f65b60 <GameCore::Cache::City::BuildQueue::Update(GameCore::Cache::CityBuildQueue::EventStream::Entry const&, bool)@plt>
    */
    throw "TODO: reconstruct 0x271ab70";
}
// XP2 pending 0x271ab90
void GameCore::Cache::City::Instance::Update(const GameCore::Cache::CityCitizens::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x271ab90: add    rdi,0x448
    0x271ab97: mov    edx,0x1
    0x271ab9c: jmp    1fa24d0 <GameCore::Cache::City::Citizens::Update(GameCore::Cache::CityCitizens::EventStream::Entry const&, bool)@plt>
    */
    throw "TODO: reconstruct 0x271ab90";
}
// XP2 pending 0x27739c0
int GameCore::Cache::City::Instance::GetX() const {
    /* XP2 assembly
    0x27739c0: mov    eax,DWORD PTR [rdi+0x4]
    0x27739c3: ret
    */
    throw "TODO: reconstruct 0x27739c0";
}
// XP2 pending 0x27739d0
int GameCore::Cache::City::Instance::GetY() const {
    /* XP2 assembly
    0x27739d0: mov    eax,DWORD PTR [rdi+0x8]
    0x27739d3: ret
    */
    throw "TODO: reconstruct 0x27739d0";
}
// XP2 pending 0x271b340
GameCore::PlotCoord GameCore::Cache::City::Instance::GetLocation() const {
    /* XP2 assembly
    0x271b340: push   rbx
    0x271b341: mov    rbx,rdi
    0x271b344: add    rsi,0x4
    0x271b348: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x271b34d: mov    rax,rbx
    0x271b350: pop    rbx
    0x271b351: ret
    */
    throw "TODO: reconstruct 0x271b340";
}
// XP2 pending 0x270e560
GameCore::PlayerTypes GameCore::Cache::City::Instance::GetOwner() const {
    /* XP2 assembly
    0x270e560: mov    eax,DWORD PTR [rdi+0x18]
    0x270e563: ret
    */
    throw "TODO: reconstruct 0x270e560";
}
// XP2 pending 0x2773aa0
GameCore::PlayerTypes GameCore::Cache::City::Instance::GetOriginalOwner() const {
    /* XP2 assembly
    0x2773aa0: mov    eax,DWORD PTR [rdi+0xc]
    0x2773aa3: ret
    */
    throw "TODO: reconstruct 0x2773aa0";
}
// XP2 pending 0x2773ab0
GameCore::PlayerTypes GameCore::Cache::City::Instance::GetOwnerBeforeOccupation() const {
    /* XP2 assembly
    0x2773ab0: mov    eax,DWORD PTR [rdi+0x1c]
    0x2773ab3: ret
    */
    throw "TODO: reconstruct 0x2773ab0";
}
// XP2 pending 0x2773a30
uint GameCore::Cache::City::Instance::GetID() const {
    /* XP2 assembly
    0x2773a30: mov    eax,DWORD PTR [rdi]
    0x2773a32: ret
    */
    throw "TODO: reconstruct 0x2773a30";
}
// XP2 pending 0x270bb30
GameCore::Player::CityID GameCore::Cache::City::Instance::GetComponentID() const {
    /* XP2 assembly
    0x270bb30: push   rbx
    0x270bb31: mov    rbx,rdi
    0x270bb34: mov    edx,DWORD PTR [rsi]
    0x270bb36: mov    esi,DWORD PTR [rsi+0x18]
    0x270bb39: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x270bb3e: mov    rax,rbx
    0x270bb41: pop    rbx
    0x270bb42: ret
    */
    throw "TODO: reconstruct 0x270bb30";
}
// XP2 pending 0x271ac50
uint GameCore::Cache::City::Instance::GetDistrictID() const {
    /* XP2 assembly
    0x271ac50: push   rbx
    0x271ac51: sub    rsp,0x10
    0x271ac55: mov    rax,rdi
    0x271ac58: lea    rbx,[rsp+0x8]
    0x271ac5d: mov    rdi,rbx
    0x271ac60: mov    rsi,rax
    0x271ac63: call   1f3aca0 <GameCore::Cache::City::Instance::GetLocation() const@plt>
    0x271ac68: mov    rdi,rbx
    0x271ac6b: call   1f4a4e0 <GameCore::Cache::City::Manager::GetDistrictAt(GameCore::PlotCoord const&)@plt>
    0x271ac70: test   rax,rax
    0x271ac73: je     271ac7f
    0x271ac75: mov    rdi,rax
    0x271ac78: call   1fb89e8 <GameCore::Cache::District::Instance::GetID() const@plt>
    0x271ac7d: jmp    271ac84
    0x271ac7f: mov    eax,0xffffffff
    0x271ac84: add    rsp,0x10
    0x271ac88: pop    rbx
    0x271ac89: ret
    */
    throw "TODO: reconstruct 0x271ac50";
}
// XP2 pending 0x2773b20
bool GameCore::Cache::City::Instance::IsCapital() const {
    /* XP2 assembly
    0x2773b20: mov    al,BYTE PTR [rdi+0x30]
    0x2773b23: ret
    */
    throw "TODO: reconstruct 0x2773b20";
}
// XP2 pending 0x271b160
bool GameCore::Cache::City::Instance::CanRaze() const {
    /* XP2 assembly
    0x271b160: push   rbx
    0x271b161: sub    rsp,0x10
    0x271b165: mov    rax,rdi
    0x271b168: lea    rbx,[rsp+0x8]
    0x271b16d: mov    rdi,rbx
    0x271b170: mov    rsi,rax
    0x271b173: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x271b178: mov    rdi,rbx
    0x271b17b: call   1f70cd0 <GameCore::City::CManager::EditCity(GameCore::Player::ComponentID const&)@plt>
    0x271b180: mov    rbx,rax
    0x271b183: test   rbx,rbx
    0x271b186: je     271b19f
    0x271b188: call   1f02c90 <GameCore::Rules::Players::Get()@plt>
    0x271b18d: mov    edx,0xffffffff
    0x271b192: mov    rdi,rax
    0x271b195: mov    rsi,rbx
    0x271b198: call   1e3a160 <GameCore::Rules::Players::Instance::CanRaze(GameCore::City::Instance const*, GameCore::PlayerTypes)@plt>
    0x271b19d: jmp    271b1a1
    0x271b19f: mov    al,0x1
    0x271b1a1: add    rsp,0x10
    0x271b1a5: pop    rbx
    0x271b1a6: ret
    */
    throw "TODO: reconstruct 0x271b160";
}
// XP2 pending 0x271b1b0
GameCore::CityTransferTypes GameCore::Cache::City::Instance::GetLastTransferType() const {
    /* XP2 assembly
    0x271b1b0: push   rbx
    0x271b1b1: sub    rsp,0x10
    0x271b1b5: mov    rax,rdi
    0x271b1b8: lea    rbx,[rsp+0x8]
    0x271b1bd: mov    rdi,rbx
    0x271b1c0: mov    rsi,rax
    0x271b1c3: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x271b1c8: mov    rdi,rbx
    0x271b1cb: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x271b1d0: test   rax,rax
    0x271b1d3: je     271b1df
    0x271b1d5: mov    rdi,rax
    0x271b1d8: call   1e2a930 <GameCore::City::Instance::GetLastTransferType() const@plt>
    0x271b1dd: jmp    271b1e4
    0x271b1df: mov    eax,0xba0d34de
    0x271b1e4: add    rsp,0x10
    0x271b1e8: pop    rbx
    0x271b1e9: ret
    */
    throw "TODO: reconstruct 0x271b1b0";
}
// XP2 pending 0x271b1f0
GameCore::PlayerTypes GameCore::Cache::City::Instance::GetJustConqueredFrom() const {
    /* XP2 assembly
    0x271b1f0: push   rbx
    0x271b1f1: sub    rsp,0x10
    0x271b1f5: mov    rax,rdi
    0x271b1f8: lea    rbx,[rsp+0x8]
    0x271b1fd: mov    rdi,rbx
    0x271b200: mov    rsi,rax
    0x271b203: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x271b208: mov    rdi,rbx
    0x271b20b: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x271b210: test   rax,rax
    0x271b213: je     271b21f
    0x271b215: mov    rdi,rax
    0x271b218: call   1e33870 <GameCore::City::Instance::GetJustConqueredFrom() const@plt>
    0x271b21d: jmp    271b224
    0x271b21f: mov    eax,0xffffffff
    0x271b224: add    rsp,0x10
    0x271b228: pop    rbx
    0x271b229: ret
    */
    throw "TODO: reconstruct 0x271b1f0";
}
// XP2 pending 0x2773b30
bool GameCore::Cache::City::Instance::IsOriginalCapital() const {
    /* XP2 assembly
    0x2773b30: mov    al,BYTE PTR [rdi+0x10]
    0x2773b33: ret
    */
    throw "TODO: reconstruct 0x2773b30";
}
// XP2 pending 0x2773b40
bool GameCore::Cache::City::Instance::IsOccupied() const {
    /* XP2 assembly
    0x2773b40: mov    al,BYTE PTR [rdi+0x33]
    0x2773b43: ret
    */
    throw "TODO: reconstruct 0x2773b40";
}
// XP2 pending 0x2773ac0
int GameCore::Cache::City::Instance::GetPopulation() const {
    /* XP2 assembly
    0x2773ac0: mov    eax,DWORD PTR [rdi+0x20]
    0x2773ac3: ret
    */
    throw "TODO: reconstruct 0x2773ac0";
}
// XP2 pending 0x27737f0
char * GameCore::Cache::City::Instance::GetName() const {
    /* XP2 assembly
    0x27737f0: add    rdi,0x28
    0x27737f4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x27737f0";
}
// XP2 pending 0x271ac90
GameCore::FixedPoint GameCore::Cache::City::Instance::GetYield(uint eYieldType) const {
    /* XP2 assembly
    0x271ac90: push   rbp
    0x271ac91: push   r14
    0x271ac93: push   rbx
    0x271ac94: mov    ebp,edx
    0x271ac96: mov    rbx,rsi
    0x271ac99: mov    r14,rdi
    0x271ac9c: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x271aca1: mov    rdi,rax
    0x271aca4: mov    esi,ebp
    0x271aca6: call   1ecb780 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::Find(unsigned int) const@plt>
    0x271acab: test   rax,rax
    0x271acae: je     271acef
    0x271acb0: mov    rdi,rax
    0x271acb3: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x271acb8: mov    eax,eax
    0x271acba: mov    rcx,QWORD PTR [rbx+0x40]
    0x271acbe: sub    rcx,QWORD PTR [rbx+0x38]
    0x271acc2: sar    rcx,0x5
    0x271acc6: movabs rdx,0xaaaaaaaaaaaaaaab
    0x271acd0: imul   rdx,rcx
    0x271acd4: cmp    rdx,rax
    0x271acd7: jbe    271acef
    0x271acd9: lea    rsi,[rax+rax*2]
    0x271acdd: shl    rsi,0x5
    0x271ace1: add    rsi,QWORD PTR [rbx+0x38]
    0x271ace5: mov    rdi,r14
    0x271ace8: call   1f54110 <GameAttribute::Value() const@plt>
    0x271aced: jmp    271acf9
    0x271acef: xor    esi,esi
    0x271acf1: mov    rdi,r14
    0x271acf4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x271acf9: mov    rax,r14
    0x271acfc: pop    rbx
    0x271acfd: pop    r14
    0x271acff: pop    rbp
    0x271ad00: ret
    */
    throw "TODO: reconstruct 0x271ac90";
}
// XP2 pending 0x271ad10
GameCore::FixedPoint GameCore::Cache::City::Instance::GetBuildingYield(uint uiBuildingType, uint uiYieldType) const {
    /* XP2 assembly
    0x271ad10: push   rbp
    0x271ad11: push   r15
    0x271ad13: push   r14
    0x271ad15: push   rbx
    0x271ad16: push   rax
    0x271ad17: mov    ebp,ecx
    0x271ad19: mov    r14d,edx
    0x271ad1c: mov    r15,rsi
    0x271ad1f: mov    rbx,rdi
    0x271ad22: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x271ad27: mov    rdi,rax
    0x271ad2a: mov    esi,ebp
    0x271ad2c: call   1ecb780 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::Find(unsigned int) const@plt>
    0x271ad31: test   rax,rax
    0x271ad34: je     271ad76
    0x271ad36: mov    rdi,rax
    0x271ad39: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x271ad3e: mov    ebp,eax
    0x271ad40: mov    rax,QWORD PTR [rip+0x1400b21]        # 3b1b868 <GameCore::NUM_YIELD_TYPES-0xec0a0>
    0x271ad47: cmp    ebp,DWORD PTR [rax]
    0x271ad49: jge    271ad76
    0x271ad4b: mov    rdi,r15
    0x271ad4e: mov    esi,r14d
    0x271ad51: call   1eab5a0 <GameCore::Cache::City::Instance::GetBuildingYields(unsigned int) const@plt>
    0x271ad56: test   rax,rax
    0x271ad59: je     271ad76
    0x271ad5b: add    rax,0x8
    0x271ad5f: mov    rdi,rax
    0x271ad62: mov    esi,ebp
    0x271ad64: call   1e30900 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int) const@plt>
    0x271ad69: mov    rdi,rbx
    0x271ad6c: mov    rsi,rax
    0x271ad6f: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x271ad74: jmp    271ad80
    0x271ad76: xor    esi,esi
    0x271ad78: mov    rdi,rbx
    0x271ad7b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x271ad80: mov    rax,rbx
    0x271ad83: add    rsp,0x8
    0x271ad87: pop    rbx
    0x271ad88: pop    r14
    0x271ad8a: pop    r15
    0x271ad8c: pop    rbp
    0x271ad8d: ret
    */
    throw "TODO: reconstruct 0x271ad10";
}
// XP2 pending 0x271adf0
GameCore::FixedPoint GameCore::Cache::City::Instance::GetBuildingPotentialYield(uint uiBuildingType, uint uiYieldType, bool bWithCityPower) const {
    /* XP2 assembly
    0x271adf0: push   rbp
    0x271adf1: push   r15
    0x271adf3: push   r14
    0x271adf5: push   r12
    0x271adf7: push   rbx
    0x271adf8: mov    r14d,r8d
    0x271adfb: mov    ebp,ecx
    0x271adfd: mov    r15d,edx
    0x271ae00: mov    r12,rsi
    0x271ae03: mov    rbx,rdi
    0x271ae06: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x271ae0b: mov    rdi,rax
    0x271ae0e: mov    esi,ebp
    0x271ae10: call   1ecb780 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::Find(unsigned int) const@plt>
    0x271ae15: test   rax,rax
    0x271ae18: je     271ae5e
    0x271ae1a: mov    rdi,rax
    0x271ae1d: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x271ae22: mov    ebp,eax
    0x271ae24: mov    rax,QWORD PTR [rip+0x1400a3d]        # 3b1b868 <GameCore::NUM_YIELD_TYPES-0xec0a0>
    0x271ae2b: cmp    ebp,DWORD PTR [rax]
    0x271ae2d: jge    271ae5e
    0x271ae2f: movzx  edx,r14b
    0x271ae33: mov    rdi,r12
    0x271ae36: mov    esi,r15d
    0x271ae39: call   1ebca40 <GameCore::Cache::City::Instance::GetBuildingPotentialYields(unsigned int, bool) const@plt>
    0x271ae3e: test   rax,rax
    0x271ae41: je     271ae5e
    0x271ae43: add    rax,0x8
    0x271ae47: mov    rdi,rax
    0x271ae4a: mov    esi,ebp
    0x271ae4c: call   1e30900 <GameCore::IndexList<FixedPointT<8u>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int) const@plt>
    0x271ae51: mov    rdi,rbx
    0x271ae54: mov    rsi,rax
    0x271ae57: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x271ae5c: jmp    271ae68
    0x271ae5e: xor    esi,esi
    0x271ae60: mov    rdi,rbx
    0x271ae63: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x271ae68: mov    rax,rbx
    0x271ae6b: pop    rbx
    0x271ae6c: pop    r12
    0x271ae6e: pop    r14
    0x271ae70: pop    r15
    0x271ae72: pop    rbp
    0x271ae73: ret
    */
    throw "TODO: reconstruct 0x271adf0";
}
// XP2 pending 0x271ad90
const GameCore::City::Instance::BuildingYields * GameCore::Cache::City::Instance::GetBuildingYields(uint uiBuildingType) const {
    /* XP2 assembly
    0x271ad90: push   rbp
    0x271ad91: push   rbx
    0x271ad92: push   rax
    0x271ad93: mov    ebp,esi
    0x271ad95: mov    rbx,rdi
    0x271ad98: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x271ad9d: mov    rdi,rax
    0x271ada0: mov    esi,ebp
    0x271ada2: call   1e728a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::Find(unsigned int) const@plt>
    0x271ada7: test   rax,rax
    0x271adaa: je     271addf
    0x271adac: mov    rdi,rax
    0x271adaf: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x271adb4: mov    ecx,eax
    0x271adb6: mov    rax,QWORD PTR [rbx+0x50]
    0x271adba: mov    rdx,QWORD PTR [rbx+0x58]
    0x271adbe: cmp    rax,rdx
    0x271adc1: je     271addf
    0x271adc3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x271add0: cmp    DWORD PTR [rax],ecx
    0x271add2: je     271ade1
    0x271add4: jg     271addf
    0x271add6: add    rax,0x28
    0x271adda: cmp    rdx,rax
    0x271addd: jne    271add0
    0x271addf: xor    eax,eax
    0x271ade1: add    rsp,0x8
    0x271ade5: pop    rbx
    0x271ade6: pop    rbp
    0x271ade7: ret
    */
    throw "TODO: reconstruct 0x271ad90";
}
// XP2 pending 0x271ae80
const GameCore::City::Instance::BuildingYields * GameCore::Cache::City::Instance::GetBuildingPotentialYields(uint uiBuildingType, bool bWithCityPower) const {
    /* XP2 assembly
    0x271ae80: push   rbp
    0x271ae81: push   r14
    0x271ae83: push   rbx
    0x271ae84: mov    ebp,edx
    0x271ae86: mov    ebx,esi
    0x271ae88: mov    r14,rdi
    0x271ae8b: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x271ae90: mov    rdi,rax
    0x271ae93: mov    esi,ebx
    0x271ae95: call   1e728a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::Find(unsigned int) const@plt>
    0x271ae9a: test   rax,rax
    0x271ae9d: je     271af11
    0x271ae9f: mov    rdi,rax
    0x271aea2: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x271aea7: mov    eax,eax
    0x271aea9: test   bpl,bpl
    0x271aeac: je     271aee4
    0x271aeae: mov    rcx,QWORD PTR [r14+0x88]
    0x271aeb5: sub    rcx,QWORD PTR [r14+0x80]
    0x271aebc: sar    rcx,0x3
    0x271aec0: movabs rdx,0xcccccccccccccccd
    0x271aeca: imul   rdx,rcx
    0x271aece: cmp    rdx,rax
    0x271aed1: jbe    271af11
    0x271aed3: lea    rax,[rax+rax*4]
    0x271aed7: shl    rax,0x3
    0x271aedb: add    rax,QWORD PTR [r14+0x80]
    0x271aee2: jmp    271af13
    0x271aee4: mov    rcx,QWORD PTR [r14+0x70]
    0x271aee8: sub    rcx,QWORD PTR [r14+0x68]
    0x271aeec: sar    rcx,0x3
    0x271aef0: movabs rdx,0xcccccccccccccccd
    0x271aefa: imul   rdx,rcx
    0x271aefe: cmp    rdx,rax
    0x271af01: jbe    271af11
    0x271af03: lea    rax,[rax+rax*4]
    0x271af07: shl    rax,0x3
    0x271af0b: add    rax,QWORD PTR [r14+0x68]
    0x271af0f: jmp    271af13
    0x271af11: xor    eax,eax
    0x271af13: pop    rbx
    0x271af14: pop    r14
    0x271af16: pop    rbp
    0x271af17: ret
    */
    throw "TODO: reconstruct 0x271ae80";
}
// XP2 pending 0x271af20
std::__1::string GameCore::Cache::City::Instance::GetYieldToolTip(uint eYieldType) const {
    /* XP2 assembly
    0x271af20: push   rbp
    0x271af21: push   r14
    0x271af23: push   rbx
    0x271af24: mov    ebp,edx
    0x271af26: mov    r14,rsi
    0x271af29: mov    rbx,rdi
    0x271af2c: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x271af31: mov    rdi,rax
    0x271af34: mov    esi,ebp
    0x271af36: call   1ecb780 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::Find(unsigned int) const@plt>
    0x271af3b: test   rax,rax
    0x271af3e: je     271af7f
    0x271af40: mov    rdi,rax
    0x271af43: call   1f86650 <GameCore::Definition::Yield::GetCollectionIndex() const@plt>
    0x271af48: mov    eax,eax
    0x271af4a: mov    rcx,QWORD PTR [r14+0x40]
    0x271af4e: sub    rcx,QWORD PTR [r14+0x38]
    0x271af52: sar    rcx,0x5
    0x271af56: movabs rdx,0xaaaaaaaaaaaaaaab
    0x271af60: imul   rdx,rcx
    0x271af64: cmp    rdx,rax
    0x271af67: jbe    271af7f
    0x271af69: lea    rsi,[rax+rax*2]
    0x271af6d: shl    rsi,0x5
    0x271af71: add    rsi,QWORD PTR [r14+0x38]
    0x271af75: mov    rdi,rbx
    0x271af78: call   1f16a20 <GameAttribute::GenerateToolTip() const@plt>
    0x271af7d: jmp    271af8d
    0x271af7f: xorps  xmm0,xmm0
    0x271af82: movups XMMWORD PTR [rbx],xmm0
    0x271af85: mov    QWORD PTR [rbx+0x10],0x0
    0x271af8d: mov    rax,rbx
    0x271af90: pop    rbx
    0x271af91: pop    r14
    0x271af93: pop    rbp
    0x271af94: ret
    */
    throw "TODO: reconstruct 0x271af20";
}
// XP2 pending 0x271afa0
std::__1::string GameCore::Cache::City::Instance::GetAmenityAdvice() const {
    /* XP2 assembly
    0x271afa0: push   r14
    0x271afa2: push   rbx
    0x271afa3: push   rax
    0x271afa4: mov    rbx,rdi
    0x271afa7: mov    r14,rsp
    0x271afaa: mov    rdi,r14
    0x271afad: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x271afb2: mov    rdi,r14
    0x271afb5: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x271afba: test   rax,rax
    0x271afbd: je     271afcc
    0x271afbf: mov    rdi,rbx
    0x271afc2: mov    rsi,rax
    0x271afc5: call   1efbc90 <GameCore::City::Advisor::GetAmenityAdvice(GameCore::City::Instance const*)@plt>
    0x271afca: jmp    271aff7
    0x271afcc: xorps  xmm0,xmm0
    0x271afcf: movups XMMWORD PTR [rbx],xmm0
    0x271afd2: mov    QWORD PTR [rbx+0x10],0x0
    0x271afda: lea    r14,[rip+0x6e1d71]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x271afe1: mov    rdi,r14
    0x271afe4: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x271afe9: mov    rdi,rbx
    0x271afec: mov    rsi,r14
    0x271afef: mov    rdx,rax
    0x271aff2: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x271aff7: mov    rax,rbx
    0x271affa: add    rsp,0x8
    0x271affe: pop    rbx
    0x271afff: pop    r14
    0x271b001: ret
    */
    throw "TODO: reconstruct 0x271afa0";
}
// XP2 pending 0x271b010
std::__1::string GameCore::Cache::City::Instance::GetHousingAdvice() const {
    /* XP2 assembly
    0x271b010: push   r14
    0x271b012: push   rbx
    0x271b013: push   rax
    0x271b014: mov    rbx,rdi
    0x271b017: mov    r14,rsp
    0x271b01a: mov    rdi,r14
    0x271b01d: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x271b022: mov    rdi,r14
    0x271b025: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x271b02a: test   rax,rax
    0x271b02d: je     271b03c
    0x271b02f: mov    rdi,rbx
    0x271b032: mov    rsi,rax
    0x271b035: call   1ee3a40 <GameCore::City::Advisor::GetHousingAdvice(GameCore::City::Instance const*)@plt>
    0x271b03a: jmp    271b067
    0x271b03c: xorps  xmm0,xmm0
    0x271b03f: movups XMMWORD PTR [rbx],xmm0
    0x271b042: mov    QWORD PTR [rbx+0x10],0x0
    0x271b04a: lea    r14,[rip+0x6e1d01]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x271b051: mov    rdi,r14
    0x271b054: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x271b059: mov    rdi,rbx
    0x271b05c: mov    rsi,r14
    0x271b05f: mov    rdx,rax
    0x271b062: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x271b067: mov    rax,rbx
    0x271b06a: add    rsp,0x8
    0x271b06e: pop    rbx
    0x271b06f: pop    r14
    0x271b071: ret
    */
    throw "TODO: reconstruct 0x271b010";
}
// XP2 pending 0x271b080
std::__1::string GameCore::Cache::City::Instance::GetLoyaltyAdvice() const {
    /* XP2 assembly
    0x271b080: push   r14
    0x271b082: push   rbx
    0x271b083: push   rax
    0x271b084: mov    rbx,rdi
    0x271b087: mov    r14,rsp
    0x271b08a: mov    rdi,r14
    0x271b08d: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x271b092: mov    rdi,r14
    0x271b095: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x271b09a: test   rax,rax
    0x271b09d: je     271b0ac
    0x271b09f: mov    rdi,rbx
    0x271b0a2: mov    rsi,rax
    0x271b0a5: call   1e1df60 <GameCore::City::Advisor::GetLoyaltyAdvice(GameCore::City::Instance const*)@plt>
    0x271b0aa: jmp    271b0d7
    0x271b0ac: xorps  xmm0,xmm0
    0x271b0af: movups XMMWORD PTR [rbx],xmm0
    0x271b0b2: mov    QWORD PTR [rbx+0x10],0x0
    0x271b0ba: lea    r14,[rip+0x6e1c91]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x271b0c1: mov    rdi,r14
    0x271b0c4: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x271b0c9: mov    rdi,rbx
    0x271b0cc: mov    rsi,r14
    0x271b0cf: mov    rdx,rax
    0x271b0d2: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x271b0d7: mov    rax,rbx
    0x271b0da: add    rsp,0x8
    0x271b0de: pop    rbx
    0x271b0df: pop    r14
    0x271b0e1: ret
    */
    throw "TODO: reconstruct 0x271b080";
}
// XP2 pending 0x271b0f0
std::__1::string GameCore::Cache::City::Instance::GetPowerAdvice() const {
    /* XP2 assembly
    0x271b0f0: push   r14
    0x271b0f2: push   rbx
    0x271b0f3: push   rax
    0x271b0f4: mov    rbx,rdi
    0x271b0f7: mov    r14,rsp
    0x271b0fa: mov    rdi,r14
    0x271b0fd: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x271b102: mov    rdi,r14
    0x271b105: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x271b10a: test   rax,rax
    0x271b10d: je     271b11c
    0x271b10f: mov    rdi,rbx
    0x271b112: mov    rsi,rax
    0x271b115: call   1e67af0 <GameCore::City::Advisor::GetPowerAdvice(GameCore::City::Instance const*)@plt>
    0x271b11a: jmp    271b147
    0x271b11c: xorps  xmm0,xmm0
    0x271b11f: movups XMMWORD PTR [rbx],xmm0
    0x271b122: mov    QWORD PTR [rbx+0x10],0x0
    0x271b12a: lea    r14,[rip+0x6e1c21]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x271b131: mov    rdi,r14
    0x271b134: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x271b139: mov    rdi,rbx
    0x271b13c: mov    rsi,r14
    0x271b13f: mov    rdx,rax
    0x271b142: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x271b147: mov    rax,rbx
    0x271b14a: add    rsp,0x8
    0x271b14e: pop    rbx
    0x271b14f: pop    r14
    0x271b151: ret
    */
    throw "TODO: reconstruct 0x271b0f0";
}
// XP2 pending 0x2772170
GameCore::Cache::City::Buildings & GameCore::Cache::City::Instance::EditBuildings() {
    /* XP2 assembly
    0x2772170: lea    rax,[rdi+0x98]
    0x2772177: ret
    */
    throw "TODO: reconstruct 0x2772170";
}
// XP2 pending 0x27526f0
const GameCore::Cache::City::Buildings & GameCore::Cache::City::Instance::GetBuildings() const {
    /* XP2 assembly
    0x27526f0: lea    rax,[rdi+0x98]
    0x27526f7: ret
    */
    throw "TODO: reconstruct 0x27526f0";
}
// XP2 pending 0x27723f0
GameCore::Cache::City::BuildQueue & GameCore::Cache::City::Instance::EditBuildQueue() {
    /* XP2 assembly
    0x27723f0: lea    rax,[rdi+0xd8]
    0x27723f7: ret
    */
    throw "TODO: reconstruct 0x27723f0";
}
// XP2 pending 0x28178a0
const GameCore::Cache::City::BuildQueue & GameCore::Cache::City::Instance::GetBuildQueue() const {
    /* XP2 assembly
    0x28178a0: lea    rax,[rdi+0xd8]
    0x28178a7: ret
    */
    throw "TODO: reconstruct 0x28178a0";
}
// XP2 pending 0x2772670
GameCore::Cache::City::Citizens & GameCore::Cache::City::Instance::EditCitizens() {
    /* XP2 assembly
    0x2772670: lea    rax,[rdi+0x448]
    0x2772677: ret
    */
    throw "TODO: reconstruct 0x2772670";
}
// XP2 pending 0x2c7a4f0
const GameCore::Cache::City::Citizens & GameCore::Cache::City::Instance::GetCitizens() const {
    /* XP2 assembly
    0x2c7a4f0: lea    rax,[rdi+0x448]
    0x2c7a4f7: ret
    */
    throw "TODO: reconstruct 0x2c7a4f0";
}
// XP2 pending 0x27265b0
GameCore::Cache::City::Districts & GameCore::Cache::City::Instance::EditDistricts() {
    /* XP2 assembly
    0x27265b0: lea    rax,[rdi+0x4b0]
    0x27265b7: ret
    */
    throw "TODO: reconstruct 0x27265b0";
}
// XP2 pending 0x277ebd0
const GameCore::Cache::City::Districts & GameCore::Cache::City::Instance::GetDistricts() const {
    /* XP2 assembly
    0x277ebd0: lea    rax,[rdi+0x4b0]
    0x277ebd7: ret
    */
    throw "TODO: reconstruct 0x277ebd0";
}
// XP2 pending 0x2772de0
GameCore::Cache::City::Growth & GameCore::Cache::City::Instance::EditGrowth() {
    /* XP2 assembly
    0x2772de0: lea    rax,[rdi+0x4d8]
    0x2772de7: ret
    */
    throw "TODO: reconstruct 0x2772de0";
}
// XP2 pending 0x2c7a500
const GameCore::Cache::City::Growth & GameCore::Cache::City::Instance::GetGrowth() const {
    /* XP2 assembly
    0x2c7a500: lea    rax,[rdi+0x4d8]
    0x2c7a507: ret
    */
    throw "TODO: reconstruct 0x2c7a500";
}
// XP2 pending 0x2773060
GameCore::Cache::City::Culture & GameCore::Cache::City::Instance::EditCulture() {
    /* XP2 assembly
    0x2773060: lea    rax,[rdi+0x580]
    0x2773067: ret
    */
    throw "TODO: reconstruct 0x2773060";
}
// XP2 pending 0x2c7a510
const GameCore::Cache::City::Culture & GameCore::Cache::City::Instance::GetCulture() const {
    /* XP2 assembly
    0x2c7a510: lea    rax,[rdi+0x580]
    0x2c7a517: ret
    */
    throw "TODO: reconstruct 0x2c7a510";
}
// XP2 pending 0x2772b60
GameCore::Cache::City::Gold & GameCore::Cache::City::Instance::EditGold() {
    /* XP2 assembly
    0x2772b60: lea    rax,[rdi+0x5a0]
    0x2772b67: ret
    */
    throw "TODO: reconstruct 0x2772b60";
}
// XP2 pending 0x2c7a520
const GameCore::Cache::City::Gold & GameCore::Cache::City::Instance::GetGold() const {
    /* XP2 assembly
    0x2c7a520: lea    rax,[rdi+0x5a0]
    0x2c7a527: ret
    */
    throw "TODO: reconstruct 0x2c7a520";
}
// XP2 pending 0x27732e0
GameCore::Cache::City::Religion & GameCore::Cache::City::Instance::EditReligion() {
    /* XP2 assembly
    0x27732e0: lea    rax,[rdi+0x5b0]
    0x27732e7: ret
    */
    throw "TODO: reconstruct 0x27732e0";
}
// XP2 pending 0x2c7a530
const GameCore::Cache::City::Religion & GameCore::Cache::City::Instance::GetReligion() const {
    /* XP2 assembly
    0x2c7a530: lea    rax,[rdi+0x5b0]
    0x2c7a537: ret
    */
    throw "TODO: reconstruct 0x2c7a530";
}
// XP2 pending 0x2773560
GameCore::Cache::City::Trade & GameCore::Cache::City::Instance::EditTrade() {
    /* XP2 assembly
    0x2773560: lea    rax,[rdi+0x610]
    0x2773567: ret
    */
    throw "TODO: reconstruct 0x2773560";
}
// XP2 pending 0x280ddc0
GameCore::Cache::City::CulturalIdentity & GameCore::Cache::City::Instance::EditCulturalIdentity() {
    /* XP2 assembly
    0x280ddc0: lea    rax,[rdi+0x6d8]
    0x280ddc7: ret
    */
    throw "TODO: reconstruct 0x280ddc0";
}
// XP2 pending 0x280fac0
GameCore::Cache::City::Power & GameCore::Cache::City::Instance::EditPower() {
    /* XP2 assembly
    0x280fac0: lea    rax,[rdi+0x7c0]
    0x280fac7: ret
    */
    throw "TODO: reconstruct 0x280fac0";
}
// XP2 pending 0x2c7a540
const GameCore::Cache::City::Power & GameCore::Cache::City::Instance::GetPower() {
    /* XP2 assembly
    0x2c7a540: lea    rax,[rdi+0x7c0]
    0x2c7a547: ret
    */
    throw "TODO: reconstruct 0x2c7a540";
}
// XP2 pending 0x27737e0
GameCore::Cache::AI::CityBuild & GameCore::Cache::City::Instance::EditCityAi() {
    /* XP2 assembly
    0x27737e0: lea    rax,[rdi+0x858]
    0x27737e7: ret
    */
    throw "TODO: reconstruct 0x27737e0";
}
// XP2 pending 0x2773800
const Data::TypedVariantMap & GameCore::Cache::City::Instance::GetProperties() const {
    /* XP2 assembly
    0x2773800: lea    rax,[rdi+0x910]
    0x2773807: ret
    */
    throw "TODO: reconstruct 0x2773800";
}
// XP2 pending 0x271a7c0
void GameCore::Cache::City::Instance::Fill(const GameCore::City::Instance * pkCity, GameCore::Cache::City::Instance::Values & kValues) {
    /* XP2 assembly
    0x271a7c0: push   r14
    0x271a7c2: push   rbx
    0x271a7c3: push   rax
    0x271a7c4: mov    rbx,rsi
    0x271a7c7: mov    r14,rdi
    0x271a7ca: call   1e6e6a0 <GameCore::Cache::City::Instance::Fill(GameCore::City::Instance const*, GameCore::City::Reflection::Constants1*)@plt>
    0x271a7cf: lea    rsi,[rbx+0x18]
    0x271a7d3: xor    edx,edx
    0x271a7d5: mov    rdi,r14
    0x271a7d8: call   1e73850 <GameCore::Cache::City::Instance::Fill(GameCore::City::Instance const*, GameCore::City::Reflection::Variants1*, bool)@plt>
    0x271a7dd: lea    rsi,[rbx+0x38]
    0x271a7e1: mov    rdi,r14
    0x271a7e4: call   1f1f0c0 <GameCore::City::Instance::GetCityYields(std::__1::vector<GameAttribute, std::__1::allocator<GameAttribute> >&) const@plt>
    0x271a7e9: lea    rsi,[rbx+0x50]
    0x271a7ed: mov    rdi,r14
    0x271a7f0: call   1fae570 <GameCore::City::Instance::GetCityBuildingYields(std::__1::vector<GameCore::City::Instance::BuildingYields, std::__1::allocator<GameCore::City::Instance::BuildingYields> >&) const@plt>
    0x271a7f5: mov    rsi,rbx
    0x271a7f8: sub    rsi,0xffffffffffffff80
    0x271a7fc: mov    edx,0x1
    0x271a801: mov    rdi,r14
    0x271a804: call   1ee0690 <GameCore::City::Instance::GetCityBuildingPotentialYields(std::__1::vector<GameCore::City::Instance::BuildingYields, std::__1::allocator<GameCore::City::Instance::BuildingYields> >&, bool) const@plt>
    0x271a809: add    rbx,0x68
    0x271a80d: xor    edx,edx
    0x271a80f: mov    rdi,r14
    0x271a812: mov    rsi,rbx
    0x271a815: add    rsp,0x8
    0x271a819: pop    rbx
    0x271a81a: pop    r14
    0x271a81c: jmp    1ee0690 <GameCore::City::Instance::GetCityBuildingPotentialYields(std::__1::vector<GameCore::City::Instance::BuildingYields, std::__1::allocator<GameCore::City::Instance::BuildingYields> >&, bool) const@plt>
    */
    throw "TODO: reconstruct 0x271a7c0";
}
// XP2 pending 0x271abb0
void GameCore::Cache::City::Instance::Fill(const GameCore::City::Instance * pkCity, GameCore::City::Reflection::Constants1 * pkData) {
    /* XP2 assembly
    0x271abb0: mov    eax,DWORD PTR [rdi+0xb0]
    0x271abb6: mov    DWORD PTR [rsi],eax
    0x271abb8: mov    rax,QWORD PTR [rdi+0xc8]
    0x271abbf: mov    QWORD PTR [rsi+0x4],rax
    0x271abc3: mov    eax,DWORD PTR [rdi+0xf8]
    0x271abc9: mov    DWORD PTR [rsi+0xc],eax
    0x271abcc: mov    al,BYTE PTR [rdi+0x2a0]
    0x271abd2: mov    BYTE PTR [rsi+0x10],al
    0x271abd5: ret
    */
    throw "TODO: reconstruct 0x271abb0";
}
// XP2 pending 0x271abe0
void GameCore::Cache::City::Instance::Fill(const GameCore::City::Instance * pkCity, GameCore::City::Reflection::Variants1 * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x271abe0: push   r14
    0x271abe2: push   rbx
    0x271abe3: push   rax
    0x271abe4: mov    r14,rsi
    0x271abe7: mov    rbx,rdi
    0x271abea: mov    eax,DWORD PTR [rbx+0x270]
    0x271abf0: mov    DWORD PTR [r14+0x8],eax
    0x271abf4: mov    eax,DWORD PTR [rbx+0xe0]
    0x271abfa: mov    DWORD PTR [r14],eax
    0x271abfd: mov    eax,DWORD PTR [rbx+0x228]
    0x271ac03: mov    DWORD PTR [r14+0x4],eax
    0x271ac07: lea    rsi,[rbx+0x8a8]
    0x271ac0e: lea    rdi,[r14+0x10]
    0x271ac12: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x271ac17: mov    al,BYTE PTR [rbx+0x288]
    0x271ac1d: mov    BYTE PTR [r14+0x18],al
    0x271ac21: mov    al,BYTE PTR [rbx+0x210]
    0x271ac27: mov    BYTE PTR [r14+0x19],al
    0x271ac2b: mov    al,BYTE PTR [rbx+0x2b8]
    0x271ac31: mov    BYTE PTR [r14+0x1a],al
    0x271ac35: xor    esi,esi
    0x271ac37: mov    rdi,rbx
    0x271ac3a: call   1e0fb90 <GameCore::City::Instance::IsOccupied(bool) const@plt>
    0x271ac3f: mov    BYTE PTR [r14+0x1b],al
    0x271ac43: add    rsp,0x8
    0x271ac47: pop    rbx
    0x271ac48: pop    r14
    0x271ac4a: ret
    */
    throw "TODO: reconstruct 0x271abe0";
}
// XP2 pending 0x271aa30
void GameCore::Cache::City::Instance::Check(const GameCore::City::Instance * pkCity, const GameCore::Cache::City::Instance::Values & kValues) {
    /* XP2 assembly
    0x271aa30: push   r14
    0x271aa32: push   rbx
    0x271aa33: sub    rsp,0x98
    0x271aa3a: mov    rbx,rdi
    0x271aa3d: mov    r14,rsp
    0x271aa40: mov    rdi,r14
    0x271aa43: call   1e7d090 <GameCore::Cache::City::Instance::Values::Values()@plt>
    0x271aa48: mov    rdi,rbx
    0x271aa4b: mov    rsi,r14
    0x271aa4e: call   1f31c10 <GameCore::Cache::City::Instance::Fill(GameCore::City::Instance const*, GameCore::Cache::City::Instance::Values&)@plt>
    0x271aa53: mov    rdi,rsp
    0x271aa56: call   1f07560 <GameCore::Cache::City::Instance::Values::~Values()@plt>
    0x271aa5b: add    rsp,0x98
    0x271aa62: pop    rbx
    0x271aa63: pop    r14
    0x271aa65: ret
    0x271aa66: mov    rbx,rax
    0x271aa69: mov    rdi,rsp
    0x271aa6c: call   1f07560 <GameCore::Cache::City::Instance::Values::~Values()@plt>
    0x271aa71: mov    rdi,rbx
    0x271aa74: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x271aa30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::Instance::Values
// XP2 pending 0x2718010
GameCore::Cache::City::Instance::Values::Values() {
    /* XP2 assembly
    0x2718010: push   rbx
    0x2718011: mov    rbx,rdi
    0x2718014: call   1f94170 <GameCore::City::Reflection::Constants1::Constants1()@plt>
    0x2718019: lea    rdi,[rbx+0x18]
    0x271801d: call   1f974d0 <GameCore::City::Reflection::Variants1::Variants1()@plt>
    0x2718022: xorps  xmm0,xmm0
    0x2718025: movups XMMWORD PTR [rbx+0x88],xmm0
    0x271802c: movups XMMWORD PTR [rbx+0x78],xmm0
    0x2718030: movups XMMWORD PTR [rbx+0x68],xmm0
    0x2718034: movups XMMWORD PTR [rbx+0x58],xmm0
    0x2718038: movups XMMWORD PTR [rbx+0x48],xmm0
    0x271803c: movups XMMWORD PTR [rbx+0x38],xmm0
    0x2718040: pop    rbx
    0x2718041: ret
    */
    throw "TODO: reconstruct 0x2718010";
}
// XP2 pending 0x2718640
GameCore::Cache::City::Instance::Values::~Values() {
    /* XP2 assembly
    0x2718640: push   rbx
    0x2718641: mov    rbx,rdi
    0x2718644: sub    rdi,0xffffffffffffff80
    0x2718648: call   1f1d8b0 <std::__1::__vector_base<GameCore::City::Instance::BuildingYields, std::__1::allocator<GameCore::City::Instance::BuildingYields> >::~__vector_base()@plt>
    0x271864d: lea    rdi,[rbx+0x68]
    0x2718651: call   1f1d8b0 <std::__1::__vector_base<GameCore::City::Instance::BuildingYields, std::__1::allocator<GameCore::City::Instance::BuildingYields> >::~__vector_base()@plt>
    0x2718656: lea    rdi,[rbx+0x50]
    0x271865a: call   1f1d8b0 <std::__1::__vector_base<GameCore::City::Instance::BuildingYields, std::__1::allocator<GameCore::City::Instance::BuildingYields> >::~__vector_base()@plt>
    0x271865f: lea    rdi,[rbx+0x38]
    0x2718663: call   1e518a0 <std::__1::__vector_base<GameAttribute, std::__1::allocator<GameAttribute> >::~__vector_base()@plt>
    0x2718668: add    rbx,0x18
    0x271866c: mov    rdi,rbx
    0x271866f: pop    rbx
    0x2718670: jmp    1f13690 <GameCore::City::Reflection::Variants1::~Variants1()@plt>
    */
    throw "TODO: reconstruct 0x2718640";
}
// XP2 pending 0x271b2a0
GameCore::Cache::City::Instance::Values & GameCore::Cache::City::Instance::Values::operator=(const GameCore::Cache::City::Instance::Values &) {
    /* XP2 assembly
    0x271b2a0: push   r14
    0x271b2a2: push   rbx
    0x271b2a3: push   rax
    0x271b2a4: mov    rbx,rsi
    0x271b2a7: mov    r14,rdi
    0x271b2aa: mov    al,BYTE PTR [rbx+0x10]
    0x271b2ad: mov    BYTE PTR [r14+0x10],al
    0x271b2b1: movups xmm0,XMMWORD PTR [rbx]
    0x271b2b4: movups XMMWORD PTR [r14],xmm0
    0x271b2b8: lea    rdi,[r14+0x18]
    0x271b2bc: lea    rsi,[rbx+0x18]
    0x271b2c0: call   1ec40b0 <GameCore::City::Reflection::Variants1::operator=(GameCore::City::Reflection::Variants1 const&)@plt>
    0x271b2c5: cmp    r14,rbx
    0x271b2c8: je     271b2db
    0x271b2ca: lea    rdi,[r14+0x38]
    0x271b2ce: mov    rsi,QWORD PTR [rbx+0x38]
    0x271b2d2: mov    rdx,QWORD PTR [rbx+0x40]
    0x271b2d6: call   1f260e0 <std::__1::enable_if<__is_forward_iterator<GameAttribute*>::value&&is_constructible<GameAttribute, std::__1::iterator_traits<GameAttribute*>::reference>::value, void>::type std::__1::vector<GameAttribute, std::__1::allocator<GameAttribute> >::assign<GameAttribute*>(GameAttribute*, GameAttribute*)@plt>
    0x271b2db: cmp    r14,rbx
    0x271b2de: je     271b2f1
    0x271b2e0: lea    rdi,[r14+0x50]
    0x271b2e4: mov    rsi,QWORD PTR [rbx+0x50]
    0x271b2e8: mov    rdx,QWORD PTR [rbx+0x58]
    0x271b2ec: call   1e8a1b0 <std::__1::enable_if<__is_forward_iterator<GameCore::City::Instance::BuildingYields*>::value&&is_constructible<GameCore::City::Instance::BuildingYields, std::__1::iterator_traits<GameCore::City::Instance::BuildingYields*>::reference>::value, void>::type std::__1::vector<GameCore::City::Instance::BuildingYields, std::__1::allocator<GameCore::City::Instance::BuildingYields> >::assign<GameCore::City::Instance::BuildingYields*>(GameCore::City::Instance::BuildingYields*, GameCore::City::Instance::BuildingYields*)@plt>
    0x271b2f1: cmp    r14,rbx
    0x271b2f4: je     271b307
    0x271b2f6: lea    rdi,[r14+0x68]
    0x271b2fa: mov    rsi,QWORD PTR [rbx+0x68]
    0x271b2fe: mov    rdx,QWORD PTR [rbx+0x70]
    0x271b302: call   1e8a1b0 <std::__1::enable_if<__is_forward_iterator<GameCore::City::Instance::BuildingYields*>::value&&is_constructible<GameCore::City::Instance::BuildingYields, std::__1::iterator_traits<GameCore::City::Instance::BuildingYields*>::reference>::value, void>::type std::__1::vector<GameCore::City::Instance::BuildingYields, std::__1::allocator<GameCore::City::Instance::BuildingYields> >::assign<GameCore::City::Instance::BuildingYields*>(GameCore::City::Instance::BuildingYields*, GameCore::City::Instance::BuildingYields*)@plt>
    0x271b307: cmp    r14,rbx
    0x271b30a: je     271b326
    0x271b30c: mov    rdi,r14
    0x271b30f: sub    rdi,0xffffffffffffff80
    0x271b313: mov    rsi,QWORD PTR [rbx+0x80]
    0x271b31a: mov    rdx,QWORD PTR [rbx+0x88]
    0x271b321: call   1e8a1b0 <std::__1::enable_if<__is_forward_iterator<GameCore::City::Instance::BuildingYields*>::value&&is_constructible<GameCore::City::Instance::BuildingYields, std::__1::iterator_traits<GameCore::City::Instance::BuildingYields*>::reference>::value, void>::type std::__1::vector<GameCore::City::Instance::BuildingYields, std::__1::allocator<GameCore::City::Instance::BuildingYields> >::assign<GameCore::City::Instance::BuildingYields*>(GameCore::City::Instance::BuildingYields*, GameCore::City::Instance::BuildingYields*)@plt>
    0x271b326: mov    rax,r14
    0x271b329: add    rsp,0x8
    0x271b32d: pop    rbx
    0x271b32e: pop    r14
    0x271b330: ret
    */
    throw "TODO: reconstruct 0x271b2a0";
}
#endif // XP2 scaffold
