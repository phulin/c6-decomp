#include "xp2/GameCore/Diplomacy/Manager.hpp"

namespace xp2::GameCore::Diplomacy {

// XP2 pending 0x2911220
const char * Manager::GetSafeKeyName(unsigned int uiKey) {
    /* XP2 assembly
    0x2911220: push   rax
    0x2911221: call   1f0d8a0 <GameCore::Diplomacy::Manager::GetKeyName(unsigned int)@plt>
    0x2911226: test   rax,rax
    0x2911229: lea    rcx,[rip+0x4ecd41]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x2911230: cmove  rax,rcx
    0x2911234: pop    rcx
    0x2911235: ret
    */
    xp2::unimplemented(0x2911220);
}

// XP2 pending 0x2911240
const char * Manager::GetKeyNameOrNumber(unsigned int uiKey, char * pszBuffer, unsigned int uiBufferSize) {
    /* XP2 assembly
    0x2911240: push   rbp
    0x2911241: push   r15
    0x2911243: push   r14
    0x2911245: push   rbx
    0x2911246: push   rax
    0x2911247: mov    r15d,edx
    0x291124a: mov    r14,rsi
    0x291124d: mov    ebp,edi
    0x291124f: call   1f0d8a0 <GameCore::Diplomacy::Manager::GetKeyName(unsigned int)@plt>
    0x2911254: mov    rbx,rax
    0x2911257: test   rbx,rbx
    0x291125a: je     291128e
    0x291125c: test   r14,r14
    0x291125f: je     291126f
    0x2911261: mov    edx,r15d
    0x2911264: mov    rdi,r14
    0x2911267: mov    rsi,rbx
    0x291126a: call   1fa44e0 <Platform::strncpy(char*, char const*, unsigned long)@plt>
    0x291126f: mov    rdi,rbx
    0x2911272: call   1eb9150 <strlen@plt>
    0x2911277: add    r15d,0xffffffff
    0x291127b: cmp    rax,r15
    0x291127e: mov    rax,rbx
    0x2911281: cmovb  rax,r14
    0x2911285: test   r14,r14
    0x2911288: cmove  rax,rbx
    0x291128c: jmp    29112ac
    0x291128e: test   r14,r14
    0x2911291: je     29112a9
    0x2911293: mov    esi,r15d
    0x2911296: lea    rdx,[rip+0x6742e8]        # 2f85585 <typeinfo name for GameCore::Messages::PlayerSwap+0x125>
    0x291129d: xor    eax,eax
    0x291129f: mov    rdi,r14
    0x29112a2: mov    ecx,ebp
    0x29112a4: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x29112a9: mov    rax,r14
    0x29112ac: add    rsp,0x8
    0x29112b0: pop    rbx
    0x29112b1: pop    r14
    0x29112b3: pop    r15
    0x29112b5: pop    rbp
    0x29112b6: ret
    */
    xp2::unimplemented(0x2911240);
}

// XP2 pending 0x2912270
void Manager::Log(const GameCore::Diplomacy::Statement::Instance * pkStatement, const char * szMessage) {
    /* XP2 assembly
    0x2912270: push   rbp
    0x2912271: push   r15
    0x2912273: push   r14
    0x2912275: push   r13
    0x2912277: push   r12
    0x2912279: push   rbx
    0x291227a: sub    rsp,0x368
    0x2912281: mov    r14,rsi
    0x2912284: mov    rbx,rdi
    0x2912287: test   rbx,rbx
    0x291228a: je     2912471
    0x2912290: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2912295: mov    rcx,QWORD PTR [rax]
    0x2912298: mov    esi,0x29df0af7
    0x291229d: mov    rdi,rax
    0x29122a0: call   QWORD PTR [rcx+0x48]
    0x29122a3: mov    r15,rax
    0x29122a6: test   r15,r15
    0x29122a9: je     2912471
    0x29122af: mov    rax,QWORD PTR [r15]
    0x29122b2: mov    rdi,r15
    0x29122b5: call   QWORD PTR [rax+0x38]
    0x29122b8: test   al,al
    0x29122ba: je     2912471
    0x29122c0: lea    rdi,[rsp+0x258]
    0x29122c8: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x29122cd: lea    rdi,[rsp+0x148]
    0x29122d5: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x29122da: lea    rdi,[rsp+0x38]
    0x29122df: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x29122e4: mov    rax,QWORD PTR [r15]
    0x29122e7: mov    r12,QWORD PTR [rax+0x10]
    0x29122eb: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x29122f0: mov    rdi,rax
    0x29122f3: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x29122f8: mov    ebp,eax
    0x29122fa: mov    rdi,rbx
    0x29122fd: call   1f70bb0 <GameCore::Diplomacy::Statement::Instance::GetFromPlayer() const@plt>
    0x2912302: mov    DWORD PTR [rsp+0x2c],eax
    0x2912306: mov    rdi,rbx
    0x2912309: call   1f72ac0 <GameCore::Diplomacy::Statement::Instance::GetToPlayer() const@plt>
    0x291230e: mov    DWORD PTR [rsp+0x28],eax
    0x2912312: mov    rdi,rbx
    0x2912315: call   1f84700 <GameCore::Diplomacy::Statement::Instance::GetInitiator() const@plt>
    0x291231a: mov    DWORD PTR [rsp+0x24],eax
    0x291231e: mov    rdi,rbx
    0x2912321: call   1f9d830 <GameCore::Diplomacy::Statement::Instance::GetType() const@plt>
    0x2912326: mov    r13d,eax
    0x2912329: lea    rdi,[rsp+0x18]
    0x291232e: lea    rsi,[rsp+0x258]
    0x2912336: call   1f7adf0 <String::Buffer<256u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x291233b: mov    DWORD PTR [rsp+0x20],ebp
    0x291233f: mov    QWORD PTR [rsp+0x30],r12
    0x2912344: lea    rdi,[rsp+0x18]
    0x2912349: call   1eafae0 <String::Buffer<256u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x291234e: mov    rbp,rax
    0x2912351: lea    rdi,[rsp+0x258]
    0x2912359: call   1e54630 <String::Buffer<256u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x291235e: mov    edi,r13d
    0x2912361: mov    rsi,rbp
    0x2912364: mov    edx,eax
    0x2912366: call   1f6b590 <GameCore::Diplomacy::Manager::GetKeyNameOrNumber(unsigned int, char*, unsigned int)@plt>
    0x291236b: mov    r13,rax
    0x291236e: mov    rdi,rbx
    0x2912371: call   1ecea40 <GameCore::Diplomacy::Statement::Instance::GetSubType() const@plt>
    0x2912376: mov    ebp,eax
    0x2912378: lea    rdi,[rsp+0x10]
    0x291237d: lea    rsi,[rsp+0x148]
    0x2912385: call   1f7adf0 <String::Buffer<256u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x291238a: lea    rdi,[rsp+0x10]
    0x291238f: call   1eafae0 <String::Buffer<256u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x2912394: mov    r12,rax
    0x2912397: lea    rdi,[rsp+0x148]
    0x291239f: call   1e54630 <String::Buffer<256u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x29123a4: mov    edi,ebp
    0x29123a6: mov    rsi,r12
    0x29123a9: mov    edx,eax
    0x29123ab: call   1f6b590 <GameCore::Diplomacy::Manager::GetKeyNameOrNumber(unsigned int, char*, unsigned int)@plt>
    0x29123b0: mov    r12,rax
    0x29123b3: mov    rdi,rbx
    0x29123b6: call   1ef7b20 <GameCore::Diplomacy::Statement::Instance::GetResponseType() const@plt>
    0x29123bb: mov    ebx,eax
    0x29123bd: lea    rdi,[rsp+0x8]
    0x29123c2: lea    rsi,[rsp+0x38]
    0x29123c7: call   1f7adf0 <String::Buffer<256u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x29123cc: lea    rdi,[rsp+0x8]
    0x29123d1: call   1eafae0 <String::Buffer<256u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x29123d6: mov    rbp,rax
    0x29123d9: lea    rdi,[rsp+0x38]
    0x29123de: call   1e54630 <String::Buffer<256u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x29123e3: mov    edi,ebx
    0x29123e5: mov    rsi,rbp
    0x29123e8: mov    edx,eax
    0x29123ea: call   1f6b590 <GameCore::Diplomacy::Manager::GetKeyNameOrNumber(unsigned int, char*, unsigned int)@plt>
    0x29123ef: mov    rbx,rax
    0x29123f2: test   r14,r14
    0x29123f5: lea    rbp,[rip+0x4ea956]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29123fc: cmovne rbp,r14
    0x2912400: lea    rsi,[rip+0x61d9be]        # 2f2fdc5 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x4a5>
    0x2912407: mov    eax,0x0
    0x291240c: mov    rdi,r15
    0x291240f: mov    edx,DWORD PTR [rsp+0x20]
    0x2912413: mov    ecx,DWORD PTR [rsp+0x2c]
    0x2912417: mov    r8d,DWORD PTR [rsp+0x28]
    0x291241c: mov    r9d,DWORD PTR [rsp+0x24]
    0x2912421: push   rbp
    0x2912422: push   rbx
    0x2912423: push   r12
    0x2912425: push   r13
    0x2912427: call   QWORD PTR [rsp+0x50]
    0x291242b: add    rsp,0x20
    0x291242f: lea    rdi,[rsp+0x8]
    0x2912434: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2912439: lea    rdi,[rsp+0x10]
    0x291243e: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2912443: lea    rdi,[rsp+0x18]
    0x2912448: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x291244d: lea    rdi,[rsp+0x38]
    0x2912452: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2912457: lea    rdi,[rsp+0x148]
    0x291245f: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2912464: lea    rdi,[rsp+0x258]
    0x291246c: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2912471: add    rsp,0x368
    0x2912478: pop    rbx
    0x2912479: pop    r12
    0x291247b: pop    r13
    0x291247d: pop    r14
    0x291247f: pop    r15
    0x2912481: pop    rbp
    0x2912482: ret
    0x2912483: mov    rbx,rax
    0x2912486: jmp    29124c7
    0x2912488: mov    rbx,rax
    0x291248b: jmp    29124d4
    0x291248d: mov    rbx,rax
    0x2912490: lea    rdi,[rsp+0x8]
    0x2912495: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x291249a: jmp    291249f
    0x291249c: mov    rbx,rax
    0x291249f: lea    rdi,[rsp+0x10]
    0x29124a4: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x29124a9: jmp    29124ae
    0x29124ab: mov    rbx,rax
    0x29124ae: lea    rdi,[rsp+0x18]
    0x29124b3: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x29124b8: jmp    29124bd
    0x29124ba: mov    rbx,rax
    0x29124bd: lea    rdi,[rsp+0x38]
    0x29124c2: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x29124c7: lea    rdi,[rsp+0x148]
    0x29124cf: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x29124d4: lea    rdi,[rsp+0x258]
    0x29124dc: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x29124e1: mov    rdi,rbx
    0x29124e4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2912270);
}

// XP2 pending 0x2912990
void Manager::Log(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, const char * szMessage) {
    /* XP2 assembly
    0x2912990: push   rbp
    0x2912991: push   r15
    0x2912993: push   r14
    0x2912995: push   r12
    0x2912997: push   rbx
    0x2912998: mov    rbx,rdx
    0x291299b: mov    r14d,esi
    0x291299e: mov    r15d,edi
    0x29129a1: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x29129a6: mov    rcx,QWORD PTR [rax]
    0x29129a9: mov    esi,0x29df0af7
    0x29129ae: mov    rdi,rax
    0x29129b1: call   QWORD PTR [rcx+0x48]
    0x29129b4: mov    rbp,rax
    0x29129b7: test   rbp,rbp
    0x29129ba: je     2912a11
    0x29129bc: mov    rax,QWORD PTR [rbp+0x0]
    0x29129c0: mov    rdi,rbp
    0x29129c3: call   QWORD PTR [rax+0x38]
    0x29129c6: test   al,al
    0x29129c8: je     2912a11
    0x29129ca: mov    rax,QWORD PTR [rbp+0x0]
    0x29129ce: mov    r12,QWORD PTR [rax+0x10]
    0x29129d2: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x29129d7: mov    rdi,rax
    0x29129da: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x29129df: mov    ecx,eax
    0x29129e1: test   rbx,rbx
    0x29129e4: lea    r9,[rip+0x4ea367]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x29129eb: cmovne r9,rbx
    0x29129ef: lea    rsi,[rip+0x61d3f0]        # 2f2fde6 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x4c6>
    0x29129f6: xor    eax,eax
    0x29129f8: mov    rdi,rbp
    0x29129fb: mov    edx,ecx
    0x29129fd: mov    ecx,r15d
    0x2912a00: mov    r8d,r14d
    0x2912a03: mov    r11,r12
    0x2912a06: pop    rbx
    0x2912a07: pop    r12
    0x2912a09: pop    r14
    0x2912a0b: pop    r15
    0x2912a0d: pop    rbp
    0x2912a0e: jmp    r11
    0x2912a11: pop    rbx
    0x2912a12: pop    r12
    0x2912a14: pop    r14
    0x2912a16: pop    r15
    0x2912a18: pop    rbp
    0x2912a19: ret
    */
    xp2::unimplemented(0x2912990);
}

// XP2 pending 0x2912fe0
void Manager::Log(const GameCore::Diplomacy::Action::Instance * pkAction, const char * szMessage) {
    /* XP2 assembly
    0x2912fe0: push   rbp
    0x2912fe1: push   r15
    0x2912fe3: push   r14
    0x2912fe5: push   r13
    0x2912fe7: push   r12
    0x2912fe9: push   rbx
    0x2912fea: sub    rsp,0x248
    0x2912ff1: mov    r14,rsi
    0x2912ff4: mov    rbx,rdi
    0x2912ff7: test   rbx,rbx
    0x2912ffa: je     2913161
    0x2913000: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2913005: mov    rcx,QWORD PTR [rax]
    0x2913008: mov    esi,0x29df0af7
    0x291300d: mov    rdi,rax
    0x2913010: call   QWORD PTR [rcx+0x48]
    0x2913013: mov    r15,rax
    0x2913016: test   r15,r15
    0x2913019: je     2913161
    0x291301f: mov    rax,QWORD PTR [r15]
    0x2913022: mov    rdi,r15
    0x2913025: call   QWORD PTR [rax+0x38]
    0x2913028: test   al,al
    0x291302a: je     2913161
    0x2913030: lea    rdi,[rsp+0x138]
    0x2913038: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x291303d: lea    rdi,[rsp+0x28]
    0x2913042: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x2913047: mov    rax,QWORD PTR [r15]
    0x291304a: mov    rax,QWORD PTR [rax+0x10]
    0x291304e: mov    QWORD PTR [rsp+0x20],rax
    0x2913053: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2913058: mov    rdi,rax
    0x291305b: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2913060: mov    DWORD PTR [rsp+0x1c],eax
    0x2913064: mov    rdi,rbx
    0x2913067: call   1f4f230 <GameCore::Diplomacy::Action::Instance::GetFromPlayer() const@plt>
    0x291306c: mov    DWORD PTR [rsp+0x18],eax
    0x2913070: mov    rdi,rbx
    0x2913073: call   1eeba70 <GameCore::Diplomacy::Action::Instance::GetToPlayer() const@plt>
    0x2913078: mov    r13d,eax
    0x291307b: mov    rdi,rbx
    0x291307e: call   1ec6170 <GameCore::Diplomacy::Action::Instance::GetType() const@plt>
    0x2913083: mov    r12d,eax
    0x2913086: lea    rdi,[rsp+0x10]
    0x291308b: lea    rsi,[rsp+0x138]
    0x2913093: call   1f7adf0 <String::Buffer<256u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x2913098: lea    rdi,[rsp+0x10]
    0x291309d: call   1eafae0 <String::Buffer<256u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x29130a2: mov    rbp,rax
    0x29130a5: lea    rdi,[rsp+0x138]
    0x29130ad: call   1e54630 <String::Buffer<256u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x29130b2: mov    edi,r12d
    0x29130b5: mov    rsi,rbp
    0x29130b8: mov    edx,eax
    0x29130ba: call   1f6b590 <GameCore::Diplomacy::Manager::GetKeyNameOrNumber(unsigned int, char*, unsigned int)@plt>
    0x29130bf: mov    r12,rax
    0x29130c2: mov    rdi,rbx
    0x29130c5: call   1f3e520 <GameCore::Diplomacy::Action::Instance::GetSubType() const@plt>
    0x29130ca: mov    ebx,eax
    0x29130cc: lea    rdi,[rsp+0x8]
    0x29130d1: lea    rsi,[rsp+0x28]
    0x29130d6: call   1f7adf0 <String::Buffer<256u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x29130db: lea    rdi,[rsp+0x8]
    0x29130e0: call   1eafae0 <String::Buffer<256u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x29130e5: mov    rbp,rax
    0x29130e8: lea    rdi,[rsp+0x28]
    0x29130ed: call   1e54630 <String::Buffer<256u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x29130f2: mov    edi,ebx
    0x29130f4: mov    rsi,rbp
    0x29130f7: mov    edx,eax
    0x29130f9: call   1f6b590 <GameCore::Diplomacy::Manager::GetKeyNameOrNumber(unsigned int, char*, unsigned int)@plt>
    0x29130fe: mov    rbp,rax
    0x2913101: test   r14,r14
    0x2913104: lea    rbx,[rip+0x4e9c47]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x291310b: cmovne rbx,r14
    0x291310f: lea    rsi,[rip+0x61cced]        # 2f2fe03 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x4e3>
    0x2913116: mov    eax,0x0
    0x291311b: mov    rdi,r15
    0x291311e: mov    edx,DWORD PTR [rsp+0x1c]
    0x2913122: mov    ecx,DWORD PTR [rsp+0x18]
    0x2913126: mov    r8d,r13d
    0x2913129: mov    r9,r12
    0x291312c: push   rbx
    0x291312d: push   rbp
    0x291312e: call   QWORD PTR [rsp+0x30]
    0x2913132: add    rsp,0x10
    0x2913136: lea    rdi,[rsp+0x8]
    0x291313b: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2913140: lea    rdi,[rsp+0x10]
    0x2913145: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x291314a: lea    rdi,[rsp+0x28]
    0x291314f: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2913154: lea    rdi,[rsp+0x138]
    0x291315c: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2913161: add    rsp,0x248
    0x2913168: pop    rbx
    0x2913169: pop    r12
    0x291316b: pop    r13
    0x291316d: pop    r14
    0x291316f: pop    r15
    0x2913171: pop    rbp
    0x2913172: ret
    0x2913173: mov    rbx,rax
    0x2913176: jmp    29131a3
    0x2913178: mov    rbx,rax
    0x291317b: lea    rdi,[rsp+0x8]
    0x2913180: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2913185: jmp    291318a
    0x2913187: mov    rbx,rax
    0x291318a: lea    rdi,[rsp+0x10]
    0x291318f: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2913194: jmp    2913199
    0x2913196: mov    rbx,rax
    0x2913199: lea    rdi,[rsp+0x28]
    0x291319e: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x29131a3: lea    rdi,[rsp+0x138]
    0x29131ab: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x29131b0: mov    rdi,rbx
    0x29131b3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2912fe0);
}

// XP2 pending 0x2914040
bool Manager::FindTextKey(char * pszOutputBuffer, unsigned int uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::MoodTypes::Type eMood, GameCore::PlayerTypes toPlayer) {
    /* XP2 assembly
    0x2914040: push   rbp
    0x2914041: push   r15
    0x2914043: push   r14
    0x2914045: push   r12
    0x2914047: push   rbx
    0x2914048: sub    rsp,0x110
    0x291404f: mov    r14d,r8d
    0x2914052: mov    ebx,ecx
    0x2914054: mov    r15d,esi
    0x2914057: mov    r12,rdi
    0x291405a: mov    rdi,rsp
    0x291405d: mov    rsi,rdx
    0x2914060: call   1fb40e0 <String::Buffer<256u, (String::Encoding)0>::Buffer(char const*)@plt>
    0x2914065: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x291406a: mov    rdi,rax
    0x291406d: mov    esi,ebx
    0x291406f: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2914074: mov    rbp,rax
    0x2914077: mov    rdi,rsp
    0x291407a: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x291407f: mov    rbx,rax
    0x2914082: xor    esi,esi
    0x2914084: mov    rdi,rbp
    0x2914087: call   1fb94b8 <GameCore::Configuration::Player::Instance::GetLeaderTypeName(bool) const@plt>
    0x291408c: mov    rdi,r12
    0x291408f: mov    esi,r15d
    0x2914092: mov    rdx,rbx
    0x2914095: mov    rcx,rax
    0x2914098: mov    r8d,r14d
    0x291409b: call   2914120 <GameCore::Diplomacy::FindLeaderTextKey(char*, unsigned int, char const*, char const*, GameCore::Diplomacy::MoodTypes::Type)>
    0x29140a0: mov    bl,0x1
    0x29140a2: test   al,al
    0x29140a4: jne    29140ec
    0x29140a6: mov    rdi,rsp
    0x29140a9: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29140ae: lea    rcx,[rip+0x5f3847]        # 2f078fc <typeinfo name for GameCore::City::Commands::XP2::Purchase+0x25c>
    0x29140b5: mov    rdi,r12
    0x29140b8: mov    esi,r15d
    0x29140bb: mov    rdx,rax
    0x29140be: mov    r8d,r14d
    0x29140c1: call   2914120 <GameCore::Diplomacy::FindLeaderTextKey(char*, unsigned int, char const*, char const*, GameCore::Diplomacy::MoodTypes::Type)>
    0x29140c6: test   al,al
    0x29140c8: jne    29140ec
    0x29140ca: mov    rdi,rsp
    0x29140cd: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29140d2: lea    rcx,[rip+0x6146db]        # 2f287b4 <GameCore::Configuration::Game::CurrentVersion+0x2ed8>
    0x29140d9: mov    rdi,r12
    0x29140dc: mov    esi,r15d
    0x29140df: mov    rdx,rax
    0x29140e2: mov    r8d,r14d
    0x29140e5: call   2914120 <GameCore::Diplomacy::FindLeaderTextKey(char*, unsigned int, char const*, char const*, GameCore::Diplomacy::MoodTypes::Type)>
    0x29140ea: mov    ebx,eax
    0x29140ec: mov    rdi,rsp
    0x29140ef: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x29140f4: mov    eax,ebx
    0x29140f6: add    rsp,0x110
    0x29140fd: pop    rbx
    0x29140fe: pop    r12
    0x2914100: pop    r14
    0x2914102: pop    r15
    0x2914104: pop    rbp
    0x2914105: ret
    0x2914106: mov    rbx,rax
    0x2914109: mov    rdi,rsp
    0x291410c: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2914111: mov    rdi,rbx
    0x2914114: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2914040);
}

// XP2 pending 0x29143a0
bool Manager::FindReasonTextKey(char * pszOutputBuffer, unsigned int uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason) {
    /* XP2 assembly
    0x29143a0: push   rbp
    0x29143a1: push   r15
    0x29143a3: push   r14
    0x29143a5: push   r13
    0x29143a7: push   r12
    0x29143a9: push   rbx
    0x29143aa: push   rax
    0x29143ab: mov    r14d,r9d
    0x29143ae: mov    ebx,r8d
    0x29143b1: mov    ebp,ecx
    0x29143b3: mov    r15,rdx
    0x29143b6: mov    r12d,esi
    0x29143b9: mov    r13,rdi
    0x29143bc: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x29143c1: mov    rdi,rax
    0x29143c4: mov    esi,ebp
    0x29143c6: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x29143cb: mov    rbp,rax
    0x29143ce: xor    esi,esi
    0x29143d0: mov    rdi,rbp
    0x29143d3: call   1fb94b8 <GameCore::Configuration::Player::Instance::GetLeaderTypeName(bool) const@plt>
    0x29143d8: mov    rdi,r13
    0x29143db: mov    esi,r12d
    0x29143de: mov    rdx,r15
    0x29143e1: mov    rcx,rax
    0x29143e4: mov    r8d,ebx
    0x29143e7: mov    r9d,r14d
    0x29143ea: call   2914440 <GameCore::Diplomacy::FindLeaderReasonTextKey(char*, unsigned int, char const*, char const*, GameCore::Diplomacy::AI::AiReasonTypes::Type, unsigned int)>
    0x29143ef: test   al,al
    0x29143f1: je     2914404
    0x29143f3: mov    al,0x1
    0x29143f5: add    rsp,0x8
    0x29143f9: pop    rbx
    0x29143fa: pop    r12
    0x29143fc: pop    r13
    0x29143fe: pop    r14
    0x2914400: pop    r15
    0x2914402: pop    rbp
    0x2914403: ret
    0x2914404: xor    esi,esi
    0x2914406: mov    rdi,rbp
    0x2914409: call   1fb94b8 <GameCore::Configuration::Player::Instance::GetLeaderTypeName(bool) const@plt>
    0x291440e: mov    r8d,0xffffffff
    0x2914414: mov    rdi,r13
    0x2914417: mov    esi,r12d
    0x291441a: mov    rdx,r15
    0x291441d: mov    rcx,rax
    0x2914420: mov    r9d,r14d
    0x2914423: add    rsp,0x8
    0x2914427: pop    rbx
    0x2914428: pop    r12
    0x291442a: pop    r13
    0x291442c: pop    r14
    0x291442e: pop    r15
    0x2914430: pop    rbp
    0x2914431: jmp    2914440 <GameCore::Diplomacy::FindLeaderReasonTextKey(char*, unsigned int, char const*, char const*, GameCore::Diplomacy::AI::AiReasonTypes::Type, unsigned int)>
    */
    xp2::unimplemented(0x29143a0);
}

// XP2 pending 0x2914760
xp2::Type<"Localization::String"> Manager::FindReasonAgendaTextKey(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason) {
    /* XP2 assembly
    0x2914760: push   rbp
    0x2914761: push   r15
    0x2914763: push   r14
    0x2914765: push   r13
    0x2914767: push   r12
    0x2914769: push   rbx
    0x291476a: sub    rsp,0x2e8
    0x2914771: mov    r12d,r8d
    0x2914774: mov    ebp,ecx
    0x2914776: mov    r14d,edx
    0x2914779: mov    DWORD PTR [rsp+0xc],esi
    0x291477d: mov    rbx,rdi
    0x2914780: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2914785: mov    rdi,rax
    0x2914788: mov    esi,r14d
    0x291478b: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2914790: mov    rdi,rbx
    0x2914793: call   1eeb740 <Localization::String::String()@plt>
    0x2914798: mov    rax,rbp
    0x291479b: mov    QWORD PTR [rsp+0x30],rax
    0x29147a0: lea    eax,[rbp-0x3]
    0x29147a3: mov    rbp,rbx
    0x29147a6: cmp    eax,0x1
    0x29147a9: ja     2914a23
    0x29147af: mov    r15,rbp
    0x29147b2: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x29147b7: mov    rdi,rax
    0x29147ba: mov    esi,DWORD PTR [rsp+0xc]
    0x29147be: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29147c3: mov    rbp,rax
    0x29147c6: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x29147cb: mov    rdi,rax
    0x29147ce: mov    esi,r14d
    0x29147d1: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x29147d6: mov    r14,rax
    0x29147d9: mov    rdi,rbp
    0x29147dc: call   1edb750 <GameCore::Player::Instance::GetAgendas() const@plt>
    0x29147e1: mov    rbx,rax
    0x29147e4: mov    QWORD PTR [rsp+0x28],r14
    0x29147e9: mov    QWORD PTR [rsp+0x10],rbp
    0x29147ee: mov    rdi,rbx
    0x29147f1: call   1f84c00 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x29147f6: mov    r14,rax
    0x29147f9: mov    rdi,rbx
    0x29147fc: call   1ea9110 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2914801: mov    QWORD PTR [rsp+0x38],rax
    0x2914806: cmp    r14,rax
    0x2914809: mov    rbp,r15
    0x291480c: je     2914a23
    0x2914812: mov    QWORD PTR [rsp+0x20],rbp
    0x2914817: cmp    DWORD PTR [r14],0xffffffff
    0x291481b: je     29148e0
    0x2914821: call   1ef1980 <GameCore::Definitions::GetAgendaDefinitions()@plt>
    0x2914826: mov    esi,DWORD PTR [r14]
    0x2914829: mov    rdi,rax
    0x291482c: call   1f39790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Agenda>::Find(unsigned int) const@plt>
    0x2914831: mov    QWORD PTR [rsp+0x18],rax
    0x2914836: test   rax,rax
    0x2914839: je     29148e0
    0x291483f: mov    rdi,QWORD PTR [rsp+0x18]
    0x2914844: call   1e36590 <GameCore::Definition::Agenda::GetTraitCollection() const@plt>
    0x2914849: mov    rbx,rax
    0x291484c: mov    rdi,rbx
    0x291484f: call   1f5df70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::begin() const@plt>
    0x2914854: mov    r13,rax
    0x2914857: mov    rdi,rbx
    0x291485a: call   1e5c8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::end() const@plt>
    0x291485f: mov    QWORD PTR [rsp+0x40],rax
    0x2914864: cmp    r13,rax
    0x2914867: je     29148e0
    0x2914869: nop    DWORD PTR [rax+0x0]
    0x2914870: mov    rdi,QWORD PTR [r13+0x0]
    0x2914874: test   rdi,rdi
    0x2914877: je     29148cb
    0x2914879: call   1e5a470 <GameCore::Definition::Trait::GetModifierCollection() const@plt>
    0x291487e: mov    rbp,rax
    0x2914881: mov    rdi,rbp
    0x2914884: call   1e354a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>::begin() const@plt>
    0x2914889: mov    rbx,rax
    0x291488c: mov    rdi,rbp
    0x291488f: mov    rbp,QWORD PTR [rsp+0x20]
    0x2914894: call   1e63b30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier>::end() const@plt>
    0x2914899: mov    r15,rax
    0x291489c: cmp    rbx,r15
    0x291489f: je     29148cb
    0x29148a1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x29148b0: mov    rdi,QWORD PTR [rbx]
    0x29148b3: test   rdi,rdi
    0x29148b6: je     29148c2
    0x29148b8: call   1f63400 <GameCore::Definition::TraitModifier::GetModifierIdHash() const@plt>
    0x29148bd: cmp    eax,r12d
    0x29148c0: je     29148f4
    0x29148c2: add    rbx,0x8
    0x29148c6: cmp    r15,rbx
    0x29148c9: jne    29148b0
    0x29148cb: add    r13,0x8
    0x29148cf: cmp    r13,QWORD PTR [rsp+0x40]
    0x29148d4: jne    2914870
    0x29148d6: cs nop WORD PTR [rax+rax*1+0x0]
    0x29148e0: add    r14,0x4
    0x29148e4: cmp    r14,QWORD PTR [rsp+0x38]
    0x29148e9: jne    2914817
    0x29148ef: jmp    2914a23
    0x29148f4: mov    rdi,QWORD PTR [rsp+0x28]
    0x29148f9: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x29148fe: mov    rdi,rax
    0x2914901: mov    esi,DWORD PTR [rsp+0xc]
    0x2914905: call   1fb89b8 <GameCore::Player::Diplomacy::GetVisibilityOn(GameCore::PlayerTypes) const@plt>
    0x291490a: mov    ebx,eax
    0x291490c: mov    esi,DWORD PTR [r14]
    0x291490f: mov    rdi,QWORD PTR [rsp+0x10]
    0x2914914: call   1f01f20 <GameCore::Player::Instance::GetVisibilityForAgenda(GameCore::AgendaTypes) const@plt>
    0x2914919: cmp    ebx,eax
    0x291491b: jl     2914a23
    0x2914921: lea    rsi,[rip+0x61b421]        # 2f2fd49 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x429>
    0x2914928: lea    rdi,[rsp+0x1d8]
    0x2914930: call   1fb40e0 <String::Buffer<256u, (String::Encoding)0>::Buffer(char const*)@plt>
    0x2914935: lea    rsi,[rip+0x61b42f]        # 2f2fd6b <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x44b>
    0x291493c: lea    rdi,[rsp+0xc8]
    0x2914944: call   1fb40e0 <String::Buffer<256u, (String::Encoding)0>::Buffer(char const*)@plt>
    0x2914949: mov    rbx,QWORD PTR [rsp+0x10]
    0x291494e: cmp    DWORD PTR [rsp+0x30],0x3
    0x2914953: jne    291497e
    0x2914955: lea    rdi,[rsp+0x1d8]
    0x291495d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2914962: lea    rdi,[rsp+0x48]
    0x2914967: mov    rsi,rax
    0x291496a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x291496f: lea    rsi,[rsp+0x48]
    0x2914974: mov    rdi,rbp
    0x2914977: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x291497c: jmp    29149a5
    0x291497e: lea    rdi,[rsp+0xc8]
    0x2914986: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x291498b: lea    rdi,[rsp+0x48]
    0x2914990: mov    rsi,rax
    0x2914993: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2914998: lea    rsi,[rsp+0x48]
    0x291499d: mov    rdi,rbp
    0x29149a0: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x29149a5: lea    rdi,[rsp+0x48]
    0x29149aa: call   1e2f960 <Localization::String::~String()@plt>
    0x29149af: mov    rdi,rbx
    0x29149b2: call   1e93b50 <GameCore::Player::Instance::GetName() const@plt>
    0x29149b7: mov    rdi,rbp
    0x29149ba: mov    rsi,rax
    0x29149bd: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29149c2: mov    rdi,rbp
    0x29149c5: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29149ca: lea    rdx,[rip+0x6514de]        # 2f65eaf <Serialization::CurrentVersion+0x43>
    0x29149d1: mov    rdi,rbp
    0x29149d4: mov    esi,eax
    0x29149d6: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x29149db: mov    rdi,QWORD PTR [rsp+0x18]
    0x29149e0: call   1f660c0 <GameCore::Definition::Agenda::GetName() const@plt>
    0x29149e5: mov    rdi,rbp
    0x29149e8: mov    rsi,rax
    0x29149eb: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x29149f0: mov    rdi,rbp
    0x29149f3: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x29149f8: lea    rdx,[rip+0x51f728]        # 2e34127 <typeinfo name for std::__1::__function::__base<int (int, GameCore::Definition::Project const* const&)>+0x347>
    0x29149ff: mov    rdi,rbp
    0x2914a02: mov    esi,eax
    0x2914a04: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2914a09: lea    rdi,[rsp+0xc8]
    0x2914a11: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2914a16: lea    rdi,[rsp+0x1d8]
    0x2914a1e: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2914a23: mov    rax,rbp
    0x2914a26: add    rsp,0x2e8
    0x2914a2d: pop    rbx
    0x2914a2e: pop    r12
    0x2914a30: pop    r13
    0x2914a32: pop    r14
    0x2914a34: pop    r15
    0x2914a36: pop    rbp
    0x2914a37: ret
    0x2914a38: jmp    2914a3c
    0x2914a3a: jmp    2914a5a
    0x2914a3c: mov    rbx,rax
    0x2914a3f: lea    rdi,[rsp+0x48]
    0x2914a44: call   1e2f960 <Localization::String::~String()@plt>
    0x2914a49: jmp    2914a5d
    0x2914a4b: jmp    2914a5a
    0x2914a4d: mov    rbx,rax
    0x2914a50: jmp    2914a6a
    0x2914a52: jmp    2914a88
    0x2914a54: jmp    2914a88
    0x2914a56: jmp    2914a80
    0x2914a58: jmp    2914a80
    0x2914a5a: mov    rbx,rax
    0x2914a5d: lea    rdi,[rsp+0xc8]
    0x2914a65: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2914a6a: lea    rdi,[rsp+0x1d8]
    0x2914a72: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2914a77: mov    rbp,QWORD PTR [rsp+0x20]
    0x2914a7c: jmp    2914a8b
    0x2914a7e: jmp    2914a80
    0x2914a80: mov    rbx,rax
    0x2914a83: mov    rbp,r15
    0x2914a86: jmp    2914a8b
    0x2914a88: mov    rbx,rax
    0x2914a8b: mov    rdi,rbp
    0x2914a8e: call   1e2f960 <Localization::String::~String()@plt>
    0x2914a93: mov    rdi,rbx
    0x2914a96: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2914760);
}

} // namespace xp2::GameCore::Diplomacy
