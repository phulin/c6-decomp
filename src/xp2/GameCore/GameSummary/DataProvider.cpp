#include "xp2/GameCore/GameSummary/DataProvider.hpp"

namespace xp2::GameCore::GameSummary {

// XP2 pending 0x2d342e0
bool DataProvider::Initialize(GameCore::GameSummary::Instance * instance) {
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
    xp2::unimplemented(0x2d342e0);
}

// XP2 pending 0x2d34330
void DataProvider::Shutdown() {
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
    xp2::unimplemented(0x2d34330);
}

// XP2 pending 0x2d343b0
GameCore::GameSummary::Instance & DataProvider::GetGameSummary() {
    /* XP2 assembly
    0x2d343b0: mov    rax,QWORD PTR [rdi+0x8]
    0x2d343b4: ret
    */
    xp2::unimplemented(0x2d343b0);
}

// XP2 pending 0x2d343c0
void DataProvider::Track(GameCore::Message::Handle && handle) {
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
    xp2::unimplemented(0x2d343c0);
}

// XP2 pending 0x2d34860
// XP2 pending 0x2d34890
DataProvider::~DataProvider() {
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
    /* XP2 assembly
    0x2d34890: push   rbx
    0x2d34891: mov    rbx,rdi
    0x2d34894: call   1f4e680 <GameCore::GameSummary::DataProvider::~DataProvider()@plt>
    0x2d34899: mov    rdi,rbx
    0x2d3489c: pop    rbx
    0x2d3489d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d34860);
}

// XP2 pending 0x2d348b0
void DataProvider::ProvideData() {
    /* XP2 assembly
    0x2d348b0: ret
    */
    xp2::unimplemented(0x2d348b0);
}

// XP2 pending 0x2d348c0
bool DataProvider::CanInitialize() const {
    /* XP2 assembly
    0x2d348c0: mov    al,0x1
    0x2d348c2: ret
    */
    xp2::unimplemented(0x2d348c0);
}

// XP2 pending 0x2d348d0
bool DataProvider::Initialize(GameCore::Game::Instance & game) {
    /* XP2 assembly
    0x2d348d0: mov    al,0x1
    0x2d348d2: ret
    */
    xp2::unimplemented(0x2d348d0);
}

} // namespace xp2::GameCore::GameSummary
