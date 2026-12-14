#include "xp2/GameCore/WorldBuilder/Rivers/RiverVisitedFlags.hpp"
#include "xp2/GameCore/WorldBuilder/Rivers/RiverID.hpp"

namespace xp2::GameCore::WorldBuilder::Rivers {

// XP2 pending 0x2d72330
bool RiverVisitedFlags::GetVisited(GameCore::WorldBuilder::Rivers::RiverID riverID) const {
    /* XP2 assembly
    0x2d72330: push   rbx
    0x2d72331: sub    rsp,0x10
    0x2d72335: mov    rbx,rdi
    0x2d72338: mov    DWORD PTR [rsp+0x8],esi
    0x2d7233c: lea    rdi,[rsp+0x8]
    0x2d72341: call   1e5e1c0 <GameCore::WorldBuilder::Rivers::RiverID::GetIndex() const@plt>
    0x2d72346: mov    ecx,eax
    0x2d72348: shr    ecx,0x3
    0x2d7234b: mov    rdx,QWORD PTR [rbx]
    0x2d7234e: movzx  ecx,BYTE PTR [rdx+rcx*1]
    0x2d72352: and    al,0x7
    0x2d72354: movzx  eax,al
    0x2d72357: bt     ecx,eax
    0x2d7235a: setb   al
    0x2d7235d: add    rsp,0x10
    0x2d72361: pop    rbx
    0x2d72362: ret
    */
    xp2::unimplemented(0x2d72330);
}

// XP2 pending 0x2d72370
void RiverVisitedFlags::SetVisited(GameCore::WorldBuilder::Rivers::RiverID riverID) {
    /* XP2 assembly
    0x2d72370: push   rbx
    0x2d72371: sub    rsp,0x10
    0x2d72375: mov    rbx,rdi
    0x2d72378: mov    DWORD PTR [rsp+0x8],esi
    0x2d7237c: lea    rdi,[rsp+0x8]
    0x2d72381: call   1e5e1c0 <GameCore::WorldBuilder::Rivers::RiverID::GetIndex() const@plt>
    0x2d72386: mov    ecx,eax
    0x2d72388: and    cl,0x7
    0x2d7238b: shr    eax,0x3
    0x2d7238e: mov    rdx,QWORD PTR [rbx]
    0x2d72391: mov    bl,0x1
    0x2d72393: shl    bl,cl
    0x2d72395: or     BYTE PTR [rdx+rax*1],bl
    0x2d72398: add    rsp,0x10
    0x2d7239c: pop    rbx
    0x2d7239d: ret
    */
    xp2::unimplemented(0x2d72370);
}

// XP2 pending 0x2d72400
RiverVisitedFlags::RiverVisitedFlags() {
    /* XP2 assembly
    0x2d72400: xorps  xmm0,xmm0
    0x2d72403: movups XMMWORD PTR [rdi],xmm0
    0x2d72406: mov    QWORD PTR [rdi+0x10],0x0
    0x2d7240e: ret
    */
    xp2::unimplemented(0x2d72400);
}

// XP2 pending 0x2d72410
void RiverVisitedFlags::SetSize(unsigned int uiPlotCount) {
    /* XP2 assembly
    0x2d72410: push   rax
    0x2d72411: mov    rax,QWORD PTR [rdi]
    0x2d72414: mov    QWORD PTR [rdi+0x8],rax
    0x2d72418: lea    esi,[rsi+rsi*2]
    0x2d7241b: shr    esi,0x3
    0x2d7241e: add    esi,0x1
    0x2d72421: mov    BYTE PTR [rsp+0x7],0x0
    0x2d72426: lea    rdx,[rsp+0x7]
    0x2d7242b: call   1ec8660 <std::__1::vector<unsigned char, std::__1::allocator<unsigned char> >::resize(unsigned long, unsigned char const&)@plt>
    0x2d72430: pop    rax
    0x2d72431: ret
    */
    xp2::unimplemented(0x2d72410);
}

// XP2 pending 0x2d72450
RiverVisitedFlags::~RiverVisitedFlags() {
    /* XP2 assembly
    0x2d72450: jmp    1e8ed20 <std::__1::__vector_base<unsigned char, std::__1::allocator<unsigned char> >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2d72450);
}

// XP2 pending 0x2d72560
void RiverVisitedFlags::ClearAllFlags() {
    /* XP2 assembly
    0x2d72560: mov    rax,rdi
    0x2d72563: mov    rdi,QWORD PTR [rax]
    0x2d72566: mov    rdx,QWORD PTR [rax+0x8]
    0x2d7256a: cmp    rdi,rdx
    0x2d7256d: je     2d7257e
    0x2d7256f: push   rax
    0x2d72570: sub    rdx,rdi
    0x2d72573: xor    esi,esi
    0x2d72575: call   1f59c70 <memset@plt>
    0x2d7257a: add    rsp,0x8
    0x2d7257e: ret
    */
    xp2::unimplemented(0x2d72560);
}

} // namespace xp2::GameCore::WorldBuilder::Rivers
