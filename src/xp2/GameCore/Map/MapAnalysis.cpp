#include "xp2/GameCore/Map/MapAnalysis.hpp"

namespace xp2::GameCore::Map {

// XP2 pending 0x2cf5560
MapAnalysis::~MapAnalysis() {
    /* XP2 assembly
    0x2cf5560: push   rbx
    0x2cf5561: mov    rbx,rdi
    0x2cf5564: lea    rdi,[rbx+0xa8]
    0x2cf556b: call   1f36040 <eastl::vector<GameCore::Map::RegionCell, eastl::allocator>::~vector()@plt>
    0x2cf5570: lea    rdi,[rbx+0x88]
    0x2cf5577: call   1e27400 <eastl::vector<GameCore::Map::MapAnalysis::ChokePointChain, eastl::allocator>::~vector()@plt>
    0x2cf557c: lea    rdi,[rbx+0x68]
    0x2cf5580: call   1e5aa70 <eastl::vector<GameCore::Map::MapAnalysis::ChokePointLine, eastl::allocator>::~vector()@plt>
    0x2cf5585: lea    rdi,[rbx+0x48]
    0x2cf5589: call   1ec3d20 <eastl::vector<GameCore::PlotCoord, eastl::allocator>::~vector()@plt>
    0x2cf558e: lea    rdi,[rbx+0x28]
    0x2cf5592: call   1ee1530 <eastl::vector<GameCore::Map::MergeRegion, eastl::allocator>::~vector()@plt>
    0x2cf5597: add    rbx,0x8
    0x2cf559b: mov    rdi,rbx
    0x2cf559e: pop    rbx
    0x2cf559f: jmp    1ec3d20 <eastl::vector<GameCore::PlotCoord, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x2cf5560);
}

// XP2 pending 0x2cf7a30
void MapAnalysis::LogRegions() {
    /* XP2 assembly
    0x2cf7a30: push   rbp
    0x2cf7a31: push   r15
    0x2cf7a33: push   r14
    0x2cf7a35: push   rbx
    0x2cf7a36: push   rax
    0x2cf7a37: mov    r14,rdi
    0x2cf7a3a: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2cf7a3f: mov    rbp,QWORD PTR [rax]
    0x2cf7a42: lea    rdx,[rip+0x28bd93]        # 2f837dc <RecycledIDContainerVersion_Current+0x11c>
    0x2cf7a49: lea    r8,[rip+0x28bd4f]        # 2f8379f <RecycledIDContainerVersion_Current+0xdf>
    0x2cf7a50: mov    esi,0x94ee4ab3
    0x2cf7a55: xor    ecx,ecx
    0x2cf7a57: mov    rdi,rax
    0x2cf7a5a: call   QWORD PTR [rbp+0x40]
    0x2cf7a5d: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2cf7a62: mov    rbx,rax
    0x2cf7a65: mov    rax,QWORD PTR [rbx]
    0x2cf7a68: mov    rbp,QWORD PTR [rax+0x28]
    0x2cf7a6c: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2cf7a71: mov    rcx,QWORD PTR [rax]
    0x2cf7a74: mov    esi,0x10b39140
    0x2cf7a79: mov    rdi,rax
    0x2cf7a7c: call   QWORD PTR [rcx+0x20]
    0x2cf7a7f: movzx  edx,al
    0x2cf7a82: mov    esi,0x94ee4ab3
    0x2cf7a87: mov    rdi,rbx
    0x2cf7a8a: call   rbp
    0x2cf7a8c: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2cf7a91: mov    rcx,QWORD PTR [rax]
    0x2cf7a94: mov    esi,0x94ee4ab3
    0x2cf7a99: mov    rdi,rax
    0x2cf7a9c: call   QWORD PTR [rcx+0x48]
    0x2cf7a9f: mov    rbx,rax
    0x2cf7aa2: test   rbx,rbx
    0x2cf7aa5: je     2cf7af1
    0x2cf7aa7: add    r14,0x28
    0x2cf7aab: mov    rdi,r14
    0x2cf7aae: call   1ebdba0 <eastl::vector<GameCore::Map::MergeRegion, eastl::allocator>::size() const@plt>
    0x2cf7ab3: test   eax,eax
    0x2cf7ab5: je     2cf7af1
    0x2cf7ab7: lea    r15,[rip+0x23cade]        # 2f3459c <typeinfo name for GameCore::Emergency::Manager::CheckNewReligiousGoal(GameCore::Definition::EmergencyAlliance const* const&, unsigned int)::$_48+0x2dc>
    0x2cf7abe: xor    ebp,ebp
    0x2cf7ac0: mov    rcx,QWORD PTR [rbx]
    0x2cf7ac3: xor    eax,eax
    0x2cf7ac5: mov    rdi,rbx
    0x2cf7ac8: mov    rsi,r15
    0x2cf7acb: mov    edx,ebp
    0x2cf7acd: call   QWORD PTR [rcx+0x10]
    0x2cf7ad0: mov    rdi,r14
    0x2cf7ad3: mov    esi,ebp
    0x2cf7ad5: call   1fab650 <eastl::vector<GameCore::Map::MergeRegion, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf7ada: mov    rdi,rax
    0x2cf7add: call   1f4c5e0 <GameCore::Map::MergeRegion::LogRegion()@plt>
    0x2cf7ae2: add    ebp,0x1
    0x2cf7ae5: mov    rdi,r14
    0x2cf7ae8: call   1ebdba0 <eastl::vector<GameCore::Map::MergeRegion, eastl::allocator>::size() const@plt>
    0x2cf7aed: cmp    ebp,eax
    0x2cf7aef: jb     2cf7ac0
    0x2cf7af1: add    rsp,0x8
    0x2cf7af5: pop    rbx
    0x2cf7af6: pop    r14
    0x2cf7af8: pop    r15
    0x2cf7afa: pop    rbp
    0x2cf7afb: ret
    */
    xp2::unimplemented(0x2cf7a30);
}

// XP2 pending 0x2cfebe0
MapAnalysis::ChokePointChain::~ChokePointChain() {
    /* XP2 assembly
    0x2cfebe0: add    rdi,0x8
    0x2cfebe4: jmp    1f09080 <eastl::vector<eastl::vector<GameCore::Map::MapAnalysis::ChokePointLine const*, eastl::allocator>, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x2cfebe0);
}

// XP2 pending 0x2d006d0
MapAnalysis::ChokePointLine::ChokePointLine(const MapAnalysis::ChokePointLine &) {
    /* XP2 assembly
    0x2d006d0: push   r14
    0x2d006d2: push   rbx
    0x2d006d3: push   rax
    0x2d006d4: mov    rbx,rsi
    0x2d006d7: mov    r14,rdi
    0x2d006da: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d006df: lea    rdi,[r14+0x8]
    0x2d006e3: lea    rsi,[rbx+0x8]
    0x2d006e7: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d006ec: mov    rax,QWORD PTR [rbx+0x1d]
    0x2d006f0: mov    QWORD PTR [r14+0x1d],rax
    0x2d006f4: movups xmm0,XMMWORD PTR [rbx+0x10]
    0x2d006f8: movups XMMWORD PTR [r14+0x10],xmm0
    0x2d006fd: add    rsp,0x8
    0x2d00701: pop    rbx
    0x2d00702: pop    r14
    0x2d00704: ret
    */
    xp2::unimplemented(0x2d006d0);
}

// XP2 pending 0x2d00840
MapAnalysis::ChokePointLine::ChokePointLine(MapAnalysis::ChokePointLine &&) {
    /* XP2 assembly
    0x2d00840: push   r14
    0x2d00842: push   rbx
    0x2d00843: push   rax
    0x2d00844: mov    rbx,rsi
    0x2d00847: mov    r14,rdi
    0x2d0084a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d0084f: lea    rdi,[r14+0x8]
    0x2d00853: lea    rsi,[rbx+0x8]
    0x2d00857: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d0085c: mov    rax,QWORD PTR [rbx+0x1d]
    0x2d00860: mov    QWORD PTR [r14+0x1d],rax
    0x2d00864: movups xmm0,XMMWORD PTR [rbx+0x10]
    0x2d00868: movups XMMWORD PTR [r14+0x10],xmm0
    0x2d0086d: add    rsp,0x8
    0x2d00871: pop    rbx
    0x2d00872: pop    r14
    0x2d00874: ret
    */
    xp2::unimplemented(0x2d00840);
}

} // namespace xp2::GameCore::Map
