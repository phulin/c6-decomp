#include "xp2/GameCore/Map/MergeRegion.hpp"

namespace xp2::GameCore::Map {

// XP2 pending 0x2cf3c50
void MergeRegion::LogRegion() {
    /* XP2 assembly
    0x2cf3c50: push   rbp
    0x2cf3c51: push   r15
    0x2cf3c53: push   r14
    0x2cf3c55: push   r13
    0x2cf3c57: push   r12
    0x2cf3c59: push   rbx
    0x2cf3c5a: sub    rsp,0x38
    0x2cf3c5e: mov    QWORD PTR [rsp+0x8],rdi
    0x2cf3c63: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2cf3c68: mov    rcx,QWORD PTR [rax]
    0x2cf3c6b: mov    esi,0x94ee4ab3
    0x2cf3c70: mov    rdi,rax
    0x2cf3c73: call   QWORD PTR [rcx+0x48]
    0x2cf3c76: mov    QWORD PTR [rsp+0x30],rax
    0x2cf3c7b: test   rax,rax
    0x2cf3c7e: je     2cf3e57
    0x2cf3c84: mov    rax,QWORD PTR [rsp+0x8]
    0x2cf3c89: lea    rbx,[rax+0x48]
    0x2cf3c8d: mov    rdi,rbx
    0x2cf3c90: call   1e5c8c0 <eastl::vector<GameCore::Map::MergeRegion::Tri, eastl::allocator>::size() const@plt>
    0x2cf3c95: test   eax,eax
    0x2cf3c97: je     2cf3e57
    0x2cf3c9d: mov    rax,QWORD PTR [rsp+0x8]
    0x2cf3ca2: lea    rcx,[rax+0x28]
    0x2cf3ca6: mov    QWORD PTR [rsp+0x28],rcx
    0x2cf3cab: lea    rax,[rax+0x8]
    0x2cf3caf: mov    QWORD PTR [rsp+0x20],rax
    0x2cf3cb4: xor    r15d,r15d
    0x2cf3cb7: mov    QWORD PTR [rsp],rbx
    0x2cf3cbb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2cf3cc0: mov    rdi,rbx
    0x2cf3cc3: mov    esi,r15d
    0x2cf3cc6: call   1ef3e20 <eastl::vector<GameCore::Map::MergeRegion::Tri, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3ccb: mov    esi,DWORD PTR [rax]
    0x2cf3ccd: mov    rbp,QWORD PTR [rsp+0x28]
    0x2cf3cd2: mov    rdi,rbp
    0x2cf3cd5: call   1e2e020 <eastl::vector<GameCore::Map::MergeRegion::Edge, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3cda: mov    r12d,DWORD PTR [rax]
    0x2cf3cdd: mov    rdi,rbx
    0x2cf3ce0: mov    esi,r15d
    0x2cf3ce3: call   1ef3e20 <eastl::vector<GameCore::Map::MergeRegion::Tri, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3ce8: mov    esi,DWORD PTR [rax]
    0x2cf3cea: mov    rdi,rbp
    0x2cf3ced: call   1e2e020 <eastl::vector<GameCore::Map::MergeRegion::Edge, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3cf2: mov    r14d,DWORD PTR [rax+0x4]
    0x2cf3cf6: mov    DWORD PTR [rsp+0x10],r14d
    0x2cf3cfb: mov    rdi,rbx
    0x2cf3cfe: mov    esi,r15d
    0x2cf3d01: call   1ef3e20 <eastl::vector<GameCore::Map::MergeRegion::Tri, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3d06: mov    esi,DWORD PTR [rax+0x4]
    0x2cf3d09: mov    rdi,rbp
    0x2cf3d0c: call   1e2e020 <eastl::vector<GameCore::Map::MergeRegion::Edge, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3d11: mov    ebx,DWORD PTR [rax]
    0x2cf3d13: mov    rdi,QWORD PTR [rsp]
    0x2cf3d17: mov    esi,r15d
    0x2cf3d1a: call   1ef3e20 <eastl::vector<GameCore::Map::MergeRegion::Tri, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3d1f: mov    esi,DWORD PTR [rax+0x4]
    0x2cf3d22: mov    rdi,rbp
    0x2cf3d25: call   1e2e020 <eastl::vector<GameCore::Map::MergeRegion::Edge, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3d2a: mov    eax,DWORD PTR [rax+0x4]
    0x2cf3d2d: cmp    ebx,r14d
    0x2cf3d30: mov    r13d,ebx
    0x2cf3d33: cmove  r13d,eax
    0x2cf3d37: cmp    ebx,r12d
    0x2cf3d3a: cmove  r13d,eax
    0x2cf3d3e: mov    rdi,QWORD PTR [rsp]
    0x2cf3d42: mov    esi,r15d
    0x2cf3d45: call   1ef3e20 <eastl::vector<GameCore::Map::MergeRegion::Tri, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3d4a: mov    esi,DWORD PTR [rax+0x8]
    0x2cf3d4d: mov    rdi,rbp
    0x2cf3d50: call   1e2e020 <eastl::vector<GameCore::Map::MergeRegion::Edge, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3d55: mov    rdi,QWORD PTR [rsp]
    0x2cf3d59: mov    esi,r15d
    0x2cf3d5c: call   1ef3e20 <eastl::vector<GameCore::Map::MergeRegion::Tri, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3d61: mov    esi,DWORD PTR [rax+0x8]
    0x2cf3d64: mov    rdi,rbp
    0x2cf3d67: call   1e2e020 <eastl::vector<GameCore::Map::MergeRegion::Edge, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3d6c: mov    rbx,QWORD PTR [rsp+0x8]
    0x2cf3d71: mov    rbp,QWORD PTR [rbx]
    0x2cf3d74: mov    r14,QWORD PTR [rsp+0x20]
    0x2cf3d79: mov    rdi,r14
    0x2cf3d7c: mov    esi,r12d
    0x2cf3d7f: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3d84: mov    esi,DWORD PTR [rax]
    0x2cf3d86: mov    rdi,rbp
    0x2cf3d89: call   1f432e0 <eastl::vector<GameCore::PlotCoord, eastl::allocator>::at(unsigned int) const@plt>
    0x2cf3d8e: mov    r12,rax
    0x2cf3d91: mov    rbp,QWORD PTR [rbx]
    0x2cf3d94: mov    rdi,r14
    0x2cf3d97: mov    esi,DWORD PTR [rsp+0x10]
    0x2cf3d9b: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3da0: mov    esi,DWORD PTR [rax]
    0x2cf3da2: mov    rdi,rbp
    0x2cf3da5: call   1f432e0 <eastl::vector<GameCore::PlotCoord, eastl::allocator>::at(unsigned int) const@plt>
    0x2cf3daa: mov    rbp,rax
    0x2cf3dad: mov    rbx,QWORD PTR [rbx]
    0x2cf3db0: mov    rdi,r14
    0x2cf3db3: mov    esi,r13d
    0x2cf3db6: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2cf3dbb: mov    esi,DWORD PTR [rax]
    0x2cf3dbd: mov    rdi,rbx
    0x2cf3dc0: call   1f432e0 <eastl::vector<GameCore::PlotCoord, eastl::allocator>::at(unsigned int) const@plt>
    0x2cf3dc5: mov    rbx,rax
    0x2cf3dc8: mov    r13,QWORD PTR [rsp+0x30]
    0x2cf3dcd: mov    rax,QWORD PTR [r13+0x0]
    0x2cf3dd1: mov    rax,QWORD PTR [rax+0x10]
    0x2cf3dd5: mov    QWORD PTR [rsp+0x10],rax
    0x2cf3dda: mov    edi,DWORD PTR [r12]
    0x2cf3dde: mov    esi,DWORD PTR [r12+0x4]
    0x2cf3de3: call   1e1f390 <GameCore::Map::Hexspace::XToPlotX(int, int)@plt>
    0x2cf3de8: mov    DWORD PTR [rsp+0x18],eax
    0x2cf3dec: mov    eax,DWORD PTR [r12+0x4]
    0x2cf3df1: mov    DWORD PTR [rsp+0x1c],eax
    0x2cf3df5: mov    edi,DWORD PTR [rbp+0x0]
    0x2cf3df8: mov    esi,DWORD PTR [rbp+0x4]
    0x2cf3dfb: call   1e1f390 <GameCore::Map::Hexspace::XToPlotX(int, int)@plt>
    0x2cf3e00: mov    r12d,eax
    0x2cf3e03: mov    r14d,DWORD PTR [rbp+0x4]
    0x2cf3e07: mov    edi,DWORD PTR [rbx]
    0x2cf3e09: mov    esi,DWORD PTR [rbx+0x4]
    0x2cf3e0c: call   1e1f390 <GameCore::Map::Hexspace::XToPlotX(int, int)@plt>
    0x2cf3e11: mov    ebp,eax
    0x2cf3e13: mov    ebx,DWORD PTR [rbx+0x4]
    0x2cf3e16: mov    eax,0x0
    0x2cf3e1b: mov    rdi,r13
    0x2cf3e1e: lea    rsi,[rip+0x2133d4]        # 2f071f9 <typeinfo name for GameCore::AI::BehaviorTree::OperationMoveNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_13+0x1f9>
    0x2cf3e25: mov    edx,DWORD PTR [rsp+0x18]
    0x2cf3e29: mov    ecx,DWORD PTR [rsp+0x1c]
    0x2cf3e2d: mov    r8d,r12d
    0x2cf3e30: mov    r9d,r14d
    0x2cf3e33: push   rbx
    0x2cf3e34: mov    rbx,QWORD PTR [rsp+0x8]
    0x2cf3e39: push   rbp
    0x2cf3e3a: call   QWORD PTR [rsp+0x20]
    0x2cf3e3e: add    rsp,0x10
    0x2cf3e42: add    r15d,0x1
    0x2cf3e46: mov    rdi,rbx
    0x2cf3e49: call   1e5c8c0 <eastl::vector<GameCore::Map::MergeRegion::Tri, eastl::allocator>::size() const@plt>
    0x2cf3e4e: cmp    r15d,eax
    0x2cf3e51: jb     2cf3cc0
    0x2cf3e57: add    rsp,0x38
    0x2cf3e5b: pop    rbx
    0x2cf3e5c: pop    r12
    0x2cf3e5e: pop    r13
    0x2cf3e60: pop    r14
    0x2cf3e62: pop    r15
    0x2cf3e64: pop    rbp
    0x2cf3e65: ret
    */
    xp2::unimplemented(0x2cf3c50);
}

// XP2 pending 0x2cfc370
MergeRegion::~MergeRegion() {
    /* XP2 assembly
    0x2cfc370: push   rbx
    0x2cfc371: mov    rbx,rdi
    0x2cfc374: lea    rdi,[rbx+0x88]
    0x2cfc37b: call   1e5bbb0 <eastl::vector<GameCore::Map::MergeRegion::TempTri, eastl::allocator>::~vector()@plt>
    0x2cfc380: lea    rdi,[rbx+0x68]
    0x2cfc384: call   1ebc550 <eastl::vector<GameCore::Map::MergeRegion::Edge, eastl::allocator>::~vector()@plt>
    0x2cfc389: lea    rdi,[rbx+0x48]
    0x2cfc38d: call   1f17710 <eastl::vector<GameCore::Map::MergeRegion::Tri, eastl::allocator>::~vector()@plt>
    0x2cfc392: lea    rdi,[rbx+0x28]
    0x2cfc396: call   1ebc550 <eastl::vector<GameCore::Map::MergeRegion::Edge, eastl::allocator>::~vector()@plt>
    0x2cfc39b: add    rbx,0x8
    0x2cfc39f: mov    rdi,rbx
    0x2cfc3a2: pop    rbx
    0x2cfc3a3: jmp    1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x2cfc370);
}

} // namespace xp2::GameCore::Map
