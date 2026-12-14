#include "xp2/GameCore/Cache/Entry.hpp"

namespace xp2::GameCore::Cache {

// XP2 pending 0x27245d0
Entry::Entry(xp2::Type<"GameCore::Cache::Dispatcher::SendEventHandler"> kSendHandler, xp2::Type<"GameCore::Cache::Dispatcher::CacheEventHandler"> kCacheHandler) {
    /* XP2 assembly
    0x27245d0: push   r14
    0x27245d2: push   rbx
    0x27245d3: push   rax
    0x27245d4: mov    r14,rdx
    0x27245d7: mov    rbx,rdi
    0x27245da: call   1e823e0 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void> const&)@plt>
    0x27245df: add    rbx,0x18
    0x27245e3: mov    rdi,rbx
    0x27245e6: mov    rsi,r14
    0x27245e9: add    rsp,0x8
    0x27245ed: pop    rbx
    0x27245ee: pop    r14
    0x27245f0: jmp    1f9ae60 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void> const&)@plt>
    */
    xp2::unimplemented(0x27245d0);
}

// XP2 pending 0x2725350
Entry::Entry(GameCore::Cache::Entry &&) {
    /* XP2 assembly
    0x2725350: push   r14
    0x2725352: push   rbx
    0x2725353: push   rax
    0x2725354: mov    r14,rsi
    0x2725357: mov    rbx,rdi
    0x272535a: call   1e823e0 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void> const&)@plt>
    0x272535f: add    rbx,0x18
    0x2725363: add    r14,0x18
    0x2725367: mov    rdi,rbx
    0x272536a: mov    rsi,r14
    0x272536d: add    rsp,0x8
    0x2725371: pop    rbx
    0x2725372: pop    r14
    0x2725374: jmp    1f9ae60 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void> const&)@plt>
    */
    xp2::unimplemented(0x2725350);
}

// XP2 pending 0x27254b0
GameCore::Cache::Entry & Entry::operator=(GameCore::Cache::Entry &&) {
    /* XP2 assembly
    0x27254b0: push   r14
    0x27254b2: push   rbx
    0x27254b3: push   rax
    0x27254b4: mov    rbx,rsi
    0x27254b7: mov    r14,rdi
    0x27254ba: call   1f839c0 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::operator=(fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void> const&)@plt>
    0x27254bf: lea    rdi,[r14+0x18]
    0x27254c3: add    rbx,0x18
    0x27254c7: mov    rsi,rbx
    0x27254ca: call   1e9b6d0 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::operator=(fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void> const&)@plt>
    0x27254cf: mov    rax,r14
    0x27254d2: add    rsp,0x8
    0x27254d6: pop    rbx
    0x27254d7: pop    r14
    0x27254d9: ret
    */
    xp2::unimplemented(0x27254b0);
}

// XP2 pending 0x2725970
Entry::Entry(const GameCore::Cache::Entry &) {
    /* XP2 assembly
    0x2725970: push   r14
    0x2725972: push   rbx
    0x2725973: push   rax
    0x2725974: mov    r14,rsi
    0x2725977: mov    rbx,rdi
    0x272597a: call   1e823e0 <fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>::FastDelegate3(fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void> const&)@plt>
    0x272597f: add    rbx,0x18
    0x2725983: add    r14,0x18
    0x2725987: mov    rdi,rbx
    0x272598a: mov    rsi,r14
    0x272598d: add    rsp,0x8
    0x2725991: pop    rbx
    0x2725992: pop    r14
    0x2725994: jmp    1f9ae60 <fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>::FastDelegate1(fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void> const&)@plt>
    */
    xp2::unimplemented(0x2725970);
}

} // namespace xp2::GameCore::Cache
