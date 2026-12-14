#include "xp2/GameCore/WorldBuilder/Rivers/RiverID.hpp"

namespace xp2::GameCore::WorldBuilder::Rivers {

// XP2 pending 0x2d72310
RiverID::RiverID(const GameCore::WorldBuilder::Rivers::RiverLocation & rLocation) {
    /* XP2 assembly
    0x2d72310: push   rbx
    0x2d72311: mov    rbx,rdi
    0x2d72314: mov    edi,DWORD PTR [rsi]
    0x2d72316: mov    esi,DWORD PTR [rsi+0x4]
    0x2d72319: call   1eb9160 <GameCore::WorldBuilder::Rivers::RiverID::GetIndex(int, GameCore::DirectionTypes)@plt>
    0x2d7231e: mov    rdi,rbx
    0x2d72321: mov    esi,eax
    0x2d72323: pop    rbx
    0x2d72324: jmp    1e9cc10 <GameCore::WorldBuilder::Rivers::RiverID::RiverID(int)@plt>
    */
    xp2::unimplemented(0x2d72310);
}

// XP2 pending 0x2d723a0
RiverID::RiverID() {
    /* XP2 assembly
    0x2d723a0: mov    esi,0xffffffff
    0x2d723a5: jmp    1e9cc10 <GameCore::WorldBuilder::Rivers::RiverID::RiverID(int)@plt>
    */
    xp2::unimplemented(0x2d723a0);
}

// XP2 pending 0x2d723b0
bool RiverID::Valid() const {
    /* XP2 assembly
    0x2d723b0: cmp    DWORD PTR [rdi],0xffffffff
    0x2d723b3: setne  al
    0x2d723b6: ret
    */
    xp2::unimplemented(0x2d723b0);
}

// XP2 pending 0x2d72540
RiverID::RiverID(int iPlotID, GameCore::DirectionTypes eEdge) {
    /* XP2 assembly
    0x2d72540: push   rbx
    0x2d72541: mov    rbx,rdi
    0x2d72544: mov    edi,esi
    0x2d72546: mov    esi,edx
    0x2d72548: call   1eb9160 <GameCore::WorldBuilder::Rivers::RiverID::GetIndex(int, GameCore::DirectionTypes)@plt>
    0x2d7254d: mov    rdi,rbx
    0x2d72550: mov    esi,eax
    0x2d72552: pop    rbx
    0x2d72553: jmp    1e9cc10 <GameCore::WorldBuilder::Rivers::RiverID::RiverID(int)@plt>
    */
    xp2::unimplemented(0x2d72540);
}

// XP2 pending 0x2d72580
int RiverID::GetIndex(int iPlotID, GameCore::DirectionTypes eEdge) {
    /* XP2 assembly
    0x2d72580: mov    eax,0xffffffff
    0x2d72585: cmp    edi,0xffffffff
    0x2d72588: je     2d725a6
    0x2d7258a: lea    ecx,[rdi+rdi*2]
    0x2d7258d: cmp    esi,0x1
    0x2d72590: je     2d725a4
    0x2d72592: cmp    esi,0x3
    0x2d72595: je     2d725a1
    0x2d72597: cmp    esi,0x2
    0x2d7259a: jne    2d725a6
    0x2d7259c: add    ecx,0x1
    0x2d7259f: jmp    2d725a4
    0x2d725a1: add    ecx,0x2
    0x2d725a4: mov    eax,ecx
    0x2d725a6: ret
    */
    xp2::unimplemented(0x2d72580);
}

// XP2 pending 0x2d725b0
RiverID::RiverID(int iIndex) {
    /* XP2 assembly
    0x2d725b0: mov    DWORD PTR [rdi],esi
    0x2d725b2: ret
    */
    xp2::unimplemented(0x2d725b0);
}

// XP2 pending 0x2d725c0
int RiverID::GetIndex() const {
    /* XP2 assembly
    0x2d725c0: mov    eax,DWORD PTR [rdi]
    0x2d725c2: ret
    */
    xp2::unimplemented(0x2d725c0);
}

// XP2 pending 0x2d725d0
int RiverID::GetPlotID() const {
    /* XP2 assembly
    0x2d725d0: mov    eax,DWORD PTR [rdi]
    0x2d725d2: cmp    eax,0xffffffff
    0x2d725d5: je     2d725ee
    0x2d725d7: cdqe
    0x2d725d9: imul   rax,rax,0x55555556
    0x2d725e0: mov    rcx,rax
    0x2d725e3: shr    rcx,0x3f
    0x2d725e7: shr    rax,0x20
    0x2d725eb: add    eax,ecx
    0x2d725ed: ret
    0x2d725ee: mov    eax,0xffffffff
    0x2d725f3: ret
    */
    xp2::unimplemented(0x2d725d0);
}

// XP2 pending 0x2d72600
GameCore::DirectionTypes RiverID::GetEdge() const {
    /* XP2 assembly
    0x2d72600: mov    eax,DWORD PTR [rdi]
    0x2d72602: cmp    eax,0xffffffff
    0x2d72605: je     2d7263a
    0x2d72607: movsxd rcx,eax
    0x2d7260a: imul   rcx,rcx,0x55555556
    0x2d72611: mov    rdx,rcx
    0x2d72614: shr    rdx,0x3f
    0x2d72618: shr    rcx,0x20
    0x2d7261c: add    ecx,edx
    0x2d7261e: lea    ecx,[rcx+rcx*2]
    0x2d72621: sub    eax,ecx
    0x2d72623: xor    ecx,ecx
    0x2d72625: cmp    eax,0x1
    0x2d72628: sete   cl
    0x2d7262b: add    ecx,0x1
    0x2d7262e: cmp    eax,0x2
    0x2d72631: mov    eax,0x3
    0x2d72636: cmovne eax,ecx
    0x2d72639: ret
    0x2d7263a: mov    eax,0xffffffff
    0x2d7263f: ret
    */
    xp2::unimplemented(0x2d72600);
}

} // namespace xp2::GameCore::WorldBuilder::Rivers
