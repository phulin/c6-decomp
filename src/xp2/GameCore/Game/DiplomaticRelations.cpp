#include "xp2/GameCore/Game/DiplomaticRelations.hpp"

namespace xp2::GameCore::Game {

// XP2 pending 0x2981860
// XP2 pending 0x29819b0
DiplomaticRelations::~DiplomaticRelations() {
    /* XP2 assembly
    0x2981860: push   rbx
    0x2981861: mov    rbx,rdi
    0x2981864: mov    rax,QWORD PTR [rip+0x118a75d]        # 3b0bfc8 <vtable for GameCore::Game::DiplomaticRelations+0x43228>
    0x298186b: add    rax,0x10
    0x298186f: mov    QWORD PTR [rbx],rax
    0x2981872: lea    rdi,[rbx+0x3a8]
    0x2981879: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x298187e: lea    rdi,[rbx+0x398]
    0x2981885: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x298188a: lea    rdi,[rbx+0x388]
    0x2981891: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2981896: lea    rdi,[rbx+0x378]
    0x298189d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29818a2: lea    rdi,[rbx+0x368]
    0x29818a9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29818ae: lea    rdi,[rbx+0x358]
    0x29818b5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29818ba: lea    rdi,[rbx+0x348]
    0x29818c1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29818c6: lea    rdi,[rbx+0x338]
    0x29818cd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x29818d2: lea    rdi,[rbx+0x320]
    0x29818d9: call   1f20570 <FAutoVariable<bool, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x29818de: lea    rdi,[rbx+0x2f8]
    0x29818e5: call   1ebfd60 <FAutoVariable<Types::Vector<GameCore::Game::GrievanceLogItem, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x29818ea: lea    rdi,[rbx+0x2d0]
    0x29818f1: call   1dff000 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x29818f6: lea    rdi,[rbx+0x2a8]
    0x29818fd: call   1f22900 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x2981902: lea    rdi,[rbx+0x280]
    0x2981909: call   1dff000 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x298190e: lea    rdi,[rbx+0x258]
    0x2981915: call   1e4ad10 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x298191a: lea    rdi,[rbx+0x230]
    0x2981921: call   1e0dc10 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x2981926: lea    rdi,[rbx+0x208]
    0x298192d: call   1e4ad10 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x2981932: lea    rdi,[rbx+0x1e0]
    0x2981939: call   1f22900 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x298193e: lea    rdi,[rbx+0x1b8]
    0x2981945: call   1f22900 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x298194a: lea    rdi,[rbx+0x190]
    0x2981951: call   1e3bc50 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x2981956: lea    rdi,[rbx+0x168]
    0x298195d: call   1e735b0 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x2981962: lea    rdi,[rbx+0x140]
    0x2981969: call   1e0dc10 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x298196e: lea    rdi,[rbx+0x118]
    0x2981975: call   1e0dc10 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x298197a: lea    rdi,[rbx+0xf0]
    0x2981981: call   1e0dc10 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x2981986: lea    rdi,[rbx+0xc8]
    0x298198d: call   1e0dc10 <FAutoVariable<Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x2981992: lea    rdi,[rbx+0xb0]
    0x2981999: call   1f7f250 <FAutoVariable<int, GameCore::Game::DiplomaticRelations>::~FAutoVariable()@plt>
    0x298199e: lea    rdi,[rbx+0x18]
    0x29819a2: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x29819a7: mov    rdi,rbx
    0x29819aa: pop    rbx
    0x29819ab: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x29819b0: push   rbx
    0x29819b1: mov    rbx,rdi
    0x29819b4: call   1f09a70 <GameCore::Game::DiplomaticRelations::~DiplomaticRelations()@plt>
    0x29819b9: mov    rdi,rbx
    0x29819bc: pop    rbx
    0x29819bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2981860);
}

// XP2 pending 0x29820f0
void DiplomaticRelations::LogAllianceMade(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, unsigned int alliance) {
    /* XP2 assembly
    0x29820f0: push   rbp
    0x29820f1: push   r14
    0x29820f3: push   rbx
    0x29820f4: sub    rsp,0x10
    0x29820f8: mov    ebx,ecx
    0x29820fa: mov    rbp,rdx
    0x29820fd: cmp    ebx,0xffffffff
    0x2982100: je     298215e
    0x2982102: mov    rdi,rsi
    0x2982105: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x298210a: mov    r14d,eax
    0x298210d: mov    rdi,rbp
    0x2982110: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2982115: mov    ebp,eax
    0x2982117: lea    rsi,[rip+0x5b6135]        # 2f38253 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x6b3>
    0x298211e: lea    rdi,[rsp+0x8]
    0x2982123: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2982128: mov    edi,ebx
    0x298212a: call   1f6cb00 <GameCore::Types::GetDisplayName(GameCore::AllianceTypes)@plt>
    0x298212f: mov    rdi,rsp
    0x2982132: mov    rsi,rax
    0x2982135: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x298213a: lea    rcx,[rsp+0x8]
    0x298213f: mov    r8,rsp
    0x2982142: mov    esi,r14d
    0x2982145: mov    edx,ebp
    0x2982147: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x298214c: mov    rdi,rsp
    0x298214f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2982154: lea    rdi,[rsp+0x8]
    0x2982159: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298215e: add    rsp,0x10
    0x2982162: pop    rbx
    0x2982163: pop    r14
    0x2982165: pop    rbp
    0x2982166: ret
    0x2982167: mov    rbx,rax
    0x298216a: mov    rdi,rsp
    0x298216d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2982172: jmp    2982177
    0x2982174: mov    rbx,rax
    0x2982177: lea    rdi,[rsp+0x8]
    0x298217c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2982181: mov    rdi,rbx
    0x2982184: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29820f0);
}

// XP2 pending 0x2982190
void DiplomaticRelations::LogAllianceEnded(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, unsigned int alliance) {
    /* XP2 assembly
    0x2982190: push   rbp
    0x2982191: push   r14
    0x2982193: push   rbx
    0x2982194: sub    rsp,0x10
    0x2982198: mov    ebx,ecx
    0x298219a: mov    rbp,rdx
    0x298219d: cmp    ebx,0xffffffff
    0x29821a0: je     29821fe
    0x29821a2: mov    rdi,rsi
    0x29821a5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29821aa: mov    r14d,eax
    0x29821ad: mov    rdi,rbp
    0x29821b0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29821b5: mov    ebp,eax
    0x29821b7: lea    rsi,[rip+0x5b5d13]        # 2f37ed1 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x331>
    0x29821be: lea    rdi,[rsp+0x8]
    0x29821c3: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x29821c8: mov    edi,ebx
    0x29821ca: call   1f6cb00 <GameCore::Types::GetDisplayName(GameCore::AllianceTypes)@plt>
    0x29821cf: mov    rdi,rsp
    0x29821d2: mov    rsi,rax
    0x29821d5: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x29821da: lea    rcx,[rsp+0x8]
    0x29821df: mov    r8,rsp
    0x29821e2: mov    esi,r14d
    0x29821e5: mov    edx,ebp
    0x29821e7: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x29821ec: mov    rdi,rsp
    0x29821ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29821f4: lea    rdi,[rsp+0x8]
    0x29821f9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29821fe: add    rsp,0x10
    0x2982202: pop    rbx
    0x2982203: pop    r14
    0x2982205: pop    rbp
    0x2982206: ret
    0x2982207: mov    rbx,rax
    0x298220a: mov    rdi,rsp
    0x298220d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2982212: jmp    2982217
    0x2982214: mov    rbx,rax
    0x2982217: lea    rdi,[rsp+0x8]
    0x298221c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2982221: mov    rdi,rbx
    0x2982224: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2982190);
}

// XP2 pending 0x2982250
void DiplomaticRelations::LogDeal(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::Diplomacy::Deal::ProposalAction status, const GameCore::Diplomacy::Deal::Instance & deal) {
    /* XP2 assembly
    0x2982250: push   rbp
    0x2982251: push   r15
    0x2982253: push   r14
    0x2982255: push   r13
    0x2982257: push   r12
    0x2982259: push   rbx
    0x298225a: sub    rsp,0x168
    0x2982261: mov    r14,r8
    0x2982264: mov    ebp,ecx
    0x2982266: mov    r15,rdx
    0x2982269: mov    rbx,rsi
    0x298226c: lea    rsi,[rip+0x5b5fff]        # 2f38272 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x6d2>
    0x2982273: lea    rdi,[rsp+0x8]
    0x2982278: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x298227d: lea    eax,[rbp-0x1]
    0x2982280: cmp    eax,0xb
    0x2982283: ja     29822fa
    0x2982285: lea    rcx,[rip+0x5b5424]        # 2f376b0 <typeinfo name for FAutoVariable<eastl::vector<GameCore::Game::GreatWork, eastl::allocator>, GameCore::Game::Culture>+0x60>
    0x298228c: movsxd rax,DWORD PTR [rcx+rax*4]
    0x2982290: add    rax,rcx
    0x2982293: jmp    rax
    0x2982295: lea    rsi,[rip+0x5b6030]        # 2f382cc <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x72c>
    0x298229c: lea    rdi,[rsp+0x8]
    0x29822a1: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x29822a6: jmp    2982348
    0x29822ab: lea    rsi,[rip+0x5b5fe7]        # 2f38299 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x6f9>
    0x29822b2: lea    rdi,[rsp+0x8]
    0x29822b7: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x29822bc: jmp    2982348
    0x29822c1: lea    rsi,[rip+0x5b5ff6]        # 2f382be <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x71e>
    0x29822c8: lea    rdi,[rsp+0x8]
    0x29822cd: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x29822d2: jmp    2982348
    0x29822d4: lea    rsi,[rip+0x5b5fa2]        # 2f3827d <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x6dd>
    0x29822db: lea    rdi,[rsp+0x8]
    0x29822e0: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x29822e5: jmp    2982348
    0x29822e7: lea    rsi,[rip+0x5b5f9d]        # 2f3828b <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x6eb>
    0x29822ee: lea    rdi,[rsp+0x8]
    0x29822f3: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x29822f8: jmp    2982348
    0x29822fa: lea    rsi,[rip+0x5b5ff1]        # 2f382f2 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x752>
    0x2982301: lea    rdi,[rsp+0x8]
    0x2982306: xor    eax,eax
    0x2982308: mov    edx,ebp
    0x298230a: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x298230f: jmp    2982348
    0x2982311: lea    rsi,[rip+0x5b5fc2]        # 2f382da <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x73a>
    0x2982318: lea    rdi,[rsp+0x8]
    0x298231d: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2982322: jmp    2982348
    0x2982324: lea    rsi,[rip+0x5b5fbb]        # 2f382e6 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x746>
    0x298232b: lea    rdi,[rsp+0x8]
    0x2982330: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2982335: jmp    2982348
    0x2982337: lea    rsi,[rip+0x5b5f69]        # 2f382a7 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x707>
    0x298233e: lea    rdi,[rsp+0x8]
    0x2982343: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2982348: mov    QWORD PTR [rsp+0x48],rbx
    0x298234d: lea    rdi,[rsp+0x18]
    0x2982352: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2982357: mov    QWORD PTR [rsp+0x40],r15
    0x298235c: lea    rdi,[rsp+0x10]
    0x2982361: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2982366: mov    rdi,r14
    0x2982369: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x298236e: mov    rbp,rax
    0x2982371: mov    rdi,rbp
    0x2982374: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x2982379: mov    rbx,rax
    0x298237c: mov    rdi,rbp
    0x298237f: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x2982384: mov    QWORD PTR [rsp+0x50],rax
    0x2982389: cmp    rbx,rax
    0x298238c: je     298247c
    0x2982392: lea    r13,[rsp+0x58]
    0x2982397: lea    r14,[rsp+0x30]
    0x298239c: nop    DWORD PTR [rax+0x0]
    0x29823a0: cmp    QWORD PTR [rbx],0x0
    0x29823a4: je     298246d
    0x29823aa: mov    rdi,r13
    0x29823ad: call   1f22c30 <String::Buffer<256u, (String::Encoding)0>::Buffer()@plt>
    0x29823b2: mov    rbp,QWORD PTR [rbx]
    0x29823b5: mov    rax,QWORD PTR [rbp+0x0]
    0x29823b9: mov    r15,QWORD PTR [rax+0xb0]
    0x29823c0: mov    rdi,r14
    0x29823c3: mov    rsi,r13
    0x29823c6: call   1f7adf0 <String::Buffer<256u, (String::Encoding)0>::GetBufferWriter()@plt>
    0x29823cb: lea    r12,[rsp+0x30]
    0x29823d0: mov    rdi,r12
    0x29823d3: call   1eafae0 <String::Buffer<256u, (String::Encoding)0>::Writer::operator char*()@plt>
    0x29823d8: mov    r14,rax
    0x29823db: mov    rdi,r13
    0x29823de: call   1e54630 <String::Buffer<256u, (String::Encoding)0>::GetBufferSize() const@plt>
    0x29823e3: mov    rdi,rbp
    0x29823e6: mov    rsi,r14
    0x29823e9: mov    rdx,rax
    0x29823ec: call   r15
    0x29823ef: mov    rdi,r12
    0x29823f2: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x29823f7: mov    rdi,QWORD PTR [rbx]
    0x29823fa: mov    rax,QWORD PTR [rdi]
    0x29823fd: call   QWORD PTR [rax+0x38]
    0x2982400: mov    r14d,eax
    0x2982403: mov    rdi,r13
    0x2982406: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x298240b: mov    r15,rax
    0x298240e: mov    rdi,QWORD PTR [rbx]
    0x2982411: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x2982416: mov    DWORD PTR [rsp+0x3c],eax
    0x298241a: mov    rdi,QWORD PTR [rbx]
    0x298241d: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x2982422: mov    r12d,eax
    0x2982425: mov    rdi,QWORD PTR [rbx]
    0x2982428: call   1eee650 <GameCore::Diplomacy::Deal::Item::Instance::GetToPlayer() const@plt>
    0x298242d: mov    DWORD PTR [rsp],eax
    0x2982430: xor    eax,eax
    0x2982432: lea    rdi,[rsp+0x10]
    0x2982437: mov    r8d,DWORD PTR [rsp+0x3c]
    0x298243c: lea    rsi,[rip+0x5b5ebe]        # 2f38301 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x761>
    0x2982443: mov    edx,r14d
    0x2982446: mov    rcx,r15
    0x2982449: mov    r9d,r12d
    0x298244c: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2982451: lea    rdi,[rsp+0x18]
    0x2982456: lea    rsi,[rsp+0x10]
    0x298245b: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2982460: mov    rdi,r13
    0x2982463: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x2982468: lea    r14,[rsp+0x30]
    0x298246d: add    rbx,0x8
    0x2982471: cmp    QWORD PTR [rsp+0x50],rbx
    0x2982476: jne    29823a0
    0x298247c: mov    rdi,QWORD PTR [rsp+0x48]
    0x2982481: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2982486: mov    ebx,eax
    0x2982488: mov    rdi,QWORD PTR [rsp+0x40]
    0x298248d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2982492: mov    ebp,eax
    0x2982494: lea    rdi,[rsp+0x28]
    0x2982499: lea    rsi,[rsp+0x8]
    0x298249e: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x29824a3: lea    rdi,[rsp+0x20]
    0x29824a8: lea    rsi,[rsp+0x18]
    0x29824ad: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x29824b2: lea    rcx,[rsp+0x28]
    0x29824b7: lea    r8,[rsp+0x20]
    0x29824bc: mov    esi,ebx
    0x29824be: mov    edx,ebp
    0x29824c0: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x29824c5: lea    rdi,[rsp+0x20]
    0x29824ca: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29824cf: lea    rdi,[rsp+0x28]
    0x29824d4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29824d9: lea    rdi,[rsp+0x10]
    0x29824de: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29824e3: lea    rdi,[rsp+0x18]
    0x29824e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29824ed: lea    rdi,[rsp+0x8]
    0x29824f2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29824f7: add    rsp,0x168
    0x29824fe: pop    rbx
    0x29824ff: pop    r12
    0x2982501: pop    r13
    0x2982503: pop    r14
    0x2982505: pop    r15
    0x2982507: pop    rbp
    0x2982508: ret
    0x2982509: mov    rbx,rax
    0x298250c: lea    rdi,[rsp+0x20]
    0x2982511: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2982516: jmp    298251b
    0x2982518: mov    rbx,rax
    0x298251b: lea    rdi,[rsp+0x28]
    0x2982520: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2982525: jmp    298255c
    0x2982527: mov    rbx,rax
    0x298252a: jmp    2982566
    0x298252c: mov    rbx,rax
    0x298252f: jmp    2982570
    0x2982531: mov    rbx,rax
    0x2982534: jmp    2982570
    0x2982536: mov    rbx,rax
    0x2982539: jmp    298255c
    0x298253b: mov    rbx,rax
    0x298253e: lea    rdi,[rsp+0x30]
    0x2982543: call   1f5d420 <String::Buffer<256u, (String::Encoding)0>::Writer::~Writer()@plt>
    0x2982548: jmp    2982552
    0x298254a: mov    rbx,rax
    0x298254d: jmp    298255c
    0x298254f: mov    rbx,rax
    0x2982552: lea    rdi,[rsp+0x58]
    0x2982557: call   1e2abb0 <String::Base<(String::Encoding)0>::~Base()@plt>
    0x298255c: lea    rdi,[rsp+0x10]
    0x2982561: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2982566: lea    rdi,[rsp+0x18]
    0x298256b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2982570: lea    rdi,[rsp+0x8]
    0x2982575: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298257a: mov    rdi,rbx
    0x298257d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2982250);
}

// XP2 pending 0x2983d30
void DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes eInitiator, GameCore::PlayerTypes eRecipient, String::Basic szEvent, String::Basic szDetails) {
    /* XP2 assembly
    0x2983d30: push   rbp
    0x2983d31: push   r15
    0x2983d33: push   r14
    0x2983d35: push   r13
    0x2983d37: push   r12
    0x2983d39: push   rbx
    0x2983d3a: sub    rsp,0x18
    0x2983d3e: mov    r15,r8
    0x2983d41: mov    rbp,rcx
    0x2983d44: mov    r14d,edx
    0x2983d47: mov    r12d,esi
    0x2983d4a: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2983d4f: mov    rcx,QWORD PTR [rax]
    0x2983d52: mov    esi,0xb9fc3e2e
    0x2983d57: mov    rdi,rax
    0x2983d5a: call   QWORD PTR [rcx+0x48]
    0x2983d5d: mov    rbx,rax
    0x2983d60: test   rbx,rbx
    0x2983d63: je     2983e48
    0x2983d69: mov    rax,QWORD PTR [rbx]
    0x2983d6c: mov    rdi,rbx
    0x2983d6f: call   QWORD PTR [rax+0x38]
    0x2983d72: test   al,al
    0x2983d74: je     2983e48
    0x2983d7a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2983d7f: mov    rdi,rax
    0x2983d82: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2983d87: mov    DWORD PTR [rsp+0xc],eax
    0x2983d8b: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2983d90: mov    rdi,rax
    0x2983d93: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2983d98: mov    rdi,rax
    0x2983d9b: call   1e92730 <GameCore::AI::GlobalAi::GetMayhemTracker()@plt>
    0x2983da0: mov    rdi,rax
    0x2983da3: call   1f0ea20 <GameCore::AI::MayhemTracker::GetMayhem() const@plt>
    0x2983da8: movss  DWORD PTR [rsp+0x8],xmm0
    0x2983dae: mov    edi,r12d
    0x2983db1: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2983db6: mov    rdi,rax
    0x2983db9: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2983dbe: mov    rdi,rax
    0x2983dc1: mov    esi,r14d
    0x2983dc4: call   1fb89b8 <GameCore::Player::Diplomacy::GetVisibilityOn(GameCore::PlayerTypes) const@plt>
    0x2983dc9: mov    QWORD PTR [rsp+0x10],rax
    0x2983dce: lea    rsi,[rip+0x478f7d]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2983dd5: mov    rdi,rsp
    0x2983dd8: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2983ddd: mov    rdi,rbp
    0x2983de0: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2983de5: mov    r13,rax
    0x2983de8: mov    rdi,r15
    0x2983deb: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2983df0: mov    rbp,rax
    0x2983df3: movss  xmm0,DWORD PTR [rsp+0x8]
    0x2983df9: cvtss2sd xmm0,xmm0
    0x2983dfd: lea    rsi,[rip+0x5b45e9]        # 2f383ed <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x84d>
    0x2983e04: mov    rdi,rsp
    0x2983e07: mov    al,0x1
    0x2983e09: mov    edx,DWORD PTR [rsp+0xc]
    0x2983e0d: mov    ecx,r12d
    0x2983e10: mov    r8d,r14d
    0x2983e13: mov    r9,r13
    0x2983e16: push   QWORD PTR [rsp+0x10]
    0x2983e1a: push   rbp
    0x2983e1b: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2983e20: add    rsp,0x10
    0x2983e24: mov    rax,QWORD PTR [rbx]
    0x2983e27: mov    rbp,QWORD PTR [rax+0x10]
    0x2983e2b: mov    rdi,rsp
    0x2983e2e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2983e33: mov    rcx,rax
    0x2983e36: xor    eax,eax
    0x2983e38: mov    rdi,rbx
    0x2983e3b: mov    rsi,rcx
    0x2983e3e: call   rbp
    0x2983e40: mov    rdi,rsp
    0x2983e43: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2983e48: add    rsp,0x18
    0x2983e4c: pop    rbx
    0x2983e4d: pop    r12
    0x2983e4f: pop    r13
    0x2983e51: pop    r14
    0x2983e53: pop    r15
    0x2983e55: pop    rbp
    0x2983e56: ret
    0x2983e57: mov    rbx,rax
    0x2983e5a: mov    rdi,rsp
    0x2983e5d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2983e62: mov    rdi,rbx
    0x2983e65: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2983d30);
}

// XP2 pending 0x2984c20
String::Basic DiplomaticRelations::GetWarTypeString(GameCore::WarTypes war) const {
    /* XP2 assembly
    0x2984c20: push   rbp
    0x2984c21: push   rbx
    0x2984c22: push   rax
    0x2984c23: mov    ebp,edx
    0x2984c25: mov    rbx,rdi
    0x2984c28: lea    rsi,[rip+0x478123]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2984c2f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2984c34: cmp    ebp,0x1d3fe968
    0x2984c3a: jle    2984c7c
    0x2984c3c: cmp    ebp,0x4599ae3e
    0x2984c42: jg     2984cbc
    0x2984c44: cmp    ebp,0x38eb3ceb
    0x2984c4a: jg     2984d2c
    0x2984c50: cmp    ebp,0x1d3fe969
    0x2984c56: je     2984db0
    0x2984c5c: cmp    ebp,0x21d37fe8
    0x2984c62: jne    2984e36
    0x2984c68: lea    rsi,[rip+0x5b37cb]        # 2f3843a <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x89a>
    0x2984c6f: mov    rdi,rbx
    0x2984c72: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984c77: jmp    2984e36
    0x2984c7c: cmp    ebp,0xfff75c0d
    0x2984c82: jle    2984cf4
    0x2984c84: cmp    ebp,0x9e5f2ad
    0x2984c8a: jg     2984d58
    0x2984c90: cmp    ebp,0xfff75c0e
    0x2984c96: je     2984dc1
    0x2984c9c: cmp    ebp,0x1f4de45
    0x2984ca2: jne    2984e36
    0x2984ca8: lea    rsi,[rip+0x5b37cf]        # 2f3847e <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x8de>
    0x2984caf: mov    rdi,rbx
    0x2984cb2: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984cb7: jmp    2984e36
    0x2984cbc: cmp    ebp,0x73b8c965
    0x2984cc2: jg     2984d84
    0x2984cc8: cmp    ebp,0x4599ae3f
    0x2984cce: je     2984dd2
    0x2984cd4: cmp    ebp,0x5064ce64
    0x2984cda: jne    2984e36
    0x2984ce0: lea    rsi,[rip+0x5b377b]        # 2f38462 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x8c2>
    0x2984ce7: mov    rdi,rbx
    0x2984cea: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984cef: jmp    2984e36
    0x2984cf4: cmp    ebp,0xab59e8ec
    0x2984cfa: je     2984de3
    0x2984d00: cmp    ebp,0xd75800ed
    0x2984d06: je     2984df4
    0x2984d0c: cmp    ebp,0xfb189687
    0x2984d12: jne    2984e36
    0x2984d18: lea    rsi,[rip+0x5b31d3]        # 2f37ef2 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x352>
    0x2984d1f: mov    rdi,rbx
    0x2984d22: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984d27: jmp    2984e36
    0x2984d2c: cmp    ebp,0x38eb3cec
    0x2984d32: je     2984e05
    0x2984d38: cmp    ebp,0x4396d725
    0x2984d3e: jne    2984e36
    0x2984d44: lea    rsi,[rip+0x5b3704]        # 2f3844f <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x8af>
    0x2984d4b: mov    rdi,rbx
    0x2984d4e: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984d53: jmp    2984e36
    0x2984d58: cmp    ebp,0x9e5f2ae
    0x2984d5e: je     2984e16
    0x2984d64: cmp    ebp,0x114b1c94
    0x2984d6a: jne    2984e36
    0x2984d70: lea    rsi,[rip+0x5b36b6]        # 2f3842d <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x88d>
    0x2984d77: mov    rdi,rbx
    0x2984d7a: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984d7f: jmp    2984e36
    0x2984d84: cmp    ebp,0x75729ccc
    0x2984d8a: je     2984e27
    0x2984d90: cmp    ebp,0x73b8c966
    0x2984d96: jne    2984e36
    0x2984d9c: lea    rsi,[rip+0x5b3668]        # 2f3840b <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x86b>
    0x2984da3: mov    rdi,rbx
    0x2984da6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984dab: jmp    2984e36
    0x2984db0: lea    rsi,[rip+0x5b36a1]        # 2f38458 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x8b8>
    0x2984db7: mov    rdi,rbx
    0x2984dba: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984dbf: jmp    2984e36
    0x2984dc1: lea    rsi,[rip+0x5b364f]        # 2f38417 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x877>
    0x2984dc8: mov    rdi,rbx
    0x2984dcb: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984dd0: jmp    2984e36
    0x2984dd2: lea    rsi,[rip+0x5b366a]        # 2f38443 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x8a3>
    0x2984dd9: mov    rdi,rbx
    0x2984ddc: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984de1: jmp    2984e36
    0x2984de3: lea    rsi,[rip+0x5b36b5]        # 2f3849f <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x8ff>
    0x2984dea: mov    rdi,rbx
    0x2984ded: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984df2: jmp    2984e36
    0x2984df4: lea    rsi,[rip+0x5b3674]        # 2f3846f <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x8cf>
    0x2984dfb: mov    rdi,rbx
    0x2984dfe: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984e03: jmp    2984e36
    0x2984e05: lea    rsi,[rip+0x5b3680]        # 2f3848c <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x8ec>
    0x2984e0c: mov    rdi,rbx
    0x2984e0f: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984e14: jmp    2984e36
    0x2984e16: lea    rsi,[rip+0x5b35f5]        # 2f38412 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x872>
    0x2984e1d: mov    rdi,rbx
    0x2984e20: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984e25: jmp    2984e36
    0x2984e27: lea    rsi,[rip+0x5b35f4]        # 2f38422 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x882>
    0x2984e2e: mov    rdi,rbx
    0x2984e31: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2984e36: mov    rax,rbx
    0x2984e39: add    rsp,0x8
    0x2984e3d: pop    rbx
    0x2984e3e: pop    rbp
    0x2984e3f: ret
    0x2984e40: mov    rbp,rax
    0x2984e43: mov    rdi,rbx
    0x2984e46: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2984e4b: mov    rdi,rbp
    0x2984e4e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2984c20);
}

// XP2 pending 0x2985c20
String::Basic DiplomaticRelations::GetGrievanceChangeTooltip(GameCore::PlayerTypes eTarget, GameCore::PlayerTypes eInitiator) {
    /* XP2 assembly
    0x2985c20: push   rbp
    0x2985c21: push   r15
    0x2985c23: push   r14
    0x2985c25: push   rbx
    0x2985c26: push   rax
    0x2985c27: mov    r14d,ecx
    0x2985c2a: mov    r15d,edx
    0x2985c2d: mov    rbp,rsi
    0x2985c30: mov    rbx,rdi
    0x2985c33: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2985c38: mov    rdi,rbp
    0x2985c3b: mov    esi,r15d
    0x2985c3e: mov    edx,r14d
    0x2985c41: mov    rcx,rbx
    0x2985c44: call   1f49740 <GameCore::Game::DiplomaticRelations::ComputeGrievanceChangePerTurn(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>*)@plt>
    0x2985c49: mov    rax,rbx
    0x2985c4c: add    rsp,0x8
    0x2985c50: pop    rbx
    0x2985c51: pop    r14
    0x2985c53: pop    r15
    0x2985c55: pop    rbp
    0x2985c56: ret
    0x2985c57: mov    rbp,rax
    0x2985c5a: mov    rdi,rbx
    0x2985c5d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985c62: mov    rdi,rbp
    0x2985c65: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2985c20);
}

// XP2 pending 0x2985c70
void DiplomaticRelations::LogGaveInfluence(GameCore::Player::Instance * player1, GameCore::Player::Instance * player2, int iNumTokens) {
    /* XP2 assembly
    0x2985c70: push   rbp
    0x2985c71: push   rbx
    0x2985c72: sub    rsp,0x18
    0x2985c76: mov    rbp,rdx
    0x2985c79: test   ecx,ecx
    0x2985c7b: jle    2985cda
    0x2985c7d: mov    rdi,rsi
    0x2985c80: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2985c85: mov    ebx,eax
    0x2985c87: mov    rdi,rbp
    0x2985c8a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2985c8f: mov    ebp,eax
    0x2985c91: lea    rsi,[rip+0x5b25cb]        # 2f38263 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x6c3>
    0x2985c98: lea    rdi,[rsp+0x10]
    0x2985c9d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2985ca2: lea    rsi,[rip+0x4770a9]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2985ca9: lea    rdi,[rsp+0x8]
    0x2985cae: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2985cb3: lea    rcx,[rsp+0x10]
    0x2985cb8: lea    r8,[rsp+0x8]
    0x2985cbd: mov    esi,ebx
    0x2985cbf: mov    edx,ebp
    0x2985cc1: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x2985cc6: lea    rdi,[rsp+0x8]
    0x2985ccb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985cd0: lea    rdi,[rsp+0x10]
    0x2985cd5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985cda: add    rsp,0x18
    0x2985cde: pop    rbx
    0x2985cdf: pop    rbp
    0x2985ce0: ret
    0x2985ce1: mov    rbx,rax
    0x2985ce4: lea    rdi,[rsp+0x8]
    0x2985ce9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985cee: jmp    2985cf3
    0x2985cf0: mov    rbx,rax
    0x2985cf3: lea    rdi,[rsp+0x10]
    0x2985cf8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985cfd: mov    rdi,rbx
    0x2985d00: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2985c70);
}

// XP2 pending 0x2985d10
void DiplomaticRelations::LogDenouncement(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2) {
    /* XP2 assembly
    0x2985d10: push   rbp
    0x2985d11: push   rbx
    0x2985d12: sub    rsp,0x18
    0x2985d16: mov    rbp,rdx
    0x2985d19: mov    rdi,rsi
    0x2985d1c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2985d21: mov    ebx,eax
    0x2985d23: mov    rdi,rbp
    0x2985d26: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2985d2b: mov    ebp,eax
    0x2985d2d: lea    rsi,[rip+0x5d3e7e]        # 2f59bb2 <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x122>
    0x2985d34: lea    rdi,[rsp+0x10]
    0x2985d39: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2985d3e: lea    rsi,[rip+0x47700d]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2985d45: lea    rdi,[rsp+0x8]
    0x2985d4a: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2985d4f: lea    rcx,[rsp+0x10]
    0x2985d54: lea    r8,[rsp+0x8]
    0x2985d59: mov    esi,ebx
    0x2985d5b: mov    edx,ebp
    0x2985d5d: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x2985d62: lea    rdi,[rsp+0x8]
    0x2985d67: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985d6c: lea    rdi,[rsp+0x10]
    0x2985d71: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985d76: add    rsp,0x18
    0x2985d7a: pop    rbx
    0x2985d7b: pop    rbp
    0x2985d7c: ret
    0x2985d7d: mov    rbx,rax
    0x2985d80: lea    rdi,[rsp+0x8]
    0x2985d85: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985d8a: jmp    2985d8f
    0x2985d8c: mov    rbx,rax
    0x2985d8f: lea    rdi,[rsp+0x10]
    0x2985d94: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985d99: mov    rdi,rbx
    0x2985d9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2985d10);
}

// XP2 pending 0x2985db0
void DiplomaticRelations::LogCityConquered(GameCore::PlayerTypes ePrevOwner, const GameCore::City::Instance * pkNewCity) {
    /* XP2 assembly
    0x2985db0: push   rbp
    0x2985db1: push   r14
    0x2985db3: push   rbx
    0x2985db4: sub    rsp,0x10
    0x2985db8: mov    rbx,rdx
    0x2985dbb: mov    r14d,esi
    0x2985dbe: mov    rdi,rbx
    0x2985dc1: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2985dc6: mov    ebp,eax
    0x2985dc8: lea    rsi,[rip+0x5b2555]        # 2f38324 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x784>
    0x2985dcf: lea    rdi,[rsp+0x8]
    0x2985dd4: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2985dd9: mov    rax,QWORD PTR [rbx]
    0x2985ddc: mov    rdi,rbx
    0x2985ddf: call   QWORD PTR [rax+0x30]
    0x2985de2: mov    rdi,rsp
    0x2985de5: mov    rsi,rax
    0x2985de8: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2985ded: lea    rcx,[rsp+0x8]
    0x2985df2: mov    r8,rsp
    0x2985df5: mov    esi,ebp
    0x2985df7: mov    edx,r14d
    0x2985dfa: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x2985dff: mov    rdi,rsp
    0x2985e02: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985e07: lea    rdi,[rsp+0x8]
    0x2985e0c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985e11: add    rsp,0x10
    0x2985e15: pop    rbx
    0x2985e16: pop    r14
    0x2985e18: pop    rbp
    0x2985e19: ret
    0x2985e1a: mov    rbx,rax
    0x2985e1d: mov    rdi,rsp
    0x2985e20: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985e25: jmp    2985e2a
    0x2985e27: mov    rbx,rax
    0x2985e2a: lea    rdi,[rsp+0x8]
    0x2985e2f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985e34: mov    rdi,rbx
    0x2985e37: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2985db0);
}

// XP2 pending 0x2985e40
void DiplomaticRelations::LogDelegation(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2) {
    /* XP2 assembly
    0x2985e40: push   rbp
    0x2985e41: push   rbx
    0x2985e42: sub    rsp,0x18
    0x2985e46: mov    rbp,rdx
    0x2985e49: mov    rdi,rsi
    0x2985e4c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2985e51: mov    ebx,eax
    0x2985e53: mov    rdi,rbp
    0x2985e56: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2985e5b: mov    ebp,eax
    0x2985e5d: lea    rsi,[rip+0x5d3e1f]        # 2f59c83 <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x1f3>
    0x2985e64: lea    rdi,[rsp+0x10]
    0x2985e69: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2985e6e: lea    rsi,[rip+0x476edd]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2985e75: lea    rdi,[rsp+0x8]
    0x2985e7a: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2985e7f: lea    rcx,[rsp+0x10]
    0x2985e84: lea    r8,[rsp+0x8]
    0x2985e89: mov    esi,ebx
    0x2985e8b: mov    edx,ebp
    0x2985e8d: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x2985e92: lea    rdi,[rsp+0x8]
    0x2985e97: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985e9c: lea    rdi,[rsp+0x10]
    0x2985ea1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985ea6: add    rsp,0x18
    0x2985eaa: pop    rbx
    0x2985eab: pop    rbp
    0x2985eac: ret
    0x2985ead: mov    rbx,rax
    0x2985eb0: lea    rdi,[rsp+0x8]
    0x2985eb5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985eba: jmp    2985ebf
    0x2985ebc: mov    rbx,rax
    0x2985ebf: lea    rdi,[rsp+0x10]
    0x2985ec4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985ec9: mov    rdi,rbx
    0x2985ecc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2985e40);
}

// XP2 pending 0x2985ee0
void DiplomaticRelations::LogEmbassy(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2) {
    /* XP2 assembly
    0x2985ee0: push   rbp
    0x2985ee1: push   rbx
    0x2985ee2: sub    rsp,0x18
    0x2985ee6: mov    rbp,rdx
    0x2985ee9: mov    rdi,rsi
    0x2985eec: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2985ef1: mov    ebx,eax
    0x2985ef3: mov    rdi,rbp
    0x2985ef6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2985efb: mov    ebp,eax
    0x2985efd: lea    rsi,[rip+0x5d3d95]        # 2f59c99 <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x209>
    0x2985f04: lea    rdi,[rsp+0x10]
    0x2985f09: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2985f0e: lea    rsi,[rip+0x476e3d]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2985f15: lea    rdi,[rsp+0x8]
    0x2985f1a: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2985f1f: lea    rcx,[rsp+0x10]
    0x2985f24: lea    r8,[rsp+0x8]
    0x2985f29: mov    esi,ebx
    0x2985f2b: mov    edx,ebp
    0x2985f2d: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x2985f32: lea    rdi,[rsp+0x8]
    0x2985f37: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985f3c: lea    rdi,[rsp+0x10]
    0x2985f41: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985f46: add    rsp,0x18
    0x2985f4a: pop    rbx
    0x2985f4b: pop    rbp
    0x2985f4c: ret
    0x2985f4d: mov    rbx,rax
    0x2985f50: lea    rdi,[rsp+0x8]
    0x2985f55: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985f5a: jmp    2985f5f
    0x2985f5c: mov    rbx,rax
    0x2985f5f: lea    rdi,[rsp+0x10]
    0x2985f64: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2985f69: mov    rdi,rbx
    0x2985f6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2985ee0);
}

// XP2 pending 0x2985f80
void DiplomaticRelations::LogPromiseMade(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::PromiseTypes promise) {
    /* XP2 assembly
    0x2985f80: push   rbp
    0x2985f81: push   r15
    0x2985f83: push   r14
    0x2985f85: push   rbx
    0x2985f86: sub    rsp,0x18
    0x2985f8a: mov    r14,rdx
    0x2985f8d: lea    r15,[rip+0x476dbe]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2985f94: cmp    ecx,0xfadf5054
    0x2985f9a: jg     2985fb5
    0x2985f9c: cmp    ecx,0xc298a89c
    0x2985fa2: je     2985fce
    0x2985fa4: cmp    ecx,0xef5ea8c1
    0x2985faa: jne    2985fde
    0x2985fac: lea    r15,[rip+0x5b237e]        # 2f38331 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x791>
    0x2985fb3: jmp    2985fde
    0x2985fb5: cmp    ecx,0xfadf5055
    0x2985fbb: je     2985fd7
    0x2985fbd: cmp    ecx,0x1347b09f
    0x2985fc3: jne    2985fde
    0x2985fc5: lea    r15,[rip+0x5b2374]        # 2f38340 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x7a0>
    0x2985fcc: jmp    2985fde
    0x2985fce: lea    r15,[rip+0x58aea6]        # 2f10e7b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x30b>
    0x2985fd5: jmp    2985fde
    0x2985fd7: lea    r15,[rip+0x57e788]        # 2f04766 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x226>
    0x2985fde: mov    rdi,rsi
    0x2985fe1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2985fe6: mov    ebp,eax
    0x2985fe8: mov    rdi,r14
    0x2985feb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2985ff0: mov    ebx,eax
    0x2985ff2: lea    rsi,[rip+0x5b2351]        # 2f3834a <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x7aa>
    0x2985ff9: lea    rdi,[rsp+0x10]
    0x2985ffe: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2986003: lea    rdi,[rsp+0x8]
    0x2986008: mov    rsi,r15
    0x298600b: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2986010: lea    rcx,[rsp+0x10]
    0x2986015: lea    r8,[rsp+0x8]
    0x298601a: mov    esi,ebp
    0x298601c: mov    edx,ebx
    0x298601e: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x2986023: lea    rdi,[rsp+0x8]
    0x2986028: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298602d: lea    rdi,[rsp+0x10]
    0x2986032: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2986037: add    rsp,0x18
    0x298603b: pop    rbx
    0x298603c: pop    r14
    0x298603e: pop    r15
    0x2986040: pop    rbp
    0x2986041: ret
    0x2986042: mov    rbx,rax
    0x2986045: lea    rdi,[rsp+0x8]
    0x298604a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298604f: jmp    2986054
    0x2986051: mov    rbx,rax
    0x2986054: lea    rdi,[rsp+0x10]
    0x2986059: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298605e: mov    rdi,rbx
    0x2986061: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2985f80);
}

// XP2 pending 0x2986070
void DiplomaticRelations::LogPromiseRefused(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::PromiseTypes promise) {
    /* XP2 assembly
    0x2986070: push   rbp
    0x2986071: push   r15
    0x2986073: push   r14
    0x2986075: push   rbx
    0x2986076: sub    rsp,0x18
    0x298607a: mov    r14,rdx
    0x298607d: lea    r15,[rip+0x476cce]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2986084: cmp    ecx,0xfadf5054
    0x298608a: jg     29860a5
    0x298608c: cmp    ecx,0xc298a89c
    0x2986092: je     29860be
    0x2986094: cmp    ecx,0xef5ea8c1
    0x298609a: jne    29860ce
    0x298609c: lea    r15,[rip+0x5b228e]        # 2f38331 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x791>
    0x29860a3: jmp    29860ce
    0x29860a5: cmp    ecx,0xfadf5055
    0x29860ab: je     29860c7
    0x29860ad: cmp    ecx,0x1347b09f
    0x29860b3: jne    29860ce
    0x29860b5: lea    r15,[rip+0x5b2284]        # 2f38340 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x7a0>
    0x29860bc: jmp    29860ce
    0x29860be: lea    r15,[rip+0x58adb6]        # 2f10e7b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x30b>
    0x29860c5: jmp    29860ce
    0x29860c7: lea    r15,[rip+0x57e698]        # 2f04766 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x226>
    0x29860ce: mov    rdi,rsi
    0x29860d1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29860d6: mov    ebp,eax
    0x29860d8: mov    rdi,r14
    0x29860db: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29860e0: mov    ebx,eax
    0x29860e2: lea    rsi,[rip+0x5b226e]        # 2f38357 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x7b7>
    0x29860e9: lea    rdi,[rsp+0x10]
    0x29860ee: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x29860f3: lea    rdi,[rsp+0x8]
    0x29860f8: mov    rsi,r15
    0x29860fb: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2986100: lea    rcx,[rsp+0x10]
    0x2986105: lea    r8,[rsp+0x8]
    0x298610a: mov    esi,ebp
    0x298610c: mov    edx,ebx
    0x298610e: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x2986113: lea    rdi,[rsp+0x8]
    0x2986118: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298611d: lea    rdi,[rsp+0x10]
    0x2986122: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2986127: add    rsp,0x18
    0x298612b: pop    rbx
    0x298612c: pop    r14
    0x298612e: pop    r15
    0x2986130: pop    rbp
    0x2986131: ret
    0x2986132: mov    rbx,rax
    0x2986135: lea    rdi,[rsp+0x8]
    0x298613a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298613f: jmp    2986144
    0x2986141: mov    rbx,rax
    0x2986144: lea    rdi,[rsp+0x10]
    0x2986149: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298614e: mov    rdi,rbx
    0x2986151: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2986070);
}

// XP2 pending 0x2986160
void DiplomaticRelations::LogPromiseKept(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::PromiseTypes promise) {
    /* XP2 assembly
    0x2986160: push   rbp
    0x2986161: push   r15
    0x2986163: push   r14
    0x2986165: push   rbx
    0x2986166: sub    rsp,0x18
    0x298616a: mov    r14,rdx
    0x298616d: lea    r15,[rip+0x476bde]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2986174: cmp    ecx,0xfadf5054
    0x298617a: jg     2986195
    0x298617c: cmp    ecx,0xc298a89c
    0x2986182: je     29861ae
    0x2986184: cmp    ecx,0xef5ea8c1
    0x298618a: jne    29861be
    0x298618c: lea    r15,[rip+0x5b219e]        # 2f38331 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x791>
    0x2986193: jmp    29861be
    0x2986195: cmp    ecx,0xfadf5055
    0x298619b: je     29861b7
    0x298619d: cmp    ecx,0x1347b09f
    0x29861a3: jne    29861be
    0x29861a5: lea    r15,[rip+0x5b2194]        # 2f38340 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x7a0>
    0x29861ac: jmp    29861be
    0x29861ae: lea    r15,[rip+0x58acc6]        # 2f10e7b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x30b>
    0x29861b5: jmp    29861be
    0x29861b7: lea    r15,[rip+0x57e5a8]        # 2f04766 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x226>
    0x29861be: mov    rdi,rsi
    0x29861c1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29861c6: mov    ebp,eax
    0x29861c8: mov    rdi,r14
    0x29861cb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29861d0: mov    ebx,eax
    0x29861d2: lea    rsi,[rip+0x5b218e]        # 2f38367 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x7c7>
    0x29861d9: lea    rdi,[rsp+0x10]
    0x29861de: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x29861e3: lea    rdi,[rsp+0x8]
    0x29861e8: mov    rsi,r15
    0x29861eb: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x29861f0: lea    rcx,[rsp+0x10]
    0x29861f5: lea    r8,[rsp+0x8]
    0x29861fa: mov    esi,ebp
    0x29861fc: mov    edx,ebx
    0x29861fe: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x2986203: lea    rdi,[rsp+0x8]
    0x2986208: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298620d: lea    rdi,[rsp+0x10]
    0x2986212: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2986217: add    rsp,0x18
    0x298621b: pop    rbx
    0x298621c: pop    r14
    0x298621e: pop    r15
    0x2986220: pop    rbp
    0x2986221: ret
    0x2986222: mov    rbx,rax
    0x2986225: lea    rdi,[rsp+0x8]
    0x298622a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298622f: jmp    2986234
    0x2986231: mov    rbx,rax
    0x2986234: lea    rdi,[rsp+0x10]
    0x2986239: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298623e: mov    rdi,rbx
    0x2986241: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2986160);
}

// XP2 pending 0x2986250
void DiplomaticRelations::LogPromiseBroken(const GameCore::Player::Instance * player1, const GameCore::Player::Instance * player2, GameCore::PromiseTypes promise, bool bPromiseMade) {
    /* XP2 assembly
    0x2986250: push   rbp
    0x2986251: push   r15
    0x2986253: push   r14
    0x2986255: push   rbx
    0x2986256: sub    rsp,0x28
    0x298625a: mov    r14d,r8d
    0x298625d: mov    rbp,rdx
    0x2986260: lea    rbx,[rip+0x476aeb]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2986267: cmp    ecx,0xfadf5054
    0x298626d: jg     2986288
    0x298626f: cmp    ecx,0xc298a89c
    0x2986275: je     29862a1
    0x2986277: cmp    ecx,0xef5ea8c1
    0x298627d: jne    29862b1
    0x298627f: lea    rbx,[rip+0x5b20ab]        # 2f38331 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x791>
    0x2986286: jmp    29862b1
    0x2986288: cmp    ecx,0xfadf5055
    0x298628e: je     29862aa
    0x2986290: cmp    ecx,0x1347b09f
    0x2986296: jne    29862b1
    0x2986298: lea    rbx,[rip+0x5b20a1]        # 2f38340 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x7a0>
    0x298629f: jmp    29862b1
    0x29862a1: lea    rbx,[rip+0x58abd3]        # 2f10e7b <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IPlayerCulture, GameCore::Cache::Player::Culture>+0x30b>
    0x29862a8: jmp    29862b1
    0x29862aa: lea    rbx,[rip+0x57e4b5]        # 2f04766 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x226>
    0x29862b1: mov    rdi,rsi
    0x29862b4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29862b9: mov    r15d,eax
    0x29862bc: mov    rdi,rbp
    0x29862bf: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x29862c4: mov    ebp,eax
    0x29862c6: test   r14b,r14b
    0x29862c9: je     298630e
    0x29862cb: lea    rsi,[rip+0x5b20a2]        # 2f38374 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x7d4>
    0x29862d2: lea    rdi,[rsp+0x20]
    0x29862d7: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x29862dc: lea    rdi,[rsp+0x18]
    0x29862e1: mov    rsi,rbx
    0x29862e4: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x29862e9: lea    rcx,[rsp+0x20]
    0x29862ee: lea    r8,[rsp+0x18]
    0x29862f3: mov    esi,r15d
    0x29862f6: mov    edx,ebp
    0x29862f8: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x29862fd: lea    rdi,[rsp+0x18]
    0x2986302: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2986307: lea    rdi,[rsp+0x20]
    0x298630c: jmp    298634f
    0x298630e: lea    rsi,[rip+0x5b206e]        # 2f38383 <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x7e3>
    0x2986315: lea    rdi,[rsp+0x10]
    0x298631a: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x298631f: lea    rdi,[rsp+0x8]
    0x2986324: mov    rsi,rbx
    0x2986327: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x298632c: lea    rcx,[rsp+0x10]
    0x2986331: lea    r8,[rsp+0x8]
    0x2986336: mov    esi,r15d
    0x2986339: mov    edx,ebp
    0x298633b: call   1f2ad00 <GameCore::Game::DiplomaticRelations::LogDiplomaticEvent(GameCore::PlayerTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>)@plt>
    0x2986340: lea    rdi,[rsp+0x8]
    0x2986345: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298634a: lea    rdi,[rsp+0x10]
    0x298634f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2986354: add    rsp,0x28
    0x2986358: pop    rbx
    0x2986359: pop    r14
    0x298635b: pop    r15
    0x298635d: pop    rbp
    0x298635e: ret
    0x298635f: mov    rbx,rax
    0x2986362: lea    rdi,[rsp+0x8]
    0x2986367: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x298636c: jmp    2986371
    0x298636e: mov    rbx,rax
    0x2986371: lea    rdi,[rsp+0x10]
    0x2986376: jmp    298638f
    0x2986378: mov    rbx,rax
    0x298637b: lea    rdi,[rsp+0x18]
    0x2986380: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2986385: jmp    298638a
    0x2986387: mov    rbx,rax
    0x298638a: lea    rdi,[rsp+0x20]
    0x298638f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2986394: mov    rdi,rbx
    0x2986397: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2986250);
}

// XP2 pending 0x29863a0
void DiplomaticRelations::LogTeamWarDeclaration(const GameCore::Player::Instance * initiator, GameCore::TeamTypes eTargetTeam, GameCore::WarTypes warType, bool start) const {
    /* XP2 assembly
    0x29863a0: push   rbp
    0x29863a1: push   r15
    0x29863a3: push   r14
    0x29863a5: push   r13
    0x29863a7: push   r12
    0x29863a9: push   rbx
    0x29863aa: sub    rsp,0x18
    0x29863ae: mov    r12d,r8d
    0x29863b1: mov    ebp,ecx
    0x29863b3: mov    r14d,edx
    0x29863b6: mov    r13,rsi
    0x29863b9: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x29863be: mov    rcx,QWORD PTR [rax]
    0x29863c1: mov    esi,0xb9fc3e2e
    0x29863c6: mov    rdi,rax
    0x29863c9: call   QWORD PTR [rcx+0x48]
    0x29863cc: mov    rbx,rax
    0x29863cf: test   rbx,rbx
    0x29863d2: je     29864c4
    0x29863d8: mov    rax,QWORD PTR [rbx]
    0x29863db: mov    rdi,rbx
    0x29863de: call   QWORD PTR [rax+0x38]
    0x29863e1: test   al,al
    0x29863e3: je     29864c4
    0x29863e9: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x29863ee: mov    rdi,rax
    0x29863f1: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x29863f6: mov    r15d,eax
    0x29863f9: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x29863fe: mov    rdi,rax
    0x2986401: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2986406: mov    rdi,rax
    0x2986409: call   1e92730 <GameCore::AI::GlobalAi::GetMayhemTracker()@plt>
    0x298640e: mov    rdi,rax
    0x2986411: call   1f0ea20 <GameCore::AI::MayhemTracker::GetMayhem() const@plt>
    0x2986416: movss  DWORD PTR [rsp+0x14],xmm0
    0x298641c: lea    rdi,[rsp+0x8]
    0x2986421: mov    edx,ebp
    0x2986423: call   1e61af0 <GameCore::Game::DiplomaticRelations::GetWarTypeString(GameCore::WarTypes) const@plt>
    0x2986428: lea    rsi,[rip+0x476923]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x298642f: mov    rdi,rsp
    0x2986432: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2986437: mov    rdi,r13
    0x298643a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x298643f: mov    r13d,eax
    0x2986442: lea    rdi,[rsp+0x8]
    0x2986447: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x298644c: mov    r10,rax
    0x298644f: lea    rax,[rip+0x5b8067]        # 2f3e4bd <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x33fd>
    0x2986456: lea    rbp,[rip+0x5159ee]        # 2e9be4b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x671b>
    0x298645d: test   r12b,r12b
    0x2986460: cmovne rbp,rax
    0x2986464: movss  xmm0,DWORD PTR [rsp+0x14]
    0x298646a: cvtss2sd xmm0,xmm0
    0x298646e: lea    rsi,[rip+0x5b1f35]        # 2f383aa <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x80a>
    0x2986475: lea    r9,[rip+0x5b1f50]        # 2f383cc <typeinfo name for GameCore::Game::DiplomaticRelations::Initialize(GameCore::Game::IInstance*)::$_5+0x82c>
    0x298647c: mov    rdi,rsp
    0x298647f: mov    al,0x1
    0x2986481: mov    edx,r15d
    0x2986484: mov    ecx,r13d
    0x2986487: mov    r8d,r14d
    0x298648a: push   r10
    0x298648c: push   rbp
    0x298648d: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2986492: add    rsp,0x10
    0x2986496: mov    rax,QWORD PTR [rbx]
    0x2986499: mov    rbp,QWORD PTR [rax+0x10]
    0x298649d: mov    rdi,rsp
    0x29864a0: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29864a5: mov    rcx,rax
    0x29864a8: xor    eax,eax
    0x29864aa: mov    rdi,rbx
    0x29864ad: mov    rsi,rcx
    0x29864b0: call   rbp
    0x29864b2: mov    rdi,rsp
    0x29864b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29864ba: lea    rdi,[rsp+0x8]
    0x29864bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29864c4: add    rsp,0x18
    0x29864c8: pop    rbx
    0x29864c9: pop    r12
    0x29864cb: pop    r13
    0x29864cd: pop    r14
    0x29864cf: pop    r15
    0x29864d1: pop    rbp
    0x29864d2: ret
    0x29864d3: mov    rbx,rax
    0x29864d6: jmp    29864e3
    0x29864d8: mov    rbx,rax
    0x29864db: mov    rdi,rsp
    0x29864de: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29864e3: lea    rdi,[rsp+0x8]
    0x29864e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29864ed: mov    rdi,rbx
    0x29864f0: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x29863a0);
}

// XP2 pending 0x2986500
void DiplomaticRelations::GetAllianceTypeLevelEffectText(String::Basic & sText, GameCore::AllianceTypes eAllianceType, int iAllianceLevel, bool bIncludePrevious) const {
    /* XP2 assembly
    0x2986500: push   rbp
    0x2986501: push   r15
    0x2986503: push   r14
    0x2986505: push   r13
    0x2986507: push   r12
    0x2986509: push   rbx
    0x298650a: sub    rsp,0xd8
    0x2986511: mov    r12d,r8d
    0x2986514: mov    r13d,ecx
    0x2986517: mov    ebx,edx
    0x2986519: mov    r14,rsi
    0x298651c: lea    rsi,[rip+0x47682f]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2986523: mov    rdi,r14
    0x2986526: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x298652b: cmp    ebx,0xffffffff
    0x298652e: je     29866fe
    0x2986534: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2986539: mov    rbp,rax
    0x298653c: call   1e39020 <GameCore::Definitions::GetAllianceDefinitions()@plt>
    0x2986541: mov    rdi,rax
    0x2986544: mov    esi,ebx
    0x2986546: call   1fa2080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Alliance>::At(unsigned int) const@plt>
    0x298654b: mov    rbx,rax
    0x298654e: test   rbp,rbp
    0x2986551: je     29866fe
    0x2986557: test   rbx,rbx
    0x298655a: je     29866fe
    0x2986560: mov    rdi,rbp
    0x2986563: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x2986568: mov    rbp,rax
    0x298656b: test   rbp,rbp
    0x298656e: je     29866fe
    0x2986574: mov    rdi,rbp
    0x2986577: call   1f31a60 <GameEffects::Instance::GetTextProvider()@plt>
    0x298657c: mov    QWORD PTR [rsp+0x30],rax
    0x2986581: mov    rdi,rbp
    0x2986584: call   1e02540 <GameEffects::Instance::GetDatabaseUtility()@plt>
    0x2986589: mov    r15,rax
    0x298658c: lea    rdi,[rsp+0x20]
    0x2986591: xorps  xmm0,xmm0
    0x2986594: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x2986599: mov    QWORD PTR [rsp+0x20],0x0
    0x29865a2: call   1e82850 <GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> >::Allocator()@plt>
    0x29865a7: lea    eax,[r13-0x1]
    0x29865ab: lea    rdx,[rip+0x5adfea]        # 2f3459c <typeinfo name for GameCore::Emergency::Manager::CheckNewReligiousGoal(GameCore::Definition::EmergencyAlliance const* const&, unsigned int)::$_48+0x2dc>
    0x29865b2: lea    rdi,[rsp+0xe]
    0x29865b7: mov    esi,0x2
    0x29865bc: cmp    eax,0x8
    0x29865bf: ja     29865c8
    0x29865c1: xor    eax,eax
    0x29865c3: mov    ecx,r13d
    0x29865c6: jmp    29865cc
    0x29865c8: xor    ecx,ecx
    0x29865ca: xor    eax,eax
    0x29865cc: call   1e51ba0 <snprintf@plt>
    0x29865d1: test   r12b,r12b
    0x29865d4: je     2986600
    0x29865d6: call   1f82dd0 <GameEffects::DatabaseUtility::GetAllianceModifiersSql()@plt>
    0x29865db: mov    rbp,rax
    0x29865de: mov    rdi,rbx
    0x29865e1: call   1eefa70 <GameCore::Definition::Alliance::GetAllianceType() const@plt>
    0x29865e6: lea    rdi,[rsp+0x58]
    0x29865eb: lea    r8,[rsp+0xe]
    0x29865f0: mov    rsi,r15
    0x29865f3: mov    rdx,rbp
    0x29865f6: mov    rcx,rax
    0x29865f9: call   1efb2b0 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*, char const*) const@plt>
    0x29865fe: jmp    2986628
    0x2986600: call   1e8e870 <GameEffects::DatabaseUtility::GetAllianceModifiersSingleLevelSql()@plt>
    0x2986605: mov    rbp,rax
    0x2986608: mov    rdi,rbx
    0x298660b: call   1eefa70 <GameCore::Definition::Alliance::GetAllianceType() const@plt>
    0x2986610: lea    rdi,[rsp+0x58]
    0x2986615: lea    r8,[rsp+0xe]
    0x298661a: mov    rsi,r15
    0x298661d: mov    rdx,rbp
    0x2986620: mov    rcx,rax
    0x2986623: call   1efb2b0 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*, char const*) const@plt>
    0x2986628: lea    rdi,[rsp+0x10]
    0x298662d: lea    rbx,[rsp+0x58]
    0x2986632: mov    rsi,rbx
    0x2986635: call   1e8f820 <std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::__move_assign(std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >&, std::__1::integral_constant<bool, false>)@plt>
    0x298663a: mov    rdi,rbx
    0x298663d: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x2986642: mov    rbx,QWORD PTR [rsp+0x10]
    0x2986647: mov    rbp,QWORD PTR [rsp+0x18]
    0x298664c: cmp    rbx,rbp
    0x298664f: je     29866f4
    0x2986655: lea    r15,[rsp+0x40]
    0x298665a: lea    r12,[rsp+0x58]
    0x298665f: lea    r13,[rsp+0x38]
    0x2986664: mov    rdi,QWORD PTR [rbx]
    0x2986667: mov    rax,QWORD PTR [rdi]
    0x298666a: call   QWORD PTR [rax+0x10]
    0x298666d: mov    rdi,r15
    0x2986670: mov    rsi,rax
    0x2986673: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x2986678: mov    rdi,r12
    0x298667b: mov    rsi,QWORD PTR [rsp+0x30]
    0x2986680: mov    rdx,r15
    0x2986683: call   1edf810 <GameEffects::TextProvider::GetSummary(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >) const@plt>
    0x2986688: mov    rdi,r12
    0x298668b: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2986690: mov    rdi,r13
    0x2986693: mov    rsi,rax
    0x2986696: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x298669b: mov    rdi,r12
    0x298669e: call   1e2f960 <Localization::String::~String()@plt>
    0x29866a3: mov    rdi,r15
    0x29866a6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x29866ab: mov    rdi,r13
    0x29866ae: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x29866b3: test   rax,rax
    0x29866b6: je     29866df
    0x29866b8: mov    rdi,r14
    0x29866bb: call   1e33590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::GetLength() const@plt>
    0x29866c0: test   rax,rax
    0x29866c3: je     29866d4
    0x29866c5: mov    rdi,r14
    0x29866c8: lea    rsi,[rip+0x58171d]        # 2f07dec <typeinfo name for GameCore::Cache::City::EventStream::Manager+0x2c>
    0x29866cf: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x29866d4: mov    rdi,r14
    0x29866d7: mov    rsi,r13
    0x29866da: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x29866df: mov    rdi,r13
    0x29866e2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x29866e7: add    rbx,0x10
    0x29866eb: cmp    rbp,rbx
    0x29866ee: jne    2986664
    0x29866f4: lea    rdi,[rsp+0x10]
    0x29866f9: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x29866fe: add    rsp,0xd8
    0x2986705: pop    rbx
    0x2986706: pop    r12
    0x2986708: pop    r13
    0x298670a: pop    r14
    0x298670c: pop    r15
    0x298670e: pop    rbp
    0x298670f: ret
    0x2986710: jmp    2986732
    0x2986712: jmp    2986732
    0x2986714: mov    rbx,rax
    0x2986717: jmp    2986726
    0x2986719: mov    rbx,rax
    0x298671c: lea    rdi,[rsp+0x58]
    0x2986721: call   1e2f960 <Localization::String::~String()@plt>
    0x2986726: lea    rdi,[rsp+0x40]
    0x298672b: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2986730: jmp    2986744
    0x2986732: mov    rbx,rax
    0x2986735: jmp    2986744
    0x2986737: mov    rbx,rax
    0x298673a: lea    rdi,[rsp+0x38]
    0x298673f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2986744: lea    rdi,[rsp+0x10]
    0x2986749: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x298674e: mov    rdi,rbx
    0x2986751: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2986500);
}

// XP2 pending 0x2988110
xp2::Type<"GameCore::Game::DiplomaticRelationship<bool>"> & DiplomaticRelations::GetSymmetricDeal(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"bool">) {
    /* XP2 assembly
    0x2988110: mov    eax,DWORD PTR [rdi+0xc0]
    0x2988116: lea    edi,[rax-0x1]
    0x2988119: imul   edi,eax
    0x298811c: sar    edi,1
    0x298811e: cmp    esi,edx
    0x2988120: mov    eax,esi
    0x2988122: cmovl  eax,edx
    0x2988125: cmovle edx,esi
    0x2988128: lea    esi,[rax+0x1]
    0x298812b: imul   esi,eax
    0x298812e: sar    esi,1
    0x2988130: sub    edx,esi
    0x2988132: add    edx,edi
    0x2988134: movsxd rsi,edx
    0x2988137: mov    rdi,rcx
    0x298813a: jmp    1e39ea0 <Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    */
    xp2::unimplemented(0x2988110);
}

// XP2 pending 0x2988140
const bool DiplomaticRelations::GetSymmetricDealValue(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"bool">) const {
    /* XP2 assembly
    0x2988140: push   rax
    0x2988141: mov    eax,DWORD PTR [rdi+0xc0]
    0x2988147: lea    edi,[rax-0x1]
    0x298814a: imul   edi,eax
    0x298814d: sar    edi,1
    0x298814f: cmp    esi,edx
    0x2988151: mov    eax,esi
    0x2988153: cmovl  eax,edx
    0x2988156: cmovle edx,esi
    0x2988159: lea    esi,[rax+0x1]
    0x298815c: imul   esi,eax
    0x298815f: sar    esi,1
    0x2988161: sub    edx,esi
    0x2988163: add    edx,edi
    0x2988165: movsxd rsi,edx
    0x2988168: mov    rdi,rcx
    0x298816b: call   1f7e9a0 <Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2988170: mov    al,BYTE PTR [rax]
    0x2988172: pop    rcx
    0x2988173: ret
    */
    xp2::unimplemented(0x2988140);
}

// XP2 pending 0x2988180
int DiplomaticRelations::GetSymmetricDealGameTurn(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"bool">) const {
    /* XP2 assembly
    0x2988180: push   rbp
    0x2988181: push   r15
    0x2988183: push   r14
    0x2988185: push   r12
    0x2988187: push   rbx
    0x2988188: mov    r14,rcx
    0x298818b: mov    r15d,edx
    0x298818e: mov    ebx,esi
    0x2988190: mov    r12d,DWORD PTR [rdi+0xc0]
    0x2988197: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x298819c: mov    rdi,rax
    0x298819f: mov    esi,ebx
    0x29881a1: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x29881a6: mov    ebp,0xffffffff
    0x29881ab: test   al,al
    0x29881ad: je     2988202
    0x29881af: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x29881b4: mov    rdi,rax
    0x29881b7: mov    esi,r15d
    0x29881ba: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x29881bf: test   al,al
    0x29881c1: je     2988202
    0x29881c3: lea    eax,[r12-0x1]
    0x29881c8: imul   eax,r12d
    0x29881cc: sar    eax,1
    0x29881ce: cmp    ebx,r15d
    0x29881d1: jge    29881e6
    0x29881d3: lea    ecx,[r15+0x1]
    0x29881d7: imul   ecx,r15d
    0x29881db: sar    ecx,1
    0x29881dd: sub    ebx,ecx
    0x29881df: add    ebx,eax
    0x29881e1: movsxd rsi,ebx
    0x29881e4: jmp    29881f7
    0x29881e6: lea    ecx,[rbx+0x1]
    0x29881e9: imul   ecx,ebx
    0x29881ec: sar    ecx,1
    0x29881ee: sub    r15d,ecx
    0x29881f1: add    r15d,eax
    0x29881f4: movsxd rsi,r15d
    0x29881f7: mov    rdi,r14
    0x29881fa: call   1f7e9a0 <Types::Vector<GameCore::Game::DiplomaticRelationship<bool>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x29881ff: mov    ebp,DWORD PTR [rax+0x4]
    0x2988202: mov    eax,ebp
    0x2988204: pop    rbx
    0x2988205: pop    r12
    0x2988207: pop    r14
    0x2988209: pop    r15
    0x298820b: pop    rbp
    0x298820c: ret
    */
    xp2::unimplemented(0x2988180);
}

// XP2 pending 0x2988350
xp2::Type<"GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>"> & DiplomaticRelations::GetSymmetricDeal(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"GameCore::AllianceTypes">) {
    /* XP2 assembly
    0x2988350: mov    eax,DWORD PTR [rdi+0xc0]
    0x2988356: lea    edi,[rax-0x1]
    0x2988359: imul   edi,eax
    0x298835c: sar    edi,1
    0x298835e: cmp    esi,edx
    0x2988360: mov    eax,esi
    0x2988362: cmovl  eax,edx
    0x2988365: cmovle edx,esi
    0x2988368: lea    esi,[rax+0x1]
    0x298836b: imul   esi,eax
    0x298836e: sar    esi,1
    0x2988370: sub    edx,esi
    0x2988372: add    edx,edi
    0x2988374: movsxd rsi,edx
    0x2988377: mov    rdi,rcx
    0x298837a: jmp    1e9f8f0 <Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    */
    xp2::unimplemented(0x2988350);
}

// XP2 pending 0x2988430
const GameCore::AllianceTypes DiplomaticRelations::GetSymmetricDealValue(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"GameCore::AllianceTypes">) const {
    /* XP2 assembly
    0x2988430: push   rax
    0x2988431: mov    eax,DWORD PTR [rdi+0xc0]
    0x2988437: lea    edi,[rax-0x1]
    0x298843a: imul   edi,eax
    0x298843d: sar    edi,1
    0x298843f: cmp    esi,edx
    0x2988441: mov    eax,esi
    0x2988443: cmovl  eax,edx
    0x2988446: cmovle edx,esi
    0x2988449: lea    esi,[rax+0x1]
    0x298844c: imul   esi,eax
    0x298844f: sar    esi,1
    0x2988451: sub    edx,esi
    0x2988453: add    edx,edi
    0x2988455: movsxd rsi,edx
    0x2988458: mov    rdi,rcx
    0x298845b: call   1eece80 <Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2988460: mov    eax,DWORD PTR [rax]
    0x2988462: pop    rcx
    0x2988463: ret
    */
    xp2::unimplemented(0x2988430);
}

// XP2 pending 0x2988470
int DiplomaticRelations::GetSymmetricDealGameTurn(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"GameCore::AllianceTypes">) const {
    /* XP2 assembly
    0x2988470: push   rbp
    0x2988471: push   r15
    0x2988473: push   r14
    0x2988475: push   r12
    0x2988477: push   rbx
    0x2988478: mov    r14,rcx
    0x298847b: mov    r15d,edx
    0x298847e: mov    ebx,esi
    0x2988480: mov    r12d,DWORD PTR [rdi+0xc0]
    0x2988487: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x298848c: mov    rdi,rax
    0x298848f: mov    esi,ebx
    0x2988491: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2988496: mov    ebp,0xffffffff
    0x298849b: test   al,al
    0x298849d: je     29884f2
    0x298849f: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x29884a4: mov    rdi,rax
    0x29884a7: mov    esi,r15d
    0x29884aa: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x29884af: test   al,al
    0x29884b1: je     29884f2
    0x29884b3: lea    eax,[r12-0x1]
    0x29884b8: imul   eax,r12d
    0x29884bc: sar    eax,1
    0x29884be: cmp    ebx,r15d
    0x29884c1: jge    29884d6
    0x29884c3: lea    ecx,[r15+0x1]
    0x29884c7: imul   ecx,r15d
    0x29884cb: sar    ecx,1
    0x29884cd: sub    ebx,ecx
    0x29884cf: add    ebx,eax
    0x29884d1: movsxd rsi,ebx
    0x29884d4: jmp    29884e7
    0x29884d6: lea    ecx,[rbx+0x1]
    0x29884d9: imul   ecx,ebx
    0x29884dc: sar    ecx,1
    0x29884de: sub    r15d,ecx
    0x29884e1: add    r15d,eax
    0x29884e4: movsxd rsi,r15d
    0x29884e7: mov    rdi,r14
    0x29884ea: call   1eece80 <Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::AllianceTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x29884ef: mov    ebp,DWORD PTR [rax+0x4]
    0x29884f2: mov    eax,ebp
    0x29884f4: pop    rbx
    0x29884f5: pop    r12
    0x29884f7: pop    r14
    0x29884f9: pop    r15
    0x29884fb: pop    rbp
    0x29884fc: ret
    */
    xp2::unimplemented(0x2988470);
}

// XP2 pending 0x2988500
xp2::Type<"GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>"> & DiplomaticRelations::GetSymmetricDeal(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"GameCore::TechTypes">) {
    /* XP2 assembly
    0x2988500: mov    eax,DWORD PTR [rdi+0xc0]
    0x2988506: lea    edi,[rax-0x1]
    0x2988509: imul   edi,eax
    0x298850c: sar    edi,1
    0x298850e: cmp    esi,edx
    0x2988510: mov    eax,esi
    0x2988512: cmovl  eax,edx
    0x2988515: cmovle edx,esi
    0x2988518: lea    esi,[rax+0x1]
    0x298851b: imul   esi,eax
    0x298851e: sar    esi,1
    0x2988520: sub    edx,esi
    0x2988522: add    edx,edi
    0x2988524: movsxd rsi,edx
    0x2988527: mov    rdi,rcx
    0x298852a: jmp    1f8fa10 <Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    */
    xp2::unimplemented(0x2988500);
}

// XP2 pending 0x2988530
const GameCore::TechTypes DiplomaticRelations::GetSymmetricDealValue(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"GameCore::TechTypes">) const {
    /* XP2 assembly
    0x2988530: push   rax
    0x2988531: mov    eax,DWORD PTR [rdi+0xc0]
    0x2988537: lea    edi,[rax-0x1]
    0x298853a: imul   edi,eax
    0x298853d: sar    edi,1
    0x298853f: cmp    esi,edx
    0x2988541: mov    eax,esi
    0x2988543: cmovl  eax,edx
    0x2988546: cmovle edx,esi
    0x2988549: lea    esi,[rax+0x1]
    0x298854c: imul   esi,eax
    0x298854f: sar    esi,1
    0x2988551: sub    edx,esi
    0x2988553: add    edx,edi
    0x2988555: movsxd rsi,edx
    0x2988558: mov    rdi,rcx
    0x298855b: call   1f27210 <Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2988560: mov    eax,DWORD PTR [rax]
    0x2988562: pop    rcx
    0x2988563: ret
    */
    xp2::unimplemented(0x2988530);
}

// XP2 pending 0x2988570
xp2::Type<"GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>"> & DiplomaticRelations::GetSymmetricDeal(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"GameCore::WarTypes">) {
    /* XP2 assembly
    0x2988570: mov    eax,DWORD PTR [rdi+0xc0]
    0x2988576: lea    edi,[rax-0x1]
    0x2988579: imul   edi,eax
    0x298857c: sar    edi,1
    0x298857e: cmp    esi,edx
    0x2988580: mov    eax,esi
    0x2988582: cmovl  eax,edx
    0x2988585: cmovle edx,esi
    0x2988588: lea    esi,[rax+0x1]
    0x298858b: imul   esi,eax
    0x298858e: sar    esi,1
    0x2988590: sub    edx,esi
    0x2988592: add    edx,edi
    0x2988594: movsxd rsi,edx
    0x2988597: mov    rdi,rcx
    0x298859a: jmp    1e4e9e0 <Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    */
    xp2::unimplemented(0x2988570);
}

// XP2 pending 0x29885a0
xp2::Type<"GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>"> & DiplomaticRelations::GetSymmetricDeal(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"GameCore::PlayerTypes">) {
    /* XP2 assembly
    0x29885a0: mov    eax,DWORD PTR [rdi+0xc0]
    0x29885a6: lea    edi,[rax-0x1]
    0x29885a9: imul   edi,eax
    0x29885ac: sar    edi,1
    0x29885ae: cmp    esi,edx
    0x29885b0: mov    eax,esi
    0x29885b2: cmovl  eax,edx
    0x29885b5: cmovle edx,esi
    0x29885b8: lea    esi,[rax+0x1]
    0x29885bb: imul   esi,eax
    0x29885be: sar    esi,1
    0x29885c0: sub    edx,esi
    0x29885c2: add    edx,edi
    0x29885c4: movsxd rsi,edx
    0x29885c7: mov    rdi,rcx
    0x29885ca: jmp    1e00320 <Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    */
    xp2::unimplemented(0x29885a0);
}

// XP2 pending 0x29885d0
const GameCore::WarTypes DiplomaticRelations::GetSymmetricDealValue(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"GameCore::WarTypes">) const {
    /* XP2 assembly
    0x29885d0: push   rax
    0x29885d1: mov    eax,DWORD PTR [rdi+0xc0]
    0x29885d7: lea    edi,[rax-0x1]
    0x29885da: imul   edi,eax
    0x29885dd: sar    edi,1
    0x29885df: cmp    esi,edx
    0x29885e1: mov    eax,esi
    0x29885e3: cmovl  eax,edx
    0x29885e6: cmovle edx,esi
    0x29885e9: lea    esi,[rax+0x1]
    0x29885ec: imul   esi,eax
    0x29885ef: sar    esi,1
    0x29885f1: sub    edx,esi
    0x29885f3: add    edx,edi
    0x29885f5: movsxd rsi,edx
    0x29885f8: mov    rdi,rcx
    0x29885fb: call   1fac360 <Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2988600: mov    eax,DWORD PTR [rax]
    0x2988602: pop    rcx
    0x2988603: ret
    */
    xp2::unimplemented(0x29885d0);
}

// XP2 pending 0x2988610
const GameCore::PlayerTypes DiplomaticRelations::GetSymmetricDealValue(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"GameCore::PlayerTypes">) const {
    /* XP2 assembly
    0x2988610: push   rax
    0x2988611: mov    eax,DWORD PTR [rdi+0xc0]
    0x2988617: lea    edi,[rax-0x1]
    0x298861a: imul   edi,eax
    0x298861d: sar    edi,1
    0x298861f: cmp    esi,edx
    0x2988621: mov    eax,esi
    0x2988623: cmovl  eax,edx
    0x2988626: cmovle edx,esi
    0x2988629: lea    esi,[rax+0x1]
    0x298862c: imul   esi,eax
    0x298862f: sar    esi,1
    0x2988631: sub    edx,esi
    0x2988633: add    edx,edi
    0x2988635: movsxd rsi,edx
    0x2988638: mov    rdi,rcx
    0x298863b: call   1ed6f20 <Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::PlayerTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2988640: mov    eax,DWORD PTR [rax]
    0x2988642: pop    rcx
    0x2988643: ret
    */
    xp2::unimplemented(0x2988610);
}

// XP2 pending 0x2988650
int DiplomaticRelations::GetSymmetricDealGameTurn(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"GameCore::WarTypes">) const {
    /* XP2 assembly
    0x2988650: push   rbp
    0x2988651: push   r15
    0x2988653: push   r14
    0x2988655: push   r12
    0x2988657: push   rbx
    0x2988658: mov    r14,rcx
    0x298865b: mov    r15d,edx
    0x298865e: mov    ebx,esi
    0x2988660: mov    r12d,DWORD PTR [rdi+0xc0]
    0x2988667: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x298866c: mov    rdi,rax
    0x298866f: mov    esi,ebx
    0x2988671: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2988676: mov    ebp,0xffffffff
    0x298867b: test   al,al
    0x298867d: je     29886d2
    0x298867f: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2988684: mov    rdi,rax
    0x2988687: mov    esi,r15d
    0x298868a: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x298868f: test   al,al
    0x2988691: je     29886d2
    0x2988693: lea    eax,[r12-0x1]
    0x2988698: imul   eax,r12d
    0x298869c: sar    eax,1
    0x298869e: cmp    ebx,r15d
    0x29886a1: jge    29886b6
    0x29886a3: lea    ecx,[r15+0x1]
    0x29886a7: imul   ecx,r15d
    0x29886ab: sar    ecx,1
    0x29886ad: sub    ebx,ecx
    0x29886af: add    ebx,eax
    0x29886b1: movsxd rsi,ebx
    0x29886b4: jmp    29886c7
    0x29886b6: lea    ecx,[rbx+0x1]
    0x29886b9: imul   ecx,ebx
    0x29886bc: sar    ecx,1
    0x29886be: sub    r15d,ecx
    0x29886c1: add    r15d,eax
    0x29886c4: movsxd rsi,r15d
    0x29886c7: mov    rdi,r14
    0x29886ca: call   1fac360 <Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x29886cf: mov    ebp,DWORD PTR [rax+0x4]
    0x29886d2: mov    eax,ebp
    0x29886d4: pop    rbx
    0x29886d5: pop    r12
    0x29886d7: pop    r14
    0x29886d9: pop    r15
    0x29886db: pop    rbp
    0x29886dc: ret
    */
    xp2::unimplemented(0x2988650);
}

// XP2 pending 0x29886e0
int & DiplomaticRelations::EditSymmetricDealGameTurn(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"GameCore::WarTypes">) {
    /* XP2 assembly
    0x29886e0: push   r15
    0x29886e2: push   r14
    0x29886e4: push   r12
    0x29886e6: push   rbx
    0x29886e7: push   rax
    0x29886e8: mov    r14,rcx
    0x29886eb: mov    r15d,edx
    0x29886ee: mov    ebx,esi
    0x29886f0: mov    r12d,DWORD PTR [rdi+0xc0]
    0x29886f7: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x29886fc: mov    rdi,rax
    0x29886ff: mov    esi,ebx
    0x2988701: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2988706: test   al,al
    0x2988708: je     2988741
    0x298870a: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x298870f: mov    rdi,rax
    0x2988712: mov    esi,r15d
    0x2988715: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x298871a: test   al,al
    0x298871c: je     2988741
    0x298871e: lea    eax,[r12-0x1]
    0x2988723: imul   eax,r12d
    0x2988727: sar    eax,1
    0x2988729: cmp    ebx,r15d
    0x298872c: jge    298875b
    0x298872e: lea    ecx,[r15+0x1]
    0x2988732: imul   ecx,r15d
    0x2988736: sar    ecx,1
    0x2988738: sub    ebx,ecx
    0x298873a: add    ebx,eax
    0x298873c: movsxd rsi,ebx
    0x298873f: jmp    2988743
    0x2988741: xor    esi,esi
    0x2988743: mov    rdi,r14
    0x2988746: call   1e4e9e0 <Types::Vector<GameCore::Game::DiplomaticRelationship<GameCore::WarTypes>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x298874b: add    rax,0x4
    0x298874f: add    rsp,0x8
    0x2988753: pop    rbx
    0x2988754: pop    r12
    0x2988756: pop    r14
    0x2988758: pop    r15
    0x298875a: ret
    0x298875b: lea    ecx,[rbx+0x1]
    0x298875e: imul   ecx,ebx
    0x2988761: sar    ecx,1
    0x2988763: sub    r15d,ecx
    0x2988766: add    r15d,eax
    0x2988769: movsxd rsi,r15d
    0x298876c: jmp    2988743
    */
    xp2::unimplemented(0x29886e0);
}

// XP2 pending 0x29887e0
xp2::Type<"GameCore::Game::DiplomaticRelationship<int>"> & DiplomaticRelations::GetSymmetricDeal(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"int">) {
    /* XP2 assembly
    0x29887e0: mov    eax,DWORD PTR [rdi+0xc0]
    0x29887e6: lea    edi,[rax-0x1]
    0x29887e9: imul   edi,eax
    0x29887ec: sar    edi,1
    0x29887ee: cmp    esi,edx
    0x29887f0: mov    eax,esi
    0x29887f2: cmovl  eax,edx
    0x29887f5: cmovle edx,esi
    0x29887f8: lea    esi,[rax+0x1]
    0x29887fb: imul   esi,eax
    0x29887fe: sar    esi,1
    0x2988800: sub    edx,esi
    0x2988802: add    edx,edi
    0x2988804: movsxd rsi,edx
    0x2988807: mov    rdi,rcx
    0x298880a: jmp    1e83310 <Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    */
    xp2::unimplemented(0x29887e0);
}

// XP2 pending 0x2988810
const int DiplomaticRelations::GetSymmetricDealValue(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"int">) const {
    /* XP2 assembly
    0x2988810: push   rax
    0x2988811: mov    eax,DWORD PTR [rdi+0xc0]
    0x2988817: lea    edi,[rax-0x1]
    0x298881a: imul   edi,eax
    0x298881d: sar    edi,1
    0x298881f: cmp    esi,edx
    0x2988821: mov    eax,esi
    0x2988823: cmovl  eax,edx
    0x2988826: cmovle edx,esi
    0x2988829: lea    esi,[rax+0x1]
    0x298882c: imul   esi,eax
    0x298882f: sar    esi,1
    0x2988831: sub    edx,esi
    0x2988833: add    edx,edi
    0x2988835: movsxd rsi,edx
    0x2988838: mov    rdi,rcx
    0x298883b: call   1e30780 <Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2988840: mov    eax,DWORD PTR [rax]
    0x2988842: pop    rcx
    0x2988843: ret
    */
    xp2::unimplemented(0x2988810);
}

// XP2 pending 0x2988850
int DiplomaticRelations::GetSymmetricDealGameTurn(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const xp2::Type<"Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1, 0> >"> & vector, xp2::Specialization<"int">) const {
    /* XP2 assembly
    0x2988850: push   rbp
    0x2988851: push   r15
    0x2988853: push   r14
    0x2988855: push   r12
    0x2988857: push   rbx
    0x2988858: mov    r14,rcx
    0x298885b: mov    r15d,edx
    0x298885e: mov    ebx,esi
    0x2988860: mov    r12d,DWORD PTR [rdi+0xc0]
    0x2988867: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x298886c: mov    rdi,rax
    0x298886f: mov    esi,ebx
    0x2988871: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2988876: mov    ebp,0xffffffff
    0x298887b: test   al,al
    0x298887d: je     29888d2
    0x298887f: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2988884: mov    rdi,rax
    0x2988887: mov    esi,r15d
    0x298888a: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x298888f: test   al,al
    0x2988891: je     29888d2
    0x2988893: lea    eax,[r12-0x1]
    0x2988898: imul   eax,r12d
    0x298889c: sar    eax,1
    0x298889e: cmp    ebx,r15d
    0x29888a1: jge    29888b6
    0x29888a3: lea    ecx,[r15+0x1]
    0x29888a7: imul   ecx,r15d
    0x29888ab: sar    ecx,1
    0x29888ad: sub    ebx,ecx
    0x29888af: add    ebx,eax
    0x29888b1: movsxd rsi,ebx
    0x29888b4: jmp    29888c7
    0x29888b6: lea    ecx,[rbx+0x1]
    0x29888b9: imul   ecx,ebx
    0x29888bc: sar    ecx,1
    0x29888be: sub    r15d,ecx
    0x29888c1: add    r15d,eax
    0x29888c4: movsxd rsi,r15d
    0x29888c7: mov    rdi,r14
    0x29888ca: call   1e30780 <Types::Vector<GameCore::Game::DiplomaticRelationship<int>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x29888cf: mov    ebp,DWORD PTR [rax+0x4]
    0x29888d2: mov    eax,ebp
    0x29888d4: pop    rbx
    0x29888d5: pop    r12
    0x29888d7: pop    r14
    0x29888d9: pop    r15
    0x29888db: pop    rbp
    0x29888dc: ret
    */
    xp2::unimplemented(0x2988850);
}

} // namespace xp2::GameCore::Game
