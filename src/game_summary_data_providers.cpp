
#if 0 // XP2 scaffold
// GameCore::GameSummary::AutoRegister<GameCore::GameSummary::IDataProvider, GameCore::GameSummary::GeneralPlayerDataProvider>
// XP2 pending 0x2645760
GameCore::GameSummary::AutoRegister<GameCore::GameSummary::IDataProvider, GameCore::GameSummary::GeneralPlayerDataProvider>::AutoRegister() {
    /* XP2 assembly
    0x2645760: jmp    1e46840 <void GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::Register<GameCore::GameSummary::GeneralPlayerDataProvider>()@plt>
    */
    throw "TODO: reconstruct 0x2645760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::AutoRegister<GameCore::GameSummary::IDataProvider, GameCore::GameSummary::XP1PlayerDataProvider>
// XP2 pending 0x2dcba10
GameCore::GameSummary::AutoRegister<GameCore::GameSummary::IDataProvider, GameCore::GameSummary::XP1PlayerDataProvider>::AutoRegister() {
    /* XP2 assembly
    0x2dcba10: jmp    1f21130 <void GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::Register<GameCore::GameSummary::XP1PlayerDataProvider>()@plt>
    */
    throw "TODO: reconstruct 0x2dcba10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::AutoRegister<GameCore::GameSummary::IDataProvider, GameCore::GameSummary::XP2PlayerDataProvider>
// XP2 pending 0x2dd1930
GameCore::GameSummary::AutoRegister<GameCore::GameSummary::IDataProvider, GameCore::GameSummary::XP2PlayerDataProvider>::AutoRegister() {
    /* XP2 assembly
    0x2dd1930: jmp    1f5d5e0 <void GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::Register<GameCore::GameSummary::XP2PlayerDataProvider>()@plt>
    */
    throw "TODO: reconstruct 0x2dd1930";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::DataProvider
// XP2 pending 0x2d34860
GameCore::GameSummary::DataProvider::~DataProvider() {
    /* XP2 assembly
    0x2d34860: push   rbx
    0x2d34861: mov    rbx,rdi
    0x2d34864: mov    rax,QWORD PTR [rip+0xddff1d]        # 3b14788 <vtable for GameCore::GameSummary::DataProvider+0x1dde8>
    0x2d3486b: add    rax,0x10
    0x2d3486f: mov    QWORD PTR [rbx],rax
    0x2d34872: lea    rdi,[rbx+0x10]
    0x2d34876: call   1f986f0 <std::__1::__vector_base<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::~__vector_base()@plt>
    0x2d3487b: mov    rdi,rbx
    0x2d3487e: pop    rbx
    0x2d3487f: jmp    1ea4d80 <GameCore::GameSummary::IDataProvider::~IDataProvider()@plt>
    */
    throw "TODO: reconstruct 0x2d34860";
}
// XP2 pending 0x2d34890
GameCore::GameSummary::DataProvider::~DataProvider() {
    /* XP2 assembly
    0x2d34890: push   rbx
    0x2d34891: mov    rbx,rdi
    0x2d34894: call   1f4e680 <GameCore::GameSummary::DataProvider::~DataProvider()@plt>
    0x2d34899: mov    rdi,rbx
    0x2d3489c: pop    rbx
    0x2d3489d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d34890";
}
// XP2 pending 0x2d348c0
bool GameCore::GameSummary::DataProvider::CanInitialize() const {
    /* XP2 assembly
    0x2d348c0: mov    al,0x1
    0x2d348c2: ret
    */
    throw "TODO: reconstruct 0x2d348c0";
}
// XP2 pending 0x2d342e0
bool GameCore::GameSummary::DataProvider::Initialize(GameCore::GameSummary::Instance * instance) {
    /* XP2 assembly
    0x2d342e0: push   r14
    0x2d342e2: push   rbx
    0x2d342e3: push   rax
    0x2d342e4: mov    r14,rsi
    0x2d342e7: mov    rbx,rdi
    0x2d342ea: mov    rax,QWORD PTR [rbx]
    0x2d342ed: call   QWORD PTR [rax+0x28]
    0x2d342f0: test   al,al
    0x2d342f2: je     2d34318
    0x2d342f4: mov    QWORD PTR [rbx+0x8],r14
    0x2d342f8: test   r14,r14
    0x2d342fb: je     2d34318
    0x2d342fd: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2d34302: mov    rcx,QWORD PTR [rbx]
    0x2d34305: mov    rcx,QWORD PTR [rcx+0x30]
    0x2d34309: mov    rdi,rbx
    0x2d3430c: mov    rsi,rax
    0x2d3430f: add    rsp,0x8
    0x2d34313: pop    rbx
    0x2d34314: pop    r14
    0x2d34316: jmp    rcx
    0x2d34318: xor    eax,eax
    0x2d3431a: add    rsp,0x8
    0x2d3431e: pop    rbx
    0x2d3431f: pop    r14
    0x2d34321: ret
    */
    throw "TODO: reconstruct 0x2d342e0";
}
// XP2 pending 0x2d34330
void GameCore::GameSummary::DataProvider::Shutdown() {
    /* XP2 assembly
    0x2d34330: push   r15
    0x2d34332: push   r14
    0x2d34334: push   r12
    0x2d34336: push   rbx
    0x2d34337: push   rax
    0x2d34338: mov    r14,rdi
    0x2d3433b: mov    rbx,QWORD PTR [r14+0x10]
    0x2d3433f: mov    r15,QWORD PTR [r14+0x18]
    0x2d34343: cmp    rbx,r15
    0x2d34346: je     2d34361
    0x2d34348: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d34350: mov    rdi,rbx
    0x2d34353: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2d34358: add    rbx,0x10
    0x2d3435c: cmp    r15,rbx
    0x2d3435f: jne    2d34350
    0x2d34361: mov    r15,QWORD PTR [r14+0x10]
    0x2d34365: mov    rbx,QWORD PTR [r14+0x18]
    0x2d34369: cmp    rbx,r15
    0x2d3436c: je     2d34392
    0x2d3436e: mov    r12,r15
    0x2d34371: sub    r12,rbx
    0x2d34374: add    rbx,0xfffffffffffffff0
    0x2d34378: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d34380: mov    rdi,rbx
    0x2d34383: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2d34388: add    rbx,0xfffffffffffffff0
    0x2d3438c: add    r12,0x10
    0x2d34390: jne    2d34380
    0x2d34392: mov    QWORD PTR [r14+0x18],r15
    0x2d34396: mov    QWORD PTR [r14+0x8],0x0
    0x2d3439e: add    rsp,0x8
    0x2d343a2: pop    rbx
    0x2d343a3: pop    r12
    0x2d343a5: pop    r14
    0x2d343a7: pop    r15
    0x2d343a9: ret
    */
    throw "TODO: reconstruct 0x2d34330";
}
// XP2 pending 0x2d348b0
void GameCore::GameSummary::DataProvider::ProvideData() {
    /* XP2 assembly
    0x2d348b0: ret
    */
    throw "TODO: reconstruct 0x2d348b0";
}
// XP2 pending 0x2d343b0
GameCore::GameSummary::Instance & GameCore::GameSummary::DataProvider::GetGameSummary() {
    /* XP2 assembly
    0x2d343b0: mov    rax,QWORD PTR [rdi+0x8]
    0x2d343b4: ret
    */
    throw "TODO: reconstruct 0x2d343b0";
}
// XP2 pending 0x2d348d0
bool GameCore::GameSummary::DataProvider::Initialize(GameCore::Game::Instance & game) {
    /* XP2 assembly
    0x2d348d0: mov    al,0x1
    0x2d348d2: ret
    */
    throw "TODO: reconstruct 0x2d348d0";
}
// XP2 pending 0x2d343c0
void GameCore::GameSummary::DataProvider::Track(GameCore::Message::Handle && handle) {
    /* XP2 assembly
    0x2d343c0: push   rbx
    0x2d343c1: mov    rbx,rdi
    0x2d343c4: mov    rdi,QWORD PTR [rbx+0x18]
    0x2d343c8: cmp    rdi,QWORD PTR [rbx+0x20]
    0x2d343cc: jae    2d343da
    0x2d343ce: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x2d343d3: add    QWORD PTR [rbx+0x18],0x10
    0x2d343d8: pop    rbx
    0x2d343d9: ret
    0x2d343da: add    rbx,0x10
    0x2d343de: mov    rdi,rbx
    0x2d343e1: pop    rbx
    0x2d343e2: jmp    1ee4a30 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__push_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    */
    throw "TODO: reconstruct 0x2d343c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::IDataProvider
// XP2 pending 0x2645cf0
GameCore::GameSummary::IDataProvider::IDataProvider() {
    /* XP2 assembly
    0x2645cf0: mov    rax,QWORD PTR [rip+0x14c8529]        # 3b0e220 <vtable for GameCore::GameSummary::IDataProvider+0x64248>
    0x2645cf7: add    rax,0x10
    0x2645cfb: mov    QWORD PTR [rdi],rax
    0x2645cfe: ret
    */
    throw "TODO: reconstruct 0x2645cf0";
}
// XP2 pending 0x2645d00
GameCore::GameSummary::IDataProvider::~IDataProvider() {
    /* XP2 assembly
    0x2645d00: ret
    */
    throw "TODO: reconstruct 0x2645d00";
}
// XP2 pending 0x2645d10
GameCore::GameSummary::IDataProvider::~IDataProvider() {
    /* XP2 assembly
    0x2645d10: ud2
    */
    throw "TODO: reconstruct 0x2645d10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>
// XP2 pending 0x2645910
void GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::Register<GameCore::GameSummary::GeneralPlayerDataProvider>() {
    /* XP2 assembly
    0x2645910: push   r14
    0x2645912: push   rbx
    0x2645913: push   rax
    0x2645914: call   1ea98c0 <GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::GetTypes()@plt>
    0x2645919: mov    r14,rax
    0x264591c: mov    edi,0x28
    0x2645921: call   1e72570 <operator new(unsigned long)@plt>
    0x2645926: mov    rbx,rax
    0x2645929: xorps  xmm0,xmm0
    0x264592c: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2645930: movaps XMMWORD PTR [rbx],xmm0
    0x2645933: mov    QWORD PTR [rbx+0x20],0x0
    0x264593b: mov    rdi,rbx
    0x264593e: call   1f4ba30 <GameCore::GameSummary::GeneralPlayerDataProvider::GeneralPlayerDataProvider()@plt>
    0x2645943: mov    QWORD PTR [rsp],rbx
    0x2645947: mov    rax,QWORD PTR [r14+0x8]
    0x264594b: cmp    rax,QWORD PTR [r14+0x10]
    0x264594f: jae    264595f
    0x2645951: mov    rcx,QWORD PTR [rsp]
    0x2645955: mov    QWORD PTR [rax],rcx
    0x2645958: add    QWORD PTR [r14+0x8],0x8
    0x264595d: jmp    264596a
    0x264595f: mov    rsi,rsp
    0x2645962: mov    rdi,r14
    0x2645965: call   1efe050 <void std::__1::vector<std::__1::unique_ptr<GameCore::GameSummary::IDataProvider, std::__1::default_delete<GameCore::GameSummary::IDataProvider> >, std::__1::allocator<std::__1::unique_ptr<GameCore::GameSummary::IDataProvider, std::__1::default_delete<GameCore::GameSummary::IDataProvider> > > >::__emplace_back_slow_path<GameCore::GameSummary::GeneralPlayerDataProvider*>(GameCore::GameSummary::GeneralPlayerDataProvider*&&)@plt>
    0x264596a: add    rsp,0x8
    0x264596e: pop    rbx
    0x264596f: pop    r14
    0x2645971: ret
    */
    throw "TODO: reconstruct 0x2645910";
}
// XP2 pending 0x2dcba40
void GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::Register<GameCore::GameSummary::XP1PlayerDataProvider>() {
    /* XP2 assembly
    0x2dcba40: push   r14
    0x2dcba42: push   rbx
    0x2dcba43: push   rax
    0x2dcba44: call   1ea98c0 <GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::GetTypes()@plt>
    0x2dcba49: mov    r14,rax
    0x2dcba4c: mov    edi,0x28
    0x2dcba51: call   1e72570 <operator new(unsigned long)@plt>
    0x2dcba56: mov    rbx,rax
    0x2dcba59: xorps  xmm0,xmm0
    0x2dcba5c: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2dcba60: movaps XMMWORD PTR [rbx],xmm0
    0x2dcba63: mov    QWORD PTR [rbx+0x20],0x0
    0x2dcba6b: mov    rdi,rbx
    0x2dcba6e: call   1ed4fc0 <GameCore::GameSummary::XP1PlayerDataProvider::XP1PlayerDataProvider()@plt>
    0x2dcba73: mov    QWORD PTR [rsp],rbx
    0x2dcba77: mov    rax,QWORD PTR [r14+0x8]
    0x2dcba7b: cmp    rax,QWORD PTR [r14+0x10]
    0x2dcba7f: jae    2dcba8f
    0x2dcba81: mov    rcx,QWORD PTR [rsp]
    0x2dcba85: mov    QWORD PTR [rax],rcx
    0x2dcba88: add    QWORD PTR [r14+0x8],0x8
    0x2dcba8d: jmp    2dcba9a
    0x2dcba8f: mov    rsi,rsp
    0x2dcba92: mov    rdi,r14
    0x2dcba95: call   1f77490 <void std::__1::vector<std::__1::unique_ptr<GameCore::GameSummary::IDataProvider, std::__1::default_delete<GameCore::GameSummary::IDataProvider> >, std::__1::allocator<std::__1::unique_ptr<GameCore::GameSummary::IDataProvider, std::__1::default_delete<GameCore::GameSummary::IDataProvider> > > >::__emplace_back_slow_path<GameCore::GameSummary::XP1PlayerDataProvider*>(GameCore::GameSummary::XP1PlayerDataProvider*&&)@plt>
    0x2dcba9a: add    rsp,0x8
    0x2dcba9e: pop    rbx
    0x2dcba9f: pop    r14
    0x2dcbaa1: ret
    */
    throw "TODO: reconstruct 0x2dcba40";
}
// XP2 pending 0x2dd1960
void GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::Register<GameCore::GameSummary::XP2PlayerDataProvider>() {
    /* XP2 assembly
    0x2dd1960: push   r14
    0x2dd1962: push   rbx
    0x2dd1963: push   rax
    0x2dd1964: call   1ea98c0 <GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::GetTypes()@plt>
    0x2dd1969: mov    r14,rax
    0x2dd196c: mov    edi,0x28
    0x2dd1971: call   1e72570 <operator new(unsigned long)@plt>
    0x2dd1976: mov    rbx,rax
    0x2dd1979: xorps  xmm0,xmm0
    0x2dd197c: movaps XMMWORD PTR [rbx+0x10],xmm0
    0x2dd1980: movaps XMMWORD PTR [rbx],xmm0
    0x2dd1983: mov    QWORD PTR [rbx+0x20],0x0
    0x2dd198b: mov    rdi,rbx
    0x2dd198e: call   1f9c6f0 <GameCore::GameSummary::XP2PlayerDataProvider::XP2PlayerDataProvider()@plt>
    0x2dd1993: mov    QWORD PTR [rsp],rbx
    0x2dd1997: mov    rax,QWORD PTR [r14+0x8]
    0x2dd199b: cmp    rax,QWORD PTR [r14+0x10]
    0x2dd199f: jae    2dd19af
    0x2dd19a1: mov    rcx,QWORD PTR [rsp]
    0x2dd19a5: mov    QWORD PTR [rax],rcx
    0x2dd19a8: add    QWORD PTR [r14+0x8],0x8
    0x2dd19ad: jmp    2dd19ba
    0x2dd19af: mov    rsi,rsp
    0x2dd19b2: mov    rdi,r14
    0x2dd19b5: call   1e052c0 <void std::__1::vector<std::__1::unique_ptr<GameCore::GameSummary::IDataProvider, std::__1::default_delete<GameCore::GameSummary::IDataProvider> >, std::__1::allocator<std::__1::unique_ptr<GameCore::GameSummary::IDataProvider, std::__1::default_delete<GameCore::GameSummary::IDataProvider> > > >::__emplace_back_slow_path<GameCore::GameSummary::XP2PlayerDataProvider*>(GameCore::GameSummary::XP2PlayerDataProvider*&&)@plt>
    0x2dd19ba: add    rsp,0x8
    0x2dd19be: pop    rbx
    0x2dd19bf: pop    r14
    0x2dd19c1: ret
    */
    throw "TODO: reconstruct 0x2dd1960";
}
// XP2 pending 0x2645980
GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::Types & GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::GetTypes() {
    /* XP2 assembly
    0x2645980: push   rax
    0x2645981: mov    rax,QWORD PTR [rip+0x14c3150]        # 3b08ad8 <guard variable for GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::GetTypes()::ms_types-0xf8b58>
    0x2645988: mov    al,BYTE PTR [rax]
    0x264598a: test   al,al
    0x264598c: je     2645997
    0x264598e: mov    rax,QWORD PTR [rip+0x14cc223]        # 3b11bb8 <GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::GetTypes()::ms_types-0xefa60>
    0x2645995: pop    rcx
    0x2645996: ret
    0x2645997: mov    rdi,QWORD PTR [rip+0x14c313a]        # 3b08ad8 <guard variable for GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::GetTypes()::ms_types-0xf8b58>
    0x264599e: call   1e7ece0 <__cxa_guard_acquire@plt>
    0x26459a3: test   eax,eax
    0x26459a5: je     264598e
    0x26459a7: xorps  xmm0,xmm0
    0x26459aa: mov    rsi,QWORD PTR [rip+0x14cc207]        # 3b11bb8 <GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::GetTypes()::ms_types-0xefa60>
    0x26459b1: movups XMMWORD PTR [rsi],xmm0
    0x26459b4: mov    QWORD PTR [rsi+0x10],0x0
    0x26459bc: mov    rdi,QWORD PTR [rip+0x14dbfdd]        # 3b219a0 <std::__1::__vector_base<std::__1::unique_ptr<GameCore::GameSummary::IDataProvider, std::__1::default_delete<GameCore::GameSummary::IDataProvider> >, std::__1::allocator<std::__1::unique_ptr<GameCore::GameSummary::IDataProvider, std::__1::default_delete<GameCore::GameSummary::IDataProvider> > > >::~__vector_base()+0x14dbfa0>
    0x26459c3: lea    rdx,[rip+0x15b98f6]        # 3bff2c0 <__dso_handle>
    0x26459ca: call   1f47140 <__cxa_atexit@plt>
    0x26459cf: mov    rdi,QWORD PTR [rip+0x14c3102]        # 3b08ad8 <guard variable for GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::GetTypes()::ms_types-0xf8b58>
    0x26459d6: call   1fb1160 <__cxa_guard_release@plt>
    0x26459db: jmp    264598e
    */
    throw "TODO: reconstruct 0x2645980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::GameSummary::TurnDataProvider
// XP2 pending 0x2645870
GameCore::GameSummary::TurnDataProvider::~TurnDataProvider() {
    /* XP2 assembly
    0x2645870: push   rbx
    0x2645871: mov    rbx,rdi
    0x2645874: mov    rax,QWORD PTR [rip+0x14cdb0d]        # 3b13388 <vtable for GameCore::GameSummary::TurnDataProvider+0x1c980>
    0x264587b: add    rax,0x10
    0x264587f: mov    QWORD PTR [rbx],rax
    0x2645882: lea    rdi,[rbx+0x10]
    0x2645886: call   1f986f0 <std::__1::__vector_base<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::~__vector_base()@plt>
    0x264588b: mov    rdi,rbx
    0x264588e: pop    rbx
    0x264588f: jmp    1ea4d80 <GameCore::GameSummary::IDataProvider::~IDataProvider()@plt>
    */
    throw "TODO: reconstruct 0x2645870";
}
// XP2 pending 0x2d348e0
GameCore::GameSummary::TurnDataProvider::~TurnDataProvider() {
    /* XP2 assembly
    0x2d348e0: push   rbx
    0x2d348e1: mov    rbx,rdi
    0x2d348e4: call   1ed04c0 <GameCore::GameSummary::TurnDataProvider::~TurnDataProvider()@plt>
    0x2d348e9: mov    rdi,rbx
    0x2d348ec: pop    rbx
    0x2d348ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d348e0";
}
// XP2 pending 0x2645cc0
GameCore::GameSummary::TurnDataProvider::TurnDataProvider() {
    /* XP2 assembly
    0x2645cc0: push   rbx
    0x2645cc1: mov    rbx,rdi
    0x2645cc4: call   1e81370 <GameCore::GameSummary::IDataProvider::IDataProvider()@plt>
    0x2645cc9: mov    rax,QWORD PTR [rip+0x14cd6b8]        # 3b13388 <vtable for GameCore::GameSummary::TurnDataProvider+0x1c980>
    0x2645cd0: add    rax,0x10
    0x2645cd4: mov    QWORD PTR [rbx],rax
    0x2645cd7: xorps  xmm0,xmm0
    0x2645cda: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2645cde: mov    QWORD PTR [rbx+0x20],0x0
    0x2645ce6: pop    rbx
    0x2645ce7: ret
    */
    throw "TODO: reconstruct 0x2645cc0";
}
// XP2 pending 0x26458c0
bool GameCore::GameSummary::TurnDataProvider::CanInitialize() const {
    /* XP2 assembly
    0x26458c0: mov    al,0x1
    0x26458c2: ret
    */
    throw "TODO: reconstruct 0x26458c0";
}
// XP2 pending 0x2d343f0
bool GameCore::GameSummary::TurnDataProvider::Initialize(GameCore::GameSummary::Instance * instance) {
    /* XP2 assembly
    0x2d343f0: push   r15
    0x2d343f2: push   r14
    0x2d343f4: push   rbx
    0x2d343f5: sub    rsp,0x40
    0x2d343f9: mov    rbx,rsi
    0x2d343fc: mov    r15,rdi
    0x2d343ff: mov    rax,QWORD PTR [r15]
    0x2d34402: call   QWORD PTR [rax+0x28]
    0x2d34405: test   al,al
    0x2d34407: je     2d34479
    0x2d34409: mov    QWORD PTR [r15+0x8],rbx
    0x2d3440d: test   rbx,rbx
    0x2d34410: je     2d34479
    0x2d34412: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2d34417: mov    r14,rax
    0x2d3441a: test   r14,r14
    0x2d3441d: je     2d34479
    0x2d3441f: mov    rax,QWORD PTR [r15]
    0x2d34422: mov    rdi,r15
    0x2d34425: mov    rsi,r14
    0x2d34428: call   QWORD PTR [rax+0x30]
    0x2d3442b: test   al,al
    0x2d3442d: je     2d34479
    0x2d3442f: mov    rdi,r14
    0x2d34432: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2d34437: lea    rbx,[rax+0x708]
    0x2d3443e: lea    r14,[rsp+0x10]
    0x2d34443: mov    rdi,r14
    0x2d34446: mov    rsi,r15
    0x2d34449: call   2d344e0 <std::__1::function<void (unsigned int)>::function<GameCore::GameSummary::TurnDataProvider::Initialize(GameCore::GameSummary::Instance*)::$_0, void>(GameCore::GameSummary::TurnDataProvider::Initialize(GameCore::GameSummary::Instance*)::$_0)>
    0x2d3444e: mov    rdi,rsp
    0x2d34451: mov    rsi,rbx
    0x2d34454: mov    rdx,r14
    0x2d34457: call   1f23f40 <GameCore::Message::SignalBase::ProtoSignal<void (unsigned int), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (unsigned int)>)@plt>
    0x2d3445c: mov    rsi,rsp
    0x2d3445f: mov    rdi,r15
    0x2d34462: call   1fb6e30 <GameCore::GameSummary::TurnDataProvider::Track(GameCore::Message::Handle&&)@plt>
    0x2d34467: mov    rdi,rsp
    0x2d3446a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2d3446f: lea    rdi,[rsp+0x10]
    0x2d34474: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x2d34479: xor    eax,eax
    0x2d3447b: add    rsp,0x40
    0x2d3447f: pop    rbx
    0x2d34480: pop    r14
    0x2d34482: pop    r15
    0x2d34484: ret
    0x2d34485: mov    rbx,rax
    0x2d34488: mov    rdi,rsp
    0x2d3448b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2d34490: jmp    2d34495
    0x2d34492: mov    rbx,rax
    0x2d34495: lea    rdi,[rsp+0x10]
    0x2d3449a: call   1e8c9a0 <std::__1::function<void (unsigned int)>::~function()@plt>
    0x2d3449f: mov    rdi,rbx
    0x2d344a2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d343f0";
}
// XP2 pending 0x2d34500
void GameCore::GameSummary::TurnDataProvider::Shutdown() {
    /* XP2 assembly
    0x2d34500: push   r15
    0x2d34502: push   r14
    0x2d34504: push   r12
    0x2d34506: push   rbx
    0x2d34507: push   rax
    0x2d34508: mov    r14,rdi
    0x2d3450b: mov    rbx,QWORD PTR [r14+0x10]
    0x2d3450f: mov    r15,QWORD PTR [r14+0x18]
    0x2d34513: cmp    rbx,r15
    0x2d34516: je     2d34531
    0x2d34518: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d34520: mov    rdi,rbx
    0x2d34523: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2d34528: add    rbx,0x10
    0x2d3452c: cmp    r15,rbx
    0x2d3452f: jne    2d34520
    0x2d34531: mov    r15,QWORD PTR [r14+0x10]
    0x2d34535: mov    rbx,QWORD PTR [r14+0x18]
    0x2d34539: cmp    rbx,r15
    0x2d3453c: je     2d34562
    0x2d3453e: mov    r12,r15
    0x2d34541: sub    r12,rbx
    0x2d34544: add    rbx,0xfffffffffffffff0
    0x2d34548: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d34550: mov    rdi,rbx
    0x2d34553: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2d34558: add    rbx,0xfffffffffffffff0
    0x2d3455c: add    r12,0x10
    0x2d34560: jne    2d34550
    0x2d34562: mov    QWORD PTR [r14+0x18],r15
    0x2d34566: mov    QWORD PTR [r14+0x8],0x0
    0x2d3456e: add    rsp,0x8
    0x2d34572: pop    rbx
    0x2d34573: pop    r12
    0x2d34575: pop    r14
    0x2d34577: pop    r15
    0x2d34579: ret
    */
    throw "TODO: reconstruct 0x2d34500";
}
// XP2 pending 0x2d34900
void GameCore::GameSummary::TurnDataProvider::ProvideData() {
    /* XP2 assembly
    0x2d34900: ret
    */
    throw "TODO: reconstruct 0x2d34900";
}
// XP2 pending 0x2d34910
bool GameCore::GameSummary::TurnDataProvider::Initialize(GameCore::Game::Instance & game) {
    /* XP2 assembly
    0x2d34910: mov    al,0x1
    0x2d34912: ret
    */
    throw "TODO: reconstruct 0x2d34910";
}
// XP2 pending 0x26458d0
bool GameCore::GameSummary::TurnDataProvider::IncludeMajors() const {
    /* XP2 assembly
    0x26458d0: mov    al,0x1
    0x26458d2: ret
    */
    throw "TODO: reconstruct 0x26458d0";
}
// XP2 pending 0x26458e0
bool GameCore::GameSummary::TurnDataProvider::IncludeMinors() const {
    /* XP2 assembly
    0x26458e0: xor    eax,eax
    0x26458e2: ret
    */
    throw "TODO: reconstruct 0x26458e0";
}
// XP2 pending 0x26458f0
bool GameCore::GameSummary::TurnDataProvider::IncludeTrivial() const {
    /* XP2 assembly
    0x26458f0: xor    eax,eax
    0x26458f2: ret
    */
    throw "TODO: reconstruct 0x26458f0";
}
// XP2 pending 0x2d34920
void GameCore::GameSummary::TurnDataProvider::CollectGameTurnData(GameCore::Game::Instance & game, int iTurn) {
    /* XP2 assembly
    0x2d34920: ret
    */
    throw "TODO: reconstruct 0x2d34920";
}
// XP2 pending 0x2d34930
void GameCore::GameSummary::TurnDataProvider::CollectPlayerTurnData(GameCore::Player::Instance & player, int iTurn) {
    /* XP2 assembly
    0x2d34930: ret
    */
    throw "TODO: reconstruct 0x2d34930";
}
// XP2 pending 0x2d34580
bool GameCore::GameSummary::TurnDataProvider::IsValidPlayer(const GameCore::Player::Instance & player) const {
    /* XP2 assembly
    0x2d34580: push   rbp
    0x2d34581: push   r15
    0x2d34583: push   r14
    0x2d34585: push   r12
    0x2d34587: push   rbx
    0x2d34588: mov    rbp,rsi
    0x2d3458b: mov    rbx,rdi
    0x2d3458e: mov    rax,QWORD PTR [rbx]
    0x2d34591: call   QWORD PTR [rax+0x38]
    0x2d34594: mov    r12d,eax
    0x2d34597: mov    rax,QWORD PTR [rbx]
    0x2d3459a: mov    rdi,rbx
    0x2d3459d: call   QWORD PTR [rax+0x40]
    0x2d345a0: mov    r14d,eax
    0x2d345a3: mov    rax,QWORD PTR [rbx]
    0x2d345a6: mov    rdi,rbx
    0x2d345a9: call   QWORD PTR [rax+0x48]
    0x2d345ac: mov    r15d,eax
    0x2d345af: mov    rdi,rbp
    0x2d345b2: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2d345b7: mov    ebx,eax
    0x2d345b9: mov    rdi,rbp
    0x2d345bc: call   1f68370 <GameCore::Player::Instance::IsMinor() const@plt>
    0x2d345c1: test   r12b,bl
    0x2d345c4: jne    2d345db
    0x2d345c6: and    r14b,al
    0x2d345c9: jne    2d345db
    0x2d345cb: xor    r15b,0x1
    0x2d345cf: or     bl,r15b
    0x2d345d2: or     bl,al
    0x2d345d4: xor    bl,0x1
    0x2d345d7: mov    eax,ebx
    0x2d345d9: jmp    2d345dd
    0x2d345db: mov    al,0x1
    0x2d345dd: pop    rbx
    0x2d345de: pop    r12
    0x2d345e0: pop    r14
    0x2d345e2: pop    r15
    0x2d345e4: pop    rbp
    0x2d345e5: ret
    */
    throw "TODO: reconstruct 0x2d34580";
}
// XP2 pending 0x2d345f0
bool GameCore::GameSummary::TurnDataProvider::IsValidPlayer(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2d345f0: push   rbp
    0x2d345f1: push   rbx
    0x2d345f2: push   rax
    0x2d345f3: mov    ebp,esi
    0x2d345f5: mov    rbx,rdi
    0x2d345f8: cmp    ebp,0xffffffff
    0x2d345fb: je     2d3462f
    0x2d345fd: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2d34602: test   rax,rax
    0x2d34605: je     2d3462f
    0x2d34607: mov    rdi,rax
    0x2d3460a: call   1f0a5d0 <GameCore::Game::Instance::GetPlayerManager()@plt>
    0x2d3460f: mov    rdi,rax
    0x2d34612: mov    esi,ebp
    0x2d34614: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2d34619: test   rax,rax
    0x2d3461c: je     2d3462f
    0x2d3461e: mov    rdi,rbx
    0x2d34621: mov    rsi,rax
    0x2d34624: add    rsp,0x8
    0x2d34628: pop    rbx
    0x2d34629: pop    rbp
    0x2d3462a: jmp    1e79c00 <GameCore::GameSummary::TurnDataProvider::IsValidPlayer(GameCore::Player::Instance const&) const@plt>
    0x2d3462f: xor    eax,eax
    0x2d34631: add    rsp,0x8
    0x2d34635: pop    rbx
    0x2d34636: pop    rbp
    0x2d34637: ret
    */
    throw "TODO: reconstruct 0x2d345f0";
}
// XP2 pending 0x2d34640
int GameCore::GameSummary::TurnDataProvider::GetCurrentGameTurn() const {
    /* XP2 assembly
    0x2d34640: push   rax
    0x2d34641: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2d34646: test   rax,rax
    0x2d34649: je     2d34654
    0x2d3464b: mov    rdi,rax
    0x2d3464e: pop    rax
    0x2d3464f: jmp    1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2d34654: mov    eax,0xffffffff
    0x2d34659: pop    rcx
    0x2d3465a: ret
    */
    throw "TODO: reconstruct 0x2d34640";
}
// XP2 pending 0x2d344b0
void GameCore::GameSummary::TurnDataProvider::Track(GameCore::Message::Handle && handle) {
    /* XP2 assembly
    0x2d344b0: push   rbx
    0x2d344b1: mov    rbx,rdi
    0x2d344b4: mov    rdi,QWORD PTR [rbx+0x18]
    0x2d344b8: cmp    rdi,QWORD PTR [rbx+0x20]
    0x2d344bc: jae    2d344ca
    0x2d344be: call   1f90bf0 <GameCore::Message::Handle::Handle(GameCore::Message::Handle&&)@plt>
    0x2d344c3: add    QWORD PTR [rbx+0x18],0x10
    0x2d344c8: pop    rbx
    0x2d344c9: ret
    0x2d344ca: add    rbx,0x10
    0x2d344ce: mov    rdi,rbx
    0x2d344d1: pop    rbx
    0x2d344d2: jmp    1ee4a30 <void std::__1::vector<GameCore::Message::Handle, std::__1::allocator<GameCore::Message::Handle> >::__push_back_slow_path<GameCore::Message::Handle>(GameCore::Message::Handle&&)@plt>
    */
    throw "TODO: reconstruct 0x2d344b0";
}
// XP2 pending 0x2d34660
GameCore::GameSummary::Instance & GameCore::GameSummary::TurnDataProvider::GetGameSummary() {
    /* XP2 assembly
    0x2d34660: mov    rax,QWORD PTR [rdi+0x8]
    0x2d34664: ret
    */
    throw "TODO: reconstruct 0x2d34660";
}
// XP2 pending 0x2d34670
void GameCore::GameSummary::TurnDataProvider::OnGameTurnStarted(uint iTurn) {
    /* XP2 assembly
    0x2d34670: push   rbp
    0x2d34671: push   r15
    0x2d34673: push   r14
    0x2d34675: push   r13
    0x2d34677: push   r12
    0x2d34679: push   rbx
    0x2d3467a: push   rax
    0x2d3467b: mov    DWORD PTR [rsp+0x4],esi
    0x2d3467f: mov    rbx,rdi
    0x2d34682: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2d34687: mov    rbp,rax
    0x2d3468a: test   rbp,rbp
    0x2d3468d: je     2d34769
    0x2d34693: mov    rax,QWORD PTR [rbx]
    0x2d34696: mov    rdi,rbx
    0x2d34699: mov    rsi,rbp
    0x2d3469c: mov    edx,DWORD PTR [rsp+0x4]
    0x2d346a0: call   QWORD PTR [rax+0x50]
    0x2d346a3: mov    rdi,rbp
    0x2d346a6: call   1f0a5d0 <GameCore::Game::Instance::GetPlayerManager()@plt>
    0x2d346ab: mov    rdi,rax
    0x2d346ae: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x2d346b3: mov    r15,rax
    0x2d346b6: mov    rax,QWORD PTR [rbx]
    0x2d346b9: mov    rdi,rbx
    0x2d346bc: call   QWORD PTR [rax+0x38]
    0x2d346bf: mov    BYTE PTR [rsp+0x3],al
    0x2d346c3: mov    rax,QWORD PTR [rbx]
    0x2d346c6: mov    rdi,rbx
    0x2d346c9: call   QWORD PTR [rax+0x40]
    0x2d346cc: mov    BYTE PTR [rsp+0x2],al
    0x2d346d0: mov    rax,QWORD PTR [rbx]
    0x2d346d3: mov    rdi,rbx
    0x2d346d6: call   QWORD PTR [rax+0x48]
    0x2d346d9: mov    r12d,eax
    0x2d346dc: mov    rdi,r15
    0x2d346df: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2d346e4: mov    rbp,rax
    0x2d346e7: mov    rdi,r15
    0x2d346ea: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2d346ef: mov    r13,rax
    0x2d346f2: cmp    rbp,r13
    0x2d346f5: je     2d34769
    0x2d346f7: xor    r12b,0x1
    0x2d346fb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d34700: mov    rdi,QWORD PTR [rbp+0x0]
    0x2d34704: test   rdi,rdi
    0x2d34707: je     2d34760
    0x2d34709: call   1fb6350 <GameCore::Player::Instance::IsAlive() const@plt>
    0x2d3470e: test   al,al
    0x2d34710: je     2d34760
    0x2d34712: mov    rdi,QWORD PTR [rbp+0x0]
    0x2d34716: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2d3471b: mov    r14d,eax
    0x2d3471e: mov    r15d,r14d
    0x2d34721: or     r15b,r12b
    0x2d34724: mov    rdi,QWORD PTR [rbp+0x0]
    0x2d34728: call   1f68370 <GameCore::Player::Instance::IsMinor() const@plt>
    0x2d3472d: or     r15b,al
    0x2d34730: cmp    r15b,0x1
    0x2d34734: jne    2d34743
    0x2d34736: and    r14b,BYTE PTR [rsp+0x3]
    0x2d3473b: jne    2d34743
    0x2d3473d: and    al,BYTE PTR [rsp+0x2]
    0x2d34741: je     2d34760
    0x2d34743: mov    rax,QWORD PTR [rbx]
    0x2d34746: mov    rsi,QWORD PTR [rbp+0x0]
    0x2d3474a: mov    rdi,rbx
    0x2d3474d: mov    edx,DWORD PTR [rsp+0x4]
    0x2d34751: call   QWORD PTR [rax+0x58]
    0x2d34754: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d34760: add    rbp,0x8
    0x2d34764: cmp    r13,rbp
    0x2d34767: jne    2d34700
    0x2d34769: add    rsp,0x8
    0x2d3476d: pop    rbx
    0x2d3476e: pop    r12
    0x2d34770: pop    r13
    0x2d34772: pop    r14
    0x2d34774: pop    r15
    0x2d34776: pop    rbp
    0x2d34777: ret
    */
    throw "TODO: reconstruct 0x2d34670";
}
#endif // XP2 scaffold
