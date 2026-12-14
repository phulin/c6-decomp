#include "xp2/GameCore/Cache/Map/EventStream/PlotPropertiesEntry.hpp"

namespace xp2::GameCore::Cache::Map::EventStream {

// XP2 pending 0x27bbd40
PlotPropertiesEntry::PlotPropertiesEntry() {
    /* XP2 assembly
    0x27bbd40: mov    QWORD PTR [rdi+0x10],0x0
    0x27bbd48: ret
    */
    xp2::unimplemented(0x27bbd40);
}

// XP2 pending 0x27bbd50
PlotPropertiesEntry::PlotPropertiesEntry(const GameCore::Cache::Map::EventStream::PlotPropertiesEntry & rhs) {
    /* XP2 assembly
    0x27bbd50: mov    eax,DWORD PTR [rsi]
    0x27bbd52: mov    DWORD PTR [rdi],eax
    0x27bbd54: mov    eax,DWORD PTR [rsi+0x4]
    0x27bbd57: mov    DWORD PTR [rdi+0x4],eax
    0x27bbd5a: mov    eax,DWORD PTR [rsi+0x8]
    0x27bbd5d: mov    DWORD PTR [rdi+0x8],eax
    0x27bbd60: mov    QWORD PTR [rdi+0x10],0x0
    0x27bbd68: ret
    */
    xp2::unimplemented(0x27bbd50);
}

// XP2 pending 0x27bbd70
PlotPropertiesEntry::PlotPropertiesEntry(GameCore::Cache::Map::EventStream::PlotPropertiesEntry && rhs) {
    /* XP2 assembly
    0x27bbd70: mov    eax,DWORD PTR [rsi]
    0x27bbd72: mov    DWORD PTR [rdi],eax
    0x27bbd74: mov    eax,DWORD PTR [rsi+0x4]
    0x27bbd77: mov    DWORD PTR [rdi+0x4],eax
    0x27bbd7a: mov    eax,DWORD PTR [rsi+0x8]
    0x27bbd7d: mov    DWORD PTR [rdi+0x8],eax
    0x27bbd80: mov    rax,QWORD PTR [rsi+0x10]
    0x27bbd84: mov    QWORD PTR [rdi+0x10],rax
    0x27bbd88: mov    QWORD PTR [rsi+0x10],0x0
    0x27bbd90: ret
    */
    xp2::unimplemented(0x27bbd70);
}

// XP2 pending 0x27bbda0
PlotPropertiesEntry::~PlotPropertiesEntry() {
    /* XP2 assembly
    0x27bbda0: jmp    1e29570 <GameCore::Cache::Map::EventStream::PlotPropertiesEntry::Clear()@plt>
    */
    xp2::unimplemented(0x27bbda0);
}

// XP2 pending 0x27bbdb0
void PlotPropertiesEntry::Clear() {
    /* XP2 assembly
    0x27bbdb0: push   rbx
    0x27bbdb1: mov    rbx,rdi
    0x27bbdb4: mov    rdi,QWORD PTR [rbx+0x10]
    0x27bbdb8: test   rdi,rdi
    0x27bbdbb: je     27bbdc3
    0x27bbdbd: mov    rax,QWORD PTR [rdi]
    0x27bbdc0: call   QWORD PTR [rax+0x8]
    0x27bbdc3: mov    QWORD PTR [rbx+0x10],0x0
    0x27bbdcb: pop    rbx
    0x27bbdcc: ret
    */
    xp2::unimplemented(0x27bbdb0);
}

} // namespace xp2::GameCore::Cache::Map::EventStream
