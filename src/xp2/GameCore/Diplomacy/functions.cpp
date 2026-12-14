#include "xp2/GameCore/Diplomacy/functions.hpp"

namespace xp2::GameCore::Diplomacy {

// XP2 pending 0x2914120
bool FindLeaderTextKey(char * pszOutputBuffer, unsigned int uiOutputLength, const char * pszKey, const char * pszLeaderKey, GameCore::Diplomacy::MoodTypes::Type eMood) {
    /* XP2 assembly
    0x2914120: push   rbp
    0x2914121: push   r15
    0x2914123: push   r14
    0x2914125: push   r12
    0x2914127: push   rbx
    0x2914128: sub    rsp,0x220
    0x291412f: mov    r12d,r8d
    0x2914132: mov    rbx,rcx
    0x2914135: mov    r14d,esi
    0x2914138: mov    r15,rdi
    0x291413b: lea    rbp,[rsp+0x110]
    0x2914143: mov    rdi,rbp
    0x2914146: mov    rsi,rdx
    0x2914149: call   1fb40e0 <String::Buffer<256u, (String::Encoding)0>::Buffer(char const*)@plt>
    0x291414e: lea    rsi,[rip+0x61bccd]        # 2f2fe22 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x502>
    0x2914155: mov    rdi,rbp
    0x2914158: mov    rdx,rbx
    0x291415b: call   1fa6840 <String::Buffer<256u, (String::Encoding)0>::Replace(char const*, char const*)@plt>
    0x2914160: mov    rdi,rsp
    0x2914163: lea    rsi,[rsp+0x110]
    0x291416b: call   1ef5530 <String::Buffer<256u, (String::Encoding)0>::Buffer(String::Buffer<256u, (String::Encoding)0> const&)@plt>
    0x2914170: mov    edi,r12d
    0x2914173: call   1f0d8a0 <GameCore::Diplomacy::Manager::GetKeyName(unsigned int)@plt>
    0x2914178: lea    rsi,[rip+0x61bcad]        # 2f2fe2c <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x50c>
    0x291417f: mov    rdi,rsp
    0x2914182: mov    rdx,rax
    0x2914185: call   1fa6840 <String::Buffer<256u, (String::Encoding)0>::Replace(char const*, char const*)@plt>
    0x291418a: call   1e4d260 <Localization::GetStringDictionary()@plt>
    0x291418f: mov    r12,rax
    0x2914192: mov    rbx,rsp
    0x2914195: mov    rdi,rbx
    0x2914198: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x291419d: mov    rbp,rax
    0x29141a0: mov    rdi,rbx
    0x29141a3: call   1e2bb20 <String::Buffer<256u, (String::Encoding)0>::GetLength() const@plt>
    0x29141a8: mov    rdi,r12
    0x29141ab: mov    rsi,rbp
    0x29141ae: mov    edx,eax
    0x29141b0: call   1f500c0 <Localization::StringDictionary::HasKey(char const*, unsigned int) const@plt>
    0x29141b5: test   al,al
    0x29141b7: je     29141f4
    0x29141b9: mov    r12b,0x1
    0x29141bc: test   r15,r15
    0x29141bf: je     2914344
    0x29141c5: mov    ebx,r14d
    0x29141c8: mov    r14,rsp
    0x29141cb: mov    rdi,r14
    0x29141ce: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29141d3: mov    rbp,rax
    0x29141d6: mov    rdi,r14
    0x29141d9: call   1e2bb20 <String::Buffer<256u, (String::Encoding)0>::GetLength() const@plt>
    0x29141de: mov    rdi,r15
    0x29141e1: mov    rsi,rbx
    0x29141e4: mov    rdx,rbp
    0x29141e7: mov    rcx,rax
    0x29141ea: call   1e2dd40 <Platform::strncpy_s(char*, unsigned long, char const*, unsigned long)@plt>
    0x29141ef: jmp    2914344
    0x29141f4: mov    rdi,rsp
    0x29141f7: lea    rsi,[rsp+0x110]
    0x29141ff: call   1ee8950 <String::Buffer<256u, (String::Encoding)0>::operator=(String::Buffer<256u, (String::Encoding)0> const&)@plt>
    0x2914204: lea    rsi,[rip+0x61bc21]        # 2f2fe2c <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x50c>
    0x291420b: lea    rdx,[rip+0x6145a2]        # 2f287b4 <GameCore::Configuration::Game::CurrentVersion+0x2ed8>
    0x2914212: mov    rdi,rsp
    0x2914215: call   1fa6840 <String::Buffer<256u, (String::Encoding)0>::Replace(char const*, char const*)@plt>
    0x291421a: call   1e4d260 <Localization::GetStringDictionary()@plt>
    0x291421f: mov    r12,rax
    0x2914222: mov    rbx,rsp
    0x2914225: mov    rdi,rbx
    0x2914228: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x291422d: mov    rbp,rax
    0x2914230: mov    rdi,rbx
    0x2914233: call   1e2bb20 <String::Buffer<256u, (String::Encoding)0>::GetLength() const@plt>
    0x2914238: mov    rdi,r12
    0x291423b: mov    rsi,rbp
    0x291423e: mov    edx,eax
    0x2914240: call   1f500c0 <Localization::StringDictionary::HasKey(char const*, unsigned int) const@plt>
    0x2914245: test   al,al
    0x2914247: je     2914284
    0x2914249: mov    r12b,0x1
    0x291424c: test   r15,r15
    0x291424f: je     2914344
    0x2914255: mov    ebx,r14d
    0x2914258: mov    r14,rsp
    0x291425b: mov    rdi,r14
    0x291425e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2914263: mov    rbp,rax
    0x2914266: mov    rdi,r14
    0x2914269: call   1e2bb20 <String::Buffer<256u, (String::Encoding)0>::GetLength() const@plt>
    0x291426e: mov    rdi,r15
    0x2914271: mov    rsi,rbx
    0x2914274: mov    rdx,rbp
    0x2914277: mov    rcx,rax
    0x291427a: call   1e2dd40 <Platform::strncpy_s(char*, unsigned long, char const*, unsigned long)@plt>
    0x291427f: jmp    2914344
    0x2914284: mov    rdi,rsp
    0x2914287: lea    rsi,[rsp+0x110]
    0x291428f: call   1ee8950 <String::Buffer<256u, (String::Encoding)0>::operator=(String::Buffer<256u, (String::Encoding)0> const&)@plt>
    0x2914294: lea    rsi,[rip+0x61bb91]        # 2f2fe2c <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x50c>
    0x291429b: lea    rdx,[rip+0x627d5f]        # 2f3c001 <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0xf41>
    0x29142a2: mov    rdi,rsp
    0x29142a5: call   1fa6840 <String::Buffer<256u, (String::Encoding)0>::Replace(char const*, char const*)@plt>
    0x29142aa: call   1e4d260 <Localization::GetStringDictionary()@plt>
    0x29142af: mov    r12,rax
    0x29142b2: mov    rbx,rsp
    0x29142b5: mov    rdi,rbx
    0x29142b8: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29142bd: mov    rbp,rax
    0x29142c0: mov    rdi,rbx
    0x29142c3: call   1e2bb20 <String::Buffer<256u, (String::Encoding)0>::GetLength() const@plt>
    0x29142c8: mov    rdi,r12
    0x29142cb: mov    rsi,rbp
    0x29142ce: mov    edx,eax
    0x29142d0: call   1f500c0 <Localization::StringDictionary::HasKey(char const*, unsigned int) const@plt>
    0x29142d5: test   al,al
    0x29142d7: je     291430d
    0x29142d9: mov    r12b,0x1
    0x29142dc: test   r15,r15
    0x29142df: je     2914344
    0x29142e1: mov    ebx,r14d
    0x29142e4: mov    r14,rsp
    0x29142e7: mov    rdi,r14
    0x29142ea: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29142ef: mov    rbp,rax
    0x29142f2: mov    rdi,r14
    0x29142f5: call   1e2bb20 <String::Buffer<256u, (String::Encoding)0>::GetLength() const@plt>
    0x29142fa: mov    rdi,r15
    0x29142fd: mov    rsi,rbx
    0x2914300: mov    rdx,rbp
    0x2914303: mov    rcx,rax
    0x2914306: call   1e2dd40 <Platform::strncpy_s(char*, unsigned long, char const*, unsigned long)@plt>
    0x291430b: jmp    2914344
    0x291430d: test   r15,r15
    0x2914310: je     2914341
    0x2914312: mov    ebx,r14d
    0x2914315: lea    r14,[rsp+0x110]
    0x291431d: mov    rdi,r14
    0x2914320: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2914325: mov    rbp,rax
    0x2914328: mov    rdi,r14
    0x291432b: call   1e2bb20 <String::Buffer<256u, (String::Encoding)0>::GetLength() const@plt>
    0x2914330: mov    rdi,r15
    0x2914333: mov    rsi,rbx
    0x2914336: mov    rdx,rbp
    0x2914339: mov    rcx,rax
    0x291433c: call   1e2dd40 <Platform::strncpy_s(char*, unsigned long, char const*, unsigned long)@plt>
    0x2914341: xor    r12d,r12d
    0x2914344: mov    rdi,rsp
    0x2914347: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x291434c: lea    rdi,[rsp+0x110]
    0x2914354: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2914359: mov    eax,r12d
    0x291435c: add    rsp,0x220
    0x2914363: pop    rbx
    0x2914364: pop    r12
    0x2914366: pop    r14
    0x2914368: pop    r15
    0x291436a: pop    rbp
    0x291436b: ret
    0x291436c: jmp    291436e
    0x291436e: mov    rbx,rax
    0x2914371: jmp    291437e
    0x2914373: mov    rbx,rax
    0x2914376: mov    rdi,rsp
    0x2914379: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x291437e: lea    rdi,[rsp+0x110]
    0x2914386: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x291438b: mov    rdi,rbx
    0x291438e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2914120);
}

// XP2 pending 0x2914440
bool FindLeaderReasonTextKey(char * pszOutputBuffer, unsigned int uiOutputLength, const char * pszKey, const char * pszLeaderKey, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason) {
    /* XP2 assembly
    0x2914440: push   rbp
    0x2914441: push   r15
    0x2914443: push   r14
    0x2914445: push   r12
    0x2914447: push   rbx
    0x2914448: sub    rsp,0x220
    0x291444f: mov    ebx,r9d
    0x2914452: mov    ebp,r8d
    0x2914455: mov    r12,rcx
    0x2914458: mov    r14d,esi
    0x291445b: mov    r15,rdi
    0x291445e: lea    rdi,[rsp+0x110]
    0x2914466: mov    rsi,rdx
    0x2914469: call   1fb40e0 <String::Buffer<256u, (String::Encoding)0>::Buffer(char const*)@plt>
    0x291446e: add    ebp,0x1
    0x2914471: cmp    ebp,0x5
    0x2914474: ja     29144f2
    0x2914476: lea    rax,[rip+0x61b403]        # 2f2f880 <typeinfo name for GameCore::Diplomacy::Action::StatementResult+0x30>
    0x291447d: movsxd rcx,DWORD PTR [rax+rbp*4]
    0x2914481: add    rcx,rax
    0x2914484: jmp    rcx
    0x2914486: mov    rdi,rsp
    0x2914489: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x291448e: mov    edi,ebx
    0x2914490: call   1f0d8a0 <GameCore::Diplomacy::Manager::GetKeyName(unsigned int)@plt>
    0x2914495: mov    rcx,rax
    0x2914498: lea    rsi,[rip+0x61b9b2]        # 2f2fe51 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x531>
    0x291449f: mov    rdi,rsp
    0x29144a2: xor    eax,eax
    0x29144a4: mov    rdx,rcx
    0x29144a7: call   1ed0cc0 <String::Buffer<256u, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x29144ac: mov    rdi,rsp
    0x29144af: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29144b4: lea    rsi,[rip+0x61b979]        # 2f2fe34 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x514>
    0x29144bb: lea    rdi,[rsp+0x110]
    0x29144c3: mov    rdx,rax
    0x29144c6: call   1fa6840 <String::Buffer<256u, (String::Encoding)0>::Replace(char const*, char const*)@plt>
    0x29144cb: mov    rdi,rsp
    0x29144ce: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x29144d3: jmp    2914527
    0x29144d5: lea    rsi,[rip+0x61b958]        # 2f2fe34 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x514>
    0x29144dc: lea    rdx,[rip+0x61b978]        # 2f2fe5b <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x53b>
    0x29144e3: lea    rdi,[rsp+0x110]
    0x29144eb: call   1fa6840 <String::Buffer<256u, (String::Encoding)0>::Replace(char const*, char const*)@plt>
    0x29144f0: jmp    2914527
    0x29144f2: lea    rdi,[rsp+0x110]
    0x29144fa: call   1e2bb20 <String::Buffer<256u, (String::Encoding)0>::GetLength() const@plt>
    0x29144ff: test   rax,rax
    0x2914502: jne    2914527
    0x2914504: xor    r12d,r12d
    0x2914507: jmp    291470b
    0x291450c: lea    rsi,[rip+0x61b921]        # 2f2fe34 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x514>
    0x2914513: lea    rdx,[rip+0x61b924]        # 2f2fe3e <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x51e>
    0x291451a: lea    rdi,[rsp+0x110]
    0x2914522: call   1fa6840 <String::Buffer<256u, (String::Encoding)0>::Replace(char const*, char const*)@plt>
    0x2914527: mov    rdi,rsp
    0x291452a: lea    rsi,[rsp+0x110]
    0x2914532: call   1ef5530 <String::Buffer<256u, (String::Encoding)0>::Buffer(String::Buffer<256u, (String::Encoding)0> const&)@plt>
    0x2914537: lea    rsi,[rip+0x61b8e4]        # 2f2fe22 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x502>
    0x291453e: mov    rdi,rsp
    0x2914541: mov    rdx,r12
    0x2914544: call   1fa6840 <String::Buffer<256u, (String::Encoding)0>::Replace(char const*, char const*)@plt>
    0x2914549: call   1e4d260 <Localization::GetStringDictionary()@plt>
    0x291454e: mov    r12,rax
    0x2914551: mov    rbp,rsp
    0x2914554: mov    rdi,rbp
    0x2914557: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x291455c: mov    rbx,rax
    0x291455f: mov    rdi,rbp
    0x2914562: call   1e2bb20 <String::Buffer<256u, (String::Encoding)0>::GetLength() const@plt>
    0x2914567: mov    rdi,r12
    0x291456a: mov    rsi,rbx
    0x291456d: mov    edx,eax
    0x291456f: call   1f500c0 <Localization::StringDictionary::HasKey(char const*, unsigned int) const@plt>
    0x2914574: test   al,al
    0x2914576: je     29145b3
    0x2914578: mov    r12b,0x1
    0x291457b: test   r15,r15
    0x291457e: je     2914703
    0x2914584: mov    ebx,r14d
    0x2914587: mov    r14,rsp
    0x291458a: mov    rdi,r14
    0x291458d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2914592: mov    rbp,rax
    0x2914595: mov    rdi,r14
    0x2914598: call   1e2bb20 <String::Buffer<256u, (String::Encoding)0>::GetLength() const@plt>
    0x291459d: mov    rdi,r15
    0x29145a0: mov    rsi,rbx
    0x29145a3: mov    rdx,rbp
    0x29145a6: mov    rcx,rax
    0x29145a9: call   1e2dd40 <Platform::strncpy_s(char*, unsigned long, char const*, unsigned long)@plt>
    0x29145ae: jmp    2914703
    0x29145b3: mov    rdi,rsp
    0x29145b6: lea    rsi,[rsp+0x110]
    0x29145be: call   1ee8950 <String::Buffer<256u, (String::Encoding)0>::operator=(String::Buffer<256u, (String::Encoding)0> const&)@plt>
    0x29145c3: lea    rsi,[rip+0x61b858]        # 2f2fe22 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x502>
    0x29145ca: lea    rdx,[rip+0x5f332b]        # 2f078fc <typeinfo name for GameCore::City::Commands::XP2::Purchase+0x25c>
    0x29145d1: mov    rdi,rsp
    0x29145d4: call   1fa6840 <String::Buffer<256u, (String::Encoding)0>::Replace(char const*, char const*)@plt>
    0x29145d9: call   1e4d260 <Localization::GetStringDictionary()@plt>
    0x29145de: mov    r12,rax
    0x29145e1: mov    rbp,rsp
    0x29145e4: mov    rdi,rbp
    0x29145e7: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29145ec: mov    rbx,rax
    0x29145ef: mov    rdi,rbp
    0x29145f2: call   1e2bb20 <String::Buffer<256u, (String::Encoding)0>::GetLength() const@plt>
    0x29145f7: mov    rdi,r12
    0x29145fa: mov    rsi,rbx
    0x29145fd: mov    edx,eax
    0x29145ff: call   1f500c0 <Localization::StringDictionary::HasKey(char const*, unsigned int) const@plt>
    0x2914604: test   al,al
    0x2914606: je     2914643
    0x2914608: mov    r12b,0x1
    0x291460b: test   r15,r15
    0x291460e: je     2914703
    0x2914614: mov    ebx,r14d
    0x2914617: mov    r14,rsp
    0x291461a: mov    rdi,r14
    0x291461d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2914622: mov    rbp,rax
    0x2914625: mov    rdi,r14
    0x2914628: call   1e2bb20 <String::Buffer<256u, (String::Encoding)0>::GetLength() const@plt>
    0x291462d: mov    rdi,r15
    0x2914630: mov    rsi,rbx
    0x2914633: mov    rdx,rbp
    0x2914636: mov    rcx,rax
    0x2914639: call   1e2dd40 <Platform::strncpy_s(char*, unsigned long, char const*, unsigned long)@plt>
    0x291463e: jmp    2914703
    0x2914643: mov    rdi,rsp
    0x2914646: lea    rsi,[rsp+0x110]
    0x291464e: call   1ee8950 <String::Buffer<256u, (String::Encoding)0>::operator=(String::Buffer<256u, (String::Encoding)0> const&)@plt>
    0x2914653: lea    rsi,[rip+0x61b7c8]        # 2f2fe22 <typeinfo name for GameCore::Diplomacy::Manager::Initialize(GameCore::Game::Instance*)::$_0+0x502>
    0x291465a: lea    rdx,[rip+0x614153]        # 2f287b4 <GameCore::Configuration::Game::CurrentVersion+0x2ed8>
    0x2914661: mov    rdi,rsp
    0x2914664: call   1fa6840 <String::Buffer<256u, (String::Encoding)0>::Replace(char const*, char const*)@plt>
    0x2914669: call   1e4d260 <Localization::GetStringDictionary()@plt>
    0x291466e: mov    r12,rax
    0x2914671: mov    rbp,rsp
    0x2914674: mov    rdi,rbp
    0x2914677: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x291467c: mov    rbx,rax
    0x291467f: mov    rdi,rbp
    0x2914682: call   1e2bb20 <String::Buffer<256u, (String::Encoding)0>::GetLength() const@plt>
    0x2914687: mov    rdi,r12
    0x291468a: mov    rsi,rbx
    0x291468d: mov    edx,eax
    0x291468f: call   1f500c0 <Localization::StringDictionary::HasKey(char const*, unsigned int) const@plt>
    0x2914694: test   al,al
    0x2914696: je     29146cc
    0x2914698: mov    r12b,0x1
    0x291469b: test   r15,r15
    0x291469e: je     2914703
    0x29146a0: mov    ebx,r14d
    0x29146a3: mov    r14,rsp
    0x29146a6: mov    rdi,r14
    0x29146a9: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29146ae: mov    rbp,rax
    0x29146b1: mov    rdi,r14
    0x29146b4: call   1e2bb20 <String::Buffer<256u, (String::Encoding)0>::GetLength() const@plt>
    0x29146b9: mov    rdi,r15
    0x29146bc: mov    rsi,rbx
    0x29146bf: mov    rdx,rbp
    0x29146c2: mov    rcx,rax
    0x29146c5: call   1e2dd40 <Platform::strncpy_s(char*, unsigned long, char const*, unsigned long)@plt>
    0x29146ca: jmp    2914703
    0x29146cc: test   r15,r15
    0x29146cf: je     2914700
    0x29146d1: mov    ebx,r14d
    0x29146d4: lea    r14,[rsp+0x110]
    0x29146dc: mov    rdi,r14
    0x29146df: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29146e4: mov    rbp,rax
    0x29146e7: mov    rdi,r14
    0x29146ea: call   1e2bb20 <String::Buffer<256u, (String::Encoding)0>::GetLength() const@plt>
    0x29146ef: mov    rdi,r15
    0x29146f2: mov    rsi,rbx
    0x29146f5: mov    rdx,rbp
    0x29146f8: mov    rcx,rax
    0x29146fb: call   1e2dd40 <Platform::strncpy_s(char*, unsigned long, char const*, unsigned long)@plt>
    0x2914700: xor    r12d,r12d
    0x2914703: mov    rdi,rsp
    0x2914706: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x291470b: lea    rdi,[rsp+0x110]
    0x2914713: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2914718: mov    eax,r12d
    0x291471b: add    rsp,0x220
    0x2914722: pop    rbx
    0x2914723: pop    r12
    0x2914725: pop    r14
    0x2914727: pop    r15
    0x2914729: pop    rbp
    0x291472a: ret
    0x291472b: jmp    291472f
    0x291472d: jmp    291472f
    0x291472f: mov    rbx,rax
    0x2914732: jmp    2914741
    0x2914734: jmp    2914736
    0x2914736: mov    rbx,rax
    0x2914739: mov    rdi,rsp
    0x291473c: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2914741: lea    rdi,[rsp+0x110]
    0x2914749: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x291474e: mov    rdi,rbx
    0x2914751: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2914440);
}

} // namespace xp2::GameCore::Diplomacy
