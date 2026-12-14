#include "xp2/GameCore/Unit/Commands/Command.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x20216d0
Command::~Command() {
    /* XP2 assembly
    0x20216d0: add    rdi,0x8
    0x20216d4: jmp    1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    */
    xp2::unimplemented(0x20216d0);
}

// XP2 pending 0x2140350
Command::Command(GameCore::Unit::Commands::Command &&) {
    /* XP2 assembly
    0x2140350: mov    eax,DWORD PTR [rsi]
    0x2140352: mov    DWORD PTR [rdi],eax
    0x2140354: mov    rax,QWORD PTR [rsi+0x8]
    0x2140358: mov    QWORD PTR [rdi+0x8],rax
    0x214035c: mov    rax,QWORD PTR [rsi+0x10]
    0x2140360: mov    QWORD PTR [rdi+0x10],rax
    0x2140364: xorps  xmm0,xmm0
    0x2140367: movups XMMWORD PTR [rsi+0x8],xmm0
    0x214036b: mov    eax,DWORD PTR [rsi+0x18]
    0x214036e: mov    DWORD PTR [rdi+0x18],eax
    0x2140371: ret
    */
    xp2::unimplemented(0x2140350);
}

// XP2 pending 0x21403f0
Command::Command(const GameCore::Unit::Commands::Command &) {
    /* XP2 assembly
    0x21403f0: mov    eax,DWORD PTR [rsi]
    0x21403f2: mov    DWORD PTR [rdi],eax
    0x21403f4: mov    rax,QWORD PTR [rsi+0x8]
    0x21403f8: mov    QWORD PTR [rdi+0x8],rax
    0x21403fc: mov    rax,QWORD PTR [rsi+0x10]
    0x2140400: mov    QWORD PTR [rdi+0x10],rax
    0x2140404: test   rax,rax
    0x2140407: je     2140412
    0x2140409: lock add QWORD PTR [rax+0x8],0x1
    0x2140412: mov    eax,DWORD PTR [rsi+0x18]
    0x2140415: mov    DWORD PTR [rdi+0x18],eax
    0x2140418: ret
    */
    xp2::unimplemented(0x21403f0);
}

} // namespace xp2::GameCore::Unit::Commands
