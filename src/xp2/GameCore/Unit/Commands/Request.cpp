#include "xp2/GameCore/Unit/Commands/Request.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2140310
Request::Request(GameCore::Unit::Commands::Request &&) {
    /* XP2 assembly
    0x2140310: push   r14
    0x2140312: push   rbx
    0x2140313: push   rax
    0x2140314: mov    rbx,rsi
    0x2140317: mov    r14,rdi
    0x214031a: call   1e36400 <GameCore::Unit::Commands::Command::Command(GameCore::Unit::Commands::Command&&)@plt>
    0x214031f: mov    al,BYTE PTR [rbx+0x1c]
    0x2140322: mov    BYTE PTR [r14+0x1c],al
    0x2140326: add    rsp,0x8
    0x214032a: pop    rbx
    0x214032b: pop    r14
    0x214032d: ret
    */
    xp2::unimplemented(0x2140310);
}

// XP2 pending 0x21403b0
Request::Request(const GameCore::Unit::Commands::Request &) {
    /* XP2 assembly
    0x21403b0: push   r14
    0x21403b2: push   rbx
    0x21403b3: push   rax
    0x21403b4: mov    rbx,rsi
    0x21403b7: mov    r14,rdi
    0x21403ba: call   1f22510 <GameCore::Unit::Commands::Command::Command(GameCore::Unit::Commands::Command const&)@plt>
    0x21403bf: mov    al,BYTE PTR [rbx+0x1c]
    0x21403c2: mov    BYTE PTR [r14+0x1c],al
    0x21403c6: add    rsp,0x8
    0x21403ca: pop    rbx
    0x21403cb: pop    r14
    0x21403cd: ret
    */
    xp2::unimplemented(0x21403b0);
}

} // namespace xp2::GameCore::Unit::Commands
