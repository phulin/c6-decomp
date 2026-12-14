
#if 0 // XP2 scaffold
// GameCore::Exports::PlayerCulture
// XP2 pending 0x2c8e200
GameCore::Exports::PlayerCulture::PlayerCulture(GameCore::Player::Culture * pkCulture) {
    /* XP2 assembly
    0x2c8e200: push   r14
    0x2c8e202: push   rbx
    0x2c8e203: push   rax
    0x2c8e204: mov    r14,rsi
    0x2c8e207: mov    rbx,rdi
    0x2c8e20a: call   1f76c40 <GameCore::Interfaces::IPlayerCulture1::IPlayerCulture1()@plt>
    0x2c8e20f: mov    rax,QWORD PTR [rip+0xe7d9da]        # 3b0bbf0 <vtable for GameCore::Exports::PlayerCulture+0x1ccd0>
    0x2c8e216: add    rax,0x10
    0x2c8e21a: mov    QWORD PTR [rbx],rax
    0x2c8e21d: mov    QWORD PTR [rbx+0x8],r14
    0x2c8e221: mov    QWORD PTR [rbx+0x10],0x0
    0x2c8e229: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8e230: add    rsp,0x8
    0x2c8e234: pop    rbx
    0x2c8e235: pop    r14
    0x2c8e237: ret
    */
    throw "TODO: reconstruct 0x2c8e200";
}
// XP2 pending 0x2c8e240
GameCore::Exports::PlayerCulture::PlayerCulture(const GameCore::Cache::Player::Culture * pkCulture) {
    /* XP2 assembly
    0x2c8e240: push   r14
    0x2c8e242: push   rbx
    0x2c8e243: push   rax
    0x2c8e244: mov    r14,rsi
    0x2c8e247: mov    rbx,rdi
    0x2c8e24a: call   1f76c40 <GameCore::Interfaces::IPlayerCulture1::IPlayerCulture1()@plt>
    0x2c8e24f: mov    rax,QWORD PTR [rip+0xe7d99a]        # 3b0bbf0 <vtable for GameCore::Exports::PlayerCulture+0x1ccd0>
    0x2c8e256: add    rax,0x10
    0x2c8e25a: mov    QWORD PTR [rbx],rax
    0x2c8e25d: mov    QWORD PTR [rbx+0x8],0x0
    0x2c8e265: mov    QWORD PTR [rbx+0x10],r14
    0x2c8e269: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8e270: add    rsp,0x8
    0x2c8e274: pop    rbx
    0x2c8e275: pop    r14
    0x2c8e277: ret
    */
    throw "TODO: reconstruct 0x2c8e240";
}
// XP2 pending 0x2c8e280
GameCore::Exports::PlayerCulture::~PlayerCulture() {
    /* XP2 assembly
    0x2c8e280: ret
    */
    throw "TODO: reconstruct 0x2c8e280";
}
// XP2 pending 0x2c8e290
void * GameCore::Exports::PlayerCulture::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c8e290: push   r15
    0x2c8e292: push   r14
    0x2c8e294: push   rbx
    0x2c8e295: mov    r15,rdx
    0x2c8e298: mov    rbx,rsi
    0x2c8e29b: mov    r14,rdi
    0x2c8e29e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c8e2a3: mov    rcx,rdx
    0x2c8e2a6: mov    rdi,rbx
    0x2c8e2a9: mov    rsi,r15
    0x2c8e2ac: mov    rdx,rax
    0x2c8e2af: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8e2b4: test   al,al
    0x2c8e2b6: jne    2c8e2d2
    0x2c8e2b8: call   1f3c780 <GameCore::Interfaces::IPlayerCulture1::GetInterfaceId()@plt>
    0x2c8e2bd: mov    rcx,rdx
    0x2c8e2c0: mov    rdi,rbx
    0x2c8e2c3: mov    rsi,r15
    0x2c8e2c6: mov    rdx,rax
    0x2c8e2c9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8e2ce: test   al,al
    0x2c8e2d0: je     2c8e2dc
    0x2c8e2d2: mov    rdi,r14
    0x2c8e2d5: call   1ea1010 <GameCore::Exports::PlayerCulture::IncrementReference()@plt>
    0x2c8e2da: jmp    2c8e2df
    0x2c8e2dc: xor    r14d,r14d
    0x2c8e2df: mov    rax,r14
    0x2c8e2e2: pop    rbx
    0x2c8e2e3: pop    r14
    0x2c8e2e5: pop    r15
    0x2c8e2e7: ret
    */
    throw "TODO: reconstruct 0x2c8e290";
}
// XP2 pending 0x2c8e300
GameCore::FixedPoint GameCore::Exports::PlayerCulture::GetCultureYield() const {
    /* XP2 assembly
    0x2c8e300: push   rbx
    0x2c8e301: mov    rbx,rdi
    0x2c8e304: mov    rax,QWORD PTR [rsi+0x10]
    0x2c8e308: test   rax,rax
    0x2c8e30b: je     2c8e31a
    0x2c8e30d: mov    rdi,rbx
    0x2c8e310: mov    rsi,rax
    0x2c8e313: call   1fb8ba0 <GameCore::Cache::Player::Culture::GetCultureYield() const@plt>
    0x2c8e318: jmp    2c8e326
    0x2c8e31a: mov    rsi,QWORD PTR [rsi+0x8]
    0x2c8e31e: mov    rdi,rbx
    0x2c8e321: call   1fb9620 <GameCore::Player::Culture::GetCultureYield() const@plt>
    0x2c8e326: mov    rax,rbx
    0x2c8e329: pop    rbx
    0x2c8e32a: ret
    */
    throw "TODO: reconstruct 0x2c8e300";
}
// XP2 pending 0x2c8e330
GameCore::FixedPoint GameCore::Exports::PlayerCulture::GetLifetimeCulture() const {
    /* XP2 assembly
    0x2c8e330: push   rbx
    0x2c8e331: mov    rbx,rdi
    0x2c8e334: mov    rax,QWORD PTR [rsi+0x10]
    0x2c8e338: test   rax,rax
    0x2c8e33b: je     2c8e34a
    0x2c8e33d: mov    rdi,rbx
    0x2c8e340: mov    rsi,rax
    0x2c8e343: call   1fb8e48 <GameCore::Cache::Player::Culture::GetLifetimeCulture() const@plt>
    0x2c8e348: jmp    2c8e356
    0x2c8e34a: mov    rsi,QWORD PTR [rsi+0x8]
    0x2c8e34e: mov    rdi,rbx
    0x2c8e351: call   1e9f690 <GameCore::Player::Culture::GetLifetimeCulture() const@plt>
    0x2c8e356: mov    rax,rbx
    0x2c8e359: pop    rbx
    0x2c8e35a: ret
    */
    throw "TODO: reconstruct 0x2c8e330";
}
// XP2 pending 0x2c8e360
int GameCore::Exports::PlayerCulture::GetStaycationers() const {
    /* XP2 assembly
    0x2c8e360: mov    rax,QWORD PTR [rdi+0x10]
    0x2c8e364: test   rax,rax
    0x2c8e367: je     2c8e371
    0x2c8e369: mov    rdi,rax
    0x2c8e36c: jmp    1fb96f8 <GameCore::Cache::Player::Culture::GetStaycationers() const@plt>
    0x2c8e371: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8e375: jmp    1e03a10 <GameCore::Player::Culture::GetStaycationers() const@plt>
    */
    throw "TODO: reconstruct 0x2c8e360";
}
// XP2 pending 0x2c8e380
int GameCore::Exports::PlayerCulture::GetTouristsTo() const {
    /* XP2 assembly
    0x2c8e380: mov    rax,QWORD PTR [rdi+0x10]
    0x2c8e384: test   rax,rax
    0x2c8e387: je     2c8e391
    0x2c8e389: mov    rdi,rax
    0x2c8e38c: jmp    1fb93f0 <GameCore::Cache::Player::Culture::GetTouristsTo() const@plt>
    0x2c8e391: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8e395: jmp    1e893e0 <GameCore::Player::Culture::GetTouristsTo() const@plt>
    */
    throw "TODO: reconstruct 0x2c8e380";
}
// XP2 pending 0x2c8e3a0
int GameCore::Exports::PlayerCulture::GetCurrentGovernment() const {
    /* XP2 assembly
    0x2c8e3a0: mov    rax,QWORD PTR [rdi+0x10]
    0x2c8e3a4: test   rax,rax
    0x2c8e3a7: je     2c8e3b1
    0x2c8e3a9: mov    rdi,rax
    0x2c8e3ac: jmp    1fb8f78 <GameCore::Cache::Player::Culture::GetCurrentGovernment() const@plt>
    0x2c8e3b1: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8e3b5: jmp    1eac820 <GameCore::Player::Culture::GetCurrentGovernment() const@plt>
    */
    throw "TODO: reconstruct 0x2c8e3a0";
}
// XP2 pending 0x2c8e3c0
bool GameCore::Exports::PlayerCulture::IsInAnarchy() const {
    /* XP2 assembly
    0x2c8e3c0: mov    rax,QWORD PTR [rdi+0x10]
    0x2c8e3c4: test   rax,rax
    0x2c8e3c7: je     2c8e3d1
    0x2c8e3c9: mov    rdi,rax
    0x2c8e3cc: jmp    1fb96a0 <GameCore::Cache::Player::Culture::IsInAnarchy() const@plt>
    0x2c8e3d1: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8e3d5: jmp    1e2f390 <GameCore::Player::Culture::IsInAnarchy() const@plt>
    */
    throw "TODO: reconstruct 0x2c8e3c0";
}
// XP2 pending 0x2c8e3e0
bool GameCore::Exports::PlayerCulture::IsGovernmentUnlocked(GameCore::HashID governmentHash) const {
    /* XP2 assembly
    0x2c8e3e0: push   rbp
    0x2c8e3e1: push   r14
    0x2c8e3e3: push   rbx
    0x2c8e3e4: sub    rsp,0x10
    0x2c8e3e8: mov    rbx,rdi
    0x2c8e3eb: mov    DWORD PTR [rsp+0x8],esi
    0x2c8e3ef: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2c8e3f4: mov    rbp,rax
    0x2c8e3f7: lea    rdi,[rsp+0x8]
    0x2c8e3fc: call   1fb0730 <GameCore::HashID::operator unsigned int() const@plt>
    0x2c8e401: mov    rdi,rbp
    0x2c8e404: mov    esi,eax
    0x2c8e406: call   1eeb9f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::Find(unsigned int) const@plt>
    0x2c8e40b: test   rax,rax
    0x2c8e40e: je     2c8e476
    0x2c8e410: mov    rdi,rax
    0x2c8e413: call   1f527a0 <GameCore::Definition::Government::GetCollectionIndex() const@plt>
    0x2c8e418: mov    r14d,eax
    0x2c8e41b: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8e41f: test   rdi,rdi
    0x2c8e422: je     2c8e453
    0x2c8e424: mov    esi,r14d
    0x2c8e427: call   1e0d110 <GameCore::Cache::Player::Culture::DoesLockExist(GameCore::GovernmentTypes) const@plt>
    0x2c8e42c: mov    bpl,0x1
    0x2c8e42f: test   al,al
    0x2c8e431: je     2c8e478
    0x2c8e433: mov    rbx,QWORD PTR [rbx+0x10]
    0x2c8e437: mov    rdi,rsp
    0x2c8e43a: mov    esi,r14d
    0x2c8e43d: call   1eecf00 <GameCore::HashID::HashID(int)@plt>
    0x2c8e442: mov    esi,DWORD PTR [rsp]
    0x2c8e445: mov    rdi,rbx
    0x2c8e448: call   1fb20b0 <GameCore::Cache::Player::Culture::IsGovernmentUnlocked(GameCore::HashID) const@plt>
    0x2c8e44d: test   al,al
    0x2c8e44f: je     2c8e476
    0x2c8e451: jmp    2c8e478
    0x2c8e453: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8e457: mov    esi,r14d
    0x2c8e45a: call   1e996a0 <GameCore::Player::Culture::DoesLockExist(GameCore::GovernmentTypes) const@plt>
    0x2c8e45f: mov    bpl,0x1
    0x2c8e462: test   al,al
    0x2c8e464: je     2c8e478
    0x2c8e466: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8e46a: mov    esi,r14d
    0x2c8e46d: call   1fb9028 <GameCore::Player::Culture::IsGovernmentUnlocked(GameCore::GovernmentTypes) const@plt>
    0x2c8e472: test   al,al
    0x2c8e474: jne    2c8e478
    0x2c8e476: xor    ebp,ebp
    0x2c8e478: mov    eax,ebp
    0x2c8e47a: add    rsp,0x10
    0x2c8e47e: pop    rbx
    0x2c8e47f: pop    r14
    0x2c8e481: pop    rbp
    0x2c8e482: ret
    */
    throw "TODO: reconstruct 0x2c8e3e0";
}
// XP2 pending 0x2c8e490
int GameCore::Exports::PlayerCulture::GetAnarchyTurns(GameCore::GovernmentTypes eGovernment) const {
    /* XP2 assembly
    0x2c8e490: mov    rax,QWORD PTR [rdi+0x10]
    0x2c8e494: test   rax,rax
    0x2c8e497: je     2c8e4a1
    0x2c8e499: mov    rdi,rax
    0x2c8e49c: jmp    1fb8f48 <GameCore::Cache::Player::Culture::GetAnarchyTurns(GameCore::GovernmentTypes) const@plt>
    0x2c8e4a1: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8e4a5: jmp    1fb8c00 <GameCore::Player::Culture::GetAnarchyTurns(GameCore::GovernmentTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c8e490";
}
// XP2 pending 0x2c8e4b0
bool GameCore::Exports::PlayerCulture::CanChangeGovernment(GameCore::HashID governmentHash) const {
    /* XP2 assembly
    0x2c8e4b0: push   r14
    0x2c8e4b2: push   rbx
    0x2c8e4b3: sub    rsp,0x18
    0x2c8e4b7: mov    r14,rdi
    0x2c8e4ba: mov    DWORD PTR [rsp+0x10],esi
    0x2c8e4be: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2c8e4c3: mov    rbx,rax
    0x2c8e4c6: lea    rdi,[rsp+0x10]
    0x2c8e4cb: call   1fb0730 <GameCore::HashID::operator unsigned int() const@plt>
    0x2c8e4d0: mov    rdi,rbx
    0x2c8e4d3: mov    esi,eax
    0x2c8e4d5: call   1eeb9f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::Find(unsigned int) const@plt>
    0x2c8e4da: test   rax,rax
    0x2c8e4dd: je     2c8e50a
    0x2c8e4df: mov    rdi,rax
    0x2c8e4e2: call   1f527a0 <GameCore::Definition::Government::GetCollectionIndex() const@plt>
    0x2c8e4e7: mov    rbx,QWORD PTR [r14+0x10]
    0x2c8e4eb: test   rbx,rbx
    0x2c8e4ee: je     2c8e50e
    0x2c8e4f0: lea    rdi,[rsp+0x8]
    0x2c8e4f5: mov    esi,eax
    0x2c8e4f7: call   1eecf00 <GameCore::HashID::HashID(int)@plt>
    0x2c8e4fc: mov    esi,DWORD PTR [rsp+0x8]
    0x2c8e500: mov    rdi,rbx
    0x2c8e503: call   1f828f0 <GameCore::Cache::Player::Culture::CanChangeGovernment(GameCore::HashID) const@plt>
    0x2c8e508: jmp    2c8e519
    0x2c8e50a: xor    eax,eax
    0x2c8e50c: jmp    2c8e519
    0x2c8e50e: mov    rdi,QWORD PTR [r14+0x8]
    0x2c8e512: mov    esi,eax
    0x2c8e514: call   1fb4d60 <GameCore::Player::Culture::CanChangeGovernment(GameCore::GovernmentTypes) const@plt>
    0x2c8e519: add    rsp,0x18
    0x2c8e51d: pop    rbx
    0x2c8e51e: pop    r14
    0x2c8e520: ret
    */
    throw "TODO: reconstruct 0x2c8e4b0";
}
// XP2 pending 0x2c8e530
bool GameCore::Exports::PlayerCulture::RequestChangeGovernment(GameCore::HashID governmentHash) {
    /* XP2 assembly
    0x2c8e530: push   r14
    0x2c8e532: push   rbx
    0x2c8e533: sub    rsp,0x18
    0x2c8e537: mov    r14,rdi
    0x2c8e53a: mov    DWORD PTR [rsp+0x10],esi
    0x2c8e53e: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2c8e543: mov    rbx,rax
    0x2c8e546: lea    rdi,[rsp+0x10]
    0x2c8e54b: call   1fb0730 <GameCore::HashID::operator unsigned int() const@plt>
    0x2c8e550: mov    rdi,rbx
    0x2c8e553: mov    esi,eax
    0x2c8e555: call   1eeb9f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::Find(unsigned int) const@plt>
    0x2c8e55a: test   rax,rax
    0x2c8e55d: je     2c8e58a
    0x2c8e55f: mov    rdi,rax
    0x2c8e562: call   1f527a0 <GameCore::Definition::Government::GetCollectionIndex() const@plt>
    0x2c8e567: mov    rbx,QWORD PTR [r14+0x10]
    0x2c8e56b: test   rbx,rbx
    0x2c8e56e: je     2c8e58a
    0x2c8e570: lea    rdi,[rsp+0x8]
    0x2c8e575: mov    esi,eax
    0x2c8e577: call   1eecf00 <GameCore::HashID::HashID(int)@plt>
    0x2c8e57c: mov    esi,DWORD PTR [rsp+0x8]
    0x2c8e580: mov    rdi,rbx
    0x2c8e583: call   1e6dbe0 <GameCore::Cache::Player::Culture::RequestChangeGovernment(GameCore::HashID) const@plt>
    0x2c8e588: jmp    2c8e58c
    0x2c8e58a: xor    eax,eax
    0x2c8e58c: add    rsp,0x18
    0x2c8e590: pop    rbx
    0x2c8e591: pop    r14
    0x2c8e593: ret
    */
    throw "TODO: reconstruct 0x2c8e530";
}
// XP2 pending 0x2c8e5a0
int GameCore::Exports::PlayerCulture::GetNumPolicySlots() const {
    /* XP2 assembly
    0x2c8e5a0: mov    rax,QWORD PTR [rdi+0x10]
    0x2c8e5a4: test   rax,rax
    0x2c8e5a7: je     2c8e5b1
    0x2c8e5a9: mov    rdi,rax
    0x2c8e5ac: jmp    1fb9308 <GameCore::Cache::Player::Culture::GetNumPolicySlots() const@plt>
    0x2c8e5b1: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8e5b5: jmp    1fb89b0 <GameCore::Player::Culture::GetNumPolicySlots() const@plt>
    */
    throw "TODO: reconstruct 0x2c8e5a0";
}
// XP2 pending 0x2c8e5c0
int GameCore::Exports::PlayerCulture::GetNumPoliciesUnlocked() const {
    /* XP2 assembly
    0x2c8e5c0: mov    rax,QWORD PTR [rdi+0x10]
    0x2c8e5c4: test   rax,rax
    0x2c8e5c7: je     2c8e5d1
    0x2c8e5c9: mov    rdi,rax
    0x2c8e5cc: jmp    1fb9450 <GameCore::Cache::Player::Culture::GetNumPoliciesUnlocked() const@plt>
    0x2c8e5d1: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8e5d5: jmp    1eab650 <GameCore::Player::Culture::GetNumPoliciesUnlocked() const@plt>
    */
    throw "TODO: reconstruct 0x2c8e5c0";
}
// XP2 pending 0x2c8e5e0
int GameCore::Exports::PlayerCulture::GetSlotType(int iSlotIndex) const {
    /* XP2 assembly
    0x2c8e5e0: mov    rax,QWORD PTR [rdi+0x10]
    0x2c8e5e4: test   rax,rax
    0x2c8e5e7: je     2c8e5f1
    0x2c8e5e9: mov    rdi,rax
    0x2c8e5ec: jmp    1e58750 <GameCore::Cache::Player::Culture::GetSlotType(int) const@plt>
    0x2c8e5f1: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8e5f5: jmp    1ee84f0 <GameCore::Player::Culture::GetSlotType(int) const@plt>
    */
    throw "TODO: reconstruct 0x2c8e5e0";
}
// XP2 pending 0x2c8e600
int GameCore::Exports::PlayerCulture::GetSlotPolicy(int iSlotIndex) const {
    /* XP2 assembly
    0x2c8e600: mov    rax,QWORD PTR [rdi+0x10]
    0x2c8e604: test   rax,rax
    0x2c8e607: je     2c8e611
    0x2c8e609: mov    rdi,rax
    0x2c8e60c: jmp    1f112e0 <GameCore::Cache::Player::Culture::GetSlotPolicy(int) const@plt>
    0x2c8e611: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8e615: jmp    1fb8ab0 <GameCore::Player::Culture::GetSlotPolicy(int) const@plt>
    */
    throw "TODO: reconstruct 0x2c8e600";
}
// XP2 pending 0x2c8e620
bool GameCore::Exports::PlayerCulture::IsPolicyUnlocked(GameCore::HashID ePolicyHash) const {
    /* XP2 assembly
    0x2c8e620: push   rbp
    0x2c8e621: push   r14
    0x2c8e623: push   rbx
    0x2c8e624: sub    rsp,0x10
    0x2c8e628: mov    rbx,rdi
    0x2c8e62b: mov    DWORD PTR [rsp+0x8],esi
    0x2c8e62f: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2c8e634: mov    rbp,rax
    0x2c8e637: lea    rdi,[rsp+0x8]
    0x2c8e63c: call   1fb0730 <GameCore::HashID::operator unsigned int() const@plt>
    0x2c8e641: mov    rdi,rbp
    0x2c8e644: mov    esi,eax
    0x2c8e646: call   1eec9c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::Find(unsigned int) const@plt>
    0x2c8e64b: test   rax,rax
    0x2c8e64e: je     2c8e6b6
    0x2c8e650: mov    rdi,rax
    0x2c8e653: call   1ef2a50 <GameCore::Definition::Policy::GetCollectionIndex() const@plt>
    0x2c8e658: mov    r14d,eax
    0x2c8e65b: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8e65f: test   rdi,rdi
    0x2c8e662: je     2c8e693
    0x2c8e664: mov    esi,r14d
    0x2c8e667: call   1f6fa30 <GameCore::Cache::Player::Culture::DoesLockExist(GameCore::PolicyTypes) const@plt>
    0x2c8e66c: mov    bpl,0x1
    0x2c8e66f: test   al,al
    0x2c8e671: je     2c8e6b8
    0x2c8e673: mov    rbx,QWORD PTR [rbx+0x10]
    0x2c8e677: mov    rdi,rsp
    0x2c8e67a: mov    esi,r14d
    0x2c8e67d: call   1eecf00 <GameCore::HashID::HashID(int)@plt>
    0x2c8e682: mov    esi,DWORD PTR [rsp]
    0x2c8e685: mov    rdi,rbx
    0x2c8e688: call   1e6b2f0 <GameCore::Cache::Player::Culture::IsPolicyUnlocked(GameCore::HashID) const@plt>
    0x2c8e68d: test   al,al
    0x2c8e68f: je     2c8e6b6
    0x2c8e691: jmp    2c8e6b8
    0x2c8e693: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8e697: mov    esi,r14d
    0x2c8e69a: call   1e87a10 <GameCore::Player::Culture::DoesLockExist(GameCore::PolicyTypes) const@plt>
    0x2c8e69f: mov    bpl,0x1
    0x2c8e6a2: test   al,al
    0x2c8e6a4: je     2c8e6b8
    0x2c8e6a6: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8e6aa: mov    esi,r14d
    0x2c8e6ad: call   1fb9250 <GameCore::Player::Culture::IsPolicyUnlocked(GameCore::PolicyTypes) const@plt>
    0x2c8e6b2: test   al,al
    0x2c8e6b4: jne    2c8e6b8
    0x2c8e6b6: xor    ebp,ebp
    0x2c8e6b8: mov    eax,ebp
    0x2c8e6ba: add    rsp,0x10
    0x2c8e6be: pop    rbx
    0x2c8e6bf: pop    r14
    0x2c8e6c1: pop    rbp
    0x2c8e6c2: ret
    */
    throw "TODO: reconstruct 0x2c8e620";
}
// XP2 pending 0x2c8e6d0
bool GameCore::Exports::PlayerCulture::IsPolicyObsolete(GameCore::HashID ePolicyHash) const {
    /* XP2 assembly
    0x2c8e6d0: push   r14
    0x2c8e6d2: push   rbx
    0x2c8e6d3: push   rax
    0x2c8e6d4: mov    r14,rdi
    0x2c8e6d7: mov    DWORD PTR [rsp],esi
    0x2c8e6da: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2c8e6df: mov    rbx,rax
    0x2c8e6e2: mov    rdi,rsp
    0x2c8e6e5: call   1fb0730 <GameCore::HashID::operator unsigned int() const@plt>
    0x2c8e6ea: mov    rdi,rbx
    0x2c8e6ed: mov    esi,eax
    0x2c8e6ef: call   1eec9c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::Find(unsigned int) const@plt>
    0x2c8e6f4: test   rax,rax
    0x2c8e6f7: je     2c8e70e
    0x2c8e6f9: mov    rdi,rax
    0x2c8e6fc: call   1ef2a50 <GameCore::Definition::Policy::GetCollectionIndex() const@plt>
    0x2c8e701: mov    rdi,QWORD PTR [r14+0x8]
    0x2c8e705: mov    esi,eax
    0x2c8e707: call   1fb94d8 <GameCore::Player::Culture::IsPolicyObsolete(GameCore::PolicyTypes) const@plt>
    0x2c8e70c: jmp    2c8e710
    0x2c8e70e: xor    eax,eax
    0x2c8e710: add    rsp,0x8
    0x2c8e714: pop    rbx
    0x2c8e715: pop    r14
    0x2c8e717: ret
    */
    throw "TODO: reconstruct 0x2c8e6d0";
}
// XP2 pending 0x2c8e810
int GameCore::Exports::PlayerCulture::GetEnactPolicyCost(GameCore::HashID ePolicyHash) const {
    /* XP2 assembly
    0x2c8e810: push   r14
    0x2c8e812: push   rbx
    0x2c8e813: sub    rsp,0x18
    0x2c8e817: mov    r14,rdi
    0x2c8e81a: mov    DWORD PTR [rsp+0x10],esi
    0x2c8e81e: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2c8e823: mov    rbx,rax
    0x2c8e826: lea    rdi,[rsp+0x10]
    0x2c8e82b: call   1fb0730 <GameCore::HashID::operator unsigned int() const@plt>
    0x2c8e830: mov    rdi,rbx
    0x2c8e833: mov    esi,eax
    0x2c8e835: call   1eec9c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::Find(unsigned int) const@plt>
    0x2c8e83a: test   rax,rax
    0x2c8e83d: je     2c8e86a
    0x2c8e83f: mov    rbx,QWORD PTR [r14+0x10]
    0x2c8e843: test   rbx,rbx
    0x2c8e846: je     2c8e871
    0x2c8e848: mov    rdi,rax
    0x2c8e84b: call   1ef2a50 <GameCore::Definition::Policy::GetCollectionIndex() const@plt>
    0x2c8e850: lea    rdi,[rsp+0x8]
    0x2c8e855: mov    esi,eax
    0x2c8e857: call   1eecf00 <GameCore::HashID::HashID(int)@plt>
    0x2c8e85c: mov    esi,DWORD PTR [rsp+0x8]
    0x2c8e860: mov    rdi,rbx
    0x2c8e863: call   1f84ed0 <GameCore::Cache::Player::Culture::GetEnactPolicyCost(GameCore::HashID) const@plt>
    0x2c8e868: jmp    2c8e887
    0x2c8e86a: mov    eax,0xffffffff
    0x2c8e86f: jmp    2c8e887
    0x2c8e871: mov    rbx,QWORD PTR [r14+0x8]
    0x2c8e875: mov    rdi,rax
    0x2c8e878: call   1ef2a50 <GameCore::Definition::Policy::GetCollectionIndex() const@plt>
    0x2c8e87d: mov    rdi,rbx
    0x2c8e880: mov    esi,eax
    0x2c8e882: call   1eb1c30 <GameCore::Player::Culture::GetEnactPolicyCost(GameCore::PolicyTypes) const@plt>
    0x2c8e887: add    rsp,0x18
    0x2c8e88b: pop    rbx
    0x2c8e88c: pop    r14
    0x2c8e88e: ret
    */
    throw "TODO: reconstruct 0x2c8e810";
}
// XP2 pending 0x2c8e720
bool GameCore::Exports::PlayerCulture::CanSlotPolicy(GameCore::HashID ePolicyHash, int iSlotIndex) const {
    /* XP2 assembly
    0x2c8e720: push   rbp
    0x2c8e721: push   r14
    0x2c8e723: push   rbx
    0x2c8e724: sub    rsp,0x10
    0x2c8e728: mov    r14d,edx
    0x2c8e72b: mov    rbx,rdi
    0x2c8e72e: mov    DWORD PTR [rsp+0x8],esi
    0x2c8e732: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2c8e737: mov    rbp,rax
    0x2c8e73a: lea    rdi,[rsp+0x8]
    0x2c8e73f: call   1fb0730 <GameCore::HashID::operator unsigned int() const@plt>
    0x2c8e744: mov    rdi,rbp
    0x2c8e747: mov    esi,eax
    0x2c8e749: call   1eec9c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::Find(unsigned int) const@plt>
    0x2c8e74e: test   rax,rax
    0x2c8e751: je     2c8e76b
    0x2c8e753: mov    rdi,rax
    0x2c8e756: call   1ef2a50 <GameCore::Definition::Policy::GetCollectionIndex() const@plt>
    0x2c8e75b: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8e75f: mov    esi,eax
    0x2c8e761: mov    edx,r14d
    0x2c8e764: call   1e643e0 <GameCore::Player::Culture::CanSlotPolicy(GameCore::PolicyTypes, int) const@plt>
    0x2c8e769: jmp    2c8e76d
    0x2c8e76b: xor    eax,eax
    0x2c8e76d: add    rsp,0x10
    0x2c8e771: pop    rbx
    0x2c8e772: pop    r14
    0x2c8e774: pop    rbp
    0x2c8e775: ret
    */
    throw "TODO: reconstruct 0x2c8e720";
}
// XP2 pending 0x2c8e780
bool GameCore::Exports::PlayerCulture::RequestEnactPolicy(GameCore::HashID ePolicyHash, int iSlotIndex) {
    /* XP2 assembly
    0x2c8e780: push   rbp
    0x2c8e781: push   r14
    0x2c8e783: push   rbx
    0x2c8e784: sub    rsp,0x10
    0x2c8e788: mov    r14d,edx
    0x2c8e78b: mov    rbx,rdi
    0x2c8e78e: mov    DWORD PTR [rsp+0x8],esi
    0x2c8e792: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2c8e797: mov    rbp,rax
    0x2c8e79a: lea    rdi,[rsp+0x8]
    0x2c8e79f: call   1fb0730 <GameCore::HashID::operator unsigned int() const@plt>
    0x2c8e7a4: mov    rdi,rbp
    0x2c8e7a7: mov    esi,eax
    0x2c8e7a9: call   1eec9c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::Find(unsigned int) const@plt>
    0x2c8e7ae: test   rax,rax
    0x2c8e7b1: je     2c8e7de
    0x2c8e7b3: mov    rbx,QWORD PTR [rbx+0x10]
    0x2c8e7b7: test   rbx,rbx
    0x2c8e7ba: je     2c8e7de
    0x2c8e7bc: mov    rdi,rax
    0x2c8e7bf: call   1ef2a50 <GameCore::Definition::Policy::GetCollectionIndex() const@plt>
    0x2c8e7c4: mov    rdi,rsp
    0x2c8e7c7: mov    esi,eax
    0x2c8e7c9: call   1eecf00 <GameCore::HashID::HashID(int)@plt>
    0x2c8e7ce: mov    esi,DWORD PTR [rsp]
    0x2c8e7d1: mov    rdi,rbx
    0x2c8e7d4: mov    edx,r14d
    0x2c8e7d7: call   1e9c950 <GameCore::Cache::Player::Culture::RequestEnactPolicy(GameCore::HashID, int) const@plt>
    0x2c8e7dc: jmp    2c8e7e0
    0x2c8e7de: xor    eax,eax
    0x2c8e7e0: add    rsp,0x10
    0x2c8e7e4: pop    rbx
    0x2c8e7e5: pop    r14
    0x2c8e7e7: pop    rbp
    0x2c8e7e8: ret
    */
    throw "TODO: reconstruct 0x2c8e780";
}
// XP2 pending 0x2c8e7f0
bool GameCore::Exports::PlayerCulture::RequestClearSlot(int iSlotIndex) {
    /* XP2 assembly
    0x2c8e7f0: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8e7f4: test   rdi,rdi
    0x2c8e7f7: je     2c8e7fe
    0x2c8e7f9: jmp    1f792b0 <GameCore::Cache::Player::Culture::RequestClearSlot(int) const@plt>
    0x2c8e7fe: xor    eax,eax
    0x2c8e800: ret
    */
    throw "TODO: reconstruct 0x2c8e7f0";
}
// XP2 pending 0x2c8e890
int GameCore::Exports::PlayerCulture::GetProgressingCivic() const {
    /* XP2 assembly
    0x2c8e890: mov    rax,QWORD PTR [rdi+0x10]
    0x2c8e894: test   rax,rax
    0x2c8e897: je     2c8e8a1
    0x2c8e899: mov    rdi,rax
    0x2c8e89c: jmp    1e4aad0 <GameCore::Cache::Player::Culture::GetProgressingCivic() const@plt>
    0x2c8e8a1: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8e8a5: jmp    1fb8a68 <GameCore::Player::Culture::GetProgressingCivic() const@plt>
    */
    throw "TODO: reconstruct 0x2c8e890";
}
// XP2 pending 0x2c8e8b0
int GameCore::Exports::PlayerCulture::GetTurnsLeft(GameCore::CivicTypes eCivic) const {
    /* XP2 assembly
    0x2c8e8b0: mov    rax,QWORD PTR [rdi+0x10]
    0x2c8e8b4: test   rax,rax
    0x2c8e8b7: je     2c8e8c1
    0x2c8e8b9: mov    rdi,rax
    0x2c8e8bc: jmp    1e00bf0 <GameCore::Cache::Player::Culture::GetTurnsLeft(GameCore::CivicTypes) const@plt>
    0x2c8e8c1: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8e8c5: jmp    1e19110 <GameCore::Player::Culture::GetTurnsLeft(GameCore::CivicTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c8e8b0";
}
// XP2 pending 0x2c8ead0
int GameCore::Exports::PlayerCulture::GetCultureCost(GameCore::CivicTypes eCivic) const {
    /* XP2 assembly
    0x2c8ead0: push   r14
    0x2c8ead2: push   rbx
    0x2c8ead3: push   rax
    0x2c8ead4: mov    ebx,esi
    0x2c8ead6: mov    r14,rdi
    0x2c8ead9: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x2c8eade: mov    rdi,rax
    0x2c8eae1: mov    esi,ebx
    0x2c8eae3: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x2c8eae8: test   rax,rax
    0x2c8eaeb: je     2c8eb0f
    0x2c8eaed: mov    rbx,QWORD PTR [r14+0x10]
    0x2c8eaf1: test   rbx,rbx
    0x2c8eaf4: je     2c8eb1c
    0x2c8eaf6: mov    rdi,rax
    0x2c8eaf9: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x2c8eafe: mov    rdi,rbx
    0x2c8eb01: mov    esi,eax
    0x2c8eb03: add    rsp,0x8
    0x2c8eb07: pop    rbx
    0x2c8eb08: pop    r14
    0x2c8eb0a: jmp    1fb90d8 <GameCore::Cache::Player::Culture::GetCultureCost(GameCore::CivicTypes) const@plt>
    0x2c8eb0f: mov    eax,0xffffffff
    0x2c8eb14: add    rsp,0x8
    0x2c8eb18: pop    rbx
    0x2c8eb19: pop    r14
    0x2c8eb1b: ret
    0x2c8eb1c: mov    rbx,QWORD PTR [r14+0x8]
    0x2c8eb20: mov    rdi,rax
    0x2c8eb23: call   1f80820 <GameCore::Definition::Civic::GetCollectionIndex() const@plt>
    0x2c8eb28: mov    rdi,rbx
    0x2c8eb2b: mov    esi,eax
    0x2c8eb2d: add    rsp,0x8
    0x2c8eb31: pop    rbx
    0x2c8eb32: pop    r14
    0x2c8eb34: jmp    1fb8ec8 <GameCore::Player::Culture::GetCultureCost(GameCore::CivicTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c8ead0";
}
// XP2 pending 0x2c8eb40
bool GameCore::Exports::PlayerCulture::CanProgress(GameCore::CivicTypes eCivic) const {
    /* XP2 assembly
    0x2c8eb40: mov    rax,QWORD PTR [rdi+0x10]
    0x2c8eb44: test   rax,rax
    0x2c8eb47: je     2c8eb51
    0x2c8eb49: mov    rdi,rax
    0x2c8eb4c: jmp    1fb9380 <GameCore::Cache::Player::Culture::CanProgress(GameCore::CivicTypes) const@plt>
    0x2c8eb51: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8eb55: jmp    1e04830 <GameCore::Player::Culture::CanProgress(GameCore::CivicTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c8eb40";
}
// XP2 pending 0x2c8eb60
bool GameCore::Exports::PlayerCulture::HasCivic(GameCore::CivicTypes eCivic) const {
    /* XP2 assembly
    0x2c8eb60: mov    rax,QWORD PTR [rdi+0x10]
    0x2c8eb64: test   rax,rax
    0x2c8eb67: je     2c8eb71
    0x2c8eb69: mov    rdi,rax
    0x2c8eb6c: jmp    1fb8be8 <GameCore::Cache::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x2c8eb71: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8eb75: jmp    1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c8eb60";
}
// XP2 pending 0x2c8eb80
void GameCore::Exports::PlayerCulture::FillCache(GameCore::PlayerCulture::Reflection::Variants1 * pkBuffer) const {
    /* XP2 assembly
    0x2c8eb80: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8eb84: test   rdi,rdi
    0x2c8eb87: je     2c8eb8e
    0x2c8eb89: jmp    1f3a140 <GameCore::Cache::Player::Culture::Fill(GameCore::Player::Culture const*, GameCore::PlayerCulture::Reflection::Variants1*)@plt>
    0x2c8eb8e: ret
    */
    throw "TODO: reconstruct 0x2c8eb80";
}
// XP2 pending 0x2c8e8d0
uint GameCore::Exports::PlayerCulture::GetCivicListSize() const {
    /* XP2 assembly
    0x2c8e8d0: mov    rax,rdi
    0x2c8e8d3: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8e8d7: test   rdi,rdi
    0x2c8e8da: je     2c8e8e5
    0x2c8e8dc: add    rdi,0x8
    0x2c8e8e0: jmp    1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c8e8e5: mov    rax,QWORD PTR [rax+0x8]
    0x2c8e8e9: mov    eax,DWORD PTR [rax+0x3d8]
    0x2c8e8ef: ret
    */
    throw "TODO: reconstruct 0x2c8e8d0";
}
// XP2 pending 0x2c8e8f0
void GameCore::Exports::PlayerCulture::GetCivicList(bool * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x2c8e8f0: push   rbp
    0x2c8e8f1: push   r14
    0x2c8e8f3: push   rbx
    0x2c8e8f4: mov    ebp,edx
    0x2c8e8f6: mov    r14,rsi
    0x2c8e8f9: mov    rbx,rdi
    0x2c8e8fc: call   1ee0920 <GameCore::Exports::PlayerCulture::GetCivicListSize() const@plt>
    0x2c8e901: cmp    eax,ebp
    0x2c8e903: ja     2c8e90f
    0x2c8e905: mov    rdi,rbx
    0x2c8e908: call   1ee0920 <GameCore::Exports::PlayerCulture::GetCivicListSize() const@plt>
    0x2c8e90d: mov    ebp,eax
    0x2c8e90f: test   ebp,ebp
    0x2c8e911: je     2c8e922
    0x2c8e913: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8e917: test   rdi,rdi
    0x2c8e91a: je     2c8e927
    0x2c8e91c: add    rdi,0x8
    0x2c8e920: jmp    2c8e930
    0x2c8e922: pop    rbx
    0x2c8e923: pop    r14
    0x2c8e925: pop    rbp
    0x2c8e926: ret
    0x2c8e927: mov    edi,0x360
    0x2c8e92c: add    rdi,QWORD PTR [rbx+0x8]
    0x2c8e930: call   1ed1890 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::front() const@plt>
    0x2c8e935: mov    edx,ebp
    0x2c8e937: mov    rdi,r14
    0x2c8e93a: mov    rsi,rax
    0x2c8e93d: pop    rbx
    0x2c8e93e: pop    r14
    0x2c8e940: pop    rbp
    0x2c8e941: jmp    1e25e30 <memcpy@plt>
    */
    throw "TODO: reconstruct 0x2c8e8f0";
}
// XP2 pending 0x2c8e950
uint GameCore::Exports::PlayerCulture::GetCivicProgressListSize() const {
    /* XP2 assembly
    0x2c8e950: mov    rax,rdi
    0x2c8e953: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8e957: test   rdi,rdi
    0x2c8e95a: je     2c8e965
    0x2c8e95c: add    rdi,0x68
    0x2c8e960: jmp    1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c8e965: mov    rax,QWORD PTR [rax+0x8]
    0x2c8e969: mov    eax,DWORD PTR [rax+0x3d8]
    0x2c8e96f: ret
    */
    throw "TODO: reconstruct 0x2c8e950";
}
// XP2 pending 0x2c8e970
void GameCore::Exports::PlayerCulture::GetCivicProgressList(GameCore::FixedPoint * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x2c8e970: push   rbp
    0x2c8e971: push   r14
    0x2c8e973: push   rbx
    0x2c8e974: mov    ebp,edx
    0x2c8e976: mov    r14,rsi
    0x2c8e979: mov    rbx,rdi
    0x2c8e97c: call   1f11a80 <GameCore::Exports::PlayerCulture::GetCivicProgressListSize() const@plt>
    0x2c8e981: cmp    eax,ebp
    0x2c8e983: ja     2c8e98f
    0x2c8e985: mov    rdi,rbx
    0x2c8e988: call   1f11a80 <GameCore::Exports::PlayerCulture::GetCivicProgressListSize() const@plt>
    0x2c8e98d: mov    ebp,eax
    0x2c8e98f: test   ebp,ebp
    0x2c8e991: je     2c8e9a2
    0x2c8e993: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8e997: test   rdi,rdi
    0x2c8e99a: je     2c8e9a7
    0x2c8e99c: add    rdi,0x68
    0x2c8e9a0: jmp    2c8e9b0
    0x2c8e9a2: pop    rbx
    0x2c8e9a3: pop    r14
    0x2c8e9a5: pop    rbp
    0x2c8e9a6: ret
    0x2c8e9a7: mov    edi,0x3b0
    0x2c8e9ac: add    rdi,QWORD PTR [rbx+0x8]
    0x2c8e9b0: call   1ecad30 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::front() const@plt>
    0x2c8e9b5: mov    edx,ebp
    0x2c8e9b7: shl    rdx,0x2
    0x2c8e9bb: mov    rdi,r14
    0x2c8e9be: mov    rsi,rax
    0x2c8e9c1: pop    rbx
    0x2c8e9c2: pop    r14
    0x2c8e9c4: pop    rbp
    0x2c8e9c5: jmp    1e25e30 <memcpy@plt>
    */
    throw "TODO: reconstruct 0x2c8e970";
}
// XP2 pending 0x2c8e9d0
uint GameCore::Exports::PlayerCulture::GetBoostListSize() const {
    /* XP2 assembly
    0x2c8e9d0: mov    rax,rdi
    0x2c8e9d3: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8e9d7: test   rdi,rdi
    0x2c8e9da: je     2c8e9e5
    0x2c8e9dc: add    rdi,0x38
    0x2c8e9e0: jmp    1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c8e9e5: mov    rax,QWORD PTR [rax+0x8]
    0x2c8e9e9: mov    eax,DWORD PTR [rax+0x3d8]
    0x2c8e9ef: ret
    */
    throw "TODO: reconstruct 0x2c8e9d0";
}
// XP2 pending 0x2c8e9f0
void GameCore::Exports::PlayerCulture::GetBoostList(bool * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x2c8e9f0: push   rbp
    0x2c8e9f1: push   r14
    0x2c8e9f3: push   rbx
    0x2c8e9f4: mov    ebp,edx
    0x2c8e9f6: mov    r14,rsi
    0x2c8e9f9: mov    rbx,rdi
    0x2c8e9fc: call   1eaa490 <GameCore::Exports::PlayerCulture::GetBoostListSize() const@plt>
    0x2c8ea01: cmp    eax,ebp
    0x2c8ea03: ja     2c8ea0f
    0x2c8ea05: mov    rdi,rbx
    0x2c8ea08: call   1eaa490 <GameCore::Exports::PlayerCulture::GetBoostListSize() const@plt>
    0x2c8ea0d: mov    ebp,eax
    0x2c8ea0f: test   ebp,ebp
    0x2c8ea11: je     2c8ea22
    0x2c8ea13: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8ea17: test   rdi,rdi
    0x2c8ea1a: je     2c8ea27
    0x2c8ea1c: add    rdi,0x38
    0x2c8ea20: jmp    2c8ea30
    0x2c8ea22: pop    rbx
    0x2c8ea23: pop    r14
    0x2c8ea25: pop    rbp
    0x2c8ea26: ret
    0x2c8ea27: mov    edi,0x388
    0x2c8ea2c: add    rdi,QWORD PTR [rbx+0x8]
    0x2c8ea30: call   1ed1890 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::front() const@plt>
    0x2c8ea35: mov    edx,ebp
    0x2c8ea37: mov    rdi,r14
    0x2c8ea3a: mov    rsi,rax
    0x2c8ea3d: pop    rbx
    0x2c8ea3e: pop    r14
    0x2c8ea40: pop    rbp
    0x2c8ea41: jmp    1e25e30 <memcpy@plt>
    */
    throw "TODO: reconstruct 0x2c8e9f0";
}
// XP2 pending 0x2c8ea50
void GameCore::Exports::PlayerCulture::GetCanTriggerBoostList(bool * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x2c8ea50: push   r15
    0x2c8ea52: push   r14
    0x2c8ea54: push   r12
    0x2c8ea56: push   rbx
    0x2c8ea57: push   rax
    0x2c8ea58: mov    ebx,edx
    0x2c8ea5a: mov    r14,rsi
    0x2c8ea5d: mov    r15,rdi
    0x2c8ea60: call   1eaa490 <GameCore::Exports::PlayerCulture::GetBoostListSize() const@plt>
    0x2c8ea65: cmp    eax,ebx
    0x2c8ea67: ja     2c8ea73
    0x2c8ea69: mov    rdi,r15
    0x2c8ea6c: call   1eaa490 <GameCore::Exports::PlayerCulture::GetBoostListSize() const@plt>
    0x2c8ea71: mov    ebx,eax
    0x2c8ea73: test   ebx,ebx
    0x2c8ea75: je     2c8eab8
    0x2c8ea77: mov    r12d,ebx
    0x2c8ea7a: xor    ebx,ebx
    0x2c8ea7c: nop    DWORD PTR [rax+0x0]
    0x2c8ea80: mov    rdi,QWORD PTR [r15+0x10]
    0x2c8ea84: test   rdi,rdi
    0x2c8ea87: je     2c8eaa0
    0x2c8ea89: mov    esi,ebx
    0x2c8ea8b: call   1fb8c50 <GameCore::Cache::Player::Culture::CanTriggerBoost(GameCore::CivicTypes) const@plt>
    0x2c8ea90: jmp    2c8eaab
    0x2c8ea92: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2c8eaa0: mov    rdi,QWORD PTR [r15+0x8]
    0x2c8eaa4: mov    esi,ebx
    0x2c8eaa6: call   1ed4760 <GameCore::Player::Culture::CanTriggerBoost(GameCore::CivicTypes) const@plt>
    0x2c8eaab: mov    BYTE PTR [r14+rbx*1],al
    0x2c8eaaf: add    rbx,0x1
    0x2c8eab3: cmp    r12,rbx
    0x2c8eab6: jne    2c8ea80
    0x2c8eab8: add    rsp,0x8
    0x2c8eabc: pop    rbx
    0x2c8eabd: pop    r12
    0x2c8eabf: pop    r14
    0x2c8eac1: pop    r15
    0x2c8eac3: ret
    */
    throw "TODO: reconstruct 0x2c8ea50";
}
// XP2 pending 0x2c8eb90
bool GameCore::Exports::PlayerCulture::CivicCompletedThisTurn() const {
    /* XP2 assembly
    0x2c8eb90: mov    rax,QWORD PTR [rdi+0x10]
    0x2c8eb94: test   rax,rax
    0x2c8eb97: je     2c8eba1
    0x2c8eb99: mov    rdi,rax
    0x2c8eb9c: jmp    1fb9568 <GameCore::Cache::Player::Culture::CivicCompletedThisTurn() const@plt>
    0x2c8eba1: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8eba5: jmp    1fb8a88 <GameCore::Player::Culture::CivicCompletedThisTurn() const@plt>
    */
    throw "TODO: reconstruct 0x2c8eb90";
}
// XP2 pending 0x2c8ebb0
bool GameCore::Exports::PlayerCulture::PolicyChangeMade() const {
    /* XP2 assembly
    0x2c8ebb0: mov    rax,QWORD PTR [rdi+0x10]
    0x2c8ebb4: test   rax,rax
    0x2c8ebb7: je     2c8ebc1
    0x2c8ebb9: mov    rdi,rax
    0x2c8ebbc: jmp    1fb9698 <GameCore::Cache::Player::Culture::PolicyChangeMade() const@plt>
    0x2c8ebc1: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8ebc5: jmp    1e002f0 <GameCore::Player::Culture::PolicyChangeMade() const@plt>
    */
    throw "TODO: reconstruct 0x2c8ebb0";
}
// XP2 pending 0x2c8ebd0
bool GameCore::Exports::PlayerCulture::GovernmentChangeMade() const {
    /* XP2 assembly
    0x2c8ebd0: mov    rax,QWORD PTR [rdi+0x10]
    0x2c8ebd4: test   rax,rax
    0x2c8ebd7: je     2c8ebe1
    0x2c8ebd9: mov    rdi,rax
    0x2c8ebdc: jmp    1fb8d58 <GameCore::Cache::Player::Culture::GovernmentChangeMade() const@plt>
    0x2c8ebe1: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8ebe5: jmp    1e762c0 <GameCore::Player::Culture::GovernmentChangeMade() const@plt>
    */
    throw "TODO: reconstruct 0x2c8ebd0";
}
// XP2 pending 0x2c8ebf0
int GameCore::Exports::PlayerCulture::GetCostToUnlockPolicies() const {
    /* XP2 assembly
    0x2c8ebf0: mov    rax,QWORD PTR [rdi+0x10]
    0x2c8ebf4: test   rax,rax
    0x2c8ebf7: je     2c8ec01
    0x2c8ebf9: mov    rdi,rax
    0x2c8ebfc: jmp    1fb94c8 <GameCore::Cache::Player::Culture::GetCostToUnlockPolicies() const@plt>
    0x2c8ec01: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c8ec05: jmp    1e254e0 <GameCore::Player::Culture::GetCostToUnlockPolicies() const@plt>
    */
    throw "TODO: reconstruct 0x2c8ebf0";
}
// XP2 pending 0x2c8e2f0
void GameCore::Exports::PlayerCulture::Destroy() {
    /* XP2 assembly
    0x2c8e2f0: jmp    1eb6a20 <GameCore::Exports::PlayerCulture::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c8e2f0";
}
// XP2 pending 0x2c8ec50
unsigned int GameCore::Exports::PlayerCulture::IncrementReference() {
    /* XP2 assembly
    0x2c8ec50: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8ec53: add    eax,0x1
    0x2c8ec56: mov    DWORD PTR [rdi+0x18],eax
    0x2c8ec59: ret
    */
    throw "TODO: reconstruct 0x2c8ec50";
}
// XP2 pending 0x2c8ec60
unsigned int GameCore::Exports::PlayerCulture::DecrementReference() {
    /* XP2 assembly
    0x2c8ec60: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8ec63: cmp    eax,0x1
    0x2c8ec66: jne    2c8ec75
    0x2c8ec68: push   rax
    0x2c8ec69: call   1e3a1a0 <GameCore::Exports::PlayerCulture::operator delete(void*)@plt>
    0x2c8ec6e: xor    eax,eax
    0x2c8ec70: add    rsp,0x8
    0x2c8ec74: ret
    0x2c8ec75: add    eax,0xffffffff
    0x2c8ec78: mov    DWORD PTR [rdi+0x18],eax
    0x2c8ec7b: ret
    */
    throw "TODO: reconstruct 0x2c8ec60";
}
// XP2 pending 0x2c8e1e0
void GameCore::Exports::PlayerCulture::operator delete(void * p) {
    /* XP2 assembly
    0x2c8e1e0: push   rax
    0x2c8e1e1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c8e1e6: pop    rax
    0x2c8e1e7: ret
    0x2c8e1e8: mov    rdi,rax
    0x2c8e1eb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c8e1e0";
}
// XP2 pending 0x2c8e1f0
void * GameCore::Exports::PlayerCulture::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c8e1f0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c8e1f0";
}
#endif // XP2 scaffold
