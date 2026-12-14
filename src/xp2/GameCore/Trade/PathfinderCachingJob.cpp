#include "xp2/GameCore/Trade/PathfinderCachingJob.hpp"

namespace xp2::GameCore::Trade {

// XP2 pending 0x2bf95d0
// XP2 pending 0x2bf9600
PathfinderCachingJob::~PathfinderCachingJob() {
    /* XP2 assembly
    0x2bf95d0: push   rbx
    0x2bf95d1: mov    rbx,rdi
    0x2bf95d4: mov    rax,QWORD PTR [rip+0xf1a3fd]        # 3b139d8 <vtable for GameCore::Trade::PathfinderCachingJob+0x2f858>
    0x2bf95db: add    rax,0x10
    0x2bf95df: mov    QWORD PTR [rbx],rax
    0x2bf95e2: lea    rdi,[rbx+0x38]
    0x2bf95e6: call   1f3c790 <Types::Vector<GameCore::Pathfinder::ResultNode, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2bf95eb: mov    rdi,rbx
    0x2bf95ee: pop    rbx
    0x2bf95ef: jmp    1e147b0 <Platform::Job::~Job()@plt>
    */
    /* XP2 assembly
    0x2bf9600: push   rbx
    0x2bf9601: mov    rbx,rdi
    0x2bf9604: call   1e01c20 <GameCore::Trade::PathfinderCachingJob::~PathfinderCachingJob()@plt>
    0x2bf9609: mov    rdi,rbx
    0x2bf960c: pop    rbx
    0x2bf960d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2bf95d0);
}

// XP2 pending 0x2bfdc20
PathfinderCachingJob::WorkEntry::WorkEntry() {
    /* XP2 assembly
    0x2bfdc20: push   rbx
    0x2bfdc21: mov    rbx,rdi
    0x2bfdc24: lea    rdi,[rbx+0x4]
    0x2bfdc28: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2bfdc2d: add    rbx,0xc
    0x2bfdc31: mov    rdi,rbx
    0x2bfdc34: pop    rbx
    0x2bfdc35: jmp    1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    */
    xp2::unimplemented(0x2bfdc20);
}

// XP2 pending 0x2c04c10
PathfinderCachingJob::WorkEntry::WorkEntry(const PathfinderCachingJob::WorkEntry &) {
    /* XP2 assembly
    0x2c04c10: push   r14
    0x2c04c12: push   rbx
    0x2c04c13: push   rax
    0x2c04c14: mov    rbx,rsi
    0x2c04c17: mov    r14,rdi
    0x2c04c1a: mov    eax,DWORD PTR [rbx]
    0x2c04c1c: mov    DWORD PTR [r14],eax
    0x2c04c1f: lea    rdi,[r14+0x4]
    0x2c04c23: lea    rsi,[rbx+0x4]
    0x2c04c27: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c04c2c: lea    rdi,[r14+0xc]
    0x2c04c30: lea    rsi,[rbx+0xc]
    0x2c04c34: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c04c39: mov    rax,QWORD PTR [rbx+0x18]
    0x2c04c3d: mov    QWORD PTR [r14+0x18],rax
    0x2c04c41: add    rsp,0x8
    0x2c04c45: pop    rbx
    0x2c04c46: pop    r14
    0x2c04c48: ret
    */
    xp2::unimplemented(0x2c04c10);
}

// XP2 pending 0x2c04cd0
PathfinderCachingJob::WorkEntry::WorkEntry(PathfinderCachingJob::WorkEntry &&) {
    /* XP2 assembly
    0x2c04cd0: push   r14
    0x2c04cd2: push   rbx
    0x2c04cd3: push   rax
    0x2c04cd4: mov    rbx,rsi
    0x2c04cd7: mov    r14,rdi
    0x2c04cda: mov    eax,DWORD PTR [rbx]
    0x2c04cdc: mov    DWORD PTR [r14],eax
    0x2c04cdf: lea    rdi,[r14+0x4]
    0x2c04ce3: lea    rsi,[rbx+0x4]
    0x2c04ce7: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c04cec: lea    rdi,[r14+0xc]
    0x2c04cf0: lea    rsi,[rbx+0xc]
    0x2c04cf4: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c04cf9: mov    rax,QWORD PTR [rbx+0x18]
    0x2c04cfd: mov    QWORD PTR [r14+0x18],rax
    0x2c04d01: add    rsp,0x8
    0x2c04d05: pop    rbx
    0x2c04d06: pop    r14
    0x2c04d08: ret
    */
    xp2::unimplemented(0x2c04cd0);
}

} // namespace xp2::GameCore::Trade
