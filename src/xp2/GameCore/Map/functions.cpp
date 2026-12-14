#include "xp2/GameCore/Map/functions.hpp"

namespace xp2::GameCore::Map {

// XP2 pending 0x2a474d0
const GameCore::Map::Instance & GetInstance() {
    /* XP2 assembly
    0x2a474d0: push   rax
    0x2a474d1: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2a474d6: pop    rcx
    0x2a474d7: ret
    */
    xp2::unimplemented(0x2a474d0);
}

// XP2 pending 0x2a474f0
const GameCore::Map::IInstance & GetInstance(const GameCore::Interfaces::ICore * pkParent) {
    /* XP2 assembly
    0x2a474f0: push   rax
    0x2a474f1: mov    rax,QWORD PTR [rdi]
    0x2a474f4: xor    esi,esi
    0x2a474f6: call   QWORD PTR [rax+0x18]
    0x2a474f9: test   al,al
    0x2a474fb: je     2a47504
    0x2a474fd: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2a47502: pop    rcx
    0x2a47503: ret
    0x2a47504: call   1e24740 <GameCore::Cache::Map::GetInstance()@plt>
    0x2a47509: pop    rcx
    0x2a4750a: ret
    */
    xp2::unimplemented(0x2a474f0);
}

// XP2 pending 0x2a47510
const GameCore::Map::IInstance & Get(const GameCore::Interfaces::ICore * pkParent) {
    /* XP2 assembly
    0x2a47510: push   rax
    0x2a47511: mov    rax,QWORD PTR [rdi]
    0x2a47514: xor    esi,esi
    0x2a47516: call   QWORD PTR [rax+0x18]
    0x2a47519: test   al,al
    0x2a4751b: je     2a47524
    0x2a4751d: call   1e99ca0 <GameCore::Map::Get()@plt>
    0x2a47522: pop    rcx
    0x2a47523: ret
    0x2a47524: call   1e24740 <GameCore::Cache::Map::GetInstance()@plt>
    0x2a47529: pop    rcx
    0x2a4752a: ret
    */
    xp2::unimplemented(0x2a47510);
}

// XP2 pending 0x2a47530
const GameCore::Map::IInstance & GetInstance(const GameCore::Interfaces::ICore & kParent) {
    /* XP2 assembly
    0x2a47530: push   rax
    0x2a47531: mov    rax,QWORD PTR [rdi]
    0x2a47534: xor    esi,esi
    0x2a47536: call   QWORD PTR [rax+0x18]
    0x2a47539: test   al,al
    0x2a4753b: je     2a47544
    0x2a4753d: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2a47542: pop    rcx
    0x2a47543: ret
    0x2a47544: call   1e24740 <GameCore::Cache::Map::GetInstance()@plt>
    0x2a47549: pop    rcx
    0x2a4754a: ret
    */
    xp2::unimplemented(0x2a47530);
}

// XP2 pending 0x2a47550
const GameCore::Map::IInstance & Get(const GameCore::Interfaces::ICore & kParent) {
    /* XP2 assembly
    0x2a47550: push   rax
    0x2a47551: mov    rax,QWORD PTR [rdi]
    0x2a47554: xor    esi,esi
    0x2a47556: call   QWORD PTR [rax+0x18]
    0x2a47559: test   al,al
    0x2a4755b: je     2a47564
    0x2a4755d: call   1e99ca0 <GameCore::Map::Get()@plt>
    0x2a47562: pop    rcx
    0x2a47563: ret
    0x2a47564: call   1e24740 <GameCore::Cache::Map::GetInstance()@plt>
    0x2a47569: pop    rcx
    0x2a4756a: ret
    */
    xp2::unimplemented(0x2a47550);
}

// XP2 pending 0x2a4f700
void UninitializeUtilities() {
    /* XP2 assembly
    0x2a4f700: ret
    */
    xp2::unimplemented(0x2a4f700);
}

} // namespace xp2::GameCore::Map
