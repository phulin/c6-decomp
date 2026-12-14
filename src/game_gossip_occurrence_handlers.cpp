
#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_KUDOS>
// XP2 pending 0x29c8010
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_KUDOS>::OccurrenceInstance() {
    /* XP2 assembly
    0x29c8010: push   rbx
    0x29c8011: mov    rbx,rdi
    0x29c8014: mov    esi,0x8ab21081
    0x29c8019: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29c801e: mov    rax,QWORD PTR [rip+0x1143243]        # 3b0b268 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, (GameCore::GossipTypes)2326925441>+0x401f0>
    0x29c8025: add    rax,0x10
    0x29c8029: mov    QWORD PTR [rbx],rax
    0x29c802c: pop    rbx
    0x29c802d: ret
    */
    throw "TODO: reconstruct 0x29c8010";
}
// XP2 pending 0x29c7df0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_KUDOS>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c7df0: push   rbx
    0x29c7df1: mov    eax,esi
    0x29c7df3: mov    rbx,rdi
    0x29c7df6: mov    esi,0x8ab21081
    0x29c7dfb: mov    edx,eax
    0x29c7dfd: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29c7e02: mov    rax,QWORD PTR [rip+0x114345f]        # 3b0b268 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, (GameCore::GossipTypes)2326925441>+0x401f0>
    0x29c7e09: add    rax,0x10
    0x29c7e0d: mov    QWORD PTR [rbx],rax
    0x29c7e10: pop    rbx
    0x29c7e11: ret
    */
    throw "TODO: reconstruct 0x29c7df0";
}
// XP2 pending 0x29c3c20
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_KUDOS>::GetInstanceType() {
    /* XP2 assembly
    0x29c3c20: mov    eax,0x8ab21081
    0x29c3c25: ret
    */
    throw "TODO: reconstruct 0x29c3c20";
}
// XP2 pending 0x29c3c30
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_KUDOS>::CreateBase() {
    /* XP2 assembly
    0x29c3c30: push   r14
    0x29c3c32: push   rbx
    0x29c3c33: push   rax
    0x29c3c34: mov    edi,0x28
    0x29c3c39: call   1e72570 <operator new(unsigned long)@plt>
    0x29c3c3e: mov    rbx,rax
    0x29c3c41: mov    rdi,rbx
    0x29c3c44: call   1e1fa20 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, (GameCore::GossipTypes)2326925441>::OccurrenceInstance()@plt>
    0x29c3c49: mov    rax,rbx
    0x29c3c4c: add    rsp,0x8
    0x29c3c50: pop    rbx
    0x29c3c51: pop    r14
    0x29c3c53: ret
    0x29c3c54: mov    r14,rax
    0x29c3c57: mov    rdi,rbx
    0x29c3c5a: call   1e79f60 <operator delete(void*)@plt>
    0x29c3c5f: mov    rdi,r14
    0x29c3c62: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c3c30";
}
// XP2 pending 0x29c3b00
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_KUDOS> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_KUDOS>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c3b00: push   rbp
    0x29c3b01: push   rbx
    0x29c3b02: push   rax
    0x29c3b03: mov    ebp,edi
    0x29c3b05: mov    edi,0x28
    0x29c3b0a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c3b0f: mov    rbx,rax
    0x29c3b12: mov    rdi,rbx
    0x29c3b15: mov    esi,ebp
    0x29c3b17: call   1f57b20 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, (GameCore::GossipTypes)2326925441>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c3b1c: mov    rax,rbx
    0x29c3b1f: add    rsp,0x8
    0x29c3b23: pop    rbx
    0x29c3b24: pop    rbp
    0x29c3b25: ret
    0x29c3b26: mov    rbp,rax
    0x29c3b29: mov    rdi,rbx
    0x29c3b2c: call   1e79f60 <operator delete(void*)@plt>
    0x29c3b31: mov    rdi,rbp
    0x29c3b34: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c3b00";
}
// XP2 pending 0x29b6f40
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_KUDOS>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29b6f40: push   r15
    0x29b6f42: push   r14
    0x29b6f44: push   r13
    0x29b6f46: push   r12
    0x29b6f48: push   rbx
    0x29b6f49: sub    rsp,0x80
    0x29b6f50: mov    r14,rsi
    0x29b6f53: mov    rbx,rdi
    0x29b6f56: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x29b6f5b: mov    r15,rax
    0x29b6f5e: mov    esi,DWORD PTR [rbx+0x14]
    0x29b6f61: mov    rdi,r15
    0x29b6f64: call   1e3bdf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::Find(unsigned int) const@plt>
    0x29b6f69: mov    r13,rax
    0x29b6f6c: mov    esi,DWORD PTR [rbx+0x18]
    0x29b6f6f: mov    rdi,r15
    0x29b6f72: call   1e3bdf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::Find(unsigned int) const@plt>
    0x29b6f77: mov    r15,rax
    0x29b6f7a: mov    edi,DWORD PTR [rbx+0x20]
    0x29b6f7d: call   1f0d8a0 <GameCore::Diplomacy::Manager::GetKeyName(unsigned int)@plt>
    0x29b6f82: mov    rbx,rax
    0x29b6f85: call   1f02c90 <GameCore::Rules::Players::Get()@plt>
    0x29b6f8a: mov    rdi,rax
    0x29b6f8d: mov    rsi,rbx
    0x29b6f90: call   1f9aaf0 <GameCore::Rules::Players::Shared::Instance::GetAgendaName(char const*)@plt>
    0x29b6f95: mov    r12,rax
    0x29b6f98: xor    eax,eax
    0x29b6f9a: test   r13,r13
    0x29b6f9d: je     29b7006
    0x29b6f9f: test   r15,r15
    0x29b6fa2: je     29b7006
    0x29b6fa4: test   rbx,rbx
    0x29b6fa7: je     29b7006
    0x29b6fa9: test   r12,r12
    0x29b6fac: je     29b7006
    0x29b6fae: lea    rsi,[rip+0x5886ef]        # 2f3f6a4 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x24>
    0x29b6fb5: mov    rbx,rsp
    0x29b6fb8: mov    rdi,rbx
    0x29b6fbb: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29b6fc0: mov    rdi,r14
    0x29b6fc3: mov    rsi,rbx
    0x29b6fc6: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29b6fcb: mov    rdi,rsp
    0x29b6fce: call   1e2f960 <Localization::String::~String()@plt>
    0x29b6fd3: mov    rdi,r13
    0x29b6fd6: call   1eba1e0 <GameCore::Definition::Leader::GetName() const@plt>
    0x29b6fdb: mov    rdi,r14
    0x29b6fde: mov    rsi,rax
    0x29b6fe1: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b6fe6: mov    rdi,r15
    0x29b6fe9: call   1eba1e0 <GameCore::Definition::Leader::GetName() const@plt>
    0x29b6fee: mov    rdi,r14
    0x29b6ff1: mov    rsi,rax
    0x29b6ff4: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b6ff9: mov    rdi,r14
    0x29b6ffc: mov    rsi,r12
    0x29b6fff: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b7004: mov    al,0x1
    0x29b7006: add    rsp,0x80
    0x29b700d: pop    rbx
    0x29b700e: pop    r12
    0x29b7010: pop    r13
    0x29b7012: pop    r14
    0x29b7014: pop    r15
    0x29b7016: ret
    0x29b7017: mov    rbx,rax
    0x29b701a: mov    rdi,rsp
    0x29b701d: call   1e2f960 <Localization::String::~String()@plt>
    0x29b7022: mov    rdi,rbx
    0x29b7025: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29b6f40";
}
// XP2 pending 0x29b7030
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_KUDOS>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29b7030: mov    eax,DWORD PTR [rdi+0x1c]
    0x29b7033: ret
    */
    throw "TODO: reconstruct 0x29b7030";
}
// XP2 pending 0x29b7040
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_KUDOS>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29b7040: ret
    */
    throw "TODO: reconstruct 0x29b7040";
}
// XP2 pending 0x29b7120
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_KUDOS>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29b7120: push   r14
    0x29b7122: push   rbx
    0x29b7123: push   rax
    0x29b7124: mov    r14,rsi
    0x29b7127: mov    rbx,rdi
    0x29b712a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29b712f: lea    rsi,[rbx+0x14]
    0x29b7133: mov    rdi,r14
    0x29b7136: add    rsp,0x8
    0x29b713a: pop    rbx
    0x29b713b: pop    r14
    0x29b713d: jmp    1ec9480 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::AgendaData&)@plt>
    */
    throw "TODO: reconstruct 0x29b7120";
}
// XP2 pending 0x29b7150
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_KUDOS>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29b7150: push   r14
    0x29b7152: push   rbx
    0x29b7153: push   rax
    0x29b7154: mov    r14,rsi
    0x29b7157: mov    rbx,rdi
    0x29b715a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29b715f: lea    rsi,[rbx+0x14]
    0x29b7163: mov    rdi,r14
    0x29b7166: add    rsp,0x8
    0x29b716a: pop    rbx
    0x29b716b: pop    r14
    0x29b716d: jmp    1ebbc00 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::AgendaData const&)@plt>
    */
    throw "TODO: reconstruct 0x29b7150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_WARNING>
// XP2 pending 0x29c80e0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_WARNING>::OccurrenceInstance() {
    /* XP2 assembly
    0x29c80e0: push   rbx
    0x29c80e1: mov    rbx,rdi
    0x29c80e4: mov    esi,0xc7f910b2
    0x29c80e9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29c80ee: mov    rax,QWORD PTR [rip+0x11459e3]        # 3b0dad8 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, (GameCore::GossipTypes)3354988722>+0x42918>
    0x29c80f5: add    rax,0x10
    0x29c80f9: mov    QWORD PTR [rbx],rax
    0x29c80fc: pop    rbx
    0x29c80fd: ret
    */
    throw "TODO: reconstruct 0x29c80e0";
}
// XP2 pending 0x29c8050
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_WARNING>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c8050: push   rbx
    0x29c8051: mov    eax,esi
    0x29c8053: mov    rbx,rdi
    0x29c8056: mov    esi,0xc7f910b2
    0x29c805b: mov    edx,eax
    0x29c805d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29c8062: mov    rax,QWORD PTR [rip+0x1145a6f]        # 3b0dad8 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, (GameCore::GossipTypes)3354988722>+0x42918>
    0x29c8069: add    rax,0x10
    0x29c806d: mov    QWORD PTR [rbx],rax
    0x29c8070: pop    rbx
    0x29c8071: ret
    */
    throw "TODO: reconstruct 0x29c8050";
}
// XP2 pending 0x29c3d10
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_WARNING>::GetInstanceType() {
    /* XP2 assembly
    0x29c3d10: mov    eax,0xc7f910b2
    0x29c3d15: ret
    */
    throw "TODO: reconstruct 0x29c3d10";
}
// XP2 pending 0x29c3d20
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_WARNING>::CreateBase() {
    /* XP2 assembly
    0x29c3d20: push   rbx
    0x29c3d21: mov    edi,0x28
    0x29c3d26: call   1e72570 <operator new(unsigned long)@plt>
    0x29c3d2b: mov    rbx,rax
    0x29c3d2e: mov    rdi,rbx
    0x29c3d31: call   1fa8a00 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, (GameCore::GossipTypes)3354988722>::OccurrenceInstance()@plt>
    0x29c3d36: mov    rax,rbx
    0x29c3d39: pop    rbx
    0x29c3d3a: ret
    */
    throw "TODO: reconstruct 0x29c3d20";
}
// XP2 pending 0x29c3c70
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_WARNING> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_WARNING>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c3c70: push   rbp
    0x29c3c71: push   rbx
    0x29c3c72: push   rax
    0x29c3c73: mov    ebp,edi
    0x29c3c75: mov    edi,0x28
    0x29c3c7a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c3c7f: mov    rbx,rax
    0x29c3c82: mov    rdi,rbx
    0x29c3c85: mov    esi,ebp
    0x29c3c87: call   1ebecf0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, (GameCore::GossipTypes)3354988722>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c3c8c: mov    rax,rbx
    0x29c3c8f: add    rsp,0x8
    0x29c3c93: pop    rbx
    0x29c3c94: pop    rbp
    0x29c3c95: ret
    */
    throw "TODO: reconstruct 0x29c3c70";
}
// XP2 pending 0x29b7280
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_WARNING>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29b7280: push   r15
    0x29b7282: push   r14
    0x29b7284: push   r13
    0x29b7286: push   r12
    0x29b7288: push   rbx
    0x29b7289: sub    rsp,0x80
    0x29b7290: mov    r14,rsi
    0x29b7293: mov    rbx,rdi
    0x29b7296: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x29b729b: mov    r15,rax
    0x29b729e: mov    esi,DWORD PTR [rbx+0x14]
    0x29b72a1: mov    rdi,r15
    0x29b72a4: call   1e3bdf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::Find(unsigned int) const@plt>
    0x29b72a9: mov    r13,rax
    0x29b72ac: mov    esi,DWORD PTR [rbx+0x18]
    0x29b72af: mov    rdi,r15
    0x29b72b2: call   1e3bdf0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::Find(unsigned int) const@plt>
    0x29b72b7: mov    r15,rax
    0x29b72ba: mov    edi,DWORD PTR [rbx+0x20]
    0x29b72bd: call   1f0d8a0 <GameCore::Diplomacy::Manager::GetKeyName(unsigned int)@plt>
    0x29b72c2: mov    rbx,rax
    0x29b72c5: call   1f02c90 <GameCore::Rules::Players::Get()@plt>
    0x29b72ca: mov    rdi,rax
    0x29b72cd: mov    rsi,rbx
    0x29b72d0: call   1f9aaf0 <GameCore::Rules::Players::Shared::Instance::GetAgendaName(char const*)@plt>
    0x29b72d5: mov    r12,rax
    0x29b72d8: xor    eax,eax
    0x29b72da: test   r13,r13
    0x29b72dd: je     29b7346
    0x29b72df: test   r15,r15
    0x29b72e2: je     29b7346
    0x29b72e4: test   rbx,rbx
    0x29b72e7: je     29b7346
    0x29b72e9: test   r12,r12
    0x29b72ec: je     29b7346
    0x29b72ee: lea    rsi,[rip+0x5883c7]        # 2f3f6bc <typeinfo name for GameCore::Game::Gossip::Occurrence+0x3c>
    0x29b72f5: mov    rbx,rsp
    0x29b72f8: mov    rdi,rbx
    0x29b72fb: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29b7300: mov    rdi,r14
    0x29b7303: mov    rsi,rbx
    0x29b7306: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29b730b: mov    rdi,rsp
    0x29b730e: call   1e2f960 <Localization::String::~String()@plt>
    0x29b7313: mov    rdi,r13
    0x29b7316: call   1eba1e0 <GameCore::Definition::Leader::GetName() const@plt>
    0x29b731b: mov    rdi,r14
    0x29b731e: mov    rsi,rax
    0x29b7321: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b7326: mov    rdi,r15
    0x29b7329: call   1eba1e0 <GameCore::Definition::Leader::GetName() const@plt>
    0x29b732e: mov    rdi,r14
    0x29b7331: mov    rsi,rax
    0x29b7334: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b7339: mov    rdi,r14
    0x29b733c: mov    rsi,r12
    0x29b733f: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b7344: mov    al,0x1
    0x29b7346: add    rsp,0x80
    0x29b734d: pop    rbx
    0x29b734e: pop    r12
    0x29b7350: pop    r13
    0x29b7352: pop    r14
    0x29b7354: pop    r15
    0x29b7356: ret
    0x29b7357: mov    rbx,rax
    0x29b735a: mov    rdi,rsp
    0x29b735d: call   1e2f960 <Localization::String::~String()@plt>
    0x29b7362: mov    rdi,rbx
    0x29b7365: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29b7280";
}
// XP2 pending 0x29b7370
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_WARNING>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29b7370: mov    eax,DWORD PTR [rdi+0x1c]
    0x29b7373: ret
    */
    throw "TODO: reconstruct 0x29b7370";
}
// XP2 pending 0x29b7380
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_WARNING>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29b7380: ret
    */
    throw "TODO: reconstruct 0x29b7380";
}
// XP2 pending 0x29b7460
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_WARNING>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29b7460: push   r14
    0x29b7462: push   rbx
    0x29b7463: push   rax
    0x29b7464: mov    r14,rsi
    0x29b7467: mov    rbx,rdi
    0x29b746a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29b746f: lea    rsi,[rbx+0x14]
    0x29b7473: mov    rdi,r14
    0x29b7476: add    rsp,0x8
    0x29b747a: pop    rbx
    0x29b747b: pop    r14
    0x29b747d: jmp    1ec9480 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::AgendaData&)@plt>
    */
    throw "TODO: reconstruct 0x29b7460";
}
// XP2 pending 0x29b7490
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AgendaData, GameCore::GOSSIP_AGENDA_WARNING>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29b7490: push   r14
    0x29b7492: push   rbx
    0x29b7493: push   rax
    0x29b7494: mov    r14,rsi
    0x29b7497: mov    rbx,rdi
    0x29b749a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29b749f: lea    rsi,[rbx+0x14]
    0x29b74a3: mov    rdi,r14
    0x29b74a6: add    rsp,0x8
    0x29b74aa: pop    rbx
    0x29b74ab: pop    r14
    0x29b74ad: jmp    1ebbc00 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::AgendaData const&)@plt>
    */
    throw "TODO: reconstruct 0x29b7490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AnarchyData, GameCore::GOSSIP_ANARCHY_BEGINS>
// XP2 pending 0x29c84a0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AnarchyData, GameCore::GOSSIP_ANARCHY_BEGINS>::OccurrenceInstance() {
    /* XP2 assembly
    0x29c84a0: push   rbx
    0x29c84a1: mov    rbx,rdi
    0x29c84a4: mov    esi,0x6fff3f20
    0x29c84a9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29c84ae: mov    rax,QWORD PTR [rip+0x1153e5b]        # 3b1c310 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AnarchyData, (GameCore::GossipTypes)1878998816>+0x50f98>
    0x29c84b5: add    rax,0x10
    0x29c84b9: mov    QWORD PTR [rbx],rax
    0x29c84bc: pop    rbx
    0x29c84bd: ret
    */
    throw "TODO: reconstruct 0x29c84a0";
}
// XP2 pending 0x29c8280
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AnarchyData, GameCore::GOSSIP_ANARCHY_BEGINS>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c8280: push   rbx
    0x29c8281: mov    eax,esi
    0x29c8283: mov    rbx,rdi
    0x29c8286: mov    esi,0x6fff3f20
    0x29c828b: mov    edx,eax
    0x29c828d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29c8292: mov    rax,QWORD PTR [rip+0x1154077]        # 3b1c310 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AnarchyData, (GameCore::GossipTypes)1878998816>+0x50f98>
    0x29c8299: add    rax,0x10
    0x29c829d: mov    QWORD PTR [rbx],rax
    0x29c82a0: pop    rbx
    0x29c82a1: ret
    */
    throw "TODO: reconstruct 0x29c8280";
}
// XP2 pending 0x29c82b0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AnarchyData, GameCore::GOSSIP_ANARCHY_BEGINS>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29c82b0: mov    eax,0xffffffff
    0x29c82b5: ret
    */
    throw "TODO: reconstruct 0x29c82b0";
}
// XP2 pending 0x29c3f50
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AnarchyData, GameCore::GOSSIP_ANARCHY_BEGINS>::GetInstanceType() {
    /* XP2 assembly
    0x29c3f50: mov    eax,0x6fff3f20
    0x29c3f55: ret
    */
    throw "TODO: reconstruct 0x29c3f50";
}
// XP2 pending 0x29c3f60
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AnarchyData, GameCore::GOSSIP_ANARCHY_BEGINS>::CreateBase() {
    /* XP2 assembly
    0x29c3f60: push   rbx
    0x29c3f61: mov    edi,0x28
    0x29c3f66: call   1e72570 <operator new(unsigned long)@plt>
    0x29c3f6b: mov    rbx,rax
    0x29c3f6e: mov    rdi,rbx
    0x29c3f71: call   1e95b10 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AnarchyData, (GameCore::GossipTypes)1878998816>::OccurrenceInstance()@plt>
    0x29c3f76: mov    rax,rbx
    0x29c3f79: pop    rbx
    0x29c3f7a: ret
    */
    throw "TODO: reconstruct 0x29c3f60";
}
// XP2 pending 0x29c3e40
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AnarchyData, GameCore::GOSSIP_ANARCHY_BEGINS> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AnarchyData, GameCore::GOSSIP_ANARCHY_BEGINS>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c3e40: push   rbp
    0x29c3e41: push   rbx
    0x29c3e42: push   rax
    0x29c3e43: mov    ebp,edi
    0x29c3e45: mov    edi,0x28
    0x29c3e4a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c3e4f: mov    rbx,rax
    0x29c3e52: mov    rdi,rbx
    0x29c3e55: mov    esi,ebp
    0x29c3e57: call   1e10940 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AnarchyData, (GameCore::GossipTypes)1878998816>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c3e5c: mov    rax,rbx
    0x29c3e5f: add    rsp,0x8
    0x29c3e63: pop    rbx
    0x29c3e64: pop    rbp
    0x29c3e65: ret
    */
    throw "TODO: reconstruct 0x29c3e40";
}
// XP2 pending 0x29b7820
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AnarchyData, GameCore::GOSSIP_ANARCHY_BEGINS>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29b7820: push   r15
    0x29b7822: push   r14
    0x29b7824: push   r12
    0x29b7826: push   rbx
    0x29b7827: sub    rsp,0x108
    0x29b782e: mov    r15,rcx
    0x29b7831: mov    rbx,rsi
    0x29b7834: mov    edi,DWORD PTR [rdi+0x14]
    0x29b7837: call   1f9f820 <GameCore::Types::GetDisplayName(GameCore::GovernmentTypes)@plt>
    0x29b783c: mov    r14,rax
    0x29b783f: lea    rsi,[rip+0x587ea2]        # 2f3f6e8 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x68>
    0x29b7846: lea    r12,[rsp+0x88]
    0x29b784e: mov    rdi,r12
    0x29b7851: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29b7856: mov    rdi,rbx
    0x29b7859: mov    rsi,r12
    0x29b785c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29b7861: lea    rdi,[rsp+0x88]
    0x29b7869: call   1e2f960 <Localization::String::~String()@plt>
    0x29b786e: lea    r12,[rsp+0x8]
    0x29b7873: mov    rdi,r12
    0x29b7876: mov    rsi,r15
    0x29b7879: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29b787e: mov    rdi,rbx
    0x29b7881: mov    rsi,r12
    0x29b7884: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29b7889: lea    rdi,[rsp+0x8]
    0x29b788e: call   1e2f960 <Localization::String::~String()@plt>
    0x29b7893: mov    rdi,rbx
    0x29b7896: mov    rsi,r14
    0x29b7899: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b789e: mov    al,0x1
    0x29b78a0: add    rsp,0x108
    0x29b78a7: pop    rbx
    0x29b78a8: pop    r12
    0x29b78aa: pop    r14
    0x29b78ac: pop    r15
    0x29b78ae: ret
    0x29b78af: mov    rbx,rax
    0x29b78b2: lea    rdi,[rsp+0x8]
    0x29b78b7: jmp    29b78c4
    0x29b78b9: mov    rbx,rax
    0x29b78bc: lea    rdi,[rsp+0x88]
    0x29b78c4: call   1e2f960 <Localization::String::~String()@plt>
    0x29b78c9: mov    rdi,rbx
    0x29b78cc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29b7820";
}
// XP2 pending 0x29b78e0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AnarchyData, GameCore::GOSSIP_ANARCHY_BEGINS>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29b78e0: ret
    */
    throw "TODO: reconstruct 0x29b78e0";
}
// XP2 pending 0x29b79c0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AnarchyData, GameCore::GOSSIP_ANARCHY_BEGINS>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29b79c0: push   r14
    0x29b79c2: push   rbx
    0x29b79c3: push   rax
    0x29b79c4: mov    r14,rsi
    0x29b79c7: mov    rbx,rdi
    0x29b79ca: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29b79cf: lea    rsi,[rbx+0x14]
    0x29b79d3: mov    rdi,r14
    0x29b79d6: add    rsp,0x8
    0x29b79da: pop    rbx
    0x29b79db: pop    r14
    0x29b79dd: jmp    1f1ad10 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::AnarchyData&)@plt>
    */
    throw "TODO: reconstruct 0x29b79c0";
}
// XP2 pending 0x29b79f0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::AnarchyData, GameCore::GOSSIP_ANARCHY_BEGINS>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29b79f0: push   r14
    0x29b79f2: push   rbx
    0x29b79f3: push   rax
    0x29b79f4: mov    r14,rsi
    0x29b79f7: mov    rbx,rdi
    0x29b79fa: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29b79ff: lea    rsi,[rbx+0x14]
    0x29b7a03: mov    rdi,r14
    0x29b7a06: add    rsp,0x8
    0x29b7a0a: pop    rbx
    0x29b7a0b: pop    r14
    0x29b7a0d: jmp    1e5e680 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::AnarchyData const&)@plt>
    */
    throw "TODO: reconstruct 0x29b79f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_ARTIFACT_EXTRACTED>
// XP2 pending 0x29c8630
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_ARTIFACT_EXTRACTED>::OccurrenceInstance() {
    /* XP2 assembly
    0x29c8630: push   rbx
    0x29c8631: mov    rbx,rdi
    0x29c8634: mov    esi,0x82e8dcc4
    0x29c8639: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29c863e: mov    rax,QWORD PTR [rip+0x1158503]        # 3b20b48 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, (GameCore::GossipTypes)2196298948>+0x55678>
    0x29c8645: add    rax,0x10
    0x29c8649: mov    QWORD PTR [rbx],rax
    0x29c864c: pop    rbx
    0x29c864d: ret
    */
    throw "TODO: reconstruct 0x29c8630";
}
// XP2 pending 0x29c84c0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_ARTIFACT_EXTRACTED>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c84c0: push   rbx
    0x29c84c1: mov    eax,esi
    0x29c84c3: mov    rbx,rdi
    0x29c84c6: mov    esi,0x82e8dcc4
    0x29c84cb: mov    edx,eax
    0x29c84cd: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29c84d2: mov    rax,QWORD PTR [rip+0x115866f]        # 3b20b48 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, (GameCore::GossipTypes)2196298948>+0x55678>
    0x29c84d9: add    rax,0x10
    0x29c84dd: mov    QWORD PTR [rbx],rax
    0x29c84e0: pop    rbx
    0x29c84e1: ret
    */
    throw "TODO: reconstruct 0x29c84c0";
}
// XP2 pending 0x29c84f0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_ARTIFACT_EXTRACTED>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29c84f0: mov    eax,0xffffffff
    0x29c84f5: ret
    */
    throw "TODO: reconstruct 0x29c84f0";
}
// XP2 pending 0x29c4050
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_ARTIFACT_EXTRACTED>::GetInstanceType() {
    /* XP2 assembly
    0x29c4050: mov    eax,0x82e8dcc4
    0x29c4055: ret
    */
    throw "TODO: reconstruct 0x29c4050";
}
// XP2 pending 0x29c4060
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_ARTIFACT_EXTRACTED>::CreateBase() {
    /* XP2 assembly
    0x29c4060: push   rbx
    0x29c4061: mov    edi,0x20
    0x29c4066: call   1e72570 <operator new(unsigned long)@plt>
    0x29c406b: mov    rbx,rax
    0x29c406e: mov    rdi,rbx
    0x29c4071: call   1e2e2b0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, (GameCore::GossipTypes)2196298948>::OccurrenceInstance()@plt>
    0x29c4076: mov    rax,rbx
    0x29c4079: pop    rbx
    0x29c407a: ret
    */
    throw "TODO: reconstruct 0x29c4060";
}
// XP2 pending 0x29c3f80
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_ARTIFACT_EXTRACTED> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_ARTIFACT_EXTRACTED>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c3f80: push   rbp
    0x29c3f81: push   rbx
    0x29c3f82: push   rax
    0x29c3f83: mov    ebp,edi
    0x29c3f85: mov    edi,0x20
    0x29c3f8a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c3f8f: mov    rbx,rax
    0x29c3f92: mov    rdi,rbx
    0x29c3f95: mov    esi,ebp
    0x29c3f97: call   1fb0760 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, (GameCore::GossipTypes)2196298948>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c3f9c: mov    rax,rbx
    0x29c3f9f: add    rsp,0x8
    0x29c3fa3: pop    rbx
    0x29c3fa4: pop    rbp
    0x29c3fa5: ret
    */
    throw "TODO: reconstruct 0x29c3f80";
}
// XP2 pending 0x29b7ae0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_ARTIFACT_EXTRACTED>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29b7ae0: push   r15
    0x29b7ae2: push   r14
    0x29b7ae4: push   r12
    0x29b7ae6: push   rbx
    0x29b7ae7: sub    rsp,0x108
    0x29b7aee: mov    r15,rcx
    0x29b7af1: mov    rbx,rsi
    0x29b7af4: mov    edi,DWORD PTR [rdi+0x14]
    0x29b7af7: call   1ed9320 <GameCore::Types::GetDisplayName(GameCore::GreatWorkTypes)@plt>
    0x29b7afc: mov    r14,rax
    0x29b7aff: lea    rsi,[rip+0x587bfc]        # 2f3f702 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x82>
    0x29b7b06: lea    r12,[rsp+0x88]
    0x29b7b0e: mov    rdi,r12
    0x29b7b11: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29b7b16: mov    rdi,rbx
    0x29b7b19: mov    rsi,r12
    0x29b7b1c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29b7b21: lea    rdi,[rsp+0x88]
    0x29b7b29: call   1e2f960 <Localization::String::~String()@plt>
    0x29b7b2e: lea    r12,[rsp+0x8]
    0x29b7b33: mov    rdi,r12
    0x29b7b36: mov    rsi,r15
    0x29b7b39: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29b7b3e: mov    rdi,rbx
    0x29b7b41: mov    rsi,r12
    0x29b7b44: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29b7b49: lea    rdi,[rsp+0x8]
    0x29b7b4e: call   1e2f960 <Localization::String::~String()@plt>
    0x29b7b53: mov    rdi,rbx
    0x29b7b56: mov    rsi,r14
    0x29b7b59: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b7b5e: mov    al,0x1
    0x29b7b60: add    rsp,0x108
    0x29b7b67: pop    rbx
    0x29b7b68: pop    r12
    0x29b7b6a: pop    r14
    0x29b7b6c: pop    r15
    0x29b7b6e: ret
    0x29b7b6f: mov    rbx,rax
    0x29b7b72: lea    rdi,[rsp+0x8]
    0x29b7b77: jmp    29b7b84
    0x29b7b79: mov    rbx,rax
    0x29b7b7c: lea    rdi,[rsp+0x88]
    0x29b7b84: call   1e2f960 <Localization::String::~String()@plt>
    0x29b7b89: mov    rdi,rbx
    0x29b7b8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29b7ae0";
}
// XP2 pending 0x29b7ba0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_ARTIFACT_EXTRACTED>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29b7ba0: ret
    */
    throw "TODO: reconstruct 0x29b7ba0";
}
// XP2 pending 0x29b7c80
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_ARTIFACT_EXTRACTED>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29b7c80: push   r14
    0x29b7c82: push   rbx
    0x29b7c83: push   rax
    0x29b7c84: mov    r14,rsi
    0x29b7c87: mov    rbx,rdi
    0x29b7c8a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29b7c8f: lea    rsi,[rbx+0x14]
    0x29b7c93: mov    rdi,r14
    0x29b7c96: add    rsp,0x8
    0x29b7c9a: pop    rbx
    0x29b7c9b: pop    r14
    0x29b7c9d: jmp    1f95f80 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::ArtifactData&)@plt>
    */
    throw "TODO: reconstruct 0x29b7c80";
}
// XP2 pending 0x29b7cb0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_ARTIFACT_EXTRACTED>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29b7cb0: push   r14
    0x29b7cb2: push   rbx
    0x29b7cb3: push   rax
    0x29b7cb4: mov    r14,rsi
    0x29b7cb7: mov    rbx,rdi
    0x29b7cba: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29b7cbf: lea    rsi,[rbx+0x14]
    0x29b7cc3: mov    rdi,r14
    0x29b7cc6: add    rsp,0x8
    0x29b7cca: pop    rbx
    0x29b7ccb: pop    r14
    0x29b7ccd: jmp    1f57d10 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::ArtifactData const&)@plt>
    */
    throw "TODO: reconstruct 0x29b7cb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_RELIC_RECEIVED>
// XP2 pending 0x29cbb00
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_RELIC_RECEIVED>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cbb00: push   rbx
    0x29cbb01: mov    rbx,rdi
    0x29cbb04: mov    esi,0x8b2637ec
    0x29cbb09: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cbb0e: mov    rax,QWORD PTR [rip+0x114e67b]        # 3b1a190 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, (GameCore::GossipTypes)2334537708>+0x4c380>
    0x29cbb15: add    rax,0x10
    0x29cbb19: mov    QWORD PTR [rbx],rax
    0x29cbb1c: pop    rbx
    0x29cbb1d: ret
    */
    throw "TODO: reconstruct 0x29cbb00";
}
// XP2 pending 0x29cb8e0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_RELIC_RECEIVED>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cb8e0: push   rbx
    0x29cb8e1: mov    eax,esi
    0x29cb8e3: mov    rbx,rdi
    0x29cb8e6: mov    esi,0x8b2637ec
    0x29cb8eb: mov    edx,eax
    0x29cb8ed: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cb8f2: mov    rax,QWORD PTR [rip+0x114e897]        # 3b1a190 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, (GameCore::GossipTypes)2334537708>+0x4c380>
    0x29cb8f9: add    rax,0x10
    0x29cb8fd: mov    QWORD PTR [rbx],rax
    0x29cb900: pop    rbx
    0x29cb901: ret
    */
    throw "TODO: reconstruct 0x29cb8e0";
}
// XP2 pending 0x29cb910
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_RELIC_RECEIVED>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cb910: mov    eax,0xffffffff
    0x29cb915: ret
    */
    throw "TODO: reconstruct 0x29cb910";
}
// XP2 pending 0x29c63c0
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_RELIC_RECEIVED>::GetInstanceType() {
    /* XP2 assembly
    0x29c63c0: mov    eax,0x8b2637ec
    0x29c63c5: ret
    */
    throw "TODO: reconstruct 0x29c63c0";
}
// XP2 pending 0x29c63d0
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_RELIC_RECEIVED>::CreateBase() {
    /* XP2 assembly
    0x29c63d0: push   rbx
    0x29c63d1: mov    edi,0x20
    0x29c63d6: call   1e72570 <operator new(unsigned long)@plt>
    0x29c63db: mov    rbx,rax
    0x29c63de: mov    rdi,rbx
    0x29c63e1: call   1f35580 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, (GameCore::GossipTypes)2334537708>::OccurrenceInstance()@plt>
    0x29c63e6: mov    rax,rbx
    0x29c63e9: pop    rbx
    0x29c63ea: ret
    */
    throw "TODO: reconstruct 0x29c63d0";
}
// XP2 pending 0x29c62b0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_RELIC_RECEIVED> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_RELIC_RECEIVED>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c62b0: push   rbp
    0x29c62b1: push   rbx
    0x29c62b2: push   rax
    0x29c62b3: mov    ebp,edi
    0x29c62b5: mov    edi,0x20
    0x29c62ba: call   1e72570 <operator new(unsigned long)@plt>
    0x29c62bf: mov    rbx,rax
    0x29c62c2: mov    rdi,rbx
    0x29c62c5: mov    esi,ebp
    0x29c62c7: call   1e66da0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, (GameCore::GossipTypes)2334537708>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c62cc: mov    rax,rbx
    0x29c62cf: add    rsp,0x8
    0x29c62d3: pop    rbx
    0x29c62d4: pop    rbp
    0x29c62d5: ret
    */
    throw "TODO: reconstruct 0x29c62b0";
}
// XP2 pending 0x29be2b0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_RELIC_RECEIVED>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29be2b0: push   r15
    0x29be2b2: push   r14
    0x29be2b4: push   r12
    0x29be2b6: push   rbx
    0x29be2b7: sub    rsp,0x108
    0x29be2be: mov    r15,rcx
    0x29be2c1: mov    rbx,rsi
    0x29be2c4: mov    edi,DWORD PTR [rdi+0x14]
    0x29be2c7: call   1ed9320 <GameCore::Types::GetDisplayName(GameCore::GreatWorkTypes)@plt>
    0x29be2cc: mov    r14,rax
    0x29be2cf: lea    rsi,[rip+0x581834]        # 2f3fb0a <typeinfo name for GameCore::Game::Gossip::Occurrence+0x48a>
    0x29be2d6: lea    r12,[rsp+0x88]
    0x29be2de: mov    rdi,r12
    0x29be2e1: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29be2e6: mov    rdi,rbx
    0x29be2e9: mov    rsi,r12
    0x29be2ec: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29be2f1: lea    rdi,[rsp+0x88]
    0x29be2f9: call   1e2f960 <Localization::String::~String()@plt>
    0x29be2fe: lea    r12,[rsp+0x8]
    0x29be303: mov    rdi,r12
    0x29be306: mov    rsi,r15
    0x29be309: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29be30e: mov    rdi,rbx
    0x29be311: mov    rsi,r12
    0x29be314: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29be319: lea    rdi,[rsp+0x8]
    0x29be31e: call   1e2f960 <Localization::String::~String()@plt>
    0x29be323: mov    rdi,rbx
    0x29be326: mov    rsi,r14
    0x29be329: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29be32e: mov    al,0x1
    0x29be330: add    rsp,0x108
    0x29be337: pop    rbx
    0x29be338: pop    r12
    0x29be33a: pop    r14
    0x29be33c: pop    r15
    0x29be33e: ret
    0x29be33f: mov    rbx,rax
    0x29be342: lea    rdi,[rsp+0x8]
    0x29be347: jmp    29be354
    0x29be349: mov    rbx,rax
    0x29be34c: lea    rdi,[rsp+0x88]
    0x29be354: call   1e2f960 <Localization::String::~String()@plt>
    0x29be359: mov    rdi,rbx
    0x29be35c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29be2b0";
}
// XP2 pending 0x29be370
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_RELIC_RECEIVED>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29be370: ret
    */
    throw "TODO: reconstruct 0x29be370";
}
// XP2 pending 0x29be450
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_RELIC_RECEIVED>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29be450: push   r14
    0x29be452: push   rbx
    0x29be453: push   rax
    0x29be454: mov    r14,rsi
    0x29be457: mov    rbx,rdi
    0x29be45a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29be45f: lea    rsi,[rbx+0x14]
    0x29be463: mov    rdi,r14
    0x29be466: add    rsp,0x8
    0x29be46a: pop    rbx
    0x29be46b: pop    r14
    0x29be46d: jmp    1f95f80 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::ArtifactData&)@plt>
    */
    throw "TODO: reconstruct 0x29be450";
}
// XP2 pending 0x29be480
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ArtifactData, GameCore::GOSSIP_RELIC_RECEIVED>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29be480: push   r14
    0x29be482: push   rbx
    0x29be483: push   rax
    0x29be484: mov    r14,rsi
    0x29be487: mov    rbx,rdi
    0x29be48a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29be48f: lea    rsi,[rbx+0x14]
    0x29be493: mov    rdi,r14
    0x29be496: add    rsp,0x8
    0x29be49a: pop    rbx
    0x29be49b: pop    r14
    0x29be49d: jmp    1f57d10 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::ArtifactData const&)@plt>
    */
    throw "TODO: reconstruct 0x29be480";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_CONSTRUCT_BUILDING>
// XP2 pending 0x29c8c70
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_CONSTRUCT_BUILDING>::OccurrenceInstance() {
    /* XP2 assembly
    0x29c8c70: push   rbx
    0x29c8c71: mov    rbx,rdi
    0x29c8c74: mov    esi,0xb184e30f
    0x29c8c79: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29c8c7e: mov    rax,QWORD PTR [rip+0x114255b]        # 3b0b1e0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, (GameCore::GossipTypes)2978276111>+0x3f870>
    0x29c8c85: add    rax,0x10
    0x29c8c89: mov    QWORD PTR [rbx],rax
    0x29c8c8c: pop    rbx
    0x29c8c8d: ret
    */
    throw "TODO: reconstruct 0x29c8c70";
}
// XP2 pending 0x29c8b00
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_CONSTRUCT_BUILDING>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c8b00: push   rbx
    0x29c8b01: mov    eax,esi
    0x29c8b03: mov    rbx,rdi
    0x29c8b06: mov    esi,0xb184e30f
    0x29c8b0b: mov    edx,eax
    0x29c8b0d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29c8b12: mov    rax,QWORD PTR [rip+0x11426c7]        # 3b0b1e0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, (GameCore::GossipTypes)2978276111>+0x3f870>
    0x29c8b19: add    rax,0x10
    0x29c8b1d: mov    QWORD PTR [rbx],rax
    0x29c8b20: pop    rbx
    0x29c8b21: ret
    */
    throw "TODO: reconstruct 0x29c8b00";
}
// XP2 pending 0x29c8b30
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_CONSTRUCT_BUILDING>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29c8b30: mov    eax,0xffffffff
    0x29c8b35: ret
    */
    throw "TODO: reconstruct 0x29c8b30";
}
// XP2 pending 0x29c44a0
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_CONSTRUCT_BUILDING>::GetInstanceType() {
    /* XP2 assembly
    0x29c44a0: mov    eax,0xb184e30f
    0x29c44a5: ret
    */
    throw "TODO: reconstruct 0x29c44a0";
}
// XP2 pending 0x29c44b0
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_CONSTRUCT_BUILDING>::CreateBase() {
    /* XP2 assembly
    0x29c44b0: push   rbx
    0x29c44b1: mov    edi,0x20
    0x29c44b6: call   1e72570 <operator new(unsigned long)@plt>
    0x29c44bb: mov    rbx,rax
    0x29c44be: mov    rdi,rbx
    0x29c44c1: call   1ea6840 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, (GameCore::GossipTypes)2978276111>::OccurrenceInstance()@plt>
    0x29c44c6: mov    rax,rbx
    0x29c44c9: pop    rbx
    0x29c44ca: ret
    */
    throw "TODO: reconstruct 0x29c44b0";
}
// XP2 pending 0x29c43d0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_CONSTRUCT_BUILDING> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_CONSTRUCT_BUILDING>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c43d0: push   rbp
    0x29c43d1: push   rbx
    0x29c43d2: push   rax
    0x29c43d3: mov    ebp,edi
    0x29c43d5: mov    edi,0x20
    0x29c43da: call   1e72570 <operator new(unsigned long)@plt>
    0x29c43df: mov    rbx,rax
    0x29c43e2: mov    rdi,rbx
    0x29c43e5: mov    esi,ebp
    0x29c43e7: call   1f97310 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, (GameCore::GossipTypes)2978276111>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c43ec: mov    rax,rbx
    0x29c43ef: add    rsp,0x8
    0x29c43f3: pop    rbx
    0x29c43f4: pop    rbp
    0x29c43f5: ret
    */
    throw "TODO: reconstruct 0x29c43d0";
}
// XP2 pending 0x29b8740
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_CONSTRUCT_BUILDING>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29b8740: push   r15
    0x29b8742: push   r14
    0x29b8744: push   r13
    0x29b8746: push   r12
    0x29b8748: push   rbx
    0x29b8749: sub    rsp,0x100
    0x29b8750: mov    r15,rcx
    0x29b8753: mov    r12,rdx
    0x29b8756: mov    r13,rsi
    0x29b8759: mov    rbx,rdi
    0x29b875c: mov    edi,DWORD PTR [rbx+0x18]
    0x29b875f: call   1f31900 <GameCore::Types::GetDisplayName(GameCore::BuildingTypes)@plt>
    0x29b8764: mov    r14,rax
    0x29b8767: mov    rdi,r12
    0x29b876a: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29b876f: mov    esi,DWORD PTR [rbx+0x14]
    0x29b8772: mov    rdi,rax
    0x29b8775: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x29b877a: test   rax,rax
    0x29b877d: je     29b878d
    0x29b877f: mov    rcx,QWORD PTR [rax]
    0x29b8782: mov    rdi,rax
    0x29b8785: call   QWORD PTR [rcx+0x30]
    0x29b8788: mov    r12,rax
    0x29b878b: jmp    29b8794
    0x29b878d: lea    r12,[rip+0x5587c8]        # 2f10f5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3ec>
    0x29b8794: lea    rsi,[rip+0x587006]        # 2f3f7a1 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x121>
    0x29b879b: lea    rbx,[rsp+0x80]
    0x29b87a3: mov    rdi,rbx
    0x29b87a6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29b87ab: mov    rdi,r13
    0x29b87ae: mov    rsi,rbx
    0x29b87b1: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29b87b6: lea    rdi,[rsp+0x80]
    0x29b87be: call   1e2f960 <Localization::String::~String()@plt>
    0x29b87c3: mov    rbx,rsp
    0x29b87c6: mov    rdi,rbx
    0x29b87c9: mov    rsi,r15
    0x29b87cc: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29b87d1: mov    rdi,r13
    0x29b87d4: mov    rsi,rbx
    0x29b87d7: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29b87dc: mov    rdi,rsp
    0x29b87df: call   1e2f960 <Localization::String::~String()@plt>
    0x29b87e4: mov    rdi,r13
    0x29b87e7: mov    rsi,r14
    0x29b87ea: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b87ef: mov    rdi,r13
    0x29b87f2: mov    rsi,r12
    0x29b87f5: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b87fa: mov    al,0x1
    0x29b87fc: add    rsp,0x100
    0x29b8803: pop    rbx
    0x29b8804: pop    r12
    0x29b8806: pop    r13
    0x29b8808: pop    r14
    0x29b880a: pop    r15
    0x29b880c: ret
    0x29b880d: mov    rbx,rax
    0x29b8810: mov    rdi,rsp
    0x29b8813: jmp    29b8820
    0x29b8815: mov    rbx,rax
    0x29b8818: lea    rdi,[rsp+0x80]
    0x29b8820: call   1e2f960 <Localization::String::~String()@plt>
    0x29b8825: mov    rdi,rbx
    0x29b8828: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29b8740";
}
// XP2 pending 0x29b8830
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_CONSTRUCT_BUILDING>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29b8830: ret
    */
    throw "TODO: reconstruct 0x29b8830";
}
// XP2 pending 0x29b8910
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_CONSTRUCT_BUILDING>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29b8910: push   r14
    0x29b8912: push   rbx
    0x29b8913: push   rax
    0x29b8914: mov    r14,rsi
    0x29b8917: mov    rbx,rdi
    0x29b891a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29b891f: lea    rsi,[rbx+0x14]
    0x29b8923: mov    rdi,r14
    0x29b8926: add    rsp,0x8
    0x29b892a: pop    rbx
    0x29b892b: pop    r14
    0x29b892d: jmp    1e75300 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::CityBuildingData&)@plt>
    */
    throw "TODO: reconstruct 0x29b8910";
}
// XP2 pending 0x29b8940
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_CONSTRUCT_BUILDING>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29b8940: push   r14
    0x29b8942: push   rbx
    0x29b8943: push   rax
    0x29b8944: mov    r14,rsi
    0x29b8947: mov    rbx,rdi
    0x29b894a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29b894f: lea    rsi,[rbx+0x14]
    0x29b8953: mov    rdi,r14
    0x29b8956: add    rsp,0x8
    0x29b895a: pop    rbx
    0x29b895b: pop    r14
    0x29b895d: jmp    1f96570 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::CityBuildingData const&)@plt>
    */
    throw "TODO: reconstruct 0x29b8940";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_WONDER_STARTED>
// XP2 pending 0x29cdd30
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_WONDER_STARTED>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cdd30: push   rbx
    0x29cdd31: mov    rbx,rdi
    0x29cdd34: mov    esi,0x1ee05719
    0x29cdd39: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cdd3e: mov    rax,QWORD PTR [rip+0x113c603]        # 3b0a348 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, (GameCore::GossipTypes)518018841>+0x3ab48>
    0x29cdd45: add    rax,0x10
    0x29cdd49: mov    QWORD PTR [rbx],rax
    0x29cdd4c: pop    rbx
    0x29cdd4d: ret
    */
    throw "TODO: reconstruct 0x29cdd30";
}
// XP2 pending 0x29cdbc0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_WONDER_STARTED>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cdbc0: push   rbx
    0x29cdbc1: mov    eax,esi
    0x29cdbc3: mov    rbx,rdi
    0x29cdbc6: mov    esi,0x1ee05719
    0x29cdbcb: mov    edx,eax
    0x29cdbcd: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cdbd2: mov    rax,QWORD PTR [rip+0x113c76f]        # 3b0a348 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, (GameCore::GossipTypes)518018841>+0x3ab48>
    0x29cdbd9: add    rax,0x10
    0x29cdbdd: mov    QWORD PTR [rbx],rax
    0x29cdbe0: pop    rbx
    0x29cdbe1: ret
    */
    throw "TODO: reconstruct 0x29cdbc0";
}
// XP2 pending 0x29cdbf0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_WONDER_STARTED>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cdbf0: mov    eax,0xffffffff
    0x29cdbf5: ret
    */
    throw "TODO: reconstruct 0x29cdbf0";
}
// XP2 pending 0x29c7d00
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_WONDER_STARTED>::GetInstanceType() {
    /* XP2 assembly
    0x29c7d00: mov    eax,0x1ee05719
    0x29c7d05: ret
    */
    throw "TODO: reconstruct 0x29c7d00";
}
// XP2 pending 0x29c7d10
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_WONDER_STARTED>::CreateBase() {
    /* XP2 assembly
    0x29c7d10: push   rbx
    0x29c7d11: mov    edi,0x20
    0x29c7d16: call   1e72570 <operator new(unsigned long)@plt>
    0x29c7d1b: mov    rbx,rax
    0x29c7d1e: mov    rdi,rbx
    0x29c7d21: call   1eec6e0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, (GameCore::GossipTypes)518018841>::OccurrenceInstance()@plt>
    0x29c7d26: mov    rax,rbx
    0x29c7d29: pop    rbx
    0x29c7d2a: ret
    */
    throw "TODO: reconstruct 0x29c7d10";
}
// XP2 pending 0x29c7c30
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_WONDER_STARTED> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_WONDER_STARTED>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c7c30: push   rbp
    0x29c7c31: push   rbx
    0x29c7c32: push   rax
    0x29c7c33: mov    ebp,edi
    0x29c7c35: mov    edi,0x20
    0x29c7c3a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c7c3f: mov    rbx,rax
    0x29c7c42: mov    rdi,rbx
    0x29c7c45: mov    esi,ebp
    0x29c7c47: call   1e40f70 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, (GameCore::GossipTypes)518018841>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c7c4c: mov    rax,rbx
    0x29c7c4f: add    rsp,0x8
    0x29c7c53: pop    rbx
    0x29c7c54: pop    rbp
    0x29c7c55: ret
    */
    throw "TODO: reconstruct 0x29c7c30";
}
// XP2 pending 0x29c3760
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_WONDER_STARTED>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29c3760: push   r15
    0x29c3762: push   r14
    0x29c3764: push   r13
    0x29c3766: push   r12
    0x29c3768: push   rbx
    0x29c3769: sub    rsp,0x100
    0x29c3770: mov    r15,rcx
    0x29c3773: mov    r12,rdx
    0x29c3776: mov    r13,rsi
    0x29c3779: mov    rbx,rdi
    0x29c377c: mov    edi,DWORD PTR [rbx+0x18]
    0x29c377f: call   1f31900 <GameCore::Types::GetDisplayName(GameCore::BuildingTypes)@plt>
    0x29c3784: mov    r14,rax
    0x29c3787: mov    rdi,r12
    0x29c378a: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29c378f: mov    esi,DWORD PTR [rbx+0x14]
    0x29c3792: mov    rdi,rax
    0x29c3795: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x29c379a: test   rax,rax
    0x29c379d: je     29c37ad
    0x29c379f: mov    rcx,QWORD PTR [rax]
    0x29c37a2: mov    rdi,rax
    0x29c37a5: call   QWORD PTR [rcx+0x30]
    0x29c37a8: mov    r12,rax
    0x29c37ab: jmp    29c37b4
    0x29c37ad: lea    r12,[rip+0x54d7a8]        # 2f10f5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3ec>
    0x29c37b4: lea    rsi,[rip+0x57c818]        # 2f3ffd3 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x953>
    0x29c37bb: lea    rbx,[rsp+0x80]
    0x29c37c3: mov    rdi,rbx
    0x29c37c6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c37cb: mov    rdi,r13
    0x29c37ce: mov    rsi,rbx
    0x29c37d1: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c37d6: lea    rdi,[rsp+0x80]
    0x29c37de: call   1e2f960 <Localization::String::~String()@plt>
    0x29c37e3: mov    rbx,rsp
    0x29c37e6: mov    rdi,rbx
    0x29c37e9: mov    rsi,r15
    0x29c37ec: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c37f1: mov    rdi,r13
    0x29c37f4: mov    rsi,rbx
    0x29c37f7: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c37fc: mov    rdi,rsp
    0x29c37ff: call   1e2f960 <Localization::String::~String()@plt>
    0x29c3804: mov    rdi,r13
    0x29c3807: mov    rsi,r12
    0x29c380a: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29c380f: mov    rdi,r13
    0x29c3812: mov    rsi,r14
    0x29c3815: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29c381a: mov    al,0x1
    0x29c381c: add    rsp,0x100
    0x29c3823: pop    rbx
    0x29c3824: pop    r12
    0x29c3826: pop    r13
    0x29c3828: pop    r14
    0x29c382a: pop    r15
    0x29c382c: ret
    0x29c382d: mov    rbx,rax
    0x29c3830: mov    rdi,rsp
    0x29c3833: jmp    29c3840
    0x29c3835: mov    rbx,rax
    0x29c3838: lea    rdi,[rsp+0x80]
    0x29c3840: call   1e2f960 <Localization::String::~String()@plt>
    0x29c3845: mov    rdi,rbx
    0x29c3848: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c3760";
}
// XP2 pending 0x29c3850
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_WONDER_STARTED>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29c3850: ret
    */
    throw "TODO: reconstruct 0x29c3850";
}
// XP2 pending 0x29c3930
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_WONDER_STARTED>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29c3930: push   r14
    0x29c3932: push   rbx
    0x29c3933: push   rax
    0x29c3934: mov    r14,rsi
    0x29c3937: mov    rbx,rdi
    0x29c393a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29c393f: lea    rsi,[rbx+0x14]
    0x29c3943: mov    rdi,r14
    0x29c3946: add    rsp,0x8
    0x29c394a: pop    rbx
    0x29c394b: pop    r14
    0x29c394d: jmp    1e75300 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::CityBuildingData&)@plt>
    */
    throw "TODO: reconstruct 0x29c3930";
}
// XP2 pending 0x29c3960
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityBuildingData, GameCore::GOSSIP_WONDER_STARTED>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29c3960: push   r14
    0x29c3962: push   rbx
    0x29c3963: push   rax
    0x29c3964: mov    r14,rsi
    0x29c3967: mov    rbx,rdi
    0x29c396a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29c396f: lea    rsi,[rbx+0x14]
    0x29c3973: mov    rdi,r14
    0x29c3976: add    rsp,0x8
    0x29c397a: pop    rbx
    0x29c397b: pop    r14
    0x29c397d: jmp    1f96570 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::CityBuildingData const&)@plt>
    */
    throw "TODO: reconstruct 0x29c3960";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_INVASION_STARTED>
// XP2 pending 0x29c8870
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_INVASION_STARTED>::OccurrenceInstance() {
    /* XP2 assembly
    0x29c8870: push   rbx
    0x29c8871: mov    rbx,rdi
    0x29c8874: mov    esi,0x3241f08d
    0x29c8879: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29c887e: mov    rax,QWORD PTR [rip+0x1152b03]        # 3b1b388 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, (GameCore::GossipTypes)843182221>+0x4fd68>
    0x29c8885: add    rax,0x10
    0x29c8889: mov    QWORD PTR [rbx],rax
    0x29c888c: pop    rbx
    0x29c888d: ret
    */
    throw "TODO: reconstruct 0x29c8870";
}
// XP2 pending 0x29c8650
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_INVASION_STARTED>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c8650: push   rbx
    0x29c8651: mov    eax,esi
    0x29c8653: mov    rbx,rdi
    0x29c8656: mov    esi,0x3241f08d
    0x29c865b: mov    edx,eax
    0x29c865d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29c8662: mov    rax,QWORD PTR [rip+0x1152d1f]        # 3b1b388 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, (GameCore::GossipTypes)843182221>+0x4fd68>
    0x29c8669: add    rax,0x10
    0x29c866d: mov    QWORD PTR [rbx],rax
    0x29c8670: pop    rbx
    0x29c8671: ret
    */
    throw "TODO: reconstruct 0x29c8650";
}
// XP2 pending 0x29c8680
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_INVASION_STARTED>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29c8680: mov    eax,0xffffffff
    0x29c8685: ret
    */
    throw "TODO: reconstruct 0x29c8680";
}
// XP2 pending 0x29c4190
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_INVASION_STARTED>::GetInstanceType() {
    /* XP2 assembly
    0x29c4190: mov    eax,0x3241f08d
    0x29c4195: ret
    */
    throw "TODO: reconstruct 0x29c4190";
}
// XP2 pending 0x29c41a0
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_INVASION_STARTED>::CreateBase() {
    /* XP2 assembly
    0x29c41a0: push   rbx
    0x29c41a1: mov    edi,0x20
    0x29c41a6: call   1e72570 <operator new(unsigned long)@plt>
    0x29c41ab: mov    rbx,rax
    0x29c41ae: mov    rdi,rbx
    0x29c41b1: call   1e8f750 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, (GameCore::GossipTypes)843182221>::OccurrenceInstance()@plt>
    0x29c41b6: mov    rax,rbx
    0x29c41b9: pop    rbx
    0x29c41ba: ret
    */
    throw "TODO: reconstruct 0x29c41a0";
}
// XP2 pending 0x29c4080
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_INVASION_STARTED> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_INVASION_STARTED>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c4080: push   rbp
    0x29c4081: push   rbx
    0x29c4082: push   rax
    0x29c4083: mov    ebp,edi
    0x29c4085: mov    edi,0x20
    0x29c408a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c408f: mov    rbx,rax
    0x29c4092: mov    rdi,rbx
    0x29c4095: mov    esi,ebp
    0x29c4097: call   1ea83f0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, (GameCore::GossipTypes)843182221>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c409c: mov    rax,rbx
    0x29c409f: add    rsp,0x8
    0x29c40a3: pop    rbx
    0x29c40a4: pop    rbp
    0x29c40a5: ret
    */
    throw "TODO: reconstruct 0x29c4080";
}
// XP2 pending 0x29b7da0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_INVASION_STARTED>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29b7da0: push   r15
    0x29b7da2: push   r14
    0x29b7da4: push   r12
    0x29b7da6: push   rbx
    0x29b7da7: sub    rsp,0x108
    0x29b7dae: mov    r14,rcx
    0x29b7db1: mov    r12,rsi
    0x29b7db4: mov    rbx,rdi
    0x29b7db7: mov    rdi,rdx
    0x29b7dba: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29b7dbf: mov    esi,DWORD PTR [rbx+0x14]
    0x29b7dc2: mov    rdi,rax
    0x29b7dc5: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x29b7dca: test   rax,rax
    0x29b7dcd: je     29b7ddd
    0x29b7dcf: mov    rcx,QWORD PTR [rax]
    0x29b7dd2: mov    rdi,rax
    0x29b7dd5: call   QWORD PTR [rcx+0x30]
    0x29b7dd8: mov    r15,rax
    0x29b7ddb: jmp    29b7de4
    0x29b7ddd: lea    r15,[rip+0x559178]        # 2f10f5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3ec>
    0x29b7de4: lea    rsi,[rip+0x587935]        # 2f3f720 <typeinfo name for GameCore::Game::Gossip::Occurrence+0xa0>
    0x29b7deb: lea    rbx,[rsp+0x88]
    0x29b7df3: mov    rdi,rbx
    0x29b7df6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29b7dfb: mov    rdi,r12
    0x29b7dfe: mov    rsi,rbx
    0x29b7e01: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29b7e06: lea    rdi,[rsp+0x88]
    0x29b7e0e: call   1e2f960 <Localization::String::~String()@plt>
    0x29b7e13: lea    rbx,[rsp+0x8]
    0x29b7e18: mov    rdi,rbx
    0x29b7e1b: mov    rsi,r14
    0x29b7e1e: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29b7e23: mov    rdi,r12
    0x29b7e26: mov    rsi,rbx
    0x29b7e29: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29b7e2e: lea    rdi,[rsp+0x8]
    0x29b7e33: call   1e2f960 <Localization::String::~String()@plt>
    0x29b7e38: mov    rdi,r12
    0x29b7e3b: mov    rsi,r15
    0x29b7e3e: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b7e43: mov    al,0x1
    0x29b7e45: add    rsp,0x108
    0x29b7e4c: pop    rbx
    0x29b7e4d: pop    r12
    0x29b7e4f: pop    r14
    0x29b7e51: pop    r15
    0x29b7e53: ret
    0x29b7e54: mov    rbx,rax
    0x29b7e57: lea    rdi,[rsp+0x8]
    0x29b7e5c: jmp    29b7e69
    0x29b7e5e: mov    rbx,rax
    0x29b7e61: lea    rdi,[rsp+0x88]
    0x29b7e69: call   1e2f960 <Localization::String::~String()@plt>
    0x29b7e6e: mov    rdi,rbx
    0x29b7e71: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29b7da0";
}
// XP2 pending 0x29b7e80
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_INVASION_STARTED>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29b7e80: ret
    */
    throw "TODO: reconstruct 0x29b7e80";
}
// XP2 pending 0x29b7f60
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_INVASION_STARTED>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29b7f60: push   r14
    0x29b7f62: push   rbx
    0x29b7f63: push   rax
    0x29b7f64: mov    r14,rsi
    0x29b7f67: mov    rbx,rdi
    0x29b7f6a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29b7f6f: lea    rsi,[rbx+0x14]
    0x29b7f73: mov    rdi,r14
    0x29b7f76: add    rsp,0x8
    0x29b7f7a: pop    rbx
    0x29b7f7b: pop    r14
    0x29b7f7d: jmp    1f6c950 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::CityData&)@plt>
    */
    throw "TODO: reconstruct 0x29b7f60";
}
// XP2 pending 0x29b7f90
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_INVASION_STARTED>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29b7f90: push   r14
    0x29b7f92: push   rbx
    0x29b7f93: push   rax
    0x29b7f94: mov    r14,rsi
    0x29b7f97: mov    rbx,rdi
    0x29b7f9a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29b7f9f: lea    rsi,[rbx+0x14]
    0x29b7fa3: mov    rdi,r14
    0x29b7fa6: add    rsp,0x8
    0x29b7faa: pop    rbx
    0x29b7fab: pop    r14
    0x29b7fad: jmp    1e841d0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::CityData const&)@plt>
    */
    throw "TODO: reconstruct 0x29b7f90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_RAID_STARTED>
// XP2 pending 0x29c8930
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_RAID_STARTED>::OccurrenceInstance() {
    /* XP2 assembly
    0x29c8930: push   rbx
    0x29c8931: mov    rbx,rdi
    0x29c8934: mov    esi,0x2435df58
    0x29c8939: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29c893e: mov    rax,QWORD PTR [rip+0x1150843]        # 3b19188 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, (GameCore::GossipTypes)607510360>+0x4da08>
    0x29c8945: add    rax,0x10
    0x29c8949: mov    QWORD PTR [rbx],rax
    0x29c894c: pop    rbx
    0x29c894d: ret
    */
    throw "TODO: reconstruct 0x29c8930";
}
// XP2 pending 0x29c8890
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_RAID_STARTED>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c8890: push   rbx
    0x29c8891: mov    eax,esi
    0x29c8893: mov    rbx,rdi
    0x29c8896: mov    esi,0x2435df58
    0x29c889b: mov    edx,eax
    0x29c889d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29c88a2: mov    rax,QWORD PTR [rip+0x11508df]        # 3b19188 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, (GameCore::GossipTypes)607510360>+0x4da08>
    0x29c88a9: add    rax,0x10
    0x29c88ad: mov    QWORD PTR [rbx],rax
    0x29c88b0: pop    rbx
    0x29c88b1: ret
    */
    throw "TODO: reconstruct 0x29c8890";
}
// XP2 pending 0x29c88c0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_RAID_STARTED>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29c88c0: mov    eax,0xffffffff
    0x29c88c5: ret
    */
    throw "TODO: reconstruct 0x29c88c0";
}
// XP2 pending 0x29c4260
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_RAID_STARTED>::GetInstanceType() {
    /* XP2 assembly
    0x29c4260: mov    eax,0x2435df58
    0x29c4265: ret
    */
    throw "TODO: reconstruct 0x29c4260";
}
// XP2 pending 0x29c4270
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_RAID_STARTED>::CreateBase() {
    /* XP2 assembly
    0x29c4270: push   rbx
    0x29c4271: mov    edi,0x20
    0x29c4276: call   1e72570 <operator new(unsigned long)@plt>
    0x29c427b: mov    rbx,rax
    0x29c427e: mov    rdi,rbx
    0x29c4281: call   1f4bfc0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, (GameCore::GossipTypes)607510360>::OccurrenceInstance()@plt>
    0x29c4286: mov    rax,rbx
    0x29c4289: pop    rbx
    0x29c428a: ret
    */
    throw "TODO: reconstruct 0x29c4270";
}
// XP2 pending 0x29c41c0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_RAID_STARTED> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_RAID_STARTED>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c41c0: push   rbp
    0x29c41c1: push   rbx
    0x29c41c2: push   rax
    0x29c41c3: mov    ebp,edi
    0x29c41c5: mov    edi,0x20
    0x29c41ca: call   1e72570 <operator new(unsigned long)@plt>
    0x29c41cf: mov    rbx,rax
    0x29c41d2: mov    rdi,rbx
    0x29c41d5: mov    esi,ebp
    0x29c41d7: call   1f945f0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, (GameCore::GossipTypes)607510360>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c41dc: mov    rax,rbx
    0x29c41df: add    rsp,0x8
    0x29c41e3: pop    rbx
    0x29c41e4: pop    rbp
    0x29c41e5: ret
    */
    throw "TODO: reconstruct 0x29c41c0";
}
// XP2 pending 0x29b8080
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_RAID_STARTED>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29b8080: push   r15
    0x29b8082: push   r14
    0x29b8084: push   r12
    0x29b8086: push   rbx
    0x29b8087: sub    rsp,0x108
    0x29b808e: mov    r14,rcx
    0x29b8091: mov    r12,rsi
    0x29b8094: mov    rbx,rdi
    0x29b8097: mov    rdi,rdx
    0x29b809a: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29b809f: mov    esi,DWORD PTR [rbx+0x14]
    0x29b80a2: mov    rdi,rax
    0x29b80a5: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x29b80aa: test   rax,rax
    0x29b80ad: je     29b80bd
    0x29b80af: mov    rcx,QWORD PTR [rax]
    0x29b80b2: mov    rdi,rax
    0x29b80b5: call   QWORD PTR [rcx+0x30]
    0x29b80b8: mov    r15,rax
    0x29b80bb: jmp    29b80c4
    0x29b80bd: lea    r15,[rip+0x558e98]        # 2f10f5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3ec>
    0x29b80c4: lea    rsi,[rip+0x58767b]        # 2f3f746 <typeinfo name for GameCore::Game::Gossip::Occurrence+0xc6>
    0x29b80cb: lea    rbx,[rsp+0x88]
    0x29b80d3: mov    rdi,rbx
    0x29b80d6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29b80db: mov    rdi,r12
    0x29b80de: mov    rsi,rbx
    0x29b80e1: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29b80e6: lea    rdi,[rsp+0x88]
    0x29b80ee: call   1e2f960 <Localization::String::~String()@plt>
    0x29b80f3: lea    rbx,[rsp+0x8]
    0x29b80f8: mov    rdi,rbx
    0x29b80fb: mov    rsi,r14
    0x29b80fe: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29b8103: mov    rdi,r12
    0x29b8106: mov    rsi,rbx
    0x29b8109: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29b810e: lea    rdi,[rsp+0x8]
    0x29b8113: call   1e2f960 <Localization::String::~String()@plt>
    0x29b8118: mov    rdi,r12
    0x29b811b: mov    rsi,r15
    0x29b811e: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b8123: mov    al,0x1
    0x29b8125: add    rsp,0x108
    0x29b812c: pop    rbx
    0x29b812d: pop    r12
    0x29b812f: pop    r14
    0x29b8131: pop    r15
    0x29b8133: ret
    0x29b8134: mov    rbx,rax
    0x29b8137: lea    rdi,[rsp+0x8]
    0x29b813c: jmp    29b8149
    0x29b813e: mov    rbx,rax
    0x29b8141: lea    rdi,[rsp+0x88]
    0x29b8149: call   1e2f960 <Localization::String::~String()@plt>
    0x29b814e: mov    rdi,rbx
    0x29b8151: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29b8080";
}
// XP2 pending 0x29b8160
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_RAID_STARTED>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29b8160: ret
    */
    throw "TODO: reconstruct 0x29b8160";
}
// XP2 pending 0x29b8240
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_RAID_STARTED>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29b8240: push   r14
    0x29b8242: push   rbx
    0x29b8243: push   rax
    0x29b8244: mov    r14,rsi
    0x29b8247: mov    rbx,rdi
    0x29b824a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29b824f: lea    rsi,[rbx+0x14]
    0x29b8253: mov    rdi,r14
    0x29b8256: add    rsp,0x8
    0x29b825a: pop    rbx
    0x29b825b: pop    r14
    0x29b825d: jmp    1f6c950 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::CityData&)@plt>
    */
    throw "TODO: reconstruct 0x29b8240";
}
// XP2 pending 0x29b8270
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_BARBARIAN_RAID_STARTED>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29b8270: push   r14
    0x29b8272: push   rbx
    0x29b8273: push   rax
    0x29b8274: mov    r14,rsi
    0x29b8277: mov    rbx,rdi
    0x29b827a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29b827f: lea    rsi,[rbx+0x14]
    0x29b8283: mov    rdi,r14
    0x29b8286: add    rsp,0x8
    0x29b828a: pop    rbx
    0x29b828b: pop    r14
    0x29b828d: jmp    1e841d0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::CityData const&)@plt>
    */
    throw "TODO: reconstruct 0x29b8270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_CITY_BESIEGED>
// XP2 pending 0x29c8f90
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_CITY_BESIEGED>::OccurrenceInstance() {
    /* XP2 assembly
    0x29c8f90: push   rbx
    0x29c8f91: mov    rbx,rdi
    0x29c8f94: mov    esi,0x4bf50250
    0x29c8f99: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29c8f9e: mov    rax,QWORD PTR [rip+0x11515a3]        # 3b1a548 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, (GameCore::GossipTypes)1274348112>+0x4e938>
    0x29c8fa5: add    rax,0x10
    0x29c8fa9: mov    QWORD PTR [rbx],rax
    0x29c8fac: pop    rbx
    0x29c8fad: ret
    */
    throw "TODO: reconstruct 0x29c8f90";
}
// XP2 pending 0x29c8e20
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_CITY_BESIEGED>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c8e20: push   rbx
    0x29c8e21: mov    eax,esi
    0x29c8e23: mov    rbx,rdi
    0x29c8e26: mov    esi,0x4bf50250
    0x29c8e2b: mov    edx,eax
    0x29c8e2d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29c8e32: mov    rax,QWORD PTR [rip+0x115170f]        # 3b1a548 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, (GameCore::GossipTypes)1274348112>+0x4e938>
    0x29c8e39: add    rax,0x10
    0x29c8e3d: mov    QWORD PTR [rbx],rax
    0x29c8e40: pop    rbx
    0x29c8e41: ret
    */
    throw "TODO: reconstruct 0x29c8e20";
}
// XP2 pending 0x29c8e50
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_CITY_BESIEGED>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29c8e50: mov    eax,0xffffffff
    0x29c8e55: ret
    */
    throw "TODO: reconstruct 0x29c8e50";
}
// XP2 pending 0x29c46a0
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_CITY_BESIEGED>::GetInstanceType() {
    /* XP2 assembly
    0x29c46a0: mov    eax,0x4bf50250
    0x29c46a5: ret
    */
    throw "TODO: reconstruct 0x29c46a0";
}
// XP2 pending 0x29c46b0
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_CITY_BESIEGED>::CreateBase() {
    /* XP2 assembly
    0x29c46b0: push   rbx
    0x29c46b1: mov    edi,0x20
    0x29c46b6: call   1e72570 <operator new(unsigned long)@plt>
    0x29c46bb: mov    rbx,rax
    0x29c46be: mov    rdi,rbx
    0x29c46c1: call   1e7d480 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, (GameCore::GossipTypes)1274348112>::OccurrenceInstance()@plt>
    0x29c46c6: mov    rax,rbx
    0x29c46c9: pop    rbx
    0x29c46ca: ret
    */
    throw "TODO: reconstruct 0x29c46b0";
}
// XP2 pending 0x29c45d0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_CITY_BESIEGED> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_CITY_BESIEGED>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c45d0: push   rbp
    0x29c45d1: push   rbx
    0x29c45d2: push   rax
    0x29c45d3: mov    ebp,edi
    0x29c45d5: mov    edi,0x20
    0x29c45da: call   1e72570 <operator new(unsigned long)@plt>
    0x29c45df: mov    rbx,rax
    0x29c45e2: mov    rdi,rbx
    0x29c45e5: mov    esi,ebp
    0x29c45e7: call   1ea4220 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, (GameCore::GossipTypes)1274348112>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c45ec: mov    rax,rbx
    0x29c45ef: add    rsp,0x8
    0x29c45f3: pop    rbx
    0x29c45f4: pop    rbp
    0x29c45f5: ret
    */
    throw "TODO: reconstruct 0x29c45d0";
}
// XP2 pending 0x29b8d10
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_CITY_BESIEGED>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29b8d10: push   r15
    0x29b8d12: push   r14
    0x29b8d14: push   rbx
    0x29b8d15: sub    rsp,0x80
    0x29b8d1c: mov    r15,rsi
    0x29b8d1f: mov    rbx,rdi
    0x29b8d22: mov    rdi,rdx
    0x29b8d25: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29b8d2a: mov    esi,DWORD PTR [rbx+0x14]
    0x29b8d2d: mov    rdi,rax
    0x29b8d30: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x29b8d35: test   rax,rax
    0x29b8d38: je     29b8d48
    0x29b8d3a: mov    rcx,QWORD PTR [rax]
    0x29b8d3d: mov    rdi,rax
    0x29b8d40: call   QWORD PTR [rcx+0x30]
    0x29b8d43: mov    r14,rax
    0x29b8d46: jmp    29b8d4f
    0x29b8d48: lea    r14,[rip+0x55820d]        # 2f10f5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3ec>
    0x29b8d4f: lea    rsi,[rip+0x586a7f]        # 2f3f7d5 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x155>
    0x29b8d56: mov    rbx,rsp
    0x29b8d59: mov    rdi,rbx
    0x29b8d5c: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29b8d61: mov    rdi,r15
    0x29b8d64: mov    rsi,rbx
    0x29b8d67: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29b8d6c: mov    rdi,rsp
    0x29b8d6f: call   1e2f960 <Localization::String::~String()@plt>
    0x29b8d74: mov    rdi,r15
    0x29b8d77: mov    rsi,r14
    0x29b8d7a: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b8d7f: mov    al,0x1
    0x29b8d81: add    rsp,0x80
    0x29b8d88: pop    rbx
    0x29b8d89: pop    r14
    0x29b8d8b: pop    r15
    0x29b8d8d: ret
    0x29b8d8e: mov    rbx,rax
    0x29b8d91: mov    rdi,rsp
    0x29b8d94: call   1e2f960 <Localization::String::~String()@plt>
    0x29b8d99: mov    rdi,rbx
    0x29b8d9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29b8d10";
}
// XP2 pending 0x29b8db0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_CITY_BESIEGED>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29b8db0: ret
    */
    throw "TODO: reconstruct 0x29b8db0";
}
// XP2 pending 0x29b8e90
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_CITY_BESIEGED>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29b8e90: push   r14
    0x29b8e92: push   rbx
    0x29b8e93: push   rax
    0x29b8e94: mov    r14,rsi
    0x29b8e97: mov    rbx,rdi
    0x29b8e9a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29b8e9f: lea    rsi,[rbx+0x14]
    0x29b8ea3: mov    rdi,r14
    0x29b8ea6: add    rsp,0x8
    0x29b8eaa: pop    rbx
    0x29b8eab: pop    r14
    0x29b8ead: jmp    1f6c950 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::CityData&)@plt>
    */
    throw "TODO: reconstruct 0x29b8e90";
}
// XP2 pending 0x29b8ec0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_CITY_BESIEGED>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29b8ec0: push   r14
    0x29b8ec2: push   rbx
    0x29b8ec3: push   rax
    0x29b8ec4: mov    r14,rsi
    0x29b8ec7: mov    rbx,rdi
    0x29b8eca: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29b8ecf: lea    rsi,[rbx+0x14]
    0x29b8ed3: mov    rdi,r14
    0x29b8ed6: add    rsp,0x8
    0x29b8eda: pop    rbx
    0x29b8edb: pop    r14
    0x29b8edd: jmp    1e841d0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::CityData const&)@plt>
    */
    throw "TODO: reconstruct 0x29b8ec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_FOUND_CITY>
// XP2 pending 0x29c9120
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_FOUND_CITY>::OccurrenceInstance() {
    /* XP2 assembly
    0x29c9120: push   rbx
    0x29c9121: mov    rbx,rdi
    0x29c9124: mov    esi,0x4d8666d6
    0x29c9129: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29c912e: mov    rax,QWORD PTR [rip+0x1154eeb]        # 3b1e020 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, (GameCore::GossipTypes)1300653782>+0x522c0>
    0x29c9135: add    rax,0x10
    0x29c9139: mov    QWORD PTR [rbx],rax
    0x29c913c: pop    rbx
    0x29c913d: ret
    */
    throw "TODO: reconstruct 0x29c9120";
}
// XP2 pending 0x29c8fb0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_FOUND_CITY>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c8fb0: push   rbx
    0x29c8fb1: mov    eax,esi
    0x29c8fb3: mov    rbx,rdi
    0x29c8fb6: mov    esi,0x4d8666d6
    0x29c8fbb: mov    edx,eax
    0x29c8fbd: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29c8fc2: mov    rax,QWORD PTR [rip+0x1155057]        # 3b1e020 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, (GameCore::GossipTypes)1300653782>+0x522c0>
    0x29c8fc9: add    rax,0x10
    0x29c8fcd: mov    QWORD PTR [rbx],rax
    0x29c8fd0: pop    rbx
    0x29c8fd1: ret
    */
    throw "TODO: reconstruct 0x29c8fb0";
}
// XP2 pending 0x29c8fe0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_FOUND_CITY>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29c8fe0: mov    eax,0xffffffff
    0x29c8fe5: ret
    */
    throw "TODO: reconstruct 0x29c8fe0";
}
// XP2 pending 0x29c47a0
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_FOUND_CITY>::GetInstanceType() {
    /* XP2 assembly
    0x29c47a0: mov    eax,0x4d8666d6
    0x29c47a5: ret
    */
    throw "TODO: reconstruct 0x29c47a0";
}
// XP2 pending 0x29c47b0
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_FOUND_CITY>::CreateBase() {
    /* XP2 assembly
    0x29c47b0: push   rbx
    0x29c47b1: mov    edi,0x20
    0x29c47b6: call   1e72570 <operator new(unsigned long)@plt>
    0x29c47bb: mov    rbx,rax
    0x29c47be: mov    rdi,rbx
    0x29c47c1: call   1edc380 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, (GameCore::GossipTypes)1300653782>::OccurrenceInstance()@plt>
    0x29c47c6: mov    rax,rbx
    0x29c47c9: pop    rbx
    0x29c47ca: ret
    */
    throw "TODO: reconstruct 0x29c47b0";
}
// XP2 pending 0x29c46d0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_FOUND_CITY> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_FOUND_CITY>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c46d0: push   rbp
    0x29c46d1: push   rbx
    0x29c46d2: push   rax
    0x29c46d3: mov    ebp,edi
    0x29c46d5: mov    edi,0x20
    0x29c46da: call   1e72570 <operator new(unsigned long)@plt>
    0x29c46df: mov    rbx,rax
    0x29c46e2: mov    rdi,rbx
    0x29c46e5: mov    esi,ebp
    0x29c46e7: call   1eb2ad0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, (GameCore::GossipTypes)1300653782>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c46ec: mov    rax,rbx
    0x29c46ef: add    rsp,0x8
    0x29c46f3: pop    rbx
    0x29c46f4: pop    rbp
    0x29c46f5: ret
    */
    throw "TODO: reconstruct 0x29c46d0";
}
// XP2 pending 0x29b8fa0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_FOUND_CITY>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29b8fa0: push   r15
    0x29b8fa2: push   r14
    0x29b8fa4: push   r12
    0x29b8fa6: push   rbx
    0x29b8fa7: sub    rsp,0x108
    0x29b8fae: mov    r14,rcx
    0x29b8fb1: mov    r12,rsi
    0x29b8fb4: mov    rbx,rdi
    0x29b8fb7: mov    rdi,rdx
    0x29b8fba: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29b8fbf: mov    esi,DWORD PTR [rbx+0x14]
    0x29b8fc2: mov    rdi,rax
    0x29b8fc5: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x29b8fca: test   rax,rax
    0x29b8fcd: je     29b8fdd
    0x29b8fcf: mov    rcx,QWORD PTR [rax]
    0x29b8fd2: mov    rdi,rax
    0x29b8fd5: call   QWORD PTR [rcx+0x30]
    0x29b8fd8: mov    r15,rax
    0x29b8fdb: jmp    29b8fe4
    0x29b8fdd: lea    r15,[rip+0x557f78]        # 2f10f5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3ec>
    0x29b8fe4: lea    rsi,[rip+0x586803]        # 2f3f7ee <typeinfo name for GameCore::Game::Gossip::Occurrence+0x16e>
    0x29b8feb: lea    rbx,[rsp+0x88]
    0x29b8ff3: mov    rdi,rbx
    0x29b8ff6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29b8ffb: mov    rdi,r12
    0x29b8ffe: mov    rsi,rbx
    0x29b9001: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29b9006: lea    rdi,[rsp+0x88]
    0x29b900e: call   1e2f960 <Localization::String::~String()@plt>
    0x29b9013: lea    rbx,[rsp+0x8]
    0x29b9018: mov    rdi,rbx
    0x29b901b: mov    rsi,r14
    0x29b901e: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29b9023: mov    rdi,r12
    0x29b9026: mov    rsi,rbx
    0x29b9029: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29b902e: lea    rdi,[rsp+0x8]
    0x29b9033: call   1e2f960 <Localization::String::~String()@plt>
    0x29b9038: mov    rdi,r12
    0x29b903b: mov    rsi,r15
    0x29b903e: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b9043: mov    al,0x1
    0x29b9045: add    rsp,0x108
    0x29b904c: pop    rbx
    0x29b904d: pop    r12
    0x29b904f: pop    r14
    0x29b9051: pop    r15
    0x29b9053: ret
    0x29b9054: mov    rbx,rax
    0x29b9057: lea    rdi,[rsp+0x8]
    0x29b905c: jmp    29b9069
    0x29b905e: mov    rbx,rax
    0x29b9061: lea    rdi,[rsp+0x88]
    0x29b9069: call   1e2f960 <Localization::String::~String()@plt>
    0x29b906e: mov    rdi,rbx
    0x29b9071: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29b8fa0";
}
// XP2 pending 0x29b9080
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_FOUND_CITY>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29b9080: ret
    */
    throw "TODO: reconstruct 0x29b9080";
}
// XP2 pending 0x29b9160
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_FOUND_CITY>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29b9160: push   r14
    0x29b9162: push   rbx
    0x29b9163: push   rax
    0x29b9164: mov    r14,rsi
    0x29b9167: mov    rbx,rdi
    0x29b916a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29b916f: lea    rsi,[rbx+0x14]
    0x29b9173: mov    rdi,r14
    0x29b9176: add    rsp,0x8
    0x29b917a: pop    rbx
    0x29b917b: pop    r14
    0x29b917d: jmp    1f6c950 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::CityData&)@plt>
    */
    throw "TODO: reconstruct 0x29b9160";
}
// XP2 pending 0x29b9190
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_FOUND_CITY>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29b9190: push   r14
    0x29b9192: push   rbx
    0x29b9193: push   rax
    0x29b9194: mov    r14,rsi
    0x29b9197: mov    rbx,rdi
    0x29b919a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29b919f: lea    rsi,[rbx+0x14]
    0x29b91a3: mov    rdi,r14
    0x29b91a6: add    rsp,0x8
    0x29b91aa: pop    rbx
    0x29b91ab: pop    r14
    0x29b91ad: jmp    1e841d0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::CityData const&)@plt>
    */
    throw "TODO: reconstruct 0x29b9190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_POWERED_CITY>
// XP2 pending 0x29cb680
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_POWERED_CITY>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cb680: push   rbx
    0x29cb681: mov    rbx,rdi
    0x29cb684: mov    esi,0x8061f96e
    0x29cb689: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cb68e: mov    rax,QWORD PTR [rip+0x11426eb]        # 3b0dd80 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, (GameCore::GossipTypes)2153904494>+0x401e0>
    0x29cb695: add    rax,0x10
    0x29cb699: mov    QWORD PTR [rbx],rax
    0x29cb69c: pop    rbx
    0x29cb69d: ret
    */
    throw "TODO: reconstruct 0x29cb680";
}
// XP2 pending 0x29cb510
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_POWERED_CITY>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cb510: push   rbx
    0x29cb511: mov    eax,esi
    0x29cb513: mov    rbx,rdi
    0x29cb516: mov    esi,0x8061f96e
    0x29cb51b: mov    edx,eax
    0x29cb51d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cb522: mov    rax,QWORD PTR [rip+0x1142857]        # 3b0dd80 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, (GameCore::GossipTypes)2153904494>+0x401e0>
    0x29cb529: add    rax,0x10
    0x29cb52d: mov    QWORD PTR [rbx],rax
    0x29cb530: pop    rbx
    0x29cb531: ret
    */
    throw "TODO: reconstruct 0x29cb510";
}
// XP2 pending 0x29cb540
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_POWERED_CITY>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cb540: mov    eax,0xffffffff
    0x29cb545: ret
    */
    throw "TODO: reconstruct 0x29cb540";
}
// XP2 pending 0x29c6140
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_POWERED_CITY>::GetInstanceType() {
    /* XP2 assembly
    0x29c6140: mov    eax,0x8061f96e
    0x29c6145: ret
    */
    throw "TODO: reconstruct 0x29c6140";
}
// XP2 pending 0x29c6150
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_POWERED_CITY>::CreateBase() {
    /* XP2 assembly
    0x29c6150: push   rbx
    0x29c6151: mov    edi,0x20
    0x29c6156: call   1e72570 <operator new(unsigned long)@plt>
    0x29c615b: mov    rbx,rax
    0x29c615e: mov    rdi,rbx
    0x29c6161: call   1efe9b0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, (GameCore::GossipTypes)2153904494>::OccurrenceInstance()@plt>
    0x29c6166: mov    rax,rbx
    0x29c6169: pop    rbx
    0x29c616a: ret
    */
    throw "TODO: reconstruct 0x29c6150";
}
// XP2 pending 0x29c6070
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_POWERED_CITY> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_POWERED_CITY>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c6070: push   rbp
    0x29c6071: push   rbx
    0x29c6072: push   rax
    0x29c6073: mov    ebp,edi
    0x29c6075: mov    edi,0x20
    0x29c607a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c607f: mov    rbx,rax
    0x29c6082: mov    rdi,rbx
    0x29c6085: mov    esi,ebp
    0x29c6087: call   1fa3a50 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, (GameCore::GossipTypes)2153904494>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c608c: mov    rax,rbx
    0x29c608f: add    rsp,0x8
    0x29c6093: pop    rbx
    0x29c6094: pop    rbp
    0x29c6095: ret
    */
    throw "TODO: reconstruct 0x29c6070";
}
// XP2 pending 0x29bdcf0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_POWERED_CITY>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bdcf0: push   r15
    0x29bdcf2: push   r14
    0x29bdcf4: push   r12
    0x29bdcf6: push   rbx
    0x29bdcf7: sub    rsp,0x108
    0x29bdcfe: mov    r14,rcx
    0x29bdd01: mov    r12,rsi
    0x29bdd04: mov    rbx,rdi
    0x29bdd07: mov    rdi,rdx
    0x29bdd0a: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29bdd0f: mov    esi,DWORD PTR [rbx+0x14]
    0x29bdd12: mov    rdi,rax
    0x29bdd15: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x29bdd1a: test   rax,rax
    0x29bdd1d: je     29bdd2d
    0x29bdd1f: mov    rcx,QWORD PTR [rax]
    0x29bdd22: mov    rdi,rax
    0x29bdd25: call   QWORD PTR [rcx+0x30]
    0x29bdd28: mov    r15,rax
    0x29bdd2b: jmp    29bdd34
    0x29bdd2d: lea    r15,[rip+0x553228]        # 2f10f5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3ec>
    0x29bdd34: lea    rsi,[rip+0x581d9c]        # 2f3fad7 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x457>
    0x29bdd3b: lea    rbx,[rsp+0x88]
    0x29bdd43: mov    rdi,rbx
    0x29bdd46: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bdd4b: mov    rdi,r12
    0x29bdd4e: mov    rsi,rbx
    0x29bdd51: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bdd56: lea    rdi,[rsp+0x88]
    0x29bdd5e: call   1e2f960 <Localization::String::~String()@plt>
    0x29bdd63: lea    rbx,[rsp+0x8]
    0x29bdd68: mov    rdi,rbx
    0x29bdd6b: mov    rsi,r14
    0x29bdd6e: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bdd73: mov    rdi,r12
    0x29bdd76: mov    rsi,rbx
    0x29bdd79: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bdd7e: lea    rdi,[rsp+0x8]
    0x29bdd83: call   1e2f960 <Localization::String::~String()@plt>
    0x29bdd88: mov    rdi,r12
    0x29bdd8b: mov    rsi,r15
    0x29bdd8e: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bdd93: mov    al,0x1
    0x29bdd95: add    rsp,0x108
    0x29bdd9c: pop    rbx
    0x29bdd9d: pop    r12
    0x29bdd9f: pop    r14
    0x29bdda1: pop    r15
    0x29bdda3: ret
    0x29bdda4: mov    rbx,rax
    0x29bdda7: lea    rdi,[rsp+0x8]
    0x29bddac: jmp    29bddb9
    0x29bddae: mov    rbx,rax
    0x29bddb1: lea    rdi,[rsp+0x88]
    0x29bddb9: call   1e2f960 <Localization::String::~String()@plt>
    0x29bddbe: mov    rdi,rbx
    0x29bddc1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bdcf0";
}
// XP2 pending 0x29bddd0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_POWERED_CITY>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29bddd0: ret
    */
    throw "TODO: reconstruct 0x29bddd0";
}
// XP2 pending 0x29bdeb0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_POWERED_CITY>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29bdeb0: push   r14
    0x29bdeb2: push   rbx
    0x29bdeb3: push   rax
    0x29bdeb4: mov    r14,rsi
    0x29bdeb7: mov    rbx,rdi
    0x29bdeba: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29bdebf: lea    rsi,[rbx+0x14]
    0x29bdec3: mov    rdi,r14
    0x29bdec6: add    rsp,0x8
    0x29bdeca: pop    rbx
    0x29bdecb: pop    r14
    0x29bdecd: jmp    1f6c950 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::CityData&)@plt>
    */
    throw "TODO: reconstruct 0x29bdeb0";
}
// XP2 pending 0x29bdee0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityData, GameCore::GOSSIP_POWERED_CITY>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29bdee0: push   r14
    0x29bdee2: push   rbx
    0x29bdee3: push   rax
    0x29bdee4: mov    r14,rsi
    0x29bdee7: mov    rbx,rdi
    0x29bdeea: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bdeef: lea    rsi,[rbx+0x14]
    0x29bdef3: mov    rdi,r14
    0x29bdef6: add    rsp,0x8
    0x29bdefa: pop    rbx
    0x29bdefb: pop    r14
    0x29bdefd: jmp    1e841d0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::CityData const&)@plt>
    */
    throw "TODO: reconstruct 0x29bdee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityDistrictData, GameCore::GOSSIP_CONSTRUCT_DISTRICT>
// XP2 pending 0x29c9d60
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityDistrictData, GameCore::GOSSIP_CONSTRUCT_DISTRICT>::OccurrenceInstance() {
    /* XP2 assembly
    0x29c9d60: push   rbx
    0x29c9d61: mov    rbx,rdi
    0x29c9d64: mov    esi,0x612ad65c
    0x29c9d69: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29c9d6e: mov    rax,QWORD PTR [rip+0x115676b]        # 3b204e0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityDistrictData, (GameCore::GossipTypes)1630197340>+0x53d88>
    0x29c9d75: add    rax,0x10
    0x29c9d79: mov    QWORD PTR [rbx],rax
    0x29c9d7c: pop    rbx
    0x29c9d7d: ret
    */
    throw "TODO: reconstruct 0x29c9d60";
}
// XP2 pending 0x29c9bf0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityDistrictData, GameCore::GOSSIP_CONSTRUCT_DISTRICT>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c9bf0: push   rbx
    0x29c9bf1: mov    eax,esi
    0x29c9bf3: mov    rbx,rdi
    0x29c9bf6: mov    esi,0x612ad65c
    0x29c9bfb: mov    edx,eax
    0x29c9bfd: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29c9c02: mov    rax,QWORD PTR [rip+0x11568d7]        # 3b204e0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityDistrictData, (GameCore::GossipTypes)1630197340>+0x53d88>
    0x29c9c09: add    rax,0x10
    0x29c9c0d: mov    QWORD PTR [rbx],rax
    0x29c9c10: pop    rbx
    0x29c9c11: ret
    */
    throw "TODO: reconstruct 0x29c9bf0";
}
// XP2 pending 0x29c9c20
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityDistrictData, GameCore::GOSSIP_CONSTRUCT_DISTRICT>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29c9c20: mov    eax,0xffffffff
    0x29c9c25: ret
    */
    throw "TODO: reconstruct 0x29c9c20";
}
// XP2 pending 0x29c5040
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityDistrictData, GameCore::GOSSIP_CONSTRUCT_DISTRICT>::GetInstanceType() {
    /* XP2 assembly
    0x29c5040: mov    eax,0x612ad65c
    0x29c5045: ret
    */
    throw "TODO: reconstruct 0x29c5040";
}
// XP2 pending 0x29c5050
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityDistrictData, GameCore::GOSSIP_CONSTRUCT_DISTRICT>::CreateBase() {
    /* XP2 assembly
    0x29c5050: push   rbx
    0x29c5051: mov    edi,0x20
    0x29c5056: call   1e72570 <operator new(unsigned long)@plt>
    0x29c505b: mov    rbx,rax
    0x29c505e: mov    rdi,rbx
    0x29c5061: call   1e92f10 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityDistrictData, (GameCore::GossipTypes)1630197340>::OccurrenceInstance()@plt>
    0x29c5066: mov    rax,rbx
    0x29c5069: pop    rbx
    0x29c506a: ret
    */
    throw "TODO: reconstruct 0x29c5050";
}
// XP2 pending 0x29c4f70
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityDistrictData, GameCore::GOSSIP_CONSTRUCT_DISTRICT> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityDistrictData, GameCore::GOSSIP_CONSTRUCT_DISTRICT>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c4f70: push   rbp
    0x29c4f71: push   rbx
    0x29c4f72: push   rax
    0x29c4f73: mov    ebp,edi
    0x29c4f75: mov    edi,0x20
    0x29c4f7a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c4f7f: mov    rbx,rax
    0x29c4f82: mov    rdi,rbx
    0x29c4f85: mov    esi,ebp
    0x29c4f87: call   1e0fef0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityDistrictData, (GameCore::GossipTypes)1630197340>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c4f8c: mov    rax,rbx
    0x29c4f8f: add    rsp,0x8
    0x29c4f93: pop    rbx
    0x29c4f94: pop    rbp
    0x29c4f95: ret
    */
    throw "TODO: reconstruct 0x29c4f70";
}
// XP2 pending 0x29bab30
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityDistrictData, GameCore::GOSSIP_CONSTRUCT_DISTRICT>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bab30: push   r15
    0x29bab32: push   r14
    0x29bab34: push   r13
    0x29bab36: push   r12
    0x29bab38: push   rbx
    0x29bab39: sub    rsp,0x100
    0x29bab40: mov    r15,rcx
    0x29bab43: mov    r12,rdx
    0x29bab46: mov    r13,rsi
    0x29bab49: mov    rbx,rdi
    0x29bab4c: mov    edi,DWORD PTR [rbx+0x18]
    0x29bab4f: call   1f47c20 <GameCore::Types::GetDisplayName(GameCore::DistrictTypes)@plt>
    0x29bab54: mov    r14,rax
    0x29bab57: mov    rdi,r12
    0x29bab5a: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29bab5f: mov    esi,DWORD PTR [rbx+0x14]
    0x29bab62: mov    rdi,rax
    0x29bab65: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x29bab6a: test   rax,rax
    0x29bab6d: je     29bab7d
    0x29bab6f: mov    rcx,QWORD PTR [rax]
    0x29bab72: mov    rdi,rax
    0x29bab75: call   QWORD PTR [rcx+0x30]
    0x29bab78: mov    r12,rax
    0x29bab7b: jmp    29bab84
    0x29bab7d: lea    r12,[rip+0x5563d8]        # 2f10f5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3ec>
    0x29bab84: lea    rsi,[rip+0x584d80]        # 2f3f90b <typeinfo name for GameCore::Game::Gossip::Occurrence+0x28b>
    0x29bab8b: lea    rbx,[rsp+0x80]
    0x29bab93: mov    rdi,rbx
    0x29bab96: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bab9b: mov    rdi,r13
    0x29bab9e: mov    rsi,rbx
    0x29baba1: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29baba6: lea    rdi,[rsp+0x80]
    0x29babae: call   1e2f960 <Localization::String::~String()@plt>
    0x29babb3: mov    rbx,rsp
    0x29babb6: mov    rdi,rbx
    0x29babb9: mov    rsi,r15
    0x29babbc: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29babc1: mov    rdi,r13
    0x29babc4: mov    rsi,rbx
    0x29babc7: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29babcc: mov    rdi,rsp
    0x29babcf: call   1e2f960 <Localization::String::~String()@plt>
    0x29babd4: mov    rdi,r13
    0x29babd7: mov    rsi,r14
    0x29babda: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29babdf: mov    rdi,r13
    0x29babe2: mov    rsi,r12
    0x29babe5: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29babea: mov    al,0x1
    0x29babec: add    rsp,0x100
    0x29babf3: pop    rbx
    0x29babf4: pop    r12
    0x29babf6: pop    r13
    0x29babf8: pop    r14
    0x29babfa: pop    r15
    0x29babfc: ret
    0x29babfd: mov    rbx,rax
    0x29bac00: mov    rdi,rsp
    0x29bac03: jmp    29bac10
    0x29bac05: mov    rbx,rax
    0x29bac08: lea    rdi,[rsp+0x80]
    0x29bac10: call   1e2f960 <Localization::String::~String()@plt>
    0x29bac15: mov    rdi,rbx
    0x29bac18: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bab30";
}
// XP2 pending 0x29bac20
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityDistrictData, GameCore::GOSSIP_CONSTRUCT_DISTRICT>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29bac20: ret
    */
    throw "TODO: reconstruct 0x29bac20";
}
// XP2 pending 0x29bad00
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityDistrictData, GameCore::GOSSIP_CONSTRUCT_DISTRICT>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29bad00: push   r14
    0x29bad02: push   rbx
    0x29bad03: push   rax
    0x29bad04: mov    r14,rsi
    0x29bad07: mov    rbx,rdi
    0x29bad0a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29bad0f: lea    rsi,[rbx+0x14]
    0x29bad13: mov    rdi,r14
    0x29bad16: add    rsp,0x8
    0x29bad1a: pop    rbx
    0x29bad1b: pop    r14
    0x29bad1d: jmp    1f9ed10 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::CityDistrictData&)@plt>
    */
    throw "TODO: reconstruct 0x29bad00";
}
// XP2 pending 0x29bad30
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityDistrictData, GameCore::GOSSIP_CONSTRUCT_DISTRICT>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29bad30: push   r14
    0x29bad32: push   rbx
    0x29bad33: push   rax
    0x29bad34: mov    r14,rsi
    0x29bad37: mov    rbx,rdi
    0x29bad3a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bad3f: lea    rsi,[rbx+0x14]
    0x29bad43: mov    rdi,r14
    0x29bad46: add    rsp,0x8
    0x29bad4a: pop    rbx
    0x29bad4b: pop    r14
    0x29bad4d: jmp    1e2e510 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::CityDistrictData const&)@plt>
    */
    throw "TODO: reconstruct 0x29bad30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityStateData, GameCore::GOSSIP_CITY_STATE_INFLUENCE>
// XP2 pending 0x29c95d0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityStateData, GameCore::GOSSIP_CITY_STATE_INFLUENCE>::OccurrenceInstance() {
    /* XP2 assembly
    0x29c95d0: push   rbx
    0x29c95d1: mov    rbx,rdi
    0x29c95d4: mov    esi,0x5076ba0
    0x29c95d9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29c95de: mov    rax,QWORD PTR [rip+0x114bec3]        # 3b154a8 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityStateData, (GameCore::GossipTypes)84372384>+0x49390>
    0x29c95e5: add    rax,0x10
    0x29c95e9: mov    QWORD PTR [rbx],rax
    0x29c95ec: pop    rbx
    0x29c95ed: ret
    */
    throw "TODO: reconstruct 0x29c95d0";
}
// XP2 pending 0x29c9450
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityStateData, GameCore::GOSSIP_CITY_STATE_INFLUENCE>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c9450: push   rbx
    0x29c9451: mov    eax,esi
    0x29c9453: mov    rbx,rdi
    0x29c9456: mov    esi,0x5076ba0
    0x29c945b: mov    edx,eax
    0x29c945d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29c9462: mov    rax,QWORD PTR [rip+0x114c03f]        # 3b154a8 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityStateData, (GameCore::GossipTypes)84372384>+0x49390>
    0x29c9469: add    rax,0x10
    0x29c946d: mov    QWORD PTR [rbx],rax
    0x29c9470: pop    rbx
    0x29c9471: ret
    */
    throw "TODO: reconstruct 0x29c9450";
}
// XP2 pending 0x29c9480
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityStateData, GameCore::GOSSIP_CITY_STATE_INFLUENCE>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29c9480: mov    eax,0xffffffff
    0x29c9485: ret
    */
    throw "TODO: reconstruct 0x29c9480";
}
// XP2 pending 0x29c4aa0
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityStateData, GameCore::GOSSIP_CITY_STATE_INFLUENCE>::GetInstanceType() {
    /* XP2 assembly
    0x29c4aa0: mov    eax,0x5076ba0
    0x29c4aa5: ret
    */
    throw "TODO: reconstruct 0x29c4aa0";
}
// XP2 pending 0x29c4ab0
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityStateData, GameCore::GOSSIP_CITY_STATE_INFLUENCE>::CreateBase() {
    /* XP2 assembly
    0x29c4ab0: push   rbx
    0x29c4ab1: mov    edi,0x20
    0x29c4ab6: call   1e72570 <operator new(unsigned long)@plt>
    0x29c4abb: mov    rbx,rax
    0x29c4abe: mov    rdi,rbx
    0x29c4ac1: call   1eb5af0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityStateData, (GameCore::GossipTypes)84372384>::OccurrenceInstance()@plt>
    0x29c4ac6: mov    rax,rbx
    0x29c4ac9: pop    rbx
    0x29c4aca: ret
    */
    throw "TODO: reconstruct 0x29c4ab0";
}
// XP2 pending 0x29c49d0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityStateData, GameCore::GOSSIP_CITY_STATE_INFLUENCE> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityStateData, GameCore::GOSSIP_CITY_STATE_INFLUENCE>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c49d0: push   rbp
    0x29c49d1: push   rbx
    0x29c49d2: push   rax
    0x29c49d3: mov    ebp,edi
    0x29c49d5: mov    edi,0x20
    0x29c49da: call   1e72570 <operator new(unsigned long)@plt>
    0x29c49df: mov    rbx,rax
    0x29c49e2: mov    rdi,rbx
    0x29c49e5: mov    esi,ebp
    0x29c49e7: call   1f50670 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityStateData, (GameCore::GossipTypes)84372384>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c49ec: mov    rax,rbx
    0x29c49ef: add    rsp,0x8
    0x29c49f3: pop    rbx
    0x29c49f4: pop    rbp
    0x29c49f5: ret
    */
    throw "TODO: reconstruct 0x29c49d0";
}
// XP2 pending 0x29b9850
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityStateData, GameCore::GOSSIP_CITY_STATE_INFLUENCE>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29b9850: push   r15
    0x29b9852: push   r14
    0x29b9854: push   r12
    0x29b9856: push   rbx
    0x29b9857: sub    rsp,0x108
    0x29b985e: mov    r15,rcx
    0x29b9861: mov    rbx,rsi
    0x29b9864: mov    edi,DWORD PTR [rdi+0x14]
    0x29b9867: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29b986c: mov    r14,rax
    0x29b986f: lea    rsi,[rip+0x585fbe]        # 2f3f834 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x1b4>
    0x29b9876: lea    r12,[rsp+0x88]
    0x29b987e: mov    rdi,r12
    0x29b9881: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29b9886: mov    rdi,rbx
    0x29b9889: mov    rsi,r12
    0x29b988c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29b9891: lea    rdi,[rsp+0x88]
    0x29b9899: call   1e2f960 <Localization::String::~String()@plt>
    0x29b989e: lea    r12,[rsp+0x8]
    0x29b98a3: mov    rdi,r12
    0x29b98a6: mov    rsi,r15
    0x29b98a9: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29b98ae: mov    rdi,rbx
    0x29b98b1: mov    rsi,r12
    0x29b98b4: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29b98b9: lea    rdi,[rsp+0x8]
    0x29b98be: call   1e2f960 <Localization::String::~String()@plt>
    0x29b98c3: mov    rdi,r14
    0x29b98c6: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29b98cb: mov    rdi,rax
    0x29b98ce: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29b98d3: mov    rdi,rbx
    0x29b98d6: mov    rsi,rax
    0x29b98d9: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b98de: mov    al,0x1
    0x29b98e0: add    rsp,0x108
    0x29b98e7: pop    rbx
    0x29b98e8: pop    r12
    0x29b98ea: pop    r14
    0x29b98ec: pop    r15
    0x29b98ee: ret
    0x29b98ef: mov    rbx,rax
    0x29b98f2: lea    rdi,[rsp+0x8]
    0x29b98f7: jmp    29b9904
    0x29b98f9: mov    rbx,rax
    0x29b98fc: lea    rdi,[rsp+0x88]
    0x29b9904: call   1e2f960 <Localization::String::~String()@plt>
    0x29b9909: mov    rdi,rbx
    0x29b990c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29b9850";
}
// XP2 pending 0x29b9920
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityStateData, GameCore::GOSSIP_CITY_STATE_INFLUENCE>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29b9920: ret
    */
    throw "TODO: reconstruct 0x29b9920";
}
// XP2 pending 0x29b9a00
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityStateData, GameCore::GOSSIP_CITY_STATE_INFLUENCE>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29b9a00: push   r14
    0x29b9a02: push   rbx
    0x29b9a03: push   rax
    0x29b9a04: mov    r14,rsi
    0x29b9a07: mov    rbx,rdi
    0x29b9a0a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29b9a0f: lea    rsi,[rbx+0x14]
    0x29b9a13: mov    rdi,r14
    0x29b9a16: add    rsp,0x8
    0x29b9a1a: pop    rbx
    0x29b9a1b: pop    r14
    0x29b9a1d: jmp    1fb6530 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::CityStateData&)@plt>
    */
    throw "TODO: reconstruct 0x29b9a00";
}
// XP2 pending 0x29b9a30
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::CityStateData, GameCore::GOSSIP_CITY_STATE_INFLUENCE>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29b9a30: push   r14
    0x29b9a32: push   rbx
    0x29b9a33: push   rax
    0x29b9a34: mov    r14,rsi
    0x29b9a37: mov    rbx,rdi
    0x29b9a3a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29b9a3f: lea    rsi,[rbx+0x14]
    0x29b9a43: mov    rdi,r14
    0x29b9a46: add    rsp,0x8
    0x29b9a4a: pop    rbx
    0x29b9a4b: pop    r14
    0x29b9a4d: jmp    1e436f0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::CityStateData const&)@plt>
    */
    throw "TODO: reconstruct 0x29b9a30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CITY_LIBERATED>
// XP2 pending 0x29c92b0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CITY_LIBERATED>::OccurrenceInstance() {
    /* XP2 assembly
    0x29c92b0: push   rbx
    0x29c92b1: mov    rbx,rdi
    0x29c92b4: mov    esi,0xc0c354eb
    0x29c92b9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29c92be: mov    rax,QWORD PTR [rip+0x11502fb]        # 3b195c0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, (GameCore::GossipTypes)3234026731>+0x4d710>
    0x29c92c5: add    rax,0x10
    0x29c92c9: mov    QWORD PTR [rbx],rax
    0x29c92cc: pop    rbx
    0x29c92cd: ret
    */
    throw "TODO: reconstruct 0x29c92b0";
}
// XP2 pending 0x29c9140
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CITY_LIBERATED>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c9140: push   rbx
    0x29c9141: mov    eax,esi
    0x29c9143: mov    rbx,rdi
    0x29c9146: mov    esi,0xc0c354eb
    0x29c914b: mov    edx,eax
    0x29c914d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29c9152: mov    rax,QWORD PTR [rip+0x1150467]        # 3b195c0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, (GameCore::GossipTypes)3234026731>+0x4d710>
    0x29c9159: add    rax,0x10
    0x29c915d: mov    QWORD PTR [rbx],rax
    0x29c9160: pop    rbx
    0x29c9161: ret
    */
    throw "TODO: reconstruct 0x29c9140";
}
// XP2 pending 0x29c9170
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CITY_LIBERATED>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29c9170: mov    eax,0xffffffff
    0x29c9175: ret
    */
    throw "TODO: reconstruct 0x29c9170";
}
// XP2 pending 0x29c48a0
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CITY_LIBERATED>::GetInstanceType() {
    /* XP2 assembly
    0x29c48a0: mov    eax,0xc0c354eb
    0x29c48a5: ret
    */
    throw "TODO: reconstruct 0x29c48a0";
}
// XP2 pending 0x29c48b0
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CITY_LIBERATED>::CreateBase() {
    /* XP2 assembly
    0x29c48b0: push   rbx
    0x29c48b1: mov    edi,0x20
    0x29c48b6: call   1e72570 <operator new(unsigned long)@plt>
    0x29c48bb: mov    rbx,rax
    0x29c48be: mov    rdi,rbx
    0x29c48c1: call   1e41480 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, (GameCore::GossipTypes)3234026731>::OccurrenceInstance()@plt>
    0x29c48c6: mov    rax,rbx
    0x29c48c9: pop    rbx
    0x29c48ca: ret
    */
    throw "TODO: reconstruct 0x29c48b0";
}
// XP2 pending 0x29c47d0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CITY_LIBERATED> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CITY_LIBERATED>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c47d0: push   rbp
    0x29c47d1: push   rbx
    0x29c47d2: push   rax
    0x29c47d3: mov    ebp,edi
    0x29c47d5: mov    edi,0x20
    0x29c47da: call   1e72570 <operator new(unsigned long)@plt>
    0x29c47df: mov    rbx,rax
    0x29c47e2: mov    rdi,rbx
    0x29c47e5: mov    esi,ebp
    0x29c47e7: call   1e63700 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, (GameCore::GossipTypes)3234026731>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c47ec: mov    rax,rbx
    0x29c47ef: add    rsp,0x8
    0x29c47f3: pop    rbx
    0x29c47f4: pop    rbp
    0x29c47f5: ret
    */
    throw "TODO: reconstruct 0x29c47d0";
}
// XP2 pending 0x29b9270
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CITY_LIBERATED>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29b9270: push   r15
    0x29b9272: push   r14
    0x29b9274: push   r13
    0x29b9276: push   r12
    0x29b9278: push   rbx
    0x29b9279: sub    rsp,0x100
    0x29b9280: mov    r15,rcx
    0x29b9283: mov    r13,rsi
    0x29b9286: mov    rbx,rdi
    0x29b9289: mov    edi,DWORD PTR [rbx+0x14]
    0x29b928c: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29b9291: mov    r14,rax
    0x29b9294: mov    rdi,r14
    0x29b9297: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29b929c: mov    esi,DWORD PTR [rbx+0x18]
    0x29b929f: mov    rdi,rax
    0x29b92a2: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x29b92a7: test   rax,rax
    0x29b92aa: je     29b92ba
    0x29b92ac: mov    rcx,QWORD PTR [rax]
    0x29b92af: mov    rdi,rax
    0x29b92b2: call   QWORD PTR [rcx+0x30]
    0x29b92b5: mov    r12,rax
    0x29b92b8: jmp    29b92c1
    0x29b92ba: lea    r12,[rip+0x557c9b]        # 2f10f5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3ec>
    0x29b92c1: lea    rsi,[rip+0x58653c]        # 2f3f804 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x184>
    0x29b92c8: lea    rbx,[rsp+0x80]
    0x29b92d0: mov    rdi,rbx
    0x29b92d3: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29b92d8: mov    rdi,r13
    0x29b92db: mov    rsi,rbx
    0x29b92de: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29b92e3: lea    rdi,[rsp+0x80]
    0x29b92eb: call   1e2f960 <Localization::String::~String()@plt>
    0x29b92f0: mov    rbx,rsp
    0x29b92f3: mov    rdi,rbx
    0x29b92f6: mov    rsi,r15
    0x29b92f9: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29b92fe: mov    rdi,r13
    0x29b9301: mov    rsi,rbx
    0x29b9304: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29b9309: mov    rdi,rsp
    0x29b930c: call   1e2f960 <Localization::String::~String()@plt>
    0x29b9311: mov    rdi,r13
    0x29b9314: mov    rsi,r12
    0x29b9317: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b931c: mov    rdi,r14
    0x29b931f: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29b9324: mov    rdi,rax
    0x29b9327: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29b932c: mov    rdi,r13
    0x29b932f: mov    rsi,rax
    0x29b9332: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b9337: mov    al,0x1
    0x29b9339: add    rsp,0x100
    0x29b9340: pop    rbx
    0x29b9341: pop    r12
    0x29b9343: pop    r13
    0x29b9345: pop    r14
    0x29b9347: pop    r15
    0x29b9349: ret
    0x29b934a: mov    rbx,rax
    0x29b934d: mov    rdi,rsp
    0x29b9350: jmp    29b935d
    0x29b9352: mov    rbx,rax
    0x29b9355: lea    rdi,[rsp+0x80]
    0x29b935d: call   1e2f960 <Localization::String::~String()@plt>
    0x29b9362: mov    rdi,rbx
    0x29b9365: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29b9270";
}
// XP2 pending 0x29b9370
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CITY_LIBERATED>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29b9370: ret
    */
    throw "TODO: reconstruct 0x29b9370";
}
// XP2 pending 0x29b9450
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CITY_LIBERATED>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29b9450: push   r14
    0x29b9452: push   rbx
    0x29b9453: push   rax
    0x29b9454: mov    r14,rsi
    0x29b9457: mov    rbx,rdi
    0x29b945a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29b945f: lea    rsi,[rbx+0x14]
    0x29b9463: mov    rdi,r14
    0x29b9466: add    rsp,0x8
    0x29b946a: pop    rbx
    0x29b946b: pop    r14
    0x29b946d: jmp    1e0cc00 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::ConquerCityData&)@plt>
    */
    throw "TODO: reconstruct 0x29b9450";
}
// XP2 pending 0x29b9480
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CITY_LIBERATED>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29b9480: push   r14
    0x29b9482: push   rbx
    0x29b9483: push   rax
    0x29b9484: mov    r14,rsi
    0x29b9487: mov    rbx,rdi
    0x29b948a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29b948f: lea    rsi,[rbx+0x14]
    0x29b9493: mov    rdi,r14
    0x29b9496: add    rsp,0x8
    0x29b949a: pop    rbx
    0x29b949b: pop    r14
    0x29b949d: jmp    1e54120 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::ConquerCityData const&)@plt>
    */
    throw "TODO: reconstruct 0x29b9480";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CONQUER_CITY>
// XP2 pending 0x29c9690
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CONQUER_CITY>::OccurrenceInstance() {
    /* XP2 assembly
    0x29c9690: push   rbx
    0x29c9691: mov    rbx,rdi
    0x29c9694: mov    esi,0xe3a97a2
    0x29c9699: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29c969e: mov    rax,QWORD PTR [rip+0x114855b]        # 3b11c00 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, (GameCore::GossipTypes)238720930>+0x459a0>
    0x29c96a5: add    rax,0x10
    0x29c96a9: mov    QWORD PTR [rbx],rax
    0x29c96ac: pop    rbx
    0x29c96ad: ret
    */
    throw "TODO: reconstruct 0x29c9690";
}
// XP2 pending 0x29c95f0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CONQUER_CITY>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c95f0: push   rbx
    0x29c95f1: mov    eax,esi
    0x29c95f3: mov    rbx,rdi
    0x29c95f6: mov    esi,0xe3a97a2
    0x29c95fb: mov    edx,eax
    0x29c95fd: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29c9602: mov    rax,QWORD PTR [rip+0x11485f7]        # 3b11c00 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, (GameCore::GossipTypes)238720930>+0x459a0>
    0x29c9609: add    rax,0x10
    0x29c960d: mov    QWORD PTR [rbx],rax
    0x29c9610: pop    rbx
    0x29c9611: ret
    */
    throw "TODO: reconstruct 0x29c95f0";
}
// XP2 pending 0x29c9620
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CONQUER_CITY>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29c9620: mov    eax,0xffffffff
    0x29c9625: ret
    */
    throw "TODO: reconstruct 0x29c9620";
}
// XP2 pending 0x29c4b70
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CONQUER_CITY>::GetInstanceType() {
    /* XP2 assembly
    0x29c4b70: mov    eax,0xe3a97a2
    0x29c4b75: ret
    */
    throw "TODO: reconstruct 0x29c4b70";
}
// XP2 pending 0x29c4b80
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CONQUER_CITY>::CreateBase() {
    /* XP2 assembly
    0x29c4b80: push   rbx
    0x29c4b81: mov    edi,0x20
    0x29c4b86: call   1e72570 <operator new(unsigned long)@plt>
    0x29c4b8b: mov    rbx,rax
    0x29c4b8e: mov    rdi,rbx
    0x29c4b91: call   1f0a7e0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, (GameCore::GossipTypes)238720930>::OccurrenceInstance()@plt>
    0x29c4b96: mov    rax,rbx
    0x29c4b99: pop    rbx
    0x29c4b9a: ret
    */
    throw "TODO: reconstruct 0x29c4b80";
}
// XP2 pending 0x29c4ad0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CONQUER_CITY> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CONQUER_CITY>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c4ad0: push   rbp
    0x29c4ad1: push   rbx
    0x29c4ad2: push   rax
    0x29c4ad3: mov    ebp,edi
    0x29c4ad5: mov    edi,0x20
    0x29c4ada: call   1e72570 <operator new(unsigned long)@plt>
    0x29c4adf: mov    rbx,rax
    0x29c4ae2: mov    rdi,rbx
    0x29c4ae5: mov    esi,ebp
    0x29c4ae7: call   1f5a700 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, (GameCore::GossipTypes)238720930>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c4aec: mov    rax,rbx
    0x29c4aef: add    rsp,0x8
    0x29c4af3: pop    rbx
    0x29c4af4: pop    rbp
    0x29c4af5: ret
    */
    throw "TODO: reconstruct 0x29c4ad0";
}
// XP2 pending 0x29b9b10
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CONQUER_CITY>::SendGossipToAi(GameCore::Player::Instance & viewer) const {
    /* XP2 assembly
    0x29b9b10: push   r15
    0x29b9b12: push   r14
    0x29b9b14: push   rbx
    0x29b9b15: sub    rsp,0x10
    0x29b9b19: mov    rbx,rdi
    0x29b9b1c: mov    rdi,rsi
    0x29b9b1f: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x29b9b24: mov    r14,rax
    0x29b9b27: mov    ebx,DWORD PTR [rbx+0x10]
    0x29b9b2a: lea    r15,[rsp+0x8]
    0x29b9b2f: mov    esi,0xfffffffb
    0x29b9b34: mov    rdi,r15
    0x29b9b37: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x29b9b3c: mov    rdi,r14
    0x29b9b3f: mov    esi,ebx
    0x29b9b41: mov    rdx,r15
    0x29b9b44: call   1ee6490 <GameCore::AI::Diplomatic::AdjustTrustValue(GameCore::PlayerTypes, FixedPointT<8u>)@plt>
    0x29b9b49: add    rsp,0x10
    0x29b9b4d: pop    rbx
    0x29b9b4e: pop    r14
    0x29b9b50: pop    r15
    0x29b9b52: ret
    */
    throw "TODO: reconstruct 0x29b9b10";
}
// XP2 pending 0x29b9b60
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CONQUER_CITY>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29b9b60: push   r15
    0x29b9b62: push   r14
    0x29b9b64: push   r13
    0x29b9b66: push   r12
    0x29b9b68: push   rbx
    0x29b9b69: sub    rsp,0x180
    0x29b9b70: mov    r15,rcx
    0x29b9b73: mov    r13,rsi
    0x29b9b76: mov    r12,rdi
    0x29b9b79: mov    rdi,rdx
    0x29b9b7c: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29b9b81: mov    esi,DWORD PTR [r12+0x18]
    0x29b9b86: mov    rdi,rax
    0x29b9b89: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x29b9b8e: mov    rbx,rax
    0x29b9b91: test   rbx,rbx
    0x29b9b94: je     29b9c26
    0x29b9b9a: mov    rax,QWORD PTR [rbx]
    0x29b9b9d: mov    rdi,rbx
    0x29b9ba0: call   QWORD PTR [rax+0x30]
    0x29b9ba3: mov    r14,rax
    0x29b9ba6: mov    rdi,rbx
    0x29b9ba9: call   1f0a7c0 <GameCore::City::Instance::IsOriginalCapital() const@plt>
    0x29b9bae: mov    ebx,eax
    0x29b9bb0: mov    edi,DWORD PTR [r12+0x14]
    0x29b9bb5: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29b9bba: mov    rdi,rax
    0x29b9bbd: call   1e83640 <GameCore::Player::Instance::GetCivilizationAdjective() const@plt>
    0x29b9bc2: mov    r12,rax
    0x29b9bc5: test   bl,bl
    0x29b9bc7: je     29b9c2d
    0x29b9bc9: lea    rsi,[rip+0x585c84]        # 2f3f854 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x1d4>
    0x29b9bd0: mov    rbx,rsp
    0x29b9bd3: mov    rdi,rbx
    0x29b9bd6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29b9bdb: mov    rdi,r13
    0x29b9bde: mov    rsi,rbx
    0x29b9be1: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29b9be6: mov    rdi,rsp
    0x29b9be9: call   1e2f960 <Localization::String::~String()@plt>
    0x29b9bee: lea    rbx,[rsp+0x100]
    0x29b9bf6: mov    rdi,rbx
    0x29b9bf9: mov    rsi,r15
    0x29b9bfc: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29b9c01: mov    rdi,r13
    0x29b9c04: mov    rsi,rbx
    0x29b9c07: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29b9c0c: lea    rdi,[rsp+0x100]
    0x29b9c14: call   1e2f960 <Localization::String::~String()@plt>
    0x29b9c19: mov    rdi,r13
    0x29b9c1c: mov    rsi,r12
    0x29b9c1f: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b9c24: jmp    29b9c7d
    0x29b9c26: lea    r14,[rip+0x55732f]        # 2f10f5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3ec>
    0x29b9c2d: lea    rsi,[rip+0x585c40]        # 2f3f874 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x1f4>
    0x29b9c34: mov    rbx,rsp
    0x29b9c37: mov    rdi,rbx
    0x29b9c3a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29b9c3f: mov    rdi,r13
    0x29b9c42: mov    rsi,rbx
    0x29b9c45: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29b9c4a: mov    rdi,rsp
    0x29b9c4d: call   1e2f960 <Localization::String::~String()@plt>
    0x29b9c52: lea    rbx,[rsp+0x80]
    0x29b9c5a: mov    rdi,rbx
    0x29b9c5d: mov    rsi,r15
    0x29b9c60: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29b9c65: mov    rdi,r13
    0x29b9c68: mov    rsi,rbx
    0x29b9c6b: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29b9c70: lea    rdi,[rsp+0x80]
    0x29b9c78: call   1e2f960 <Localization::String::~String()@plt>
    0x29b9c7d: mov    rdi,r13
    0x29b9c80: mov    rsi,r14
    0x29b9c83: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b9c88: mov    al,0x1
    0x29b9c8a: add    rsp,0x180
    0x29b9c91: pop    rbx
    0x29b9c92: pop    r12
    0x29b9c94: pop    r13
    0x29b9c96: pop    r14
    0x29b9c98: pop    r15
    0x29b9c9a: ret
    0x29b9c9b: mov    rbx,rax
    0x29b9c9e: lea    rdi,[rsp+0x100]
    0x29b9ca6: jmp    29b9cbd
    0x29b9ca8: jmp    29b9cb7
    0x29b9caa: mov    rbx,rax
    0x29b9cad: lea    rdi,[rsp+0x80]
    0x29b9cb5: jmp    29b9cbd
    0x29b9cb7: mov    rbx,rax
    0x29b9cba: mov    rdi,rsp
    0x29b9cbd: call   1e2f960 <Localization::String::~String()@plt>
    0x29b9cc2: mov    rdi,rbx
    0x29b9cc5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29b9b60";
}
// XP2 pending 0x29b9da0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CONQUER_CITY>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29b9da0: push   r14
    0x29b9da2: push   rbx
    0x29b9da3: push   rax
    0x29b9da4: mov    r14,rsi
    0x29b9da7: mov    rbx,rdi
    0x29b9daa: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29b9daf: lea    rsi,[rbx+0x14]
    0x29b9db3: mov    rdi,r14
    0x29b9db6: add    rsp,0x8
    0x29b9dba: pop    rbx
    0x29b9dbb: pop    r14
    0x29b9dbd: jmp    1e0cc00 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::ConquerCityData&)@plt>
    */
    throw "TODO: reconstruct 0x29b9da0";
}
// XP2 pending 0x29b9dd0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ConquerCityData, GameCore::GOSSIP_CONQUER_CITY>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29b9dd0: push   r14
    0x29b9dd2: push   rbx
    0x29b9dd3: push   rax
    0x29b9dd4: mov    r14,rsi
    0x29b9dd7: mov    rbx,rdi
    0x29b9dda: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29b9ddf: lea    rsi,[rbx+0x14]
    0x29b9de3: mov    rdi,r14
    0x29b9de6: add    rsp,0x8
    0x29b9dea: pop    rbx
    0x29b9deb: pop    r14
    0x29b9ded: jmp    1e54120 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::ConquerCityData const&)@plt>
    */
    throw "TODO: reconstruct 0x29b9dd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GovernmentData, GameCore::GOSSIP_CHANGE_GOVERNMENT>
// XP2 pending 0x29ca500
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GovernmentData, GameCore::GOSSIP_CHANGE_GOVERNMENT>::OccurrenceInstance() {
    /* XP2 assembly
    0x29ca500: push   rbx
    0x29ca501: mov    rbx,rdi
    0x29ca504: mov    esi,0x3d3f1d74
    0x29ca509: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29ca50e: mov    rax,QWORD PTR [rip+0x113f763]        # 3b09c78 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GovernmentData, (GameCore::GossipTypes)1027546484>+0x3cea8>
    0x29ca515: add    rax,0x10
    0x29ca519: mov    QWORD PTR [rbx],rax
    0x29ca51c: pop    rbx
    0x29ca51d: ret
    */
    throw "TODO: reconstruct 0x29ca500";
}
// XP2 pending 0x29ca390
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GovernmentData, GameCore::GOSSIP_CHANGE_GOVERNMENT>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29ca390: push   rbx
    0x29ca391: mov    eax,esi
    0x29ca393: mov    rbx,rdi
    0x29ca396: mov    esi,0x3d3f1d74
    0x29ca39b: mov    edx,eax
    0x29ca39d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29ca3a2: mov    rax,QWORD PTR [rip+0x113f8cf]        # 3b09c78 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GovernmentData, (GameCore::GossipTypes)1027546484>+0x3cea8>
    0x29ca3a9: add    rax,0x10
    0x29ca3ad: mov    QWORD PTR [rbx],rax
    0x29ca3b0: pop    rbx
    0x29ca3b1: ret
    */
    throw "TODO: reconstruct 0x29ca390";
}
// XP2 pending 0x29ca3c0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GovernmentData, GameCore::GOSSIP_CHANGE_GOVERNMENT>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29ca3c0: mov    eax,0xffffffff
    0x29ca3c5: ret
    */
    throw "TODO: reconstruct 0x29ca3c0";
}
// XP2 pending 0x29c55e0
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GovernmentData, GameCore::GOSSIP_CHANGE_GOVERNMENT>::GetInstanceType() {
    /* XP2 assembly
    0x29c55e0: mov    eax,0x3d3f1d74
    0x29c55e5: ret
    */
    throw "TODO: reconstruct 0x29c55e0";
}
// XP2 pending 0x29c55f0
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GovernmentData, GameCore::GOSSIP_CHANGE_GOVERNMENT>::CreateBase() {
    /* XP2 assembly
    0x29c55f0: push   rbx
    0x29c55f1: mov    edi,0x20
    0x29c55f6: call   1e72570 <operator new(unsigned long)@plt>
    0x29c55fb: mov    rbx,rax
    0x29c55fe: mov    rdi,rbx
    0x29c5601: call   1f61710 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GovernmentData, (GameCore::GossipTypes)1027546484>::OccurrenceInstance()@plt>
    0x29c5606: mov    rax,rbx
    0x29c5609: pop    rbx
    0x29c560a: ret
    */
    throw "TODO: reconstruct 0x29c55f0";
}
// XP2 pending 0x29c5510
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GovernmentData, GameCore::GOSSIP_CHANGE_GOVERNMENT> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GovernmentData, GameCore::GOSSIP_CHANGE_GOVERNMENT>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c5510: push   rbp
    0x29c5511: push   rbx
    0x29c5512: push   rax
    0x29c5513: mov    ebp,edi
    0x29c5515: mov    edi,0x20
    0x29c551a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c551f: mov    rbx,rax
    0x29c5522: mov    rdi,rbx
    0x29c5525: mov    esi,ebp
    0x29c5527: call   1e1dc10 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GovernmentData, (GameCore::GossipTypes)1027546484>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c552c: mov    rax,rbx
    0x29c552f: add    rsp,0x8
    0x29c5533: pop    rbx
    0x29c5534: pop    rbp
    0x29c5535: ret
    */
    throw "TODO: reconstruct 0x29c5510";
}
// XP2 pending 0x29bbbd0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GovernmentData, GameCore::GOSSIP_CHANGE_GOVERNMENT>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bbbd0: push   r15
    0x29bbbd2: push   r14
    0x29bbbd4: push   r12
    0x29bbbd6: push   rbx
    0x29bbbd7: sub    rsp,0x108
    0x29bbbde: mov    r15,rcx
    0x29bbbe1: mov    rbx,rsi
    0x29bbbe4: mov    edi,DWORD PTR [rdi+0x14]
    0x29bbbe7: call   1f9f820 <GameCore::Types::GetDisplayName(GameCore::GovernmentTypes)@plt>
    0x29bbbec: mov    r14,rax
    0x29bbbef: lea    rsi,[rip+0x583da7]        # 2f3f99d <typeinfo name for GameCore::Game::Gossip::Occurrence+0x31d>
    0x29bbbf6: lea    r12,[rsp+0x88]
    0x29bbbfe: mov    rdi,r12
    0x29bbc01: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bbc06: mov    rdi,rbx
    0x29bbc09: mov    rsi,r12
    0x29bbc0c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bbc11: lea    rdi,[rsp+0x88]
    0x29bbc19: call   1e2f960 <Localization::String::~String()@plt>
    0x29bbc1e: lea    r12,[rsp+0x8]
    0x29bbc23: mov    rdi,r12
    0x29bbc26: mov    rsi,r15
    0x29bbc29: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bbc2e: mov    rdi,rbx
    0x29bbc31: mov    rsi,r12
    0x29bbc34: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bbc39: lea    rdi,[rsp+0x8]
    0x29bbc3e: call   1e2f960 <Localization::String::~String()@plt>
    0x29bbc43: mov    rdi,rbx
    0x29bbc46: mov    rsi,r14
    0x29bbc49: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bbc4e: mov    al,0x1
    0x29bbc50: add    rsp,0x108
    0x29bbc57: pop    rbx
    0x29bbc58: pop    r12
    0x29bbc5a: pop    r14
    0x29bbc5c: pop    r15
    0x29bbc5e: ret
    0x29bbc5f: mov    rbx,rax
    0x29bbc62: lea    rdi,[rsp+0x8]
    0x29bbc67: jmp    29bbc74
    0x29bbc69: mov    rbx,rax
    0x29bbc6c: lea    rdi,[rsp+0x88]
    0x29bbc74: call   1e2f960 <Localization::String::~String()@plt>
    0x29bbc79: mov    rdi,rbx
    0x29bbc7c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bbbd0";
}
// XP2 pending 0x29bbc90
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GovernmentData, GameCore::GOSSIP_CHANGE_GOVERNMENT>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29bbc90: ret
    */
    throw "TODO: reconstruct 0x29bbc90";
}
// XP2 pending 0x29bbd70
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GovernmentData, GameCore::GOSSIP_CHANGE_GOVERNMENT>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29bbd70: push   r14
    0x29bbd72: push   rbx
    0x29bbd73: push   rax
    0x29bbd74: mov    r14,rsi
    0x29bbd77: mov    rbx,rdi
    0x29bbd7a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29bbd7f: lea    rsi,[rbx+0x14]
    0x29bbd83: mov    rdi,r14
    0x29bbd86: add    rsp,0x8
    0x29bbd8a: pop    rbx
    0x29bbd8b: pop    r14
    0x29bbd8d: jmp    1e56460 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::GovernmentData&)@plt>
    */
    throw "TODO: reconstruct 0x29bbd70";
}
// XP2 pending 0x29bbda0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GovernmentData, GameCore::GOSSIP_CHANGE_GOVERNMENT>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29bbda0: push   r14
    0x29bbda2: push   rbx
    0x29bbda3: push   rax
    0x29bbda4: mov    r14,rsi
    0x29bbda7: mov    rbx,rdi
    0x29bbdaa: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bbdaf: lea    rsi,[rbx+0x14]
    0x29bbdb3: mov    rdi,r14
    0x29bbdb6: add    rsp,0x8
    0x29bbdba: pop    rbx
    0x29bbdbb: pop    r14
    0x29bbdbd: jmp    1e13260 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::GovernmentData const&)@plt>
    */
    throw "TODO: reconstruct 0x29bbda0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GreatPersonData, GameCore::GOSSIP_GREATPERSON_CREATED>
// XP2 pending 0x29ca370
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GreatPersonData, GameCore::GOSSIP_GREATPERSON_CREATED>::OccurrenceInstance() {
    /* XP2 assembly
    0x29ca370: push   rbx
    0x29ca371: mov    rbx,rdi
    0x29ca374: mov    esi,0xfc984c80
    0x29ca379: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29ca37e: mov    rax,QWORD PTR [rip+0x114a063]        # 3b143e8 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GreatPersonData, (GameCore::GossipTypes)4237839488>+0x47768>
    0x29ca385: add    rax,0x10
    0x29ca389: mov    QWORD PTR [rbx],rax
    0x29ca38c: pop    rbx
    0x29ca38d: ret
    */
    throw "TODO: reconstruct 0x29ca370";
}
// XP2 pending 0x29ca200
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GreatPersonData, GameCore::GOSSIP_GREATPERSON_CREATED>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29ca200: push   rbx
    0x29ca201: mov    eax,esi
    0x29ca203: mov    rbx,rdi
    0x29ca206: mov    esi,0xfc984c80
    0x29ca20b: mov    edx,eax
    0x29ca20d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29ca212: mov    rax,QWORD PTR [rip+0x114a1cf]        # 3b143e8 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GreatPersonData, (GameCore::GossipTypes)4237839488>+0x47768>
    0x29ca219: add    rax,0x10
    0x29ca21d: mov    QWORD PTR [rbx],rax
    0x29ca220: pop    rbx
    0x29ca221: ret
    */
    throw "TODO: reconstruct 0x29ca200";
}
// XP2 pending 0x29ca230
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GreatPersonData, GameCore::GOSSIP_GREATPERSON_CREATED>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29ca230: mov    eax,0xffffffff
    0x29ca235: ret
    */
    throw "TODO: reconstruct 0x29ca230";
}
// XP2 pending 0x29c54e0
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GreatPersonData, GameCore::GOSSIP_GREATPERSON_CREATED>::GetInstanceType() {
    /* XP2 assembly
    0x29c54e0: mov    eax,0xfc984c80
    0x29c54e5: ret
    */
    throw "TODO: reconstruct 0x29c54e0";
}
// XP2 pending 0x29c54f0
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GreatPersonData, GameCore::GOSSIP_GREATPERSON_CREATED>::CreateBase() {
    /* XP2 assembly
    0x29c54f0: push   rbx
    0x29c54f1: mov    edi,0x28
    0x29c54f6: call   1e72570 <operator new(unsigned long)@plt>
    0x29c54fb: mov    rbx,rax
    0x29c54fe: mov    rdi,rbx
    0x29c5501: call   1f1f470 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GreatPersonData, (GameCore::GossipTypes)4237839488>::OccurrenceInstance()@plt>
    0x29c5506: mov    rax,rbx
    0x29c5509: pop    rbx
    0x29c550a: ret
    */
    throw "TODO: reconstruct 0x29c54f0";
}
// XP2 pending 0x29c5410
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GreatPersonData, GameCore::GOSSIP_GREATPERSON_CREATED> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GreatPersonData, GameCore::GOSSIP_GREATPERSON_CREATED>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c5410: push   rbp
    0x29c5411: push   rbx
    0x29c5412: push   rax
    0x29c5413: mov    ebp,edi
    0x29c5415: mov    edi,0x28
    0x29c541a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c541f: mov    rbx,rax
    0x29c5422: mov    rdi,rbx
    0x29c5425: mov    esi,ebp
    0x29c5427: call   1e61bb0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GreatPersonData, (GameCore::GossipTypes)4237839488>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c542c: mov    rax,rbx
    0x29c542f: add    rsp,0x8
    0x29c5433: pop    rbx
    0x29c5434: pop    rbp
    0x29c5435: ret
    */
    throw "TODO: reconstruct 0x29c5410";
}
// XP2 pending 0x29bb920
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GreatPersonData, GameCore::GOSSIP_GREATPERSON_CREATED>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bb920: push   r15
    0x29bb922: push   r14
    0x29bb924: push   r13
    0x29bb926: push   r12
    0x29bb928: push   rbx
    0x29bb929: sub    rsp,0x100
    0x29bb930: mov    r12,rcx
    0x29bb933: mov    r13,rsi
    0x29bb936: mov    rbx,rdi
    0x29bb939: mov    edi,DWORD PTR [rbx+0x14]
    0x29bb93c: call   1e3f950 <GameCore::Types::GetDisplayName(GameCore::UnitTypes)@plt>
    0x29bb941: mov    r14,rax
    0x29bb944: mov    edi,DWORD PTR [rbx+0x1c]
    0x29bb947: call   1fa0780 <GameCore::Types::GetDisplayName(GameCore::GreatPersonIndividualTypes)@plt>
    0x29bb94c: mov    r15,rax
    0x29bb94f: lea    rsi,[rip+0x584028]        # 2f3f97e <typeinfo name for GameCore::Game::Gossip::Occurrence+0x2fe>
    0x29bb956: lea    rbx,[rsp+0x80]
    0x29bb95e: mov    rdi,rbx
    0x29bb961: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bb966: mov    rdi,r13
    0x29bb969: mov    rsi,rbx
    0x29bb96c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bb971: lea    rdi,[rsp+0x80]
    0x29bb979: call   1e2f960 <Localization::String::~String()@plt>
    0x29bb97e: mov    rbx,rsp
    0x29bb981: mov    rdi,rbx
    0x29bb984: mov    rsi,r12
    0x29bb987: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bb98c: mov    rdi,r13
    0x29bb98f: mov    rsi,rbx
    0x29bb992: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bb997: mov    rdi,rsp
    0x29bb99a: call   1e2f960 <Localization::String::~String()@plt>
    0x29bb99f: mov    rdi,r13
    0x29bb9a2: mov    rsi,r14
    0x29bb9a5: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bb9aa: mov    rdi,r13
    0x29bb9ad: mov    rsi,r15
    0x29bb9b0: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bb9b5: mov    al,0x1
    0x29bb9b7: add    rsp,0x100
    0x29bb9be: pop    rbx
    0x29bb9bf: pop    r12
    0x29bb9c1: pop    r13
    0x29bb9c3: pop    r14
    0x29bb9c5: pop    r15
    0x29bb9c7: ret
    0x29bb9c8: mov    rbx,rax
    0x29bb9cb: mov    rdi,rsp
    0x29bb9ce: jmp    29bb9db
    0x29bb9d0: mov    rbx,rax
    0x29bb9d3: lea    rdi,[rsp+0x80]
    0x29bb9db: call   1e2f960 <Localization::String::~String()@plt>
    0x29bb9e0: mov    rdi,rbx
    0x29bb9e3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bb920";
}
// XP2 pending 0x29bb9f0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GreatPersonData, GameCore::GOSSIP_GREATPERSON_CREATED>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29bb9f0: ret
    */
    throw "TODO: reconstruct 0x29bb9f0";
}
// XP2 pending 0x29bbad0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GreatPersonData, GameCore::GOSSIP_GREATPERSON_CREATED>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29bbad0: push   r14
    0x29bbad2: push   rbx
    0x29bbad3: push   rax
    0x29bbad4: mov    r14,rsi
    0x29bbad7: mov    rbx,rdi
    0x29bbada: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29bbadf: lea    rsi,[rbx+0x14]
    0x29bbae3: mov    rdi,r14
    0x29bbae6: add    rsp,0x8
    0x29bbaea: pop    rbx
    0x29bbaeb: pop    r14
    0x29bbaed: jmp    1fb2de0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::GreatPersonData&)@plt>
    */
    throw "TODO: reconstruct 0x29bbad0";
}
// XP2 pending 0x29bbb00
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::GreatPersonData, GameCore::GOSSIP_GREATPERSON_CREATED>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29bbb00: push   r14
    0x29bbb02: push   rbx
    0x29bbb03: push   rax
    0x29bbb04: mov    r14,rsi
    0x29bbb07: mov    rbx,rdi
    0x29bbb0a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bbb0f: lea    rsi,[rbx+0x14]
    0x29bbb13: mov    rdi,r14
    0x29bbb16: add    rsp,0x8
    0x29bbb1a: pop    rbx
    0x29bbb1b: pop    r14
    0x29bbb1d: jmp    1dff610 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::GreatPersonData const&)@plt>
    */
    throw "TODO: reconstruct 0x29bbb00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ALLIED>
// XP2 pending 0x29c8260
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ALLIED>::OccurrenceInstance() {
    /* XP2 assembly
    0x29c8260: push   rbx
    0x29c8261: mov    rbx,rdi
    0x29c8264: mov    esi,0x38465c27
    0x29c8269: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29c826e: mov    rax,QWORD PTR [rip+0x115280b]        # 3b1aa80 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)944135207>+0x4f818>
    0x29c8275: add    rax,0x10
    0x29c8279: mov    QWORD PTR [rbx],rax
    0x29c827c: pop    rbx
    0x29c827d: ret
    */
    throw "TODO: reconstruct 0x29c8260";
}
// XP2 pending 0x29c8100
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ALLIED>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c8100: push   rbx
    0x29c8101: mov    eax,esi
    0x29c8103: mov    rbx,rdi
    0x29c8106: mov    esi,0x38465c27
    0x29c810b: mov    edx,eax
    0x29c810d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29c8112: mov    rax,QWORD PTR [rip+0x1152967]        # 3b1aa80 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)944135207>+0x4f818>
    0x29c8119: add    rax,0x10
    0x29c811d: mov    QWORD PTR [rbx],rax
    0x29c8120: pop    rbx
    0x29c8121: ret
    */
    throw "TODO: reconstruct 0x29c8100";
}
// XP2 pending 0x29c3e10
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ALLIED>::GetInstanceType() {
    /* XP2 assembly
    0x29c3e10: mov    eax,0x38465c27
    0x29c3e15: ret
    */
    throw "TODO: reconstruct 0x29c3e10";
}
// XP2 pending 0x29c3e20
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ALLIED>::CreateBase() {
    /* XP2 assembly
    0x29c3e20: push   rbx
    0x29c3e21: mov    edi,0x20
    0x29c3e26: call   1e72570 <operator new(unsigned long)@plt>
    0x29c3e2b: mov    rbx,rax
    0x29c3e2e: mov    rdi,rbx
    0x29c3e31: call   1f2be90 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)944135207>::OccurrenceInstance()@plt>
    0x29c3e36: mov    rax,rbx
    0x29c3e39: pop    rbx
    0x29c3e3a: ret
    */
    throw "TODO: reconstruct 0x29c3e20";
}
// XP2 pending 0x29c3d40
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ALLIED> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ALLIED>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c3d40: push   rbp
    0x29c3d41: push   rbx
    0x29c3d42: push   rax
    0x29c3d43: mov    ebp,edi
    0x29c3d45: mov    edi,0x20
    0x29c3d4a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c3d4f: mov    rbx,rax
    0x29c3d52: mov    rdi,rbx
    0x29c3d55: mov    esi,ebp
    0x29c3d57: call   1f60730 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)944135207>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c3d5c: mov    rax,rbx
    0x29c3d5f: add    rsp,0x8
    0x29c3d63: pop    rbx
    0x29c3d64: pop    rbp
    0x29c3d65: ret
    */
    throw "TODO: reconstruct 0x29c3d40";
}
// XP2 pending 0x29b7560
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ALLIED>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29b7560: push   r15
    0x29b7562: push   r14
    0x29b7564: push   r12
    0x29b7566: push   rbx
    0x29b7567: sub    rsp,0x108
    0x29b756e: mov    r15,rcx
    0x29b7571: mov    rbx,rsi
    0x29b7574: mov    edi,DWORD PTR [rdi+0x14]
    0x29b7577: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29b757c: mov    r14,rax
    0x29b757f: lea    rsi,[rip+0x588150]        # 2f3f6d6 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x56>
    0x29b7586: lea    r12,[rsp+0x88]
    0x29b758e: mov    rdi,r12
    0x29b7591: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29b7596: mov    rdi,rbx
    0x29b7599: mov    rsi,r12
    0x29b759c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29b75a1: lea    rdi,[rsp+0x88]
    0x29b75a9: call   1e2f960 <Localization::String::~String()@plt>
    0x29b75ae: lea    r12,[rsp+0x8]
    0x29b75b3: mov    rdi,r12
    0x29b75b6: mov    rsi,r15
    0x29b75b9: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29b75be: mov    rdi,rbx
    0x29b75c1: mov    rsi,r12
    0x29b75c4: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29b75c9: lea    rdi,[rsp+0x8]
    0x29b75ce: call   1e2f960 <Localization::String::~String()@plt>
    0x29b75d3: mov    rdi,r14
    0x29b75d6: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29b75db: mov    rdi,rax
    0x29b75de: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29b75e3: mov    rdi,rbx
    0x29b75e6: mov    rsi,rax
    0x29b75e9: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b75ee: mov    al,0x1
    0x29b75f0: add    rsp,0x108
    0x29b75f7: pop    rbx
    0x29b75f8: pop    r12
    0x29b75fa: pop    r14
    0x29b75fc: pop    r15
    0x29b75fe: ret
    0x29b75ff: mov    rbx,rax
    0x29b7602: lea    rdi,[rsp+0x8]
    0x29b7607: jmp    29b7614
    0x29b7609: mov    rbx,rax
    0x29b760c: lea    rdi,[rsp+0x88]
    0x29b7614: call   1e2f960 <Localization::String::~String()@plt>
    0x29b7619: mov    rdi,rbx
    0x29b761c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29b7560";
}
// XP2 pending 0x29b7630
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ALLIED>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29b7630: mov    eax,DWORD PTR [rdi+0x14]
    0x29b7633: ret
    */
    throw "TODO: reconstruct 0x29b7630";
}
// XP2 pending 0x29b7640
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ALLIED>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29b7640: ret
    */
    throw "TODO: reconstruct 0x29b7640";
}
// XP2 pending 0x29b7720
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ALLIED>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29b7720: push   r14
    0x29b7722: push   rbx
    0x29b7723: push   rax
    0x29b7724: mov    r14,rsi
    0x29b7727: mov    rbx,rdi
    0x29b772a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29b772f: lea    rsi,[rbx+0x14]
    0x29b7733: mov    rdi,r14
    0x29b7736: add    rsp,0x8
    0x29b773a: pop    rbx
    0x29b773b: pop    r14
    0x29b773d: jmp    1f7c8c0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::OtherPlayerData&)@plt>
    */
    throw "TODO: reconstruct 0x29b7720";
}
// XP2 pending 0x29b7750
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ALLIED>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29b7750: push   r14
    0x29b7752: push   rbx
    0x29b7753: push   rax
    0x29b7754: mov    r14,rsi
    0x29b7757: mov    rbx,rdi
    0x29b775a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29b775f: lea    rsi,[rbx+0x14]
    0x29b7763: mov    rdi,r14
    0x29b7766: add    rsp,0x8
    0x29b776a: pop    rbx
    0x29b776b: pop    r14
    0x29b776d: jmp    1e526d0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::OtherPlayerData const&)@plt>
    */
    throw "TODO: reconstruct 0x29b7750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ATTACK_LAUNCHED>
// XP2 pending 0x29ca8d0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ATTACK_LAUNCHED>::OccurrenceInstance() {
    /* XP2 assembly
    0x29ca8d0: push   rbx
    0x29ca8d1: mov    rbx,rdi
    0x29ca8d4: mov    esi,0xe04317b
    0x29ca8d9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29ca8de: mov    rax,QWORD PTR [rip+0x113d7eb]        # 3b080d0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)235155835>+0x3b060>
    0x29ca8e5: add    rax,0x10
    0x29ca8e9: mov    QWORD PTR [rbx],rax
    0x29ca8ec: pop    rbx
    0x29ca8ed: ret
    */
    throw "TODO: reconstruct 0x29ca8d0";
}
// XP2 pending 0x29ca6b0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ATTACK_LAUNCHED>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29ca6b0: push   rbx
    0x29ca6b1: mov    eax,esi
    0x29ca6b3: mov    rbx,rdi
    0x29ca6b6: mov    esi,0xe04317b
    0x29ca6bb: mov    edx,eax
    0x29ca6bd: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29ca6c2: mov    rax,QWORD PTR [rip+0x113da07]        # 3b080d0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)235155835>+0x3b060>
    0x29ca6c9: add    rax,0x10
    0x29ca6cd: mov    QWORD PTR [rbx],rax
    0x29ca6d0: pop    rbx
    0x29ca6d1: ret
    */
    throw "TODO: reconstruct 0x29ca6b0";
}
// XP2 pending 0x29ca6e0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ATTACK_LAUNCHED>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29ca6e0: mov    eax,0xffffffff
    0x29ca6e5: ret
    */
    throw "TODO: reconstruct 0x29ca6e0";
}
// XP2 pending 0x29c5830
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ATTACK_LAUNCHED>::GetInstanceType() {
    /* XP2 assembly
    0x29c5830: mov    eax,0xe04317b
    0x29c5835: ret
    */
    throw "TODO: reconstruct 0x29c5830";
}
// XP2 pending 0x29c5840
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ATTACK_LAUNCHED>::CreateBase() {
    /* XP2 assembly
    0x29c5840: push   rbx
    0x29c5841: mov    edi,0x20
    0x29c5846: call   1e72570 <operator new(unsigned long)@plt>
    0x29c584b: mov    rbx,rax
    0x29c584e: mov    rdi,rbx
    0x29c5851: call   1f52fc0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)235155835>::OccurrenceInstance()@plt>
    0x29c5856: mov    rax,rbx
    0x29c5859: pop    rbx
    0x29c585a: ret
    */
    throw "TODO: reconstruct 0x29c5840";
}
// XP2 pending 0x29c5720
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ATTACK_LAUNCHED> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ATTACK_LAUNCHED>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c5720: push   rbp
    0x29c5721: push   rbx
    0x29c5722: push   rax
    0x29c5723: mov    ebp,edi
    0x29c5725: mov    edi,0x20
    0x29c572a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c572f: mov    rbx,rax
    0x29c5732: mov    rdi,rbx
    0x29c5735: mov    esi,ebp
    0x29c5737: call   1e26f90 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)235155835>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c573c: mov    rax,rbx
    0x29c573f: add    rsp,0x8
    0x29c5743: pop    rbx
    0x29c5744: pop    rbp
    0x29c5745: ret
    */
    throw "TODO: reconstruct 0x29c5720";
}
// XP2 pending 0x29bc190
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ATTACK_LAUNCHED>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bc190: push   r15
    0x29bc192: push   r14
    0x29bc194: push   r13
    0x29bc196: push   r12
    0x29bc198: push   rbx
    0x29bc199: sub    rsp,0x100
    0x29bc1a0: mov    r14,rcx
    0x29bc1a3: mov    r15,rsi
    0x29bc1a6: mov    r12,rdi
    0x29bc1a9: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x29bc1ae: mov    rdi,rax
    0x29bc1b1: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x29bc1b6: mov    rbx,rax
    0x29bc1b9: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x29bc1be: mov    r13,rax
    0x29bc1c1: mov    esi,DWORD PTR [r12+0x14]
    0x29bc1c6: mov    rdi,rbx
    0x29bc1c9: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x29bc1ce: mov    rdi,rax
    0x29bc1d1: call   1fb8e88 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const@plt>
    0x29bc1d6: mov    rdi,r13
    0x29bc1d9: mov    esi,eax
    0x29bc1db: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x29bc1e0: mov    rbx,rax
    0x29bc1e3: test   rbx,rbx
    0x29bc1e6: je     29bc24f
    0x29bc1e8: lea    rsi,[rip+0x5837e6]        # 2f3f9d5 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x355>
    0x29bc1ef: lea    r12,[rsp+0x80]
    0x29bc1f7: mov    rdi,r12
    0x29bc1fa: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bc1ff: mov    rdi,r15
    0x29bc202: mov    rsi,r12
    0x29bc205: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bc20a: lea    rdi,[rsp+0x80]
    0x29bc212: call   1e2f960 <Localization::String::~String()@plt>
    0x29bc217: mov    r12,rsp
    0x29bc21a: mov    rdi,r12
    0x29bc21d: mov    rsi,r14
    0x29bc220: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bc225: mov    rdi,r15
    0x29bc228: mov    rsi,r12
    0x29bc22b: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bc230: mov    rdi,rsp
    0x29bc233: call   1e2f960 <Localization::String::~String()@plt>
    0x29bc238: mov    rdi,rbx
    0x29bc23b: call   1ed8ff0 <GameCore::Definition::Civilization::GetName() const@plt>
    0x29bc240: mov    rdi,r15
    0x29bc243: mov    rsi,rax
    0x29bc246: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bc24b: mov    al,0x1
    0x29bc24d: jmp    29bc251
    0x29bc24f: xor    eax,eax
    0x29bc251: add    rsp,0x100
    0x29bc258: pop    rbx
    0x29bc259: pop    r12
    0x29bc25b: pop    r13
    0x29bc25d: pop    r14
    0x29bc25f: pop    r15
    0x29bc261: ret
    0x29bc262: mov    rbx,rax
    0x29bc265: mov    rdi,rsp
    0x29bc268: jmp    29bc275
    0x29bc26a: mov    rbx,rax
    0x29bc26d: lea    rdi,[rsp+0x80]
    0x29bc275: call   1e2f960 <Localization::String::~String()@plt>
    0x29bc27a: mov    rdi,rbx
    0x29bc27d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bc190";
}
// XP2 pending 0x29bc290
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ATTACK_LAUNCHED>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29bc290: ret
    */
    throw "TODO: reconstruct 0x29bc290";
}
// XP2 pending 0x29bc370
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ATTACK_LAUNCHED>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29bc370: push   r14
    0x29bc372: push   rbx
    0x29bc373: push   rax
    0x29bc374: mov    r14,rsi
    0x29bc377: mov    rbx,rdi
    0x29bc37a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29bc37f: lea    rsi,[rbx+0x14]
    0x29bc383: mov    rdi,r14
    0x29bc386: add    rsp,0x8
    0x29bc38a: pop    rbx
    0x29bc38b: pop    r14
    0x29bc38d: jmp    1f7c8c0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::OtherPlayerData&)@plt>
    */
    throw "TODO: reconstruct 0x29bc370";
}
// XP2 pending 0x29bc3a0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_ATTACK_LAUNCHED>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29bc3a0: push   r14
    0x29bc3a2: push   rbx
    0x29bc3a3: push   rax
    0x29bc3a4: mov    r14,rsi
    0x29bc3a7: mov    rbx,rdi
    0x29bc3aa: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bc3af: lea    rsi,[rbx+0x14]
    0x29bc3b3: mov    rdi,r14
    0x29bc3b6: add    rsp,0x8
    0x29bc3ba: pop    rbx
    0x29bc3bb: pop    r14
    0x29bc3bd: jmp    1e526d0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::OtherPlayerData const&)@plt>
    */
    throw "TODO: reconstruct 0x29bc3a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_CITY_RAZED>
// XP2 pending 0x29c9430
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_CITY_RAZED>::OccurrenceInstance() {
    /* XP2 assembly
    0x29c9430: push   rbx
    0x29c9431: mov    rbx,rdi
    0x29c9434: mov    esi,0xa351da44
    0x29c9439: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29c943e: mov    rax,QWORD PTR [rip+0x11542fb]        # 3b1d740 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)2740050500>+0x51740>
    0x29c9445: add    rax,0x10
    0x29c9449: mov    QWORD PTR [rbx],rax
    0x29c944c: pop    rbx
    0x29c944d: ret
    */
    throw "TODO: reconstruct 0x29c9430";
}
// XP2 pending 0x29c92d0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_CITY_RAZED>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c92d0: push   rbx
    0x29c92d1: mov    eax,esi
    0x29c92d3: mov    rbx,rdi
    0x29c92d6: mov    esi,0xa351da44
    0x29c92db: mov    edx,eax
    0x29c92dd: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29c92e2: mov    rax,QWORD PTR [rip+0x1154457]        # 3b1d740 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)2740050500>+0x51740>
    0x29c92e9: add    rax,0x10
    0x29c92ed: mov    QWORD PTR [rbx],rax
    0x29c92f0: pop    rbx
    0x29c92f1: ret
    */
    throw "TODO: reconstruct 0x29c92d0";
}
// XP2 pending 0x29c49a0
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_CITY_RAZED>::GetInstanceType() {
    /* XP2 assembly
    0x29c49a0: mov    eax,0xa351da44
    0x29c49a5: ret
    */
    throw "TODO: reconstruct 0x29c49a0";
}
// XP2 pending 0x29c49b0
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_CITY_RAZED>::CreateBase() {
    /* XP2 assembly
    0x29c49b0: push   rbx
    0x29c49b1: mov    edi,0x20
    0x29c49b6: call   1e72570 <operator new(unsigned long)@plt>
    0x29c49bb: mov    rbx,rax
    0x29c49be: mov    rdi,rbx
    0x29c49c1: call   1e3bc80 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)2740050500>::OccurrenceInstance()@plt>
    0x29c49c6: mov    rax,rbx
    0x29c49c9: pop    rbx
    0x29c49ca: ret
    */
    throw "TODO: reconstruct 0x29c49b0";
}
// XP2 pending 0x29c48d0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_CITY_RAZED> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_CITY_RAZED>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c48d0: push   rbp
    0x29c48d1: push   rbx
    0x29c48d2: push   rax
    0x29c48d3: mov    ebp,edi
    0x29c48d5: mov    edi,0x20
    0x29c48da: call   1e72570 <operator new(unsigned long)@plt>
    0x29c48df: mov    rbx,rax
    0x29c48e2: mov    rdi,rbx
    0x29c48e5: mov    esi,ebp
    0x29c48e7: call   1f1d0a0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)2740050500>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c48ec: mov    rax,rbx
    0x29c48ef: add    rsp,0x8
    0x29c48f3: pop    rbx
    0x29c48f4: pop    rbp
    0x29c48f5: ret
    */
    throw "TODO: reconstruct 0x29c48d0";
}
// XP2 pending 0x29b9550
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_CITY_RAZED>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29b9550: push   r15
    0x29b9552: push   r14
    0x29b9554: push   r12
    0x29b9556: push   rbx
    0x29b9557: sub    rsp,0x108
    0x29b955e: mov    r15,rcx
    0x29b9561: mov    rbx,rsi
    0x29b9564: mov    edi,DWORD PTR [rdi+0x14]
    0x29b9567: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29b956c: mov    r14,rax
    0x29b956f: lea    rsi,[rip+0x5862a8]        # 2f3f81e <typeinfo name for GameCore::Game::Gossip::Occurrence+0x19e>
    0x29b9576: lea    r12,[rsp+0x88]
    0x29b957e: mov    rdi,r12
    0x29b9581: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29b9586: mov    rdi,rbx
    0x29b9589: mov    rsi,r12
    0x29b958c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29b9591: lea    rdi,[rsp+0x88]
    0x29b9599: call   1e2f960 <Localization::String::~String()@plt>
    0x29b959e: lea    r12,[rsp+0x8]
    0x29b95a3: mov    rdi,r12
    0x29b95a6: mov    rsi,r15
    0x29b95a9: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29b95ae: mov    rdi,rbx
    0x29b95b1: mov    rsi,r12
    0x29b95b4: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29b95b9: lea    rdi,[rsp+0x8]
    0x29b95be: call   1e2f960 <Localization::String::~String()@plt>
    0x29b95c3: mov    rdi,r14
    0x29b95c6: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29b95cb: mov    rdi,rax
    0x29b95ce: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29b95d3: mov    rdi,rbx
    0x29b95d6: mov    rsi,rax
    0x29b95d9: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b95de: mov    al,0x1
    0x29b95e0: add    rsp,0x108
    0x29b95e7: pop    rbx
    0x29b95e8: pop    r12
    0x29b95ea: pop    r14
    0x29b95ec: pop    r15
    0x29b95ee: ret
    0x29b95ef: mov    rbx,rax
    0x29b95f2: lea    rdi,[rsp+0x8]
    0x29b95f7: jmp    29b9604
    0x29b95f9: mov    rbx,rax
    0x29b95fc: lea    rdi,[rsp+0x88]
    0x29b9604: call   1e2f960 <Localization::String::~String()@plt>
    0x29b9609: mov    rdi,rbx
    0x29b960c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29b9550";
}
// XP2 pending 0x29b9620
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_CITY_RAZED>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29b9620: mov    eax,DWORD PTR [rdi+0x14]
    0x29b9623: ret
    */
    throw "TODO: reconstruct 0x29b9620";
}
// XP2 pending 0x29b9630
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_CITY_RAZED>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29b9630: ret
    */
    throw "TODO: reconstruct 0x29b9630";
}
// XP2 pending 0x29b9710
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_CITY_RAZED>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29b9710: push   r14
    0x29b9712: push   rbx
    0x29b9713: push   rax
    0x29b9714: mov    r14,rsi
    0x29b9717: mov    rbx,rdi
    0x29b971a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29b971f: lea    rsi,[rbx+0x14]
    0x29b9723: mov    rdi,r14
    0x29b9726: add    rsp,0x8
    0x29b972a: pop    rbx
    0x29b972b: pop    r14
    0x29b972d: jmp    1f7c8c0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::OtherPlayerData&)@plt>
    */
    throw "TODO: reconstruct 0x29b9710";
}
// XP2 pending 0x29b9740
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_CITY_RAZED>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29b9740: push   r14
    0x29b9742: push   rbx
    0x29b9743: push   rax
    0x29b9744: mov    r14,rsi
    0x29b9747: mov    rbx,rdi
    0x29b974a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29b974f: lea    rsi,[rbx+0x14]
    0x29b9753: mov    rdi,r14
    0x29b9756: add    rsp,0x8
    0x29b975a: pop    rbx
    0x29b975b: pop    r14
    0x29b975d: jmp    1e526d0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::OtherPlayerData const&)@plt>
    */
    throw "TODO: reconstruct 0x29b9740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DECLARED_FRIENDSHIP>
// XP2 pending 0x29c99a0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DECLARED_FRIENDSHIP>::OccurrenceInstance() {
    /* XP2 assembly
    0x29c99a0: push   rbx
    0x29c99a1: mov    rbx,rdi
    0x29c99a4: mov    esi,0x3e5b74ae
    0x29c99a9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29c99ae: mov    rax,QWORD PTR [rip+0x11512bb]        # 3b1ac70 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)1046181038>+0x4e820>
    0x29c99b5: add    rax,0x10
    0x29c99b9: mov    QWORD PTR [rbx],rax
    0x29c99bc: pop    rbx
    0x29c99bd: ret
    */
    throw "TODO: reconstruct 0x29c99a0";
}
// XP2 pending 0x29c9840
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DECLARED_FRIENDSHIP>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c9840: push   rbx
    0x29c9841: mov    eax,esi
    0x29c9843: mov    rbx,rdi
    0x29c9846: mov    esi,0x3e5b74ae
    0x29c984b: mov    edx,eax
    0x29c984d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29c9852: mov    rax,QWORD PTR [rip+0x1151417]        # 3b1ac70 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)1046181038>+0x4e820>
    0x29c9859: add    rax,0x10
    0x29c985d: mov    QWORD PTR [rbx],rax
    0x29c9860: pop    rbx
    0x29c9861: ret
    */
    throw "TODO: reconstruct 0x29c9840";
}
// XP2 pending 0x29c4d70
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DECLARED_FRIENDSHIP>::GetInstanceType() {
    /* XP2 assembly
    0x29c4d70: mov    eax,0x3e5b74ae
    0x29c4d75: ret
    */
    throw "TODO: reconstruct 0x29c4d70";
}
// XP2 pending 0x29c4d80
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DECLARED_FRIENDSHIP>::CreateBase() {
    /* XP2 assembly
    0x29c4d80: push   rbx
    0x29c4d81: mov    edi,0x20
    0x29c4d86: call   1e72570 <operator new(unsigned long)@plt>
    0x29c4d8b: mov    rbx,rax
    0x29c4d8e: mov    rdi,rbx
    0x29c4d91: call   1e972e0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)1046181038>::OccurrenceInstance()@plt>
    0x29c4d96: mov    rax,rbx
    0x29c4d99: pop    rbx
    0x29c4d9a: ret
    */
    throw "TODO: reconstruct 0x29c4d80";
}
// XP2 pending 0x29c4ca0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DECLARED_FRIENDSHIP> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DECLARED_FRIENDSHIP>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c4ca0: push   rbp
    0x29c4ca1: push   rbx
    0x29c4ca2: push   rax
    0x29c4ca3: mov    ebp,edi
    0x29c4ca5: mov    edi,0x20
    0x29c4caa: call   1e72570 <operator new(unsigned long)@plt>
    0x29c4caf: mov    rbx,rax
    0x29c4cb2: mov    rdi,rbx
    0x29c4cb5: mov    esi,ebp
    0x29c4cb7: call   1ef9d70 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)1046181038>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c4cbc: mov    rax,rbx
    0x29c4cbf: add    rsp,0x8
    0x29c4cc3: pop    rbx
    0x29c4cc4: pop    rbp
    0x29c4cc5: ret
    */
    throw "TODO: reconstruct 0x29c4ca0";
}
// XP2 pending 0x29ba1e0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DECLARED_FRIENDSHIP>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29ba1e0: push   r15
    0x29ba1e2: push   r14
    0x29ba1e4: push   r12
    0x29ba1e6: push   rbx
    0x29ba1e7: sub    rsp,0x108
    0x29ba1ee: mov    r15,rcx
    0x29ba1f1: mov    rbx,rsi
    0x29ba1f4: mov    edi,DWORD PTR [rdi+0x14]
    0x29ba1f7: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29ba1fc: mov    r14,rax
    0x29ba1ff: lea    rsi,[rip+0x5856bb]        # 2f3f8c1 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x241>
    0x29ba206: lea    r12,[rsp+0x88]
    0x29ba20e: mov    rdi,r12
    0x29ba211: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29ba216: mov    rdi,rbx
    0x29ba219: mov    rsi,r12
    0x29ba21c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29ba221: lea    rdi,[rsp+0x88]
    0x29ba229: call   1e2f960 <Localization::String::~String()@plt>
    0x29ba22e: lea    r12,[rsp+0x8]
    0x29ba233: mov    rdi,r12
    0x29ba236: mov    rsi,r15
    0x29ba239: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29ba23e: mov    rdi,rbx
    0x29ba241: mov    rsi,r12
    0x29ba244: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29ba249: lea    rdi,[rsp+0x8]
    0x29ba24e: call   1e2f960 <Localization::String::~String()@plt>
    0x29ba253: mov    rdi,r14
    0x29ba256: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29ba25b: mov    rdi,rax
    0x29ba25e: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29ba263: mov    rdi,rbx
    0x29ba266: mov    rsi,rax
    0x29ba269: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29ba26e: mov    al,0x1
    0x29ba270: add    rsp,0x108
    0x29ba277: pop    rbx
    0x29ba278: pop    r12
    0x29ba27a: pop    r14
    0x29ba27c: pop    r15
    0x29ba27e: ret
    0x29ba27f: mov    rbx,rax
    0x29ba282: lea    rdi,[rsp+0x8]
    0x29ba287: jmp    29ba294
    0x29ba289: mov    rbx,rax
    0x29ba28c: lea    rdi,[rsp+0x88]
    0x29ba294: call   1e2f960 <Localization::String::~String()@plt>
    0x29ba299: mov    rdi,rbx
    0x29ba29c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ba1e0";
}
// XP2 pending 0x29ba2b0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DECLARED_FRIENDSHIP>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29ba2b0: mov    eax,DWORD PTR [rdi+0x14]
    0x29ba2b3: ret
    */
    throw "TODO: reconstruct 0x29ba2b0";
}
// XP2 pending 0x29ba2c0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DECLARED_FRIENDSHIP>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29ba2c0: ret
    */
    throw "TODO: reconstruct 0x29ba2c0";
}
// XP2 pending 0x29ba3a0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DECLARED_FRIENDSHIP>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29ba3a0: push   r14
    0x29ba3a2: push   rbx
    0x29ba3a3: push   rax
    0x29ba3a4: mov    r14,rsi
    0x29ba3a7: mov    rbx,rdi
    0x29ba3aa: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29ba3af: lea    rsi,[rbx+0x14]
    0x29ba3b3: mov    rdi,r14
    0x29ba3b6: add    rsp,0x8
    0x29ba3ba: pop    rbx
    0x29ba3bb: pop    r14
    0x29ba3bd: jmp    1f7c8c0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::OtherPlayerData&)@plt>
    */
    throw "TODO: reconstruct 0x29ba3a0";
}
// XP2 pending 0x29ba3d0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DECLARED_FRIENDSHIP>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29ba3d0: push   r14
    0x29ba3d2: push   rbx
    0x29ba3d3: push   rax
    0x29ba3d4: mov    r14,rsi
    0x29ba3d7: mov    rbx,rdi
    0x29ba3da: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29ba3df: lea    rsi,[rbx+0x14]
    0x29ba3e3: mov    rdi,r14
    0x29ba3e6: add    rsp,0x8
    0x29ba3ea: pop    rbx
    0x29ba3eb: pop    r14
    0x29ba3ed: jmp    1e526d0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::OtherPlayerData const&)@plt>
    */
    throw "TODO: reconstruct 0x29ba3d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DELEGATION>
// XP2 pending 0x29c9b20
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DELEGATION>::OccurrenceInstance() {
    /* XP2 assembly
    0x29c9b20: push   rbx
    0x29c9b21: mov    rbx,rdi
    0x29c9b24: mov    esi,0x3c138b9
    0x29c9b29: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29c9b2e: mov    rax,QWORD PTR [rip+0x1147b9b]        # 3b116d0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)62994617>+0x45130>
    0x29c9b35: add    rax,0x10
    0x29c9b39: mov    QWORD PTR [rbx],rax
    0x29c9b3c: pop    rbx
    0x29c9b3d: ret
    */
    throw "TODO: reconstruct 0x29c9b20";
}
// XP2 pending 0x29c99c0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DELEGATION>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c99c0: push   rbx
    0x29c99c1: mov    eax,esi
    0x29c99c3: mov    rbx,rdi
    0x29c99c6: mov    esi,0x3c138b9
    0x29c99cb: mov    edx,eax
    0x29c99cd: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29c99d2: mov    rax,QWORD PTR [rip+0x1147cf7]        # 3b116d0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)62994617>+0x45130>
    0x29c99d9: add    rax,0x10
    0x29c99dd: mov    QWORD PTR [rbx],rax
    0x29c99e0: pop    rbx
    0x29c99e1: ret
    */
    throw "TODO: reconstruct 0x29c99c0";
}
// XP2 pending 0x29c4e70
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DELEGATION>::GetInstanceType() {
    /* XP2 assembly
    0x29c4e70: mov    eax,0x3c138b9
    0x29c4e75: ret
    */
    throw "TODO: reconstruct 0x29c4e70";
}
// XP2 pending 0x29c4e80
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DELEGATION>::CreateBase() {
    /* XP2 assembly
    0x29c4e80: push   rbx
    0x29c4e81: mov    edi,0x20
    0x29c4e86: call   1e72570 <operator new(unsigned long)@plt>
    0x29c4e8b: mov    rbx,rax
    0x29c4e8e: mov    rdi,rbx
    0x29c4e91: call   1e19300 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)62994617>::OccurrenceInstance()@plt>
    0x29c4e96: mov    rax,rbx
    0x29c4e99: pop    rbx
    0x29c4e9a: ret
    */
    throw "TODO: reconstruct 0x29c4e80";
}
// XP2 pending 0x29c4da0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DELEGATION> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DELEGATION>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c4da0: push   rbp
    0x29c4da1: push   rbx
    0x29c4da2: push   rax
    0x29c4da3: mov    ebp,edi
    0x29c4da5: mov    edi,0x20
    0x29c4daa: call   1e72570 <operator new(unsigned long)@plt>
    0x29c4daf: mov    rbx,rax
    0x29c4db2: mov    rdi,rbx
    0x29c4db5: mov    esi,ebp
    0x29c4db7: call   1ed6ea0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)62994617>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c4dbc: mov    rax,rbx
    0x29c4dbf: add    rsp,0x8
    0x29c4dc3: pop    rbx
    0x29c4dc4: pop    rbp
    0x29c4dc5: ret
    */
    throw "TODO: reconstruct 0x29c4da0";
}
// XP2 pending 0x29ba4b0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DELEGATION>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29ba4b0: push   r15
    0x29ba4b2: push   r14
    0x29ba4b4: push   r12
    0x29ba4b6: push   rbx
    0x29ba4b7: sub    rsp,0x108
    0x29ba4be: mov    r15,rcx
    0x29ba4c1: mov    rbx,rsi
    0x29ba4c4: mov    edi,DWORD PTR [rdi+0x14]
    0x29ba4c7: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29ba4cc: mov    r14,rax
    0x29ba4cf: lea    rsi,[rip+0x58540a]        # 2f3f8e0 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x260>
    0x29ba4d6: lea    r12,[rsp+0x88]
    0x29ba4de: mov    rdi,r12
    0x29ba4e1: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29ba4e6: mov    rdi,rbx
    0x29ba4e9: mov    rsi,r12
    0x29ba4ec: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29ba4f1: lea    rdi,[rsp+0x88]
    0x29ba4f9: call   1e2f960 <Localization::String::~String()@plt>
    0x29ba4fe: lea    r12,[rsp+0x8]
    0x29ba503: mov    rdi,r12
    0x29ba506: mov    rsi,r15
    0x29ba509: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29ba50e: mov    rdi,rbx
    0x29ba511: mov    rsi,r12
    0x29ba514: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29ba519: lea    rdi,[rsp+0x8]
    0x29ba51e: call   1e2f960 <Localization::String::~String()@plt>
    0x29ba523: mov    rdi,r14
    0x29ba526: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29ba52b: mov    rdi,rax
    0x29ba52e: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29ba533: mov    rdi,rbx
    0x29ba536: mov    rsi,rax
    0x29ba539: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29ba53e: mov    al,0x1
    0x29ba540: add    rsp,0x108
    0x29ba547: pop    rbx
    0x29ba548: pop    r12
    0x29ba54a: pop    r14
    0x29ba54c: pop    r15
    0x29ba54e: ret
    0x29ba54f: mov    rbx,rax
    0x29ba552: lea    rdi,[rsp+0x8]
    0x29ba557: jmp    29ba564
    0x29ba559: mov    rbx,rax
    0x29ba55c: lea    rdi,[rsp+0x88]
    0x29ba564: call   1e2f960 <Localization::String::~String()@plt>
    0x29ba569: mov    rdi,rbx
    0x29ba56c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ba4b0";
}
// XP2 pending 0x29ba580
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DELEGATION>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29ba580: mov    eax,DWORD PTR [rdi+0x14]
    0x29ba583: ret
    */
    throw "TODO: reconstruct 0x29ba580";
}
// XP2 pending 0x29ba590
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DELEGATION>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29ba590: ret
    */
    throw "TODO: reconstruct 0x29ba590";
}
// XP2 pending 0x29ba670
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DELEGATION>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29ba670: push   r14
    0x29ba672: push   rbx
    0x29ba673: push   rax
    0x29ba674: mov    r14,rsi
    0x29ba677: mov    rbx,rdi
    0x29ba67a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29ba67f: lea    rsi,[rbx+0x14]
    0x29ba683: mov    rdi,r14
    0x29ba686: add    rsp,0x8
    0x29ba68a: pop    rbx
    0x29ba68b: pop    r14
    0x29ba68d: jmp    1f7c8c0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::OtherPlayerData&)@plt>
    */
    throw "TODO: reconstruct 0x29ba670";
}
// XP2 pending 0x29ba6a0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DELEGATION>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29ba6a0: push   r14
    0x29ba6a2: push   rbx
    0x29ba6a3: push   rax
    0x29ba6a4: mov    r14,rsi
    0x29ba6a7: mov    rbx,rdi
    0x29ba6aa: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29ba6af: lea    rsi,[rbx+0x14]
    0x29ba6b3: mov    rdi,r14
    0x29ba6b6: add    rsp,0x8
    0x29ba6ba: pop    rbx
    0x29ba6bb: pop    r14
    0x29ba6bd: jmp    1e526d0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::OtherPlayerData const&)@plt>
    */
    throw "TODO: reconstruct 0x29ba6a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DENOUNCED>
// XP2 pending 0x29c9bd0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DENOUNCED>::OccurrenceInstance() {
    /* XP2 assembly
    0x29c9bd0: push   rbx
    0x29c9bd1: mov    rbx,rdi
    0x29c9bd4: mov    esi,0x21937046
    0x29c9bd9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29c9bde: mov    rax,QWORD PTR [rip+0x114495b]        # 3b0e540 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)563310662>+0x41e88>
    0x29c9be5: add    rax,0x10
    0x29c9be9: mov    QWORD PTR [rbx],rax
    0x29c9bec: pop    rbx
    0x29c9bed: ret
    */
    throw "TODO: reconstruct 0x29c9bd0";
}
// XP2 pending 0x29c9b40
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DENOUNCED>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c9b40: push   rbx
    0x29c9b41: mov    eax,esi
    0x29c9b43: mov    rbx,rdi
    0x29c9b46: mov    esi,0x21937046
    0x29c9b4b: mov    edx,eax
    0x29c9b4d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29c9b52: mov    rax,QWORD PTR [rip+0x11449e7]        # 3b0e540 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)563310662>+0x41e88>
    0x29c9b59: add    rax,0x10
    0x29c9b5d: mov    QWORD PTR [rbx],rax
    0x29c9b60: pop    rbx
    0x29c9b61: ret
    */
    throw "TODO: reconstruct 0x29c9b40";
}
// XP2 pending 0x29c4f40
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DENOUNCED>::GetInstanceType() {
    /* XP2 assembly
    0x29c4f40: mov    eax,0x21937046
    0x29c4f45: ret
    */
    throw "TODO: reconstruct 0x29c4f40";
}
// XP2 pending 0x29c4f50
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DENOUNCED>::CreateBase() {
    /* XP2 assembly
    0x29c4f50: push   rbx
    0x29c4f51: mov    edi,0x20
    0x29c4f56: call   1e72570 <operator new(unsigned long)@plt>
    0x29c4f5b: mov    rbx,rax
    0x29c4f5e: mov    rdi,rbx
    0x29c4f61: call   1e41810 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)563310662>::OccurrenceInstance()@plt>
    0x29c4f66: mov    rax,rbx
    0x29c4f69: pop    rbx
    0x29c4f6a: ret
    */
    throw "TODO: reconstruct 0x29c4f50";
}
// XP2 pending 0x29c4ea0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DENOUNCED> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DENOUNCED>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c4ea0: push   rbp
    0x29c4ea1: push   rbx
    0x29c4ea2: push   rax
    0x29c4ea3: mov    ebp,edi
    0x29c4ea5: mov    edi,0x20
    0x29c4eaa: call   1e72570 <operator new(unsigned long)@plt>
    0x29c4eaf: mov    rbx,rax
    0x29c4eb2: mov    rdi,rbx
    0x29c4eb5: mov    esi,ebp
    0x29c4eb7: call   1f0eb10 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)563310662>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c4ebc: mov    rax,rbx
    0x29c4ebf: add    rsp,0x8
    0x29c4ec3: pop    rbx
    0x29c4ec4: pop    rbp
    0x29c4ec5: ret
    */
    throw "TODO: reconstruct 0x29c4ea0";
}
// XP2 pending 0x29ba770
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DENOUNCED>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29ba770: push   r15
    0x29ba772: push   r14
    0x29ba774: push   r12
    0x29ba776: push   rbx
    0x29ba777: sub    rsp,0x108
    0x29ba77e: mov    r15,rcx
    0x29ba781: mov    rbx,rsi
    0x29ba784: mov    edi,DWORD PTR [rdi+0x14]
    0x29ba787: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29ba78c: mov    r14,rax
    0x29ba78f: lea    rsi,[rip+0x585160]        # 2f3f8f6 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x276>
    0x29ba796: lea    r12,[rsp+0x88]
    0x29ba79e: mov    rdi,r12
    0x29ba7a1: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29ba7a6: mov    rdi,rbx
    0x29ba7a9: mov    rsi,r12
    0x29ba7ac: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29ba7b1: lea    rdi,[rsp+0x88]
    0x29ba7b9: call   1e2f960 <Localization::String::~String()@plt>
    0x29ba7be: lea    r12,[rsp+0x8]
    0x29ba7c3: mov    rdi,r12
    0x29ba7c6: mov    rsi,r15
    0x29ba7c9: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29ba7ce: mov    rdi,rbx
    0x29ba7d1: mov    rsi,r12
    0x29ba7d4: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29ba7d9: lea    rdi,[rsp+0x8]
    0x29ba7de: call   1e2f960 <Localization::String::~String()@plt>
    0x29ba7e3: mov    rdi,r14
    0x29ba7e6: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29ba7eb: mov    rdi,rax
    0x29ba7ee: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29ba7f3: mov    rdi,rbx
    0x29ba7f6: mov    rsi,rax
    0x29ba7f9: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29ba7fe: mov    al,0x1
    0x29ba800: add    rsp,0x108
    0x29ba807: pop    rbx
    0x29ba808: pop    r12
    0x29ba80a: pop    r14
    0x29ba80c: pop    r15
    0x29ba80e: ret
    0x29ba80f: mov    rbx,rax
    0x29ba812: lea    rdi,[rsp+0x8]
    0x29ba817: jmp    29ba824
    0x29ba819: mov    rbx,rax
    0x29ba81c: lea    rdi,[rsp+0x88]
    0x29ba824: call   1e2f960 <Localization::String::~String()@plt>
    0x29ba829: mov    rdi,rbx
    0x29ba82c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29ba770";
}
// XP2 pending 0x29ba840
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DENOUNCED>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29ba840: mov    eax,DWORD PTR [rdi+0x14]
    0x29ba843: ret
    */
    throw "TODO: reconstruct 0x29ba840";
}
// XP2 pending 0x29ba850
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DENOUNCED>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29ba850: ret
    */
    throw "TODO: reconstruct 0x29ba850";
}
// XP2 pending 0x29ba930
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DENOUNCED>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29ba930: push   r14
    0x29ba932: push   rbx
    0x29ba933: push   rax
    0x29ba934: mov    r14,rsi
    0x29ba937: mov    rbx,rdi
    0x29ba93a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29ba93f: lea    rsi,[rbx+0x14]
    0x29ba943: mov    rdi,r14
    0x29ba946: add    rsp,0x8
    0x29ba94a: pop    rbx
    0x29ba94b: pop    r14
    0x29ba94d: jmp    1f7c8c0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::OtherPlayerData&)@plt>
    */
    throw "TODO: reconstruct 0x29ba930";
}
// XP2 pending 0x29ba960
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_DENOUNCED>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29ba960: push   r14
    0x29ba962: push   rbx
    0x29ba963: push   rax
    0x29ba964: mov    r14,rsi
    0x29ba967: mov    rbx,rdi
    0x29ba96a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29ba96f: lea    rsi,[rbx+0x14]
    0x29ba973: mov    rdi,r14
    0x29ba976: add    rsp,0x8
    0x29ba97a: pop    rbx
    0x29ba97b: pop    r14
    0x29ba97d: jmp    1e526d0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::OtherPlayerData const&)@plt>
    */
    throw "TODO: reconstruct 0x29ba960";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_EMBASSY>
// XP2 pending 0x29ca050
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_EMBASSY>::OccurrenceInstance() {
    /* XP2 assembly
    0x29ca050: push   rbx
    0x29ca051: mov    rbx,rdi
    0x29ca054: mov    esi,0xef3a200b
    0x29ca059: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29ca05e: mov    rax,QWORD PTR [rip+0x1153c03]        # 3b1dc68 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)4013563915>+0x511d0>
    0x29ca065: add    rax,0x10
    0x29ca069: mov    QWORD PTR [rbx],rax
    0x29ca06c: pop    rbx
    0x29ca06d: ret
    */
    throw "TODO: reconstruct 0x29ca050";
}
// XP2 pending 0x29c9fc0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_EMBASSY>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c9fc0: push   rbx
    0x29c9fc1: mov    eax,esi
    0x29c9fc3: mov    rbx,rdi
    0x29c9fc6: mov    esi,0xef3a200b
    0x29c9fcb: mov    edx,eax
    0x29c9fcd: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29c9fd2: mov    rax,QWORD PTR [rip+0x1153c8f]        # 3b1dc68 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)4013563915>+0x511d0>
    0x29c9fd9: add    rax,0x10
    0x29c9fdd: mov    QWORD PTR [rbx],rax
    0x29c9fe0: pop    rbx
    0x29c9fe1: ret
    */
    throw "TODO: reconstruct 0x29c9fc0";
}
// XP2 pending 0x29c52e0
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_EMBASSY>::GetInstanceType() {
    /* XP2 assembly
    0x29c52e0: mov    eax,0xef3a200b
    0x29c52e5: ret
    */
    throw "TODO: reconstruct 0x29c52e0";
}
// XP2 pending 0x29c52f0
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_EMBASSY>::CreateBase() {
    /* XP2 assembly
    0x29c52f0: push   rbx
    0x29c52f1: mov    edi,0x20
    0x29c52f6: call   1e72570 <operator new(unsigned long)@plt>
    0x29c52fb: mov    rbx,rax
    0x29c52fe: mov    rdi,rbx
    0x29c5301: call   1e93db0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)4013563915>::OccurrenceInstance()@plt>
    0x29c5306: mov    rax,rbx
    0x29c5309: pop    rbx
    0x29c530a: ret
    */
    throw "TODO: reconstruct 0x29c52f0";
}
// XP2 pending 0x29c5240
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_EMBASSY> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_EMBASSY>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c5240: push   rbp
    0x29c5241: push   rbx
    0x29c5242: push   rax
    0x29c5243: mov    ebp,edi
    0x29c5245: mov    edi,0x20
    0x29c524a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c524f: mov    rbx,rax
    0x29c5252: mov    rdi,rbx
    0x29c5255: mov    esi,ebp
    0x29c5257: call   1f24670 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)4013563915>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c525c: mov    rax,rbx
    0x29c525f: add    rsp,0x8
    0x29c5263: pop    rbx
    0x29c5264: pop    rbp
    0x29c5265: ret
    */
    throw "TODO: reconstruct 0x29c5240";
}
// XP2 pending 0x29bb3a0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_EMBASSY>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bb3a0: push   r15
    0x29bb3a2: push   r14
    0x29bb3a4: push   r12
    0x29bb3a6: push   rbx
    0x29bb3a7: sub    rsp,0x108
    0x29bb3ae: mov    r15,rcx
    0x29bb3b1: mov    rbx,rsi
    0x29bb3b4: mov    edi,DWORD PTR [rdi+0x14]
    0x29bb3b7: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29bb3bc: mov    r14,rax
    0x29bb3bf: lea    rsi,[rip+0x58458e]        # 2f3f954 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x2d4>
    0x29bb3c6: lea    r12,[rsp+0x88]
    0x29bb3ce: mov    rdi,r12
    0x29bb3d1: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bb3d6: mov    rdi,rbx
    0x29bb3d9: mov    rsi,r12
    0x29bb3dc: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bb3e1: lea    rdi,[rsp+0x88]
    0x29bb3e9: call   1e2f960 <Localization::String::~String()@plt>
    0x29bb3ee: lea    r12,[rsp+0x8]
    0x29bb3f3: mov    rdi,r12
    0x29bb3f6: mov    rsi,r15
    0x29bb3f9: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bb3fe: mov    rdi,rbx
    0x29bb401: mov    rsi,r12
    0x29bb404: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bb409: lea    rdi,[rsp+0x8]
    0x29bb40e: call   1e2f960 <Localization::String::~String()@plt>
    0x29bb413: mov    rdi,r14
    0x29bb416: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29bb41b: mov    rdi,rax
    0x29bb41e: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29bb423: mov    rdi,rbx
    0x29bb426: mov    rsi,rax
    0x29bb429: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bb42e: mov    al,0x1
    0x29bb430: add    rsp,0x108
    0x29bb437: pop    rbx
    0x29bb438: pop    r12
    0x29bb43a: pop    r14
    0x29bb43c: pop    r15
    0x29bb43e: ret
    0x29bb43f: mov    rbx,rax
    0x29bb442: lea    rdi,[rsp+0x8]
    0x29bb447: jmp    29bb454
    0x29bb449: mov    rbx,rax
    0x29bb44c: lea    rdi,[rsp+0x88]
    0x29bb454: call   1e2f960 <Localization::String::~String()@plt>
    0x29bb459: mov    rdi,rbx
    0x29bb45c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bb3a0";
}
// XP2 pending 0x29bb470
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_EMBASSY>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29bb470: mov    eax,DWORD PTR [rdi+0x14]
    0x29bb473: ret
    */
    throw "TODO: reconstruct 0x29bb470";
}
// XP2 pending 0x29bb480
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_EMBASSY>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29bb480: ret
    */
    throw "TODO: reconstruct 0x29bb480";
}
// XP2 pending 0x29bb560
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_EMBASSY>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29bb560: push   r14
    0x29bb562: push   rbx
    0x29bb563: push   rax
    0x29bb564: mov    r14,rsi
    0x29bb567: mov    rbx,rdi
    0x29bb56a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29bb56f: lea    rsi,[rbx+0x14]
    0x29bb573: mov    rdi,r14
    0x29bb576: add    rsp,0x8
    0x29bb57a: pop    rbx
    0x29bb57b: pop    r14
    0x29bb57d: jmp    1f7c8c0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::OtherPlayerData&)@plt>
    */
    throw "TODO: reconstruct 0x29bb560";
}
// XP2 pending 0x29bb590
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_EMBASSY>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29bb590: push   r14
    0x29bb592: push   rbx
    0x29bb593: push   rax
    0x29bb594: mov    r14,rsi
    0x29bb597: mov    rbx,rdi
    0x29bb59a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bb59f: lea    rsi,[rbx+0x14]
    0x29bb5a3: mov    rdi,r14
    0x29bb5a6: add    rsp,0x8
    0x29bb5aa: pop    rbx
    0x29bb5ab: pop    r14
    0x29bb5ad: jmp    1e526d0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::OtherPlayerData const&)@plt>
    */
    throw "TODO: reconstruct 0x29bb590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_MAKE_DOW>
// XP2 pending 0x29c9ef0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_MAKE_DOW>::OccurrenceInstance() {
    /* XP2 assembly
    0x29c9ef0: push   rbx
    0x29c9ef1: mov    rbx,rdi
    0x29c9ef4: mov    esi,0xebdf1eac
    0x29c9ef9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29c9efe: mov    rax,QWORD PTR [rip+0x1146e33]        # 3b10d38 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)3957268140>+0x44498>
    0x29c9f05: add    rax,0x10
    0x29c9f09: mov    QWORD PTR [rbx],rax
    0x29c9f0c: pop    rbx
    0x29c9f0d: ret
    */
    throw "TODO: reconstruct 0x29c9ef0";
}
// XP2 pending 0x29c9d80
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_MAKE_DOW>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c9d80: push   rbx
    0x29c9d81: mov    eax,esi
    0x29c9d83: mov    rbx,rdi
    0x29c9d86: mov    esi,0xebdf1eac
    0x29c9d8b: mov    edx,eax
    0x29c9d8d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29c9d92: mov    rax,QWORD PTR [rip+0x1146f9f]        # 3b10d38 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)3957268140>+0x44498>
    0x29c9d99: add    rax,0x10
    0x29c9d9d: mov    QWORD PTR [rbx],rax
    0x29c9da0: pop    rbx
    0x29c9da1: ret
    */
    throw "TODO: reconstruct 0x29c9d80";
}
// XP2 pending 0x29c5140
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_MAKE_DOW>::GetInstanceType() {
    /* XP2 assembly
    0x29c5140: mov    eax,0xebdf1eac
    0x29c5145: ret
    */
    throw "TODO: reconstruct 0x29c5140";
}
// XP2 pending 0x29c5150
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_MAKE_DOW>::CreateBase() {
    /* XP2 assembly
    0x29c5150: push   rbx
    0x29c5151: mov    edi,0x20
    0x29c5156: call   1e72570 <operator new(unsigned long)@plt>
    0x29c515b: mov    rbx,rax
    0x29c515e: mov    rdi,rbx
    0x29c5161: call   1f91630 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)3957268140>::OccurrenceInstance()@plt>
    0x29c5166: mov    rax,rbx
    0x29c5169: pop    rbx
    0x29c516a: ret
    */
    throw "TODO: reconstruct 0x29c5150";
}
// XP2 pending 0x29c5070
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_MAKE_DOW> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_MAKE_DOW>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c5070: push   rbp
    0x29c5071: push   rbx
    0x29c5072: push   rax
    0x29c5073: mov    ebp,edi
    0x29c5075: mov    edi,0x20
    0x29c507a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c507f: mov    rbx,rax
    0x29c5082: mov    rdi,rbx
    0x29c5085: mov    esi,ebp
    0x29c5087: call   1ea0470 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)3957268140>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c508c: mov    rax,rbx
    0x29c508f: add    rsp,0x8
    0x29c5093: pop    rbx
    0x29c5094: pop    rbp
    0x29c5095: ret
    */
    throw "TODO: reconstruct 0x29c5070";
}
// XP2 pending 0x29bae00
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_MAKE_DOW>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bae00: push   r15
    0x29bae02: push   r14
    0x29bae04: push   r12
    0x29bae06: push   rbx
    0x29bae07: sub    rsp,0x108
    0x29bae0e: mov    r15,rcx
    0x29bae11: mov    rbx,rsi
    0x29bae14: mov    edi,DWORD PTR [rdi+0x14]
    0x29bae17: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29bae1c: mov    r14,rax
    0x29bae1f: lea    rsi,[rip+0x584b03]        # 2f3f929 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x2a9>
    0x29bae26: lea    r12,[rsp+0x88]
    0x29bae2e: mov    rdi,r12
    0x29bae31: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bae36: mov    rdi,rbx
    0x29bae39: mov    rsi,r12
    0x29bae3c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bae41: lea    rdi,[rsp+0x88]
    0x29bae49: call   1e2f960 <Localization::String::~String()@plt>
    0x29bae4e: lea    r12,[rsp+0x8]
    0x29bae53: mov    rdi,r12
    0x29bae56: mov    rsi,r15
    0x29bae59: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bae5e: mov    rdi,rbx
    0x29bae61: mov    rsi,r12
    0x29bae64: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bae69: lea    rdi,[rsp+0x8]
    0x29bae6e: call   1e2f960 <Localization::String::~String()@plt>
    0x29bae73: mov    rdi,r14
    0x29bae76: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29bae7b: mov    rdi,rax
    0x29bae7e: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29bae83: mov    rdi,rbx
    0x29bae86: mov    rsi,rax
    0x29bae89: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bae8e: mov    al,0x1
    0x29bae90: add    rsp,0x108
    0x29bae97: pop    rbx
    0x29bae98: pop    r12
    0x29bae9a: pop    r14
    0x29bae9c: pop    r15
    0x29bae9e: ret
    0x29bae9f: mov    rbx,rax
    0x29baea2: lea    rdi,[rsp+0x8]
    0x29baea7: jmp    29baeb4
    0x29baea9: mov    rbx,rax
    0x29baeac: lea    rdi,[rsp+0x88]
    0x29baeb4: call   1e2f960 <Localization::String::~String()@plt>
    0x29baeb9: mov    rdi,rbx
    0x29baebc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bae00";
}
// XP2 pending 0x29baed0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_MAKE_DOW>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29baed0: mov    eax,DWORD PTR [rdi+0x14]
    0x29baed3: ret
    */
    throw "TODO: reconstruct 0x29baed0";
}
// XP2 pending 0x29baee0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_MAKE_DOW>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29baee0: ret
    */
    throw "TODO: reconstruct 0x29baee0";
}
// XP2 pending 0x29bafc0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_MAKE_DOW>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29bafc0: push   r14
    0x29bafc2: push   rbx
    0x29bafc3: push   rax
    0x29bafc4: mov    r14,rsi
    0x29bafc7: mov    rbx,rdi
    0x29bafca: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29bafcf: lea    rsi,[rbx+0x14]
    0x29bafd3: mov    rdi,r14
    0x29bafd6: add    rsp,0x8
    0x29bafda: pop    rbx
    0x29bafdb: pop    r14
    0x29bafdd: jmp    1f7c8c0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::OtherPlayerData&)@plt>
    */
    throw "TODO: reconstruct 0x29bafc0";
}
// XP2 pending 0x29baff0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_MAKE_DOW>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29baff0: push   r14
    0x29baff2: push   rbx
    0x29baff3: push   rax
    0x29baff4: mov    r14,rsi
    0x29baff7: mov    rbx,rdi
    0x29baffa: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bafff: lea    rsi,[rbx+0x14]
    0x29bb003: mov    rdi,r14
    0x29bb006: add    rsp,0x8
    0x29bb00a: pop    rbx
    0x29bb00b: pop    r14
    0x29bb00d: jmp    1e526d0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::OtherPlayerData const&)@plt>
    */
    throw "TODO: reconstruct 0x29baff0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RECEIVE_DOW>
// XP2 pending 0x29c9fa0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RECEIVE_DOW>::OccurrenceInstance() {
    /* XP2 assembly
    0x29c9fa0: push   rbx
    0x29c9fa1: mov    rbx,rdi
    0x29c9fa4: mov    esi,0xad1beeb1
    0x29c9fa9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29c9fae: mov    rax,QWORD PTR [rip+0x1141493]        # 3b0b448 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)2904288945>+0x3ea58>
    0x29c9fb5: add    rax,0x10
    0x29c9fb9: mov    QWORD PTR [rbx],rax
    0x29c9fbc: pop    rbx
    0x29c9fbd: ret
    */
    throw "TODO: reconstruct 0x29c9fa0";
}
// XP2 pending 0x29c9f10
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RECEIVE_DOW>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c9f10: push   rbx
    0x29c9f11: mov    eax,esi
    0x29c9f13: mov    rbx,rdi
    0x29c9f16: mov    esi,0xad1beeb1
    0x29c9f1b: mov    edx,eax
    0x29c9f1d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29c9f22: mov    rax,QWORD PTR [rip+0x114151f]        # 3b0b448 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)2904288945>+0x3ea58>
    0x29c9f29: add    rax,0x10
    0x29c9f2d: mov    QWORD PTR [rbx],rax
    0x29c9f30: pop    rbx
    0x29c9f31: ret
    */
    throw "TODO: reconstruct 0x29c9f10";
}
// XP2 pending 0x29c5210
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RECEIVE_DOW>::GetInstanceType() {
    /* XP2 assembly
    0x29c5210: mov    eax,0xad1beeb1
    0x29c5215: ret
    */
    throw "TODO: reconstruct 0x29c5210";
}
// XP2 pending 0x29c5220
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RECEIVE_DOW>::CreateBase() {
    /* XP2 assembly
    0x29c5220: push   rbx
    0x29c5221: mov    edi,0x20
    0x29c5226: call   1e72570 <operator new(unsigned long)@plt>
    0x29c522b: mov    rbx,rax
    0x29c522e: mov    rdi,rbx
    0x29c5231: call   1f36bf0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)2904288945>::OccurrenceInstance()@plt>
    0x29c5236: mov    rax,rbx
    0x29c5239: pop    rbx
    0x29c523a: ret
    */
    throw "TODO: reconstruct 0x29c5220";
}
// XP2 pending 0x29c5170
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RECEIVE_DOW> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RECEIVE_DOW>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c5170: push   rbp
    0x29c5171: push   rbx
    0x29c5172: push   rax
    0x29c5173: mov    ebp,edi
    0x29c5175: mov    edi,0x20
    0x29c517a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c517f: mov    rbx,rax
    0x29c5182: mov    rdi,rbx
    0x29c5185: mov    esi,ebp
    0x29c5187: call   1f0d230 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)2904288945>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c518c: mov    rax,rbx
    0x29c518f: add    rsp,0x8
    0x29c5193: pop    rbx
    0x29c5194: pop    rbp
    0x29c5195: ret
    */
    throw "TODO: reconstruct 0x29c5170";
}
// XP2 pending 0x29bb0d0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RECEIVE_DOW>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bb0d0: push   r15
    0x29bb0d2: push   r14
    0x29bb0d4: push   r12
    0x29bb0d6: push   rbx
    0x29bb0d7: sub    rsp,0x108
    0x29bb0de: mov    r15,rcx
    0x29bb0e1: mov    rbx,rsi
    0x29bb0e4: mov    edi,DWORD PTR [rdi+0x14]
    0x29bb0e7: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29bb0ec: mov    r14,rax
    0x29bb0ef: lea    rsi,[rip+0x584847]        # 2f3f93d <typeinfo name for GameCore::Game::Gossip::Occurrence+0x2bd>
    0x29bb0f6: lea    r12,[rsp+0x88]
    0x29bb0fe: mov    rdi,r12
    0x29bb101: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bb106: mov    rdi,rbx
    0x29bb109: mov    rsi,r12
    0x29bb10c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bb111: lea    rdi,[rsp+0x88]
    0x29bb119: call   1e2f960 <Localization::String::~String()@plt>
    0x29bb11e: lea    r12,[rsp+0x8]
    0x29bb123: mov    rdi,r12
    0x29bb126: mov    rsi,r15
    0x29bb129: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bb12e: mov    rdi,rbx
    0x29bb131: mov    rsi,r12
    0x29bb134: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bb139: lea    rdi,[rsp+0x8]
    0x29bb13e: call   1e2f960 <Localization::String::~String()@plt>
    0x29bb143: mov    rdi,r14
    0x29bb146: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29bb14b: mov    rdi,rax
    0x29bb14e: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29bb153: mov    rdi,rbx
    0x29bb156: mov    rsi,rax
    0x29bb159: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bb15e: mov    al,0x1
    0x29bb160: add    rsp,0x108
    0x29bb167: pop    rbx
    0x29bb168: pop    r12
    0x29bb16a: pop    r14
    0x29bb16c: pop    r15
    0x29bb16e: ret
    0x29bb16f: mov    rbx,rax
    0x29bb172: lea    rdi,[rsp+0x8]
    0x29bb177: jmp    29bb184
    0x29bb179: mov    rbx,rax
    0x29bb17c: lea    rdi,[rsp+0x88]
    0x29bb184: call   1e2f960 <Localization::String::~String()@plt>
    0x29bb189: mov    rdi,rbx
    0x29bb18c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bb0d0";
}
// XP2 pending 0x29bb1a0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RECEIVE_DOW>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29bb1a0: mov    eax,DWORD PTR [rdi+0x14]
    0x29bb1a3: ret
    */
    throw "TODO: reconstruct 0x29bb1a0";
}
// XP2 pending 0x29bb1b0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RECEIVE_DOW>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29bb1b0: ret
    */
    throw "TODO: reconstruct 0x29bb1b0";
}
// XP2 pending 0x29bb290
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RECEIVE_DOW>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29bb290: push   r14
    0x29bb292: push   rbx
    0x29bb293: push   rax
    0x29bb294: mov    r14,rsi
    0x29bb297: mov    rbx,rdi
    0x29bb29a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29bb29f: lea    rsi,[rbx+0x14]
    0x29bb2a3: mov    rdi,r14
    0x29bb2a6: add    rsp,0x8
    0x29bb2aa: pop    rbx
    0x29bb2ab: pop    r14
    0x29bb2ad: jmp    1f7c8c0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::OtherPlayerData&)@plt>
    */
    throw "TODO: reconstruct 0x29bb290";
}
// XP2 pending 0x29bb2c0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RECEIVE_DOW>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29bb2c0: push   r14
    0x29bb2c2: push   rbx
    0x29bb2c3: push   rax
    0x29bb2c4: mov    r14,rsi
    0x29bb2c7: mov    rbx,rdi
    0x29bb2ca: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bb2cf: lea    rsi,[rbx+0x14]
    0x29bb2d3: mov    rdi,r14
    0x29bb2d6: add    rsp,0x8
    0x29bb2da: pop    rbx
    0x29bb2db: pop    r14
    0x29bb2dd: jmp    1e526d0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::OtherPlayerData const&)@plt>
    */
    throw "TODO: reconstruct 0x29bb2c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RESEARCH_AGREEMENT>
// XP2 pending 0x29cbc70
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RESEARCH_AGREEMENT>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cbc70: push   rbx
    0x29cbc71: mov    rbx,rdi
    0x29cbc74: mov    esi,0x72627b48
    0x29cbc79: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cbc7e: mov    rax,QWORD PTR [rip+0x113b773]        # 3b073f8 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)1919056712>+0x393e0>
    0x29cbc85: add    rax,0x10
    0x29cbc89: mov    QWORD PTR [rbx],rax
    0x29cbc8c: pop    rbx
    0x29cbc8d: ret
    */
    throw "TODO: reconstruct 0x29cbc70";
}
// XP2 pending 0x29cbbe0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RESEARCH_AGREEMENT>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cbbe0: push   rbx
    0x29cbbe1: mov    eax,esi
    0x29cbbe3: mov    rbx,rdi
    0x29cbbe6: mov    esi,0x72627b48
    0x29cbbeb: mov    edx,eax
    0x29cbbed: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cbbf2: mov    rax,QWORD PTR [rip+0x113b7ff]        # 3b073f8 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)1919056712>+0x393e0>
    0x29cbbf9: add    rax,0x10
    0x29cbbfd: mov    QWORD PTR [rbx],rax
    0x29cbc00: pop    rbx
    0x29cbc01: ret
    */
    throw "TODO: reconstruct 0x29cbbe0";
}
// XP2 pending 0x29c6560
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RESEARCH_AGREEMENT>::GetInstanceType() {
    /* XP2 assembly
    0x29c6560: mov    eax,0x72627b48
    0x29c6565: ret
    */
    throw "TODO: reconstruct 0x29c6560";
}
// XP2 pending 0x29c6570
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RESEARCH_AGREEMENT>::CreateBase() {
    /* XP2 assembly
    0x29c6570: push   rbx
    0x29c6571: mov    edi,0x20
    0x29c6576: call   1e72570 <operator new(unsigned long)@plt>
    0x29c657b: mov    rbx,rax
    0x29c657e: mov    rdi,rbx
    0x29c6581: call   1fb3f50 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)1919056712>::OccurrenceInstance()@plt>
    0x29c6586: mov    rax,rbx
    0x29c6589: pop    rbx
    0x29c658a: ret
    */
    throw "TODO: reconstruct 0x29c6570";
}
// XP2 pending 0x29c64c0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RESEARCH_AGREEMENT> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RESEARCH_AGREEMENT>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c64c0: push   rbp
    0x29c64c1: push   rbx
    0x29c64c2: push   rax
    0x29c64c3: mov    ebp,edi
    0x29c64c5: mov    edi,0x20
    0x29c64ca: call   1e72570 <operator new(unsigned long)@plt>
    0x29c64cf: mov    rbx,rax
    0x29c64d2: mov    rdi,rbx
    0x29c64d5: mov    esi,ebp
    0x29c64d7: call   1ec7380 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)1919056712>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c64dc: mov    rax,rbx
    0x29c64df: add    rsp,0x8
    0x29c64e3: pop    rbx
    0x29c64e4: pop    rbp
    0x29c64e5: ret
    */
    throw "TODO: reconstruct 0x29c64c0";
}
// XP2 pending 0x29be830
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RESEARCH_AGREEMENT>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29be830: push   r15
    0x29be832: push   r14
    0x29be834: push   r12
    0x29be836: push   rbx
    0x29be837: sub    rsp,0x108
    0x29be83e: mov    r15,rcx
    0x29be841: mov    rbx,rsi
    0x29be844: mov    edi,DWORD PTR [rdi+0x14]
    0x29be847: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29be84c: mov    r14,rax
    0x29be84f: lea    rsi,[rip+0x5812e8]        # 2f3fb3e <typeinfo name for GameCore::Game::Gossip::Occurrence+0x4be>
    0x29be856: lea    r12,[rsp+0x88]
    0x29be85e: mov    rdi,r12
    0x29be861: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29be866: mov    rdi,rbx
    0x29be869: mov    rsi,r12
    0x29be86c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29be871: lea    rdi,[rsp+0x88]
    0x29be879: call   1e2f960 <Localization::String::~String()@plt>
    0x29be87e: lea    r12,[rsp+0x8]
    0x29be883: mov    rdi,r12
    0x29be886: mov    rsi,r15
    0x29be889: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29be88e: mov    rdi,rbx
    0x29be891: mov    rsi,r12
    0x29be894: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29be899: lea    rdi,[rsp+0x8]
    0x29be89e: call   1e2f960 <Localization::String::~String()@plt>
    0x29be8a3: mov    rdi,r14
    0x29be8a6: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29be8ab: mov    rdi,rax
    0x29be8ae: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29be8b3: mov    rdi,rbx
    0x29be8b6: mov    rsi,rax
    0x29be8b9: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29be8be: mov    al,0x1
    0x29be8c0: add    rsp,0x108
    0x29be8c7: pop    rbx
    0x29be8c8: pop    r12
    0x29be8ca: pop    r14
    0x29be8cc: pop    r15
    0x29be8ce: ret
    0x29be8cf: mov    rbx,rax
    0x29be8d2: lea    rdi,[rsp+0x8]
    0x29be8d7: jmp    29be8e4
    0x29be8d9: mov    rbx,rax
    0x29be8dc: lea    rdi,[rsp+0x88]
    0x29be8e4: call   1e2f960 <Localization::String::~String()@plt>
    0x29be8e9: mov    rdi,rbx
    0x29be8ec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29be830";
}
// XP2 pending 0x29be900
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RESEARCH_AGREEMENT>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29be900: mov    eax,DWORD PTR [rdi+0x14]
    0x29be903: ret
    */
    throw "TODO: reconstruct 0x29be900";
}
// XP2 pending 0x29be910
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RESEARCH_AGREEMENT>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29be910: ret
    */
    throw "TODO: reconstruct 0x29be910";
}
// XP2 pending 0x29be9f0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RESEARCH_AGREEMENT>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29be9f0: push   r14
    0x29be9f2: push   rbx
    0x29be9f3: push   rax
    0x29be9f4: mov    r14,rsi
    0x29be9f7: mov    rbx,rdi
    0x29be9fa: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29be9ff: lea    rsi,[rbx+0x14]
    0x29bea03: mov    rdi,r14
    0x29bea06: add    rsp,0x8
    0x29bea0a: pop    rbx
    0x29bea0b: pop    r14
    0x29bea0d: jmp    1f7c8c0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::OtherPlayerData&)@plt>
    */
    throw "TODO: reconstruct 0x29be9f0";
}
// XP2 pending 0x29bea20
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_RESEARCH_AGREEMENT>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29bea20: push   r14
    0x29bea22: push   rbx
    0x29bea23: push   rax
    0x29bea24: mov    r14,rsi
    0x29bea27: mov    rbx,rdi
    0x29bea2a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bea2f: lea    rsi,[rbx+0x14]
    0x29bea33: mov    rdi,r14
    0x29bea36: add    rsp,0x8
    0x29bea3a: pop    rbx
    0x29bea3b: pop    r14
    0x29bea3d: jmp    1e526d0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::OtherPlayerData const&)@plt>
    */
    throw "TODO: reconstruct 0x29bea20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_DEAL>
// XP2 pending 0x29ccd30
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_DEAL>::OccurrenceInstance() {
    /* XP2 assembly
    0x29ccd30: push   rbx
    0x29ccd31: mov    rbx,rdi
    0x29ccd34: mov    esi,0x6a2ae23d
    0x29ccd39: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29ccd3e: mov    rax,QWORD PTR [rip+0x113c11b]        # 3b08e60 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)1781195325>+0x3a1b8>
    0x29ccd45: add    rax,0x10
    0x29ccd49: mov    QWORD PTR [rbx],rax
    0x29ccd4c: pop    rbx
    0x29ccd4d: ret
    */
    throw "TODO: reconstruct 0x29ccd30";
}
// XP2 pending 0x29ccbd0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_DEAL>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29ccbd0: push   rbx
    0x29ccbd1: mov    eax,esi
    0x29ccbd3: mov    rbx,rdi
    0x29ccbd6: mov    esi,0x6a2ae23d
    0x29ccbdb: mov    edx,eax
    0x29ccbdd: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29ccbe2: mov    rax,QWORD PTR [rip+0x113c277]        # 3b08e60 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)1781195325>+0x3a1b8>
    0x29ccbe9: add    rax,0x10
    0x29ccbed: mov    QWORD PTR [rbx],rax
    0x29ccbf0: pop    rbx
    0x29ccbf1: ret
    */
    throw "TODO: reconstruct 0x29ccbd0";
}
// XP2 pending 0x29c72e0
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_DEAL>::GetInstanceType() {
    /* XP2 assembly
    0x29c72e0: mov    eax,0x6a2ae23d
    0x29c72e5: ret
    */
    throw "TODO: reconstruct 0x29c72e0";
}
// XP2 pending 0x29c72f0
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_DEAL>::CreateBase() {
    /* XP2 assembly
    0x29c72f0: push   rbx
    0x29c72f1: mov    edi,0x20
    0x29c72f6: call   1e72570 <operator new(unsigned long)@plt>
    0x29c72fb: mov    rbx,rax
    0x29c72fe: mov    rdi,rbx
    0x29c7301: call   1e98a30 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)1781195325>::OccurrenceInstance()@plt>
    0x29c7306: mov    rax,rbx
    0x29c7309: pop    rbx
    0x29c730a: ret
    */
    throw "TODO: reconstruct 0x29c72f0";
}
// XP2 pending 0x29c7210
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_DEAL> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_DEAL>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c7210: push   rbp
    0x29c7211: push   rbx
    0x29c7212: push   rax
    0x29c7213: mov    ebp,edi
    0x29c7215: mov    edi,0x20
    0x29c721a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c721f: mov    rbx,rax
    0x29c7222: mov    rdi,rbx
    0x29c7225: mov    esi,ebp
    0x29c7227: call   1e630b0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)1781195325>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c722c: mov    rax,rbx
    0x29c722f: add    rsp,0x8
    0x29c7233: pop    rbx
    0x29c7234: pop    rbp
    0x29c7235: ret
    */
    throw "TODO: reconstruct 0x29c7210";
}
// XP2 pending 0x29c1b40
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_DEAL>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29c1b40: push   r15
    0x29c1b42: push   r14
    0x29c1b44: push   r12
    0x29c1b46: push   rbx
    0x29c1b47: sub    rsp,0x108
    0x29c1b4e: mov    r15,rcx
    0x29c1b51: mov    rbx,rsi
    0x29c1b54: mov    edi,DWORD PTR [rdi+0x14]
    0x29c1b57: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29c1b5c: mov    r14,rax
    0x29c1b5f: lea    rsi,[rip+0x57e36b]        # 2f3fed1 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x851>
    0x29c1b66: lea    r12,[rsp+0x88]
    0x29c1b6e: mov    rdi,r12
    0x29c1b71: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c1b76: mov    rdi,rbx
    0x29c1b79: mov    rsi,r12
    0x29c1b7c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c1b81: lea    rdi,[rsp+0x88]
    0x29c1b89: call   1e2f960 <Localization::String::~String()@plt>
    0x29c1b8e: lea    r12,[rsp+0x8]
    0x29c1b93: mov    rdi,r12
    0x29c1b96: mov    rsi,r15
    0x29c1b99: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c1b9e: mov    rdi,rbx
    0x29c1ba1: mov    rsi,r12
    0x29c1ba4: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c1ba9: lea    rdi,[rsp+0x8]
    0x29c1bae: call   1e2f960 <Localization::String::~String()@plt>
    0x29c1bb3: mov    rdi,r14
    0x29c1bb6: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29c1bbb: mov    rdi,rax
    0x29c1bbe: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29c1bc3: mov    rdi,rbx
    0x29c1bc6: mov    rsi,rax
    0x29c1bc9: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29c1bce: mov    al,0x1
    0x29c1bd0: add    rsp,0x108
    0x29c1bd7: pop    rbx
    0x29c1bd8: pop    r12
    0x29c1bda: pop    r14
    0x29c1bdc: pop    r15
    0x29c1bde: ret
    0x29c1bdf: mov    rbx,rax
    0x29c1be2: lea    rdi,[rsp+0x8]
    0x29c1be7: jmp    29c1bf4
    0x29c1be9: mov    rbx,rax
    0x29c1bec: lea    rdi,[rsp+0x88]
    0x29c1bf4: call   1e2f960 <Localization::String::~String()@plt>
    0x29c1bf9: mov    rdi,rbx
    0x29c1bfc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c1b40";
}
// XP2 pending 0x29c1c10
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_DEAL>::SendGossipToAi(GameCore::Player::Instance & viewer) const {
    /* XP2 assembly
    0x29c1c10: push   rbp
    0x29c1c11: push   r15
    0x29c1c13: push   r14
    0x29c1c15: push   r12
    0x29c1c17: push   rbx
    0x29c1c18: sub    rsp,0x10
    0x29c1c1c: mov    rbx,rsi
    0x29c1c1f: mov    r14,rdi
    0x29c1c22: mov    rdi,rbx
    0x29c1c25: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29c1c2a: cmp    eax,DWORD PTR [r14+0x14]
    0x29c1c2e: je     29c1c98
    0x29c1c30: mov    rdi,rbx
    0x29c1c33: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29c1c38: cmp    eax,DWORD PTR [r14+0x10]
    0x29c1c3c: je     29c1c98
    0x29c1c3e: mov    rdi,rbx
    0x29c1c41: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x29c1c46: mov    r15,rax
    0x29c1c49: mov    ebp,DWORD PTR [r14+0x10]
    0x29c1c4d: lea    r12,[rsp+0x8]
    0x29c1c52: mov    esi,0x1
    0x29c1c57: mov    rdi,r12
    0x29c1c5a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x29c1c5f: mov    rdi,r15
    0x29c1c62: mov    esi,ebp
    0x29c1c64: mov    rdx,r12
    0x29c1c67: call   1ee6490 <GameCore::AI::Diplomatic::AdjustTrustValue(GameCore::PlayerTypes, FixedPointT<8u>)@plt>
    0x29c1c6c: mov    rdi,rbx
    0x29c1c6f: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x29c1c74: mov    rbx,rax
    0x29c1c77: mov    ebp,DWORD PTR [r14+0x14]
    0x29c1c7b: mov    r14,rsp
    0x29c1c7e: mov    esi,0x1
    0x29c1c83: mov    rdi,r14
    0x29c1c86: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x29c1c8b: mov    rdi,rbx
    0x29c1c8e: mov    esi,ebp
    0x29c1c90: mov    rdx,r14
    0x29c1c93: call   1ee6490 <GameCore::AI::Diplomatic::AdjustTrustValue(GameCore::PlayerTypes, FixedPointT<8u>)@plt>
    0x29c1c98: add    rsp,0x10
    0x29c1c9c: pop    rbx
    0x29c1c9d: pop    r12
    0x29c1c9f: pop    r14
    0x29c1ca1: pop    r15
    0x29c1ca3: pop    rbp
    0x29c1ca4: ret
    */
    throw "TODO: reconstruct 0x29c1c10";
}
// XP2 pending 0x29c1cb0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_DEAL>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29c1cb0: mov    eax,DWORD PTR [rdi+0x14]
    0x29c1cb3: ret
    */
    throw "TODO: reconstruct 0x29c1cb0";
}
// XP2 pending 0x29c1d90
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_DEAL>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29c1d90: push   r14
    0x29c1d92: push   rbx
    0x29c1d93: push   rax
    0x29c1d94: mov    r14,rsi
    0x29c1d97: mov    rbx,rdi
    0x29c1d9a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29c1d9f: lea    rsi,[rbx+0x14]
    0x29c1da3: mov    rdi,r14
    0x29c1da6: add    rsp,0x8
    0x29c1daa: pop    rbx
    0x29c1dab: pop    r14
    0x29c1dad: jmp    1f7c8c0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::OtherPlayerData&)@plt>
    */
    throw "TODO: reconstruct 0x29c1d90";
}
// XP2 pending 0x29c1dc0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_DEAL>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29c1dc0: push   r14
    0x29c1dc2: push   rbx
    0x29c1dc3: push   rax
    0x29c1dc4: mov    r14,rsi
    0x29c1dc7: mov    rbx,rdi
    0x29c1dca: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29c1dcf: lea    rsi,[rbx+0x14]
    0x29c1dd3: mov    rdi,r14
    0x29c1dd6: add    rsp,0x8
    0x29c1dda: pop    rbx
    0x29c1ddb: pop    r14
    0x29c1ddd: jmp    1e526d0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::OtherPlayerData const&)@plt>
    */
    throw "TODO: reconstruct 0x29c1dc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_RENEGE>
// XP2 pending 0x29ccec0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_RENEGE>::OccurrenceInstance() {
    /* XP2 assembly
    0x29ccec0: push   rbx
    0x29ccec1: mov    rbx,rdi
    0x29ccec4: mov    esi,0x1f5f0742
    0x29ccec9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29ccece: mov    rax,QWORD PTR [rip+0x113dcc3]        # 3b0ab98 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)526321474>+0x3bda8>
    0x29cced5: add    rax,0x10
    0x29cced9: mov    QWORD PTR [rbx],rax
    0x29ccedc: pop    rbx
    0x29ccedd: ret
    */
    throw "TODO: reconstruct 0x29ccec0";
}
// XP2 pending 0x29ccd50
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_RENEGE>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29ccd50: push   rbx
    0x29ccd51: mov    eax,esi
    0x29ccd53: mov    rbx,rdi
    0x29ccd56: mov    esi,0x1f5f0742
    0x29ccd5b: mov    edx,eax
    0x29ccd5d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29ccd62: mov    rax,QWORD PTR [rip+0x113de2f]        # 3b0ab98 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)526321474>+0x3bda8>
    0x29ccd69: add    rax,0x10
    0x29ccd6d: mov    QWORD PTR [rbx],rax
    0x29ccd70: pop    rbx
    0x29ccd71: ret
    */
    throw "TODO: reconstruct 0x29ccd50";
}
// XP2 pending 0x29ccd80
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_RENEGE>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29ccd80: mov    eax,0xffffffff
    0x29ccd85: ret
    */
    throw "TODO: reconstruct 0x29ccd80";
}
// XP2 pending 0x29c73e0
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_RENEGE>::GetInstanceType() {
    /* XP2 assembly
    0x29c73e0: mov    eax,0x1f5f0742
    0x29c73e5: ret
    */
    throw "TODO: reconstruct 0x29c73e0";
}
// XP2 pending 0x29c73f0
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_RENEGE>::CreateBase() {
    /* XP2 assembly
    0x29c73f0: push   rbx
    0x29c73f1: mov    edi,0x20
    0x29c73f6: call   1e72570 <operator new(unsigned long)@plt>
    0x29c73fb: mov    rbx,rax
    0x29c73fe: mov    rdi,rbx
    0x29c7401: call   1ec5600 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)526321474>::OccurrenceInstance()@plt>
    0x29c7406: mov    rax,rbx
    0x29c7409: pop    rbx
    0x29c740a: ret
    */
    throw "TODO: reconstruct 0x29c73f0";
}
// XP2 pending 0x29c7310
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_RENEGE> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_RENEGE>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c7310: push   rbp
    0x29c7311: push   rbx
    0x29c7312: push   rax
    0x29c7313: mov    ebp,edi
    0x29c7315: mov    edi,0x20
    0x29c731a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c731f: mov    rbx,rax
    0x29c7322: mov    rdi,rbx
    0x29c7325: mov    esi,ebp
    0x29c7327: call   1f97480 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)526321474>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c732c: mov    rax,rbx
    0x29c732f: add    rsp,0x8
    0x29c7333: pop    rbx
    0x29c7334: pop    rbp
    0x29c7335: ret
    */
    throw "TODO: reconstruct 0x29c7310";
}
// XP2 pending 0x29c1ea0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_RENEGE>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29c1ea0: push   r15
    0x29c1ea2: push   r14
    0x29c1ea4: push   r12
    0x29c1ea6: push   rbx
    0x29c1ea7: sub    rsp,0x108
    0x29c1eae: mov    r15,rcx
    0x29c1eb1: mov    rbx,rsi
    0x29c1eb4: mov    edi,DWORD PTR [rdi+0x14]
    0x29c1eb7: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29c1ebc: mov    r14,rax
    0x29c1ebf: lea    rsi,[rip+0x57e00b]        # 2f3fed1 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x851>
    0x29c1ec6: lea    r12,[rsp+0x88]
    0x29c1ece: mov    rdi,r12
    0x29c1ed1: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c1ed6: mov    rdi,rbx
    0x29c1ed9: mov    rsi,r12
    0x29c1edc: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c1ee1: lea    rdi,[rsp+0x88]
    0x29c1ee9: call   1e2f960 <Localization::String::~String()@plt>
    0x29c1eee: lea    r12,[rsp+0x8]
    0x29c1ef3: mov    rdi,r12
    0x29c1ef6: mov    rsi,r15
    0x29c1ef9: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c1efe: mov    rdi,rbx
    0x29c1f01: mov    rsi,r12
    0x29c1f04: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c1f09: lea    rdi,[rsp+0x8]
    0x29c1f0e: call   1e2f960 <Localization::String::~String()@plt>
    0x29c1f13: mov    rdi,r14
    0x29c1f16: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29c1f1b: mov    rdi,rax
    0x29c1f1e: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29c1f23: mov    rdi,rbx
    0x29c1f26: mov    rsi,rax
    0x29c1f29: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29c1f2e: mov    al,0x1
    0x29c1f30: add    rsp,0x108
    0x29c1f37: pop    rbx
    0x29c1f38: pop    r12
    0x29c1f3a: pop    r14
    0x29c1f3c: pop    r15
    0x29c1f3e: ret
    0x29c1f3f: mov    rbx,rax
    0x29c1f42: lea    rdi,[rsp+0x8]
    0x29c1f47: jmp    29c1f54
    0x29c1f49: mov    rbx,rax
    0x29c1f4c: lea    rdi,[rsp+0x88]
    0x29c1f54: call   1e2f960 <Localization::String::~String()@plt>
    0x29c1f59: mov    rdi,rbx
    0x29c1f5c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c1ea0";
}
// XP2 pending 0x29c1f70
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_RENEGE>::SendGossipToAi(GameCore::Player::Instance & viewer) const {
    /* XP2 assembly
    0x29c1f70: push   rbp
    0x29c1f71: push   r14
    0x29c1f73: push   rbx
    0x29c1f74: sub    rsp,0x10
    0x29c1f78: mov    rbx,rsi
    0x29c1f7b: mov    r14,rdi
    0x29c1f7e: mov    rdi,rbx
    0x29c1f81: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29c1f86: cmp    eax,DWORD PTR [r14+0x14]
    0x29c1f8a: je     29c1fc8
    0x29c1f8c: mov    rdi,rbx
    0x29c1f8f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29c1f94: cmp    eax,DWORD PTR [r14+0x10]
    0x29c1f98: je     29c1fc8
    0x29c1f9a: mov    rdi,rbx
    0x29c1f9d: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x29c1fa2: mov    rbx,rax
    0x29c1fa5: mov    ebp,DWORD PTR [r14+0x10]
    0x29c1fa9: lea    r14,[rsp+0x8]
    0x29c1fae: mov    esi,0xfffffffb
    0x29c1fb3: mov    rdi,r14
    0x29c1fb6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x29c1fbb: mov    rdi,rbx
    0x29c1fbe: mov    esi,ebp
    0x29c1fc0: mov    rdx,r14
    0x29c1fc3: call   1ee6490 <GameCore::AI::Diplomatic::AdjustTrustValue(GameCore::PlayerTypes, FixedPointT<8u>)@plt>
    0x29c1fc8: add    rsp,0x10
    0x29c1fcc: pop    rbx
    0x29c1fcd: pop    r14
    0x29c1fcf: pop    rbp
    0x29c1fd0: ret
    */
    throw "TODO: reconstruct 0x29c1f70";
}
// XP2 pending 0x29c20b0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_RENEGE>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29c20b0: push   r14
    0x29c20b2: push   rbx
    0x29c20b3: push   rax
    0x29c20b4: mov    r14,rsi
    0x29c20b7: mov    rbx,rdi
    0x29c20ba: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29c20bf: lea    rsi,[rbx+0x14]
    0x29c20c3: mov    rdi,r14
    0x29c20c6: add    rsp,0x8
    0x29c20ca: pop    rbx
    0x29c20cb: pop    r14
    0x29c20cd: jmp    1f7c8c0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::OtherPlayerData&)@plt>
    */
    throw "TODO: reconstruct 0x29c20b0";
}
// XP2 pending 0x29c20e0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_TRADE_RENEGE>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29c20e0: push   r14
    0x29c20e2: push   rbx
    0x29c20e3: push   rax
    0x29c20e4: mov    r14,rsi
    0x29c20e7: mov    rbx,rdi
    0x29c20ea: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29c20ef: lea    rsi,[rbx+0x14]
    0x29c20f3: mov    rdi,r14
    0x29c20f6: add    rsp,0x8
    0x29c20fa: pop    rbx
    0x29c20fb: pop    r14
    0x29c20fd: jmp    1e526d0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::OtherPlayerData const&)@plt>
    */
    throw "TODO: reconstruct 0x29c20e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_WAR_PREPARATION>
// XP2 pending 0x29cdba0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_WAR_PREPARATION>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cdba0: push   rbx
    0x29cdba1: mov    rbx,rdi
    0x29cdba4: mov    esi,0x78778e77
    0x29cdba9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cdbae: mov    rax,QWORD PTR [rip+0x114b783]        # 3b19338 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)2021101175>+0x49c98>
    0x29cdbb5: add    rax,0x10
    0x29cdbb9: mov    QWORD PTR [rbx],rax
    0x29cdbbc: pop    rbx
    0x29cdbbd: ret
    */
    throw "TODO: reconstruct 0x29cdba0";
}
// XP2 pending 0x29cd980
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_WAR_PREPARATION>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cd980: push   rbx
    0x29cd981: mov    eax,esi
    0x29cd983: mov    rbx,rdi
    0x29cd986: mov    esi,0x78778e77
    0x29cd98b: mov    edx,eax
    0x29cd98d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cd992: mov    rax,QWORD PTR [rip+0x114b99f]        # 3b19338 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)2021101175>+0x49c98>
    0x29cd999: add    rax,0x10
    0x29cd99d: mov    QWORD PTR [rbx],rax
    0x29cd9a0: pop    rbx
    0x29cd9a1: ret
    */
    throw "TODO: reconstruct 0x29cd980";
}
// XP2 pending 0x29cd9b0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_WAR_PREPARATION>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cd9b0: mov    eax,0xffffffff
    0x29cd9b5: ret
    */
    throw "TODO: reconstruct 0x29cd9b0";
}
// XP2 pending 0x29c7c00
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_WAR_PREPARATION>::GetInstanceType() {
    /* XP2 assembly
    0x29c7c00: mov    eax,0x78778e77
    0x29c7c05: ret
    */
    throw "TODO: reconstruct 0x29c7c00";
}
// XP2 pending 0x29c7c10
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_WAR_PREPARATION>::CreateBase() {
    /* XP2 assembly
    0x29c7c10: push   rbx
    0x29c7c11: mov    edi,0x20
    0x29c7c16: call   1e72570 <operator new(unsigned long)@plt>
    0x29c7c1b: mov    rbx,rax
    0x29c7c1e: mov    rdi,rbx
    0x29c7c21: call   1e73060 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)2021101175>::OccurrenceInstance()@plt>
    0x29c7c26: mov    rax,rbx
    0x29c7c29: pop    rbx
    0x29c7c2a: ret
    */
    throw "TODO: reconstruct 0x29c7c10";
}
// XP2 pending 0x29c7af0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_WAR_PREPARATION> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_WAR_PREPARATION>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c7af0: push   rbp
    0x29c7af1: push   rbx
    0x29c7af2: push   rax
    0x29c7af3: mov    ebp,edi
    0x29c7af5: mov    edi,0x20
    0x29c7afa: call   1e72570 <operator new(unsigned long)@plt>
    0x29c7aff: mov    rbx,rax
    0x29c7b02: mov    rdi,rbx
    0x29c7b05: mov    esi,ebp
    0x29c7b07: call   1eaa010 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, (GameCore::GossipTypes)2021101175>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c7b0c: mov    rax,rbx
    0x29c7b0f: add    rsp,0x8
    0x29c7b13: pop    rbx
    0x29c7b14: pop    rbp
    0x29c7b15: ret
    */
    throw "TODO: reconstruct 0x29c7af0";
}
// XP2 pending 0x29c3460
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_WAR_PREPARATION>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29c3460: push   r15
    0x29c3462: push   r14
    0x29c3464: push   r13
    0x29c3466: push   r12
    0x29c3468: push   rbx
    0x29c3469: sub    rsp,0x100
    0x29c3470: mov    r14,rcx
    0x29c3473: mov    r15,rsi
    0x29c3476: mov    r12,rdi
    0x29c3479: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x29c347e: mov    rdi,rax
    0x29c3481: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x29c3486: mov    rbx,rax
    0x29c3489: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x29c348e: mov    r13,rax
    0x29c3491: mov    esi,DWORD PTR [r12+0x14]
    0x29c3496: mov    rdi,rbx
    0x29c3499: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x29c349e: mov    rdi,rax
    0x29c34a1: call   1fb8e88 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const@plt>
    0x29c34a6: mov    rdi,r13
    0x29c34a9: mov    esi,eax
    0x29c34ab: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x29c34b0: mov    rbx,rax
    0x29c34b3: test   rbx,rbx
    0x29c34b6: je     29c351f
    0x29c34b8: lea    rsi,[rip+0x57caf9]        # 2f3ffb8 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x938>
    0x29c34bf: lea    r12,[rsp+0x80]
    0x29c34c7: mov    rdi,r12
    0x29c34ca: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c34cf: mov    rdi,r15
    0x29c34d2: mov    rsi,r12
    0x29c34d5: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c34da: lea    rdi,[rsp+0x80]
    0x29c34e2: call   1e2f960 <Localization::String::~String()@plt>
    0x29c34e7: mov    r12,rsp
    0x29c34ea: mov    rdi,r12
    0x29c34ed: mov    rsi,r14
    0x29c34f0: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c34f5: mov    rdi,r15
    0x29c34f8: mov    rsi,r12
    0x29c34fb: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c3500: mov    rdi,rsp
    0x29c3503: call   1e2f960 <Localization::String::~String()@plt>
    0x29c3508: mov    rdi,rbx
    0x29c350b: call   1ed8ff0 <GameCore::Definition::Civilization::GetName() const@plt>
    0x29c3510: mov    rdi,r15
    0x29c3513: mov    rsi,rax
    0x29c3516: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29c351b: mov    al,0x1
    0x29c351d: jmp    29c3521
    0x29c351f: xor    eax,eax
    0x29c3521: add    rsp,0x100
    0x29c3528: pop    rbx
    0x29c3529: pop    r12
    0x29c352b: pop    r13
    0x29c352d: pop    r14
    0x29c352f: pop    r15
    0x29c3531: ret
    0x29c3532: mov    rbx,rax
    0x29c3535: mov    rdi,rsp
    0x29c3538: jmp    29c3545
    0x29c353a: mov    rbx,rax
    0x29c353d: lea    rdi,[rsp+0x80]
    0x29c3545: call   1e2f960 <Localization::String::~String()@plt>
    0x29c354a: mov    rdi,rbx
    0x29c354d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c3460";
}
// XP2 pending 0x29c3560
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_WAR_PREPARATION>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29c3560: ret
    */
    throw "TODO: reconstruct 0x29c3560";
}
// XP2 pending 0x29c3640
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_WAR_PREPARATION>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29c3640: push   r14
    0x29c3642: push   rbx
    0x29c3643: push   rax
    0x29c3644: mov    r14,rsi
    0x29c3647: mov    rbx,rdi
    0x29c364a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29c364f: lea    rsi,[rbx+0x14]
    0x29c3653: mov    rdi,r14
    0x29c3656: add    rsp,0x8
    0x29c365a: pop    rbx
    0x29c365b: pop    r14
    0x29c365d: jmp    1f7c8c0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::OtherPlayerData&)@plt>
    */
    throw "TODO: reconstruct 0x29c3640";
}
// XP2 pending 0x29c3670
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::OtherPlayerData, GameCore::GOSSIP_WAR_PREPARATION>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29c3670: push   r14
    0x29c3672: push   rbx
    0x29c3673: push   rax
    0x29c3674: mov    r14,rsi
    0x29c3677: mov    rbx,rdi
    0x29c367a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29c367f: lea    rsi,[rbx+0x14]
    0x29c3683: mov    rdi,r14
    0x29c3686: add    rsp,0x8
    0x29c368a: pop    rbx
    0x29c368b: pop    r14
    0x29c368d: jmp    1e526d0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::OtherPlayerData const&)@plt>
    */
    throw "TODO: reconstruct 0x29c3670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerBeliefData, GameCore::GOSSIP_CREATE_PANTHEON>
// XP2 pending 0x29cb1c0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerBeliefData, GameCore::GOSSIP_CREATE_PANTHEON>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cb1c0: push   rbx
    0x29cb1c1: mov    rbx,rdi
    0x29cb1c4: mov    esi,0x3631921
    0x29cb1c9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cb1ce: mov    rax,QWORD PTR [rip+0x11544bb]        # 3b1f690 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerBeliefData, (GameCore::GossipTypes)56826145>+0x51ee0>
    0x29cb1d5: add    rax,0x10
    0x29cb1d9: mov    QWORD PTR [rbx],rax
    0x29cb1dc: pop    rbx
    0x29cb1dd: ret
    */
    throw "TODO: reconstruct 0x29cb1c0";
}
// XP2 pending 0x29cb050
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerBeliefData, GameCore::GOSSIP_CREATE_PANTHEON>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cb050: push   rbx
    0x29cb051: mov    eax,esi
    0x29cb053: mov    rbx,rdi
    0x29cb056: mov    esi,0x3631921
    0x29cb05b: mov    edx,eax
    0x29cb05d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cb062: mov    rax,QWORD PTR [rip+0x1154627]        # 3b1f690 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerBeliefData, (GameCore::GossipTypes)56826145>+0x51ee0>
    0x29cb069: add    rax,0x10
    0x29cb06d: mov    QWORD PTR [rbx],rax
    0x29cb070: pop    rbx
    0x29cb071: ret
    */
    throw "TODO: reconstruct 0x29cb050";
}
// XP2 pending 0x29cb080
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerBeliefData, GameCore::GOSSIP_CREATE_PANTHEON>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cb080: mov    eax,0xffffffff
    0x29cb085: ret
    */
    throw "TODO: reconstruct 0x29cb080";
}
// XP2 pending 0x29c5e30
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerBeliefData, GameCore::GOSSIP_CREATE_PANTHEON>::GetInstanceType() {
    /* XP2 assembly
    0x29c5e30: mov    eax,0x3631921
    0x29c5e35: ret
    */
    throw "TODO: reconstruct 0x29c5e30";
}
// XP2 pending 0x29c5e40
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerBeliefData, GameCore::GOSSIP_CREATE_PANTHEON>::CreateBase() {
    /* XP2 assembly
    0x29c5e40: push   rbx
    0x29c5e41: mov    edi,0x20
    0x29c5e46: call   1e72570 <operator new(unsigned long)@plt>
    0x29c5e4b: mov    rbx,rax
    0x29c5e4e: mov    rdi,rbx
    0x29c5e51: call   1f1ef00 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerBeliefData, (GameCore::GossipTypes)56826145>::OccurrenceInstance()@plt>
    0x29c5e56: mov    rax,rbx
    0x29c5e59: pop    rbx
    0x29c5e5a: ret
    */
    throw "TODO: reconstruct 0x29c5e40";
}
// XP2 pending 0x29c5d60
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerBeliefData, GameCore::GOSSIP_CREATE_PANTHEON> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerBeliefData, GameCore::GOSSIP_CREATE_PANTHEON>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c5d60: push   rbp
    0x29c5d61: push   rbx
    0x29c5d62: push   rax
    0x29c5d63: mov    ebp,edi
    0x29c5d65: mov    edi,0x20
    0x29c5d6a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c5d6f: mov    rbx,rax
    0x29c5d72: mov    rdi,rbx
    0x29c5d75: mov    esi,ebp
    0x29c5d77: call   1e8cda0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerBeliefData, (GameCore::GossipTypes)56826145>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c5d7c: mov    rax,rbx
    0x29c5d7f: add    rsp,0x8
    0x29c5d83: pop    rbx
    0x29c5d84: pop    rbp
    0x29c5d85: ret
    */
    throw "TODO: reconstruct 0x29c5d60";
}
// XP2 pending 0x29bd340
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerBeliefData, GameCore::GOSSIP_CREATE_PANTHEON>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bd340: push   r15
    0x29bd342: push   r14
    0x29bd344: push   r12
    0x29bd346: push   rbx
    0x29bd347: sub    rsp,0x108
    0x29bd34e: mov    r15,rcx
    0x29bd351: mov    rbx,rsi
    0x29bd354: mov    edi,DWORD PTR [rdi+0x14]
    0x29bd357: call   1f6d760 <GameCore::Types::GetDisplayName(GameCore::BeliefTypes)@plt>
    0x29bd35c: mov    r14,rax
    0x29bd35f: lea    rsi,[rip+0x582729]        # 2f3fa8f <typeinfo name for GameCore::Game::Gossip::Occurrence+0x40f>
    0x29bd366: lea    r12,[rsp+0x88]
    0x29bd36e: mov    rdi,r12
    0x29bd371: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bd376: mov    rdi,rbx
    0x29bd379: mov    rsi,r12
    0x29bd37c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bd381: lea    rdi,[rsp+0x88]
    0x29bd389: call   1e2f960 <Localization::String::~String()@plt>
    0x29bd38e: lea    r12,[rsp+0x8]
    0x29bd393: mov    rdi,r12
    0x29bd396: mov    rsi,r15
    0x29bd399: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bd39e: mov    rdi,rbx
    0x29bd3a1: mov    rsi,r12
    0x29bd3a4: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bd3a9: lea    rdi,[rsp+0x8]
    0x29bd3ae: call   1e2f960 <Localization::String::~String()@plt>
    0x29bd3b3: test   r14,r14
    0x29bd3b6: lea    rsi,[rip+0x43f995]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29bd3bd: cmovne rsi,r14
    0x29bd3c1: mov    rdi,rbx
    0x29bd3c4: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bd3c9: mov    al,0x1
    0x29bd3cb: add    rsp,0x108
    0x29bd3d2: pop    rbx
    0x29bd3d3: pop    r12
    0x29bd3d5: pop    r14
    0x29bd3d7: pop    r15
    0x29bd3d9: ret
    0x29bd3da: mov    rbx,rax
    0x29bd3dd: lea    rdi,[rsp+0x8]
    0x29bd3e2: jmp    29bd3ef
    0x29bd3e4: mov    rbx,rax
    0x29bd3e7: lea    rdi,[rsp+0x88]
    0x29bd3ef: call   1e2f960 <Localization::String::~String()@plt>
    0x29bd3f4: mov    rdi,rbx
    0x29bd3f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bd340";
}
// XP2 pending 0x29bd400
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerBeliefData, GameCore::GOSSIP_CREATE_PANTHEON>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29bd400: ret
    */
    throw "TODO: reconstruct 0x29bd400";
}
// XP2 pending 0x29bd4e0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerBeliefData, GameCore::GOSSIP_CREATE_PANTHEON>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29bd4e0: push   r14
    0x29bd4e2: push   rbx
    0x29bd4e3: push   rax
    0x29bd4e4: mov    r14,rsi
    0x29bd4e7: mov    rbx,rdi
    0x29bd4ea: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29bd4ef: lea    rsi,[rbx+0x14]
    0x29bd4f3: mov    rdi,r14
    0x29bd4f6: add    rsp,0x8
    0x29bd4fa: pop    rbx
    0x29bd4fb: pop    r14
    0x29bd4fd: jmp    1f918f0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::PlayerBeliefData&)@plt>
    */
    throw "TODO: reconstruct 0x29bd4e0";
}
// XP2 pending 0x29bd510
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerBeliefData, GameCore::GOSSIP_CREATE_PANTHEON>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29bd510: push   r14
    0x29bd512: push   rbx
    0x29bd513: push   rax
    0x29bd514: mov    r14,rsi
    0x29bd517: mov    rbx,rdi
    0x29bd51a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bd51f: lea    rsi,[rbx+0x14]
    0x29bd523: mov    rdi,r14
    0x29bd526: add    rsp,0x8
    0x29bd52a: pop    rbx
    0x29bd52b: pop    r14
    0x29bd52d: jmp    1ec68b0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::PlayerBeliefData const&)@plt>
    */
    throw "TODO: reconstruct 0x29bd510";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerCivicData, GameCore::GOSSIP_CULTUREVATE_CIVIC>
// XP2 pending 0x29c9820
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerCivicData, GameCore::GOSSIP_CULTUREVATE_CIVIC>::OccurrenceInstance() {
    /* XP2 assembly
    0x29c9820: push   rbx
    0x29c9821: mov    rbx,rdi
    0x29c9824: mov    esi,0x214e06cd
    0x29c9829: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29c982e: mov    rax,QWORD PTR [rip+0x114ce53]        # 3b16688 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerCivicData, (GameCore::GossipTypes)558761677>+0x4a380>
    0x29c9835: add    rax,0x10
    0x29c9839: mov    QWORD PTR [rbx],rax
    0x29c983c: pop    rbx
    0x29c983d: ret
    */
    throw "TODO: reconstruct 0x29c9820";
}
// XP2 pending 0x29c96b0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerCivicData, GameCore::GOSSIP_CULTUREVATE_CIVIC>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c96b0: push   rbx
    0x29c96b1: mov    eax,esi
    0x29c96b3: mov    rbx,rdi
    0x29c96b6: mov    esi,0x214e06cd
    0x29c96bb: mov    edx,eax
    0x29c96bd: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29c96c2: mov    rax,QWORD PTR [rip+0x114cfbf]        # 3b16688 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerCivicData, (GameCore::GossipTypes)558761677>+0x4a380>
    0x29c96c9: add    rax,0x10
    0x29c96cd: mov    QWORD PTR [rbx],rax
    0x29c96d0: pop    rbx
    0x29c96d1: ret
    */
    throw "TODO: reconstruct 0x29c96b0";
}
// XP2 pending 0x29c96e0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerCivicData, GameCore::GOSSIP_CULTUREVATE_CIVIC>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29c96e0: mov    eax,0xffffffff
    0x29c96e5: ret
    */
    throw "TODO: reconstruct 0x29c96e0";
}
// XP2 pending 0x29c4c70
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerCivicData, GameCore::GOSSIP_CULTUREVATE_CIVIC>::GetInstanceType() {
    /* XP2 assembly
    0x29c4c70: mov    eax,0x214e06cd
    0x29c4c75: ret
    */
    throw "TODO: reconstruct 0x29c4c70";
}
// XP2 pending 0x29c4c80
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerCivicData, GameCore::GOSSIP_CULTUREVATE_CIVIC>::CreateBase() {
    /* XP2 assembly
    0x29c4c80: push   rbx
    0x29c4c81: mov    edi,0x20
    0x29c4c86: call   1e72570 <operator new(unsigned long)@plt>
    0x29c4c8b: mov    rbx,rax
    0x29c4c8e: mov    rdi,rbx
    0x29c4c91: call   1ef4d00 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerCivicData, (GameCore::GossipTypes)558761677>::OccurrenceInstance()@plt>
    0x29c4c96: mov    rax,rbx
    0x29c4c99: pop    rbx
    0x29c4c9a: ret
    */
    throw "TODO: reconstruct 0x29c4c80";
}
// XP2 pending 0x29c4ba0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerCivicData, GameCore::GOSSIP_CULTUREVATE_CIVIC> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerCivicData, GameCore::GOSSIP_CULTUREVATE_CIVIC>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c4ba0: push   rbp
    0x29c4ba1: push   rbx
    0x29c4ba2: push   rax
    0x29c4ba3: mov    ebp,edi
    0x29c4ba5: mov    edi,0x20
    0x29c4baa: call   1e72570 <operator new(unsigned long)@plt>
    0x29c4baf: mov    rbx,rax
    0x29c4bb2: mov    rdi,rbx
    0x29c4bb5: mov    esi,ebp
    0x29c4bb7: call   1f821d0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerCivicData, (GameCore::GossipTypes)558761677>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c4bbc: mov    rax,rbx
    0x29c4bbf: add    rsp,0x8
    0x29c4bc3: pop    rbx
    0x29c4bc4: pop    rbp
    0x29c4bc5: ret
    */
    throw "TODO: reconstruct 0x29c4ba0";
}
// XP2 pending 0x29b9f40
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerCivicData, GameCore::GOSSIP_CULTUREVATE_CIVIC>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29b9f40: push   r15
    0x29b9f42: push   r14
    0x29b9f44: push   r12
    0x29b9f46: push   rbx
    0x29b9f47: sub    rsp,0x108
    0x29b9f4e: mov    r15,rcx
    0x29b9f51: mov    rbx,rsi
    0x29b9f54: mov    edi,DWORD PTR [rdi+0x14]
    0x29b9f57: call   1ebddf0 <GameCore::Types::GetDisplayName(GameCore::CivicTypes)@plt>
    0x29b9f5c: mov    r14,rax
    0x29b9f5f: lea    rsi,[rip+0x58593f]        # 2f3f8a5 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x225>
    0x29b9f66: lea    r12,[rsp+0x88]
    0x29b9f6e: mov    rdi,r12
    0x29b9f71: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29b9f76: mov    rdi,rbx
    0x29b9f79: mov    rsi,r12
    0x29b9f7c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29b9f81: lea    rdi,[rsp+0x88]
    0x29b9f89: call   1e2f960 <Localization::String::~String()@plt>
    0x29b9f8e: lea    r12,[rsp+0x8]
    0x29b9f93: mov    rdi,r12
    0x29b9f96: mov    rsi,r15
    0x29b9f99: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29b9f9e: mov    rdi,rbx
    0x29b9fa1: mov    rsi,r12
    0x29b9fa4: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29b9fa9: lea    rdi,[rsp+0x8]
    0x29b9fae: call   1e2f960 <Localization::String::~String()@plt>
    0x29b9fb3: mov    rdi,rbx
    0x29b9fb6: mov    rsi,r14
    0x29b9fb9: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b9fbe: mov    al,0x1
    0x29b9fc0: add    rsp,0x108
    0x29b9fc7: pop    rbx
    0x29b9fc8: pop    r12
    0x29b9fca: pop    r14
    0x29b9fcc: pop    r15
    0x29b9fce: ret
    0x29b9fcf: mov    rbx,rax
    0x29b9fd2: lea    rdi,[rsp+0x8]
    0x29b9fd7: jmp    29b9fe4
    0x29b9fd9: mov    rbx,rax
    0x29b9fdc: lea    rdi,[rsp+0x88]
    0x29b9fe4: call   1e2f960 <Localization::String::~String()@plt>
    0x29b9fe9: mov    rdi,rbx
    0x29b9fec: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29b9f40";
}
// XP2 pending 0x29ba000
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerCivicData, GameCore::GOSSIP_CULTUREVATE_CIVIC>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29ba000: ret
    */
    throw "TODO: reconstruct 0x29ba000";
}
// XP2 pending 0x29ba0e0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerCivicData, GameCore::GOSSIP_CULTUREVATE_CIVIC>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29ba0e0: push   r14
    0x29ba0e2: push   rbx
    0x29ba0e3: push   rax
    0x29ba0e4: mov    r14,rsi
    0x29ba0e7: mov    rbx,rdi
    0x29ba0ea: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29ba0ef: lea    rsi,[rbx+0x14]
    0x29ba0f3: mov    rdi,r14
    0x29ba0f6: add    rsp,0x8
    0x29ba0fa: pop    rbx
    0x29ba0fb: pop    r14
    0x29ba0fd: jmp    1e51700 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::PlayerCivicData&)@plt>
    */
    throw "TODO: reconstruct 0x29ba0e0";
}
// XP2 pending 0x29ba110
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerCivicData, GameCore::GOSSIP_CULTUREVATE_CIVIC>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29ba110: push   r14
    0x29ba112: push   rbx
    0x29ba113: push   rax
    0x29ba114: mov    r14,rsi
    0x29ba117: mov    rbx,rdi
    0x29ba11a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29ba11f: lea    rsi,[rbx+0x14]
    0x29ba123: mov    rdi,r14
    0x29ba126: add    rsp,0x8
    0x29ba12a: pop    rbx
    0x29ba12b: pop    r14
    0x29ba12d: jmp    1f3e5a0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::PlayerCivicData const&)@plt>
    */
    throw "TODO: reconstruct 0x29ba110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerEraData, GameCore::GOSSIP_ERA_CHANGED>
// XP2 pending 0x29ca1e0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerEraData, GameCore::GOSSIP_ERA_CHANGED>::OccurrenceInstance() {
    /* XP2 assembly
    0x29ca1e0: push   rbx
    0x29ca1e1: mov    rbx,rdi
    0x29ca1e4: mov    esi,0xd0b71d9f
    0x29ca1e9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29ca1ee: mov    rax,QWORD PTR [rip+0x1144fbb]        # 3b0f1b0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerEraData, (GameCore::GossipTypes)3501661599>+0x42678>
    0x29ca1f5: add    rax,0x10
    0x29ca1f9: mov    QWORD PTR [rbx],rax
    0x29ca1fc: pop    rbx
    0x29ca1fd: ret
    */
    throw "TODO: reconstruct 0x29ca1e0";
}
// XP2 pending 0x29ca070
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerEraData, GameCore::GOSSIP_ERA_CHANGED>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29ca070: push   rbx
    0x29ca071: mov    eax,esi
    0x29ca073: mov    rbx,rdi
    0x29ca076: mov    esi,0xd0b71d9f
    0x29ca07b: mov    edx,eax
    0x29ca07d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29ca082: mov    rax,QWORD PTR [rip+0x1145127]        # 3b0f1b0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerEraData, (GameCore::GossipTypes)3501661599>+0x42678>
    0x29ca089: add    rax,0x10
    0x29ca08d: mov    QWORD PTR [rbx],rax
    0x29ca090: pop    rbx
    0x29ca091: ret
    */
    throw "TODO: reconstruct 0x29ca070";
}
// XP2 pending 0x29ca0a0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerEraData, GameCore::GOSSIP_ERA_CHANGED>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29ca0a0: mov    eax,0xffffffff
    0x29ca0a5: ret
    */
    throw "TODO: reconstruct 0x29ca0a0";
}
// XP2 pending 0x29c53e0
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerEraData, GameCore::GOSSIP_ERA_CHANGED>::GetInstanceType() {
    /* XP2 assembly
    0x29c53e0: mov    eax,0xd0b71d9f
    0x29c53e5: ret
    */
    throw "TODO: reconstruct 0x29c53e0";
}
// XP2 pending 0x29c53f0
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerEraData, GameCore::GOSSIP_ERA_CHANGED>::CreateBase() {
    /* XP2 assembly
    0x29c53f0: push   rbx
    0x29c53f1: mov    edi,0x20
    0x29c53f6: call   1e72570 <operator new(unsigned long)@plt>
    0x29c53fb: mov    rbx,rax
    0x29c53fe: mov    rdi,rbx
    0x29c5401: call   1ec0190 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerEraData, (GameCore::GossipTypes)3501661599>::OccurrenceInstance()@plt>
    0x29c5406: mov    rax,rbx
    0x29c5409: pop    rbx
    0x29c540a: ret
    */
    throw "TODO: reconstruct 0x29c53f0";
}
// XP2 pending 0x29c5310
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerEraData, GameCore::GOSSIP_ERA_CHANGED> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerEraData, GameCore::GOSSIP_ERA_CHANGED>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c5310: push   rbp
    0x29c5311: push   rbx
    0x29c5312: push   rax
    0x29c5313: mov    ebp,edi
    0x29c5315: mov    edi,0x20
    0x29c531a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c531f: mov    rbx,rax
    0x29c5322: mov    rdi,rbx
    0x29c5325: mov    esi,ebp
    0x29c5327: call   1f2eb40 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerEraData, (GameCore::GossipTypes)3501661599>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c532c: mov    rax,rbx
    0x29c532f: add    rsp,0x8
    0x29c5333: pop    rbx
    0x29c5334: pop    rbp
    0x29c5335: ret
    */
    throw "TODO: reconstruct 0x29c5310";
}
// XP2 pending 0x29bb660
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerEraData, GameCore::GOSSIP_ERA_CHANGED>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bb660: push   r15
    0x29bb662: push   r14
    0x29bb664: push   r13
    0x29bb666: push   r12
    0x29bb668: push   rbx
    0x29bb669: sub    rsp,0x100
    0x29bb670: mov    r12,rcx
    0x29bb673: mov    r13,rsi
    0x29bb676: mov    rbx,rdi
    0x29bb679: mov    edi,DWORD PTR [rbx+0x14]
    0x29bb67c: call   1f20390 <GameCore::Types::GetDisplayName(GameCore::EraTypes)@plt>
    0x29bb681: mov    r14,rax
    0x29bb684: mov    edi,DWORD PTR [rbx+0x18]
    0x29bb687: call   1f20390 <GameCore::Types::GetDisplayName(GameCore::EraTypes)@plt>
    0x29bb68c: mov    r15,rax
    0x29bb68f: lea    rsi,[rip+0x5842d1]        # 2f3f967 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x2e7>
    0x29bb696: lea    rbx,[rsp+0x80]
    0x29bb69e: mov    rdi,rbx
    0x29bb6a1: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bb6a6: mov    rdi,r13
    0x29bb6a9: mov    rsi,rbx
    0x29bb6ac: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bb6b1: lea    rdi,[rsp+0x80]
    0x29bb6b9: call   1e2f960 <Localization::String::~String()@plt>
    0x29bb6be: mov    rbx,rsp
    0x29bb6c1: mov    rdi,rbx
    0x29bb6c4: mov    rsi,r12
    0x29bb6c7: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bb6cc: mov    rdi,r13
    0x29bb6cf: mov    rsi,rbx
    0x29bb6d2: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bb6d7: mov    rdi,rsp
    0x29bb6da: call   1e2f960 <Localization::String::~String()@plt>
    0x29bb6df: mov    rdi,r13
    0x29bb6e2: mov    rsi,r14
    0x29bb6e5: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bb6ea: mov    rdi,r13
    0x29bb6ed: mov    rsi,r15
    0x29bb6f0: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bb6f5: mov    al,0x1
    0x29bb6f7: add    rsp,0x100
    0x29bb6fe: pop    rbx
    0x29bb6ff: pop    r12
    0x29bb701: pop    r13
    0x29bb703: pop    r14
    0x29bb705: pop    r15
    0x29bb707: ret
    0x29bb708: mov    rbx,rax
    0x29bb70b: mov    rdi,rsp
    0x29bb70e: jmp    29bb71b
    0x29bb710: mov    rbx,rax
    0x29bb713: lea    rdi,[rsp+0x80]
    0x29bb71b: call   1e2f960 <Localization::String::~String()@plt>
    0x29bb720: mov    rdi,rbx
    0x29bb723: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bb660";
}
// XP2 pending 0x29bb730
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerEraData, GameCore::GOSSIP_ERA_CHANGED>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29bb730: ret
    */
    throw "TODO: reconstruct 0x29bb730";
}
// XP2 pending 0x29bb810
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerEraData, GameCore::GOSSIP_ERA_CHANGED>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29bb810: push   r14
    0x29bb812: push   rbx
    0x29bb813: push   rax
    0x29bb814: mov    r14,rsi
    0x29bb817: mov    rbx,rdi
    0x29bb81a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29bb81f: lea    rsi,[rbx+0x14]
    0x29bb823: mov    rdi,r14
    0x29bb826: add    rsp,0x8
    0x29bb82a: pop    rbx
    0x29bb82b: pop    r14
    0x29bb82d: jmp    1ea4280 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::PlayerEraData&)@plt>
    */
    throw "TODO: reconstruct 0x29bb810";
}
// XP2 pending 0x29bb840
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerEraData, GameCore::GOSSIP_ERA_CHANGED>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29bb840: push   r14
    0x29bb842: push   rbx
    0x29bb843: push   rax
    0x29bb844: mov    r14,rsi
    0x29bb847: mov    rbx,rdi
    0x29bb84a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bb84f: lea    rsi,[rbx+0x14]
    0x29bb853: mov    rdi,r14
    0x29bb856: add    rsp,0x8
    0x29bb85a: pop    rbx
    0x29bb85b: pop    r14
    0x29bb85d: jmp    1e1e140 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::PlayerEraData const&)@plt>
    */
    throw "TODO: reconstruct 0x29bb840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerFeatureData, GameCore::GOSSIP_FIND_NATURAL_WONDER>
// XP2 pending 0x29cade0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerFeatureData, GameCore::GOSSIP_FIND_NATURAL_WONDER>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cade0: push   rbx
    0x29cade1: mov    rbx,rdi
    0x29cade4: mov    esi,0x767e6a1b
    0x29cade9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cadee: mov    rax,QWORD PTR [rip+0x1149593]        # 3b14388 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerFeatureData, (GameCore::GossipTypes)1987996187>+0x46f18>
    0x29cadf5: add    rax,0x10
    0x29cadf9: mov    QWORD PTR [rbx],rax
    0x29cadfc: pop    rbx
    0x29cadfd: ret
    */
    throw "TODO: reconstruct 0x29cade0";
}
// XP2 pending 0x29cac40
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerFeatureData, GameCore::GOSSIP_FIND_NATURAL_WONDER>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cac40: push   rbx
    0x29cac41: mov    eax,esi
    0x29cac43: mov    rbx,rdi
    0x29cac46: mov    esi,0x767e6a1b
    0x29cac4b: mov    edx,eax
    0x29cac4d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cac52: mov    rax,QWORD PTR [rip+0x114972f]        # 3b14388 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerFeatureData, (GameCore::GossipTypes)1987996187>+0x46f18>
    0x29cac59: add    rax,0x10
    0x29cac5d: mov    QWORD PTR [rbx],rax
    0x29cac60: pop    rbx
    0x29cac61: ret
    */
    throw "TODO: reconstruct 0x29cac40";
}
// XP2 pending 0x29cac70
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerFeatureData, GameCore::GOSSIP_FIND_NATURAL_WONDER>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cac70: mov    eax,0xffffffff
    0x29cac75: ret
    */
    throw "TODO: reconstruct 0x29cac70";
}
// XP2 pending 0x29c5b60
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerFeatureData, GameCore::GOSSIP_FIND_NATURAL_WONDER>::GetInstanceType() {
    /* XP2 assembly
    0x29c5b60: mov    eax,0x767e6a1b
    0x29c5b65: ret
    */
    throw "TODO: reconstruct 0x29c5b60";
}
// XP2 pending 0x29c5b70
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerFeatureData, GameCore::GOSSIP_FIND_NATURAL_WONDER>::CreateBase() {
    /* XP2 assembly
    0x29c5b70: push   rbx
    0x29c5b71: mov    edi,0x20
    0x29c5b76: call   1e72570 <operator new(unsigned long)@plt>
    0x29c5b7b: mov    rbx,rax
    0x29c5b7e: mov    rdi,rbx
    0x29c5b81: call   1ec07e0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerFeatureData, (GameCore::GossipTypes)1987996187>::OccurrenceInstance()@plt>
    0x29c5b86: mov    rax,rbx
    0x29c5b89: pop    rbx
    0x29c5b8a: ret
    */
    throw "TODO: reconstruct 0x29c5b70";
}
// XP2 pending 0x29c5a90
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerFeatureData, GameCore::GOSSIP_FIND_NATURAL_WONDER> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerFeatureData, GameCore::GOSSIP_FIND_NATURAL_WONDER>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c5a90: push   rbp
    0x29c5a91: push   rbx
    0x29c5a92: push   rax
    0x29c5a93: mov    ebp,edi
    0x29c5a95: mov    edi,0x20
    0x29c5a9a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c5a9f: mov    rbx,rax
    0x29c5aa2: mov    rdi,rbx
    0x29c5aa5: mov    esi,ebp
    0x29c5aa7: call   1f06c30 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerFeatureData, (GameCore::GossipTypes)1987996187>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c5aac: mov    rax,rbx
    0x29c5aaf: add    rsp,0x8
    0x29c5ab3: pop    rbx
    0x29c5ab4: pop    rbp
    0x29c5ab5: ret
    */
    throw "TODO: reconstruct 0x29c5a90";
}
// XP2 pending 0x29bca30
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerFeatureData, GameCore::GOSSIP_FIND_NATURAL_WONDER>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bca30: push   r15
    0x29bca32: push   r14
    0x29bca34: push   r12
    0x29bca36: push   rbx
    0x29bca37: sub    rsp,0x108
    0x29bca3e: mov    r15,rcx
    0x29bca41: mov    rbx,rsi
    0x29bca44: mov    edi,DWORD PTR [rdi+0x14]
    0x29bca47: call   1ea92f0 <GameCore::Types::GetDisplayName(GameCore::FeatureTypes)@plt>
    0x29bca4c: mov    r14,rax
    0x29bca4f: lea    rsi,[rip+0x582fdc]        # 2f3fa32 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x3b2>
    0x29bca56: lea    r12,[rsp+0x88]
    0x29bca5e: mov    rdi,r12
    0x29bca61: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bca66: mov    rdi,rbx
    0x29bca69: mov    rsi,r12
    0x29bca6c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bca71: lea    rdi,[rsp+0x88]
    0x29bca79: call   1e2f960 <Localization::String::~String()@plt>
    0x29bca7e: lea    r12,[rsp+0x8]
    0x29bca83: mov    rdi,r12
    0x29bca86: mov    rsi,r15
    0x29bca89: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bca8e: mov    rdi,rbx
    0x29bca91: mov    rsi,r12
    0x29bca94: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bca99: lea    rdi,[rsp+0x8]
    0x29bca9e: call   1e2f960 <Localization::String::~String()@plt>
    0x29bcaa3: mov    rdi,rbx
    0x29bcaa6: mov    rsi,r14
    0x29bcaa9: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bcaae: mov    al,0x1
    0x29bcab0: add    rsp,0x108
    0x29bcab7: pop    rbx
    0x29bcab8: pop    r12
    0x29bcaba: pop    r14
    0x29bcabc: pop    r15
    0x29bcabe: ret
    0x29bcabf: mov    rbx,rax
    0x29bcac2: lea    rdi,[rsp+0x8]
    0x29bcac7: jmp    29bcad4
    0x29bcac9: mov    rbx,rax
    0x29bcacc: lea    rdi,[rsp+0x88]
    0x29bcad4: call   1e2f960 <Localization::String::~String()@plt>
    0x29bcad9: mov    rdi,rbx
    0x29bcadc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bca30";
}
// XP2 pending 0x29bcaf0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerFeatureData, GameCore::GOSSIP_FIND_NATURAL_WONDER>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29bcaf0: ret
    */
    throw "TODO: reconstruct 0x29bcaf0";
}
// XP2 pending 0x29bcbd0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerFeatureData, GameCore::GOSSIP_FIND_NATURAL_WONDER>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29bcbd0: push   r14
    0x29bcbd2: push   rbx
    0x29bcbd3: push   rax
    0x29bcbd4: mov    r14,rsi
    0x29bcbd7: mov    rbx,rdi
    0x29bcbda: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29bcbdf: lea    rsi,[rbx+0x14]
    0x29bcbe3: mov    rdi,r14
    0x29bcbe6: add    rsp,0x8
    0x29bcbea: pop    rbx
    0x29bcbeb: pop    r14
    0x29bcbed: jmp    1e4c060 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::PlayerFeatureData&)@plt>
    */
    throw "TODO: reconstruct 0x29bcbd0";
}
// XP2 pending 0x29bcc00
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerFeatureData, GameCore::GOSSIP_FIND_NATURAL_WONDER>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29bcc00: push   r14
    0x29bcc02: push   rbx
    0x29bcc03: push   rax
    0x29bcc04: mov    r14,rsi
    0x29bcc07: mov    rbx,rdi
    0x29bcc0a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bcc0f: lea    rsi,[rbx+0x14]
    0x29bcc13: mov    rdi,r14
    0x29bcc16: add    rsp,0x8
    0x29bcc1a: pop    rbx
    0x29bcc1b: pop    r14
    0x29bcc1d: jmp    1f84bf0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::PlayerFeatureData const&)@plt>
    */
    throw "TODO: reconstruct 0x29bcc00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_FOUND_RELIGION>
// XP2 pending 0x29cbbc0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_FOUND_RELIGION>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cbbc0: push   rbx
    0x29cbbc1: mov    rbx,rdi
    0x29cbbc4: mov    esi,0x4d08f614
    0x29cbbc9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cbbce: mov    rax,QWORD PTR [rip+0x1151843]        # 3b1d418 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, (GameCore::GossipTypes)1292432916>+0x4f4a8>
    0x29cbbd5: add    rax,0x10
    0x29cbbd9: mov    QWORD PTR [rbx],rax
    0x29cbbdc: pop    rbx
    0x29cbbdd: ret
    */
    throw "TODO: reconstruct 0x29cbbc0";
}
// XP2 pending 0x29cbb20
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_FOUND_RELIGION>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cbb20: push   rbx
    0x29cbb21: mov    eax,esi
    0x29cbb23: mov    rbx,rdi
    0x29cbb26: mov    esi,0x4d08f614
    0x29cbb2b: mov    edx,eax
    0x29cbb2d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cbb32: mov    rax,QWORD PTR [rip+0x11518df]        # 3b1d418 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, (GameCore::GossipTypes)1292432916>+0x4f4a8>
    0x29cbb39: add    rax,0x10
    0x29cbb3d: mov    QWORD PTR [rbx],rax
    0x29cbb40: pop    rbx
    0x29cbb41: ret
    */
    throw "TODO: reconstruct 0x29cbb20";
}
// XP2 pending 0x29cbb50
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_FOUND_RELIGION>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cbb50: mov    eax,0xffffffff
    0x29cbb55: ret
    */
    throw "TODO: reconstruct 0x29cbb50";
}
// XP2 pending 0x29c6490
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_FOUND_RELIGION>::GetInstanceType() {
    /* XP2 assembly
    0x29c6490: mov    eax,0x4d08f614
    0x29c6495: ret
    */
    throw "TODO: reconstruct 0x29c6490";
}
// XP2 pending 0x29c64a0
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_FOUND_RELIGION>::CreateBase() {
    /* XP2 assembly
    0x29c64a0: push   rbx
    0x29c64a1: mov    edi,0x20
    0x29c64a6: call   1e72570 <operator new(unsigned long)@plt>
    0x29c64ab: mov    rbx,rax
    0x29c64ae: mov    rdi,rbx
    0x29c64b1: call   1f23e50 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, (GameCore::GossipTypes)1292432916>::OccurrenceInstance()@plt>
    0x29c64b6: mov    rax,rbx
    0x29c64b9: pop    rbx
    0x29c64ba: ret
    */
    throw "TODO: reconstruct 0x29c64a0";
}
// XP2 pending 0x29c63f0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_FOUND_RELIGION> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_FOUND_RELIGION>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c63f0: push   rbp
    0x29c63f1: push   rbx
    0x29c63f2: push   rax
    0x29c63f3: mov    ebp,edi
    0x29c63f5: mov    edi,0x20
    0x29c63fa: call   1e72570 <operator new(unsigned long)@plt>
    0x29c63ff: mov    rbx,rax
    0x29c6402: mov    rdi,rbx
    0x29c6405: mov    esi,ebp
    0x29c6407: call   1e9aab0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, (GameCore::GossipTypes)1292432916>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c640c: mov    rax,rbx
    0x29c640f: add    rsp,0x8
    0x29c6413: pop    rbx
    0x29c6414: pop    rbp
    0x29c6415: ret
    */
    throw "TODO: reconstruct 0x29c63f0";
}
// XP2 pending 0x29be540
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_FOUND_RELIGION>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29be540: push   r15
    0x29be542: push   r14
    0x29be544: push   r13
    0x29be546: push   r12
    0x29be548: push   rbx
    0x29be549: sub    rsp,0x100
    0x29be550: mov    r14,rcx
    0x29be553: mov    r13,rdx
    0x29be556: mov    r12,rsi
    0x29be559: mov    r15,rdi
    0x29be55c: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x29be561: mov    rbx,rax
    0x29be564: mov    rdi,r13
    0x29be567: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29be56c: mov    rdi,rbx
    0x29be56f: mov    esi,eax
    0x29be571: call   1f7d6e0 <GameCore::Game::Religion::GetReligionCreatedByPlayer(GameCore::PlayerTypes) const@plt>
    0x29be576: mov    rbx,rax
    0x29be579: test   rbx,rbx
    0x29be57c: je     29be5ac
    0x29be57e: call   1f69a30 <GameCore::Definitions::GetReligionDefinitions()@plt>
    0x29be583: mov    esi,DWORD PTR [rbx]
    0x29be585: mov    rdi,rax
    0x29be588: call   1e82290 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::At(unsigned int) const@plt>
    0x29be58d: test   rax,rax
    0x29be590: je     29be5ac
    0x29be592: mov    rdi,rax
    0x29be595: call   1e83a90 <GameCore::Definition::Religion::IsRequiresCustomName() const@plt>
    0x29be59a: test   al,al
    0x29be59c: je     29be5ac
    0x29be59e: add    rbx,0x18
    0x29be5a2: mov    rdi,rbx
    0x29be5a5: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29be5aa: jmp    29be5b5
    0x29be5ac: mov    edi,DWORD PTR [r15+0x14]
    0x29be5b0: call   1e1ce80 <GameCore::Types::GetDisplayName(GameCore::ReligionTypes)@plt>
    0x29be5b5: mov    r15,rax
    0x29be5b8: lea    rsi,[rip+0x581565]        # 2f3fb24 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x4a4>
    0x29be5bf: lea    rbx,[rsp+0x80]
    0x29be5c7: mov    rdi,rbx
    0x29be5ca: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29be5cf: mov    rdi,r12
    0x29be5d2: mov    rsi,rbx
    0x29be5d5: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29be5da: lea    rdi,[rsp+0x80]
    0x29be5e2: call   1e2f960 <Localization::String::~String()@plt>
    0x29be5e7: mov    rbx,rsp
    0x29be5ea: mov    rdi,rbx
    0x29be5ed: mov    rsi,r14
    0x29be5f0: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29be5f5: mov    rdi,r12
    0x29be5f8: mov    rsi,rbx
    0x29be5fb: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29be600: mov    rdi,rsp
    0x29be603: call   1e2f960 <Localization::String::~String()@plt>
    0x29be608: mov    rdi,r12
    0x29be60b: mov    rsi,r15
    0x29be60e: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29be613: mov    al,0x1
    0x29be615: add    rsp,0x100
    0x29be61c: pop    rbx
    0x29be61d: pop    r12
    0x29be61f: pop    r13
    0x29be621: pop    r14
    0x29be623: pop    r15
    0x29be625: ret
    0x29be626: mov    rbx,rax
    0x29be629: mov    rdi,rsp
    0x29be62c: jmp    29be639
    0x29be62e: mov    rbx,rax
    0x29be631: lea    rdi,[rsp+0x80]
    0x29be639: call   1e2f960 <Localization::String::~String()@plt>
    0x29be63e: mov    rdi,rbx
    0x29be641: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29be540";
}
// XP2 pending 0x29be650
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_FOUND_RELIGION>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29be650: ret
    */
    throw "TODO: reconstruct 0x29be650";
}
// XP2 pending 0x29be730
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_FOUND_RELIGION>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29be730: push   r14
    0x29be732: push   rbx
    0x29be733: push   rax
    0x29be734: mov    r14,rsi
    0x29be737: mov    rbx,rdi
    0x29be73a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29be73f: lea    rsi,[rbx+0x14]
    0x29be743: mov    rdi,r14
    0x29be746: add    rsp,0x8
    0x29be74a: pop    rbx
    0x29be74b: pop    r14
    0x29be74d: jmp    1e12250 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::PlayerReligionData&)@plt>
    */
    throw "TODO: reconstruct 0x29be730";
}
// XP2 pending 0x29be760
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_FOUND_RELIGION>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29be760: push   r14
    0x29be762: push   rbx
    0x29be763: push   rax
    0x29be764: mov    r14,rsi
    0x29be767: mov    rbx,rdi
    0x29be76a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29be76f: lea    rsi,[rbx+0x14]
    0x29be773: mov    rdi,r14
    0x29be776: add    rsp,0x8
    0x29be77a: pop    rbx
    0x29be77b: pop    r14
    0x29be77d: jmp    1f62b90 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::PlayerReligionData const&)@plt>
    */
    throw "TODO: reconstruct 0x29be760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_INQUISITION_LAUNCHED>
// XP2 pending 0x29caa60
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_INQUISITION_LAUNCHED>::OccurrenceInstance() {
    /* XP2 assembly
    0x29caa60: push   rbx
    0x29caa61: mov    rbx,rdi
    0x29caa64: mov    esi,0x77665a11
    0x29caa69: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29caa6e: mov    rax,QWORD PTR [rip+0x1140fa3]        # 3b0ba18 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, (GameCore::GossipTypes)2003196433>+0x3e848>
    0x29caa75: add    rax,0x10
    0x29caa79: mov    QWORD PTR [rbx],rax
    0x29caa7c: pop    rbx
    0x29caa7d: ret
    */
    throw "TODO: reconstruct 0x29caa60";
}
// XP2 pending 0x29ca8f0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_INQUISITION_LAUNCHED>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29ca8f0: push   rbx
    0x29ca8f1: mov    eax,esi
    0x29ca8f3: mov    rbx,rdi
    0x29ca8f6: mov    esi,0x77665a11
    0x29ca8fb: mov    edx,eax
    0x29ca8fd: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29ca902: mov    rax,QWORD PTR [rip+0x114110f]        # 3b0ba18 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, (GameCore::GossipTypes)2003196433>+0x3e848>
    0x29ca909: add    rax,0x10
    0x29ca90d: mov    QWORD PTR [rbx],rax
    0x29ca910: pop    rbx
    0x29ca911: ret
    */
    throw "TODO: reconstruct 0x29ca8f0";
}
// XP2 pending 0x29ca920
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_INQUISITION_LAUNCHED>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29ca920: mov    eax,0xffffffff
    0x29ca925: ret
    */
    throw "TODO: reconstruct 0x29ca920";
}
// XP2 pending 0x29c5930
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_INQUISITION_LAUNCHED>::GetInstanceType() {
    /* XP2 assembly
    0x29c5930: mov    eax,0x77665a11
    0x29c5935: ret
    */
    throw "TODO: reconstruct 0x29c5930";
}
// XP2 pending 0x29c5940
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_INQUISITION_LAUNCHED>::CreateBase() {
    /* XP2 assembly
    0x29c5940: push   rbx
    0x29c5941: mov    edi,0x20
    0x29c5946: call   1e72570 <operator new(unsigned long)@plt>
    0x29c594b: mov    rbx,rax
    0x29c594e: mov    rdi,rbx
    0x29c5951: call   1e16650 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, (GameCore::GossipTypes)2003196433>::OccurrenceInstance()@plt>
    0x29c5956: mov    rax,rbx
    0x29c5959: pop    rbx
    0x29c595a: ret
    */
    throw "TODO: reconstruct 0x29c5940";
}
// XP2 pending 0x29c5860
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_INQUISITION_LAUNCHED> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_INQUISITION_LAUNCHED>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c5860: push   rbp
    0x29c5861: push   rbx
    0x29c5862: push   rax
    0x29c5863: mov    ebp,edi
    0x29c5865: mov    edi,0x20
    0x29c586a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c586f: mov    rbx,rax
    0x29c5872: mov    rdi,rbx
    0x29c5875: mov    esi,ebp
    0x29c5877: call   1ed0b30 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, (GameCore::GossipTypes)2003196433>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c587c: mov    rax,rbx
    0x29c587f: add    rsp,0x8
    0x29c5883: pop    rbx
    0x29c5884: pop    rbp
    0x29c5885: ret
    */
    throw "TODO: reconstruct 0x29c5860";
}
// XP2 pending 0x29bc460
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_INQUISITION_LAUNCHED>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bc460: push   r15
    0x29bc462: push   r14
    0x29bc464: push   r12
    0x29bc466: push   rbx
    0x29bc467: sub    rsp,0x108
    0x29bc46e: mov    r15,rcx
    0x29bc471: mov    rbx,rsi
    0x29bc474: mov    edi,DWORD PTR [rdi+0x14]
    0x29bc477: call   1e1ce80 <GameCore::Types::GetDisplayName(GameCore::ReligionTypes)@plt>
    0x29bc47c: mov    r14,rax
    0x29bc47f: lea    rsi,[rip+0x58356b]        # 2f3f9f1 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x371>
    0x29bc486: lea    r12,[rsp+0x88]
    0x29bc48e: mov    rdi,r12
    0x29bc491: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bc496: mov    rdi,rbx
    0x29bc499: mov    rsi,r12
    0x29bc49c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bc4a1: lea    rdi,[rsp+0x88]
    0x29bc4a9: call   1e2f960 <Localization::String::~String()@plt>
    0x29bc4ae: lea    r12,[rsp+0x8]
    0x29bc4b3: mov    rdi,r12
    0x29bc4b6: mov    rsi,r15
    0x29bc4b9: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bc4be: mov    rdi,rbx
    0x29bc4c1: mov    rsi,r12
    0x29bc4c4: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bc4c9: lea    rdi,[rsp+0x8]
    0x29bc4ce: call   1e2f960 <Localization::String::~String()@plt>
    0x29bc4d3: mov    rdi,rbx
    0x29bc4d6: mov    rsi,r14
    0x29bc4d9: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bc4de: mov    al,0x1
    0x29bc4e0: add    rsp,0x108
    0x29bc4e7: pop    rbx
    0x29bc4e8: pop    r12
    0x29bc4ea: pop    r14
    0x29bc4ec: pop    r15
    0x29bc4ee: ret
    0x29bc4ef: mov    rbx,rax
    0x29bc4f2: lea    rdi,[rsp+0x8]
    0x29bc4f7: jmp    29bc504
    0x29bc4f9: mov    rbx,rax
    0x29bc4fc: lea    rdi,[rsp+0x88]
    0x29bc504: call   1e2f960 <Localization::String::~String()@plt>
    0x29bc509: mov    rdi,rbx
    0x29bc50c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bc460";
}
// XP2 pending 0x29bc520
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_INQUISITION_LAUNCHED>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29bc520: ret
    */
    throw "TODO: reconstruct 0x29bc520";
}
// XP2 pending 0x29bc600
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_INQUISITION_LAUNCHED>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29bc600: push   r14
    0x29bc602: push   rbx
    0x29bc603: push   rax
    0x29bc604: mov    r14,rsi
    0x29bc607: mov    rbx,rdi
    0x29bc60a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29bc60f: lea    rsi,[rbx+0x14]
    0x29bc613: mov    rdi,r14
    0x29bc616: add    rsp,0x8
    0x29bc61a: pop    rbx
    0x29bc61b: pop    r14
    0x29bc61d: jmp    1e12250 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::PlayerReligionData&)@plt>
    */
    throw "TODO: reconstruct 0x29bc600";
}
// XP2 pending 0x29bc630
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_INQUISITION_LAUNCHED>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29bc630: push   r14
    0x29bc632: push   rbx
    0x29bc633: push   rax
    0x29bc634: mov    r14,rsi
    0x29bc637: mov    rbx,rdi
    0x29bc63a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bc63f: lea    rsi,[rbx+0x14]
    0x29bc643: mov    rdi,r14
    0x29bc646: add    rsp,0x8
    0x29bc64a: pop    rbx
    0x29bc64b: pop    r14
    0x29bc64d: jmp    1f62b90 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::PlayerReligionData const&)@plt>
    */
    throw "TODO: reconstruct 0x29bc630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_NEW_RELIGIOUS_MAJORITY>
// XP2 pending 0x29cb030
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_NEW_RELIGIOUS_MAJORITY>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cb030: push   rbx
    0x29cb031: mov    rbx,rdi
    0x29cb034: mov    esi,0xdedc6954
    0x29cb039: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cb03e: mov    rax,QWORD PTR [rip+0x114168b]        # 3b0c6d0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, (GameCore::GossipTypes)3738986836>+0x3f068>
    0x29cb045: add    rax,0x10
    0x29cb049: mov    QWORD PTR [rbx],rax
    0x29cb04c: pop    rbx
    0x29cb04d: ret
    */
    throw "TODO: reconstruct 0x29cb030";
}
// XP2 pending 0x29caec0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_NEW_RELIGIOUS_MAJORITY>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29caec0: push   rbx
    0x29caec1: mov    eax,esi
    0x29caec3: mov    rbx,rdi
    0x29caec6: mov    esi,0xdedc6954
    0x29caecb: mov    edx,eax
    0x29caecd: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29caed2: mov    rax,QWORD PTR [rip+0x11417f7]        # 3b0c6d0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, (GameCore::GossipTypes)3738986836>+0x3f068>
    0x29caed9: add    rax,0x10
    0x29caedd: mov    QWORD PTR [rbx],rax
    0x29caee0: pop    rbx
    0x29caee1: ret
    */
    throw "TODO: reconstruct 0x29caec0";
}
// XP2 pending 0x29caef0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_NEW_RELIGIOUS_MAJORITY>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29caef0: mov    eax,0xffffffff
    0x29caef5: ret
    */
    throw "TODO: reconstruct 0x29caef0";
}
// XP2 pending 0x29c5d30
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_NEW_RELIGIOUS_MAJORITY>::GetInstanceType() {
    /* XP2 assembly
    0x29c5d30: mov    eax,0xdedc6954
    0x29c5d35: ret
    */
    throw "TODO: reconstruct 0x29c5d30";
}
// XP2 pending 0x29c5d40
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_NEW_RELIGIOUS_MAJORITY>::CreateBase() {
    /* XP2 assembly
    0x29c5d40: push   rbx
    0x29c5d41: mov    edi,0x20
    0x29c5d46: call   1e72570 <operator new(unsigned long)@plt>
    0x29c5d4b: mov    rbx,rax
    0x29c5d4e: mov    rdi,rbx
    0x29c5d51: call   1e707a0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, (GameCore::GossipTypes)3738986836>::OccurrenceInstance()@plt>
    0x29c5d56: mov    rax,rbx
    0x29c5d59: pop    rbx
    0x29c5d5a: ret
    */
    throw "TODO: reconstruct 0x29c5d40";
}
// XP2 pending 0x29c5c60
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_NEW_RELIGIOUS_MAJORITY> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_NEW_RELIGIOUS_MAJORITY>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c5c60: push   rbp
    0x29c5c61: push   rbx
    0x29c5c62: push   rax
    0x29c5c63: mov    ebp,edi
    0x29c5c65: mov    edi,0x20
    0x29c5c6a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c5c6f: mov    rbx,rax
    0x29c5c72: mov    rdi,rbx
    0x29c5c75: mov    esi,ebp
    0x29c5c77: call   1ebf320 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, (GameCore::GossipTypes)3738986836>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c5c7c: mov    rax,rbx
    0x29c5c7f: add    rsp,0x8
    0x29c5c83: pop    rbx
    0x29c5c84: pop    rbp
    0x29c5c85: ret
    */
    throw "TODO: reconstruct 0x29c5c60";
}
// XP2 pending 0x29bd050
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_NEW_RELIGIOUS_MAJORITY>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bd050: push   r15
    0x29bd052: push   r14
    0x29bd054: push   rbx
    0x29bd055: sub    rsp,0x110
    0x29bd05c: mov    r14,rcx
    0x29bd05f: mov    r15,rsi
    0x29bd062: mov    rbx,rdi
    0x29bd065: cmp    DWORD PTR [rbx+0x14],0xffffffff
    0x29bd069: je     29bd11e
    0x29bd06f: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x29bd074: test   rax,rax
    0x29bd077: je     29bd11e
    0x29bd07d: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x29bd082: mov    esi,DWORD PTR [rbx+0x14]
    0x29bd085: mov    rdi,rax
    0x29bd088: call   1ecdcb0 <GameCore::Game::Religion::GetReligion(GameCore::ReligionTypes) const@plt>
    0x29bd08d: test   rax,rax
    0x29bd090: je     29bd11e
    0x29bd096: lea    rdi,[rsp+0x8]
    0x29bd09b: mov    rsi,rax
    0x29bd09e: call   1f4d730 <GameCore::Game::ReligionData::GetName() const@plt>
    0x29bd0a3: lea    rsi,[rip+0x5829c3]        # 2f3fa6d <typeinfo name for GameCore::Game::Gossip::Occurrence+0x3ed>
    0x29bd0aa: lea    rdi,[rsp+0x90]
    0x29bd0b2: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bd0b7: lea    rsi,[rsp+0x90]
    0x29bd0bf: mov    rdi,r15
    0x29bd0c2: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bd0c7: lea    rdi,[rsp+0x90]
    0x29bd0cf: call   1e2f960 <Localization::String::~String()@plt>
    0x29bd0d4: lea    rdi,[rsp+0x10]
    0x29bd0d9: mov    rsi,r14
    0x29bd0dc: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bd0e1: lea    rsi,[rsp+0x10]
    0x29bd0e6: mov    rdi,r15
    0x29bd0e9: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bd0ee: mov    rbx,rax
    0x29bd0f1: lea    rdi,[rsp+0x8]
    0x29bd0f6: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29bd0fb: mov    rdi,rbx
    0x29bd0fe: mov    rsi,rax
    0x29bd101: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bd106: lea    rdi,[rsp+0x10]
    0x29bd10b: call   1e2f960 <Localization::String::~String()@plt>
    0x29bd110: lea    rdi,[rsp+0x8]
    0x29bd115: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29bd11a: mov    al,0x1
    0x29bd11c: jmp    29bd120
    0x29bd11e: xor    eax,eax
    0x29bd120: add    rsp,0x110
    0x29bd127: pop    rbx
    0x29bd128: pop    r14
    0x29bd12a: pop    r15
    0x29bd12c: ret
    0x29bd12d: mov    rbx,rax
    0x29bd130: jmp    29bd151
    0x29bd132: mov    rbx,rax
    0x29bd135: lea    rdi,[rsp+0x90]
    0x29bd13d: jmp    29bd14c
    0x29bd13f: mov    rbx,rax
    0x29bd142: jmp    29bd151
    0x29bd144: mov    rbx,rax
    0x29bd147: lea    rdi,[rsp+0x10]
    0x29bd14c: call   1e2f960 <Localization::String::~String()@plt>
    0x29bd151: lea    rdi,[rsp+0x8]
    0x29bd156: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29bd15b: mov    rdi,rbx
    0x29bd15e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bd050";
}
// XP2 pending 0x29bd170
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_NEW_RELIGIOUS_MAJORITY>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29bd170: ret
    */
    throw "TODO: reconstruct 0x29bd170";
}
// XP2 pending 0x29bd250
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_NEW_RELIGIOUS_MAJORITY>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29bd250: push   r14
    0x29bd252: push   rbx
    0x29bd253: push   rax
    0x29bd254: mov    r14,rsi
    0x29bd257: mov    rbx,rdi
    0x29bd25a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29bd25f: lea    rsi,[rbx+0x14]
    0x29bd263: mov    rdi,r14
    0x29bd266: add    rsp,0x8
    0x29bd26a: pop    rbx
    0x29bd26b: pop    r14
    0x29bd26d: jmp    1e12250 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::PlayerReligionData&)@plt>
    */
    throw "TODO: reconstruct 0x29bd250";
}
// XP2 pending 0x29bd280
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerReligionData, GameCore::GOSSIP_NEW_RELIGIOUS_MAJORITY>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29bd280: push   r14
    0x29bd282: push   rbx
    0x29bd283: push   rax
    0x29bd284: mov    r14,rsi
    0x29bd287: mov    rbx,rdi
    0x29bd28a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bd28f: lea    rsi,[rbx+0x14]
    0x29bd293: mov    rdi,r14
    0x29bd296: add    rsp,0x8
    0x29bd29a: pop    rbx
    0x29bd29b: pop    r14
    0x29bd29d: jmp    1f62b90 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::PlayerReligionData const&)@plt>
    */
    throw "TODO: reconstruct 0x29bd280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerTechData, GameCore::GOSSIP_RESEARCH_TECH>
// XP2 pending 0x29cbe00
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerTechData, GameCore::GOSSIP_RESEARCH_TECH>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cbe00: push   rbx
    0x29cbe01: mov    rbx,rdi
    0x29cbe04: mov    esi,0x7ad246da
    0x29cbe09: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cbe0e: mov    rax,QWORD PTR [rip+0x113aaf3]        # 3b06908 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerTechData, (GameCore::GossipTypes)2060601050>+0x38850>
    0x29cbe15: add    rax,0x10
    0x29cbe19: mov    QWORD PTR [rbx],rax
    0x29cbe1c: pop    rbx
    0x29cbe1d: ret
    */
    throw "TODO: reconstruct 0x29cbe00";
}
// XP2 pending 0x29cbc90
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerTechData, GameCore::GOSSIP_RESEARCH_TECH>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cbc90: push   rbx
    0x29cbc91: mov    eax,esi
    0x29cbc93: mov    rbx,rdi
    0x29cbc96: mov    esi,0x7ad246da
    0x29cbc9b: mov    edx,eax
    0x29cbc9d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cbca2: mov    rax,QWORD PTR [rip+0x113ac5f]        # 3b06908 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerTechData, (GameCore::GossipTypes)2060601050>+0x38850>
    0x29cbca9: add    rax,0x10
    0x29cbcad: mov    QWORD PTR [rbx],rax
    0x29cbcb0: pop    rbx
    0x29cbcb1: ret
    */
    throw "TODO: reconstruct 0x29cbc90";
}
// XP2 pending 0x29cbcc0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerTechData, GameCore::GOSSIP_RESEARCH_TECH>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cbcc0: mov    eax,0xffffffff
    0x29cbcc5: ret
    */
    throw "TODO: reconstruct 0x29cbcc0";
}
// XP2 pending 0x29c6660
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerTechData, GameCore::GOSSIP_RESEARCH_TECH>::GetInstanceType() {
    /* XP2 assembly
    0x29c6660: mov    eax,0x7ad246da
    0x29c6665: ret
    */
    throw "TODO: reconstruct 0x29c6660";
}
// XP2 pending 0x29c6670
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerTechData, GameCore::GOSSIP_RESEARCH_TECH>::CreateBase() {
    /* XP2 assembly
    0x29c6670: push   rbx
    0x29c6671: mov    edi,0x20
    0x29c6676: call   1e72570 <operator new(unsigned long)@plt>
    0x29c667b: mov    rbx,rax
    0x29c667e: mov    rdi,rbx
    0x29c6681: call   1f91320 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerTechData, (GameCore::GossipTypes)2060601050>::OccurrenceInstance()@plt>
    0x29c6686: mov    rax,rbx
    0x29c6689: pop    rbx
    0x29c668a: ret
    */
    throw "TODO: reconstruct 0x29c6670";
}
// XP2 pending 0x29c6590
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerTechData, GameCore::GOSSIP_RESEARCH_TECH> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerTechData, GameCore::GOSSIP_RESEARCH_TECH>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c6590: push   rbp
    0x29c6591: push   rbx
    0x29c6592: push   rax
    0x29c6593: mov    ebp,edi
    0x29c6595: mov    edi,0x20
    0x29c659a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c659f: mov    rbx,rax
    0x29c65a2: mov    rdi,rbx
    0x29c65a5: mov    esi,ebp
    0x29c65a7: call   1e1a8d0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerTechData, (GameCore::GossipTypes)2060601050>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c65ac: mov    rax,rbx
    0x29c65af: add    rsp,0x8
    0x29c65b3: pop    rbx
    0x29c65b4: pop    rbp
    0x29c65b5: ret
    */
    throw "TODO: reconstruct 0x29c6590";
}
// XP2 pending 0x29beb90
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerTechData, GameCore::GOSSIP_RESEARCH_TECH>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29beb90: push   r15
    0x29beb92: push   r14
    0x29beb94: push   r12
    0x29beb96: push   rbx
    0x29beb97: sub    rsp,0x108
    0x29beb9e: mov    r15,rcx
    0x29beba1: mov    rbx,rsi
    0x29beba4: mov    edi,DWORD PTR [rdi+0x14]
    0x29beba7: call   1ecfdd0 <GameCore::Types::GetDisplayName(GameCore::TechTypes)@plt>
    0x29bebac: mov    r14,rax
    0x29bebaf: lea    rsi,[rip+0x580fa6]        # 2f3fb5c <typeinfo name for GameCore::Game::Gossip::Occurrence+0x4dc>
    0x29bebb6: lea    r12,[rsp+0x88]
    0x29bebbe: mov    rdi,r12
    0x29bebc1: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bebc6: mov    rdi,rbx
    0x29bebc9: mov    rsi,r12
    0x29bebcc: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bebd1: lea    rdi,[rsp+0x88]
    0x29bebd9: call   1e2f960 <Localization::String::~String()@plt>
    0x29bebde: lea    r12,[rsp+0x8]
    0x29bebe3: mov    rdi,r12
    0x29bebe6: mov    rsi,r15
    0x29bebe9: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bebee: mov    rdi,rbx
    0x29bebf1: mov    rsi,r12
    0x29bebf4: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bebf9: lea    rdi,[rsp+0x8]
    0x29bebfe: call   1e2f960 <Localization::String::~String()@plt>
    0x29bec03: mov    rdi,rbx
    0x29bec06: mov    rsi,r14
    0x29bec09: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bec0e: mov    al,0x1
    0x29bec10: add    rsp,0x108
    0x29bec17: pop    rbx
    0x29bec18: pop    r12
    0x29bec1a: pop    r14
    0x29bec1c: pop    r15
    0x29bec1e: ret
    0x29bec1f: mov    rbx,rax
    0x29bec22: lea    rdi,[rsp+0x8]
    0x29bec27: jmp    29bec34
    0x29bec29: mov    rbx,rax
    0x29bec2c: lea    rdi,[rsp+0x88]
    0x29bec34: call   1e2f960 <Localization::String::~String()@plt>
    0x29bec39: mov    rdi,rbx
    0x29bec3c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29beb90";
}
// XP2 pending 0x29bec50
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerTechData, GameCore::GOSSIP_RESEARCH_TECH>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29bec50: ret
    */
    throw "TODO: reconstruct 0x29bec50";
}
// XP2 pending 0x29bed30
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerTechData, GameCore::GOSSIP_RESEARCH_TECH>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29bed30: push   r14
    0x29bed32: push   rbx
    0x29bed33: push   rax
    0x29bed34: mov    r14,rsi
    0x29bed37: mov    rbx,rdi
    0x29bed3a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29bed3f: lea    rsi,[rbx+0x14]
    0x29bed43: mov    rdi,r14
    0x29bed46: add    rsp,0x8
    0x29bed4a: pop    rbx
    0x29bed4b: pop    r14
    0x29bed4d: jmp    1e7d9b0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::PlayerTechData&)@plt>
    */
    throw "TODO: reconstruct 0x29bed30";
}
// XP2 pending 0x29bed60
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlayerTechData, GameCore::GOSSIP_RESEARCH_TECH>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29bed60: push   r14
    0x29bed62: push   rbx
    0x29bed63: push   rax
    0x29bed64: mov    r14,rsi
    0x29bed67: mov    rbx,rdi
    0x29bed6a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bed6f: lea    rsi,[rbx+0x14]
    0x29bed73: mov    rdi,r14
    0x29bed76: add    rsp,0x8
    0x29bed7a: pop    rbx
    0x29bed7b: pop    r14
    0x29bed7d: jmp    1e0e7c0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::PlayerTechData const&)@plt>
    */
    throw "TODO: reconstruct 0x29bed60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_BEACH_RESORT_CREATED>
// XP2 pending 0x29c8ad0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_BEACH_RESORT_CREATED>::OccurrenceInstance() {
    /* XP2 assembly
    0x29c8ad0: push   rbx
    0x29c8ad1: mov    rbx,rdi
    0x29c8ad4: mov    esi,0x33002672
    0x29c8ad9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29c8ade: mov    rax,QWORD PTR [rip+0x1140223]        # 3b08d08 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, (GameCore::GossipTypes)855647858>+0x3d4e0>
    0x29c8ae5: add    rax,0x10
    0x29c8ae9: mov    QWORD PTR [rbx],rax
    0x29c8aec: add    rbx,0x14
    0x29c8af0: mov    rdi,rbx
    0x29c8af3: pop    rbx
    0x29c8af4: jmp    1e16440 <GameCore::Game::Gossip::PlotData::PlotData()@plt>
    */
    throw "TODO: reconstruct 0x29c8ad0";
}
// XP2 pending 0x29c8950
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_BEACH_RESORT_CREATED>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c8950: push   rbx
    0x29c8951: mov    eax,esi
    0x29c8953: mov    rbx,rdi
    0x29c8956: mov    esi,0x33002672
    0x29c895b: mov    edx,eax
    0x29c895d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29c8962: mov    rax,QWORD PTR [rip+0x114039f]        # 3b08d08 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, (GameCore::GossipTypes)855647858>+0x3d4e0>
    0x29c8969: add    rax,0x10
    0x29c896d: mov    QWORD PTR [rbx],rax
    0x29c8970: add    rbx,0x14
    0x29c8974: mov    rdi,rbx
    0x29c8977: pop    rbx
    0x29c8978: jmp    1e16440 <GameCore::Game::Gossip::PlotData::PlotData()@plt>
    */
    throw "TODO: reconstruct 0x29c8950";
}
// XP2 pending 0x29c8990
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_BEACH_RESORT_CREATED>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29c8990: mov    eax,0xffffffff
    0x29c8995: ret
    */
    throw "TODO: reconstruct 0x29c8990";
}
// XP2 pending 0x29c4370
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_BEACH_RESORT_CREATED>::GetInstanceType() {
    /* XP2 assembly
    0x29c4370: mov    eax,0x33002672
    0x29c4375: ret
    */
    throw "TODO: reconstruct 0x29c4370";
}
// XP2 pending 0x29c4380
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_BEACH_RESORT_CREATED>::CreateBase() {
    /* XP2 assembly
    0x29c4380: push   r14
    0x29c4382: push   rbx
    0x29c4383: push   rax
    0x29c4384: mov    edi,0x20
    0x29c4389: call   1e72570 <operator new(unsigned long)@plt>
    0x29c438e: mov    rbx,rax
    0x29c4391: mov    rdi,rbx
    0x29c4394: call   1e7ae20 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, (GameCore::GossipTypes)855647858>::OccurrenceInstance()@plt>
    0x29c4399: mov    rax,rbx
    0x29c439c: add    rsp,0x8
    0x29c43a0: pop    rbx
    0x29c43a1: pop    r14
    0x29c43a3: ret
    0x29c43a4: mov    r14,rax
    0x29c43a7: mov    rdi,rbx
    0x29c43aa: call   1e79f60 <operator delete(void*)@plt>
    0x29c43af: mov    rdi,r14
    0x29c43b2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c4380";
}
// XP2 pending 0x29c4290
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_BEACH_RESORT_CREATED> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_BEACH_RESORT_CREATED>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c4290: push   rbp
    0x29c4291: push   rbx
    0x29c4292: push   rax
    0x29c4293: mov    ebp,edi
    0x29c4295: mov    edi,0x20
    0x29c429a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c429f: mov    rbx,rax
    0x29c42a2: mov    rdi,rbx
    0x29c42a5: mov    esi,ebp
    0x29c42a7: call   1eadbc0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, (GameCore::GossipTypes)855647858>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c42ac: mov    rax,rbx
    0x29c42af: add    rsp,0x8
    0x29c42b3: pop    rbx
    0x29c42b4: pop    rbp
    0x29c42b5: ret
    0x29c42b6: mov    rbp,rax
    0x29c42b9: mov    rdi,rbx
    0x29c42bc: call   1e79f60 <operator delete(void*)@plt>
    0x29c42c1: mov    rdi,rbp
    0x29c42c4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c4290";
}
// XP2 pending 0x29b8390
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_BEACH_RESORT_CREATED>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29b8390: push   r15
    0x29b8392: push   r14
    0x29b8394: push   r13
    0x29b8396: push   r12
    0x29b8398: push   rbx
    0x29b8399: sub    rsp,0x110
    0x29b83a0: mov    r14,rcx
    0x29b83a3: mov    r12,rsi
    0x29b83a6: mov    rbx,rdi
    0x29b83a9: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x29b83ae: mov    rcx,QWORD PTR [rax]
    0x29b83b1: add    rbx,0x14
    0x29b83b5: mov    rdi,rax
    0x29b83b8: mov    rsi,rbx
    0x29b83bb: call   QWORD PTR [rcx+0x78]
    0x29b83be: lea    r15,[rip+0x558b97]        # 2f10f5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3ec>
    0x29b83c5: test   rax,rax
    0x29b83c8: je     29b840b
    0x29b83ca: mov    rdi,rbx
    0x29b83cd: call   1ea8e80 <GameCore::City::CManager::GetAttributes(GameCore::PlotCoord const&)@plt>
    0x29b83d2: lea    r13,[rsp+0x10]
    0x29b83d7: mov    rdi,r13
    0x29b83da: mov    rsi,rax
    0x29b83dd: call   1f92670 <GameCore::Map::Plot::CityAttributes::CityAttributes(GameCore::Map::Plot::CityAttributes const&)@plt>
    0x29b83e2: lea    rbx,[rsp+0x8]
    0x29b83e7: mov    rdi,rbx
    0x29b83ea: mov    rsi,r13
    0x29b83ed: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x29b83f2: mov    rdi,rbx
    0x29b83f5: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x29b83fa: test   rax,rax
    0x29b83fd: je     29b840b
    0x29b83ff: mov    rcx,QWORD PTR [rax]
    0x29b8402: mov    rdi,rax
    0x29b8405: call   QWORD PTR [rcx+0x30]
    0x29b8408: mov    r15,rax
    0x29b840b: lea    rsi,[rip+0x58736f]        # 2f3f781 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x101>
    0x29b8412: lea    rbx,[rsp+0x10]
    0x29b8417: mov    rdi,rbx
    0x29b841a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29b841f: mov    rdi,r12
    0x29b8422: mov    rsi,rbx
    0x29b8425: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29b842a: lea    rdi,[rsp+0x10]
    0x29b842f: call   1e2f960 <Localization::String::~String()@plt>
    0x29b8434: lea    rbx,[rsp+0x90]
    0x29b843c: mov    rdi,rbx
    0x29b843f: mov    rsi,r14
    0x29b8442: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29b8447: mov    rdi,r12
    0x29b844a: mov    rsi,rbx
    0x29b844d: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29b8452: lea    rdi,[rsp+0x90]
    0x29b845a: call   1e2f960 <Localization::String::~String()@plt>
    0x29b845f: mov    rdi,r12
    0x29b8462: mov    rsi,r15
    0x29b8465: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b846a: mov    al,0x1
    0x29b846c: add    rsp,0x110
    0x29b8473: pop    rbx
    0x29b8474: pop    r12
    0x29b8476: pop    r13
    0x29b8478: pop    r14
    0x29b847a: pop    r15
    0x29b847c: ret
    0x29b847d: mov    rbx,rax
    0x29b8480: lea    rdi,[rsp+0x90]
    0x29b8488: jmp    29b8492
    0x29b848a: mov    rbx,rax
    0x29b848d: lea    rdi,[rsp+0x10]
    0x29b8492: call   1e2f960 <Localization::String::~String()@plt>
    0x29b8497: mov    rdi,rbx
    0x29b849a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29b8390";
}
// XP2 pending 0x29b84a0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_BEACH_RESORT_CREATED>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29b84a0: ret
    */
    throw "TODO: reconstruct 0x29b84a0";
}
// XP2 pending 0x29b8580
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_BEACH_RESORT_CREATED>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29b8580: push   r14
    0x29b8582: push   rbx
    0x29b8583: push   rax
    0x29b8584: mov    r14,rsi
    0x29b8587: mov    rbx,rdi
    0x29b858a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29b858f: lea    rsi,[rbx+0x14]
    0x29b8593: mov    rdi,r14
    0x29b8596: add    rsp,0x8
    0x29b859a: pop    rbx
    0x29b859b: pop    r14
    0x29b859d: jmp    1e14c40 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::PlotData&)@plt>
    */
    throw "TODO: reconstruct 0x29b8580";
}
// XP2 pending 0x29b85b0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_BEACH_RESORT_CREATED>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29b85b0: push   r14
    0x29b85b2: push   rbx
    0x29b85b3: push   rax
    0x29b85b4: mov    r14,rsi
    0x29b85b7: mov    rbx,rdi
    0x29b85ba: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29b85bf: lea    rsi,[rbx+0x14]
    0x29b85c3: mov    rdi,r14
    0x29b85c6: add    rsp,0x8
    0x29b85ca: pop    rbx
    0x29b85cb: pop    r14
    0x29b85cd: jmp    1f5e630 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::PlotData const&)@plt>
    */
    throw "TODO: reconstruct 0x29b85b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_NATIONAL_PARK_CREATED>
// XP2 pending 0x29cac10
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_NATIONAL_PARK_CREATED>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cac10: push   rbx
    0x29cac11: mov    rbx,rdi
    0x29cac14: mov    esi,0x5770abf6
    0x29cac19: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cac1e: mov    rax,QWORD PTR [rip+0x11472d3]        # 3b11ef8 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, (GameCore::GossipTypes)1467001846>+0x44bd8>
    0x29cac25: add    rax,0x10
    0x29cac29: mov    QWORD PTR [rbx],rax
    0x29cac2c: add    rbx,0x14
    0x29cac30: mov    rdi,rbx
    0x29cac33: pop    rbx
    0x29cac34: jmp    1e16440 <GameCore::Game::Gossip::PlotData::PlotData()@plt>
    */
    throw "TODO: reconstruct 0x29cac10";
}
// XP2 pending 0x29caa80
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_NATIONAL_PARK_CREATED>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29caa80: push   rbx
    0x29caa81: mov    eax,esi
    0x29caa83: mov    rbx,rdi
    0x29caa86: mov    esi,0x5770abf6
    0x29caa8b: mov    edx,eax
    0x29caa8d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29caa92: mov    rax,QWORD PTR [rip+0x114745f]        # 3b11ef8 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, (GameCore::GossipTypes)1467001846>+0x44bd8>
    0x29caa99: add    rax,0x10
    0x29caa9d: mov    QWORD PTR [rbx],rax
    0x29caaa0: add    rbx,0x14
    0x29caaa4: mov    rdi,rbx
    0x29caaa7: pop    rbx
    0x29caaa8: jmp    1e16440 <GameCore::Game::Gossip::PlotData::PlotData()@plt>
    */
    throw "TODO: reconstruct 0x29caa80";
}
// XP2 pending 0x29caab0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_NATIONAL_PARK_CREATED>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29caab0: mov    eax,0xffffffff
    0x29caab5: ret
    */
    throw "TODO: reconstruct 0x29caab0";
}
// XP2 pending 0x29c5a40
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_NATIONAL_PARK_CREATED>::GetInstanceType() {
    /* XP2 assembly
    0x29c5a40: mov    eax,0x5770abf6
    0x29c5a45: ret
    */
    throw "TODO: reconstruct 0x29c5a40";
}
// XP2 pending 0x29c5a50
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_NATIONAL_PARK_CREATED>::CreateBase() {
    /* XP2 assembly
    0x29c5a50: push   r14
    0x29c5a52: push   rbx
    0x29c5a53: push   rax
    0x29c5a54: mov    edi,0x20
    0x29c5a59: call   1e72570 <operator new(unsigned long)@plt>
    0x29c5a5e: mov    rbx,rax
    0x29c5a61: mov    rdi,rbx
    0x29c5a64: call   1f1e680 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, (GameCore::GossipTypes)1467001846>::OccurrenceInstance()@plt>
    0x29c5a69: mov    rax,rbx
    0x29c5a6c: add    rsp,0x8
    0x29c5a70: pop    rbx
    0x29c5a71: pop    r14
    0x29c5a73: ret
    0x29c5a74: mov    r14,rax
    0x29c5a77: mov    rdi,rbx
    0x29c5a7a: call   1e79f60 <operator delete(void*)@plt>
    0x29c5a7f: mov    rdi,r14
    0x29c5a82: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c5a50";
}
// XP2 pending 0x29c5960
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_NATIONAL_PARK_CREATED> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_NATIONAL_PARK_CREATED>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c5960: push   rbp
    0x29c5961: push   rbx
    0x29c5962: push   rax
    0x29c5963: mov    ebp,edi
    0x29c5965: mov    edi,0x20
    0x29c596a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c596f: mov    rbx,rax
    0x29c5972: mov    rdi,rbx
    0x29c5975: mov    esi,ebp
    0x29c5977: call   1edaca0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, (GameCore::GossipTypes)1467001846>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c597c: mov    rax,rbx
    0x29c597f: add    rsp,0x8
    0x29c5983: pop    rbx
    0x29c5984: pop    rbp
    0x29c5985: ret
    0x29c5986: mov    rbp,rax
    0x29c5989: mov    rdi,rbx
    0x29c598c: call   1e79f60 <operator delete(void*)@plt>
    0x29c5991: mov    rdi,rbp
    0x29c5994: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c5960";
}
// XP2 pending 0x29bc710
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_NATIONAL_PARK_CREATED>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bc710: push   r15
    0x29bc712: push   r14
    0x29bc714: push   r12
    0x29bc716: push   rbx
    0x29bc717: sub    rsp,0x208
    0x29bc71e: mov    r14,rcx
    0x29bc721: mov    r15,rsi
    0x29bc724: mov    rbx,rdi
    0x29bc727: call   1f04e80 <GameCore::Game::NationalParks::Get()@plt>
    0x29bc72c: mov    r12,rax
    0x29bc72f: lea    rsi,[rbx+0x14]
    0x29bc733: mov    rbx,rsp
    0x29bc736: mov    rdi,rbx
    0x29bc739: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x29bc73e: lea    rdi,[rsp+0x188]
    0x29bc746: mov    rsi,r12
    0x29bc749: mov    rdx,rbx
    0x29bc74c: call   1ea1b60 <GameCore::Game::NationalParks::GetNationalParkName(GameCore::PlotCoord) const@plt>
    0x29bc751: lea    rsi,[rip+0x5832b9]        # 2f3fa11 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x391>
    0x29bc758: lea    rdi,[rsp+0x108]
    0x29bc760: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bc765: lea    rsi,[rsp+0x108]
    0x29bc76d: mov    rdi,r15
    0x29bc770: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bc775: lea    rdi,[rsp+0x108]
    0x29bc77d: call   1e2f960 <Localization::String::~String()@plt>
    0x29bc782: lea    rdi,[rsp+0x88]
    0x29bc78a: mov    rsi,r14
    0x29bc78d: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bc792: lea    rsi,[rsp+0x88]
    0x29bc79a: mov    rdi,r15
    0x29bc79d: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bc7a2: lea    rdi,[rsp+0x88]
    0x29bc7aa: call   1e2f960 <Localization::String::~String()@plt>
    0x29bc7af: lea    rdi,[rsp+0x8]
    0x29bc7b4: lea    rsi,[rsp+0x188]
    0x29bc7bc: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bc7c1: lea    rsi,[rsp+0x8]
    0x29bc7c6: mov    rdi,r15
    0x29bc7c9: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bc7ce: lea    rdi,[rsp+0x8]
    0x29bc7d3: call   1e2f960 <Localization::String::~String()@plt>
    0x29bc7d8: lea    rdi,[rsp+0x188]
    0x29bc7e0: call   1e2f960 <Localization::String::~String()@plt>
    0x29bc7e5: mov    al,0x1
    0x29bc7e7: add    rsp,0x208
    0x29bc7ee: pop    rbx
    0x29bc7ef: pop    r12
    0x29bc7f1: pop    r14
    0x29bc7f3: pop    r15
    0x29bc7f5: ret
    0x29bc7f6: mov    rbx,rax
    0x29bc7f9: lea    rdi,[rsp+0x8]
    0x29bc7fe: jmp    29bc818
    0x29bc800: mov    rbx,rax
    0x29bc803: lea    rdi,[rsp+0x88]
    0x29bc80b: jmp    29bc818
    0x29bc80d: mov    rbx,rax
    0x29bc810: lea    rdi,[rsp+0x108]
    0x29bc818: call   1e2f960 <Localization::String::~String()@plt>
    0x29bc81d: jmp    29bc824
    0x29bc81f: jmp    29bc821
    0x29bc821: mov    rbx,rax
    0x29bc824: lea    rdi,[rsp+0x188]
    0x29bc82c: call   1e2f960 <Localization::String::~String()@plt>
    0x29bc831: mov    rdi,rbx
    0x29bc834: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bc710";
}
// XP2 pending 0x29bc840
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_NATIONAL_PARK_CREATED>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29bc840: ret
    */
    throw "TODO: reconstruct 0x29bc840";
}
// XP2 pending 0x29bc920
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_NATIONAL_PARK_CREATED>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29bc920: push   r14
    0x29bc922: push   rbx
    0x29bc923: push   rax
    0x29bc924: mov    r14,rsi
    0x29bc927: mov    rbx,rdi
    0x29bc92a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29bc92f: lea    rsi,[rbx+0x14]
    0x29bc933: mov    rdi,r14
    0x29bc936: add    rsp,0x8
    0x29bc93a: pop    rbx
    0x29bc93b: pop    r14
    0x29bc93d: jmp    1e14c40 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::PlotData&)@plt>
    */
    throw "TODO: reconstruct 0x29bc920";
}
// XP2 pending 0x29bc950
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PlotData, GameCore::GOSSIP_NATIONAL_PARK_CREATED>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29bc950: push   r14
    0x29bc952: push   rbx
    0x29bc953: push   rax
    0x29bc954: mov    r14,rsi
    0x29bc957: mov    rbx,rdi
    0x29bc95a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bc95f: lea    rsi,[rbx+0x14]
    0x29bc963: mov    rdi,r14
    0x29bc966: add    rsp,0x8
    0x29bc96a: pop    rbx
    0x29bc96b: pop    r14
    0x29bc96d: jmp    1f5e630 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::PlotData const&)@plt>
    */
    throw "TODO: reconstruct 0x29bc950";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PolicyData, GameCore::GOSSIP_POLICY_ENACTED>
// XP2 pending 0x29cb4f0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PolicyData, GameCore::GOSSIP_POLICY_ENACTED>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cb4f0: push   rbx
    0x29cb4f1: mov    rbx,rdi
    0x29cb4f4: mov    esi,0x9d2f7828
    0x29cb4f9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cb4fe: mov    rax,QWORD PTR [rip+0x113e603]        # 3b09b08 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PolicyData, (GameCore::GossipTypes)2637133864>+0x3c0b8>
    0x29cb505: add    rax,0x10
    0x29cb509: mov    QWORD PTR [rbx],rax
    0x29cb50c: pop    rbx
    0x29cb50d: ret
    */
    throw "TODO: reconstruct 0x29cb4f0";
}
// XP2 pending 0x29cb380
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PolicyData, GameCore::GOSSIP_POLICY_ENACTED>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cb380: push   rbx
    0x29cb381: mov    eax,esi
    0x29cb383: mov    rbx,rdi
    0x29cb386: mov    esi,0x9d2f7828
    0x29cb38b: mov    edx,eax
    0x29cb38d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cb392: mov    rax,QWORD PTR [rip+0x113e76f]        # 3b09b08 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PolicyData, (GameCore::GossipTypes)2637133864>+0x3c0b8>
    0x29cb399: add    rax,0x10
    0x29cb39d: mov    QWORD PTR [rbx],rax
    0x29cb3a0: pop    rbx
    0x29cb3a1: ret
    */
    throw "TODO: reconstruct 0x29cb380";
}
// XP2 pending 0x29cb3b0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PolicyData, GameCore::GOSSIP_POLICY_ENACTED>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cb3b0: mov    eax,0xffffffff
    0x29cb3b5: ret
    */
    throw "TODO: reconstruct 0x29cb3b0";
}
// XP2 pending 0x29c6040
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PolicyData, GameCore::GOSSIP_POLICY_ENACTED>::GetInstanceType() {
    /* XP2 assembly
    0x29c6040: mov    eax,0x9d2f7828
    0x29c6045: ret
    */
    throw "TODO: reconstruct 0x29c6040";
}
// XP2 pending 0x29c6050
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PolicyData, GameCore::GOSSIP_POLICY_ENACTED>::CreateBase() {
    /* XP2 assembly
    0x29c6050: push   rbx
    0x29c6051: mov    edi,0x20
    0x29c6056: call   1e72570 <operator new(unsigned long)@plt>
    0x29c605b: mov    rbx,rax
    0x29c605e: mov    rdi,rbx
    0x29c6061: call   1fb6370 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PolicyData, (GameCore::GossipTypes)2637133864>::OccurrenceInstance()@plt>
    0x29c6066: mov    rax,rbx
    0x29c6069: pop    rbx
    0x29c606a: ret
    */
    throw "TODO: reconstruct 0x29c6050";
}
// XP2 pending 0x29c5f60
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PolicyData, GameCore::GOSSIP_POLICY_ENACTED> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PolicyData, GameCore::GOSSIP_POLICY_ENACTED>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c5f60: push   rbp
    0x29c5f61: push   rbx
    0x29c5f62: push   rax
    0x29c5f63: mov    ebp,edi
    0x29c5f65: mov    edi,0x20
    0x29c5f6a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c5f6f: mov    rbx,rax
    0x29c5f72: mov    rdi,rbx
    0x29c5f75: mov    esi,ebp
    0x29c5f77: call   1e2c1e0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PolicyData, (GameCore::GossipTypes)2637133864>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c5f7c: mov    rax,rbx
    0x29c5f7f: add    rsp,0x8
    0x29c5f83: pop    rbx
    0x29c5f84: pop    rbp
    0x29c5f85: ret
    */
    throw "TODO: reconstruct 0x29c5f60";
}
// XP2 pending 0x29bd9f0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PolicyData, GameCore::GOSSIP_POLICY_ENACTED>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bd9f0: push   r15
    0x29bd9f2: push   r14
    0x29bd9f4: push   r13
    0x29bd9f6: push   r12
    0x29bd9f8: push   rbx
    0x29bd9f9: sub    rsp,0x100
    0x29bda00: mov    r14,rcx
    0x29bda03: mov    r13,rsi
    0x29bda06: mov    r12,rdi
    0x29bda09: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x29bda0e: mov    rbx,rax
    0x29bda11: call   1e74ef0 <GameCore::Definitions::GetGovernmentSlotDefinitions()@plt>
    0x29bda16: mov    r15,rax
    0x29bda19: mov    esi,DWORD PTR [r12+0x14]
    0x29bda1e: mov    rdi,rbx
    0x29bda21: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x29bda26: mov    rbx,rax
    0x29bda29: test   rbx,rbx
    0x29bda2c: je     29bdacc
    0x29bda32: mov    rdi,rbx
    0x29bda35: call   1f77df0 <GameCore::Definition::Policy::GetSlotReference() const@plt>
    0x29bda3a: mov    rdi,rax
    0x29bda3d: call   1e31510 <GameCore::Definition::GovernmentSlot::GetCollectionIndex() const@plt>
    0x29bda42: mov    rdi,r15
    0x29bda45: mov    esi,eax
    0x29bda47: call   1f41240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentSlot>::At(unsigned int) const@plt>
    0x29bda4c: mov    rdi,rax
    0x29bda4f: call   1e79600 <GameCore::Definition::GovernmentSlot::GetName() const@plt>
    0x29bda54: mov    r15,rax
    0x29bda57: mov    rdi,rbx
    0x29bda5a: call   1fa6dc0 <GameCore::Definition::Policy::GetName() const@plt>
    0x29bda5f: mov    r12,rax
    0x29bda62: lea    rsi,[rip+0x582054]        # 2f3fabd <typeinfo name for GameCore::Game::Gossip::Occurrence+0x43d>
    0x29bda69: lea    rbx,[rsp+0x80]
    0x29bda71: mov    rdi,rbx
    0x29bda74: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bda79: mov    rdi,r13
    0x29bda7c: mov    rsi,rbx
    0x29bda7f: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bda84: lea    rdi,[rsp+0x80]
    0x29bda8c: call   1e2f960 <Localization::String::~String()@plt>
    0x29bda91: mov    rbx,rsp
    0x29bda94: mov    rdi,rbx
    0x29bda97: mov    rsi,r14
    0x29bda9a: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bda9f: mov    rdi,r13
    0x29bdaa2: mov    rsi,rbx
    0x29bdaa5: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bdaaa: mov    rdi,rsp
    0x29bdaad: call   1e2f960 <Localization::String::~String()@plt>
    0x29bdab2: mov    rdi,r13
    0x29bdab5: mov    rsi,r15
    0x29bdab8: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bdabd: mov    rdi,r13
    0x29bdac0: mov    rsi,r12
    0x29bdac3: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bdac8: mov    al,0x1
    0x29bdaca: jmp    29bdace
    0x29bdacc: xor    eax,eax
    0x29bdace: add    rsp,0x100
    0x29bdad5: pop    rbx
    0x29bdad6: pop    r12
    0x29bdad8: pop    r13
    0x29bdada: pop    r14
    0x29bdadc: pop    r15
    0x29bdade: ret
    0x29bdadf: mov    rbx,rax
    0x29bdae2: mov    rdi,rsp
    0x29bdae5: jmp    29bdaf2
    0x29bdae7: mov    rbx,rax
    0x29bdaea: lea    rdi,[rsp+0x80]
    0x29bdaf2: call   1e2f960 <Localization::String::~String()@plt>
    0x29bdaf7: mov    rdi,rbx
    0x29bdafa: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bd9f0";
}
// XP2 pending 0x29bdb00
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PolicyData, GameCore::GOSSIP_POLICY_ENACTED>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29bdb00: ret
    */
    throw "TODO: reconstruct 0x29bdb00";
}
// XP2 pending 0x29bdbe0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PolicyData, GameCore::GOSSIP_POLICY_ENACTED>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29bdbe0: push   r14
    0x29bdbe2: push   rbx
    0x29bdbe3: push   rax
    0x29bdbe4: mov    r14,rsi
    0x29bdbe7: mov    rbx,rdi
    0x29bdbea: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29bdbef: lea    rsi,[rbx+0x14]
    0x29bdbf3: mov    rdi,r14
    0x29bdbf6: add    rsp,0x8
    0x29bdbfa: pop    rbx
    0x29bdbfb: pop    r14
    0x29bdbfd: jmp    1e04750 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::PolicyData&)@plt>
    */
    throw "TODO: reconstruct 0x29bdbe0";
}
// XP2 pending 0x29bdc10
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::PolicyData, GameCore::GOSSIP_POLICY_ENACTED>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29bdc10: push   r14
    0x29bdc12: push   rbx
    0x29bdc13: push   rax
    0x29bdc14: mov    r14,rsi
    0x29bdc17: mov    rbx,rdi
    0x29bdc1a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bdc1f: lea    rsi,[rbx+0x14]
    0x29bdc23: mov    rdi,r14
    0x29bdc26: add    rsp,0x8
    0x29bdc2a: pop    rbx
    0x29bdc2b: pop    r14
    0x29bdc2d: jmp    1e53f50 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::PolicyData const&)@plt>
    */
    throw "TODO: reconstruct 0x29bdc10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_PROJECT_STARTED>
// XP2 pending 0x29cb8c0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_PROJECT_STARTED>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cb8c0: push   rbx
    0x29cb8c1: mov    rbx,rdi
    0x29cb8c4: mov    esi,0xe6d402c2
    0x29cb8c9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cb8ce: mov    rax,QWORD PTR [rip+0x11447d3]        # 3b100a8 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, (GameCore::GossipTypes)3872654018>+0x423f0>
    0x29cb8d5: add    rax,0x10
    0x29cb8d9: mov    QWORD PTR [rbx],rax
    0x29cb8dc: pop    rbx
    0x29cb8dd: ret
    */
    throw "TODO: reconstruct 0x29cb8c0";
}
// XP2 pending 0x29cb6a0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_PROJECT_STARTED>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cb6a0: push   rbx
    0x29cb6a1: mov    eax,esi
    0x29cb6a3: mov    rbx,rdi
    0x29cb6a6: mov    esi,0xe6d402c2
    0x29cb6ab: mov    edx,eax
    0x29cb6ad: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cb6b2: mov    rax,QWORD PTR [rip+0x11449ef]        # 3b100a8 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, (GameCore::GossipTypes)3872654018>+0x423f0>
    0x29cb6b9: add    rax,0x10
    0x29cb6bd: mov    QWORD PTR [rbx],rax
    0x29cb6c0: pop    rbx
    0x29cb6c1: ret
    */
    throw "TODO: reconstruct 0x29cb6a0";
}
// XP2 pending 0x29cb6d0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_PROJECT_STARTED>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cb6d0: mov    eax,0xffffffff
    0x29cb6d5: ret
    */
    throw "TODO: reconstruct 0x29cb6d0";
}
// XP2 pending 0x29c6280
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_PROJECT_STARTED>::GetInstanceType() {
    /* XP2 assembly
    0x29c6280: mov    eax,0xe6d402c2
    0x29c6285: ret
    */
    throw "TODO: reconstruct 0x29c6280";
}
// XP2 pending 0x29c6290
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_PROJECT_STARTED>::CreateBase() {
    /* XP2 assembly
    0x29c6290: push   rbx
    0x29c6291: mov    edi,0x20
    0x29c6296: call   1e72570 <operator new(unsigned long)@plt>
    0x29c629b: mov    rbx,rax
    0x29c629e: mov    rdi,rbx
    0x29c62a1: call   1eebde0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, (GameCore::GossipTypes)3872654018>::OccurrenceInstance()@plt>
    0x29c62a6: mov    rax,rbx
    0x29c62a9: pop    rbx
    0x29c62aa: ret
    */
    throw "TODO: reconstruct 0x29c6290";
}
// XP2 pending 0x29c6170
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_PROJECT_STARTED> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_PROJECT_STARTED>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c6170: push   rbp
    0x29c6171: push   rbx
    0x29c6172: push   rax
    0x29c6173: mov    ebp,edi
    0x29c6175: mov    edi,0x20
    0x29c617a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c617f: mov    rbx,rax
    0x29c6182: mov    rdi,rbx
    0x29c6185: mov    esi,ebp
    0x29c6187: call   1ec6520 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, (GameCore::GossipTypes)3872654018>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c618c: mov    rax,rbx
    0x29c618f: add    rsp,0x8
    0x29c6193: pop    rbx
    0x29c6194: pop    rbp
    0x29c6195: ret
    */
    throw "TODO: reconstruct 0x29c6170";
}
// XP2 pending 0x29bdff0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_PROJECT_STARTED>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bdff0: push   r15
    0x29bdff2: push   r14
    0x29bdff4: push   r12
    0x29bdff6: push   rbx
    0x29bdff7: sub    rsp,0x108
    0x29bdffe: mov    r14,rcx
    0x29be001: mov    r12,rsi
    0x29be004: mov    rbx,rdi
    0x29be007: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x29be00c: mov    esi,DWORD PTR [rbx+0x14]
    0x29be00f: mov    rdi,rax
    0x29be012: call   1e35240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::At(unsigned int) const@plt>
    0x29be017: test   rax,rax
    0x29be01a: je     29be08a
    0x29be01c: mov    rdi,rax
    0x29be01f: call   1f7f6a0 <GameCore::Definition::Project::GetName() const@plt>
    0x29be024: mov    r15,rax
    0x29be027: lea    rsi,[rip+0x581ac1]        # 2f3faef <typeinfo name for GameCore::Game::Gossip::Occurrence+0x46f>
    0x29be02e: lea    rbx,[rsp+0x88]
    0x29be036: mov    rdi,rbx
    0x29be039: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29be03e: mov    rdi,r12
    0x29be041: mov    rsi,rbx
    0x29be044: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29be049: lea    rdi,[rsp+0x88]
    0x29be051: call   1e2f960 <Localization::String::~String()@plt>
    0x29be056: lea    rbx,[rsp+0x8]
    0x29be05b: mov    rdi,rbx
    0x29be05e: mov    rsi,r14
    0x29be061: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29be066: mov    rdi,r12
    0x29be069: mov    rsi,rbx
    0x29be06c: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29be071: lea    rdi,[rsp+0x8]
    0x29be076: call   1e2f960 <Localization::String::~String()@plt>
    0x29be07b: mov    rdi,r12
    0x29be07e: mov    rsi,r15
    0x29be081: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29be086: mov    al,0x1
    0x29be088: jmp    29be08c
    0x29be08a: xor    eax,eax
    0x29be08c: add    rsp,0x108
    0x29be093: pop    rbx
    0x29be094: pop    r12
    0x29be096: pop    r14
    0x29be098: pop    r15
    0x29be09a: ret
    0x29be09b: mov    rbx,rax
    0x29be09e: lea    rdi,[rsp+0x8]
    0x29be0a3: jmp    29be0b0
    0x29be0a5: mov    rbx,rax
    0x29be0a8: lea    rdi,[rsp+0x88]
    0x29be0b0: call   1e2f960 <Localization::String::~String()@plt>
    0x29be0b5: mov    rdi,rbx
    0x29be0b8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bdff0";
}
// XP2 pending 0x29be0c0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_PROJECT_STARTED>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29be0c0: ret
    */
    throw "TODO: reconstruct 0x29be0c0";
}
// XP2 pending 0x29be1a0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_PROJECT_STARTED>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29be1a0: push   r14
    0x29be1a2: push   rbx
    0x29be1a3: push   rax
    0x29be1a4: mov    r14,rsi
    0x29be1a7: mov    rbx,rdi
    0x29be1aa: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29be1af: lea    rsi,[rbx+0x14]
    0x29be1b3: mov    rdi,r14
    0x29be1b6: add    rsp,0x8
    0x29be1ba: pop    rbx
    0x29be1bb: pop    r14
    0x29be1bd: jmp    1e9efc0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::ProjectData&)@plt>
    */
    throw "TODO: reconstruct 0x29be1a0";
}
// XP2 pending 0x29be1d0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_PROJECT_STARTED>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29be1d0: push   r14
    0x29be1d2: push   rbx
    0x29be1d3: push   rax
    0x29be1d4: mov    r14,rsi
    0x29be1d7: mov    rbx,rdi
    0x29be1da: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29be1df: lea    rsi,[rbx+0x14]
    0x29be1e3: mov    rdi,r14
    0x29be1e6: add    rsp,0x8
    0x29be1ea: pop    rbx
    0x29be1eb: pop    r14
    0x29be1ed: jmp    1eaf910 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::ProjectData const&)@plt>
    */
    throw "TODO: reconstruct 0x29be1d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_SPACE_RACE_PROJECT_COMPLETED>
// XP2 pending 0x29cc360
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_SPACE_RACE_PROJECT_COMPLETED>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cc360: push   rbx
    0x29cc361: mov    rbx,rdi
    0x29cc364: mov    esi,0x4c376f4
    0x29cc369: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cc36e: mov    rax,QWORD PTR [rip+0x1152a13]        # 3b1ed88 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, (GameCore::GossipTypes)79918836>+0x508e8>
    0x29cc375: add    rax,0x10
    0x29cc379: mov    QWORD PTR [rbx],rax
    0x29cc37c: pop    rbx
    0x29cc37d: ret
    */
    throw "TODO: reconstruct 0x29cc360";
}
// XP2 pending 0x29cc1f0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_SPACE_RACE_PROJECT_COMPLETED>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cc1f0: push   rbx
    0x29cc1f1: mov    eax,esi
    0x29cc1f3: mov    rbx,rdi
    0x29cc1f6: mov    esi,0x4c376f4
    0x29cc1fb: mov    edx,eax
    0x29cc1fd: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cc202: mov    rax,QWORD PTR [rip+0x1152b7f]        # 3b1ed88 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, (GameCore::GossipTypes)79918836>+0x508e8>
    0x29cc209: add    rax,0x10
    0x29cc20d: mov    QWORD PTR [rbx],rax
    0x29cc210: pop    rbx
    0x29cc211: ret
    */
    throw "TODO: reconstruct 0x29cc1f0";
}
// XP2 pending 0x29cc220
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_SPACE_RACE_PROJECT_COMPLETED>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cc220: mov    eax,0xffffffff
    0x29cc225: ret
    */
    throw "TODO: reconstruct 0x29cc220";
}
// XP2 pending 0x29c6990
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_SPACE_RACE_PROJECT_COMPLETED>::GetInstanceType() {
    /* XP2 assembly
    0x29c6990: mov    eax,0x4c376f4
    0x29c6995: ret
    */
    throw "TODO: reconstruct 0x29c6990";
}
// XP2 pending 0x29c69a0
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_SPACE_RACE_PROJECT_COMPLETED>::CreateBase() {
    /* XP2 assembly
    0x29c69a0: push   rbx
    0x29c69a1: mov    edi,0x20
    0x29c69a6: call   1e72570 <operator new(unsigned long)@plt>
    0x29c69ab: mov    rbx,rax
    0x29c69ae: mov    rdi,rbx
    0x29c69b1: call   1eb1dd0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, (GameCore::GossipTypes)79918836>::OccurrenceInstance()@plt>
    0x29c69b6: mov    rax,rbx
    0x29c69b9: pop    rbx
    0x29c69ba: ret
    */
    throw "TODO: reconstruct 0x29c69a0";
}
// XP2 pending 0x29c68c0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_SPACE_RACE_PROJECT_COMPLETED> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_SPACE_RACE_PROJECT_COMPLETED>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c68c0: push   rbp
    0x29c68c1: push   rbx
    0x29c68c2: push   rax
    0x29c68c3: mov    ebp,edi
    0x29c68c5: mov    edi,0x20
    0x29c68ca: call   1e72570 <operator new(unsigned long)@plt>
    0x29c68cf: mov    rbx,rax
    0x29c68d2: mov    rdi,rbx
    0x29c68d5: mov    esi,ebp
    0x29c68d7: call   1ebe2f0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, (GameCore::GossipTypes)79918836>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c68dc: mov    rax,rbx
    0x29c68df: add    rsp,0x8
    0x29c68e3: pop    rbx
    0x29c68e4: pop    rbp
    0x29c68e5: ret
    */
    throw "TODO: reconstruct 0x29c68c0";
}
// XP2 pending 0x29bf4b0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_SPACE_RACE_PROJECT_COMPLETED>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bf4b0: push   r15
    0x29bf4b2: push   r14
    0x29bf4b4: push   r12
    0x29bf4b6: push   rbx
    0x29bf4b7: sub    rsp,0x108
    0x29bf4be: mov    r14,rcx
    0x29bf4c1: mov    r12,rsi
    0x29bf4c4: mov    rbx,rdi
    0x29bf4c7: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x29bf4cc: mov    esi,DWORD PTR [rbx+0x14]
    0x29bf4cf: mov    rdi,rax
    0x29bf4d2: call   1e35240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::At(unsigned int) const@plt>
    0x29bf4d7: test   rax,rax
    0x29bf4da: je     29bf54a
    0x29bf4dc: mov    rdi,rax
    0x29bf4df: call   1f7f6a0 <GameCore::Definition::Project::GetName() const@plt>
    0x29bf4e4: mov    r15,rax
    0x29bf4e7: lea    rsi,[rip+0x5806b7]        # 2f3fba5 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x525>
    0x29bf4ee: lea    rbx,[rsp+0x88]
    0x29bf4f6: mov    rdi,rbx
    0x29bf4f9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bf4fe: mov    rdi,r12
    0x29bf501: mov    rsi,rbx
    0x29bf504: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bf509: lea    rdi,[rsp+0x88]
    0x29bf511: call   1e2f960 <Localization::String::~String()@plt>
    0x29bf516: lea    rbx,[rsp+0x8]
    0x29bf51b: mov    rdi,rbx
    0x29bf51e: mov    rsi,r14
    0x29bf521: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bf526: mov    rdi,r12
    0x29bf529: mov    rsi,rbx
    0x29bf52c: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bf531: lea    rdi,[rsp+0x8]
    0x29bf536: call   1e2f960 <Localization::String::~String()@plt>
    0x29bf53b: mov    rdi,r12
    0x29bf53e: mov    rsi,r15
    0x29bf541: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bf546: mov    al,0x1
    0x29bf548: jmp    29bf54c
    0x29bf54a: xor    eax,eax
    0x29bf54c: add    rsp,0x108
    0x29bf553: pop    rbx
    0x29bf554: pop    r12
    0x29bf556: pop    r14
    0x29bf558: pop    r15
    0x29bf55a: ret
    0x29bf55b: mov    rbx,rax
    0x29bf55e: lea    rdi,[rsp+0x8]
    0x29bf563: jmp    29bf570
    0x29bf565: mov    rbx,rax
    0x29bf568: lea    rdi,[rsp+0x88]
    0x29bf570: call   1e2f960 <Localization::String::~String()@plt>
    0x29bf575: mov    rdi,rbx
    0x29bf578: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bf4b0";
}
// XP2 pending 0x29bf580
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_SPACE_RACE_PROJECT_COMPLETED>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29bf580: ret
    */
    throw "TODO: reconstruct 0x29bf580";
}
// XP2 pending 0x29bf660
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_SPACE_RACE_PROJECT_COMPLETED>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29bf660: push   r14
    0x29bf662: push   rbx
    0x29bf663: push   rax
    0x29bf664: mov    r14,rsi
    0x29bf667: mov    rbx,rdi
    0x29bf66a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29bf66f: lea    rsi,[rbx+0x14]
    0x29bf673: mov    rdi,r14
    0x29bf676: add    rsp,0x8
    0x29bf67a: pop    rbx
    0x29bf67b: pop    r14
    0x29bf67d: jmp    1e9efc0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::ProjectData&)@plt>
    */
    throw "TODO: reconstruct 0x29bf660";
}
// XP2 pending 0x29bf690
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::ProjectData, GameCore::GOSSIP_SPACE_RACE_PROJECT_COMPLETED>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29bf690: push   r14
    0x29bf692: push   rbx
    0x29bf693: push   rax
    0x29bf694: mov    r14,rsi
    0x29bf697: mov    rbx,rdi
    0x29bf69a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bf69f: lea    rsi,[rbx+0x14]
    0x29bf6a3: mov    rdi,r14
    0x29bf6a6: add    rsp,0x8
    0x29bf6aa: pop    rbx
    0x29bf6ab: pop    r14
    0x29bf6ad: jmp    1eaf910 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::ProjectData const&)@plt>
    */
    throw "TODO: reconstruct 0x29bf690";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RandomEventData, GameCore::GOSSIP_RANDOM_EVENT>
// XP2 pending 0x29cbfa0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RandomEventData, GameCore::GOSSIP_RANDOM_EVENT>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cbfa0: push   rbx
    0x29cbfa1: mov    rbx,rdi
    0x29cbfa4: mov    esi,0xc5bd3ddf
    0x29cbfa9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cbfae: mov    rax,QWORD PTR [rip+0x114a483]        # 3b16438 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RandomEventData, (GameCore::GossipTypes)3317513695>+0x48238>
    0x29cbfb5: add    rax,0x10
    0x29cbfb9: mov    QWORD PTR [rbx],rax
    0x29cbfbc: pop    rbx
    0x29cbfbd: ret
    */
    throw "TODO: reconstruct 0x29cbfa0";
}
// XP2 pending 0x29cbe20
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RandomEventData, GameCore::GOSSIP_RANDOM_EVENT>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cbe20: push   rbx
    0x29cbe21: mov    eax,esi
    0x29cbe23: mov    rbx,rdi
    0x29cbe26: mov    esi,0xc5bd3ddf
    0x29cbe2b: mov    edx,eax
    0x29cbe2d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cbe32: mov    rax,QWORD PTR [rip+0x114a5ff]        # 3b16438 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RandomEventData, (GameCore::GossipTypes)3317513695>+0x48238>
    0x29cbe39: add    rax,0x10
    0x29cbe3d: mov    QWORD PTR [rbx],rax
    0x29cbe40: pop    rbx
    0x29cbe41: ret
    */
    throw "TODO: reconstruct 0x29cbe20";
}
// XP2 pending 0x29cbe50
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RandomEventData, GameCore::GOSSIP_RANDOM_EVENT>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cbe50: mov    eax,0xffffffff
    0x29cbe55: ret
    */
    throw "TODO: reconstruct 0x29cbe50";
}
// XP2 pending 0x29c6760
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RandomEventData, GameCore::GOSSIP_RANDOM_EVENT>::GetInstanceType() {
    /* XP2 assembly
    0x29c6760: mov    eax,0xc5bd3ddf
    0x29c6765: ret
    */
    throw "TODO: reconstruct 0x29c6760";
}
// XP2 pending 0x29c6770
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RandomEventData, GameCore::GOSSIP_RANDOM_EVENT>::CreateBase() {
    /* XP2 assembly
    0x29c6770: push   rbx
    0x29c6771: mov    edi,0x20
    0x29c6776: call   1e72570 <operator new(unsigned long)@plt>
    0x29c677b: mov    rbx,rax
    0x29c677e: mov    rdi,rbx
    0x29c6781: call   1f09320 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RandomEventData, (GameCore::GossipTypes)3317513695>::OccurrenceInstance()@plt>
    0x29c6786: mov    rax,rbx
    0x29c6789: pop    rbx
    0x29c678a: ret
    */
    throw "TODO: reconstruct 0x29c6770";
}
// XP2 pending 0x29c6690
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RandomEventData, GameCore::GOSSIP_RANDOM_EVENT> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RandomEventData, GameCore::GOSSIP_RANDOM_EVENT>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c6690: push   rbp
    0x29c6691: push   rbx
    0x29c6692: push   rax
    0x29c6693: mov    ebp,edi
    0x29c6695: mov    edi,0x20
    0x29c669a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c669f: mov    rbx,rax
    0x29c66a2: mov    rdi,rbx
    0x29c66a5: mov    esi,ebp
    0x29c66a7: call   1f352a0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RandomEventData, (GameCore::GossipTypes)3317513695>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c66ac: mov    rax,rbx
    0x29c66af: add    rsp,0x8
    0x29c66b3: pop    rbx
    0x29c66b4: pop    rbp
    0x29c66b5: ret
    */
    throw "TODO: reconstruct 0x29c6690";
}
// XP2 pending 0x29bee80
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RandomEventData, GameCore::GOSSIP_RANDOM_EVENT>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bee80: push   r15
    0x29bee82: push   r14
    0x29bee84: push   r12
    0x29bee86: push   rbx
    0x29bee87: sub    rsp,0x108
    0x29bee8e: mov    r14,rcx
    0x29bee91: mov    r12,rsi
    0x29bee94: mov    rbx,rdi
    0x29bee97: call   1f9baa0 <GameCore::Definitions::GetRandomEventDefinitions()@plt>
    0x29bee9c: mov    esi,DWORD PTR [rbx+0x14]
    0x29bee9f: mov    rdi,rax
    0x29beea2: call   1e76d00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>::At(unsigned int) const@plt>
    0x29beea7: test   rax,rax
    0x29beeaa: je     29bef1a
    0x29beeac: mov    rdi,rax
    0x29beeaf: call   1f987f0 <GameCore::Definition::RandomEvent::GetName() const@plt>
    0x29beeb4: mov    r15,rax
    0x29beeb7: lea    rsi,[rip+0x580cb7]        # 2f3fb75 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x4f5>
    0x29beebe: lea    rbx,[rsp+0x88]
    0x29beec6: mov    rdi,rbx
    0x29beec9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29beece: mov    rdi,r12
    0x29beed1: mov    rsi,rbx
    0x29beed4: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29beed9: lea    rdi,[rsp+0x88]
    0x29beee1: call   1e2f960 <Localization::String::~String()@plt>
    0x29beee6: lea    rbx,[rsp+0x8]
    0x29beeeb: mov    rdi,rbx
    0x29beeee: mov    rsi,r14
    0x29beef1: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29beef6: mov    rdi,r12
    0x29beef9: mov    rsi,rbx
    0x29beefc: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bef01: lea    rdi,[rsp+0x8]
    0x29bef06: call   1e2f960 <Localization::String::~String()@plt>
    0x29bef0b: mov    rdi,r12
    0x29bef0e: mov    rsi,r15
    0x29bef11: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bef16: mov    al,0x1
    0x29bef18: jmp    29bef1c
    0x29bef1a: xor    eax,eax
    0x29bef1c: add    rsp,0x108
    0x29bef23: pop    rbx
    0x29bef24: pop    r12
    0x29bef26: pop    r14
    0x29bef28: pop    r15
    0x29bef2a: ret
    0x29bef2b: mov    rbx,rax
    0x29bef2e: lea    rdi,[rsp+0x8]
    0x29bef33: jmp    29bef40
    0x29bef35: mov    rbx,rax
    0x29bef38: lea    rdi,[rsp+0x88]
    0x29bef40: call   1e2f960 <Localization::String::~String()@plt>
    0x29bef45: mov    rdi,rbx
    0x29bef48: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bee80";
}
// XP2 pending 0x29bef50
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RandomEventData, GameCore::GOSSIP_RANDOM_EVENT>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29bef50: ret
    */
    throw "TODO: reconstruct 0x29bef50";
}
// XP2 pending 0x29bf030
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RandomEventData, GameCore::GOSSIP_RANDOM_EVENT>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29bf030: push   r14
    0x29bf032: push   rbx
    0x29bf033: push   rax
    0x29bf034: mov    r14,rsi
    0x29bf037: mov    rbx,rdi
    0x29bf03a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29bf03f: lea    rsi,[rbx+0x14]
    0x29bf043: mov    rdi,r14
    0x29bf046: add    rsp,0x8
    0x29bf04a: pop    rbx
    0x29bf04b: pop    r14
    0x29bf04d: jmp    1eeeb60 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::RandomEventData&)@plt>
    */
    throw "TODO: reconstruct 0x29bf030";
}
// XP2 pending 0x29bf060
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RandomEventData, GameCore::GOSSIP_RANDOM_EVENT>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29bf060: push   r14
    0x29bf062: push   rbx
    0x29bf063: push   rax
    0x29bf064: mov    r14,rsi
    0x29bf067: mov    rbx,rdi
    0x29bf06a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bf06f: lea    rsi,[rbx+0x14]
    0x29bf073: mov    rdi,r14
    0x29bf076: add    rsp,0x8
    0x29bf07a: pop    rbx
    0x29bf07b: pop    r14
    0x29bf07d: jmp    1e4d830 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::RandomEventData const&)@plt>
    */
    throw "TODO: reconstruct 0x29bf060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RockConcertData, GameCore::GOSSIP_ROCK_CONCERT>
// XP2 pending 0x29cc080
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RockConcertData, GameCore::GOSSIP_ROCK_CONCERT>::~OccurrenceInstance() {
    /* XP2 assembly
    0x29cc080: mov    rax,QWORD PTR [rip+0x113d329]        # 3b093b0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RockConcertData, (GameCore::GossipTypes)1690227124>+0x3b060>
    0x29cc087: add    rax,0x10
    0x29cc08b: mov    QWORD PTR [rdi],rax
    0x29cc08e: add    rdi,0x18
    0x29cc092: jmp    1f2e180 <GameCore::Game::Gossip::RockConcertData::~RockConcertData()@plt>
    */
    throw "TODO: reconstruct 0x29cc080";
}
// XP2 pending 0x29cc1c0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RockConcertData, GameCore::GOSSIP_ROCK_CONCERT>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cc1c0: push   rbx
    0x29cc1c1: mov    rbx,rdi
    0x29cc1c4: mov    esi,0x64bed1b4
    0x29cc1c9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cc1ce: mov    rax,QWORD PTR [rip+0x113d1db]        # 3b093b0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RockConcertData, (GameCore::GossipTypes)1690227124>+0x3b060>
    0x29cc1d5: add    rax,0x10
    0x29cc1d9: mov    QWORD PTR [rbx],rax
    0x29cc1dc: add    rbx,0x18
    0x29cc1e0: mov    rdi,rbx
    0x29cc1e3: pop    rbx
    0x29cc1e4: jmp    1e48990 <GameCore::Game::Gossip::RockConcertData::RockConcertData()@plt>
    */
    throw "TODO: reconstruct 0x29cc1c0";
}
// XP2 pending 0x29cbfc0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RockConcertData, GameCore::GOSSIP_ROCK_CONCERT>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cbfc0: push   rbx
    0x29cbfc1: mov    eax,esi
    0x29cbfc3: mov    rbx,rdi
    0x29cbfc6: mov    esi,0x64bed1b4
    0x29cbfcb: mov    edx,eax
    0x29cbfcd: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cbfd2: mov    rax,QWORD PTR [rip+0x113d3d7]        # 3b093b0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RockConcertData, (GameCore::GossipTypes)1690227124>+0x3b060>
    0x29cbfd9: add    rax,0x10
    0x29cbfdd: mov    QWORD PTR [rbx],rax
    0x29cbfe0: add    rbx,0x18
    0x29cbfe4: mov    rdi,rbx
    0x29cbfe7: pop    rbx
    0x29cbfe8: jmp    1e48990 <GameCore::Game::Gossip::RockConcertData::RockConcertData()@plt>
    */
    throw "TODO: reconstruct 0x29cbfc0";
}
// XP2 pending 0x29cc000
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RockConcertData, GameCore::GOSSIP_ROCK_CONCERT>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cc000: mov    eax,0xffffffff
    0x29cc005: ret
    */
    throw "TODO: reconstruct 0x29cc000";
}
// XP2 pending 0x29c6870
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RockConcertData, GameCore::GOSSIP_ROCK_CONCERT>::GetInstanceType() {
    /* XP2 assembly
    0x29c6870: mov    eax,0x64bed1b4
    0x29c6875: ret
    */
    throw "TODO: reconstruct 0x29c6870";
}
// XP2 pending 0x29c6880
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RockConcertData, GameCore::GOSSIP_ROCK_CONCERT>::CreateBase() {
    /* XP2 assembly
    0x29c6880: push   r14
    0x29c6882: push   rbx
    0x29c6883: push   rax
    0x29c6884: mov    edi,0x38
    0x29c6889: call   1e72570 <operator new(unsigned long)@plt>
    0x29c688e: mov    rbx,rax
    0x29c6891: mov    rdi,rbx
    0x29c6894: call   1e82a80 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RockConcertData, (GameCore::GossipTypes)1690227124>::OccurrenceInstance()@plt>
    0x29c6899: mov    rax,rbx
    0x29c689c: add    rsp,0x8
    0x29c68a0: pop    rbx
    0x29c68a1: pop    r14
    0x29c68a3: ret
    0x29c68a4: mov    r14,rax
    0x29c68a7: mov    rdi,rbx
    0x29c68aa: call   1e79f60 <operator delete(void*)@plt>
    0x29c68af: mov    rdi,r14
    0x29c68b2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c6880";
}
// XP2 pending 0x29c6790
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RockConcertData, GameCore::GOSSIP_ROCK_CONCERT> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RockConcertData, GameCore::GOSSIP_ROCK_CONCERT>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c6790: push   rbp
    0x29c6791: push   rbx
    0x29c6792: push   rax
    0x29c6793: mov    ebp,edi
    0x29c6795: mov    edi,0x38
    0x29c679a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c679f: mov    rbx,rax
    0x29c67a2: mov    rdi,rbx
    0x29c67a5: mov    esi,ebp
    0x29c67a7: call   1f8bf90 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RockConcertData, (GameCore::GossipTypes)1690227124>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c67ac: mov    rax,rbx
    0x29c67af: add    rsp,0x8
    0x29c67b3: pop    rbx
    0x29c67b4: pop    rbp
    0x29c67b5: ret
    0x29c67b6: mov    rbp,rax
    0x29c67b9: mov    rdi,rbx
    0x29c67bc: call   1e79f60 <operator delete(void*)@plt>
    0x29c67c1: mov    rdi,rbp
    0x29c67c4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c6790";
}
// XP2 pending 0x29bf1b0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RockConcertData, GameCore::GOSSIP_ROCK_CONCERT>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bf1b0: push   r15
    0x29bf1b2: push   r14
    0x29bf1b4: push   r13
    0x29bf1b6: push   r12
    0x29bf1b8: push   rbx
    0x29bf1b9: sub    rsp,0x80
    0x29bf1c0: mov    r12,rdx
    0x29bf1c3: mov    r14,rsi
    0x29bf1c6: mov    rbx,rdi
    0x29bf1c9: call   1e83bb0 <GameCore::Definitions::GetUnit_RockbandResult_XP2Definitions()@plt>
    0x29bf1ce: mov    esi,DWORD PTR [rbx+0x28]
    0x29bf1d1: mov    rdi,rax
    0x29bf1d4: call   1ecede0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_RockbandResult_XP2>::At(unsigned int) const@plt>
    0x29bf1d9: mov    r15,rax
    0x29bf1dc: test   r15,r15
    0x29bf1df: je     29bf207
    0x29bf1e1: mov    rdi,r12
    0x29bf1e4: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29bf1e9: mov    esi,DWORD PTR [rbx+0x1c]
    0x29bf1ec: mov    rdi,rax
    0x29bf1ef: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x29bf1f4: test   rax,rax
    0x29bf1f7: je     29bf20b
    0x29bf1f9: mov    rcx,QWORD PTR [rax]
    0x29bf1fc: mov    rdi,rax
    0x29bf1ff: call   QWORD PTR [rcx+0x30]
    0x29bf202: mov    r12,rax
    0x29bf205: jmp    29bf212
    0x29bf207: xor    eax,eax
    0x29bf209: jmp    29bf26e
    0x29bf20b: lea    r12,[rip+0x551d4a]        # 2f10f5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3ec>
    0x29bf212: lea    rsi,[rip+0x580974]        # 2f3fb8d <typeinfo name for GameCore::Game::Gossip::Occurrence+0x50d>
    0x29bf219: mov    r13,rsp
    0x29bf21c: mov    rdi,r13
    0x29bf21f: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bf224: mov    rdi,r14
    0x29bf227: mov    rsi,r13
    0x29bf22a: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bf22f: mov    rdi,rsp
    0x29bf232: call   1e2f960 <Localization::String::~String()@plt>
    0x29bf237: mov    rdi,r14
    0x29bf23a: mov    rsi,r12
    0x29bf23d: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bf242: mov    rdi,r15
    0x29bf245: call   1f51930 <GameCore::Definition::Unit_RockbandResult_XP2::GetName() const@plt>
    0x29bf24a: mov    rdi,r14
    0x29bf24d: mov    rsi,rax
    0x29bf250: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bf255: add    rbx,0x20
    0x29bf259: mov    rdi,rbx
    0x29bf25c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29bf261: mov    rdi,r14
    0x29bf264: mov    rsi,rax
    0x29bf267: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bf26c: mov    al,0x1
    0x29bf26e: add    rsp,0x80
    0x29bf275: pop    rbx
    0x29bf276: pop    r12
    0x29bf278: pop    r13
    0x29bf27a: pop    r14
    0x29bf27c: pop    r15
    0x29bf27e: ret
    0x29bf27f: mov    rbx,rax
    0x29bf282: mov    rdi,rsp
    0x29bf285: call   1e2f960 <Localization::String::~String()@plt>
    0x29bf28a: mov    rdi,rbx
    0x29bf28d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bf1b0";
}
// XP2 pending 0x29bf2a0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RockConcertData, GameCore::GOSSIP_ROCK_CONCERT>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29bf2a0: ret
    */
    throw "TODO: reconstruct 0x29bf2a0";
}
// XP2 pending 0x29bf380
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RockConcertData, GameCore::GOSSIP_ROCK_CONCERT>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29bf380: push   r14
    0x29bf382: push   rbx
    0x29bf383: push   rax
    0x29bf384: mov    r14,rsi
    0x29bf387: mov    rbx,rdi
    0x29bf38a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29bf38f: lea    rsi,[rbx+0x18]
    0x29bf393: mov    rdi,r14
    0x29bf396: add    rsp,0x8
    0x29bf39a: pop    rbx
    0x29bf39b: pop    r14
    0x29bf39d: jmp    1ed9d60 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::RockConcertData&)@plt>
    */
    throw "TODO: reconstruct 0x29bf380";
}
// XP2 pending 0x29bf3b0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::RockConcertData, GameCore::GOSSIP_ROCK_CONCERT>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29bf3b0: push   r14
    0x29bf3b2: push   rbx
    0x29bf3b3: push   rax
    0x29bf3b4: mov    r14,rsi
    0x29bf3b7: mov    rbx,rdi
    0x29bf3ba: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bf3bf: lea    rsi,[rbx+0x18]
    0x29bf3c3: mov    rdi,r14
    0x29bf3c6: add    rsp,0x8
    0x29bf3ca: pop    rbx
    0x29bf3cb: pop    r14
    0x29bf3cd: jmp    1e49bb0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::RockConcertData const&)@plt>
    */
    throw "TODO: reconstruct 0x29bf3b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_BREACH_DAM>
// XP2 pending 0x29cc4f0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_BREACH_DAM>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cc4f0: push   rbx
    0x29cc4f1: mov    rbx,rdi
    0x29cc4f4: mov    esi,0x7eb50133
    0x29cc4f9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cc4fe: mov    rax,QWORD PTR [rip+0x1147bf3]        # 3b140f8 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)2125791539>+0x45b40>
    0x29cc505: add    rax,0x10
    0x29cc509: mov    QWORD PTR [rbx],rax
    0x29cc50c: pop    rbx
    0x29cc50d: ret
    */
    throw "TODO: reconstruct 0x29cc4f0";
}
// XP2 pending 0x29cc380
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_BREACH_DAM>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cc380: push   rbx
    0x29cc381: mov    eax,esi
    0x29cc383: mov    rbx,rdi
    0x29cc386: mov    esi,0x7eb50133
    0x29cc38b: mov    edx,eax
    0x29cc38d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cc392: mov    rax,QWORD PTR [rip+0x1147d5f]        # 3b140f8 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)2125791539>+0x45b40>
    0x29cc399: add    rax,0x10
    0x29cc39d: mov    QWORD PTR [rbx],rax
    0x29cc3a0: pop    rbx
    0x29cc3a1: ret
    */
    throw "TODO: reconstruct 0x29cc380";
}
// XP2 pending 0x29cc3b0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_BREACH_DAM>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cc3b0: mov    eax,0xffffffff
    0x29cc3b5: ret
    */
    throw "TODO: reconstruct 0x29cc3b0";
}
// XP2 pending 0x29c6a90
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_BREACH_DAM>::GetInstanceType() {
    /* XP2 assembly
    0x29c6a90: mov    eax,0x7eb50133
    0x29c6a95: ret
    */
    throw "TODO: reconstruct 0x29c6a90";
}
// XP2 pending 0x29c6aa0
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_BREACH_DAM>::CreateBase() {
    /* XP2 assembly
    0x29c6aa0: push   rbx
    0x29c6aa1: mov    edi,0x28
    0x29c6aa6: call   1e72570 <operator new(unsigned long)@plt>
    0x29c6aab: mov    rbx,rax
    0x29c6aae: mov    rdi,rbx
    0x29c6ab1: call   1ef74f0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)2125791539>::OccurrenceInstance()@plt>
    0x29c6ab6: mov    rax,rbx
    0x29c6ab9: pop    rbx
    0x29c6aba: ret
    */
    throw "TODO: reconstruct 0x29c6aa0";
}
// XP2 pending 0x29c69c0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_BREACH_DAM> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_BREACH_DAM>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c69c0: push   rbp
    0x29c69c1: push   rbx
    0x29c69c2: push   rax
    0x29c69c3: mov    ebp,edi
    0x29c69c5: mov    edi,0x28
    0x29c69ca: call   1e72570 <operator new(unsigned long)@plt>
    0x29c69cf: mov    rbx,rax
    0x29c69d2: mov    rdi,rbx
    0x29c69d5: mov    esi,ebp
    0x29c69d7: call   1f615c0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)2125791539>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c69dc: mov    rax,rbx
    0x29c69df: add    rsp,0x8
    0x29c69e3: pop    rbx
    0x29c69e4: pop    rbp
    0x29c69e5: ret
    */
    throw "TODO: reconstruct 0x29c69c0";
}
// XP2 pending 0x29bf7a0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_BREACH_DAM>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bf7a0: push   r15
    0x29bf7a2: push   r14
    0x29bf7a4: push   r13
    0x29bf7a6: push   r12
    0x29bf7a8: push   rbx
    0x29bf7a9: sub    rsp,0x180
    0x29bf7b0: mov    r15,rcx
    0x29bf7b3: mov    r12,rsi
    0x29bf7b6: mov    rbx,rdi
    0x29bf7b9: mov    rdi,rdx
    0x29bf7bc: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29bf7c1: mov    esi,DWORD PTR [rbx+0x18]
    0x29bf7c4: mov    rdi,rax
    0x29bf7c7: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x29bf7cc: test   rax,rax
    0x29bf7cf: je     29bf866
    0x29bf7d5: mov    rcx,QWORD PTR [rax]
    0x29bf7d8: mov    rdi,rax
    0x29bf7db: call   QWORD PTR [rcx+0x30]
    0x29bf7de: mov    r14,rax
    0x29bf7e1: cmp    BYTE PTR [rbx+0x1c],0x0
    0x29bf7e5: je     29bf877
    0x29bf7eb: lea    rsi,[rip+0x5803db]        # 2f3fbcd <typeinfo name for GameCore::Game::Gossip::Occurrence+0x54d>
    0x29bf7f2: mov    r13,rsp
    0x29bf7f5: mov    rdi,r13
    0x29bf7f8: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bf7fd: mov    rdi,r12
    0x29bf800: mov    rsi,r13
    0x29bf803: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bf808: mov    rdi,rsp
    0x29bf80b: call   1e2f960 <Localization::String::~String()@plt>
    0x29bf810: lea    r13,[rsp+0x100]
    0x29bf818: mov    rdi,r13
    0x29bf81b: mov    rsi,r15
    0x29bf81e: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bf823: mov    rdi,r12
    0x29bf826: mov    rsi,r13
    0x29bf829: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bf82e: lea    rdi,[rsp+0x100]
    0x29bf836: call   1e2f960 <Localization::String::~String()@plt>
    0x29bf83b: mov    rdi,r12
    0x29bf83e: mov    rsi,r14
    0x29bf841: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bf846: mov    edi,DWORD PTR [rbx+0x14]
    0x29bf849: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29bf84e: mov    rdi,rax
    0x29bf851: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29bf856: mov    rdi,rax
    0x29bf859: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29bf85e: mov    rdi,r12
    0x29bf861: mov    rsi,rax
    0x29bf864: jmp    29bf8cd
    0x29bf866: lea    r14,[rip+0x5516ef]        # 2f10f5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3ec>
    0x29bf86d: cmp    BYTE PTR [rbx+0x1c],0x0
    0x29bf871: jne    29bf7eb
    0x29bf877: lea    rsi,[rip+0x580374]        # 2f3fbf2 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x572>
    0x29bf87e: mov    rbx,rsp
    0x29bf881: mov    rdi,rbx
    0x29bf884: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bf889: mov    rdi,r12
    0x29bf88c: mov    rsi,rbx
    0x29bf88f: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bf894: mov    rdi,rsp
    0x29bf897: call   1e2f960 <Localization::String::~String()@plt>
    0x29bf89c: lea    rbx,[rsp+0x80]
    0x29bf8a4: mov    rdi,rbx
    0x29bf8a7: mov    rsi,r15
    0x29bf8aa: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bf8af: mov    rdi,r12
    0x29bf8b2: mov    rsi,rbx
    0x29bf8b5: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bf8ba: lea    rdi,[rsp+0x80]
    0x29bf8c2: call   1e2f960 <Localization::String::~String()@plt>
    0x29bf8c7: mov    rdi,r12
    0x29bf8ca: mov    rsi,r14
    0x29bf8cd: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bf8d2: mov    al,0x1
    0x29bf8d4: add    rsp,0x180
    0x29bf8db: pop    rbx
    0x29bf8dc: pop    r12
    0x29bf8de: pop    r13
    0x29bf8e0: pop    r14
    0x29bf8e2: pop    r15
    0x29bf8e4: ret
    0x29bf8e5: mov    rbx,rax
    0x29bf8e8: lea    rdi,[rsp+0x80]
    0x29bf8f0: jmp    29bf907
    0x29bf8f2: jmp    29bf901
    0x29bf8f4: mov    rbx,rax
    0x29bf8f7: lea    rdi,[rsp+0x100]
    0x29bf8ff: jmp    29bf907
    0x29bf901: mov    rbx,rax
    0x29bf904: mov    rdi,rsp
    0x29bf907: call   1e2f960 <Localization::String::~String()@plt>
    0x29bf90c: mov    rdi,rbx
    0x29bf90f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bf7a0";
}
// XP2 pending 0x29bf920
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_BREACH_DAM>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29bf920: ret
    */
    throw "TODO: reconstruct 0x29bf920";
}
// XP2 pending 0x29bfa00
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_BREACH_DAM>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29bfa00: push   r14
    0x29bfa02: push   rbx
    0x29bfa03: push   rax
    0x29bfa04: mov    r14,rsi
    0x29bfa07: mov    rbx,rdi
    0x29bfa0a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29bfa0f: lea    rsi,[rbx+0x14]
    0x29bfa13: mov    rdi,r14
    0x29bfa16: add    rsp,0x8
    0x29bfa1a: pop    rbx
    0x29bfa1b: pop    r14
    0x29bfa1d: jmp    1e2ebe0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::SpyData&)@plt>
    */
    throw "TODO: reconstruct 0x29bfa00";
}
// XP2 pending 0x29bfa30
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_BREACH_DAM>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29bfa30: push   r14
    0x29bfa32: push   rbx
    0x29bfa33: push   rax
    0x29bfa34: mov    r14,rsi
    0x29bfa37: mov    rbx,rdi
    0x29bfa3a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bfa3f: lea    rsi,[rbx+0x14]
    0x29bfa43: mov    rdi,r14
    0x29bfa46: add    rsp,0x8
    0x29bfa4a: pop    rbx
    0x29bfa4b: pop    r14
    0x29bfa4d: jmp    1f135e0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::SpyData const&)@plt>
    */
    throw "TODO: reconstruct 0x29bfa30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_CAPTURED>
// XP2 pending 0x29cc5b0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_CAPTURED>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cc5b0: push   rbx
    0x29cc5b1: mov    rbx,rdi
    0x29cc5b4: mov    esi,0x13c18cee
    0x29cc5b9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cc5be: mov    rax,QWORD PTR [rip+0x115201b]        # 3b1e5e0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)331451630>+0x4fee0>
    0x29cc5c5: add    rax,0x10
    0x29cc5c9: mov    QWORD PTR [rbx],rax
    0x29cc5cc: pop    rbx
    0x29cc5cd: ret
    */
    throw "TODO: reconstruct 0x29cc5b0";
}
// XP2 pending 0x29cc510
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_CAPTURED>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cc510: push   rbx
    0x29cc511: mov    eax,esi
    0x29cc513: mov    rbx,rdi
    0x29cc516: mov    esi,0x13c18cee
    0x29cc51b: mov    edx,eax
    0x29cc51d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cc522: mov    rax,QWORD PTR [rip+0x11520b7]        # 3b1e5e0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)331451630>+0x4fee0>
    0x29cc529: add    rax,0x10
    0x29cc52d: mov    QWORD PTR [rbx],rax
    0x29cc530: pop    rbx
    0x29cc531: ret
    */
    throw "TODO: reconstruct 0x29cc510";
}
// XP2 pending 0x29cc540
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_CAPTURED>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cc540: mov    eax,0xffffffff
    0x29cc545: ret
    */
    throw "TODO: reconstruct 0x29cc540";
}
// XP2 pending 0x29c6b60
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_CAPTURED>::GetInstanceType() {
    /* XP2 assembly
    0x29c6b60: mov    eax,0x13c18cee
    0x29c6b65: ret
    */
    throw "TODO: reconstruct 0x29c6b60";
}
// XP2 pending 0x29c6b70
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_CAPTURED>::CreateBase() {
    /* XP2 assembly
    0x29c6b70: push   rbx
    0x29c6b71: mov    edi,0x28
    0x29c6b76: call   1e72570 <operator new(unsigned long)@plt>
    0x29c6b7b: mov    rbx,rax
    0x29c6b7e: mov    rdi,rbx
    0x29c6b81: call   1e7ad40 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)331451630>::OccurrenceInstance()@plt>
    0x29c6b86: mov    rax,rbx
    0x29c6b89: pop    rbx
    0x29c6b8a: ret
    */
    throw "TODO: reconstruct 0x29c6b70";
}
// XP2 pending 0x29c6ac0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_CAPTURED> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_CAPTURED>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c6ac0: push   rbp
    0x29c6ac1: push   rbx
    0x29c6ac2: push   rax
    0x29c6ac3: mov    ebp,edi
    0x29c6ac5: mov    edi,0x28
    0x29c6aca: call   1e72570 <operator new(unsigned long)@plt>
    0x29c6acf: mov    rbx,rax
    0x29c6ad2: mov    rdi,rbx
    0x29c6ad5: mov    esi,ebp
    0x29c6ad7: call   1f58f30 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)331451630>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c6adc: mov    rax,rbx
    0x29c6adf: add    rsp,0x8
    0x29c6ae3: pop    rbx
    0x29c6ae4: pop    rbp
    0x29c6ae5: ret
    */
    throw "TODO: reconstruct 0x29c6ac0";
}
// XP2 pending 0x29bfb40
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_CAPTURED>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bfb40: push   r15
    0x29bfb42: push   r14
    0x29bfb44: push   r13
    0x29bfb46: push   r12
    0x29bfb48: push   rbx
    0x29bfb49: sub    rsp,0x100
    0x29bfb50: mov    r15,rcx
    0x29bfb53: mov    r13,rsi
    0x29bfb56: mov    r14,rdi
    0x29bfb59: mov    rdi,rdx
    0x29bfb5c: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29bfb61: mov    esi,DWORD PTR [r14+0x18]
    0x29bfb65: mov    rdi,rax
    0x29bfb68: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x29bfb6d: test   rax,rax
    0x29bfb70: je     29bfb80
    0x29bfb72: mov    rcx,QWORD PTR [rax]
    0x29bfb75: mov    rdi,rax
    0x29bfb78: call   QWORD PTR [rcx+0x30]
    0x29bfb7b: mov    r12,rax
    0x29bfb7e: jmp    29bfb87
    0x29bfb80: lea    r12,[rip+0x5513d5]        # 2f10f5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3ec>
    0x29bfb87: lea    rsi,[rip+0x58008b]        # 2f3fc19 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x599>
    0x29bfb8e: lea    rbx,[rsp+0x80]
    0x29bfb96: mov    rdi,rbx
    0x29bfb99: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bfb9e: mov    rdi,r13
    0x29bfba1: mov    rsi,rbx
    0x29bfba4: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bfba9: lea    rdi,[rsp+0x80]
    0x29bfbb1: call   1e2f960 <Localization::String::~String()@plt>
    0x29bfbb6: mov    rbx,rsp
    0x29bfbb9: mov    rdi,rbx
    0x29bfbbc: mov    rsi,r15
    0x29bfbbf: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bfbc4: mov    rdi,r13
    0x29bfbc7: mov    rsi,rbx
    0x29bfbca: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bfbcf: mov    rdi,rsp
    0x29bfbd2: call   1e2f960 <Localization::String::~String()@plt>
    0x29bfbd7: mov    rdi,r13
    0x29bfbda: mov    rsi,r12
    0x29bfbdd: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bfbe2: mov    edi,DWORD PTR [r14+0x14]
    0x29bfbe6: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29bfbeb: mov    rdi,rax
    0x29bfbee: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29bfbf3: mov    rdi,rax
    0x29bfbf6: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29bfbfb: mov    rdi,r13
    0x29bfbfe: mov    rsi,rax
    0x29bfc01: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bfc06: mov    al,0x1
    0x29bfc08: add    rsp,0x100
    0x29bfc0f: pop    rbx
    0x29bfc10: pop    r12
    0x29bfc12: pop    r13
    0x29bfc14: pop    r14
    0x29bfc16: pop    r15
    0x29bfc18: ret
    0x29bfc19: mov    rbx,rax
    0x29bfc1c: mov    rdi,rsp
    0x29bfc1f: jmp    29bfc2c
    0x29bfc21: mov    rbx,rax
    0x29bfc24: lea    rdi,[rsp+0x80]
    0x29bfc2c: call   1e2f960 <Localization::String::~String()@plt>
    0x29bfc31: mov    rdi,rbx
    0x29bfc34: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bfb40";
}
// XP2 pending 0x29bfc40
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_CAPTURED>::SendGossipToAi(GameCore::Player::Instance & viewer) const {
    /* XP2 assembly
    0x29bfc40: push   rbx
    0x29bfc41: mov    rbx,rdi
    0x29bfc44: mov    rdi,rsi
    0x29bfc47: call   1e48680 <GameCore::Player::Instance::GetEspionageAI()@plt>
    0x29bfc4c: mov    edx,DWORD PTR [rbx+0x14]
    0x29bfc4f: lea    rsi,[rbx+0x18]
    0x29bfc53: mov    rdi,rax
    0x29bfc56: pop    rbx
    0x29bfc57: jmp    1ecde80 <GameCore::AI::Espionage::NoteCapturedSpy(GameCore::Player::CityID const&, GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x29bfc40";
}
// XP2 pending 0x29bfd30
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_CAPTURED>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29bfd30: push   r14
    0x29bfd32: push   rbx
    0x29bfd33: push   rax
    0x29bfd34: mov    r14,rsi
    0x29bfd37: mov    rbx,rdi
    0x29bfd3a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29bfd3f: lea    rsi,[rbx+0x14]
    0x29bfd43: mov    rdi,r14
    0x29bfd46: add    rsp,0x8
    0x29bfd4a: pop    rbx
    0x29bfd4b: pop    r14
    0x29bfd4d: jmp    1e2ebe0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::SpyData&)@plt>
    */
    throw "TODO: reconstruct 0x29bfd30";
}
// XP2 pending 0x29bfd60
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_CAPTURED>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29bfd60: push   r14
    0x29bfd62: push   rbx
    0x29bfd63: push   rax
    0x29bfd64: mov    r14,rsi
    0x29bfd67: mov    rbx,rdi
    0x29bfd6a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bfd6f: lea    rsi,[rbx+0x14]
    0x29bfd73: mov    rdi,r14
    0x29bfd76: add    rsp,0x8
    0x29bfd7a: pop    rbx
    0x29bfd7b: pop    r14
    0x29bfd7d: jmp    1f135e0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::SpyData const&)@plt>
    */
    throw "TODO: reconstruct 0x29bfd60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_DISRUPT_ROCKETRY>
// XP2 pending 0x29cc670
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_DISRUPT_ROCKETRY>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cc670: push   rbx
    0x29cc671: mov    rbx,rdi
    0x29cc674: mov    esi,0x2a93ce8d
    0x29cc679: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cc67e: mov    rax,QWORD PTR [rip+0x114214b]        # 3b0e7d0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)714329741>+0x40028>
    0x29cc685: add    rax,0x10
    0x29cc689: mov    QWORD PTR [rbx],rax
    0x29cc68c: pop    rbx
    0x29cc68d: ret
    */
    throw "TODO: reconstruct 0x29cc670";
}
// XP2 pending 0x29cc5d0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_DISRUPT_ROCKETRY>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cc5d0: push   rbx
    0x29cc5d1: mov    eax,esi
    0x29cc5d3: mov    rbx,rdi
    0x29cc5d6: mov    esi,0x2a93ce8d
    0x29cc5db: mov    edx,eax
    0x29cc5dd: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cc5e2: mov    rax,QWORD PTR [rip+0x11421e7]        # 3b0e7d0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)714329741>+0x40028>
    0x29cc5e9: add    rax,0x10
    0x29cc5ed: mov    QWORD PTR [rbx],rax
    0x29cc5f0: pop    rbx
    0x29cc5f1: ret
    */
    throw "TODO: reconstruct 0x29cc5d0";
}
// XP2 pending 0x29cc600
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_DISRUPT_ROCKETRY>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cc600: mov    eax,0xffffffff
    0x29cc605: ret
    */
    throw "TODO: reconstruct 0x29cc600";
}
// XP2 pending 0x29c6c30
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_DISRUPT_ROCKETRY>::GetInstanceType() {
    /* XP2 assembly
    0x29c6c30: mov    eax,0x2a93ce8d
    0x29c6c35: ret
    */
    throw "TODO: reconstruct 0x29c6c30";
}
// XP2 pending 0x29c6c40
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_DISRUPT_ROCKETRY>::CreateBase() {
    /* XP2 assembly
    0x29c6c40: push   rbx
    0x29c6c41: mov    edi,0x28
    0x29c6c46: call   1e72570 <operator new(unsigned long)@plt>
    0x29c6c4b: mov    rbx,rax
    0x29c6c4e: mov    rdi,rbx
    0x29c6c51: call   1ea8190 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)714329741>::OccurrenceInstance()@plt>
    0x29c6c56: mov    rax,rbx
    0x29c6c59: pop    rbx
    0x29c6c5a: ret
    */
    throw "TODO: reconstruct 0x29c6c40";
}
// XP2 pending 0x29c6b90
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_DISRUPT_ROCKETRY> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_DISRUPT_ROCKETRY>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c6b90: push   rbp
    0x29c6b91: push   rbx
    0x29c6b92: push   rax
    0x29c6b93: mov    ebp,edi
    0x29c6b95: mov    edi,0x28
    0x29c6b9a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c6b9f: mov    rbx,rax
    0x29c6ba2: mov    rdi,rbx
    0x29c6ba5: mov    esi,ebp
    0x29c6ba7: call   1dfe450 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)714329741>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c6bac: mov    rax,rbx
    0x29c6baf: add    rsp,0x8
    0x29c6bb3: pop    rbx
    0x29c6bb4: pop    rbp
    0x29c6bb5: ret
    */
    throw "TODO: reconstruct 0x29c6b90";
}
// XP2 pending 0x29bfe70
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_DISRUPT_ROCKETRY>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bfe70: push   r15
    0x29bfe72: push   r14
    0x29bfe74: push   r13
    0x29bfe76: push   r12
    0x29bfe78: push   rbx
    0x29bfe79: sub    rsp,0x180
    0x29bfe80: mov    r15,rcx
    0x29bfe83: mov    r12,rsi
    0x29bfe86: mov    rbx,rdi
    0x29bfe89: mov    rdi,rdx
    0x29bfe8c: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29bfe91: mov    esi,DWORD PTR [rbx+0x18]
    0x29bfe94: mov    rdi,rax
    0x29bfe97: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x29bfe9c: test   rax,rax
    0x29bfe9f: je     29bff36
    0x29bfea5: mov    rcx,QWORD PTR [rax]
    0x29bfea8: mov    rdi,rax
    0x29bfeab: call   QWORD PTR [rcx+0x30]
    0x29bfeae: mov    r14,rax
    0x29bfeb1: cmp    BYTE PTR [rbx+0x1c],0x0
    0x29bfeb5: je     29bff47
    0x29bfebb: lea    rsi,[rip+0x57fd6f]        # 2f3fc31 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x5b1>
    0x29bfec2: mov    r13,rsp
    0x29bfec5: mov    rdi,r13
    0x29bfec8: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bfecd: mov    rdi,r12
    0x29bfed0: mov    rsi,r13
    0x29bfed3: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bfed8: mov    rdi,rsp
    0x29bfedb: call   1e2f960 <Localization::String::~String()@plt>
    0x29bfee0: lea    r13,[rsp+0x100]
    0x29bfee8: mov    rdi,r13
    0x29bfeeb: mov    rsi,r15
    0x29bfeee: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bfef3: mov    rdi,r12
    0x29bfef6: mov    rsi,r13
    0x29bfef9: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bfefe: lea    rdi,[rsp+0x100]
    0x29bff06: call   1e2f960 <Localization::String::~String()@plt>
    0x29bff0b: mov    rdi,r12
    0x29bff0e: mov    rsi,r14
    0x29bff11: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bff16: mov    edi,DWORD PTR [rbx+0x14]
    0x29bff19: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29bff1e: mov    rdi,rax
    0x29bff21: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29bff26: mov    rdi,rax
    0x29bff29: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29bff2e: mov    rdi,r12
    0x29bff31: mov    rsi,rax
    0x29bff34: jmp    29bff9d
    0x29bff36: lea    r14,[rip+0x55101f]        # 2f10f5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3ec>
    0x29bff3d: cmp    BYTE PTR [rbx+0x1c],0x0
    0x29bff41: jne    29bfebb
    0x29bff47: lea    rsi,[rip+0x57fd0c]        # 2f3fc5a <typeinfo name for GameCore::Game::Gossip::Occurrence+0x5da>
    0x29bff4e: mov    rbx,rsp
    0x29bff51: mov    rdi,rbx
    0x29bff54: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bff59: mov    rdi,r12
    0x29bff5c: mov    rsi,rbx
    0x29bff5f: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bff64: mov    rdi,rsp
    0x29bff67: call   1e2f960 <Localization::String::~String()@plt>
    0x29bff6c: lea    rbx,[rsp+0x80]
    0x29bff74: mov    rdi,rbx
    0x29bff77: mov    rsi,r15
    0x29bff7a: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bff7f: mov    rdi,r12
    0x29bff82: mov    rsi,rbx
    0x29bff85: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bff8a: lea    rdi,[rsp+0x80]
    0x29bff92: call   1e2f960 <Localization::String::~String()@plt>
    0x29bff97: mov    rdi,r12
    0x29bff9a: mov    rsi,r14
    0x29bff9d: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bffa2: mov    al,0x1
    0x29bffa4: add    rsp,0x180
    0x29bffab: pop    rbx
    0x29bffac: pop    r12
    0x29bffae: pop    r13
    0x29bffb0: pop    r14
    0x29bffb2: pop    r15
    0x29bffb4: ret
    0x29bffb5: mov    rbx,rax
    0x29bffb8: lea    rdi,[rsp+0x80]
    0x29bffc0: jmp    29bffd7
    0x29bffc2: jmp    29bffd1
    0x29bffc4: mov    rbx,rax
    0x29bffc7: lea    rdi,[rsp+0x100]
    0x29bffcf: jmp    29bffd7
    0x29bffd1: mov    rbx,rax
    0x29bffd4: mov    rdi,rsp
    0x29bffd7: call   1e2f960 <Localization::String::~String()@plt>
    0x29bffdc: mov    rdi,rbx
    0x29bffdf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bfe70";
}
// XP2 pending 0x29bfff0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_DISRUPT_ROCKETRY>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29bfff0: ret
    */
    throw "TODO: reconstruct 0x29bfff0";
}
// XP2 pending 0x29c00d0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_DISRUPT_ROCKETRY>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29c00d0: push   r14
    0x29c00d2: push   rbx
    0x29c00d3: push   rax
    0x29c00d4: mov    r14,rsi
    0x29c00d7: mov    rbx,rdi
    0x29c00da: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29c00df: lea    rsi,[rbx+0x14]
    0x29c00e3: mov    rdi,r14
    0x29c00e6: add    rsp,0x8
    0x29c00ea: pop    rbx
    0x29c00eb: pop    r14
    0x29c00ed: jmp    1e2ebe0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::SpyData&)@plt>
    */
    throw "TODO: reconstruct 0x29c00d0";
}
// XP2 pending 0x29c0100
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_DISRUPT_ROCKETRY>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29c0100: push   r14
    0x29c0102: push   rbx
    0x29c0103: push   rax
    0x29c0104: mov    r14,rsi
    0x29c0107: mov    rbx,rdi
    0x29c010a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29c010f: lea    rsi,[rbx+0x14]
    0x29c0113: mov    rdi,r14
    0x29c0116: add    rsp,0x8
    0x29c011a: pop    rbx
    0x29c011b: pop    r14
    0x29c011d: jmp    1f135e0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::SpyData const&)@plt>
    */
    throw "TODO: reconstruct 0x29c0100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_FOMENT_UNREST>
// XP2 pending 0x29cc730
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_FOMENT_UNREST>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cc730: push   rbx
    0x29cc731: mov    rbx,rdi
    0x29cc734: mov    esi,0x7621fc0a
    0x29cc739: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cc73e: mov    rax,QWORD PTR [rip+0x11458cb]        # 3b12010 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)1981938698>+0x437c8>
    0x29cc745: add    rax,0x10
    0x29cc749: mov    QWORD PTR [rbx],rax
    0x29cc74c: pop    rbx
    0x29cc74d: ret
    */
    throw "TODO: reconstruct 0x29cc730";
}
// XP2 pending 0x29cc690
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_FOMENT_UNREST>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cc690: push   rbx
    0x29cc691: mov    eax,esi
    0x29cc693: mov    rbx,rdi
    0x29cc696: mov    esi,0x7621fc0a
    0x29cc69b: mov    edx,eax
    0x29cc69d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cc6a2: mov    rax,QWORD PTR [rip+0x1145967]        # 3b12010 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)1981938698>+0x437c8>
    0x29cc6a9: add    rax,0x10
    0x29cc6ad: mov    QWORD PTR [rbx],rax
    0x29cc6b0: pop    rbx
    0x29cc6b1: ret
    */
    throw "TODO: reconstruct 0x29cc690";
}
// XP2 pending 0x29cc6c0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_FOMENT_UNREST>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cc6c0: mov    eax,0xffffffff
    0x29cc6c5: ret
    */
    throw "TODO: reconstruct 0x29cc6c0";
}
// XP2 pending 0x29c6d00
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_FOMENT_UNREST>::GetInstanceType() {
    /* XP2 assembly
    0x29c6d00: mov    eax,0x7621fc0a
    0x29c6d05: ret
    */
    throw "TODO: reconstruct 0x29c6d00";
}
// XP2 pending 0x29c6d10
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_FOMENT_UNREST>::CreateBase() {
    /* XP2 assembly
    0x29c6d10: push   rbx
    0x29c6d11: mov    edi,0x28
    0x29c6d16: call   1e72570 <operator new(unsigned long)@plt>
    0x29c6d1b: mov    rbx,rax
    0x29c6d1e: mov    rdi,rbx
    0x29c6d21: call   1f64140 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)1981938698>::OccurrenceInstance()@plt>
    0x29c6d26: mov    rax,rbx
    0x29c6d29: pop    rbx
    0x29c6d2a: ret
    */
    throw "TODO: reconstruct 0x29c6d10";
}
// XP2 pending 0x29c6c60
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_FOMENT_UNREST> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_FOMENT_UNREST>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c6c60: push   rbp
    0x29c6c61: push   rbx
    0x29c6c62: push   rax
    0x29c6c63: mov    ebp,edi
    0x29c6c65: mov    edi,0x28
    0x29c6c6a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c6c6f: mov    rbx,rax
    0x29c6c72: mov    rdi,rbx
    0x29c6c75: mov    esi,ebp
    0x29c6c77: call   1f469e0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)1981938698>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c6c7c: mov    rax,rbx
    0x29c6c7f: add    rsp,0x8
    0x29c6c83: pop    rbx
    0x29c6c84: pop    rbp
    0x29c6c85: ret
    */
    throw "TODO: reconstruct 0x29c6c60";
}
// XP2 pending 0x29c0210
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_FOMENT_UNREST>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29c0210: push   r15
    0x29c0212: push   r14
    0x29c0214: push   r13
    0x29c0216: push   r12
    0x29c0218: push   rbx
    0x29c0219: sub    rsp,0x180
    0x29c0220: mov    r15,rcx
    0x29c0223: mov    r12,rsi
    0x29c0226: mov    rbx,rdi
    0x29c0229: mov    rdi,rdx
    0x29c022c: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29c0231: mov    esi,DWORD PTR [rbx+0x18]
    0x29c0234: mov    rdi,rax
    0x29c0237: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x29c023c: test   rax,rax
    0x29c023f: je     29c02d6
    0x29c0245: mov    rcx,QWORD PTR [rax]
    0x29c0248: mov    rdi,rax
    0x29c024b: call   QWORD PTR [rcx+0x30]
    0x29c024e: mov    r14,rax
    0x29c0251: cmp    BYTE PTR [rbx+0x1c],0x0
    0x29c0255: je     29c02e7
    0x29c025b: lea    rsi,[rip+0x57fa23]        # 2f3fc85 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x605>
    0x29c0262: mov    r13,rsp
    0x29c0265: mov    rdi,r13
    0x29c0268: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c026d: mov    rdi,r12
    0x29c0270: mov    rsi,r13
    0x29c0273: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c0278: mov    rdi,rsp
    0x29c027b: call   1e2f960 <Localization::String::~String()@plt>
    0x29c0280: lea    r13,[rsp+0x100]
    0x29c0288: mov    rdi,r13
    0x29c028b: mov    rsi,r15
    0x29c028e: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c0293: mov    rdi,r12
    0x29c0296: mov    rsi,r13
    0x29c0299: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c029e: lea    rdi,[rsp+0x100]
    0x29c02a6: call   1e2f960 <Localization::String::~String()@plt>
    0x29c02ab: mov    rdi,r12
    0x29c02ae: mov    rsi,r14
    0x29c02b1: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29c02b6: mov    edi,DWORD PTR [rbx+0x14]
    0x29c02b9: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29c02be: mov    rdi,rax
    0x29c02c1: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29c02c6: mov    rdi,rax
    0x29c02c9: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29c02ce: mov    rdi,r12
    0x29c02d1: mov    rsi,rax
    0x29c02d4: jmp    29c033d
    0x29c02d6: lea    r14,[rip+0x550c7f]        # 2f10f5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3ec>
    0x29c02dd: cmp    BYTE PTR [rbx+0x1c],0x0
    0x29c02e1: jne    29c025b
    0x29c02e7: lea    rsi,[rip+0x57f9bd]        # 2f3fcab <typeinfo name for GameCore::Game::Gossip::Occurrence+0x62b>
    0x29c02ee: mov    rbx,rsp
    0x29c02f1: mov    rdi,rbx
    0x29c02f4: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c02f9: mov    rdi,r12
    0x29c02fc: mov    rsi,rbx
    0x29c02ff: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c0304: mov    rdi,rsp
    0x29c0307: call   1e2f960 <Localization::String::~String()@plt>
    0x29c030c: lea    rbx,[rsp+0x80]
    0x29c0314: mov    rdi,rbx
    0x29c0317: mov    rsi,r15
    0x29c031a: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c031f: mov    rdi,r12
    0x29c0322: mov    rsi,rbx
    0x29c0325: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c032a: lea    rdi,[rsp+0x80]
    0x29c0332: call   1e2f960 <Localization::String::~String()@plt>
    0x29c0337: mov    rdi,r12
    0x29c033a: mov    rsi,r14
    0x29c033d: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29c0342: mov    al,0x1
    0x29c0344: add    rsp,0x180
    0x29c034b: pop    rbx
    0x29c034c: pop    r12
    0x29c034e: pop    r13
    0x29c0350: pop    r14
    0x29c0352: pop    r15
    0x29c0354: ret
    0x29c0355: mov    rbx,rax
    0x29c0358: lea    rdi,[rsp+0x80]
    0x29c0360: jmp    29c0377
    0x29c0362: jmp    29c0371
    0x29c0364: mov    rbx,rax
    0x29c0367: lea    rdi,[rsp+0x100]
    0x29c036f: jmp    29c0377
    0x29c0371: mov    rbx,rax
    0x29c0374: mov    rdi,rsp
    0x29c0377: call   1e2f960 <Localization::String::~String()@plt>
    0x29c037c: mov    rdi,rbx
    0x29c037f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c0210";
}
// XP2 pending 0x29c0390
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_FOMENT_UNREST>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29c0390: ret
    */
    throw "TODO: reconstruct 0x29c0390";
}
// XP2 pending 0x29c0470
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_FOMENT_UNREST>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29c0470: push   r14
    0x29c0472: push   rbx
    0x29c0473: push   rax
    0x29c0474: mov    r14,rsi
    0x29c0477: mov    rbx,rdi
    0x29c047a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29c047f: lea    rsi,[rbx+0x14]
    0x29c0483: mov    rdi,r14
    0x29c0486: add    rsp,0x8
    0x29c048a: pop    rbx
    0x29c048b: pop    r14
    0x29c048d: jmp    1e2ebe0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::SpyData&)@plt>
    */
    throw "TODO: reconstruct 0x29c0470";
}
// XP2 pending 0x29c04a0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_FOMENT_UNREST>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29c04a0: push   r14
    0x29c04a2: push   rbx
    0x29c04a3: push   rax
    0x29c04a4: mov    r14,rsi
    0x29c04a7: mov    rbx,rdi
    0x29c04aa: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29c04af: lea    rsi,[rbx+0x14]
    0x29c04b3: mov    rdi,r14
    0x29c04b6: add    rsp,0x8
    0x29c04ba: pop    rbx
    0x29c04bb: pop    r14
    0x29c04bd: jmp    1f135e0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::SpyData const&)@plt>
    */
    throw "TODO: reconstruct 0x29c04a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_GREAT_WORK_HEIST>
// XP2 pending 0x29cc7f0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_GREAT_WORK_HEIST>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cc7f0: push   rbx
    0x29cc7f1: mov    rbx,rdi
    0x29cc7f4: mov    esi,0xf5755e27
    0x29cc7f9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cc7fe: mov    rax,QWORD PTR [rip+0x113a383]        # 3b06b88 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)4118109735>+0x382a0>
    0x29cc805: add    rax,0x10
    0x29cc809: mov    QWORD PTR [rbx],rax
    0x29cc80c: pop    rbx
    0x29cc80d: ret
    */
    throw "TODO: reconstruct 0x29cc7f0";
}
// XP2 pending 0x29cc750
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_GREAT_WORK_HEIST>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cc750: push   rbx
    0x29cc751: mov    eax,esi
    0x29cc753: mov    rbx,rdi
    0x29cc756: mov    esi,0xf5755e27
    0x29cc75b: mov    edx,eax
    0x29cc75d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cc762: mov    rax,QWORD PTR [rip+0x113a41f]        # 3b06b88 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)4118109735>+0x382a0>
    0x29cc769: add    rax,0x10
    0x29cc76d: mov    QWORD PTR [rbx],rax
    0x29cc770: pop    rbx
    0x29cc771: ret
    */
    throw "TODO: reconstruct 0x29cc750";
}
// XP2 pending 0x29cc780
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_GREAT_WORK_HEIST>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cc780: mov    eax,0xffffffff
    0x29cc785: ret
    */
    throw "TODO: reconstruct 0x29cc780";
}
// XP2 pending 0x29c6dd0
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_GREAT_WORK_HEIST>::GetInstanceType() {
    /* XP2 assembly
    0x29c6dd0: mov    eax,0xf5755e27
    0x29c6dd5: ret
    */
    throw "TODO: reconstruct 0x29c6dd0";
}
// XP2 pending 0x29c6de0
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_GREAT_WORK_HEIST>::CreateBase() {
    /* XP2 assembly
    0x29c6de0: push   rbx
    0x29c6de1: mov    edi,0x28
    0x29c6de6: call   1e72570 <operator new(unsigned long)@plt>
    0x29c6deb: mov    rbx,rax
    0x29c6dee: mov    rdi,rbx
    0x29c6df1: call   1f876b0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)4118109735>::OccurrenceInstance()@plt>
    0x29c6df6: mov    rax,rbx
    0x29c6df9: pop    rbx
    0x29c6dfa: ret
    */
    throw "TODO: reconstruct 0x29c6de0";
}
// XP2 pending 0x29c6d30
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_GREAT_WORK_HEIST> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_GREAT_WORK_HEIST>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c6d30: push   rbp
    0x29c6d31: push   rbx
    0x29c6d32: push   rax
    0x29c6d33: mov    ebp,edi
    0x29c6d35: mov    edi,0x28
    0x29c6d3a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c6d3f: mov    rbx,rax
    0x29c6d42: mov    rdi,rbx
    0x29c6d45: mov    esi,ebp
    0x29c6d47: call   1f2f130 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)4118109735>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c6d4c: mov    rax,rbx
    0x29c6d4f: add    rsp,0x8
    0x29c6d53: pop    rbx
    0x29c6d54: pop    rbp
    0x29c6d55: ret
    */
    throw "TODO: reconstruct 0x29c6d30";
}
// XP2 pending 0x29c05b0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_GREAT_WORK_HEIST>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29c05b0: push   r15
    0x29c05b2: push   r14
    0x29c05b4: push   r13
    0x29c05b6: push   r12
    0x29c05b8: push   rbx
    0x29c05b9: sub    rsp,0x180
    0x29c05c0: mov    r15,rcx
    0x29c05c3: mov    r12,rsi
    0x29c05c6: mov    rbx,rdi
    0x29c05c9: mov    rdi,rdx
    0x29c05cc: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29c05d1: mov    esi,DWORD PTR [rbx+0x18]
    0x29c05d4: mov    rdi,rax
    0x29c05d7: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x29c05dc: test   rax,rax
    0x29c05df: je     29c0676
    0x29c05e5: mov    rcx,QWORD PTR [rax]
    0x29c05e8: mov    rdi,rax
    0x29c05eb: call   QWORD PTR [rcx+0x30]
    0x29c05ee: mov    r14,rax
    0x29c05f1: cmp    BYTE PTR [rbx+0x1c],0x0
    0x29c05f5: je     29c0687
    0x29c05fb: lea    rsi,[rip+0x57f6d1]        # 2f3fcd3 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x653>
    0x29c0602: mov    r13,rsp
    0x29c0605: mov    rdi,r13
    0x29c0608: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c060d: mov    rdi,r12
    0x29c0610: mov    rsi,r13
    0x29c0613: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c0618: mov    rdi,rsp
    0x29c061b: call   1e2f960 <Localization::String::~String()@plt>
    0x29c0620: lea    r13,[rsp+0x100]
    0x29c0628: mov    rdi,r13
    0x29c062b: mov    rsi,r15
    0x29c062e: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c0633: mov    rdi,r12
    0x29c0636: mov    rsi,r13
    0x29c0639: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c063e: lea    rdi,[rsp+0x100]
    0x29c0646: call   1e2f960 <Localization::String::~String()@plt>
    0x29c064b: mov    rdi,r12
    0x29c064e: mov    rsi,r14
    0x29c0651: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29c0656: mov    edi,DWORD PTR [rbx+0x14]
    0x29c0659: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29c065e: mov    rdi,rax
    0x29c0661: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29c0666: mov    rdi,rax
    0x29c0669: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29c066e: mov    rdi,r12
    0x29c0671: mov    rsi,rax
    0x29c0674: jmp    29c06dd
    0x29c0676: lea    r14,[rip+0x5508df]        # 2f10f5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3ec>
    0x29c067d: cmp    BYTE PTR [rbx+0x1c],0x0
    0x29c0681: jne    29c05fb
    0x29c0687: lea    rsi,[rip+0x57f66e]        # 2f3fcfc <typeinfo name for GameCore::Game::Gossip::Occurrence+0x67c>
    0x29c068e: mov    rbx,rsp
    0x29c0691: mov    rdi,rbx
    0x29c0694: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c0699: mov    rdi,r12
    0x29c069c: mov    rsi,rbx
    0x29c069f: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c06a4: mov    rdi,rsp
    0x29c06a7: call   1e2f960 <Localization::String::~String()@plt>
    0x29c06ac: lea    rbx,[rsp+0x80]
    0x29c06b4: mov    rdi,rbx
    0x29c06b7: mov    rsi,r15
    0x29c06ba: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c06bf: mov    rdi,r12
    0x29c06c2: mov    rsi,rbx
    0x29c06c5: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c06ca: lea    rdi,[rsp+0x80]
    0x29c06d2: call   1e2f960 <Localization::String::~String()@plt>
    0x29c06d7: mov    rdi,r12
    0x29c06da: mov    rsi,r14
    0x29c06dd: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29c06e2: mov    al,0x1
    0x29c06e4: add    rsp,0x180
    0x29c06eb: pop    rbx
    0x29c06ec: pop    r12
    0x29c06ee: pop    r13
    0x29c06f0: pop    r14
    0x29c06f2: pop    r15
    0x29c06f4: ret
    0x29c06f5: mov    rbx,rax
    0x29c06f8: lea    rdi,[rsp+0x80]
    0x29c0700: jmp    29c0717
    0x29c0702: jmp    29c0711
    0x29c0704: mov    rbx,rax
    0x29c0707: lea    rdi,[rsp+0x100]
    0x29c070f: jmp    29c0717
    0x29c0711: mov    rbx,rax
    0x29c0714: mov    rdi,rsp
    0x29c0717: call   1e2f960 <Localization::String::~String()@plt>
    0x29c071c: mov    rdi,rbx
    0x29c071f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c05b0";
}
// XP2 pending 0x29c0730
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_GREAT_WORK_HEIST>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29c0730: ret
    */
    throw "TODO: reconstruct 0x29c0730";
}
// XP2 pending 0x29c0810
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_GREAT_WORK_HEIST>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29c0810: push   r14
    0x29c0812: push   rbx
    0x29c0813: push   rax
    0x29c0814: mov    r14,rsi
    0x29c0817: mov    rbx,rdi
    0x29c081a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29c081f: lea    rsi,[rbx+0x14]
    0x29c0823: mov    rdi,r14
    0x29c0826: add    rsp,0x8
    0x29c082a: pop    rbx
    0x29c082b: pop    r14
    0x29c082d: jmp    1e2ebe0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::SpyData&)@plt>
    */
    throw "TODO: reconstruct 0x29c0810";
}
// XP2 pending 0x29c0840
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_GREAT_WORK_HEIST>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29c0840: push   r14
    0x29c0842: push   rbx
    0x29c0843: push   rax
    0x29c0844: mov    r14,rsi
    0x29c0847: mov    rbx,rdi
    0x29c084a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29c084f: lea    rsi,[rbx+0x14]
    0x29c0853: mov    rdi,r14
    0x29c0856: add    rsp,0x8
    0x29c085a: pop    rbx
    0x29c085b: pop    r14
    0x29c085d: jmp    1f135e0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::SpyData const&)@plt>
    */
    throw "TODO: reconstruct 0x29c0840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_NEUTRALIZE_GOVERNOR>
// XP2 pending 0x29cc8b0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_NEUTRALIZE_GOVERNOR>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cc8b0: push   rbx
    0x29cc8b1: mov    rbx,rdi
    0x29cc8b4: mov    esi,0xf905c756
    0x29cc8b9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cc8be: mov    rax,QWORD PTR [rip+0x113a0db]        # 3b069a0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)4177905494>+0x38018>
    0x29cc8c5: add    rax,0x10
    0x29cc8c9: mov    QWORD PTR [rbx],rax
    0x29cc8cc: pop    rbx
    0x29cc8cd: ret
    */
    throw "TODO: reconstruct 0x29cc8b0";
}
// XP2 pending 0x29cc810
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_NEUTRALIZE_GOVERNOR>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cc810: push   rbx
    0x29cc811: mov    eax,esi
    0x29cc813: mov    rbx,rdi
    0x29cc816: mov    esi,0xf905c756
    0x29cc81b: mov    edx,eax
    0x29cc81d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cc822: mov    rax,QWORD PTR [rip+0x113a177]        # 3b069a0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)4177905494>+0x38018>
    0x29cc829: add    rax,0x10
    0x29cc82d: mov    QWORD PTR [rbx],rax
    0x29cc830: pop    rbx
    0x29cc831: ret
    */
    throw "TODO: reconstruct 0x29cc810";
}
// XP2 pending 0x29cc840
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_NEUTRALIZE_GOVERNOR>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cc840: mov    eax,0xffffffff
    0x29cc845: ret
    */
    throw "TODO: reconstruct 0x29cc840";
}
// XP2 pending 0x29c6ea0
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_NEUTRALIZE_GOVERNOR>::GetInstanceType() {
    /* XP2 assembly
    0x29c6ea0: mov    eax,0xf905c756
    0x29c6ea5: ret
    */
    throw "TODO: reconstruct 0x29c6ea0";
}
// XP2 pending 0x29c6eb0
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_NEUTRALIZE_GOVERNOR>::CreateBase() {
    /* XP2 assembly
    0x29c6eb0: push   rbx
    0x29c6eb1: mov    edi,0x28
    0x29c6eb6: call   1e72570 <operator new(unsigned long)@plt>
    0x29c6ebb: mov    rbx,rax
    0x29c6ebe: mov    rdi,rbx
    0x29c6ec1: call   1e5b950 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)4177905494>::OccurrenceInstance()@plt>
    0x29c6ec6: mov    rax,rbx
    0x29c6ec9: pop    rbx
    0x29c6eca: ret
    */
    throw "TODO: reconstruct 0x29c6eb0";
}
// XP2 pending 0x29c6e00
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_NEUTRALIZE_GOVERNOR> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_NEUTRALIZE_GOVERNOR>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c6e00: push   rbp
    0x29c6e01: push   rbx
    0x29c6e02: push   rax
    0x29c6e03: mov    ebp,edi
    0x29c6e05: mov    edi,0x28
    0x29c6e0a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c6e0f: mov    rbx,rax
    0x29c6e12: mov    rdi,rbx
    0x29c6e15: mov    esi,ebp
    0x29c6e17: call   1f10360 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)4177905494>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c6e1c: mov    rax,rbx
    0x29c6e1f: add    rsp,0x8
    0x29c6e23: pop    rbx
    0x29c6e24: pop    rbp
    0x29c6e25: ret
    */
    throw "TODO: reconstruct 0x29c6e00";
}
// XP2 pending 0x29c0950
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_NEUTRALIZE_GOVERNOR>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29c0950: push   r15
    0x29c0952: push   r14
    0x29c0954: push   r13
    0x29c0956: push   r12
    0x29c0958: push   rbx
    0x29c0959: sub    rsp,0x180
    0x29c0960: mov    r15,rcx
    0x29c0963: mov    r12,rsi
    0x29c0966: mov    rbx,rdi
    0x29c0969: mov    rdi,rdx
    0x29c096c: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29c0971: mov    esi,DWORD PTR [rbx+0x18]
    0x29c0974: mov    rdi,rax
    0x29c0977: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x29c097c: test   rax,rax
    0x29c097f: je     29c0a16
    0x29c0985: mov    rcx,QWORD PTR [rax]
    0x29c0988: mov    rdi,rax
    0x29c098b: call   QWORD PTR [rcx+0x30]
    0x29c098e: mov    r14,rax
    0x29c0991: cmp    BYTE PTR [rbx+0x1c],0x0
    0x29c0995: je     29c0a27
    0x29c099b: lea    rsi,[rip+0x57f385]        # 2f3fd27 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x6a7>
    0x29c09a2: mov    r13,rsp
    0x29c09a5: mov    rdi,r13
    0x29c09a8: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c09ad: mov    rdi,r12
    0x29c09b0: mov    rsi,r13
    0x29c09b3: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c09b8: mov    rdi,rsp
    0x29c09bb: call   1e2f960 <Localization::String::~String()@plt>
    0x29c09c0: lea    r13,[rsp+0x100]
    0x29c09c8: mov    rdi,r13
    0x29c09cb: mov    rsi,r15
    0x29c09ce: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c09d3: mov    rdi,r12
    0x29c09d6: mov    rsi,r13
    0x29c09d9: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c09de: lea    rdi,[rsp+0x100]
    0x29c09e6: call   1e2f960 <Localization::String::~String()@plt>
    0x29c09eb: mov    rdi,r12
    0x29c09ee: mov    rsi,r14
    0x29c09f1: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29c09f6: mov    edi,DWORD PTR [rbx+0x14]
    0x29c09f9: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29c09fe: mov    rdi,rax
    0x29c0a01: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29c0a06: mov    rdi,rax
    0x29c0a09: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29c0a0e: mov    rdi,r12
    0x29c0a11: mov    rsi,rax
    0x29c0a14: jmp    29c0a7d
    0x29c0a16: lea    r14,[rip+0x55053f]        # 2f10f5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3ec>
    0x29c0a1d: cmp    BYTE PTR [rbx+0x1c],0x0
    0x29c0a21: jne    29c099b
    0x29c0a27: lea    rsi,[rip+0x57f325]        # 2f3fd53 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x6d3>
    0x29c0a2e: mov    rbx,rsp
    0x29c0a31: mov    rdi,rbx
    0x29c0a34: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c0a39: mov    rdi,r12
    0x29c0a3c: mov    rsi,rbx
    0x29c0a3f: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c0a44: mov    rdi,rsp
    0x29c0a47: call   1e2f960 <Localization::String::~String()@plt>
    0x29c0a4c: lea    rbx,[rsp+0x80]
    0x29c0a54: mov    rdi,rbx
    0x29c0a57: mov    rsi,r15
    0x29c0a5a: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c0a5f: mov    rdi,r12
    0x29c0a62: mov    rsi,rbx
    0x29c0a65: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c0a6a: lea    rdi,[rsp+0x80]
    0x29c0a72: call   1e2f960 <Localization::String::~String()@plt>
    0x29c0a77: mov    rdi,r12
    0x29c0a7a: mov    rsi,r14
    0x29c0a7d: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29c0a82: mov    al,0x1
    0x29c0a84: add    rsp,0x180
    0x29c0a8b: pop    rbx
    0x29c0a8c: pop    r12
    0x29c0a8e: pop    r13
    0x29c0a90: pop    r14
    0x29c0a92: pop    r15
    0x29c0a94: ret
    0x29c0a95: mov    rbx,rax
    0x29c0a98: lea    rdi,[rsp+0x80]
    0x29c0aa0: jmp    29c0ab7
    0x29c0aa2: jmp    29c0ab1
    0x29c0aa4: mov    rbx,rax
    0x29c0aa7: lea    rdi,[rsp+0x100]
    0x29c0aaf: jmp    29c0ab7
    0x29c0ab1: mov    rbx,rax
    0x29c0ab4: mov    rdi,rsp
    0x29c0ab7: call   1e2f960 <Localization::String::~String()@plt>
    0x29c0abc: mov    rdi,rbx
    0x29c0abf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c0950";
}
// XP2 pending 0x29c0ad0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_NEUTRALIZE_GOVERNOR>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29c0ad0: ret
    */
    throw "TODO: reconstruct 0x29c0ad0";
}
// XP2 pending 0x29c0bb0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_NEUTRALIZE_GOVERNOR>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29c0bb0: push   r14
    0x29c0bb2: push   rbx
    0x29c0bb3: push   rax
    0x29c0bb4: mov    r14,rsi
    0x29c0bb7: mov    rbx,rdi
    0x29c0bba: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29c0bbf: lea    rsi,[rbx+0x14]
    0x29c0bc3: mov    rdi,r14
    0x29c0bc6: add    rsp,0x8
    0x29c0bca: pop    rbx
    0x29c0bcb: pop    r14
    0x29c0bcd: jmp    1e2ebe0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::SpyData&)@plt>
    */
    throw "TODO: reconstruct 0x29c0bb0";
}
// XP2 pending 0x29c0be0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_NEUTRALIZE_GOVERNOR>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29c0be0: push   r14
    0x29c0be2: push   rbx
    0x29c0be3: push   rax
    0x29c0be4: mov    r14,rsi
    0x29c0be7: mov    rbx,rdi
    0x29c0bea: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29c0bef: lea    rsi,[rbx+0x14]
    0x29c0bf3: mov    rdi,r14
    0x29c0bf6: add    rsp,0x8
    0x29c0bfa: pop    rbx
    0x29c0bfb: pop    r14
    0x29c0bfd: jmp    1f135e0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::SpyData const&)@plt>
    */
    throw "TODO: reconstruct 0x29c0be0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_RECRUIT_PARTISANS>
// XP2 pending 0x29cc970
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_RECRUIT_PARTISANS>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cc970: push   rbx
    0x29cc971: mov    rbx,rdi
    0x29cc974: mov    esi,0xe8448805
    0x29cc979: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cc97e: mov    rax,QWORD PTR [rip+0x114755b]        # 3b13ee0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)3896805381>+0x454b8>
    0x29cc985: add    rax,0x10
    0x29cc989: mov    QWORD PTR [rbx],rax
    0x29cc98c: pop    rbx
    0x29cc98d: ret
    */
    throw "TODO: reconstruct 0x29cc970";
}
// XP2 pending 0x29cc8d0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_RECRUIT_PARTISANS>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cc8d0: push   rbx
    0x29cc8d1: mov    eax,esi
    0x29cc8d3: mov    rbx,rdi
    0x29cc8d6: mov    esi,0xe8448805
    0x29cc8db: mov    edx,eax
    0x29cc8dd: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cc8e2: mov    rax,QWORD PTR [rip+0x11475f7]        # 3b13ee0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)3896805381>+0x454b8>
    0x29cc8e9: add    rax,0x10
    0x29cc8ed: mov    QWORD PTR [rbx],rax
    0x29cc8f0: pop    rbx
    0x29cc8f1: ret
    */
    throw "TODO: reconstruct 0x29cc8d0";
}
// XP2 pending 0x29cc900
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_RECRUIT_PARTISANS>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cc900: mov    eax,0xffffffff
    0x29cc905: ret
    */
    throw "TODO: reconstruct 0x29cc900";
}
// XP2 pending 0x29c6f70
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_RECRUIT_PARTISANS>::GetInstanceType() {
    /* XP2 assembly
    0x29c6f70: mov    eax,0xe8448805
    0x29c6f75: ret
    */
    throw "TODO: reconstruct 0x29c6f70";
}
// XP2 pending 0x29c6f80
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_RECRUIT_PARTISANS>::CreateBase() {
    /* XP2 assembly
    0x29c6f80: push   rbx
    0x29c6f81: mov    edi,0x28
    0x29c6f86: call   1e72570 <operator new(unsigned long)@plt>
    0x29c6f8b: mov    rbx,rax
    0x29c6f8e: mov    rdi,rbx
    0x29c6f91: call   1e837f0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)3896805381>::OccurrenceInstance()@plt>
    0x29c6f96: mov    rax,rbx
    0x29c6f99: pop    rbx
    0x29c6f9a: ret
    */
    throw "TODO: reconstruct 0x29c6f80";
}
// XP2 pending 0x29c6ed0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_RECRUIT_PARTISANS> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_RECRUIT_PARTISANS>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c6ed0: push   rbp
    0x29c6ed1: push   rbx
    0x29c6ed2: push   rax
    0x29c6ed3: mov    ebp,edi
    0x29c6ed5: mov    edi,0x28
    0x29c6eda: call   1e72570 <operator new(unsigned long)@plt>
    0x29c6edf: mov    rbx,rax
    0x29c6ee2: mov    rdi,rbx
    0x29c6ee5: mov    esi,ebp
    0x29c6ee7: call   1e40040 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)3896805381>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c6eec: mov    rax,rbx
    0x29c6eef: add    rsp,0x8
    0x29c6ef3: pop    rbx
    0x29c6ef4: pop    rbp
    0x29c6ef5: ret
    */
    throw "TODO: reconstruct 0x29c6ed0";
}
// XP2 pending 0x29c0cf0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_RECRUIT_PARTISANS>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29c0cf0: push   r15
    0x29c0cf2: push   r14
    0x29c0cf4: push   r13
    0x29c0cf6: push   r12
    0x29c0cf8: push   rbx
    0x29c0cf9: sub    rsp,0x180
    0x29c0d00: mov    r15,rcx
    0x29c0d03: mov    r12,rsi
    0x29c0d06: mov    rbx,rdi
    0x29c0d09: mov    rdi,rdx
    0x29c0d0c: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29c0d11: mov    esi,DWORD PTR [rbx+0x18]
    0x29c0d14: mov    rdi,rax
    0x29c0d17: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x29c0d1c: test   rax,rax
    0x29c0d1f: je     29c0db6
    0x29c0d25: mov    rcx,QWORD PTR [rax]
    0x29c0d28: mov    rdi,rax
    0x29c0d2b: call   QWORD PTR [rcx+0x30]
    0x29c0d2e: mov    r14,rax
    0x29c0d31: cmp    BYTE PTR [rbx+0x1c],0x0
    0x29c0d35: je     29c0dc7
    0x29c0d3b: lea    rsi,[rip+0x57f03f]        # 2f3fd81 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x701>
    0x29c0d42: mov    r13,rsp
    0x29c0d45: mov    rdi,r13
    0x29c0d48: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c0d4d: mov    rdi,r12
    0x29c0d50: mov    rsi,r13
    0x29c0d53: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c0d58: mov    rdi,rsp
    0x29c0d5b: call   1e2f960 <Localization::String::~String()@plt>
    0x29c0d60: lea    r13,[rsp+0x100]
    0x29c0d68: mov    rdi,r13
    0x29c0d6b: mov    rsi,r15
    0x29c0d6e: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c0d73: mov    rdi,r12
    0x29c0d76: mov    rsi,r13
    0x29c0d79: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c0d7e: lea    rdi,[rsp+0x100]
    0x29c0d86: call   1e2f960 <Localization::String::~String()@plt>
    0x29c0d8b: mov    rdi,r12
    0x29c0d8e: mov    rsi,r14
    0x29c0d91: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29c0d96: mov    edi,DWORD PTR [rbx+0x14]
    0x29c0d99: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29c0d9e: mov    rdi,rax
    0x29c0da1: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29c0da6: mov    rdi,rax
    0x29c0da9: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29c0dae: mov    rdi,r12
    0x29c0db1: mov    rsi,rax
    0x29c0db4: jmp    29c0e1d
    0x29c0db6: lea    r14,[rip+0x55019f]        # 2f10f5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3ec>
    0x29c0dbd: cmp    BYTE PTR [rbx+0x1c],0x0
    0x29c0dc1: jne    29c0d3b
    0x29c0dc7: lea    rsi,[rip+0x57efdd]        # 2f3fdab <typeinfo name for GameCore::Game::Gossip::Occurrence+0x72b>
    0x29c0dce: mov    rbx,rsp
    0x29c0dd1: mov    rdi,rbx
    0x29c0dd4: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c0dd9: mov    rdi,r12
    0x29c0ddc: mov    rsi,rbx
    0x29c0ddf: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c0de4: mov    rdi,rsp
    0x29c0de7: call   1e2f960 <Localization::String::~String()@plt>
    0x29c0dec: lea    rbx,[rsp+0x80]
    0x29c0df4: mov    rdi,rbx
    0x29c0df7: mov    rsi,r15
    0x29c0dfa: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c0dff: mov    rdi,r12
    0x29c0e02: mov    rsi,rbx
    0x29c0e05: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c0e0a: lea    rdi,[rsp+0x80]
    0x29c0e12: call   1e2f960 <Localization::String::~String()@plt>
    0x29c0e17: mov    rdi,r12
    0x29c0e1a: mov    rsi,r14
    0x29c0e1d: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29c0e22: mov    al,0x1
    0x29c0e24: add    rsp,0x180
    0x29c0e2b: pop    rbx
    0x29c0e2c: pop    r12
    0x29c0e2e: pop    r13
    0x29c0e30: pop    r14
    0x29c0e32: pop    r15
    0x29c0e34: ret
    0x29c0e35: mov    rbx,rax
    0x29c0e38: lea    rdi,[rsp+0x80]
    0x29c0e40: jmp    29c0e57
    0x29c0e42: jmp    29c0e51
    0x29c0e44: mov    rbx,rax
    0x29c0e47: lea    rdi,[rsp+0x100]
    0x29c0e4f: jmp    29c0e57
    0x29c0e51: mov    rbx,rax
    0x29c0e54: mov    rdi,rsp
    0x29c0e57: call   1e2f960 <Localization::String::~String()@plt>
    0x29c0e5c: mov    rdi,rbx
    0x29c0e5f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c0cf0";
}
// XP2 pending 0x29c0e70
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_RECRUIT_PARTISANS>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29c0e70: ret
    */
    throw "TODO: reconstruct 0x29c0e70";
}
// XP2 pending 0x29c0f50
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_RECRUIT_PARTISANS>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29c0f50: push   r14
    0x29c0f52: push   rbx
    0x29c0f53: push   rax
    0x29c0f54: mov    r14,rsi
    0x29c0f57: mov    rbx,rdi
    0x29c0f5a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29c0f5f: lea    rsi,[rbx+0x14]
    0x29c0f63: mov    rdi,r14
    0x29c0f66: add    rsp,0x8
    0x29c0f6a: pop    rbx
    0x29c0f6b: pop    r14
    0x29c0f6d: jmp    1e2ebe0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::SpyData&)@plt>
    */
    throw "TODO: reconstruct 0x29c0f50";
}
// XP2 pending 0x29c0f80
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_RECRUIT_PARTISANS>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29c0f80: push   r14
    0x29c0f82: push   rbx
    0x29c0f83: push   rax
    0x29c0f84: mov    r14,rsi
    0x29c0f87: mov    rbx,rdi
    0x29c0f8a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29c0f8f: lea    rsi,[rbx+0x14]
    0x29c0f93: mov    rdi,r14
    0x29c0f96: add    rsp,0x8
    0x29c0f9a: pop    rbx
    0x29c0f9b: pop    r14
    0x29c0f9d: jmp    1f135e0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::SpyData const&)@plt>
    */
    throw "TODO: reconstruct 0x29c0f80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SABOTAGE_PRODUCTION>
// XP2 pending 0x29cca30
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SABOTAGE_PRODUCTION>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cca30: push   rbx
    0x29cca31: mov    rbx,rdi
    0x29cca34: mov    esi,0x304eb14e
    0x29cca39: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cca3e: mov    rax,QWORD PTR [rip+0x114a153]        # 3b16b98 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)810463566>+0x480d0>
    0x29cca45: add    rax,0x10
    0x29cca49: mov    QWORD PTR [rbx],rax
    0x29cca4c: pop    rbx
    0x29cca4d: ret
    */
    throw "TODO: reconstruct 0x29cca30";
}
// XP2 pending 0x29cc990
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SABOTAGE_PRODUCTION>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cc990: push   rbx
    0x29cc991: mov    eax,esi
    0x29cc993: mov    rbx,rdi
    0x29cc996: mov    esi,0x304eb14e
    0x29cc99b: mov    edx,eax
    0x29cc99d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cc9a2: mov    rax,QWORD PTR [rip+0x114a1ef]        # 3b16b98 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)810463566>+0x480d0>
    0x29cc9a9: add    rax,0x10
    0x29cc9ad: mov    QWORD PTR [rbx],rax
    0x29cc9b0: pop    rbx
    0x29cc9b1: ret
    */
    throw "TODO: reconstruct 0x29cc990";
}
// XP2 pending 0x29cc9c0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SABOTAGE_PRODUCTION>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cc9c0: mov    eax,0xffffffff
    0x29cc9c5: ret
    */
    throw "TODO: reconstruct 0x29cc9c0";
}
// XP2 pending 0x29c7040
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SABOTAGE_PRODUCTION>::GetInstanceType() {
    /* XP2 assembly
    0x29c7040: mov    eax,0x304eb14e
    0x29c7045: ret
    */
    throw "TODO: reconstruct 0x29c7040";
}
// XP2 pending 0x29c7050
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SABOTAGE_PRODUCTION>::CreateBase() {
    /* XP2 assembly
    0x29c7050: push   rbx
    0x29c7051: mov    edi,0x28
    0x29c7056: call   1e72570 <operator new(unsigned long)@plt>
    0x29c705b: mov    rbx,rax
    0x29c705e: mov    rdi,rbx
    0x29c7061: call   1e048b0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)810463566>::OccurrenceInstance()@plt>
    0x29c7066: mov    rax,rbx
    0x29c7069: pop    rbx
    0x29c706a: ret
    */
    throw "TODO: reconstruct 0x29c7050";
}
// XP2 pending 0x29c6fa0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SABOTAGE_PRODUCTION> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SABOTAGE_PRODUCTION>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c6fa0: push   rbp
    0x29c6fa1: push   rbx
    0x29c6fa2: push   rax
    0x29c6fa3: mov    ebp,edi
    0x29c6fa5: mov    edi,0x28
    0x29c6faa: call   1e72570 <operator new(unsigned long)@plt>
    0x29c6faf: mov    rbx,rax
    0x29c6fb2: mov    rdi,rbx
    0x29c6fb5: mov    esi,ebp
    0x29c6fb7: call   1f868a0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)810463566>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c6fbc: mov    rax,rbx
    0x29c6fbf: add    rsp,0x8
    0x29c6fc3: pop    rbx
    0x29c6fc4: pop    rbp
    0x29c6fc5: ret
    */
    throw "TODO: reconstruct 0x29c6fa0";
}
// XP2 pending 0x29c1090
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SABOTAGE_PRODUCTION>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29c1090: push   r15
    0x29c1092: push   r14
    0x29c1094: push   r13
    0x29c1096: push   r12
    0x29c1098: push   rbx
    0x29c1099: sub    rsp,0x180
    0x29c10a0: mov    r15,rcx
    0x29c10a3: mov    r12,rsi
    0x29c10a6: mov    rbx,rdi
    0x29c10a9: mov    rdi,rdx
    0x29c10ac: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29c10b1: mov    esi,DWORD PTR [rbx+0x18]
    0x29c10b4: mov    rdi,rax
    0x29c10b7: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x29c10bc: test   rax,rax
    0x29c10bf: je     29c1156
    0x29c10c5: mov    rcx,QWORD PTR [rax]
    0x29c10c8: mov    rdi,rax
    0x29c10cb: call   QWORD PTR [rcx+0x30]
    0x29c10ce: mov    r14,rax
    0x29c10d1: cmp    BYTE PTR [rbx+0x1c],0x0
    0x29c10d5: je     29c1167
    0x29c10db: lea    rsi,[rip+0x57ecf5]        # 2f3fdd7 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x757>
    0x29c10e2: mov    r13,rsp
    0x29c10e5: mov    rdi,r13
    0x29c10e8: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c10ed: mov    rdi,r12
    0x29c10f0: mov    rsi,r13
    0x29c10f3: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c10f8: mov    rdi,rsp
    0x29c10fb: call   1e2f960 <Localization::String::~String()@plt>
    0x29c1100: lea    r13,[rsp+0x100]
    0x29c1108: mov    rdi,r13
    0x29c110b: mov    rsi,r15
    0x29c110e: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c1113: mov    rdi,r12
    0x29c1116: mov    rsi,r13
    0x29c1119: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c111e: lea    rdi,[rsp+0x100]
    0x29c1126: call   1e2f960 <Localization::String::~String()@plt>
    0x29c112b: mov    rdi,r12
    0x29c112e: mov    rsi,r14
    0x29c1131: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29c1136: mov    edi,DWORD PTR [rbx+0x14]
    0x29c1139: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29c113e: mov    rdi,rax
    0x29c1141: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29c1146: mov    rdi,rax
    0x29c1149: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29c114e: mov    rdi,r12
    0x29c1151: mov    rsi,rax
    0x29c1154: jmp    29c11bd
    0x29c1156: lea    r14,[rip+0x54fdff]        # 2f10f5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3ec>
    0x29c115d: cmp    BYTE PTR [rbx+0x1c],0x0
    0x29c1161: jne    29c10db
    0x29c1167: lea    rsi,[rip+0x57ec95]        # 2f3fe03 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x783>
    0x29c116e: mov    rbx,rsp
    0x29c1171: mov    rdi,rbx
    0x29c1174: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c1179: mov    rdi,r12
    0x29c117c: mov    rsi,rbx
    0x29c117f: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c1184: mov    rdi,rsp
    0x29c1187: call   1e2f960 <Localization::String::~String()@plt>
    0x29c118c: lea    rbx,[rsp+0x80]
    0x29c1194: mov    rdi,rbx
    0x29c1197: mov    rsi,r15
    0x29c119a: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c119f: mov    rdi,r12
    0x29c11a2: mov    rsi,rbx
    0x29c11a5: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c11aa: lea    rdi,[rsp+0x80]
    0x29c11b2: call   1e2f960 <Localization::String::~String()@plt>
    0x29c11b7: mov    rdi,r12
    0x29c11ba: mov    rsi,r14
    0x29c11bd: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29c11c2: mov    al,0x1
    0x29c11c4: add    rsp,0x180
    0x29c11cb: pop    rbx
    0x29c11cc: pop    r12
    0x29c11ce: pop    r13
    0x29c11d0: pop    r14
    0x29c11d2: pop    r15
    0x29c11d4: ret
    0x29c11d5: mov    rbx,rax
    0x29c11d8: lea    rdi,[rsp+0x80]
    0x29c11e0: jmp    29c11f7
    0x29c11e2: jmp    29c11f1
    0x29c11e4: mov    rbx,rax
    0x29c11e7: lea    rdi,[rsp+0x100]
    0x29c11ef: jmp    29c11f7
    0x29c11f1: mov    rbx,rax
    0x29c11f4: mov    rdi,rsp
    0x29c11f7: call   1e2f960 <Localization::String::~String()@plt>
    0x29c11fc: mov    rdi,rbx
    0x29c11ff: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c1090";
}
// XP2 pending 0x29c1210
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SABOTAGE_PRODUCTION>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29c1210: ret
    */
    throw "TODO: reconstruct 0x29c1210";
}
// XP2 pending 0x29c12f0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SABOTAGE_PRODUCTION>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29c12f0: push   r14
    0x29c12f2: push   rbx
    0x29c12f3: push   rax
    0x29c12f4: mov    r14,rsi
    0x29c12f7: mov    rbx,rdi
    0x29c12fa: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29c12ff: lea    rsi,[rbx+0x14]
    0x29c1303: mov    rdi,r14
    0x29c1306: add    rsp,0x8
    0x29c130a: pop    rbx
    0x29c130b: pop    r14
    0x29c130d: jmp    1e2ebe0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::SpyData&)@plt>
    */
    throw "TODO: reconstruct 0x29c12f0";
}
// XP2 pending 0x29c1320
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SABOTAGE_PRODUCTION>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29c1320: push   r14
    0x29c1322: push   rbx
    0x29c1323: push   rax
    0x29c1324: mov    r14,rsi
    0x29c1327: mov    rbx,rdi
    0x29c132a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29c132f: lea    rsi,[rbx+0x14]
    0x29c1333: mov    rdi,r14
    0x29c1336: add    rsp,0x8
    0x29c133a: pop    rbx
    0x29c133b: pop    r14
    0x29c133d: jmp    1f135e0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::SpyData const&)@plt>
    */
    throw "TODO: reconstruct 0x29c1320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SIPHON_FUNDS>
// XP2 pending 0x29ccaf0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SIPHON_FUNDS>::OccurrenceInstance() {
    /* XP2 assembly
    0x29ccaf0: push   rbx
    0x29ccaf1: mov    rbx,rdi
    0x29ccaf4: mov    esi,0x1d7b233
    0x29ccaf9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29ccafe: mov    rax,QWORD PTR [rip+0x114d84b]        # 3b1a350 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)30913075>+0x4b7e8>
    0x29ccb05: add    rax,0x10
    0x29ccb09: mov    QWORD PTR [rbx],rax
    0x29ccb0c: pop    rbx
    0x29ccb0d: ret
    */
    throw "TODO: reconstruct 0x29ccaf0";
}
// XP2 pending 0x29cca50
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SIPHON_FUNDS>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cca50: push   rbx
    0x29cca51: mov    eax,esi
    0x29cca53: mov    rbx,rdi
    0x29cca56: mov    esi,0x1d7b233
    0x29cca5b: mov    edx,eax
    0x29cca5d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cca62: mov    rax,QWORD PTR [rip+0x114d8e7]        # 3b1a350 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)30913075>+0x4b7e8>
    0x29cca69: add    rax,0x10
    0x29cca6d: mov    QWORD PTR [rbx],rax
    0x29cca70: pop    rbx
    0x29cca71: ret
    */
    throw "TODO: reconstruct 0x29cca50";
}
// XP2 pending 0x29cca80
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SIPHON_FUNDS>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cca80: mov    eax,0xffffffff
    0x29cca85: ret
    */
    throw "TODO: reconstruct 0x29cca80";
}
// XP2 pending 0x29c7110
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SIPHON_FUNDS>::GetInstanceType() {
    /* XP2 assembly
    0x29c7110: mov    eax,0x1d7b233
    0x29c7115: ret
    */
    throw "TODO: reconstruct 0x29c7110";
}
// XP2 pending 0x29c7120
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SIPHON_FUNDS>::CreateBase() {
    /* XP2 assembly
    0x29c7120: push   rbx
    0x29c7121: mov    edi,0x28
    0x29c7126: call   1e72570 <operator new(unsigned long)@plt>
    0x29c712b: mov    rbx,rax
    0x29c712e: mov    rdi,rbx
    0x29c7131: call   1ec9fb0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)30913075>::OccurrenceInstance()@plt>
    0x29c7136: mov    rax,rbx
    0x29c7139: pop    rbx
    0x29c713a: ret
    */
    throw "TODO: reconstruct 0x29c7120";
}
// XP2 pending 0x29c7070
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SIPHON_FUNDS> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SIPHON_FUNDS>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c7070: push   rbp
    0x29c7071: push   rbx
    0x29c7072: push   rax
    0x29c7073: mov    ebp,edi
    0x29c7075: mov    edi,0x28
    0x29c707a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c707f: mov    rbx,rax
    0x29c7082: mov    rdi,rbx
    0x29c7085: mov    esi,ebp
    0x29c7087: call   1f65b80 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)30913075>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c708c: mov    rax,rbx
    0x29c708f: add    rsp,0x8
    0x29c7093: pop    rbx
    0x29c7094: pop    rbp
    0x29c7095: ret
    */
    throw "TODO: reconstruct 0x29c7070";
}
// XP2 pending 0x29c1430
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SIPHON_FUNDS>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29c1430: push   r15
    0x29c1432: push   r14
    0x29c1434: push   r13
    0x29c1436: push   r12
    0x29c1438: push   rbx
    0x29c1439: sub    rsp,0x180
    0x29c1440: mov    r15,rcx
    0x29c1443: mov    r12,rsi
    0x29c1446: mov    rbx,rdi
    0x29c1449: mov    rdi,rdx
    0x29c144c: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29c1451: mov    esi,DWORD PTR [rbx+0x18]
    0x29c1454: mov    rdi,rax
    0x29c1457: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x29c145c: test   rax,rax
    0x29c145f: je     29c14f6
    0x29c1465: mov    rcx,QWORD PTR [rax]
    0x29c1468: mov    rdi,rax
    0x29c146b: call   QWORD PTR [rcx+0x30]
    0x29c146e: mov    r14,rax
    0x29c1471: cmp    BYTE PTR [rbx+0x1c],0x0
    0x29c1475: je     29c1507
    0x29c147b: lea    rsi,[rip+0x57e9af]        # 2f3fe31 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x7b1>
    0x29c1482: mov    r13,rsp
    0x29c1485: mov    rdi,r13
    0x29c1488: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c148d: mov    rdi,r12
    0x29c1490: mov    rsi,r13
    0x29c1493: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c1498: mov    rdi,rsp
    0x29c149b: call   1e2f960 <Localization::String::~String()@plt>
    0x29c14a0: lea    r13,[rsp+0x100]
    0x29c14a8: mov    rdi,r13
    0x29c14ab: mov    rsi,r15
    0x29c14ae: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c14b3: mov    rdi,r12
    0x29c14b6: mov    rsi,r13
    0x29c14b9: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c14be: lea    rdi,[rsp+0x100]
    0x29c14c6: call   1e2f960 <Localization::String::~String()@plt>
    0x29c14cb: mov    rdi,r12
    0x29c14ce: mov    rsi,r14
    0x29c14d1: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29c14d6: mov    edi,DWORD PTR [rbx+0x14]
    0x29c14d9: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29c14de: mov    rdi,rax
    0x29c14e1: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29c14e6: mov    rdi,rax
    0x29c14e9: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29c14ee: mov    rdi,r12
    0x29c14f1: mov    rsi,rax
    0x29c14f4: jmp    29c155d
    0x29c14f6: lea    r14,[rip+0x54fa5f]        # 2f10f5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3ec>
    0x29c14fd: cmp    BYTE PTR [rbx+0x1c],0x0
    0x29c1501: jne    29c147b
    0x29c1507: lea    rsi,[rip+0x57e948]        # 2f3fe56 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x7d6>
    0x29c150e: mov    rbx,rsp
    0x29c1511: mov    rdi,rbx
    0x29c1514: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c1519: mov    rdi,r12
    0x29c151c: mov    rsi,rbx
    0x29c151f: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c1524: mov    rdi,rsp
    0x29c1527: call   1e2f960 <Localization::String::~String()@plt>
    0x29c152c: lea    rbx,[rsp+0x80]
    0x29c1534: mov    rdi,rbx
    0x29c1537: mov    rsi,r15
    0x29c153a: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c153f: mov    rdi,r12
    0x29c1542: mov    rsi,rbx
    0x29c1545: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c154a: lea    rdi,[rsp+0x80]
    0x29c1552: call   1e2f960 <Localization::String::~String()@plt>
    0x29c1557: mov    rdi,r12
    0x29c155a: mov    rsi,r14
    0x29c155d: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29c1562: mov    al,0x1
    0x29c1564: add    rsp,0x180
    0x29c156b: pop    rbx
    0x29c156c: pop    r12
    0x29c156e: pop    r13
    0x29c1570: pop    r14
    0x29c1572: pop    r15
    0x29c1574: ret
    0x29c1575: mov    rbx,rax
    0x29c1578: lea    rdi,[rsp+0x80]
    0x29c1580: jmp    29c1597
    0x29c1582: jmp    29c1591
    0x29c1584: mov    rbx,rax
    0x29c1587: lea    rdi,[rsp+0x100]
    0x29c158f: jmp    29c1597
    0x29c1591: mov    rbx,rax
    0x29c1594: mov    rdi,rsp
    0x29c1597: call   1e2f960 <Localization::String::~String()@plt>
    0x29c159c: mov    rdi,rbx
    0x29c159f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c1430";
}
// XP2 pending 0x29c15b0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SIPHON_FUNDS>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29c15b0: ret
    */
    throw "TODO: reconstruct 0x29c15b0";
}
// XP2 pending 0x29c1690
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SIPHON_FUNDS>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29c1690: push   r14
    0x29c1692: push   rbx
    0x29c1693: push   rax
    0x29c1694: mov    r14,rsi
    0x29c1697: mov    rbx,rdi
    0x29c169a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29c169f: lea    rsi,[rbx+0x14]
    0x29c16a3: mov    rdi,r14
    0x29c16a6: add    rsp,0x8
    0x29c16aa: pop    rbx
    0x29c16ab: pop    r14
    0x29c16ad: jmp    1e2ebe0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::SpyData&)@plt>
    */
    throw "TODO: reconstruct 0x29c1690";
}
// XP2 pending 0x29c16c0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_SIPHON_FUNDS>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29c16c0: push   r14
    0x29c16c2: push   rbx
    0x29c16c3: push   rax
    0x29c16c4: mov    r14,rsi
    0x29c16c7: mov    rbx,rdi
    0x29c16ca: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29c16cf: lea    rsi,[rbx+0x14]
    0x29c16d3: mov    rdi,r14
    0x29c16d6: add    rsp,0x8
    0x29c16da: pop    rbx
    0x29c16db: pop    r14
    0x29c16dd: jmp    1f135e0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::SpyData const&)@plt>
    */
    throw "TODO: reconstruct 0x29c16c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_STEAL_TECH_BOOST>
// XP2 pending 0x29ccbb0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_STEAL_TECH_BOOST>::OccurrenceInstance() {
    /* XP2 assembly
    0x29ccbb0: push   rbx
    0x29ccbb1: mov    rbx,rdi
    0x29ccbb4: mov    esi,0x31edfd0c
    0x29ccbb9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29ccbbe: mov    rax,QWORD PTR [rip+0x1139753]        # 3b06318 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)837680396>+0x37710>
    0x29ccbc5: add    rax,0x10
    0x29ccbc9: mov    QWORD PTR [rbx],rax
    0x29ccbcc: pop    rbx
    0x29ccbcd: ret
    */
    throw "TODO: reconstruct 0x29ccbb0";
}
// XP2 pending 0x29ccb10
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_STEAL_TECH_BOOST>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29ccb10: push   rbx
    0x29ccb11: mov    eax,esi
    0x29ccb13: mov    rbx,rdi
    0x29ccb16: mov    esi,0x31edfd0c
    0x29ccb1b: mov    edx,eax
    0x29ccb1d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29ccb22: mov    rax,QWORD PTR [rip+0x11397ef]        # 3b06318 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)837680396>+0x37710>
    0x29ccb29: add    rax,0x10
    0x29ccb2d: mov    QWORD PTR [rbx],rax
    0x29ccb30: pop    rbx
    0x29ccb31: ret
    */
    throw "TODO: reconstruct 0x29ccb10";
}
// XP2 pending 0x29ccb40
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_STEAL_TECH_BOOST>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29ccb40: mov    eax,0xffffffff
    0x29ccb45: ret
    */
    throw "TODO: reconstruct 0x29ccb40";
}
// XP2 pending 0x29c71e0
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_STEAL_TECH_BOOST>::GetInstanceType() {
    /* XP2 assembly
    0x29c71e0: mov    eax,0x31edfd0c
    0x29c71e5: ret
    */
    throw "TODO: reconstruct 0x29c71e0";
}
// XP2 pending 0x29c71f0
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_STEAL_TECH_BOOST>::CreateBase() {
    /* XP2 assembly
    0x29c71f0: push   rbx
    0x29c71f1: mov    edi,0x28
    0x29c71f6: call   1e72570 <operator new(unsigned long)@plt>
    0x29c71fb: mov    rbx,rax
    0x29c71fe: mov    rdi,rbx
    0x29c7201: call   1e70110 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)837680396>::OccurrenceInstance()@plt>
    0x29c7206: mov    rax,rbx
    0x29c7209: pop    rbx
    0x29c720a: ret
    */
    throw "TODO: reconstruct 0x29c71f0";
}
// XP2 pending 0x29c7140
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_STEAL_TECH_BOOST> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_STEAL_TECH_BOOST>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c7140: push   rbp
    0x29c7141: push   rbx
    0x29c7142: push   rax
    0x29c7143: mov    ebp,edi
    0x29c7145: mov    edi,0x28
    0x29c714a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c714f: mov    rbx,rax
    0x29c7152: mov    rdi,rbx
    0x29c7155: mov    esi,ebp
    0x29c7157: call   1f2dad0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, (GameCore::GossipTypes)837680396>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c715c: mov    rax,rbx
    0x29c715f: add    rsp,0x8
    0x29c7163: pop    rbx
    0x29c7164: pop    rbp
    0x29c7165: ret
    */
    throw "TODO: reconstruct 0x29c7140";
}
// XP2 pending 0x29c17d0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_STEAL_TECH_BOOST>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29c17d0: push   r15
    0x29c17d2: push   r14
    0x29c17d4: push   r13
    0x29c17d6: push   r12
    0x29c17d8: push   rbx
    0x29c17d9: sub    rsp,0x180
    0x29c17e0: mov    r15,rcx
    0x29c17e3: mov    r12,rsi
    0x29c17e6: mov    rbx,rdi
    0x29c17e9: mov    rdi,rdx
    0x29c17ec: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x29c17f1: mov    esi,DWORD PTR [rbx+0x18]
    0x29c17f4: mov    rdi,rax
    0x29c17f7: call   1f68b90 <GameCore::Player::Cities::Find(unsigned int) const@plt>
    0x29c17fc: test   rax,rax
    0x29c17ff: je     29c1896
    0x29c1805: mov    rcx,QWORD PTR [rax]
    0x29c1808: mov    rdi,rax
    0x29c180b: call   QWORD PTR [rcx+0x30]
    0x29c180e: mov    r14,rax
    0x29c1811: cmp    BYTE PTR [rbx+0x1c],0x0
    0x29c1815: je     29c18a7
    0x29c181b: lea    rsi,[rip+0x57e65b]        # 2f3fe7d <typeinfo name for GameCore::Game::Gossip::Occurrence+0x7fd>
    0x29c1822: mov    r13,rsp
    0x29c1825: mov    rdi,r13
    0x29c1828: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c182d: mov    rdi,r12
    0x29c1830: mov    rsi,r13
    0x29c1833: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c1838: mov    rdi,rsp
    0x29c183b: call   1e2f960 <Localization::String::~String()@plt>
    0x29c1840: lea    r13,[rsp+0x100]
    0x29c1848: mov    rdi,r13
    0x29c184b: mov    rsi,r15
    0x29c184e: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c1853: mov    rdi,r12
    0x29c1856: mov    rsi,r13
    0x29c1859: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c185e: lea    rdi,[rsp+0x100]
    0x29c1866: call   1e2f960 <Localization::String::~String()@plt>
    0x29c186b: mov    rdi,r12
    0x29c186e: mov    rsi,r14
    0x29c1871: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29c1876: mov    edi,DWORD PTR [rbx+0x14]
    0x29c1879: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29c187e: mov    rdi,rax
    0x29c1881: call   1e816b0 <GameCore::Player::Instance::GetConfiguration() const@plt>
    0x29c1886: mov    rdi,rax
    0x29c1889: call   1fb8fc8 <GameCore::Configuration::Player::Instance::GetCivilizationShortDescription() const@plt>
    0x29c188e: mov    rdi,r12
    0x29c1891: mov    rsi,rax
    0x29c1894: jmp    29c18fd
    0x29c1896: lea    r14,[rip+0x54f6bf]        # 2f10f5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x3ec>
    0x29c189d: cmp    BYTE PTR [rbx+0x1c],0x0
    0x29c18a1: jne    29c181b
    0x29c18a7: lea    rsi,[rip+0x57e5f8]        # 2f3fea6 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x826>
    0x29c18ae: mov    rbx,rsp
    0x29c18b1: mov    rdi,rbx
    0x29c18b4: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c18b9: mov    rdi,r12
    0x29c18bc: mov    rsi,rbx
    0x29c18bf: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c18c4: mov    rdi,rsp
    0x29c18c7: call   1e2f960 <Localization::String::~String()@plt>
    0x29c18cc: lea    rbx,[rsp+0x80]
    0x29c18d4: mov    rdi,rbx
    0x29c18d7: mov    rsi,r15
    0x29c18da: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c18df: mov    rdi,r12
    0x29c18e2: mov    rsi,rbx
    0x29c18e5: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c18ea: lea    rdi,[rsp+0x80]
    0x29c18f2: call   1e2f960 <Localization::String::~String()@plt>
    0x29c18f7: mov    rdi,r12
    0x29c18fa: mov    rsi,r14
    0x29c18fd: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29c1902: mov    al,0x1
    0x29c1904: add    rsp,0x180
    0x29c190b: pop    rbx
    0x29c190c: pop    r12
    0x29c190e: pop    r13
    0x29c1910: pop    r14
    0x29c1912: pop    r15
    0x29c1914: ret
    0x29c1915: mov    rbx,rax
    0x29c1918: lea    rdi,[rsp+0x80]
    0x29c1920: jmp    29c1937
    0x29c1922: jmp    29c1931
    0x29c1924: mov    rbx,rax
    0x29c1927: lea    rdi,[rsp+0x100]
    0x29c192f: jmp    29c1937
    0x29c1931: mov    rbx,rax
    0x29c1934: mov    rdi,rsp
    0x29c1937: call   1e2f960 <Localization::String::~String()@plt>
    0x29c193c: mov    rdi,rbx
    0x29c193f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c17d0";
}
// XP2 pending 0x29c1950
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_STEAL_TECH_BOOST>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29c1950: ret
    */
    throw "TODO: reconstruct 0x29c1950";
}
// XP2 pending 0x29c1a30
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_STEAL_TECH_BOOST>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29c1a30: push   r14
    0x29c1a32: push   rbx
    0x29c1a33: push   rax
    0x29c1a34: mov    r14,rsi
    0x29c1a37: mov    rbx,rdi
    0x29c1a3a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29c1a3f: lea    rsi,[rbx+0x14]
    0x29c1a43: mov    rdi,r14
    0x29c1a46: add    rsp,0x8
    0x29c1a4a: pop    rbx
    0x29c1a4b: pop    r14
    0x29c1a4d: jmp    1e2ebe0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::SpyData&)@plt>
    */
    throw "TODO: reconstruct 0x29c1a30";
}
// XP2 pending 0x29c1a60
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::SpyData, GameCore::GOSSIP_SPY_STEAL_TECH_BOOST>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29c1a60: push   r14
    0x29c1a62: push   rbx
    0x29c1a63: push   rax
    0x29c1a64: mov    r14,rsi
    0x29c1a67: mov    rbx,rdi
    0x29c1a6a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29c1a6f: lea    rsi,[rbx+0x14]
    0x29c1a73: mov    rdi,r14
    0x29c1a76: add    rsp,0x8
    0x29c1a7a: pop    rbx
    0x29c1a7b: pop    r14
    0x29c1a7d: jmp    1f135e0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::SpyData const&)@plt>
    */
    throw "TODO: reconstruct 0x29c1a60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::StrategyData, GameCore::GOSSIP_VICTORY_STRATEGY_CHANGED>
// XP2 pending 0x29cd350
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::StrategyData, GameCore::GOSSIP_VICTORY_STRATEGY_CHANGED>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cd350: push   rbx
    0x29cd351: mov    rbx,rdi
    0x29cd354: mov    esi,0x3a4540df
    0x29cd359: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cd35e: mov    rax,QWORD PTR [rip+0x113f223]        # 3b0c588 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::StrategyData, (GameCore::GossipTypes)977617119>+0x3d450>
    0x29cd365: add    rax,0x10
    0x29cd369: mov    QWORD PTR [rbx],rax
    0x29cd36c: pop    rbx
    0x29cd36d: ret
    */
    throw "TODO: reconstruct 0x29cd350";
}
// XP2 pending 0x29cd130
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::StrategyData, GameCore::GOSSIP_VICTORY_STRATEGY_CHANGED>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cd130: push   rbx
    0x29cd131: mov    eax,esi
    0x29cd133: mov    rbx,rdi
    0x29cd136: mov    esi,0x3a4540df
    0x29cd13b: mov    edx,eax
    0x29cd13d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cd142: mov    rax,QWORD PTR [rip+0x113f43f]        # 3b0c588 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::StrategyData, (GameCore::GossipTypes)977617119>+0x3d450>
    0x29cd149: add    rax,0x10
    0x29cd14d: mov    QWORD PTR [rbx],rax
    0x29cd150: pop    rbx
    0x29cd151: ret
    */
    throw "TODO: reconstruct 0x29cd130";
}
// XP2 pending 0x29cd160
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::StrategyData, GameCore::GOSSIP_VICTORY_STRATEGY_CHANGED>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cd160: mov    eax,0xffffffff
    0x29cd165: ret
    */
    throw "TODO: reconstruct 0x29cd160";
}
// XP2 pending 0x29c7740
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::StrategyData, GameCore::GOSSIP_VICTORY_STRATEGY_CHANGED>::GetInstanceType() {
    /* XP2 assembly
    0x29c7740: mov    eax,0x3a4540df
    0x29c7745: ret
    */
    throw "TODO: reconstruct 0x29c7740";
}
// XP2 pending 0x29c7750
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::StrategyData, GameCore::GOSSIP_VICTORY_STRATEGY_CHANGED>::CreateBase() {
    /* XP2 assembly
    0x29c7750: push   rbx
    0x29c7751: mov    edi,0x20
    0x29c7756: call   1e72570 <operator new(unsigned long)@plt>
    0x29c775b: mov    rbx,rax
    0x29c775e: mov    rdi,rbx
    0x29c7761: call   1e29690 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::StrategyData, (GameCore::GossipTypes)977617119>::OccurrenceInstance()@plt>
    0x29c7766: mov    rax,rbx
    0x29c7769: pop    rbx
    0x29c776a: ret
    */
    throw "TODO: reconstruct 0x29c7750";
}
// XP2 pending 0x29c7630
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::StrategyData, GameCore::GOSSIP_VICTORY_STRATEGY_CHANGED> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::StrategyData, GameCore::GOSSIP_VICTORY_STRATEGY_CHANGED>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c7630: push   rbp
    0x29c7631: push   rbx
    0x29c7632: push   rax
    0x29c7633: mov    ebp,edi
    0x29c7635: mov    edi,0x20
    0x29c763a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c763f: mov    rbx,rax
    0x29c7642: mov    rdi,rbx
    0x29c7645: mov    esi,ebp
    0x29c7647: call   1e06b90 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::StrategyData, (GameCore::GossipTypes)977617119>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c764c: mov    rax,rbx
    0x29c764f: add    rsp,0x8
    0x29c7653: pop    rbx
    0x29c7654: pop    rbp
    0x29c7655: ret
    */
    throw "TODO: reconstruct 0x29c7630";
}
// XP2 pending 0x29c28b0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::StrategyData, GameCore::GOSSIP_VICTORY_STRATEGY_CHANGED>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29c28b0: push   r15
    0x29c28b2: push   r14
    0x29c28b4: push   r13
    0x29c28b6: push   r12
    0x29c28b8: push   rbx
    0x29c28b9: sub    rsp,0x180
    0x29c28c0: mov    r15,rcx
    0x29c28c3: mov    r12,rsi
    0x29c28c6: mov    r13,rdi
    0x29c28c9: call   1e610c0 <GameCore::Definitions::GetStrategyDefinitions()@plt>
    0x29c28ce: mov    esi,DWORD PTR [r13+0x14]
    0x29c28d2: mov    rdi,rax
    0x29c28d5: call   1eb8f10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Strategy>::At(unsigned int) const@plt>
    0x29c28da: mov    rbx,rax
    0x29c28dd: test   rbx,rbx
    0x29c28e0: je     29c2956
    0x29c28e2: mov    rdi,rbx
    0x29c28e5: call   1f01cb0 <GameCore::Definition::Strategy::GetVictoryReference() const@plt>
    0x29c28ea: test   rax,rax
    0x29c28ed: je     29c2956
    0x29c28ef: mov    rdi,rbx
    0x29c28f2: call   1f01cb0 <GameCore::Definition::Strategy::GetVictoryReference() const@plt>
    0x29c28f7: mov    rdi,rax
    0x29c28fa: call   1f07070 <GameCore::Definition::Victory::GetName() const@plt>
    0x29c28ff: mov    r14,rax
    0x29c2902: cmp    BYTE PTR [r13+0x18],0x0
    0x29c2907: je     29c295a
    0x29c2909: lea    rsi,[rip+0x57d63a]        # 2f3ff4a <typeinfo name for GameCore::Game::Gossip::Occurrence+0x8ca>
    0x29c2910: mov    rbx,rsp
    0x29c2913: mov    rdi,rbx
    0x29c2916: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c291b: mov    rdi,r12
    0x29c291e: mov    rsi,rbx
    0x29c2921: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c2926: mov    rdi,rsp
    0x29c2929: call   1e2f960 <Localization::String::~String()@plt>
    0x29c292e: lea    rbx,[rsp+0x100]
    0x29c2936: mov    rdi,rbx
    0x29c2939: mov    rsi,r15
    0x29c293c: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c2941: mov    rdi,r12
    0x29c2944: mov    rsi,rbx
    0x29c2947: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c294c: lea    rdi,[rsp+0x100]
    0x29c2954: jmp    29c29a5
    0x29c2956: xor    eax,eax
    0x29c2958: jmp    29c29b7
    0x29c295a: lea    rsi,[rip+0x57d60b]        # 2f3ff6c <typeinfo name for GameCore::Game::Gossip::Occurrence+0x8ec>
    0x29c2961: mov    rbx,rsp
    0x29c2964: mov    rdi,rbx
    0x29c2967: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c296c: mov    rdi,r12
    0x29c296f: mov    rsi,rbx
    0x29c2972: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c2977: mov    rdi,rsp
    0x29c297a: call   1e2f960 <Localization::String::~String()@plt>
    0x29c297f: lea    rbx,[rsp+0x80]
    0x29c2987: mov    rdi,rbx
    0x29c298a: mov    rsi,r15
    0x29c298d: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c2992: mov    rdi,r12
    0x29c2995: mov    rsi,rbx
    0x29c2998: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c299d: lea    rdi,[rsp+0x80]
    0x29c29a5: call   1e2f960 <Localization::String::~String()@plt>
    0x29c29aa: mov    rdi,r12
    0x29c29ad: mov    rsi,r14
    0x29c29b0: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29c29b5: mov    al,0x1
    0x29c29b7: add    rsp,0x180
    0x29c29be: pop    rbx
    0x29c29bf: pop    r12
    0x29c29c1: pop    r13
    0x29c29c3: pop    r14
    0x29c29c5: pop    r15
    0x29c29c7: ret
    0x29c29c8: mov    rbx,rax
    0x29c29cb: lea    rdi,[rsp+0x80]
    0x29c29d3: jmp    29c29ea
    0x29c29d5: jmp    29c29e4
    0x29c29d7: mov    rbx,rax
    0x29c29da: lea    rdi,[rsp+0x100]
    0x29c29e2: jmp    29c29ea
    0x29c29e4: mov    rbx,rax
    0x29c29e7: mov    rdi,rsp
    0x29c29ea: call   1e2f960 <Localization::String::~String()@plt>
    0x29c29ef: mov    rdi,rbx
    0x29c29f2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c28b0";
}
// XP2 pending 0x29c2a00
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::StrategyData, GameCore::GOSSIP_VICTORY_STRATEGY_CHANGED>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29c2a00: ret
    */
    throw "TODO: reconstruct 0x29c2a00";
}
// XP2 pending 0x29c2ae0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::StrategyData, GameCore::GOSSIP_VICTORY_STRATEGY_CHANGED>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29c2ae0: push   r14
    0x29c2ae2: push   rbx
    0x29c2ae3: push   rax
    0x29c2ae4: mov    r14,rsi
    0x29c2ae7: mov    rbx,rdi
    0x29c2aea: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29c2aef: lea    rsi,[rbx+0x14]
    0x29c2af3: mov    rdi,r14
    0x29c2af6: add    rsp,0x8
    0x29c2afa: pop    rbx
    0x29c2afb: pop    r14
    0x29c2afd: jmp    1f72e30 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::StrategyData&)@plt>
    */
    throw "TODO: reconstruct 0x29c2ae0";
}
// XP2 pending 0x29c2b10
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::StrategyData, GameCore::GOSSIP_VICTORY_STRATEGY_CHANGED>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29c2b10: push   r14
    0x29c2b12: push   rbx
    0x29c2b13: push   rax
    0x29c2b14: mov    r14,rsi
    0x29c2b17: mov    rbx,rdi
    0x29c2b1a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29c2b1f: lea    rsi,[rbx+0x14]
    0x29c2b23: mov    rdi,r14
    0x29c2b26: add    rsp,0x8
    0x29c2b2a: pop    rbx
    0x29c2b2b: pop    r14
    0x29c2b2d: jmp    1e145f0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::StrategyData const&)@plt>
    */
    throw "TODO: reconstruct 0x29c2b10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_SETTLER>
// XP2 pending 0x29cd050
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_SETTLER>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cd050: push   rbx
    0x29cd051: mov    rbx,rdi
    0x29cd054: mov    esi,0x2d40182
    0x29cd059: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cd05e: mov    rax,QWORD PTR [rip+0x114d3bb]        # 3b1a420 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, (GameCore::GossipTypes)47448450>+0x4b4e0>
    0x29cd065: add    rax,0x10
    0x29cd069: mov    QWORD PTR [rbx],rax
    0x29cd06c: pop    rbx
    0x29cd06d: ret
    */
    throw "TODO: reconstruct 0x29cd050";
}
// XP2 pending 0x29ccee0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_SETTLER>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29ccee0: push   rbx
    0x29ccee1: mov    eax,esi
    0x29ccee3: mov    rbx,rdi
    0x29ccee6: mov    esi,0x2d40182
    0x29cceeb: mov    edx,eax
    0x29cceed: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29ccef2: mov    rax,QWORD PTR [rip+0x114d527]        # 3b1a420 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, (GameCore::GossipTypes)47448450>+0x4b4e0>
    0x29ccef9: add    rax,0x10
    0x29ccefd: mov    QWORD PTR [rbx],rax
    0x29ccf00: pop    rbx
    0x29ccf01: ret
    */
    throw "TODO: reconstruct 0x29ccee0";
}
// XP2 pending 0x29ccf10
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_SETTLER>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29ccf10: mov    eax,0xffffffff
    0x29ccf15: ret
    */
    throw "TODO: reconstruct 0x29ccf10";
}
// XP2 pending 0x29c74e0
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_SETTLER>::GetInstanceType() {
    /* XP2 assembly
    0x29c74e0: mov    eax,0x2d40182
    0x29c74e5: ret
    */
    throw "TODO: reconstruct 0x29c74e0";
}
// XP2 pending 0x29c74f0
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_SETTLER>::CreateBase() {
    /* XP2 assembly
    0x29c74f0: push   rbx
    0x29c74f1: mov    edi,0x20
    0x29c74f6: call   1e72570 <operator new(unsigned long)@plt>
    0x29c74fb: mov    rbx,rax
    0x29c74fe: mov    rdi,rbx
    0x29c7501: call   1ebc4c0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, (GameCore::GossipTypes)47448450>::OccurrenceInstance()@plt>
    0x29c7506: mov    rax,rbx
    0x29c7509: pop    rbx
    0x29c750a: ret
    */
    throw "TODO: reconstruct 0x29c74f0";
}
// XP2 pending 0x29c7410
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_SETTLER> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_SETTLER>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c7410: push   rbp
    0x29c7411: push   rbx
    0x29c7412: push   rax
    0x29c7413: mov    ebp,edi
    0x29c7415: mov    edi,0x20
    0x29c741a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c741f: mov    rbx,rax
    0x29c7422: mov    rdi,rbx
    0x29c7425: mov    esi,ebp
    0x29c7427: call   1f941f0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, (GameCore::GossipTypes)47448450>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c742c: mov    rax,rbx
    0x29c742f: add    rsp,0x8
    0x29c7433: pop    rbx
    0x29c7434: pop    rbp
    0x29c7435: ret
    */
    throw "TODO: reconstruct 0x29c7410";
}
// XP2 pending 0x29c21f0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_SETTLER>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29c21f0: push   r15
    0x29c21f2: push   r14
    0x29c21f4: push   r12
    0x29c21f6: push   rbx
    0x29c21f7: sub    rsp,0x108
    0x29c21fe: mov    r15,rcx
    0x29c2201: mov    rbx,rsi
    0x29c2204: mov    edi,DWORD PTR [rdi+0x14]
    0x29c2207: call   1e3f950 <GameCore::Types::GetDisplayName(GameCore::UnitTypes)@plt>
    0x29c220c: mov    r14,rax
    0x29c220f: lea    rsi,[rip+0x57dcd1]        # 2f3fee7 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x867>
    0x29c2216: lea    r12,[rsp+0x88]
    0x29c221e: mov    rdi,r12
    0x29c2221: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c2226: mov    rdi,rbx
    0x29c2229: mov    rsi,r12
    0x29c222c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c2231: lea    rdi,[rsp+0x88]
    0x29c2239: call   1e2f960 <Localization::String::~String()@plt>
    0x29c223e: lea    r12,[rsp+0x8]
    0x29c2243: mov    rdi,r12
    0x29c2246: mov    rsi,r15
    0x29c2249: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c224e: mov    rdi,rbx
    0x29c2251: mov    rsi,r12
    0x29c2254: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c2259: lea    rdi,[rsp+0x8]
    0x29c225e: call   1e2f960 <Localization::String::~String()@plt>
    0x29c2263: mov    rdi,rbx
    0x29c2266: mov    rsi,r14
    0x29c2269: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29c226e: mov    al,0x1
    0x29c2270: add    rsp,0x108
    0x29c2277: pop    rbx
    0x29c2278: pop    r12
    0x29c227a: pop    r14
    0x29c227c: pop    r15
    0x29c227e: ret
    0x29c227f: mov    rbx,rax
    0x29c2282: lea    rdi,[rsp+0x8]
    0x29c2287: jmp    29c2294
    0x29c2289: mov    rbx,rax
    0x29c228c: lea    rdi,[rsp+0x88]
    0x29c2294: call   1e2f960 <Localization::String::~String()@plt>
    0x29c2299: mov    rdi,rbx
    0x29c229c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c21f0";
}
// XP2 pending 0x29c22b0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_SETTLER>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29c22b0: ret
    */
    throw "TODO: reconstruct 0x29c22b0";
}
// XP2 pending 0x29c2390
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_SETTLER>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29c2390: push   r14
    0x29c2392: push   rbx
    0x29c2393: push   rax
    0x29c2394: mov    r14,rsi
    0x29c2397: mov    rbx,rdi
    0x29c239a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29c239f: lea    rsi,[rbx+0x14]
    0x29c23a3: mov    rdi,r14
    0x29c23a6: add    rsp,0x8
    0x29c23aa: pop    rbx
    0x29c23ab: pop    r14
    0x29c23ad: jmp    1e1a510 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::UnitData&)@plt>
    */
    throw "TODO: reconstruct 0x29c2390";
}
// XP2 pending 0x29c23c0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_SETTLER>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29c23c0: push   r14
    0x29c23c2: push   rbx
    0x29c23c3: push   rax
    0x29c23c4: mov    r14,rsi
    0x29c23c7: mov    rbx,rdi
    0x29c23ca: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29c23cf: lea    rsi,[rbx+0x14]
    0x29c23d3: mov    rdi,r14
    0x29c23d6: add    rsp,0x8
    0x29c23da: pop    rbx
    0x29c23db: pop    r14
    0x29c23dd: jmp    1f6dc80 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::UnitData const&)@plt>
    */
    throw "TODO: reconstruct 0x29c23c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_UNIT>
// XP2 pending 0x29cd110
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_UNIT>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cd110: push   rbx
    0x29cd111: mov    rbx,rdi
    0x29cd114: mov    esi,0x5e7fbe7b
    0x29cd119: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cd11e: mov    rax,QWORD PTR [rip+0x114e763]        # 3b1b888 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, (GameCore::GossipTypes)1585430139>+0x4c7f8>
    0x29cd125: add    rax,0x10
    0x29cd129: mov    QWORD PTR [rbx],rax
    0x29cd12c: pop    rbx
    0x29cd12d: ret
    */
    throw "TODO: reconstruct 0x29cd110";
}
// XP2 pending 0x29cd070
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_UNIT>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cd070: push   rbx
    0x29cd071: mov    eax,esi
    0x29cd073: mov    rbx,rdi
    0x29cd076: mov    esi,0x5e7fbe7b
    0x29cd07b: mov    edx,eax
    0x29cd07d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cd082: mov    rax,QWORD PTR [rip+0x114e7ff]        # 3b1b888 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, (GameCore::GossipTypes)1585430139>+0x4c7f8>
    0x29cd089: add    rax,0x10
    0x29cd08d: mov    QWORD PTR [rbx],rax
    0x29cd090: pop    rbx
    0x29cd091: ret
    */
    throw "TODO: reconstruct 0x29cd070";
}
// XP2 pending 0x29cd0a0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_UNIT>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cd0a0: mov    eax,0xffffffff
    0x29cd0a5: ret
    */
    throw "TODO: reconstruct 0x29cd0a0";
}
// XP2 pending 0x29c7600
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_UNIT>::GetInstanceType() {
    /* XP2 assembly
    0x29c7600: mov    eax,0x5e7fbe7b
    0x29c7605: ret
    */
    throw "TODO: reconstruct 0x29c7600";
}
// XP2 pending 0x29c7610
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_UNIT>::CreateBase() {
    /* XP2 assembly
    0x29c7610: push   rbx
    0x29c7611: mov    edi,0x20
    0x29c7616: call   1e72570 <operator new(unsigned long)@plt>
    0x29c761b: mov    rbx,rax
    0x29c761e: mov    rdi,rbx
    0x29c7621: call   1f5d550 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, (GameCore::GossipTypes)1585430139>::OccurrenceInstance()@plt>
    0x29c7626: mov    rax,rbx
    0x29c7629: pop    rbx
    0x29c762a: ret
    */
    throw "TODO: reconstruct 0x29c7610";
}
// XP2 pending 0x29c7530
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_UNIT> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_UNIT>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c7530: push   rbp
    0x29c7531: push   rbx
    0x29c7532: push   rax
    0x29c7533: mov    ebp,edi
    0x29c7535: mov    edi,0x20
    0x29c753a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c753f: mov    rbx,rax
    0x29c7542: mov    rdi,rbx
    0x29c7545: mov    esi,ebp
    0x29c7547: call   1fadf40 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, (GameCore::GossipTypes)1585430139>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c754c: mov    rax,rbx
    0x29c754f: add    rsp,0x8
    0x29c7553: pop    rbx
    0x29c7554: pop    rbp
    0x29c7555: ret
    */
    throw "TODO: reconstruct 0x29c7530";
}
// XP2 pending 0x29c2530
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_UNIT>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29c2530: push   r15
    0x29c2532: push   r14
    0x29c2534: push   r12
    0x29c2536: push   rbx
    0x29c2537: sub    rsp,0x188
    0x29c253e: mov    r15,rcx
    0x29c2541: mov    r12,rsi
    0x29c2544: mov    rbx,rdi
    0x29c2547: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x29c254c: mov    esi,DWORD PTR [rbx+0x14]
    0x29c254f: mov    rdi,rax
    0x29c2552: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x29c2557: mov    rbx,rax
    0x29c255a: test   rbx,rbx
    0x29c255d: je     29c25c8
    0x29c255f: mov    rdi,rbx
    0x29c2562: call   1ea4a90 <GameCore::Definition::Unit::GetName() const@plt>
    0x29c2567: mov    r14,rax
    0x29c256a: mov    rdi,rbx
    0x29c256d: call   1ee4940 <GameCore::Definition::Unit::GetTraitType() const@plt>
    0x29c2572: test   rax,rax
    0x29c2575: je     29c25cc
    0x29c2577: lea    rsi,[rip+0x57d982]        # 2f3ff00 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x880>
    0x29c257e: lea    rbx,[rsp+0x8]
    0x29c2583: mov    rdi,rbx
    0x29c2586: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c258b: mov    rdi,r12
    0x29c258e: mov    rsi,rbx
    0x29c2591: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c2596: lea    rdi,[rsp+0x8]
    0x29c259b: call   1e2f960 <Localization::String::~String()@plt>
    0x29c25a0: lea    rbx,[rsp+0x108]
    0x29c25a8: mov    rdi,rbx
    0x29c25ab: mov    rsi,r15
    0x29c25ae: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c25b3: mov    rdi,r12
    0x29c25b6: mov    rsi,rbx
    0x29c25b9: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c25be: lea    rdi,[rsp+0x108]
    0x29c25c6: jmp    29c261b
    0x29c25c8: xor    eax,eax
    0x29c25ca: jmp    29c262d
    0x29c25cc: lea    rsi,[rip+0x57d94a]        # 2f3ff1d <typeinfo name for GameCore::Game::Gossip::Occurrence+0x89d>
    0x29c25d3: lea    rbx,[rsp+0x8]
    0x29c25d8: mov    rdi,rbx
    0x29c25db: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c25e0: mov    rdi,r12
    0x29c25e3: mov    rsi,rbx
    0x29c25e6: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c25eb: lea    rdi,[rsp+0x8]
    0x29c25f0: call   1e2f960 <Localization::String::~String()@plt>
    0x29c25f5: lea    rbx,[rsp+0x88]
    0x29c25fd: mov    rdi,rbx
    0x29c2600: mov    rsi,r15
    0x29c2603: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c2608: mov    rdi,r12
    0x29c260b: mov    rsi,rbx
    0x29c260e: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c2613: lea    rdi,[rsp+0x88]
    0x29c261b: call   1e2f960 <Localization::String::~String()@plt>
    0x29c2620: mov    rdi,r12
    0x29c2623: mov    rsi,r14
    0x29c2626: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29c262b: mov    al,0x1
    0x29c262d: add    rsp,0x188
    0x29c2634: pop    rbx
    0x29c2635: pop    r12
    0x29c2637: pop    r14
    0x29c2639: pop    r15
    0x29c263b: ret
    0x29c263c: mov    rbx,rax
    0x29c263f: lea    rdi,[rsp+0x88]
    0x29c2647: jmp    29c2660
    0x29c2649: jmp    29c2658
    0x29c264b: mov    rbx,rax
    0x29c264e: lea    rdi,[rsp+0x108]
    0x29c2656: jmp    29c2660
    0x29c2658: mov    rbx,rax
    0x29c265b: lea    rdi,[rsp+0x8]
    0x29c2660: call   1e2f960 <Localization::String::~String()@plt>
    0x29c2665: mov    rdi,rbx
    0x29c2668: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c2530";
}
// XP2 pending 0x29c2670
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_UNIT>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29c2670: ret
    */
    throw "TODO: reconstruct 0x29c2670";
}
// XP2 pending 0x29c2750
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_UNIT>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29c2750: push   r14
    0x29c2752: push   rbx
    0x29c2753: push   rax
    0x29c2754: mov    r14,rsi
    0x29c2757: mov    rbx,rdi
    0x29c275a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29c275f: lea    rsi,[rbx+0x14]
    0x29c2763: mov    rdi,r14
    0x29c2766: add    rsp,0x8
    0x29c276a: pop    rbx
    0x29c276b: pop    r14
    0x29c276d: jmp    1e1a510 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::UnitData&)@plt>
    */
    throw "TODO: reconstruct 0x29c2750";
}
// XP2 pending 0x29c2780
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_TRAIN_UNIT>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29c2780: push   r14
    0x29c2782: push   rbx
    0x29c2783: push   rax
    0x29c2784: mov    r14,rsi
    0x29c2787: mov    rbx,rdi
    0x29c278a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29c278f: lea    rsi,[rbx+0x14]
    0x29c2793: mov    rdi,r14
    0x29c2796: add    rsp,0x8
    0x29c279a: pop    rbx
    0x29c279b: pop    r14
    0x29c279d: jmp    1f6dc80 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::UnitData const&)@plt>
    */
    throw "TODO: reconstruct 0x29c2780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_WMD_STRIKE>
// XP2 pending 0x29cd960
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_WMD_STRIKE>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cd960: push   rbx
    0x29cd961: mov    rbx,rdi
    0x29cd964: mov    esi,0x82596350
    0x29cd969: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cd96e: mov    rax,QWORD PTR [rip+0x1141a83]        # 3b0f3f8 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, (GameCore::GossipTypes)2186896208>+0x3fea8>
    0x29cd975: add    rax,0x10
    0x29cd979: mov    QWORD PTR [rbx],rax
    0x29cd97c: pop    rbx
    0x29cd97d: ret
    */
    throw "TODO: reconstruct 0x29cd960";
}
// XP2 pending 0x29cd7f0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_WMD_STRIKE>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cd7f0: push   rbx
    0x29cd7f1: mov    eax,esi
    0x29cd7f3: mov    rbx,rdi
    0x29cd7f6: mov    esi,0x82596350
    0x29cd7fb: mov    edx,eax
    0x29cd7fd: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cd802: mov    rax,QWORD PTR [rip+0x1141bef]        # 3b0f3f8 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, (GameCore::GossipTypes)2186896208>+0x3fea8>
    0x29cd809: add    rax,0x10
    0x29cd80d: mov    QWORD PTR [rbx],rax
    0x29cd810: pop    rbx
    0x29cd811: ret
    */
    throw "TODO: reconstruct 0x29cd7f0";
}
// XP2 pending 0x29cd820
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_WMD_STRIKE>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cd820: mov    eax,0xffffffff
    0x29cd825: ret
    */
    throw "TODO: reconstruct 0x29cd820";
}
// XP2 pending 0x29c7ac0
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_WMD_STRIKE>::GetInstanceType() {
    /* XP2 assembly
    0x29c7ac0: mov    eax,0x82596350
    0x29c7ac5: ret
    */
    throw "TODO: reconstruct 0x29c7ac0";
}
// XP2 pending 0x29c7ad0
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_WMD_STRIKE>::CreateBase() {
    /* XP2 assembly
    0x29c7ad0: push   rbx
    0x29c7ad1: mov    edi,0x20
    0x29c7ad6: call   1e72570 <operator new(unsigned long)@plt>
    0x29c7adb: mov    rbx,rax
    0x29c7ade: mov    rdi,rbx
    0x29c7ae1: call   1f9b2b0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, (GameCore::GossipTypes)2186896208>::OccurrenceInstance()@plt>
    0x29c7ae6: mov    rax,rbx
    0x29c7ae9: pop    rbx
    0x29c7aea: ret
    */
    throw "TODO: reconstruct 0x29c7ad0";
}
// XP2 pending 0x29c79f0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_WMD_STRIKE> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_WMD_STRIKE>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c79f0: push   rbp
    0x29c79f1: push   rbx
    0x29c79f2: push   rax
    0x29c79f3: mov    ebp,edi
    0x29c79f5: mov    edi,0x20
    0x29c79fa: call   1e72570 <operator new(unsigned long)@plt>
    0x29c79ff: mov    rbx,rax
    0x29c7a02: mov    rdi,rbx
    0x29c7a05: mov    esi,ebp
    0x29c7a07: call   1e1b240 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, (GameCore::GossipTypes)2186896208>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c7a0c: mov    rax,rbx
    0x29c7a0f: add    rsp,0x8
    0x29c7a13: pop    rbx
    0x29c7a14: pop    rbp
    0x29c7a15: ret
    */
    throw "TODO: reconstruct 0x29c79f0";
}
// XP2 pending 0x29c31a0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_WMD_STRIKE>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29c31a0: push   rbp
    0x29c31a1: push   r15
    0x29c31a3: push   r14
    0x29c31a5: push   rbx
    0x29c31a6: sub    rsp,0x108
    0x29c31ad: mov    r15,rcx
    0x29c31b0: mov    rbx,rsi
    0x29c31b3: mov    eax,DWORD PTR [rdi+0x14]
    0x29c31b6: xor    ebp,ebp
    0x29c31b8: cmp    eax,0x1
    0x29c31bb: cmovle ebp,eax
    0x29c31be: call   1f62f10 <GameCore::Definitions::GetWMDDefinitions()@plt>
    0x29c31c3: mov    rdi,rax
    0x29c31c6: mov    esi,ebp
    0x29c31c8: call   1e57b20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::At(unsigned int) const@plt>
    0x29c31cd: mov    r14,rax
    0x29c31d0: lea    rsi,[rip+0x57cdcb]        # 2f3ffa2 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x922>
    0x29c31d7: lea    rbp,[rsp+0x88]
    0x29c31df: mov    rdi,rbp
    0x29c31e2: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c31e7: mov    rdi,rbx
    0x29c31ea: mov    rsi,rbp
    0x29c31ed: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c31f2: lea    rdi,[rsp+0x88]
    0x29c31fa: call   1e2f960 <Localization::String::~String()@plt>
    0x29c31ff: lea    rbp,[rsp+0x8]
    0x29c3204: mov    rdi,rbp
    0x29c3207: mov    rsi,r15
    0x29c320a: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c320f: mov    rdi,rbx
    0x29c3212: mov    rsi,rbp
    0x29c3215: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c321a: lea    rdi,[rsp+0x8]
    0x29c321f: call   1e2f960 <Localization::String::~String()@plt>
    0x29c3224: mov    rdi,r14
    0x29c3227: call   1e48090 <GameCore::Definition::WMD::GetName() const@plt>
    0x29c322c: mov    rdi,rbx
    0x29c322f: mov    rsi,rax
    0x29c3232: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29c3237: mov    al,0x1
    0x29c3239: add    rsp,0x108
    0x29c3240: pop    rbx
    0x29c3241: pop    r14
    0x29c3243: pop    r15
    0x29c3245: pop    rbp
    0x29c3246: ret
    0x29c3247: mov    rbx,rax
    0x29c324a: lea    rdi,[rsp+0x8]
    0x29c324f: jmp    29c325c
    0x29c3251: mov    rbx,rax
    0x29c3254: lea    rdi,[rsp+0x88]
    0x29c325c: call   1e2f960 <Localization::String::~String()@plt>
    0x29c3261: mov    rdi,rbx
    0x29c3264: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c31a0";
}
// XP2 pending 0x29c3270
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_WMD_STRIKE>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29c3270: ret
    */
    throw "TODO: reconstruct 0x29c3270";
}
// XP2 pending 0x29c3350
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_WMD_STRIKE>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29c3350: push   r14
    0x29c3352: push   rbx
    0x29c3353: push   rax
    0x29c3354: mov    r14,rsi
    0x29c3357: mov    rbx,rdi
    0x29c335a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29c335f: lea    rsi,[rbx+0x14]
    0x29c3363: mov    rdi,r14
    0x29c3366: add    rsp,0x8
    0x29c336a: pop    rbx
    0x29c336b: pop    r14
    0x29c336d: jmp    1e1a510 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::UnitData&)@plt>
    */
    throw "TODO: reconstruct 0x29c3350";
}
// XP2 pending 0x29c3380
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitData, GameCore::GOSSIP_WMD_STRIKE>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29c3380: push   r14
    0x29c3382: push   rbx
    0x29c3383: push   rax
    0x29c3384: mov    r14,rsi
    0x29c3387: mov    rbx,rdi
    0x29c338a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29c338f: lea    rsi,[rbx+0x14]
    0x29c3393: mov    rdi,r14
    0x29c3396: add    rsp,0x8
    0x29c339a: pop    rbx
    0x29c339b: pop    r14
    0x29c339d: jmp    1f6dc80 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::UnitData const&)@plt>
    */
    throw "TODO: reconstruct 0x29c3380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementBuildingData, GameCore::GOSSIP_PILLAGE>
// XP2 pending 0x29cb360
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementBuildingData, GameCore::GOSSIP_PILLAGE>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cb360: push   rbx
    0x29cb361: mov    rbx,rdi
    0x29cb364: mov    esi,0x291a4bcc
    0x29cb369: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cb36e: mov    rax,QWORD PTR [rip+0x1155fe3]        # 3b21358 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementBuildingData, (GameCore::GossipTypes)689589196>+0x53a58>
    0x29cb375: add    rax,0x10
    0x29cb379: mov    QWORD PTR [rbx],rax
    0x29cb37c: pop    rbx
    0x29cb37d: ret
    */
    throw "TODO: reconstruct 0x29cb360";
}
// XP2 pending 0x29cb1e0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementBuildingData, GameCore::GOSSIP_PILLAGE>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cb1e0: push   rbx
    0x29cb1e1: mov    eax,esi
    0x29cb1e3: mov    rbx,rdi
    0x29cb1e6: mov    esi,0x291a4bcc
    0x29cb1eb: mov    edx,eax
    0x29cb1ed: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cb1f2: mov    rax,QWORD PTR [rip+0x115615f]        # 3b21358 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementBuildingData, (GameCore::GossipTypes)689589196>+0x53a58>
    0x29cb1f9: add    rax,0x10
    0x29cb1fd: mov    QWORD PTR [rbx],rax
    0x29cb200: pop    rbx
    0x29cb201: ret
    */
    throw "TODO: reconstruct 0x29cb1e0";
}
// XP2 pending 0x29cb210
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementBuildingData, GameCore::GOSSIP_PILLAGE>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cb210: mov    eax,0xffffffff
    0x29cb215: ret
    */
    throw "TODO: reconstruct 0x29cb210";
}
// XP2 pending 0x29c5f30
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementBuildingData, GameCore::GOSSIP_PILLAGE>::GetInstanceType() {
    /* XP2 assembly
    0x29c5f30: mov    eax,0x291a4bcc
    0x29c5f35: ret
    */
    throw "TODO: reconstruct 0x29c5f30";
}
// XP2 pending 0x29c5f40
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementBuildingData, GameCore::GOSSIP_PILLAGE>::CreateBase() {
    /* XP2 assembly
    0x29c5f40: push   rbx
    0x29c5f41: mov    edi,0x28
    0x29c5f46: call   1e72570 <operator new(unsigned long)@plt>
    0x29c5f4b: mov    rbx,rax
    0x29c5f4e: mov    rdi,rbx
    0x29c5f51: call   1ec3480 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementBuildingData, (GameCore::GossipTypes)689589196>::OccurrenceInstance()@plt>
    0x29c5f56: mov    rax,rbx
    0x29c5f59: pop    rbx
    0x29c5f5a: ret
    */
    throw "TODO: reconstruct 0x29c5f40";
}
// XP2 pending 0x29c5e60
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementBuildingData, GameCore::GOSSIP_PILLAGE> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementBuildingData, GameCore::GOSSIP_PILLAGE>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c5e60: push   rbp
    0x29c5e61: push   rbx
    0x29c5e62: push   rax
    0x29c5e63: mov    ebp,edi
    0x29c5e65: mov    edi,0x28
    0x29c5e6a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c5e6f: mov    rbx,rax
    0x29c5e72: mov    rdi,rbx
    0x29c5e75: mov    esi,ebp
    0x29c5e77: call   1ec0780 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementBuildingData, (GameCore::GossipTypes)689589196>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c5e7c: mov    rax,rbx
    0x29c5e7f: add    rsp,0x8
    0x29c5e83: pop    rbx
    0x29c5e84: pop    rbp
    0x29c5e85: ret
    */
    throw "TODO: reconstruct 0x29c5e60";
}
// XP2 pending 0x29bd600
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementBuildingData, GameCore::GOSSIP_PILLAGE>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bd600: push   r15
    0x29bd602: push   r14
    0x29bd604: push   r13
    0x29bd606: push   r12
    0x29bd608: push   rbx
    0x29bd609: sub    rsp,0x200
    0x29bd610: mov    r15,rcx
    0x29bd613: mov    r13,rsi
    0x29bd616: mov    rbx,rdi
    0x29bd619: mov    edi,DWORD PTR [rbx+0x14]
    0x29bd61c: call   1e3f950 <GameCore::Types::GetDisplayName(GameCore::UnitTypes)@plt>
    0x29bd621: mov    r14,rax
    0x29bd624: mov    edi,DWORD PTR [rbx+0x18]
    0x29bd627: cmp    edi,0xffffffff
    0x29bd62a: je     29bd684
    0x29bd62c: call   1f432b0 <GameCore::Types::GetDisplayName(GameCore::ImprovementTypes)@plt>
    0x29bd631: mov    r12,rax
    0x29bd634: lea    rsi,[rip+0x58246f]        # 2f3faaa <typeinfo name for GameCore::Game::Gossip::Occurrence+0x42a>
    0x29bd63b: mov    rbx,rsp
    0x29bd63e: mov    rdi,rbx
    0x29bd641: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bd646: mov    rdi,r13
    0x29bd649: mov    rsi,rbx
    0x29bd64c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bd651: mov    rdi,rsp
    0x29bd654: call   1e2f960 <Localization::String::~String()@plt>
    0x29bd659: lea    rbx,[rsp+0x180]
    0x29bd661: mov    rdi,rbx
    0x29bd664: mov    rsi,r15
    0x29bd667: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bd66c: mov    rdi,r13
    0x29bd66f: mov    rsi,rbx
    0x29bd672: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bd677: lea    rdi,[rsp+0x180]
    0x29bd67f: jmp    29bd737
    0x29bd684: mov    edi,DWORD PTR [rbx+0x1c]
    0x29bd687: cmp    edi,0xffffffff
    0x29bd68a: je     29bd6e1
    0x29bd68c: call   1f31900 <GameCore::Types::GetDisplayName(GameCore::BuildingTypes)@plt>
    0x29bd691: mov    r12,rax
    0x29bd694: lea    rsi,[rip+0x58240f]        # 2f3faaa <typeinfo name for GameCore::Game::Gossip::Occurrence+0x42a>
    0x29bd69b: mov    rbx,rsp
    0x29bd69e: mov    rdi,rbx
    0x29bd6a1: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bd6a6: mov    rdi,r13
    0x29bd6a9: mov    rsi,rbx
    0x29bd6ac: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bd6b1: mov    rdi,rsp
    0x29bd6b4: call   1e2f960 <Localization::String::~String()@plt>
    0x29bd6b9: lea    rbx,[rsp+0x100]
    0x29bd6c1: mov    rdi,rbx
    0x29bd6c4: mov    rsi,r15
    0x29bd6c7: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bd6cc: mov    rdi,r13
    0x29bd6cf: mov    rsi,rbx
    0x29bd6d2: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bd6d7: lea    rdi,[rsp+0x100]
    0x29bd6df: jmp    29bd737
    0x29bd6e1: mov    edi,DWORD PTR [rbx+0x20]
    0x29bd6e4: call   1f47c20 <GameCore::Types::GetDisplayName(GameCore::DistrictTypes)@plt>
    0x29bd6e9: mov    r12,rax
    0x29bd6ec: lea    rsi,[rip+0x5823b7]        # 2f3faaa <typeinfo name for GameCore::Game::Gossip::Occurrence+0x42a>
    0x29bd6f3: mov    rbx,rsp
    0x29bd6f6: mov    rdi,rbx
    0x29bd6f9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bd6fe: mov    rdi,r13
    0x29bd701: mov    rsi,rbx
    0x29bd704: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bd709: mov    rdi,rsp
    0x29bd70c: call   1e2f960 <Localization::String::~String()@plt>
    0x29bd711: lea    rbx,[rsp+0x80]
    0x29bd719: mov    rdi,rbx
    0x29bd71c: mov    rsi,r15
    0x29bd71f: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bd724: mov    rdi,r13
    0x29bd727: mov    rsi,rbx
    0x29bd72a: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bd72f: lea    rdi,[rsp+0x80]
    0x29bd737: call   1e2f960 <Localization::String::~String()@plt>
    0x29bd73c: mov    rdi,r13
    0x29bd73f: mov    rsi,r12
    0x29bd742: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bd747: mov    rdi,r13
    0x29bd74a: mov    rsi,r14
    0x29bd74d: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bd752: mov    al,0x1
    0x29bd754: add    rsp,0x200
    0x29bd75b: pop    rbx
    0x29bd75c: pop    r12
    0x29bd75e: pop    r13
    0x29bd760: pop    r14
    0x29bd762: pop    r15
    0x29bd764: ret
    0x29bd765: mov    rbx,rax
    0x29bd768: lea    rdi,[rsp+0x80]
    0x29bd770: jmp    29bd796
    0x29bd772: jmp    29bd790
    0x29bd774: mov    rbx,rax
    0x29bd777: lea    rdi,[rsp+0x100]
    0x29bd77f: jmp    29bd796
    0x29bd781: jmp    29bd790
    0x29bd783: mov    rbx,rax
    0x29bd786: lea    rdi,[rsp+0x180]
    0x29bd78e: jmp    29bd796
    0x29bd790: mov    rbx,rax
    0x29bd793: mov    rdi,rsp
    0x29bd796: call   1e2f960 <Localization::String::~String()@plt>
    0x29bd79b: mov    rdi,rbx
    0x29bd79e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bd600";
}
// XP2 pending 0x29bd7b0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementBuildingData, GameCore::GOSSIP_PILLAGE>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29bd7b0: ret
    */
    throw "TODO: reconstruct 0x29bd7b0";
}
// XP2 pending 0x29bd890
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementBuildingData, GameCore::GOSSIP_PILLAGE>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29bd890: push   r14
    0x29bd892: push   rbx
    0x29bd893: push   rax
    0x29bd894: mov    r14,rsi
    0x29bd897: mov    rbx,rdi
    0x29bd89a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29bd89f: lea    rsi,[rbx+0x14]
    0x29bd8a3: mov    rdi,r14
    0x29bd8a6: add    rsp,0x8
    0x29bd8aa: pop    rbx
    0x29bd8ab: pop    r14
    0x29bd8ad: jmp    1f7aa90 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::UnitImprovementBuildingData&)@plt>
    */
    throw "TODO: reconstruct 0x29bd890";
}
// XP2 pending 0x29bd8c0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementBuildingData, GameCore::GOSSIP_PILLAGE>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29bd8c0: push   r14
    0x29bd8c2: push   rbx
    0x29bd8c3: push   rax
    0x29bd8c4: mov    r14,rsi
    0x29bd8c7: mov    rbx,rdi
    0x29bd8ca: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bd8cf: lea    rsi,[rbx+0x14]
    0x29bd8d3: mov    rdi,r14
    0x29bd8d6: add    rsp,0x8
    0x29bd8da: pop    rbx
    0x29bd8db: pop    r14
    0x29bd8dd: jmp    1e28560 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::UnitImprovementBuildingData const&)@plt>
    */
    throw "TODO: reconstruct 0x29bd8c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementData, GameCore::GOSSIP_CLEAR_CAMP>
// XP2 pending 0x29c8e00
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementData, GameCore::GOSSIP_CLEAR_CAMP>::OccurrenceInstance() {
    /* XP2 assembly
    0x29c8e00: push   rbx
    0x29c8e01: mov    rbx,rdi
    0x29c8e04: mov    esi,0x21917117
    0x29c8e09: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29c8e0e: mov    rax,QWORD PTR [rip+0x11442bb]        # 3b0d0d0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementData, (GameCore::GossipTypes)563179799>+0x41610>
    0x29c8e15: add    rax,0x10
    0x29c8e19: mov    QWORD PTR [rbx],rax
    0x29c8e1c: pop    rbx
    0x29c8e1d: ret
    */
    throw "TODO: reconstruct 0x29c8e00";
}
// XP2 pending 0x29c8c90
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementData, GameCore::GOSSIP_CLEAR_CAMP>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c8c90: push   rbx
    0x29c8c91: mov    eax,esi
    0x29c8c93: mov    rbx,rdi
    0x29c8c96: mov    esi,0x21917117
    0x29c8c9b: mov    edx,eax
    0x29c8c9d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29c8ca2: mov    rax,QWORD PTR [rip+0x1144427]        # 3b0d0d0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementData, (GameCore::GossipTypes)563179799>+0x41610>
    0x29c8ca9: add    rax,0x10
    0x29c8cad: mov    QWORD PTR [rbx],rax
    0x29c8cb0: pop    rbx
    0x29c8cb1: ret
    */
    throw "TODO: reconstruct 0x29c8c90";
}
// XP2 pending 0x29c8cc0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementData, GameCore::GOSSIP_CLEAR_CAMP>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29c8cc0: mov    eax,0xffffffff
    0x29c8cc5: ret
    */
    throw "TODO: reconstruct 0x29c8cc0";
}
// XP2 pending 0x29c45a0
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementData, GameCore::GOSSIP_CLEAR_CAMP>::GetInstanceType() {
    /* XP2 assembly
    0x29c45a0: mov    eax,0x21917117
    0x29c45a5: ret
    */
    throw "TODO: reconstruct 0x29c45a0";
}
// XP2 pending 0x29c45b0
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementData, GameCore::GOSSIP_CLEAR_CAMP>::CreateBase() {
    /* XP2 assembly
    0x29c45b0: push   rbx
    0x29c45b1: mov    edi,0x20
    0x29c45b6: call   1e72570 <operator new(unsigned long)@plt>
    0x29c45bb: mov    rbx,rax
    0x29c45be: mov    rdi,rbx
    0x29c45c1: call   1e3cb90 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementData, (GameCore::GossipTypes)563179799>::OccurrenceInstance()@plt>
    0x29c45c6: mov    rax,rbx
    0x29c45c9: pop    rbx
    0x29c45ca: ret
    */
    throw "TODO: reconstruct 0x29c45b0";
}
// XP2 pending 0x29c44d0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementData, GameCore::GOSSIP_CLEAR_CAMP> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementData, GameCore::GOSSIP_CLEAR_CAMP>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c44d0: push   rbp
    0x29c44d1: push   rbx
    0x29c44d2: push   rax
    0x29c44d3: mov    ebp,edi
    0x29c44d5: mov    edi,0x20
    0x29c44da: call   1e72570 <operator new(unsigned long)@plt>
    0x29c44df: mov    rbx,rax
    0x29c44e2: mov    rdi,rbx
    0x29c44e5: mov    esi,ebp
    0x29c44e7: call   1e53040 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementData, (GameCore::GossipTypes)563179799>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c44ec: mov    rax,rbx
    0x29c44ef: add    rsp,0x8
    0x29c44f3: pop    rbx
    0x29c44f4: pop    rbp
    0x29c44f5: ret
    */
    throw "TODO: reconstruct 0x29c44d0";
}
// XP2 pending 0x29b8a50
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementData, GameCore::GOSSIP_CLEAR_CAMP>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29b8a50: push   r15
    0x29b8a52: push   r14
    0x29b8a54: push   r13
    0x29b8a56: push   r12
    0x29b8a58: push   rbx
    0x29b8a59: sub    rsp,0x100
    0x29b8a60: mov    r12,rcx
    0x29b8a63: mov    r13,rsi
    0x29b8a66: mov    rbx,rdi
    0x29b8a69: mov    edi,DWORD PTR [rbx+0x18]
    0x29b8a6c: call   1f432b0 <GameCore::Types::GetDisplayName(GameCore::ImprovementTypes)@plt>
    0x29b8a71: mov    r14,rax
    0x29b8a74: mov    edi,DWORD PTR [rbx+0x14]
    0x29b8a77: call   1e3f950 <GameCore::Types::GetDisplayName(GameCore::UnitTypes)@plt>
    0x29b8a7c: mov    r15,rax
    0x29b8a7f: test   r15,r15
    0x29b8a82: je     29b8aee
    0x29b8a84: lea    rsi,[rip+0x586d34]        # 2f3f7bf <typeinfo name for GameCore::Game::Gossip::Occurrence+0x13f>
    0x29b8a8b: lea    rbx,[rsp+0x80]
    0x29b8a93: mov    rdi,rbx
    0x29b8a96: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29b8a9b: mov    rdi,r13
    0x29b8a9e: mov    rsi,rbx
    0x29b8aa1: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29b8aa6: lea    rdi,[rsp+0x80]
    0x29b8aae: call   1e2f960 <Localization::String::~String()@plt>
    0x29b8ab3: mov    rbx,rsp
    0x29b8ab6: mov    rdi,rbx
    0x29b8ab9: mov    rsi,r12
    0x29b8abc: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29b8ac1: mov    rdi,r13
    0x29b8ac4: mov    rsi,rbx
    0x29b8ac7: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29b8acc: mov    rdi,rsp
    0x29b8acf: call   1e2f960 <Localization::String::~String()@plt>
    0x29b8ad4: mov    rdi,r13
    0x29b8ad7: mov    rsi,r15
    0x29b8ada: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b8adf: mov    rdi,r13
    0x29b8ae2: mov    rsi,r14
    0x29b8ae5: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29b8aea: mov    al,0x1
    0x29b8aec: jmp    29b8af0
    0x29b8aee: xor    eax,eax
    0x29b8af0: add    rsp,0x100
    0x29b8af7: pop    rbx
    0x29b8af8: pop    r12
    0x29b8afa: pop    r13
    0x29b8afc: pop    r14
    0x29b8afe: pop    r15
    0x29b8b00: ret
    0x29b8b01: mov    rbx,rax
    0x29b8b04: mov    rdi,rsp
    0x29b8b07: jmp    29b8b14
    0x29b8b09: mov    rbx,rax
    0x29b8b0c: lea    rdi,[rsp+0x80]
    0x29b8b14: call   1e2f960 <Localization::String::~String()@plt>
    0x29b8b19: mov    rdi,rbx
    0x29b8b1c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29b8a50";
}
// XP2 pending 0x29b8b30
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementData, GameCore::GOSSIP_CLEAR_CAMP>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29b8b30: ret
    */
    throw "TODO: reconstruct 0x29b8b30";
}
// XP2 pending 0x29b8c10
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementData, GameCore::GOSSIP_CLEAR_CAMP>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29b8c10: push   r14
    0x29b8c12: push   rbx
    0x29b8c13: push   rax
    0x29b8c14: mov    r14,rsi
    0x29b8c17: mov    rbx,rdi
    0x29b8c1a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29b8c1f: lea    rsi,[rbx+0x14]
    0x29b8c23: mov    rdi,r14
    0x29b8c26: add    rsp,0x8
    0x29b8c2a: pop    rbx
    0x29b8c2b: pop    r14
    0x29b8c2d: jmp    1e4ba00 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::UnitImprovementData&)@plt>
    */
    throw "TODO: reconstruct 0x29b8c10";
}
// XP2 pending 0x29b8c40
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitImprovementData, GameCore::GOSSIP_CLEAR_CAMP>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29b8c40: push   r14
    0x29b8c42: push   rbx
    0x29b8c43: push   rax
    0x29b8c44: mov    r14,rsi
    0x29b8c47: mov    rbx,rdi
    0x29b8c4a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29b8c4f: lea    rsi,[rbx+0x14]
    0x29b8c53: mov    rdi,r14
    0x29b8c56: add    rsp,0x8
    0x29b8c5a: pop    rbx
    0x29b8c5b: pop    r14
    0x29b8c5d: jmp    1e66810 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::UnitImprovementData const&)@plt>
    */
    throw "TODO: reconstruct 0x29b8c40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_LAND_UNIT_LEVEL>
// XP2 pending 0x29ca690
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_LAND_UNIT_LEVEL>::OccurrenceInstance() {
    /* XP2 assembly
    0x29ca690: push   rbx
    0x29ca691: mov    rbx,rdi
    0x29ca694: mov    esi,0xbb858360
    0x29ca699: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29ca69e: mov    rax,QWORD PTR [rip+0x114286b]        # 3b0cf10 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, (GameCore::GossipTypes)3146089312>+0x3fff0>
    0x29ca6a5: add    rax,0x10
    0x29ca6a9: mov    QWORD PTR [rbx],rax
    0x29ca6ac: pop    rbx
    0x29ca6ad: ret
    */
    throw "TODO: reconstruct 0x29ca690";
}
// XP2 pending 0x29ca520
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_LAND_UNIT_LEVEL>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29ca520: push   rbx
    0x29ca521: mov    eax,esi
    0x29ca523: mov    rbx,rdi
    0x29ca526: mov    esi,0xbb858360
    0x29ca52b: mov    edx,eax
    0x29ca52d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29ca532: mov    rax,QWORD PTR [rip+0x11429d7]        # 3b0cf10 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, (GameCore::GossipTypes)3146089312>+0x3fff0>
    0x29ca539: add    rax,0x10
    0x29ca53d: mov    QWORD PTR [rbx],rax
    0x29ca540: pop    rbx
    0x29ca541: ret
    */
    throw "TODO: reconstruct 0x29ca520";
}
// XP2 pending 0x29ca550
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_LAND_UNIT_LEVEL>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29ca550: mov    eax,0xffffffff
    0x29ca555: ret
    */
    throw "TODO: reconstruct 0x29ca550";
}
// XP2 pending 0x29c56f0
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_LAND_UNIT_LEVEL>::GetInstanceType() {
    /* XP2 assembly
    0x29c56f0: mov    eax,0xbb858360
    0x29c56f5: ret
    */
    throw "TODO: reconstruct 0x29c56f0";
}
// XP2 pending 0x29c5700
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_LAND_UNIT_LEVEL>::CreateBase() {
    /* XP2 assembly
    0x29c5700: push   rbx
    0x29c5701: mov    edi,0x20
    0x29c5706: call   1e72570 <operator new(unsigned long)@plt>
    0x29c570b: mov    rbx,rax
    0x29c570e: mov    rdi,rbx
    0x29c5711: call   1f5f3e0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, (GameCore::GossipTypes)3146089312>::OccurrenceInstance()@plt>
    0x29c5716: mov    rax,rbx
    0x29c5719: pop    rbx
    0x29c571a: ret
    */
    throw "TODO: reconstruct 0x29c5700";
}
// XP2 pending 0x29c5620
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_LAND_UNIT_LEVEL> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_LAND_UNIT_LEVEL>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c5620: push   rbp
    0x29c5621: push   rbx
    0x29c5622: push   rax
    0x29c5623: mov    ebp,edi
    0x29c5625: mov    edi,0x20
    0x29c562a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c562f: mov    rbx,rax
    0x29c5632: mov    rdi,rbx
    0x29c5635: mov    esi,ebp
    0x29c5637: call   1ef1a90 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, (GameCore::GossipTypes)3146089312>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c563c: mov    rax,rbx
    0x29c563f: add    rsp,0x8
    0x29c5643: pop    rbx
    0x29c5644: pop    rbp
    0x29c5645: ret
    */
    throw "TODO: reconstruct 0x29c5620";
}
// XP2 pending 0x29bbed0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_LAND_UNIT_LEVEL>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bbed0: push   r15
    0x29bbed2: push   r14
    0x29bbed4: push   r13
    0x29bbed6: push   r12
    0x29bbed8: push   rbx
    0x29bbed9: sub    rsp,0x100
    0x29bbee0: mov    r12,rcx
    0x29bbee3: mov    r13,rsi
    0x29bbee6: mov    rbx,rdi
    0x29bbee9: mov    edi,DWORD PTR [rbx+0x18]
    0x29bbeec: call   1f41d40 <GameCore::Types::GetDisplayName(GameCore::UnitPromotionTypes)@plt>
    0x29bbef1: mov    r14,rax
    0x29bbef4: mov    edi,DWORD PTR [rbx+0x14]
    0x29bbef7: call   1e3f950 <GameCore::Types::GetDisplayName(GameCore::UnitTypes)@plt>
    0x29bbefc: mov    r15,rax
    0x29bbeff: lea    rsi,[rip+0x583ab4]        # 2f3f9ba <typeinfo name for GameCore::Game::Gossip::Occurrence+0x33a>
    0x29bbf06: lea    rbx,[rsp+0x80]
    0x29bbf0e: mov    rdi,rbx
    0x29bbf11: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bbf16: mov    rdi,r13
    0x29bbf19: mov    rsi,rbx
    0x29bbf1c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bbf21: lea    rdi,[rsp+0x80]
    0x29bbf29: call   1e2f960 <Localization::String::~String()@plt>
    0x29bbf2e: mov    rbx,rsp
    0x29bbf31: mov    rdi,rbx
    0x29bbf34: mov    rsi,r12
    0x29bbf37: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bbf3c: mov    rdi,r13
    0x29bbf3f: mov    rsi,rbx
    0x29bbf42: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bbf47: mov    rdi,rsp
    0x29bbf4a: call   1e2f960 <Localization::String::~String()@plt>
    0x29bbf4f: mov    rdi,r13
    0x29bbf52: mov    rsi,r15
    0x29bbf55: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bbf5a: mov    rdi,r13
    0x29bbf5d: mov    rsi,r14
    0x29bbf60: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bbf65: mov    al,0x1
    0x29bbf67: add    rsp,0x100
    0x29bbf6e: pop    rbx
    0x29bbf6f: pop    r12
    0x29bbf71: pop    r13
    0x29bbf73: pop    r14
    0x29bbf75: pop    r15
    0x29bbf77: ret
    0x29bbf78: mov    rbx,rax
    0x29bbf7b: mov    rdi,rsp
    0x29bbf7e: jmp    29bbf8b
    0x29bbf80: mov    rbx,rax
    0x29bbf83: lea    rdi,[rsp+0x80]
    0x29bbf8b: call   1e2f960 <Localization::String::~String()@plt>
    0x29bbf90: mov    rdi,rbx
    0x29bbf93: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bbed0";
}
// XP2 pending 0x29bbfa0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_LAND_UNIT_LEVEL>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29bbfa0: ret
    */
    throw "TODO: reconstruct 0x29bbfa0";
}
// XP2 pending 0x29bc080
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_LAND_UNIT_LEVEL>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29bc080: push   r14
    0x29bc082: push   rbx
    0x29bc083: push   rax
    0x29bc084: mov    r14,rsi
    0x29bc087: mov    rbx,rdi
    0x29bc08a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29bc08f: lea    rsi,[rbx+0x14]
    0x29bc093: mov    rdi,r14
    0x29bc096: add    rsp,0x8
    0x29bc09a: pop    rbx
    0x29bc09b: pop    r14
    0x29bc09d: jmp    1e886e0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::UnitPromotionData&)@plt>
    */
    throw "TODO: reconstruct 0x29bc080";
}
// XP2 pending 0x29bc0b0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_LAND_UNIT_LEVEL>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29bc0b0: push   r14
    0x29bc0b2: push   rbx
    0x29bc0b3: push   rax
    0x29bc0b4: mov    r14,rsi
    0x29bc0b7: mov    rbx,rdi
    0x29bc0ba: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bc0bf: lea    rsi,[rbx+0x14]
    0x29bc0c3: mov    rdi,r14
    0x29bc0c6: add    rsp,0x8
    0x29bc0ca: pop    rbx
    0x29bc0cb: pop    r14
    0x29bc0cd: jmp    1e2feb0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::UnitPromotionData const&)@plt>
    */
    throw "TODO: reconstruct 0x29bc0b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_NAVAL_UNIT_LEVEL>
// XP2 pending 0x29caea0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_NAVAL_UNIT_LEVEL>::OccurrenceInstance() {
    /* XP2 assembly
    0x29caea0: push   rbx
    0x29caea1: mov    rbx,rdi
    0x29caea4: mov    esi,0x3fe41141
    0x29caea9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29caeae: mov    rax,QWORD PTR [rip+0x1143eeb]        # 3b0eda0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, (GameCore::GossipTypes)1071911233>+0x417e0>
    0x29caeb5: add    rax,0x10
    0x29caeb9: mov    QWORD PTR [rbx],rax
    0x29caebc: pop    rbx
    0x29caebd: ret
    */
    throw "TODO: reconstruct 0x29caea0";
}
// XP2 pending 0x29cae00
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_NAVAL_UNIT_LEVEL>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cae00: push   rbx
    0x29cae01: mov    eax,esi
    0x29cae03: mov    rbx,rdi
    0x29cae06: mov    esi,0x3fe41141
    0x29cae0b: mov    edx,eax
    0x29cae0d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cae12: mov    rax,QWORD PTR [rip+0x1143f87]        # 3b0eda0 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, (GameCore::GossipTypes)1071911233>+0x417e0>
    0x29cae19: add    rax,0x10
    0x29cae1d: mov    QWORD PTR [rbx],rax
    0x29cae20: pop    rbx
    0x29cae21: ret
    */
    throw "TODO: reconstruct 0x29cae00";
}
// XP2 pending 0x29cae30
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_NAVAL_UNIT_LEVEL>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cae30: mov    eax,0xffffffff
    0x29cae35: ret
    */
    throw "TODO: reconstruct 0x29cae30";
}
// XP2 pending 0x29c5c30
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_NAVAL_UNIT_LEVEL>::GetInstanceType() {
    /* XP2 assembly
    0x29c5c30: mov    eax,0x3fe41141
    0x29c5c35: ret
    */
    throw "TODO: reconstruct 0x29c5c30";
}
// XP2 pending 0x29c5c40
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_NAVAL_UNIT_LEVEL>::CreateBase() {
    /* XP2 assembly
    0x29c5c40: push   rbx
    0x29c5c41: mov    edi,0x20
    0x29c5c46: call   1e72570 <operator new(unsigned long)@plt>
    0x29c5c4b: mov    rbx,rax
    0x29c5c4e: mov    rdi,rbx
    0x29c5c51: call   1e4b6a0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, (GameCore::GossipTypes)1071911233>::OccurrenceInstance()@plt>
    0x29c5c56: mov    rax,rbx
    0x29c5c59: pop    rbx
    0x29c5c5a: ret
    */
    throw "TODO: reconstruct 0x29c5c40";
}
// XP2 pending 0x29c5b90
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_NAVAL_UNIT_LEVEL> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_NAVAL_UNIT_LEVEL>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c5b90: push   rbp
    0x29c5b91: push   rbx
    0x29c5b92: push   rax
    0x29c5b93: mov    ebp,edi
    0x29c5b95: mov    edi,0x20
    0x29c5b9a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c5b9f: mov    rbx,rax
    0x29c5ba2: mov    rdi,rbx
    0x29c5ba5: mov    esi,ebp
    0x29c5ba7: call   1e8db70 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, (GameCore::GossipTypes)1071911233>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c5bac: mov    rax,rbx
    0x29c5baf: add    rsp,0x8
    0x29c5bb3: pop    rbx
    0x29c5bb4: pop    rbp
    0x29c5bb5: ret
    */
    throw "TODO: reconstruct 0x29c5b90";
}
// XP2 pending 0x29bcd30
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_NAVAL_UNIT_LEVEL>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29bcd30: push   r15
    0x29bcd32: push   r14
    0x29bcd34: push   r13
    0x29bcd36: push   r12
    0x29bcd38: push   rbx
    0x29bcd39: sub    rsp,0x100
    0x29bcd40: mov    r12,rcx
    0x29bcd43: mov    r13,rsi
    0x29bcd46: mov    rbx,rdi
    0x29bcd49: mov    edi,DWORD PTR [rbx+0x18]
    0x29bcd4c: call   1f41d40 <GameCore::Types::GetDisplayName(GameCore::UnitPromotionTypes)@plt>
    0x29bcd51: mov    r14,rax
    0x29bcd54: mov    edi,DWORD PTR [rbx+0x14]
    0x29bcd57: call   1e3f950 <GameCore::Types::GetDisplayName(GameCore::UnitTypes)@plt>
    0x29bcd5c: mov    r15,rax
    0x29bcd5f: lea    rsi,[rip+0x582ceb]        # 2f3fa51 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x3d1>
    0x29bcd66: lea    rbx,[rsp+0x80]
    0x29bcd6e: mov    rdi,rbx
    0x29bcd71: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29bcd76: mov    rdi,r13
    0x29bcd79: mov    rsi,rbx
    0x29bcd7c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29bcd81: lea    rdi,[rsp+0x80]
    0x29bcd89: call   1e2f960 <Localization::String::~String()@plt>
    0x29bcd8e: mov    rbx,rsp
    0x29bcd91: mov    rdi,rbx
    0x29bcd94: mov    rsi,r12
    0x29bcd97: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29bcd9c: mov    rdi,r13
    0x29bcd9f: mov    rsi,rbx
    0x29bcda2: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29bcda7: mov    rdi,rsp
    0x29bcdaa: call   1e2f960 <Localization::String::~String()@plt>
    0x29bcdaf: mov    rdi,r13
    0x29bcdb2: mov    rsi,r15
    0x29bcdb5: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bcdba: mov    rdi,r13
    0x29bcdbd: mov    rsi,r14
    0x29bcdc0: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29bcdc5: mov    al,0x1
    0x29bcdc7: add    rsp,0x100
    0x29bcdce: pop    rbx
    0x29bcdcf: pop    r12
    0x29bcdd1: pop    r13
    0x29bcdd3: pop    r14
    0x29bcdd5: pop    r15
    0x29bcdd7: ret
    0x29bcdd8: mov    rbx,rax
    0x29bcddb: mov    rdi,rsp
    0x29bcdde: jmp    29bcdeb
    0x29bcde0: mov    rbx,rax
    0x29bcde3: lea    rdi,[rsp+0x80]
    0x29bcdeb: call   1e2f960 <Localization::String::~String()@plt>
    0x29bcdf0: mov    rdi,rbx
    0x29bcdf3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29bcd30";
}
// XP2 pending 0x29bce00
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_NAVAL_UNIT_LEVEL>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29bce00: ret
    */
    throw "TODO: reconstruct 0x29bce00";
}
// XP2 pending 0x29bcee0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_NAVAL_UNIT_LEVEL>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29bcee0: push   r14
    0x29bcee2: push   rbx
    0x29bcee3: push   rax
    0x29bcee4: mov    r14,rsi
    0x29bcee7: mov    rbx,rdi
    0x29bceea: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29bceef: lea    rsi,[rbx+0x14]
    0x29bcef3: mov    rdi,r14
    0x29bcef6: add    rsp,0x8
    0x29bcefa: pop    rbx
    0x29bcefb: pop    r14
    0x29bcefd: jmp    1e886e0 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::UnitPromotionData&)@plt>
    */
    throw "TODO: reconstruct 0x29bcee0";
}
// XP2 pending 0x29bcf10
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::UnitPromotionData, GameCore::GOSSIP_NAVAL_UNIT_LEVEL>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29bcf10: push   r14
    0x29bcf12: push   rbx
    0x29bcf13: push   rax
    0x29bcf14: mov    r14,rsi
    0x29bcf17: mov    rbx,rdi
    0x29bcf1a: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29bcf1f: lea    rsi,[rbx+0x14]
    0x29bcf23: mov    rdi,r14
    0x29bcf26: add    rsp,0x8
    0x29bcf2a: pop    rbx
    0x29bcf2b: pop    r14
    0x29bcf2d: jmp    1e2feb0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::UnitPromotionData const&)@plt>
    */
    throw "TODO: reconstruct 0x29bcf10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDData, GameCore::GOSSIP_WMD_BUILT>
// XP2 pending 0x29cd590
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDData, GameCore::GOSSIP_WMD_BUILT>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cd590: push   rbx
    0x29cd591: mov    rbx,rdi
    0x29cd594: mov    esi,0x54a7fd65
    0x29cd599: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cd59e: mov    rax,QWORD PTR [rip+0x113949b]        # 3b06a40 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDData, (GameCore::GossipTypes)1420295525>+0x377b0>
    0x29cd5a5: add    rax,0x10
    0x29cd5a9: mov    QWORD PTR [rbx],rax
    0x29cd5ac: pop    rbx
    0x29cd5ad: ret
    */
    throw "TODO: reconstruct 0x29cd590";
}
// XP2 pending 0x29cd370
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDData, GameCore::GOSSIP_WMD_BUILT>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cd370: push   rbx
    0x29cd371: mov    eax,esi
    0x29cd373: mov    rbx,rdi
    0x29cd376: mov    esi,0x54a7fd65
    0x29cd37b: mov    edx,eax
    0x29cd37d: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cd382: mov    rax,QWORD PTR [rip+0x11396b7]        # 3b06a40 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDData, (GameCore::GossipTypes)1420295525>+0x377b0>
    0x29cd389: add    rax,0x10
    0x29cd38d: mov    QWORD PTR [rbx],rax
    0x29cd390: pop    rbx
    0x29cd391: ret
    */
    throw "TODO: reconstruct 0x29cd370";
}
// XP2 pending 0x29cd3a0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDData, GameCore::GOSSIP_WMD_BUILT>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cd3a0: mov    eax,0xffffffff
    0x29cd3a5: ret
    */
    throw "TODO: reconstruct 0x29cd3a0";
}
// XP2 pending 0x29c7880
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDData, GameCore::GOSSIP_WMD_BUILT>::GetInstanceType() {
    /* XP2 assembly
    0x29c7880: mov    eax,0x54a7fd65
    0x29c7885: ret
    */
    throw "TODO: reconstruct 0x29c7880";
}
// XP2 pending 0x29c7890
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDData, GameCore::GOSSIP_WMD_BUILT>::CreateBase() {
    /* XP2 assembly
    0x29c7890: push   rbx
    0x29c7891: mov    edi,0x20
    0x29c7896: call   1e72570 <operator new(unsigned long)@plt>
    0x29c789b: mov    rbx,rax
    0x29c789e: mov    rdi,rbx
    0x29c78a1: call   1e9d2b0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDData, (GameCore::GossipTypes)1420295525>::OccurrenceInstance()@plt>
    0x29c78a6: mov    rax,rbx
    0x29c78a9: pop    rbx
    0x29c78aa: ret
    */
    throw "TODO: reconstruct 0x29c7890";
}
// XP2 pending 0x29c7770
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDData, GameCore::GOSSIP_WMD_BUILT> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDData, GameCore::GOSSIP_WMD_BUILT>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c7770: push   rbp
    0x29c7771: push   rbx
    0x29c7772: push   rax
    0x29c7773: mov    ebp,edi
    0x29c7775: mov    edi,0x20
    0x29c777a: call   1e72570 <operator new(unsigned long)@plt>
    0x29c777f: mov    rbx,rax
    0x29c7782: mov    rdi,rbx
    0x29c7785: mov    esi,ebp
    0x29c7787: call   1efac50 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDData, (GameCore::GossipTypes)1420295525>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c778c: mov    rax,rbx
    0x29c778f: add    rsp,0x8
    0x29c7793: pop    rbx
    0x29c7794: pop    rbp
    0x29c7795: ret
    */
    throw "TODO: reconstruct 0x29c7770";
}
// XP2 pending 0x29c2bf0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDData, GameCore::GOSSIP_WMD_BUILT>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29c2bf0: push   r15
    0x29c2bf2: push   r14
    0x29c2bf4: push   r12
    0x29c2bf6: push   rbx
    0x29c2bf7: sub    rsp,0x108
    0x29c2bfe: mov    r15,rcx
    0x29c2c01: mov    rbx,rsi
    0x29c2c04: mov    r14,rdi
    0x29c2c07: lea    rsi,[rip+0x57d37f]        # 2f3ff8d <typeinfo name for GameCore::Game::Gossip::Occurrence+0x90d>
    0x29c2c0e: lea    r12,[rsp+0x88]
    0x29c2c16: mov    rdi,r12
    0x29c2c19: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c2c1e: mov    rdi,rbx
    0x29c2c21: mov    rsi,r12
    0x29c2c24: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c2c29: lea    rdi,[rsp+0x88]
    0x29c2c31: call   1e2f960 <Localization::String::~String()@plt>
    0x29c2c36: lea    r12,[rsp+0x8]
    0x29c2c3b: mov    rdi,r12
    0x29c2c3e: mov    rsi,r15
    0x29c2c41: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c2c46: mov    rdi,rbx
    0x29c2c49: mov    rsi,r12
    0x29c2c4c: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c2c51: lea    rdi,[rsp+0x8]
    0x29c2c56: call   1e2f960 <Localization::String::~String()@plt>
    0x29c2c5b: mov    esi,DWORD PTR [r14+0x14]
    0x29c2c5f: mov    rdi,rbx
    0x29c2c62: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x29c2c67: mov    al,0x1
    0x29c2c69: add    rsp,0x108
    0x29c2c70: pop    rbx
    0x29c2c71: pop    r12
    0x29c2c73: pop    r14
    0x29c2c75: pop    r15
    0x29c2c77: ret
    0x29c2c78: mov    rbx,rax
    0x29c2c7b: lea    rdi,[rsp+0x8]
    0x29c2c80: jmp    29c2c8d
    0x29c2c82: mov    rbx,rax
    0x29c2c85: lea    rdi,[rsp+0x88]
    0x29c2c8d: call   1e2f960 <Localization::String::~String()@plt>
    0x29c2c92: mov    rdi,rbx
    0x29c2c95: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c2bf0";
}
// XP2 pending 0x29c2ca0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDData, GameCore::GOSSIP_WMD_BUILT>::SendGossipToAi(GameCore::Player::Instance & viewer) const {
    /* XP2 assembly
    0x29c2ca0: push   r15
    0x29c2ca2: push   r14
    0x29c2ca4: push   rbx
    0x29c2ca5: mov    r14,rsi
    0x29c2ca8: mov    rbx,rdi
    0x29c2cab: mov    edi,DWORD PTR [rbx+0x10]
    0x29c2cae: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x29c2cb3: mov    r15,rax
    0x29c2cb6: mov    rdi,r14
    0x29c2cb9: call   1ee2e50 <GameCore::Player::Instance::EditStats()@plt>
    0x29c2cbe: mov    edx,DWORD PTR [rbx+0x14]
    0x29c2cc1: mov    rdi,rax
    0x29c2cc4: mov    rsi,r15
    0x29c2cc7: pop    rbx
    0x29c2cc8: pop    r14
    0x29c2cca: pop    r15
    0x29c2ccc: jmp    1f99c90 <GameCore::Player::Stats::OnPlayerBuiltWMD(GameCore::Player::Instance*, int)@plt>
    */
    throw "TODO: reconstruct 0x29c2ca0";
}
// XP2 pending 0x29c2db0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDData, GameCore::GOSSIP_WMD_BUILT>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29c2db0: push   r14
    0x29c2db2: push   rbx
    0x29c2db3: push   rax
    0x29c2db4: mov    r14,rsi
    0x29c2db7: mov    rbx,rdi
    0x29c2dba: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29c2dbf: lea    rsi,[rbx+0x14]
    0x29c2dc3: mov    rdi,r14
    0x29c2dc6: add    rsp,0x8
    0x29c2dca: pop    rbx
    0x29c2dcb: pop    r14
    0x29c2dcd: jmp    1f40a10 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::WMDData&)@plt>
    */
    throw "TODO: reconstruct 0x29c2db0";
}
// XP2 pending 0x29c2de0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDData, GameCore::GOSSIP_WMD_BUILT>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29c2de0: push   r14
    0x29c2de2: push   rbx
    0x29c2de3: push   rax
    0x29c2de4: mov    r14,rsi
    0x29c2de7: mov    rbx,rdi
    0x29c2dea: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29c2def: lea    rsi,[rbx+0x14]
    0x29c2df3: mov    rdi,r14
    0x29c2df6: add    rsp,0x8
    0x29c2dfa: pop    rbx
    0x29c2dfb: pop    r14
    0x29c2dfd: jmp    1e8cd50 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::WMDData const&)@plt>
    */
    throw "TODO: reconstruct 0x29c2de0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDStrikeData, GameCore::GOSSIP_WMD_CITY_STRIKE>
// XP2 pending 0x29cd7d0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDStrikeData, GameCore::GOSSIP_WMD_CITY_STRIKE>::OccurrenceInstance() {
    /* XP2 assembly
    0x29cd7d0: push   rbx
    0x29cd7d1: mov    rbx,rdi
    0x29cd7d4: mov    esi,0x88a69c05
    0x29cd7d9: call   1f1d540 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes)@plt>
    0x29cd7de: mov    rax,QWORD PTR [rip+0x114f06b]        # 3b1c850 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDStrikeData, (GameCore::GossipTypes)2292620293>+0x4d460>
    0x29cd7e5: add    rax,0x10
    0x29cd7e9: mov    QWORD PTR [rbx],rax
    0x29cd7ec: pop    rbx
    0x29cd7ed: ret
    */
    throw "TODO: reconstruct 0x29cd7d0";
}
// XP2 pending 0x29cd5b0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDStrikeData, GameCore::GOSSIP_WMD_CITY_STRIKE>::OccurrenceInstance(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29cd5b0: push   rbx
    0x29cd5b1: mov    eax,esi
    0x29cd5b3: mov    rbx,rdi
    0x29cd5b6: mov    esi,0x88a69c05
    0x29cd5bb: mov    edx,eax
    0x29cd5bd: call   1ed8570 <GameCore::Game::Gossip::Occurrence::Occurrence(GameCore::GossipTypes, GameCore::PlayerTypes)@plt>
    0x29cd5c2: mov    rax,QWORD PTR [rip+0x114f287]        # 3b1c850 <vtable for GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDStrikeData, (GameCore::GossipTypes)2292620293>+0x4d460>
    0x29cd5c9: add    rax,0x10
    0x29cd5cd: mov    QWORD PTR [rbx],rax
    0x29cd5d0: pop    rbx
    0x29cd5d1: ret
    */
    throw "TODO: reconstruct 0x29cd5b0";
}
// XP2 pending 0x29cd5e0
GameCore::PlayerTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDStrikeData, GameCore::GOSSIP_WMD_CITY_STRIKE>::GetOtherPlayer() const {
    /* XP2 assembly
    0x29cd5e0: mov    eax,0xffffffff
    0x29cd5e5: ret
    */
    throw "TODO: reconstruct 0x29cd5e0";
}
// XP2 pending 0x29c79c0
GameCore::GossipTypes GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDStrikeData, GameCore::GOSSIP_WMD_CITY_STRIKE>::GetInstanceType() {
    /* XP2 assembly
    0x29c79c0: mov    eax,0x88a69c05
    0x29c79c5: ret
    */
    throw "TODO: reconstruct 0x29c79c0";
}
// XP2 pending 0x29c79d0
GameCore::Game::Gossip::Occurrence * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDStrikeData, GameCore::GOSSIP_WMD_CITY_STRIKE>::CreateBase() {
    /* XP2 assembly
    0x29c79d0: push   rbx
    0x29c79d1: mov    edi,0x20
    0x29c79d6: call   1e72570 <operator new(unsigned long)@plt>
    0x29c79db: mov    rbx,rax
    0x29c79de: mov    rdi,rbx
    0x29c79e1: call   1e51f70 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDStrikeData, (GameCore::GossipTypes)2292620293>::OccurrenceInstance()@plt>
    0x29c79e6: mov    rax,rbx
    0x29c79e9: pop    rbx
    0x29c79ea: ret
    */
    throw "TODO: reconstruct 0x29c79d0";
}
// XP2 pending 0x29c78b0
GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDStrikeData, GameCore::GOSSIP_WMD_CITY_STRIKE> * GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDStrikeData, GameCore::GOSSIP_WMD_CITY_STRIKE>::Create(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x29c78b0: push   rbp
    0x29c78b1: push   rbx
    0x29c78b2: push   rax
    0x29c78b3: mov    ebp,edi
    0x29c78b5: mov    edi,0x20
    0x29c78ba: call   1e72570 <operator new(unsigned long)@plt>
    0x29c78bf: mov    rbx,rax
    0x29c78c2: mov    rdi,rbx
    0x29c78c5: mov    esi,ebp
    0x29c78c7: call   1ea57a0 <GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDStrikeData, (GameCore::GossipTypes)2292620293>::OccurrenceInstance(GameCore::PlayerTypes)@plt>
    0x29c78cc: mov    rax,rbx
    0x29c78cf: add    rsp,0x8
    0x29c78d3: pop    rbx
    0x29c78d4: pop    rbp
    0x29c78d5: ret
    */
    throw "TODO: reconstruct 0x29c78b0";
}
// XP2 pending 0x29c2ed0
bool GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDStrikeData, GameCore::GOSSIP_WMD_CITY_STRIKE>::GetDescription(Localization::String & szGossip, const GameCore::Player::Instance & kViewedPlayer, Localization::String & szCivInfo) const {
    /* XP2 assembly
    0x29c2ed0: push   r15
    0x29c2ed2: push   r14
    0x29c2ed4: push   r12
    0x29c2ed6: push   rbx
    0x29c2ed7: sub    rsp,0x108
    0x29c2ede: mov    r15,rcx
    0x29c2ee1: mov    r12,rsi
    0x29c2ee4: mov    rbx,rdi
    0x29c2ee7: call   1f62f10 <GameCore::Definitions::GetWMDDefinitions()@plt>
    0x29c2eec: mov    esi,DWORD PTR [rbx+0x14]
    0x29c2eef: mov    rdi,rax
    0x29c2ef2: call   1e57b20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::WMD>::At(unsigned int) const@plt>
    0x29c2ef7: mov    r14,rax
    0x29c2efa: lea    rsi,[rip+0x57d0a1]        # 2f3ffa2 <typeinfo name for GameCore::Game::Gossip::Occurrence+0x922>
    0x29c2f01: lea    rbx,[rsp+0x88]
    0x29c2f09: mov    rdi,rbx
    0x29c2f0c: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x29c2f11: mov    rdi,r12
    0x29c2f14: mov    rsi,rbx
    0x29c2f17: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29c2f1c: lea    rdi,[rsp+0x88]
    0x29c2f24: call   1e2f960 <Localization::String::~String()@plt>
    0x29c2f29: lea    rbx,[rsp+0x8]
    0x29c2f2e: mov    rdi,rbx
    0x29c2f31: mov    rsi,r15
    0x29c2f34: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x29c2f39: mov    rdi,r12
    0x29c2f3c: mov    rsi,rbx
    0x29c2f3f: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x29c2f44: lea    rdi,[rsp+0x8]
    0x29c2f49: call   1e2f960 <Localization::String::~String()@plt>
    0x29c2f4e: mov    rdi,r14
    0x29c2f51: call   1e48090 <GameCore::Definition::WMD::GetName() const@plt>
    0x29c2f56: mov    rdi,r12
    0x29c2f59: mov    rsi,rax
    0x29c2f5c: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29c2f61: mov    al,0x1
    0x29c2f63: add    rsp,0x108
    0x29c2f6a: pop    rbx
    0x29c2f6b: pop    r12
    0x29c2f6d: pop    r14
    0x29c2f6f: pop    r15
    0x29c2f71: ret
    0x29c2f72: mov    rbx,rax
    0x29c2f75: lea    rdi,[rsp+0x8]
    0x29c2f7a: jmp    29c2f87
    0x29c2f7c: mov    rbx,rax
    0x29c2f7f: lea    rdi,[rsp+0x88]
    0x29c2f87: call   1e2f960 <Localization::String::~String()@plt>
    0x29c2f8c: mov    rdi,rbx
    0x29c2f8f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x29c2ed0";
}
// XP2 pending 0x29c2fa0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDStrikeData, GameCore::GOSSIP_WMD_CITY_STRIKE>::SendGossipToAi(GameCore::Player::Instance & p) const {
    /* XP2 assembly
    0x29c2fa0: ret
    */
    throw "TODO: reconstruct 0x29c2fa0";
}
// XP2 pending 0x29c3080
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDStrikeData, GameCore::GOSSIP_WMD_CITY_STRIKE>::Read(Serialization::IStream & kLoadFrom) {
    /* XP2 assembly
    0x29c3080: push   r14
    0x29c3082: push   rbx
    0x29c3083: push   rax
    0x29c3084: mov    r14,rsi
    0x29c3087: mov    rbx,rdi
    0x29c308a: call   1ee3240 <GameCore::Game::Gossip::Occurrence::Read(Serialization::IStream&)@plt>
    0x29c308f: lea    rsi,[rbx+0x14]
    0x29c3093: mov    rdi,r14
    0x29c3096: add    rsp,0x8
    0x29c309a: pop    rbx
    0x29c309b: pop    r14
    0x29c309d: jmp    1e30e40 <Serialization::operator>>(Serialization::IStream&, GameCore::Game::Gossip::WMDStrikeData&)@plt>
    */
    throw "TODO: reconstruct 0x29c3080";
}
// XP2 pending 0x29c30b0
void GameCore::Game::Gossip::OccurrenceInstance<GameCore::Game::Gossip::WMDStrikeData, GameCore::GOSSIP_WMD_CITY_STRIKE>::Write(Serialization::OStream & kSaveTo) const {
    /* XP2 assembly
    0x29c30b0: push   r14
    0x29c30b2: push   rbx
    0x29c30b3: push   rax
    0x29c30b4: mov    r14,rsi
    0x29c30b7: mov    rbx,rdi
    0x29c30ba: call   1f2bf90 <GameCore::Game::Gossip::Occurrence::Write(Serialization::OStream&) const@plt>
    0x29c30bf: lea    rsi,[rbx+0x14]
    0x29c30c3: mov    rdi,r14
    0x29c30c6: add    rsp,0x8
    0x29c30ca: pop    rbx
    0x29c30cb: pop    r14
    0x29c30cd: jmp    1f8c9b0 <Serialization::operator<<(Serialization::OStream&, GameCore::Game::Gossip::WMDStrikeData const&)@plt>
    */
    throw "TODO: reconstruct 0x29c30b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::PlotData
// XP2 pending 0x29c8980
GameCore::Game::Gossip::PlotData::PlotData() {
    /* XP2 assembly
    0x29c8980: jmp    1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    */
    throw "TODO: reconstruct 0x29c8980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Gossip::RockConcertData
// XP2 pending 0x29cbff0
GameCore::Game::Gossip::RockConcertData::RockConcertData() {
    /* XP2 assembly
    0x29cbff0: add    rdi,0x8
    0x29cbff4: jmp    1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    */
    throw "TODO: reconstruct 0x29cbff0";
}
// XP2 pending 0x29cc0a0
GameCore::Game::Gossip::RockConcertData::~RockConcertData() {
    /* XP2 assembly
    0x29cc0a0: add    rdi,0x8
    0x29cc0a4: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x29cc0a0";
}
#endif // XP2 scaffold
