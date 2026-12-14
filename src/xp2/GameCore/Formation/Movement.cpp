#include "xp2/GameCore/Formation/Movement.hpp"

namespace xp2::GameCore::Formation {

// XP2 pending 0x2142ae0
GameCore::Formation::Movement & Movement::GetInstance() {
    /* XP2 assembly
    0x2142ae0: mov    rax,QWORD PTR [rip+0x19d3509]        # 3b15ff0 <GameCore::Formation::Movement::ms_kInstance-0xef3f0>
    0x2142ae7: ret
    */
    xp2::unimplemented(0x2142ae0);
}

// XP2 pending 0x2945f30
Movement::~Movement() {
    /* XP2 assembly
    0x2945f30: add    rdi,0x10
    0x2945f34: jmp    1e90650 <std::__1::__vector_base<std::__1::unique_ptr<GameCore::Formation::MovementPathFinder, std::__1::default_delete<GameCore::Formation::MovementPathFinder> >, std::__1::allocator<std::__1::unique_ptr<GameCore::Formation::MovementPathFinder, std::__1::default_delete<GameCore::Formation::MovementPathFinder> > > >::~__vector_base()@plt>
    */
    xp2::unimplemented(0x2945f30);
}

// XP2 pending 0x2949050
bool Movement::ConsumesAllMoves(const GameCore::Formation::Instance * pkFormation, const GameCore::Map::Plot::Instance * pkFromPlot, const GameCore::Map::Plot::Instance * pkToPlot, const GameCore::Map::Plot::Instance * pkFinalDestPlot) {
    /* XP2 assembly
    0x2949050: xor    eax,eax
    0x2949052: ret
    */
    xp2::unimplemented(0x2949050);
}

// XP2 pending 0x2949840
bool Movement::CostsOnlyOne(const GameCore::Formation::Instance * pkFormation, const GameCore::Map::Plot::Instance * pkFromPlot, const GameCore::Map::Plot::Instance * pkToPlot, const GameCore::Map::Plot::Instance * pkFinalDestPlot) {
    /* XP2 assembly
    0x2949840: xor    eax,eax
    0x2949842: ret
    */
    xp2::unimplemented(0x2949840);
}

// XP2 pending 0x29498d0
void Movement::BreadthFirstSearch(const GameCore::Formation::Instance * pkFormation, GameCore::AI::Planning::Instance & output, bool bResetMovement, int iNumTurns, unsigned int uiModifiers, xp2::Specialization<"GameCore::AI::Planning::Instance">) {
    /* XP2 assembly
    0x29498d0: push   rbp
    0x29498d1: push   r15
    0x29498d3: push   r14
    0x29498d5: push   r13
    0x29498d7: push   r12
    0x29498d9: push   rbx
    0x29498da: sub    rsp,0x208
    0x29498e1: mov    r13d,ecx
    0x29498e4: mov    r12,rsi
    0x29498e7: mov    r14,rdi
    0x29498ea: lea    eax,[r13-0x1]
    0x29498ee: cmp    eax,0x1
    0x29498f1: ja     2949bd0
    0x29498f7: mov    DWORD PTR [rsp+0xc],r8d
    0x29498fc: mov    r15,QWORD PTR [rip+0x11cc6ed]        # 3b15ff0 <GameCore::Formation::Movement::ms_kInstance-0xef3f0>
    0x2949903: mov    rdi,r15
    0x2949906: mov    DWORD PTR [rsp+0x8],edx
    0x294990a: call   1ee2f30 <GameCore::Formation::Movement::AcquirePathFinder()@plt>
    0x294990f: mov    rbx,rax
    0x2949912: mov    rdi,rbx
    0x2949915: mov    rsi,r12
    0x2949918: call   1e48250 <GameCore::Pathfinder::Instance::SetScratchPointer1(void*)@plt>
    0x294991d: mov    rdx,QWORD PTR [rip+0x11d325c]        # 3b1cb80 <GameCore::Formation::Movement::BreadthFirstPathDest(int, int, void const*, GameCore::Pathfinder::Instance*)+0x11d7a30>
    0x2949924: lea    rbp,[rsp+0x1f0]
    0x294992c: xor    ecx,ecx
    0x294992e: mov    rdi,rbp
    0x2949931: mov    rsi,r15
    0x2949934: call   1e1f250 <fastdelegate::FastDelegate4<int, int, void const*, GameCore::Pathfinder::Instance*, int> fastdelegate::MakeDelegate<GameCore::Formation::Movement, GameCore::Formation::Movement, int, int, void const*, GameCore::Pathfinder::Instance*, int>(GameCore::Formation::Movement*, int (GameCore::Formation::Movement::*)(int, int, void const*, GameCore::Pathfinder::Instance*))@plt>
    0x2949939: lea    rdi,[rsp+0xb8]
    0x2949941: mov    rsi,rbx
    0x2949944: mov    rdx,rbp
    0x2949947: call   1f13ab0 <GameCore::Pathfinder::Instance::SetIsPathDestDelegate(fastdelegate::FastDelegate4<int, int, void const*, GameCore::Pathfinder::Instance*, int>)@plt>
    0x294994c: lea    rdi,[rsp+0xa0]
    0x2949954: call   1f474e0 <fastdelegate::FastDelegate5<int, int, int, int, FixedPointT<8u>, int>::FastDelegate5()@plt>
    0x2949959: mov    rdx,QWORD PTR [rip+0x11cd2c0]        # 3b16c20 <GameCore::Formation::Movement::BreadthFirstPathValid(GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*)+0x11d1ac0>
    0x2949960: lea    rbp,[rsp+0x1d8]
    0x2949968: xor    ecx,ecx
    0x294996a: mov    rdi,rbp
    0x294996d: mov    rsi,r15
    0x2949970: call   1e69090 <fastdelegate::FastDelegate5<GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*, int> fastdelegate::MakeDelegate<GameCore::Formation::Movement, GameCore::Formation::Movement, GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*, int>(GameCore::Formation::Movement*, int (GameCore::Formation::Movement::*)(GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*))@plt>
    0x2949975: lea    rdi,[rsp+0x88]
    0x294997d: mov    rsi,rbx
    0x2949980: mov    rdx,rbp
    0x2949983: call   1e8d0b0 <GameCore::Pathfinder::Instance::SetValidDelegate(fastdelegate::FastDelegate5<GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*, int>)@plt>
    0x2949988: mov    rdx,QWORD PTR [rip+0x11be681]        # 3b08010 <int GameCore::Formation::Movement::BreadthFirstPlanningPathNodeAdd<GameCore::AI::Planning::Instance>(GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*)+0x11be330>
    0x294998f: lea    rbp,[rsp+0x1c0]
    0x2949997: xor    ecx,ecx
    0x2949999: mov    rdi,rbp
    0x294999c: mov    rsi,r15
    0x294999f: call   1e69090 <fastdelegate::FastDelegate5<GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*, int> fastdelegate::MakeDelegate<GameCore::Formation::Movement, GameCore::Formation::Movement, GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*, int>(GameCore::Formation::Movement*, int (GameCore::Formation::Movement::*)(GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*))@plt>
    0x29499a4: lea    rdi,[rsp+0x70]
    0x29499a9: mov    rsi,rbx
    0x29499ac: mov    rdx,rbp
    0x29499af: call   1f7eb90 <GameCore::Pathfinder::Instance::SetNotifyListDelegate(fastdelegate::FastDelegate5<GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*, int>)@plt>
    0x29499b4: mov    rdx,QWORD PTR [rip+0x11cd245]        # 3b16c00 <int GameCore::Formation::Movement::BreadthFirstPlanningChildNodeAdd<GameCore::AI::Planning::Instance>(GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*)+0x11cccf0>
    0x29499bb: lea    rbp,[rsp+0x1a8]
    0x29499c3: xor    ecx,ecx
    0x29499c5: mov    rdi,rbp
    0x29499c8: mov    rsi,r15
    0x29499cb: call   1e69090 <fastdelegate::FastDelegate5<GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*, int> fastdelegate::MakeDelegate<GameCore::Formation::Movement, GameCore::Formation::Movement, GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*, int>(GameCore::Formation::Movement*, int (GameCore::Formation::Movement::*)(GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*))@plt>
    0x29499d0: lea    rdi,[rsp+0x58]
    0x29499d5: mov    rsi,rbx
    0x29499d8: mov    rdx,rbp
    0x29499db: call   1ee68a0 <GameCore::Pathfinder::Instance::SetNotifyChildDelegate(fastdelegate::FastDelegate5<GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*, int>)@plt>
    0x29499e0: lea    rbp,[rsp+0x190]
    0x29499e8: mov    rdi,rbp
    0x29499eb: call   1f99210 <fastdelegate::FastDelegate4<int, int, void const*, GameCore::Pathfinder::Instance*, int>::FastDelegate4()@plt>
    0x29499f0: lea    rdi,[rsp+0x40]
    0x29499f5: mov    rsi,rbx
    0x29499f8: mov    rdx,rbp
    0x29499fb: call   1e251f0 <GameCore::Pathfinder::Instance::SetDestValidDelegate(fastdelegate::FastDelegate4<int, int, void const*, GameCore::Pathfinder::Instance*, int>)@plt>
    0x2949a00: lea    rdi,[rsp+0x28]
    0x2949a05: mov    rsi,rbx
    0x2949a08: call   1eb6790 <GameCore::Pathfinder::Instance::GetInitializeDelegate()@plt>
    0x2949a0d: cmp    BYTE PTR [rsp+0x8],0x0
    0x2949a12: je     2949a54
    0x2949a14: mov    rsi,QWORD PTR [rip+0x11cc5d5]        # 3b15ff0 <GameCore::Formation::Movement::ms_kInstance-0xef3f0>
    0x2949a1b: mov    rdx,QWORD PTR [rip+0x11cb1ce]        # 3b14bf0 <GameCore::Formation::Movement::CustomMovesRemainingPathInitialize(void const*, GameCore::Pathfinder::Instance*)+0x11cf680>
    0x2949a22: lea    r15,[rsp+0x178]
    0x2949a2a: xor    ecx,ecx
    0x2949a2c: mov    rdi,r15
    0x2949a2f: call   1ec9ae0 <fastdelegate::FastDelegate2<void const*, GameCore::Pathfinder::Instance*, void> fastdelegate::MakeDelegate<GameCore::Formation::Movement, GameCore::Formation::Movement, void const*, GameCore::Pathfinder::Instance*, void>(GameCore::Formation::Movement*, void (GameCore::Formation::Movement::*)(void const*, GameCore::Pathfinder::Instance*))@plt>
    0x2949a34: lea    rbp,[rsp+0x10]
    0x2949a39: mov    rdi,rbp
    0x2949a3c: mov    rsi,rbx
    0x2949a3f: mov    rdx,r15
    0x2949a42: call   1e6f880 <GameCore::Pathfinder::Instance::SetInitializeDelegate(fastdelegate::FastDelegate2<void const*, GameCore::Pathfinder::Instance*, void>)@plt>
    0x2949a47: lea    rdi,[rsp+0x28]
    0x2949a4c: mov    rsi,rbp
    0x2949a4f: call   1e3c390 <fastdelegate::FastDelegate2<void const*, GameCore::Pathfinder::Instance*, void>::operator=(fastdelegate::FastDelegate2<void const*, GameCore::Pathfinder::Instance*, void> const&)@plt>
    0x2949a54: mov    DWORD PTR [rbx+0x3e4],r13d
    0x2949a5b: mov    DWORD PTR [rbx+0x3e8],0x0
    0x2949a65: mov    QWORD PTR [rbx+0x3d8],r14
    0x2949a6c: mov    ecx,DWORD PTR [rsp+0xc]
    0x2949a70: mov    eax,ecx
    0x2949a72: or     eax,0x800
    0x2949a77: mov    DWORD PTR [rbx+0x3e0],eax
    0x2949a7d: cmp    BYTE PTR [r14+0x1a0],0x0
    0x2949a85: jne    2949a93
    0x2949a87: or     ecx,0x900
    0x2949a8d: mov    DWORD PTR [rbx+0x3e0],ecx
    0x2949a93: mov    r8d,DWORD PTR [rbx+0x3e0]
    0x2949a9a: mov    edx,0xffffd8f1
    0x2949a9f: mov    ecx,0xffffd8f1
    0x2949aa4: xor    r9d,r9d
    0x2949aa7: mov    rdi,rbx
    0x2949aaa: mov    rsi,r14
    0x2949aad: call   1ec3010 <GameCore::Pathfinder::TwoLayer::GeneratePathTo(GameCore::Formation::Instance const*, int, int, int, bool)@plt>
    0x2949ab2: lea    rbp,[rsp+0x160]
    0x2949aba: lea    rsi,[rsp+0xb8]
    0x2949ac2: mov    rdi,rbp
    0x2949ac5: call   1e0b200 <fastdelegate::FastDelegate4<int, int, void const*, GameCore::Pathfinder::Instance*, int>::FastDelegate4(fastdelegate::FastDelegate4<int, int, void const*, GameCore::Pathfinder::Instance*, int> const&)@plt>
    0x2949aca: lea    rdi,[rsp+0x10]
    0x2949acf: mov    rsi,rbx
    0x2949ad2: mov    rdx,rbp
    0x2949ad5: call   1f13ab0 <GameCore::Pathfinder::Instance::SetIsPathDestDelegate(fastdelegate::FastDelegate4<int, int, void const*, GameCore::Pathfinder::Instance*, int>)@plt>
    0x2949ada: lea    rbp,[rsp+0x148]
    0x2949ae2: lea    rsi,[rsp+0xa0]
    0x2949aea: mov    rdi,rbp
    0x2949aed: call   1f07160 <fastdelegate::FastDelegate5<int, int, int, int, FixedPointT<8u>, int>::FastDelegate5(fastdelegate::FastDelegate5<int, int, int, int, FixedPointT<8u>, int> const&)@plt>
    0x2949af2: lea    rdi,[rsp+0x10]
    0x2949af7: mov    rsi,rbx
    0x2949afa: mov    rdx,rbp
    0x2949afd: call   1f84680 <GameCore::Pathfinder::Instance::SetHeuristicDelegate(fastdelegate::FastDelegate5<int, int, int, int, FixedPointT<8u>, int>)@plt>
    0x2949b02: lea    rbp,[rsp+0x130]
    0x2949b0a: lea    rsi,[rsp+0x88]
    0x2949b12: mov    rdi,rbp
    0x2949b15: call   1eb1090 <fastdelegate::FastDelegate5<GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*, int>::FastDelegate5(fastdelegate::FastDelegate5<GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*, int> const&)@plt>
    0x2949b1a: lea    rdi,[rsp+0x10]
    0x2949b1f: mov    rsi,rbx
    0x2949b22: mov    rdx,rbp
    0x2949b25: call   1e8d0b0 <GameCore::Pathfinder::Instance::SetValidDelegate(fastdelegate::FastDelegate5<GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*, int>)@plt>
    0x2949b2a: lea    rbp,[rsp+0x118]
    0x2949b32: lea    rsi,[rsp+0x70]
    0x2949b37: mov    rdi,rbp
    0x2949b3a: call   1eb1090 <fastdelegate::FastDelegate5<GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*, int>::FastDelegate5(fastdelegate::FastDelegate5<GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*, int> const&)@plt>
    0x2949b3f: lea    rdi,[rsp+0x10]
    0x2949b44: mov    rsi,rbx
    0x2949b47: mov    rdx,rbp
    0x2949b4a: call   1f7eb90 <GameCore::Pathfinder::Instance::SetNotifyListDelegate(fastdelegate::FastDelegate5<GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*, int>)@plt>
    0x2949b4f: lea    rbp,[rsp+0x100]
    0x2949b57: lea    rsi,[rsp+0x58]
    0x2949b5c: mov    rdi,rbp
    0x2949b5f: call   1eb1090 <fastdelegate::FastDelegate5<GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*, int>::FastDelegate5(fastdelegate::FastDelegate5<GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*, int> const&)@plt>
    0x2949b64: lea    rdi,[rsp+0x10]
    0x2949b69: mov    rsi,rbx
    0x2949b6c: mov    rdx,rbp
    0x2949b6f: call   1ee68a0 <GameCore::Pathfinder::Instance::SetNotifyChildDelegate(fastdelegate::FastDelegate5<GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*, int>)@plt>
    0x2949b74: lea    rbp,[rsp+0xe8]
    0x2949b7c: lea    rsi,[rsp+0x28]
    0x2949b81: mov    rdi,rbp
    0x2949b84: call   1f4a1d0 <fastdelegate::FastDelegate2<void const*, GameCore::Pathfinder::Instance*, void>::FastDelegate2(fastdelegate::FastDelegate2<void const*, GameCore::Pathfinder::Instance*, void> const&)@plt>
    0x2949b89: lea    rdi,[rsp+0x10]
    0x2949b8e: mov    rsi,rbx
    0x2949b91: mov    rdx,rbp
    0x2949b94: call   1e6f880 <GameCore::Pathfinder::Instance::SetInitializeDelegate(fastdelegate::FastDelegate2<void const*, GameCore::Pathfinder::Instance*, void>)@plt>
    0x2949b99: lea    rbp,[rsp+0xd0]
    0x2949ba1: lea    rsi,[rsp+0x40]
    0x2949ba6: mov    rdi,rbp
    0x2949ba9: call   1e0b200 <fastdelegate::FastDelegate4<int, int, void const*, GameCore::Pathfinder::Instance*, int>::FastDelegate4(fastdelegate::FastDelegate4<int, int, void const*, GameCore::Pathfinder::Instance*, int> const&)@plt>
    0x2949bae: lea    rdi,[rsp+0x10]
    0x2949bb3: mov    rsi,rbx
    0x2949bb6: mov    rdx,rbp
    0x2949bb9: call   1e251f0 <GameCore::Pathfinder::Instance::SetDestValidDelegate(fastdelegate::FastDelegate4<int, int, void const*, GameCore::Pathfinder::Instance*, int>)@plt>
    0x2949bbe: xor    esi,esi
    0x2949bc0: mov    rdi,rbx
    0x2949bc3: call   1e48250 <GameCore::Pathfinder::Instance::SetScratchPointer1(void*)@plt>
    0x2949bc8: mov    rdi,rbx
    0x2949bcb: call   1eadcf0 <GameCore::Pathfinder::Instance::ReleaseLock()@plt>
    0x2949bd0: add    rsp,0x208
    0x2949bd7: pop    rbx
    0x2949bd8: pop    r12
    0x2949bda: pop    r13
    0x2949bdc: pop    r14
    0x2949bde: pop    r15
    0x2949be0: pop    rbp
    0x2949be1: ret
    */
    xp2::unimplemented(0x29498d0);
}

// XP2 pending 0x2949ce0
int Movement::BreadthFirstPlanningPathNodeAdd(GameCore::Pathfinder::WorkingNode * pkParent, GameCore::Pathfinder::WorkingNode * pkNode, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder, xp2::Specialization<"GameCore::AI::Planning::Instance">) {
    /* XP2 assembly
    0x2949ce0: push   rbp
    0x2949ce1: push   r15
    0x2949ce3: push   r14
    0x2949ce5: push   r13
    0x2949ce7: push   r12
    0x2949ce9: push   rbx
    0x2949cea: sub    rsp,0x78
    0x2949cee: mov    r15,r9
    0x2949cf1: mov    QWORD PTR [rsp+0x18],r8
    0x2949cf6: mov    r14d,ecx
    0x2949cf9: mov    rbp,rdx
    0x2949cfc: mov    r13,rsi
    0x2949cff: mov    QWORD PTR [rsp+0x20],rdi
    0x2949d04: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2949d09: mov    rdi,r15
    0x2949d0c: call   1e14420 <GameCore::Pathfinder::Instance::GetScratchPointer1()@plt>
    0x2949d11: mov    r12,rax
    0x2949d14: movsx  esi,WORD PTR [rbp+0x30]
    0x2949d18: movsx  edx,WORD PTR [rbp+0x32]
    0x2949d1c: lea    rdi,[rsp+0x10]
    0x2949d21: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2949d26: mov    rax,QWORD PTR [rbp+0x0]
    0x2949d2a: test   rax,rax
    0x2949d2d: je     2949d5b
    0x2949d2f: movsx  esi,WORD PTR [rax+0x30]
    0x2949d33: movsx  edx,WORD PTR [rax+0x32]
    0x2949d37: lea    rdi,[rsp+0x28]
    0x2949d3c: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2949d41: cmp    r14d,0x5
    0x2949d45: je     2949d70
    0x2949d47: test   r13,r13
    0x2949d4a: jne    2949dff
    0x2949d50: cmp    r14d,0x3
    0x2949d54: je     2949d70
    0x2949d56: jmp    2949dff
    0x2949d5b: lea    rdi,[rsp+0x28]
    0x2949d60: lea    rsi,[rsp+0x10]
    0x2949d65: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2949d6a: cmp    r14d,0x5
    0x2949d6e: jne    2949d47
    0x2949d70: test   r12,r12
    0x2949d73: je     2949dff
    0x2949d79: mov    ebx,DWORD PTR [rbp+0x50]
    0x2949d7c: test   bl,0x2
    0x2949d7f: jne    2949df7
    0x2949d81: mov    rdi,r15
    0x2949d84: call   1eb3e70 <GameCore::Pathfinder::Instance::GetInfo() const@plt>
    0x2949d89: mov    edi,eax
    0x2949d8b: call   29455b0 <GameCore::Formation::MoveOptionsToPlacementValidateOptions(unsigned int)>
    0x2949d90: mov    QWORD PTR [rsp+0x60],0x0
    0x2949d99: lea    rsi,[rsp+0x10]
    0x2949d9e: lea    r9,[rsp+0x40]
    0x2949da3: xor    ecx,ecx
    0x2949da5: mov    r8d,0x7fffffff
    0x2949dab: mov    rdi,QWORD PTR [rsp+0x18]
    0x2949db0: mov    edx,eax
    0x2949db2: call   1e26660 <GameCore::Unit::Placement::IsValidLocation(GameCore::Formation::Instance const*, GameCore::PlotCoord const&, unsigned int, GameCore::PlotCoord*, int, std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>)@plt>
    0x2949db7: mov    ebx,eax
    0x2949db9: lea    rdi,[rsp+0x40]
    0x2949dbe: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x2949dc3: test   ebx,ebx
    0x2949dc5: je     2949dff
    0x2949dc7: mov    ebx,DWORD PTR [rbp+0x2c]
    0x2949dca: lea    rsi,[rbp+0x28]
    0x2949dce: lea    r13,[rsp+0x30]
    0x2949dd3: mov    rdi,r13
    0x2949dd6: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2949ddb: lea    rsi,[rsp+0x10]
    0x2949de0: lea    rdx,[rsp+0x28]
    0x2949de5: xor    r9d,r9d
    0x2949de8: mov    rdi,r12
    0x2949deb: mov    ecx,ebx
    0x2949ded: mov    r8,r13
    0x2949df0: call   1ecc200 <GameCore::AI::Planning::Instance::AddReachablePosition(GameCore::PlotCoord const&, GameCore::PlotCoord const&, unsigned int, FixedPointT<8u>, bool)@plt>
    0x2949df5: jmp    2949dff
    0x2949df7: and    ebx,0x4c
    0x2949dfa: cmp    ebx,0x40
    0x2949dfd: je     2949e26
    0x2949dff: mov    rdi,QWORD PTR [rsp+0x20]
    0x2949e04: mov    rdx,rbp
    0x2949e07: mov    ecx,r14d
    0x2949e0a: mov    r9,r15
    0x2949e0d: call   1fb96d8 <GameCore::Formation::Movement::PathNodeAdd(GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*)@plt>
    0x2949e12: mov    eax,0x1
    0x2949e17: add    rsp,0x78
    0x2949e1b: pop    rbx
    0x2949e1c: pop    r12
    0x2949e1e: pop    r13
    0x2949e20: pop    r14
    0x2949e22: pop    r15
    0x2949e24: pop    rbp
    0x2949e25: ret
    0x2949e26: lea    rdi,[rbp+0x50]
    0x2949e2a: call   1ed5820 <GameCore::Pathfinder::WorkingNodeCacheData::GetNumFriendlyUnitsOfType() const@plt>
    0x2949e2f: test   eax,eax
    0x2949e31: je     2949d81
    0x2949e37: mov    rdi,r15
    0x2949e3a: call   1fa0540 <GameCore::Pathfinder::Instance::GetScratchBuffer()@plt>
    0x2949e3f: mov    QWORD PTR [rsp+0x8],rax
    0x2949e44: mov    rax,QWORD PTR [rsp+0x20]
    0x2949e49: mov    rdi,QWORD PTR [rax]
    0x2949e4c: mov    rax,QWORD PTR [rdi]
    0x2949e4f: call   QWORD PTR [rax+0xc0]
    0x2949e55: mov    r13,rax
    0x2949e58: movsx  esi,WORD PTR [rbp+0x30]
    0x2949e5c: movsx  edx,WORD PTR [rbp+0x32]
    0x2949e60: lea    rdi,[rsp+0x38]
    0x2949e65: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2949e6a: mov    rax,QWORD PTR [rsp+0x8]
    0x2949e6f: mov    edx,DWORD PTR [rax+0x24]
    0x2949e72: mov    rdi,r13
    0x2949e75: lea    rsi,[rsp+0x38]
    0x2949e7a: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x2949e7f: mov    r13,rax
    0x2949e82: mov    rdi,r13
    0x2949e85: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x2949e8a: test   eax,eax
    0x2949e8c: je     2949d81
    0x2949e92: mov    rdi,QWORD PTR [rsp+0x18]
    0x2949e97: call   1f9d130 <GameCore::Formation::Instance::GetOwner() const@plt>
    0x2949e9c: mov    DWORD PTR [rsp+0x8],eax
    0x2949ea0: xor    esi,esi
    0x2949ea2: mov    rdi,r13
    0x2949ea5: call   1eabc30 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::operator[](unsigned long) const@plt>
    0x2949eaa: mov    rdi,rax
    0x2949ead: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2949eb2: cmp    ebx,0x40
    0x2949eb5: jne    2949dff
    0x2949ebb: cmp    DWORD PTR [rsp+0x8],eax
    0x2949ebf: je     2949d81
    0x2949ec5: jmp    2949dff
    0x2949eca: mov    rbx,rax
    0x2949ecd: lea    rdi,[rsp+0x40]
    0x2949ed2: call   1f89d70 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Unit::Instance const*, GameCore::Definition::Unit const*)>::~function()@plt>
    0x2949ed7: mov    rdi,rbx
    0x2949eda: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2949ce0);
}

// XP2 pending 0x2949f10
int Movement::BreadthFirstPlanningChildNodeAdd(GameCore::Pathfinder::WorkingNode * pkParent, GameCore::Pathfinder::WorkingNode * pkNode, int data, const void * pointer, GameCore::Pathfinder::Instance * pkFinder, xp2::Specialization<"GameCore::AI::Planning::Instance">) {
    /* XP2 assembly
    0x2949f10: push   rbp
    0x2949f11: push   r15
    0x2949f13: push   r14
    0x2949f15: push   r13
    0x2949f17: push   r12
    0x2949f19: push   rbx
    0x2949f1a: sub    rsp,0x28
    0x2949f1e: mov    r14,r9
    0x2949f21: mov    r12,r8
    0x2949f24: mov    DWORD PTR [rsp+0x4],ecx
    0x2949f28: mov    rbx,rdx
    0x2949f2b: mov    rbp,rsi
    0x2949f2e: mov    r15,rdi
    0x2949f31: mov    rdi,r14
    0x2949f34: call   1e14420 <GameCore::Pathfinder::Instance::GetScratchPointer1()@plt>
    0x2949f39: mov    r13,rax
    0x2949f3c: movsx  esi,WORD PTR [rbx+0x30]
    0x2949f40: movsx  edx,WORD PTR [rbx+0x32]
    0x2949f44: lea    rdi,[rsp+0x18]
    0x2949f49: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2949f4e: test   rbp,rbp
    0x2949f51: je     2949f6f
    0x2949f53: movsx  esi,WORD PTR [rbp+0x30]
    0x2949f57: movsx  edx,WORD PTR [rbp+0x32]
    0x2949f5b: lea    rdi,[rsp+0x10]
    0x2949f60: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2949f65: test   r13,r13
    0x2949f68: jne    2949f87
    0x2949f6a: jmp    294a049
    0x2949f6f: lea    rdi,[rsp+0x10]
    0x2949f74: lea    rsi,[rsp+0x18]
    0x2949f79: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2949f7e: test   r13,r13
    0x2949f81: je     294a049
    0x2949f87: mov    rdi,r13
    0x2949f8a: call   1fb4b70 <GameCore::AI::Planning::Instance::GetsCombatInfo() const@plt>
    0x2949f8f: test   al,al
    0x2949f91: je     294a049
    0x2949f97: mov    rdi,r15
    0x2949f9a: mov    rsi,rbp
    0x2949f9d: mov    rdx,rbx
    0x2949fa0: mov    rcx,r12
    0x2949fa3: mov    r8,r14
    0x2949fa6: call   1dfff50 <GameCore::Formation::Movement::CalculateMovementPoints(GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, void const*, GameCore::Pathfinder::Instance*)@plt>
    0x2949fab: mov    rdi,r14
    0x2949fae: call   1fa0540 <GameCore::Pathfinder::Instance::GetScratchBuffer()@plt>
    0x2949fb3: mov    rbp,rax
    0x2949fb6: mov    rdi,rbp
    0x2949fb9: call   1fa9140 <GameCore::Formation::UnitPathCacheData::GetLastMovementTurns() const@plt>
    0x2949fbe: mov    r15d,eax
    0x2949fc1: lea    r12,[rsp+0x20]
    0x2949fc6: mov    rdi,r12
    0x2949fc9: mov    rsi,rbp
    0x2949fcc: call   1e2e680 <GameCore::Formation::UnitPathCacheData::GetLastMovementRemaining() const@plt>
    0x2949fd1: lea    rsi,[rsp+0x18]
    0x2949fd6: lea    rdx,[rsp+0x10]
    0x2949fdb: mov    r9d,0x1
    0x2949fe1: mov    rdi,r13
    0x2949fe4: mov    ecx,r15d
    0x2949fe7: mov    r8,r12
    0x2949fea: call   1ecc200 <GameCore::AI::Planning::Instance::AddReachablePosition(GameCore::PlotCoord const&, GameCore::PlotCoord const&, unsigned int, FixedPointT<8u>, bool)@plt>
    0x2949fef: cmp    DWORD PTR [rsp+0x4],0x5
    0x2949ff4: je     294a061
    0x2949ff6: mov    rdi,r14
    0x2949ff9: call   1fa0540 <GameCore::Pathfinder::Instance::GetScratchBuffer()@plt>
    0x2949ffe: mov    rbp,rax
    0x294a001: lea    r14,[rsp+0x8]
    0x294a006: mov    rdi,r14
    0x294a009: mov    rsi,rbp
    0x294a00c: call   1e2e680 <GameCore::Formation::UnitPathCacheData::GetLastMovementRemaining() const@plt>
    0x294a011: lea    rdi,[rbx+0x28]
    0x294a015: mov    rsi,r14
    0x294a018: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x294a01d: mov    rdi,rbp
    0x294a020: call   1fa9140 <GameCore::Formation::UnitPathCacheData::GetLastMovementTurns() const@plt>
    0x294a025: mov    DWORD PTR [rbx+0x2c],eax
    0x294a028: lea    r14,[rsp+0x8]
    0x294a02d: mov    rdi,r14
    0x294a030: mov    rsi,rbp
    0x294a033: call   1e137b0 <GameCore::Formation::UnitPathCacheData::GetLastMovementExitCost() const@plt>
    0x294a038: add    rbx,0x20
    0x294a03c: mov    rdi,rbx
    0x294a03f: mov    rsi,r14
    0x294a042: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x294a047: jmp    294a061
    0x294a049: mov    rdi,r15
    0x294a04c: mov    rsi,rbp
    0x294a04f: mov    rdx,rbx
    0x294a052: mov    ecx,DWORD PTR [rsp+0x4]
    0x294a056: mov    r8,r12
    0x294a059: mov    r9,r14
    0x294a05c: call   1fb91a8 <GameCore::Formation::Movement::PathAdd(GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode*, int, void const*, GameCore::Pathfinder::Instance*)@plt>
    0x294a061: mov    eax,0x1
    0x294a066: add    rsp,0x28
    0x294a06a: pop    rbx
    0x294a06b: pop    r12
    0x294a06d: pop    r13
    0x294a06f: pop    r14
    0x294a071: pop    r15
    0x294a073: pop    rbp
    0x294a074: ret
    */
    xp2::unimplemented(0x2949f10);
}

} // namespace xp2::GameCore::Formation
