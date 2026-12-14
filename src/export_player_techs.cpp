
#if 0 // XP2 scaffold
// GameCore::Exports::PlayerTechs
// XP2 pending 0x2c905f0
GameCore::Exports::PlayerTechs::PlayerTechs(GameCore::Player::Techs * pkTechs) {
    /* XP2 assembly
    0x2c905f0: push   r14
    0x2c905f2: push   rbx
    0x2c905f3: push   rax
    0x2c905f4: mov    r14,rsi
    0x2c905f7: mov    rbx,rdi
    0x2c905fa: call   1f92200 <GameCore::Interfaces::IPlayerTechs1::IPlayerTechs1()@plt>
    0x2c905ff: mov    rax,QWORD PTR [rip+0xe7804a]        # 3b08650 <vtable for GameCore::Exports::PlayerTechs+0x18cb0>
    0x2c90606: add    rax,0x10
    0x2c9060a: mov    QWORD PTR [rbx],rax
    0x2c9060d: mov    QWORD PTR [rbx+0x8],r14
    0x2c90611: mov    QWORD PTR [rbx+0x10],0x0
    0x2c90619: mov    DWORD PTR [rbx+0x18],0x1
    0x2c90620: add    rsp,0x8
    0x2c90624: pop    rbx
    0x2c90625: pop    r14
    0x2c90627: ret
    */
    throw "TODO: reconstruct 0x2c905f0";
}
// XP2 pending 0x2c90630
GameCore::Exports::PlayerTechs::PlayerTechs(const GameCore::Cache::Player::Techs * pkTechs) {
    /* XP2 assembly
    0x2c90630: push   r14
    0x2c90632: push   rbx
    0x2c90633: push   rax
    0x2c90634: mov    r14,rsi
    0x2c90637: mov    rbx,rdi
    0x2c9063a: call   1f92200 <GameCore::Interfaces::IPlayerTechs1::IPlayerTechs1()@plt>
    0x2c9063f: mov    rax,QWORD PTR [rip+0xe7800a]        # 3b08650 <vtable for GameCore::Exports::PlayerTechs+0x18cb0>
    0x2c90646: add    rax,0x10
    0x2c9064a: mov    QWORD PTR [rbx],rax
    0x2c9064d: mov    QWORD PTR [rbx+0x8],0x0
    0x2c90655: mov    QWORD PTR [rbx+0x10],r14
    0x2c90659: mov    DWORD PTR [rbx+0x18],0x1
    0x2c90660: add    rsp,0x8
    0x2c90664: pop    rbx
    0x2c90665: pop    r14
    0x2c90667: ret
    */
    throw "TODO: reconstruct 0x2c90630";
}
// XP2 pending 0x2c90670
GameCore::Exports::PlayerTechs::~PlayerTechs() {
    /* XP2 assembly
    0x2c90670: ret
    */
    throw "TODO: reconstruct 0x2c90670";
}
// XP2 pending 0x2c90680
void * GameCore::Exports::PlayerTechs::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c90680: push   r15
    0x2c90682: push   r14
    0x2c90684: push   rbx
    0x2c90685: mov    r15,rdx
    0x2c90688: mov    rbx,rsi
    0x2c9068b: mov    r14,rdi
    0x2c9068e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c90693: mov    rcx,rdx
    0x2c90696: mov    rdi,rbx
    0x2c90699: mov    rsi,r15
    0x2c9069c: mov    rdx,rax
    0x2c9069f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c906a4: test   al,al
    0x2c906a6: jne    2c906c2
    0x2c906a8: call   1e91ab0 <GameCore::Interfaces::IPlayerTechs1::GetInterfaceId()@plt>
    0x2c906ad: mov    rcx,rdx
    0x2c906b0: mov    rdi,rbx
    0x2c906b3: mov    rsi,r15
    0x2c906b6: mov    rdx,rax
    0x2c906b9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c906be: test   al,al
    0x2c906c0: je     2c906cc
    0x2c906c2: mov    rdi,r14
    0x2c906c5: call   1f845e0 <GameCore::Exports::PlayerTechs::IncrementReference()@plt>
    0x2c906ca: jmp    2c906cf
    0x2c906cc: xor    r14d,r14d
    0x2c906cf: mov    rax,r14
    0x2c906d2: pop    rbx
    0x2c906d3: pop    r14
    0x2c906d5: pop    r15
    0x2c906d7: ret
    */
    throw "TODO: reconstruct 0x2c90680";
}
// XP2 pending 0x2c906f0
int GameCore::Exports::PlayerTechs::GetTurnsLeft(GameCore::TechTypes eTech) const {
    /* XP2 assembly
    0x2c906f0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c906f4: test   rax,rax
    0x2c906f7: je     2c90701
    0x2c906f9: mov    rdi,rax
    0x2c906fc: jmp    1e81dd0 <GameCore::Player::Techs::GetTurnsLeft(GameCore::TechTypes) const@plt>
    0x2c90701: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90705: jmp    1e91780 <GameCore::Cache::Player::Techs::GetTurnsLeft(GameCore::TechTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c906f0";
}
// XP2 pending 0x2c90710
int GameCore::Exports::PlayerTechs::CanResearch(GameCore::TechTypes eTech) const {
    /* XP2 assembly
    0x2c90710: push   rax
    0x2c90711: mov    rax,rdi
    0x2c90714: mov    rdi,QWORD PTR [rax+0x8]
    0x2c90718: test   rdi,rdi
    0x2c9071b: je     2c90724
    0x2c9071d: call   1fb8ef0 <GameCore::Player::Techs::CanResearch(GameCore::TechTypes) const@plt>
    0x2c90722: jmp    2c9072d
    0x2c90724: mov    rdi,QWORD PTR [rax+0x10]
    0x2c90728: call   1fb8ad0 <GameCore::Cache::Player::Techs::CanResearch(GameCore::TechTypes) const@plt>
    0x2c9072d: movzx  eax,al
    0x2c90730: pop    rcx
    0x2c90731: ret
    */
    throw "TODO: reconstruct 0x2c90710";
}
// XP2 pending 0x2c90740
int GameCore::Exports::PlayerTechs::GetResearchCost(GameCore::TechTypes eTech) const {
    /* XP2 assembly
    0x2c90740: mov    rax,QWORD PTR [rdi+0x8]
    0x2c90744: test   rax,rax
    0x2c90747: je     2c90751
    0x2c90749: mov    rdi,rax
    0x2c9074c: jmp    1fb9178 <GameCore::Player::Techs::GetResearchCost(GameCore::TechTypes) const@plt>
    0x2c90751: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90755: jmp    1fb88b8 <GameCore::Cache::Player::Techs::GetResearchCost(GameCore::TechTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c90740";
}
// XP2 pending 0x2c90760
uint GameCore::Exports::PlayerTechs::GetResearchQueueSize() const {
    /* XP2 assembly
    0x2c90760: push   rax
    0x2c90761: mov    rax,rdi
    0x2c90764: mov    rdi,QWORD PTR [rax+0x8]
    0x2c90768: test   rdi,rdi
    0x2c9076b: je     2c9077b
    0x2c9076d: call   1f1bdd0 <GameCore::Player::Techs::GetResearchQueue() const@plt>
    0x2c90772: mov    rdi,rax
    0x2c90775: pop    rax
    0x2c90776: jmp    1fabec0 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::GetSize() const@plt>
    0x2c9077b: mov    rdi,QWORD PTR [rax+0x10]
    0x2c9077f: call   1f96680 <GameCore::Cache::Player::Techs::GetResearchQueue() const@plt>
    0x2c90784: mov    rdi,rax
    0x2c90787: pop    rax
    0x2c90788: jmp    1f14080 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x2c90760";
}
// XP2 pending 0x2c90790
void GameCore::Exports::PlayerTechs::GetResearchQueue(GameCore::TechTypes * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x2c90790: push   rbp
    0x2c90791: push   r14
    0x2c90793: push   rbx
    0x2c90794: mov    ebp,edx
    0x2c90796: mov    r14,rsi
    0x2c90799: mov    rax,rdi
    0x2c9079c: mov    rdi,QWORD PTR [rax+0x8]
    0x2c907a0: test   rdi,rdi
    0x2c907a3: je     2c907d1
    0x2c907a5: call   1f1bdd0 <GameCore::Player::Techs::GetResearchQueue() const@plt>
    0x2c907aa: mov    rbx,rax
    0x2c907ad: mov    rdi,rbx
    0x2c907b0: call   1fabec0 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::GetSize() const@plt>
    0x2c907b5: cmp    eax,ebp
    0x2c907b7: ja     2c907c3
    0x2c907b9: mov    rdi,rbx
    0x2c907bc: call   1fabec0 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::GetSize() const@plt>
    0x2c907c1: mov    ebp,eax
    0x2c907c3: test   ebp,ebp
    0x2c907c5: je     2c90814
    0x2c907c7: mov    rdi,rbx
    0x2c907ca: call   1f9e040 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::Front() const@plt>
    0x2c907cf: jmp    2c907ff
    0x2c907d1: mov    rdi,QWORD PTR [rax+0x10]
    0x2c907d5: call   1f96680 <GameCore::Cache::Player::Techs::GetResearchQueue() const@plt>
    0x2c907da: mov    rbx,rax
    0x2c907dd: mov    rdi,rbx
    0x2c907e0: call   1f14080 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c907e5: cmp    eax,ebp
    0x2c907e7: ja     2c907f3
    0x2c907e9: mov    rdi,rbx
    0x2c907ec: call   1f14080 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c907f1: mov    ebp,eax
    0x2c907f3: test   ebp,ebp
    0x2c907f5: je     2c90814
    0x2c907f7: mov    rdi,rbx
    0x2c907fa: call   1e77450 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x2c907ff: mov    edx,ebp
    0x2c90801: shl    rdx,0x2
    0x2c90805: mov    rdi,r14
    0x2c90808: mov    rsi,rax
    0x2c9080b: pop    rbx
    0x2c9080c: pop    r14
    0x2c9080e: pop    rbp
    0x2c9080f: jmp    1e25e30 <memcpy@plt>
    0x2c90814: pop    rbx
    0x2c90815: pop    r14
    0x2c90817: pop    rbp
    0x2c90818: ret
    */
    throw "TODO: reconstruct 0x2c90790";
}
// XP2 pending 0x2c90850
bool GameCore::Exports::PlayerTechs::HasTech(GameCore::TechTypes eType) const {
    /* XP2 assembly
    0x2c90850: mov    rax,QWORD PTR [rdi+0x8]
    0x2c90854: test   rax,rax
    0x2c90857: je     2c90861
    0x2c90859: mov    rdi,rax
    0x2c9085c: jmp    1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x2c90861: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c90865: jmp    1fb9590 <GameCore::Cache::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2c90850";
}
// XP2 pending 0x2c90820
uint GameCore::Exports::PlayerTechs::GetBoostListSize() const {
    /* XP2 assembly
    0x2c90820: mov    rax,rdi
    0x2c90823: mov    rdi,QWORD PTR [rax+0x8]
    0x2c90827: test   rdi,rdi
    0x2c9082a: je     2c90838
    0x2c9082c: add    rdi,0x168
    0x2c90833: jmp    1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c90838: mov    rdi,QWORD PTR [rax+0x10]
    0x2c9083c: add    rdi,0x38
    0x2c90840: jmp    1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x2c90820";
}
// XP2 pending 0x2c90870
void GameCore::Exports::PlayerTechs::GetBoostList(bool * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x2c90870: push   rbp
    0x2c90871: push   r14
    0x2c90873: push   rbx
    0x2c90874: mov    ebp,edx
    0x2c90876: mov    r14,rsi
    0x2c90879: mov    rbx,rdi
    0x2c9087c: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c90880: test   rdi,rdi
    0x2c90883: je     2c908b4
    0x2c90885: add    rdi,0x168
    0x2c9088c: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c90891: cmp    eax,ebp
    0x2c90893: ja     2c908a5
    0x2c90895: mov    edi,0x168
    0x2c9089a: add    rdi,QWORD PTR [rbx+0x8]
    0x2c9089e: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c908a3: mov    ebp,eax
    0x2c908a5: test   ebp,ebp
    0x2c908a7: je     2c908f6
    0x2c908a9: mov    edi,0x168
    0x2c908ae: add    rdi,QWORD PTR [rbx+0x8]
    0x2c908b2: jmp    2c908e0
    0x2c908b4: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c908b8: add    rdi,0x38
    0x2c908bc: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c908c1: cmp    eax,ebp
    0x2c908c3: ja     2c908d4
    0x2c908c5: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c908c9: add    rdi,0x38
    0x2c908cd: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c908d2: mov    ebp,eax
    0x2c908d4: test   ebp,ebp
    0x2c908d6: je     2c908f6
    0x2c908d8: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c908dc: add    rdi,0x38
    0x2c908e0: call   1ed1890 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::front() const@plt>
    0x2c908e5: mov    edx,ebp
    0x2c908e7: mov    rdi,r14
    0x2c908ea: mov    rsi,rax
    0x2c908ed: pop    rbx
    0x2c908ee: pop    r14
    0x2c908f0: pop    rbp
    0x2c908f1: jmp    1e25e30 <memcpy@plt>
    0x2c908f6: pop    rbx
    0x2c908f7: pop    r14
    0x2c908f9: pop    rbp
    0x2c908fa: ret
    */
    throw "TODO: reconstruct 0x2c90870";
}
// XP2 pending 0x2c90900
void GameCore::Exports::PlayerTechs::GetCanTriggerBoostList(bool * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x2c90900: push   rbp
    0x2c90901: push   r15
    0x2c90903: push   r14
    0x2c90905: push   rbx
    0x2c90906: push   rax
    0x2c90907: mov    ebp,edx
    0x2c90909: mov    r14,rsi
    0x2c9090c: mov    r15,rdi
    0x2c9090f: mov    rdi,QWORD PTR [r15+0x8]
    0x2c90913: test   rdi,rdi
    0x2c90916: je     2c9095a
    0x2c90918: add    rdi,0x168
    0x2c9091f: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c90924: cmp    eax,ebp
    0x2c90926: ja     2c90938
    0x2c90928: mov    edi,0x168
    0x2c9092d: add    rdi,QWORD PTR [r15+0x8]
    0x2c90931: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c90936: mov    ebp,eax
    0x2c90938: test   ebp,ebp
    0x2c9093a: je     2c909a8
    0x2c9093c: mov    ebx,ebp
    0x2c9093e: xor    ebp,ebp
    0x2c90940: mov    rdi,QWORD PTR [r15+0x8]
    0x2c90944: mov    esi,ebp
    0x2c90946: call   1f98d90 <GameCore::Player::Techs::CanTriggerBoost(GameCore::TechTypes) const@plt>
    0x2c9094b: mov    BYTE PTR [r14+rbp*1],al
    0x2c9094f: add    rbp,0x1
    0x2c90953: cmp    rbx,rbp
    0x2c90956: jne    2c90940
    0x2c90958: jmp    2c909a8
    0x2c9095a: mov    rdi,QWORD PTR [r15+0x10]
    0x2c9095e: add    rdi,0x38
    0x2c90962: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c90967: cmp    eax,ebp
    0x2c90969: ja     2c9097a
    0x2c9096b: mov    rdi,QWORD PTR [r15+0x10]
    0x2c9096f: add    rdi,0x38
    0x2c90973: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c90978: mov    ebp,eax
    0x2c9097a: test   ebp,ebp
    0x2c9097c: je     2c909a8
    0x2c9097e: mov    ebx,ebp
    0x2c90980: xor    ebp,ebp
    0x2c90982: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2c90990: mov    rdi,QWORD PTR [r15+0x10]
    0x2c90994: mov    esi,ebp
    0x2c90996: call   1fb8828 <GameCore::Cache::Player::Techs::CanTriggerBoost(GameCore::TechTypes) const@plt>
    0x2c9099b: mov    BYTE PTR [r14+rbp*1],al
    0x2c9099f: add    rbp,0x1
    0x2c909a3: cmp    rbx,rbp
    0x2c909a6: jne    2c90990
    0x2c909a8: add    rsp,0x8
    0x2c909ac: pop    rbx
    0x2c909ad: pop    r14
    0x2c909af: pop    r15
    0x2c909b1: pop    rbp
    0x2c909b2: ret
    */
    throw "TODO: reconstruct 0x2c90900";
}
// XP2 pending 0x2c909c0
uint GameCore::Exports::PlayerTechs::GetResearchedListSize() const {
    /* XP2 assembly
    0x2c909c0: mov    rax,rdi
    0x2c909c3: mov    rdi,QWORD PTR [rax+0x8]
    0x2c909c7: test   rdi,rdi
    0x2c909ca: je     2c909d8
    0x2c909cc: add    rdi,0x140
    0x2c909d3: jmp    1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c909d8: mov    rdi,QWORD PTR [rax+0x10]
    0x2c909dc: add    rdi,0x8
    0x2c909e0: jmp    1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x2c909c0";
}
// XP2 pending 0x2c909f0
void GameCore::Exports::PlayerTechs::GetResearchedList(bool * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x2c909f0: push   rbp
    0x2c909f1: push   r14
    0x2c909f3: push   rbx
    0x2c909f4: mov    ebp,edx
    0x2c909f6: mov    r14,rsi
    0x2c909f9: mov    rbx,rdi
    0x2c909fc: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c90a00: test   rdi,rdi
    0x2c90a03: je     2c90a34
    0x2c90a05: add    rdi,0x140
    0x2c90a0c: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c90a11: cmp    eax,ebp
    0x2c90a13: ja     2c90a25
    0x2c90a15: mov    edi,0x140
    0x2c90a1a: add    rdi,QWORD PTR [rbx+0x8]
    0x2c90a1e: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c90a23: mov    ebp,eax
    0x2c90a25: test   ebp,ebp
    0x2c90a27: je     2c90a76
    0x2c90a29: mov    edi,0x140
    0x2c90a2e: add    rdi,QWORD PTR [rbx+0x8]
    0x2c90a32: jmp    2c90a60
    0x2c90a34: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c90a38: add    rdi,0x8
    0x2c90a3c: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c90a41: cmp    eax,ebp
    0x2c90a43: ja     2c90a54
    0x2c90a45: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c90a49: add    rdi,0x8
    0x2c90a4d: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c90a52: mov    ebp,eax
    0x2c90a54: test   ebp,ebp
    0x2c90a56: je     2c90a76
    0x2c90a58: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c90a5c: add    rdi,0x8
    0x2c90a60: call   1ed1890 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::front() const@plt>
    0x2c90a65: mov    edx,ebp
    0x2c90a67: mov    rdi,r14
    0x2c90a6a: mov    rsi,rax
    0x2c90a6d: pop    rbx
    0x2c90a6e: pop    r14
    0x2c90a70: pop    rbp
    0x2c90a71: jmp    1e25e30 <memcpy@plt>
    0x2c90a76: pop    rbx
    0x2c90a77: pop    r14
    0x2c90a79: pop    rbp
    0x2c90a7a: ret
    */
    throw "TODO: reconstruct 0x2c909f0";
}
// XP2 pending 0x2c90a80
uint GameCore::Exports::PlayerTechs::GetResearchProgressListSize() const {
    /* XP2 assembly
    0x2c90a80: mov    rax,rdi
    0x2c90a83: mov    rdi,QWORD PTR [rax+0x8]
    0x2c90a87: test   rdi,rdi
    0x2c90a8a: je     2c90a98
    0x2c90a8c: add    rdi,0x190
    0x2c90a93: jmp    1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c90a98: mov    rdi,QWORD PTR [rax+0x10]
    0x2c90a9c: add    rdi,0x68
    0x2c90aa0: jmp    1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x2c90a80";
}
// XP2 pending 0x2c90ab0
void GameCore::Exports::PlayerTechs::GetResearchProgressList(GameCore::FixedPoint * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x2c90ab0: push   rbp
    0x2c90ab1: push   r14
    0x2c90ab3: push   rbx
    0x2c90ab4: mov    ebp,edx
    0x2c90ab6: mov    r14,rsi
    0x2c90ab9: mov    rbx,rdi
    0x2c90abc: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c90ac0: test   rdi,rdi
    0x2c90ac3: je     2c90af4
    0x2c90ac5: add    rdi,0x190
    0x2c90acc: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c90ad1: cmp    eax,ebp
    0x2c90ad3: ja     2c90ae5
    0x2c90ad5: mov    edi,0x190
    0x2c90ada: add    rdi,QWORD PTR [rbx+0x8]
    0x2c90ade: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c90ae3: mov    ebp,eax
    0x2c90ae5: test   ebp,ebp
    0x2c90ae7: je     2c90b3a
    0x2c90ae9: mov    edi,0x190
    0x2c90aee: add    rdi,QWORD PTR [rbx+0x8]
    0x2c90af2: jmp    2c90b20
    0x2c90af4: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c90af8: add    rdi,0x68
    0x2c90afc: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c90b01: cmp    eax,ebp
    0x2c90b03: ja     2c90b14
    0x2c90b05: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c90b09: add    rdi,0x68
    0x2c90b0d: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2c90b12: mov    ebp,eax
    0x2c90b14: test   ebp,ebp
    0x2c90b16: je     2c90b3a
    0x2c90b18: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c90b1c: add    rdi,0x68
    0x2c90b20: call   1ecad30 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::front() const@plt>
    0x2c90b25: mov    edx,ebp
    0x2c90b27: shl    rdx,0x2
    0x2c90b2b: mov    rdi,r14
    0x2c90b2e: mov    rsi,rax
    0x2c90b31: pop    rbx
    0x2c90b32: pop    r14
    0x2c90b34: pop    rbp
    0x2c90b35: jmp    1e25e30 <memcpy@plt>
    0x2c90b3a: pop    rbx
    0x2c90b3b: pop    r14
    0x2c90b3d: pop    rbp
    0x2c90b3e: ret
    */
    throw "TODO: reconstruct 0x2c90ab0";
}
// XP2 pending 0x2c90b40
void GameCore::Exports::PlayerTechs::FillCache(GameCore::PlayerTechs::Reflection::Variants1 * pkBuffer) const {
    /* XP2 assembly
    0x2c90b40: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c90b44: jmp    1ec6560 <GameCore::Cache::Player::Techs::Fill(GameCore::Player::Techs const*, GameCore::PlayerTechs::Reflection::Variants1*)@plt>
    */
    throw "TODO: reconstruct 0x2c90b40";
}
// XP2 pending 0x2c906e0
void GameCore::Exports::PlayerTechs::Destroy() {
    /* XP2 assembly
    0x2c906e0: jmp    1ed7130 <GameCore::Exports::PlayerTechs::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c906e0";
}
// XP2 pending 0x2c90b90
unsigned int GameCore::Exports::PlayerTechs::IncrementReference() {
    /* XP2 assembly
    0x2c90b90: mov    eax,DWORD PTR [rdi+0x18]
    0x2c90b93: add    eax,0x1
    0x2c90b96: mov    DWORD PTR [rdi+0x18],eax
    0x2c90b99: ret
    */
    throw "TODO: reconstruct 0x2c90b90";
}
// XP2 pending 0x2c90ba0
unsigned int GameCore::Exports::PlayerTechs::DecrementReference() {
    /* XP2 assembly
    0x2c90ba0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c90ba3: cmp    eax,0x1
    0x2c90ba6: jne    2c90bb5
    0x2c90ba8: push   rax
    0x2c90ba9: call   1f7a0e0 <GameCore::Exports::PlayerTechs::operator delete(void*)@plt>
    0x2c90bae: xor    eax,eax
    0x2c90bb0: add    rsp,0x8
    0x2c90bb4: ret
    0x2c90bb5: add    eax,0xffffffff
    0x2c90bb8: mov    DWORD PTR [rdi+0x18],eax
    0x2c90bbb: ret
    */
    throw "TODO: reconstruct 0x2c90ba0";
}
// XP2 pending 0x2c905d0
void GameCore::Exports::PlayerTechs::operator delete(void * p) {
    /* XP2 assembly
    0x2c905d0: push   rax
    0x2c905d1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c905d6: pop    rax
    0x2c905d7: ret
    0x2c905d8: mov    rdi,rax
    0x2c905db: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c905d0";
}
// XP2 pending 0x2c905e0
void * GameCore::Exports::PlayerTechs::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c905e0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c905e0";
}
#endif // XP2 scaffold
