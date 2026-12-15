#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Game/Gossip/OccurrenceInstance.hpp"

namespace GameCore::Game::Gossip::detail {

// XP2 pending 0x29b6f40
// XP2 pending 0x29b7280
bool Describe(const Occurrence&, const AgendaData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29b6f40);
}

// XP2 pending 0x29b7820
bool Describe(const Occurrence&, const AnarchyData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29b7820);
}

// XP2 pending 0x29b7ae0
// XP2 pending 0x29be2b0
bool Describe(const Occurrence&, const ArtifactData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29b7ae0);
}

// XP2 pending 0x29b8740
bool Describe(const Occurrence&, const CityBuildingData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29b8740);
}

// XP2 pending 0x29c3760
bool DescribeWonderStarted(const Occurrence&, const CityBuildingData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29c3760);
}

// XP2 pending 0x29b7da0
// XP2 pending 0x29b8080
// XP2 pending 0x29b8fa0
// XP2 pending 0x29bdcf0
bool Describe(const Occurrence&, const CityData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29b7da0);
}

// XP2 pending 0x29b8d10
bool DescribeCityBesieged(const Occurrence&, const CityData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29b8d10);
}

// XP2 pending 0x29bab30
bool Describe(const Occurrence&, const CityDistrictData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29bab30);
}

// XP2 pending 0x29b9850
bool Describe(const Occurrence&, const CityStateData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29b9850);
}

// XP2 pending 0x29b9270
bool Describe(const Occurrence&, const ConquerCityData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29b9270);
}

// XP2 pending 0x29b9b10
void SendGossipToAi(const OccurrenceInstance<ConquerCityData, GossipTypes::GOSSIP_CONQUER_CITY>&, Player::Instance&) {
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
    xp2::unimplemented(0x29b9b10);
}

// XP2 pending 0x29b9b60
bool DescribeConquerCity(const Occurrence&, const ConquerCityData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29b9b60);
}

// XP2 pending 0x29bbbd0
bool Describe(const Occurrence&, const GovernmentData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29bbbd0);
}

// XP2 pending 0x29bb920
bool Describe(const Occurrence&, const GreatPersonData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29bb920);
}

// XP2 pending 0x29b7560
// XP2 pending 0x29b9550
// XP2 pending 0x29ba1e0
// XP2 pending 0x29ba4b0
// XP2 pending 0x29ba770
// XP2 pending 0x29bb3a0
// XP2 pending 0x29bae00
// XP2 pending 0x29bb0d0
// XP2 pending 0x29be830
// XP2 pending 0x29c1b40
// XP2 pending 0x29c1ea0
bool Describe(const Occurrence&, const OtherPlayerData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29b7560);
}

// XP2 pending 0x29bc190
// XP2 pending 0x29c3460
bool DescribeWarPlans(const Occurrence&, const OtherPlayerData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29bc190);
}

// XP2 pending 0x29c1c10
void SendGossipToAi(const OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_TRADE_DEAL>&, Player::Instance&) {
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
    xp2::unimplemented(0x29c1c10);
}

// XP2 pending 0x29c1f70
void SendGossipToAi(const OccurrenceInstance<OtherPlayerData, GossipTypes::GOSSIP_TRADE_RENEGE>&, Player::Instance&) {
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
    xp2::unimplemented(0x29c1f70);
}

// XP2 pending 0x29bd340
bool Describe(const Occurrence&, const PlayerBeliefData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29bd340);
}

// XP2 pending 0x29b9f40
bool Describe(const Occurrence&, const PlayerCivicData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29b9f40);
}

// XP2 pending 0x29bb660
bool Describe(const Occurrence&, const PlayerEraData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29bb660);
}

// XP2 pending 0x29bca30
bool Describe(const Occurrence&, const PlayerFeatureData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29bca30);
}

// XP2 pending 0x29be540
bool Describe(const Occurrence&, const PlayerReligionData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29be540);
}

// XP2 pending 0x29bc460
bool DescribeInquisitionLaunched(const Occurrence&, const PlayerReligionData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29bc460);
}

// XP2 pending 0x29bd050
bool DescribeNewReligiousMajority(const Occurrence&, const PlayerReligionData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29bd050);
}

// XP2 pending 0x29beb90
bool Describe(const Occurrence&, const PlayerTechData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29beb90);
}

// XP2 pending 0x29b8390
bool Describe(const Occurrence&, const PlotData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29b8390);
}

// XP2 pending 0x29bc710
bool DescribeNationalParkCreated(const Occurrence&, const PlotData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29bc710);
}

// XP2 pending 0x29bd9f0
bool Describe(const Occurrence&, const PolicyData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29bd9f0);
}

// XP2 pending 0x29bdff0
// XP2 pending 0x29bf4b0
bool Describe(const Occurrence&, const ProjectData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29bdff0);
}

// XP2 pending 0x29bee80
bool Describe(const Occurrence&, const RandomEventData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29bee80);
}

// XP2 pending 0x29bf1b0
bool Describe(const Occurrence&, const RockConcertData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29bf1b0);
}

// XP2 pending 0x29bf7a0
// XP2 pending 0x29bfe70
// XP2 pending 0x29c0210
// XP2 pending 0x29c05b0
// XP2 pending 0x29c0950
// XP2 pending 0x29c0cf0
// XP2 pending 0x29c1090
// XP2 pending 0x29c1430
// XP2 pending 0x29c17d0
bool Describe(const Occurrence&, const SpyData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29bf7a0);
}

// XP2 pending 0x29bfb40
bool DescribeSpyCaptured(const Occurrence&, const SpyData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29bfb40);
}

// XP2 pending 0x29bfc40
void SendGossipToAi(const OccurrenceInstance<SpyData, GossipTypes::GOSSIP_SPY_CAPTURED>&, Player::Instance&) {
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
    xp2::unimplemented(0x29bfc40);
}

// XP2 pending 0x29c28b0
bool Describe(const Occurrence&, const StrategyData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29c28b0);
}

// XP2 pending 0x29c21f0
bool Describe(const Occurrence&, const UnitData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29c21f0);
}

// XP2 pending 0x29c2530
bool DescribeTrainUnit(const Occurrence&, const UnitData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29c2530);
}

// XP2 pending 0x29c31a0
bool DescribeWmdStrike(const Occurrence&, const UnitData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29c31a0);
}

// XP2 pending 0x29bd600
bool Describe(const Occurrence&, const UnitImprovementBuildingData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29bd600);
}

// XP2 pending 0x29b8a50
bool Describe(const Occurrence&, const UnitImprovementData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29b8a50);
}

// XP2 pending 0x29bbed0
// XP2 pending 0x29bcd30
bool Describe(const Occurrence&, const UnitPromotionData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29bbed0);
}

// XP2 pending 0x29c2bf0
bool Describe(const Occurrence&, const WMDData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29c2bf0);
}

// XP2 pending 0x29c2ca0
void SendGossipToAi(const OccurrenceInstance<WMDData, GossipTypes::GOSSIP_WMD_BUILT>&, Player::Instance&) {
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
    xp2::unimplemented(0x29c2ca0);
}

// XP2 pending 0x29c2ed0
bool Describe(const Occurrence&, const WMDStrikeData&, Localization::String&, const Player::Instance&, Localization::String&) {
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
    xp2::unimplemented(0x29c2ed0);
}

void SendGossipToAi(const Occurrence&, Player::Instance&) {}

} // namespace GameCore::Game::Gossip::detail
