#include "xp2/GameCore/WorldBuilder/Map/CommandEditRiver.hpp"

namespace xp2::GameCore::WorldBuilder::Map {

// XP2 pending 0x2d5f480
CommandEditRiver::CommandEditRiver(bool bAdd, GameCore::DirectionTypes eSide, GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2d5f480: push   rbp
    0x2d5f481: push   r14
    0x2d5f483: push   rbx
    0x2d5f484: mov    r14d,edx
    0x2d5f487: mov    ebp,esi
    0x2d5f489: mov    rbx,rdi
    0x2d5f48c: mov    esi,0x5
    0x2d5f491: mov    rdx,rcx
    0x2d5f494: call   1e6f9c0 <GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type, GameCore::Map::Plot::Instance*)@plt>
    0x2d5f499: mov    rax,QWORD PTR [rip+0xdbf978]        # 3b1ee18 <vtable for GameCore::WorldBuilder::Map::CommandEditRiver+0x270e0>
    0x2d5f4a0: add    rax,0x10
    0x2d5f4a4: mov    QWORD PTR [rbx],rax
    0x2d5f4a7: mov    DWORD PTR [rbx+0x10],r14d
    0x2d5f4ab: mov    BYTE PTR [rbx+0x14],bpl
    0x2d5f4af: pop    rbx
    0x2d5f4b0: pop    r14
    0x2d5f4b2: pop    rbp
    0x2d5f4b3: ret
    */
    xp2::unimplemented(0x2d5f480);
}

// XP2 pending 0x2d5f4c0
const char * CommandEditRiver::GetName() const {
    /* XP2 assembly
    0x2d5f4c0: lea    rax,[rip+0x22ae8f]        # 2f8a356 <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0xa6>
    0x2d5f4c7: ret
    */
    xp2::unimplemented(0x2d5f4c0);
}

// XP2 pending 0x2d5f4d0
bool CommandEditRiver::CanRedo() const {
    /* XP2 assembly
    0x2d5f4d0: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    xp2::unimplemented(0x2d5f4d0);
}

// XP2 pending 0x2d5f4e0
bool CommandEditRiver::Redo() {
    /* XP2 assembly
    0x2d5f4e0: push   rbp
    0x2d5f4e1: push   r15
    0x2d5f4e3: push   r14
    0x2d5f4e5: push   r13
    0x2d5f4e7: push   r12
    0x2d5f4e9: push   rbx
    0x2d5f4ea: sub    rsp,0x38
    0x2d5f4ee: mov    rbx,rdi
    0x2d5f4f1: call   1e36a30 <GameCore::WorldBuilder::Map::BaseCommand::GetPlot()@plt>
    0x2d5f4f6: mov    r14,rax
    0x2d5f4f9: test   r14,r14
    0x2d5f4fc: je     2d5f567
    0x2d5f4fe: cmp    BYTE PTR [rbx+0x14],0x0
    0x2d5f502: je     2d5f544
    0x2d5f504: xorps  xmm0,xmm0
    0x2d5f507: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d5f50c: mov    QWORD PTR [rsp+0x30],0x0
    0x2d5f515: lea    rdi,[rsp+0x10]
    0x2d5f51a: mov    rsi,r14
    0x2d5f51d: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d5f522: mov    esi,DWORD PTR [rbx+0x10]
    0x2d5f525: lea    rdi,[rsp+0x10]
    0x2d5f52a: lea    rdx,[rsp+0x20]
    0x2d5f52f: call   1f20700 <GameCore::WorldBuilder::Map::CommandEditRiver::CanAddRiver(GameCore::PlotCoord const&, GameCore::DirectionTypes, std::__1::vector<GameCore::PlotCoord, std::__1::allocator<GameCore::PlotCoord> >*)@plt>
    0x2d5f534: test   eax,eax
    0x2d5f536: je     2d5f56e
    0x2d5f538: lea    rdi,[rsp+0x20]
    0x2d5f53d: call   1e091a0 <std::__1::__vector_base<GameCore::PlotCoord, std::__1::allocator<GameCore::PlotCoord> >::~__vector_base()@plt>
    0x2d5f542: jmp    2d5f567
    0x2d5f544: lea    rbp,[rsp+0x20]
    0x2d5f549: mov    rdi,rbp
    0x2d5f54c: mov    rsi,r14
    0x2d5f54f: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d5f554: mov    esi,DWORD PTR [rbx+0x10]
    0x2d5f557: mov    rdi,rbp
    0x2d5f55a: call   1faab10 <GameCore::WorldBuilder::Map::CommandEditRiver::CanRemoveRiver(GameCore::PlotCoord const&, GameCore::DirectionTypes)@plt>
    0x2d5f55f: test   eax,eax
    0x2d5f561: je     2d5f645
    0x2d5f567: xor    eax,eax
    0x2d5f569: jmp    2d5f778
    0x2d5f56e: call   1faa300 <GameCore::Map::River::Manager::Edit()@plt>
    0x2d5f573: mov    r13,rax
    0x2d5f576: call   1e99ca0 <GameCore::Map::Get()@plt>
    0x2d5f57b: mov    r12,rax
    0x2d5f57e: mov    rax,QWORD PTR [rsp+0x28]
    0x2d5f583: sub    rax,QWORD PTR [rsp+0x20]
    0x2d5f588: cmp    rax,0x8
    0x2d5f58c: jne    2d5f6b8
    0x2d5f592: mov    rsi,QWORD PTR [rsp+0x20]
    0x2d5f597: lea    rdi,[rsp+0x10]
    0x2d5f59c: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d5f5a1: mov    ebp,DWORD PTR [rsp+0x10]
    0x2d5f5a5: mov    edx,DWORD PTR [rsp+0x14]
    0x2d5f5a9: mov    rdi,r12
    0x2d5f5ac: mov    esi,ebp
    0x2d5f5ae: call   1f1d4f0 <GameCore::Map::IInstance::GetDirectionToPlot(int, int) const@plt>
    0x2d5f5b3: mov    r15d,eax
    0x2d5f5b6: mov    QWORD PTR [rsp+0x8],r13
    0x2d5f5bb: mov    rdi,r13
    0x2d5f5be: mov    esi,ebp
    0x2d5f5c0: mov    edx,r15d
    0x2d5f5c3: call   1e5b1e0 <GameCore::Map::River::Manager::EditRiverAtEdge(int, GameCore::DirectionTypes)@plt>
    0x2d5f5c8: mov    r13,rax
    0x2d5f5cb: test   r13,r13
    0x2d5f5ce: je     2d5f6b3
    0x2d5f5d4: mov    rdi,r13
    0x2d5f5d7: mov    esi,ebp
    0x2d5f5d9: mov    edx,r15d
    0x2d5f5dc: call   1e033f0 <GameCore::Map::River::Instance::GetRiverEdgeIndex(int, GameCore::DirectionTypes) const@plt>
    0x2d5f5e1: mov    ebp,eax
    0x2d5f5e3: test   ebp,ebp
    0x2d5f5e5: js     2d5f6b3
    0x2d5f5eb: je     2d5f600
    0x2d5f5ed: mov    rdi,r13
    0x2d5f5f0: call   1e0e130 <GameCore::Map::River::Instance::GetEdgeCount() const@plt>
    0x2d5f5f5: add    eax,0xffffffff
    0x2d5f5f8: cmp    ebp,eax
    0x2d5f5fa: jne    2d5f6b3
    0x2d5f600: mov    rdi,r13
    0x2d5f603: call   1eeaf80 <GameCore::Map::River::Instance::GetID() const@plt>
    0x2d5f608: mov    r15d,eax
    0x2d5f60b: mov    rdi,r14
    0x2d5f60e: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2d5f613: mov    edx,DWORD PTR [rbx+0x10]
    0x2d5f616: mov    rdi,r12
    0x2d5f619: mov    esi,eax
    0x2d5f61b: call   1f539e0 <GameCore::Map::IInstance::GetAdjacentPlotIndex(int, GameCore::DirectionTypes) const@plt>
    0x2d5f620: mov    r12d,eax
    0x2d5f623: mov    DWORD PTR [rsp+0x1c],r15d
    0x2d5f628: test   ebp,ebp
    0x2d5f62a: je     2d5f787
    0x2d5f630: mov    rdi,r13
    0x2d5f633: call   1e0e130 <GameCore::Map::River::Instance::GetEdgeCount() const@plt>
    0x2d5f638: mov    r15d,eax
    0x2d5f63b: mov    rbp,QWORD PTR [rsp+0x8]
    0x2d5f640: jmp    2d5f78f
    0x2d5f645: call   1faa300 <GameCore::Map::River::Manager::Edit()@plt>
    0x2d5f64a: mov    r15,rax
    0x2d5f64d: call   1e99ca0 <GameCore::Map::Get()@plt>
    0x2d5f652: mov    rdi,r14
    0x2d5f655: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2d5f65a: mov    r12d,eax
    0x2d5f65d: mov    edx,DWORD PTR [rbx+0x10]
    0x2d5f660: mov    rdi,r15
    0x2d5f663: mov    esi,r12d
    0x2d5f666: call   1f2a5e0 <GameCore::Map::River::Manager::GetRiverAtEdge(int, GameCore::DirectionTypes) const@plt>
    0x2d5f66b: mov    rbp,rax
    0x2d5f66e: test   rbp,rbp
    0x2d5f671: je     2d5f708
    0x2d5f677: mov    r13d,DWORD PTR [rbx+0x10]
    0x2d5f67b: mov    rdi,rbp
    0x2d5f67e: call   1eeaf80 <GameCore::Map::River::Instance::GetID() const@plt>
    0x2d5f683: mov    rdi,r15
    0x2d5f686: mov    esi,r12d
    0x2d5f689: mov    edx,r13d
    0x2d5f68c: mov    ecx,eax
    0x2d5f68e: call   1f0e980 <GameCore::Map::River::Manager::RemoveRiverEdge(int, GameCore::DirectionTypes, int)@plt>
    0x2d5f693: mov    rdi,rbp
    0x2d5f696: call   1e0e130 <GameCore::Map::River::Instance::GetEdgeCount() const@plt>
    0x2d5f69b: test   eax,eax
    0x2d5f69d: jne    2d5f708
    0x2d5f69f: mov    rdi,rbp
    0x2d5f6a2: call   1eeaf80 <GameCore::Map::River::Instance::GetID() const@plt>
    0x2d5f6a7: mov    rdi,r15
    0x2d5f6aa: mov    esi,eax
    0x2d5f6ac: call   1eddda0 <GameCore::Map::River::Manager::RemoveRiver(int)@plt>
    0x2d5f6b1: jmp    2d5f708
    0x2d5f6b3: mov    r13,QWORD PTR [rsp+0x8]
    0x2d5f6b8: mov    rdi,r13
    0x2d5f6bb: call   1efd020 <GameCore::Map::River::Manager::AppendRiver()@plt>
    0x2d5f6c0: test   rax,rax
    0x2d5f6c3: je     2d5f6fe
    0x2d5f6c5: mov    rdi,rax
    0x2d5f6c8: call   1eeaf80 <GameCore::Map::River::Instance::GetID() const@plt>
    0x2d5f6cd: mov    r15d,eax
    0x2d5f6d0: mov    rdi,r14
    0x2d5f6d3: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2d5f6d8: mov    edx,DWORD PTR [rbx+0x10]
    0x2d5f6db: mov    rdi,r12
    0x2d5f6de: mov    esi,eax
    0x2d5f6e0: call   1f539e0 <GameCore::Map::IInstance::GetAdjacentPlotIndex(int, GameCore::DirectionTypes) const@plt>
    0x2d5f6e5: mov    ebp,eax
    0x2d5f6e7: mov    rdi,r14
    0x2d5f6ea: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2d5f6ef: mov    rdi,r13
    0x2d5f6f2: mov    esi,eax
    0x2d5f6f4: mov    edx,ebp
    0x2d5f6f6: mov    ecx,r15d
    0x2d5f6f9: call   1e9dc20 <GameCore::Map::River::Manager::AddRiverEdge(int, int, int)@plt>
    0x2d5f6fe: lea    rdi,[rsp+0x20]
    0x2d5f703: call   1e091a0 <std::__1::__vector_base<GameCore::PlotCoord, std::__1::allocator<GameCore::PlotCoord> >::~__vector_base()@plt>
    0x2d5f708: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d5f70d: mov    rdi,rax
    0x2d5f710: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2d5f715: mov    rbp,rax
    0x2d5f718: cmp    BYTE PTR [rbx+0x14],0x0
    0x2d5f71c: je     2d5f72a
    0x2d5f71e: mov    rdi,rbx
    0x2d5f721: call   1eee540 <GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const@plt>
    0x2d5f726: mov    ecx,eax
    0x2d5f728: jmp    2d5f72f
    0x2d5f72a: mov    ecx,0xffffffff
    0x2d5f72f: mov    eax,DWORD PTR [rbx+0x10]
    0x2d5f732: cmp    eax,0x3
    0x2d5f735: je     2d5f752
    0x2d5f737: cmp    eax,0x2
    0x2d5f73a: je     2d5f763
    0x2d5f73c: cmp    eax,0x1
    0x2d5f73f: jne    2d5f772
    0x2d5f741: movzx  edx,BYTE PTR [rbx+0x14]
    0x2d5f745: mov    rdi,rbp
    0x2d5f748: mov    rsi,r14
    0x2d5f74b: call   1e9e910 <GameCore::Map::Terrain::Builder::SetWOfRiver(GameCore::Map::Plot::Instance*, bool, GameCore::FlowDirectionTypes)@plt>
    0x2d5f750: jmp    2d5f772
    0x2d5f752: movzx  edx,BYTE PTR [rbx+0x14]
    0x2d5f756: mov    rdi,rbp
    0x2d5f759: mov    rsi,r14
    0x2d5f75c: call   1ecdb90 <GameCore::Map::Terrain::Builder::SetNEOfRiver(GameCore::Map::Plot::Instance*, bool, GameCore::FlowDirectionTypes)@plt>
    0x2d5f761: jmp    2d5f772
    0x2d5f763: movzx  edx,BYTE PTR [rbx+0x14]
    0x2d5f767: mov    rdi,rbp
    0x2d5f76a: mov    rsi,r14
    0x2d5f76d: call   1e7fb90 <GameCore::Map::Terrain::Builder::SetNWOfRiver(GameCore::Map::Plot::Instance*, bool, GameCore::FlowDirectionTypes)@plt>
    0x2d5f772: xor    BYTE PTR [rbx+0x14],0x1
    0x2d5f776: mov    al,0x1
    0x2d5f778: add    rsp,0x38
    0x2d5f77c: pop    rbx
    0x2d5f77d: pop    r12
    0x2d5f77f: pop    r13
    0x2d5f781: pop    r14
    0x2d5f783: pop    r15
    0x2d5f785: pop    rbp
    0x2d5f786: ret
    0x2d5f787: xor    r15d,r15d
    0x2d5f78a: mov    rbp,QWORD PTR [rsp+0x8]
    0x2d5f78f: mov    rdi,r14
    0x2d5f792: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2d5f797: mov    rdi,rbp
    0x2d5f79a: mov    esi,eax
    0x2d5f79c: mov    edx,r12d
    0x2d5f79f: mov    ecx,DWORD PTR [rsp+0x1c]
    0x2d5f7a3: mov    r8d,r15d
    0x2d5f7a6: call   1f31e00 <GameCore::Map::River::Manager::InsertRiverEdge(int, int, int, int)@plt>
    0x2d5f7ab: jmp    2d5f6fe
    0x2d5f7b0: jmp    2d5f7c2
    0x2d5f7b2: jmp    2d5f7c2
    0x2d5f7b4: jmp    2d5f7c2
    0x2d5f7b6: jmp    2d5f7c2
    0x2d5f7b8: jmp    2d5f7c2
    0x2d5f7ba: jmp    2d5f7c2
    0x2d5f7bc: jmp    2d5f7c2
    0x2d5f7be: jmp    2d5f7c2
    0x2d5f7c0: jmp    2d5f7c2
    0x2d5f7c2: mov    rbx,rax
    0x2d5f7c5: lea    rdi,[rsp+0x20]
    0x2d5f7ca: call   1e091a0 <std::__1::__vector_base<GameCore::PlotCoord, std::__1::allocator<GameCore::PlotCoord> >::~__vector_base()@plt>
    0x2d5f7cf: mov    rdi,rbx
    0x2d5f7d2: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d5f4e0);
}

// XP2 pending 0x2d5f7e0
xp2::Type<"GameCore::WorldBuilder::Map::CommandEditRiver::ResultCode"> CommandEditRiver::CanAddRiver(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eSide, GameCore::WorldBuilder::Map::EdgeIndices * paNeighboringEdges) {
    /* XP2 assembly
    0x2d5f7e0: push   rbp
    0x2d5f7e1: push   r15
    0x2d5f7e3: push   r14
    0x2d5f7e5: push   r13
    0x2d5f7e7: push   r12
    0x2d5f7e9: push   rbx
    0x2d5f7ea: sub    rsp,0xc8
    0x2d5f7f1: mov    r14,rdx
    0x2d5f7f4: mov    r15d,esi
    0x2d5f7f7: mov    rbp,rdi
    0x2d5f7fa: test   r14,r14
    0x2d5f7fd: je     2d5f806
    0x2d5f7ff: mov    rax,QWORD PTR [r14]
    0x2d5f802: mov    QWORD PTR [r14+0x8],rax
    0x2d5f806: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d5f80b: mov    r12,rax
    0x2d5f80e: lea    rdi,[rsp+0x18]
    0x2d5f813: mov    rsi,r12
    0x2d5f816: mov    rdx,rbp
    0x2d5f819: mov    ecx,r15d
    0x2d5f81c: call   1f6eb70 <GameCore::Map::IInstance::GetAdjacentPlotLocation(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2d5f821: mov    rdi,r12
    0x2d5f824: mov    rsi,rbp
    0x2d5f827: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x2d5f82c: mov    ebx,0x2742d90b
    0x2d5f831: test   al,al
    0x2d5f833: je     2d5fa22
    0x2d5f839: lea    rsi,[rsp+0x18]
    0x2d5f83e: mov    rdi,r12
    0x2d5f841: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x2d5f846: test   al,al
    0x2d5f848: je     2d5fa22
    0x2d5f84e: mov    rax,QWORD PTR [r12]
    0x2d5f852: mov    rdi,r12
    0x2d5f855: mov    rsi,rbp
    0x2d5f858: call   QWORD PTR [rax+0x78]
    0x2d5f85b: mov    rdi,rax
    0x2d5f85e: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x2d5f863: test   al,al
    0x2d5f865: jne    2d5fa22
    0x2d5f86b: mov    rax,QWORD PTR [r12]
    0x2d5f86f: lea    rsi,[rsp+0x18]
    0x2d5f874: mov    rdi,r12
    0x2d5f877: call   QWORD PTR [rax+0x78]
    0x2d5f87a: mov    rdi,rax
    0x2d5f87d: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x2d5f882: test   al,al
    0x2d5f884: jne    2d5fa22
    0x2d5f88a: mov    BYTE PTR [rsp+0xb],0x0
    0x2d5f88f: lea    rbx,[rsp+0x90]
    0x2d5f897: lea    rsi,[rsp+0xb]
    0x2d5f89c: mov    rdi,rbx
    0x2d5f89f: call   2d5fc70 <std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::Map::EdgeNeighborDir)>::function<GameCore::WorldBuilder::Map::CommandEditRiver::CanAddRiver(GameCore::PlotCoord const&, GameCore::DirectionTypes, std::__1::vector<GameCore::PlotCoord, std::__1::allocator<GameCore::PlotCoord> >*)::$_0, void>(GameCore::WorldBuilder::Map::CommandEditRiver::CanAddRiver(GameCore::PlotCoord const&, GameCore::DirectionTypes, std::__1::vector<GameCore::PlotCoord, std::__1::allocator<GameCore::PlotCoord> >*)::$_0)>
    0x2d5f8a4: mov    rdi,r12
    0x2d5f8a7: mov    rsi,rbp
    0x2d5f8aa: mov    edx,r15d
    0x2d5f8ad: mov    rcx,rbx
    0x2d5f8b0: call   1ecf370 <GameCore::Map::IInstance::IterateEdgeEndpoints(GameCore::PlotCoord const&, GameCore::DirectionTypes, std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::Map::EdgeNeighborDir)>) const@plt>
    0x2d5f8b5: lea    rdi,[rsp+0x90]
    0x2d5f8bd: call   1e86270 <std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::Map::EdgeNeighborDir)>::~function()@plt>
    0x2d5f8c2: xorps  xmm0,xmm0
    0x2d5f8c5: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x2d5f8ca: mov    QWORD PTR [rsp+0x30],0x0
    0x2d5f8d3: mov    BYTE PTR [rsp+0xa],0x0
    0x2d5f8d8: lea    rbx,[rsp+0x60]
    0x2d5f8dd: lea    rsi,[rsp+0xa]
    0x2d5f8e2: lea    rdx,[rsp+0x20]
    0x2d5f8e7: mov    rdi,rbx
    0x2d5f8ea: call   2d5fc90 <std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::DirectionTypes, GameCore::Map::EdgeNeighborDir)>::function<GameCore::WorldBuilder::Map::CommandEditRiver::CanAddRiver(GameCore::PlotCoord const&, GameCore::DirectionTypes, std::__1::vector<GameCore::PlotCoord, std::__1::allocator<GameCore::PlotCoord> >*)::$_1, void>(GameCore::WorldBuilder::Map::CommandEditRiver::CanAddRiver(GameCore::PlotCoord const&, GameCore::DirectionTypes, std::__1::vector<GameCore::PlotCoord, std::__1::allocator<GameCore::PlotCoord> >*)::$_1)>
    0x2d5f8ef: mov    rdi,r12
    0x2d5f8f2: mov    rsi,rbp
    0x2d5f8f5: mov    edx,r15d
    0x2d5f8f8: mov    rcx,rbx
    0x2d5f8fb: call   1e89e60 <GameCore::Map::IInstance::IterateEdgeNeighbors(GameCore::PlotCoord const&, GameCore::DirectionTypes, std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::DirectionTypes, GameCore::Map::EdgeNeighborDir)>) const@plt>
    0x2d5f900: lea    rdi,[rsp+0x60]
    0x2d5f905: call   1e253b0 <std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::DirectionTypes, GameCore::Map::EdgeNeighborDir)>::~function()@plt>
    0x2d5f90a: lea    rdi,[rsp+0x40]
    0x2d5f90f: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2d5f914: call   1eb91a0 <GameCore::Map::River::Manager::Get()@plt>
    0x2d5f919: mov    QWORD PTR [rsp+0x38],rax
    0x2d5f91e: mov    rbp,QWORD PTR [rsp+0x20]
    0x2d5f923: mov    r15,QWORD PTR [rsp+0x28]
    0x2d5f928: cmp    rbp,r15
    0x2d5f92b: je     2d5f9d4
    0x2d5f931: lea    r13,[rsp+0x40]
    0x2d5f936: cs nop WORD PTR [rax+rax*1+0x0]
    0x2d5f940: lea    rdi,[rsp+0x10]
    0x2d5f945: mov    rsi,rbp
    0x2d5f948: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2d5f94d: mov    ebx,DWORD PTR [rsp+0x10]
    0x2d5f951: mov    edx,DWORD PTR [rsp+0x14]
    0x2d5f955: mov    rdi,r12
    0x2d5f958: mov    esi,ebx
    0x2d5f95a: call   1f1d4f0 <GameCore::Map::IInstance::GetDirectionToPlot(int, int) const@plt>
    0x2d5f95f: mov    rdi,QWORD PTR [rsp+0x38]
    0x2d5f964: mov    esi,ebx
    0x2d5f966: mov    edx,eax
    0x2d5f968: call   1e07ff0 <GameCore::Map::River::Manager::GetRiverIDAtEdge(int, GameCore::DirectionTypes) const@plt>
    0x2d5f96d: mov    DWORD PTR [rsp+0xc],eax
    0x2d5f971: cmp    eax,0xffffffff
    0x2d5f974: je     2d5f9c7
    0x2d5f976: mov    rdi,r13
    0x2d5f979: call   1ed2ec0 <eastl::vector<int, eastl::allocator>::begin()@plt>
    0x2d5f97e: mov    rbx,rax
    0x2d5f981: mov    rdi,r13
    0x2d5f984: call   1f22de0 <eastl::vector<int, eastl::allocator>::end()@plt>
    0x2d5f989: cmp    rbx,rax
    0x2d5f98c: je     2d5f9ad
    0x2d5f98e: mov    ecx,DWORD PTR [rsp+0xc]
    0x2d5f992: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d5f9a0: cmp    DWORD PTR [rbx],ecx
    0x2d5f9a2: je     2d5f9ad
    0x2d5f9a4: add    rbx,0x4
    0x2d5f9a8: cmp    rax,rbx
    0x2d5f9ab: jne    2d5f9a0
    0x2d5f9ad: mov    rdi,r13
    0x2d5f9b0: call   1f22de0 <eastl::vector<int, eastl::allocator>::end()@plt>
    0x2d5f9b5: cmp    rbx,rax
    0x2d5f9b8: jne    2d5f9c7
    0x2d5f9ba: mov    rdi,r13
    0x2d5f9bd: lea    rsi,[rsp+0xc]
    0x2d5f9c2: call   1f79c30 <eastl::vector<int, eastl::allocator>::push_back(int const&)@plt>
    0x2d5f9c7: add    rbp,0x8
    0x2d5f9cb: cmp    rbp,r15
    0x2d5f9ce: jne    2d5f940
    0x2d5f9d4: lea    rdi,[rsp+0x40]
    0x2d5f9d9: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2d5f9de: mov    ebp,eax
    0x2d5f9e0: test   r14,r14
    0x2d5f9e3: je     2d5f9f2
    0x2d5f9e5: lea    rsi,[rsp+0x20]
    0x2d5f9ea: mov    rdi,r14
    0x2d5f9ed: call   1f230f0 <std::__1::vector<GameCore::PlotCoord, std::__1::allocator<GameCore::PlotCoord> >::__move_assign(std::__1::vector<GameCore::PlotCoord, std::__1::allocator<GameCore::PlotCoord> >&, std::__1::integral_constant<bool, true>)@plt>
    0x2d5f9f2: mov    ebx,0x7a844518
    0x2d5f9f7: cmp    ebp,0x1
    0x2d5f9fa: ja     2d5fa0e
    0x2d5f9fc: mov    al,BYTE PTR [rsp+0xa]
    0x2d5fa00: xor    ecx,ecx
    0x2d5fa02: or     al,BYTE PTR [rsp+0xb]
    0x2d5fa06: mov    ebx,0x5421d2a8
    0x2d5fa0b: cmovne ebx,ecx
    0x2d5fa0e: lea    rdi,[rsp+0x40]
    0x2d5fa13: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d5fa18: lea    rdi,[rsp+0x20]
    0x2d5fa1d: call   1e091a0 <std::__1::__vector_base<GameCore::PlotCoord, std::__1::allocator<GameCore::PlotCoord> >::~__vector_base()@plt>
    0x2d5fa22: mov    eax,ebx
    0x2d5fa24: add    rsp,0xc8
    0x2d5fa2b: pop    rbx
    0x2d5fa2c: pop    r12
    0x2d5fa2e: pop    r13
    0x2d5fa30: pop    r14
    0x2d5fa32: pop    r15
    0x2d5fa34: pop    rbp
    0x2d5fa35: ret
    0x2d5fa36: jmp    2d5fa66
    0x2d5fa38: mov    rbx,rax
    0x2d5fa3b: jmp    2d5fa73
    0x2d5fa3d: mov    rbx,rax
    0x2d5fa40: lea    rdi,[rsp+0x60]
    0x2d5fa45: call   1e253b0 <std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::DirectionTypes, GameCore::Map::EdgeNeighborDir)>::~function()@plt>
    0x2d5fa4a: jmp    2d5fa73
    0x2d5fa4c: mov    rbx,rax
    0x2d5fa4f: lea    rdi,[rsp+0x90]
    0x2d5fa57: call   1e86270 <std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::Map::EdgeNeighborDir)>::~function()@plt>
    0x2d5fa5c: mov    rdi,rbx
    0x2d5fa5f: call   1f76d40 <_Unwind_Resume@plt>
    0x2d5fa64: jmp    2d5fa66
    0x2d5fa66: mov    rbx,rax
    0x2d5fa69: lea    rdi,[rsp+0x40]
    0x2d5fa6e: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d5fa73: lea    rdi,[rsp+0x20]
    0x2d5fa78: call   1e091a0 <std::__1::__vector_base<GameCore::PlotCoord, std::__1::allocator<GameCore::PlotCoord> >::~__vector_base()@plt>
    0x2d5fa7d: mov    rdi,rbx
    0x2d5fa80: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d5f7e0);
}

// XP2 pending 0x2d5fa90
xp2::Type<"GameCore::WorldBuilder::Map::CommandEditRiver::ResultCode"> CommandEditRiver::CanRemoveRiver(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eSide) {
    /* XP2 assembly
    0x2d5fa90: push   rbp
    0x2d5fa91: push   r14
    0x2d5fa93: push   rbx
    0x2d5fa94: mov    r14d,esi
    0x2d5fa97: mov    rbx,rdi
    0x2d5fa9a: call   1e99ca0 <GameCore::Map::Get()@plt>
    0x2d5fa9f: mov    rbp,rax
    0x2d5faa2: mov    rdi,rbp
    0x2d5faa5: mov    rsi,rbx
    0x2d5faa8: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x2d5faad: mov    rdi,rbp
    0x2d5fab0: mov    esi,eax
    0x2d5fab2: mov    edx,r14d
    0x2d5fab5: call   1ecbe10 <GameCore::WorldBuilder::Rivers::SplitsRiverFromMouth(GameCore::Map::Instance const&, int, GameCore::DirectionTypes)@plt>
    0x2d5faba: xor    ecx,ecx
    0x2d5fabc: test   al,al
    0x2d5fabe: mov    eax,0x946152bb
    0x2d5fac3: cmove  eax,ecx
    0x2d5fac6: pop    rbx
    0x2d5fac7: pop    r14
    0x2d5fac9: pop    rbp
    0x2d5faca: ret
    */
    xp2::unimplemented(0x2d5fa90);
}

// XP2 pending 0x2d5fad0
GameCore::FlowDirectionTypes CommandEditRiver::GetFlowDirection() const {
    /* XP2 assembly
    0x2d5fad0: push   rbp
    0x2d5fad1: push   r15
    0x2d5fad3: push   r14
    0x2d5fad5: push   r12
    0x2d5fad7: push   rbx
    0x2d5fad8: sub    rsp,0x70
    0x2d5fadc: mov    r12,rdi
    0x2d5fadf: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d5fae4: mov    r14,rax
    0x2d5fae7: mov    rdi,r12
    0x2d5faea: call   1f73180 <GameCore::WorldBuilder::Map::BaseCommand::GetPlot() const@plt>
    0x2d5faef: mov    r15,rax
    0x2d5faf2: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x2d5fafa: mov    ebp,DWORD PTR [r12+0x10]
    0x2d5faff: lea    rbx,[rsp+0x40]
    0x2d5fb04: lea    rsi,[rsp+0xc]
    0x2d5fb09: mov    rdi,rbx
    0x2d5fb0c: call   2d5fcb0 <std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::Map::EdgeNeighborDir)>::function<GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_2, void>(GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_2)>
    0x2d5fb11: mov    rdi,r14
    0x2d5fb14: mov    rsi,r15
    0x2d5fb17: mov    edx,ebp
    0x2d5fb19: mov    rcx,rbx
    0x2d5fb1c: call   1f2bde0 <GameCore::Map::IInstance::IterateEdgeEndpoints(GameCore::Map::Plot::Instance const*, GameCore::DirectionTypes, std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::Map::EdgeNeighborDir)>) const@plt>
    0x2d5fb21: lea    rdi,[rsp+0x40]
    0x2d5fb26: call   1e86270 <std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::Map::EdgeNeighborDir)>::~function()@plt>
    0x2d5fb2b: mov    ecx,DWORD PTR [rsp+0xc]
    0x2d5fb2f: lea    eax,[rcx+0x1]
    0x2d5fb32: cmp    eax,0x8
    0x2d5fb35: ja     2d5fbbb
    0x2d5fb3b: lea    rdx,[rip+0x22a06e]        # 2f89bb0 <typeinfo name for GameCore::WorldBuilder::District::PillagedHandler+0xa0>
    0x2d5fb42: movsxd rax,DWORD PTR [rdx+rax*4]
    0x2d5fb46: add    rax,rdx
    0x2d5fb49: jmp    rax
    0x2d5fb4b: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x2d5fb53: mov    ebx,DWORD PTR [r12+0x10]
    0x2d5fb58: lea    rbp,[rsp+0x10]
    0x2d5fb5d: lea    rsi,[rsp+0x8]
    0x2d5fb62: mov    rdi,rbp
    0x2d5fb65: call   2d5fcd0 <std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::DirectionTypes, GameCore::Map::EdgeNeighborDir)>::function<GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3, void>(GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3)>
    0x2d5fb6a: mov    rdi,r14
    0x2d5fb6d: mov    rsi,r15
    0x2d5fb70: mov    edx,ebx
    0x2d5fb72: mov    rcx,rbp
    0x2d5fb75: call   1dffcf0 <GameCore::Map::IInstance::IterateEdgeNeighbors(GameCore::Map::Plot::Instance const*, GameCore::DirectionTypes, std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::DirectionTypes, GameCore::Map::EdgeNeighborDir)>) const@plt>
    0x2d5fb7a: lea    rdi,[rsp+0x10]
    0x2d5fb7f: call   1e253b0 <std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::DirectionTypes, GameCore::Map::EdgeNeighborDir)>::~function()@plt>
    0x2d5fb84: mov    eax,DWORD PTR [rsp+0x8]
    0x2d5fb88: mov    edx,DWORD PTR [r12+0x10]
    0x2d5fb8d: cmp    eax,0xffffffff
    0x2d5fb90: je     2d5fbd7
    0x2d5fb92: cmp    edx,0x1
    0x2d5fb95: je     2d5fbf3
    0x2d5fb97: cmp    edx,0x2
    0x2d5fb9a: je     2d5fc13
    0x2d5fb9c: mov    ecx,0xffffffff
    0x2d5fba1: cmp    edx,0x3
    0x2d5fba4: jne    2d5fc04
    0x2d5fba6: mov    ecx,0x5
    0x2d5fbab: test   eax,eax
    0x2d5fbad: je     2d5fc04
    0x2d5fbaf: cmp    eax,0x6
    0x2d5fbb2: je     2d5fc04
    0x2d5fbb4: mov    ecx,0x2
    0x2d5fbb9: jmp    2d5fc04
    0x2d5fbbb: mov    ecx,0xffffffff
    0x2d5fbc0: jmp    2d5fc04
    0x2d5fbc2: mov    ecx,0x4
    0x2d5fbc7: jmp    2d5fc04
    0x2d5fbc9: mov    ecx,0x1
    0x2d5fbce: jmp    2d5fc04
    0x2d5fbd0: mov    ecx,0x5
    0x2d5fbd5: jmp    2d5fc04
    0x2d5fbd7: add    edx,0xffffffff
    0x2d5fbda: mov    ecx,0xffffffff
    0x2d5fbdf: cmp    edx,0x2
    0x2d5fbe2: ja     2d5fc04
    0x2d5fbe4: movsxd rax,edx
    0x2d5fbe7: lea    rcx,[rip+0x22a70e]        # 2f8a2fc <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x4c>
    0x2d5fbee: mov    ecx,DWORD PTR [rcx+rax*4]
    0x2d5fbf1: jmp    2d5fc04
    0x2d5fbf3: xor    ecx,ecx
    0x2d5fbf5: cmp    eax,0x1
    0x2d5fbf8: je     2d5fc04
    0x2d5fbfa: cmp    eax,0x7
    0x2d5fbfd: je     2d5fc04
    0x2d5fbff: mov    ecx,0x3
    0x2d5fc04: mov    eax,ecx
    0x2d5fc06: add    rsp,0x70
    0x2d5fc0a: pop    rbx
    0x2d5fc0b: pop    r12
    0x2d5fc0d: pop    r14
    0x2d5fc0f: pop    r15
    0x2d5fc11: pop    rbp
    0x2d5fc12: ret
    0x2d5fc13: or     eax,0x2
    0x2d5fc16: xor    ecx,ecx
    0x2d5fc18: cmp    eax,0x2
    0x2d5fc1b: setne  cl
    0x2d5fc1e: lea    ecx,[rcx+rcx*2]
    0x2d5fc21: add    ecx,0x1
    0x2d5fc24: jmp    2d5fc04
    0x2d5fc26: mov    rbx,rax
    0x2d5fc29: lea    rdi,[rsp+0x10]
    0x2d5fc2e: call   1e253b0 <std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::DirectionTypes, GameCore::Map::EdgeNeighborDir)>::~function()@plt>
    0x2d5fc33: mov    rdi,rbx
    0x2d5fc36: call   1f76d40 <_Unwind_Resume@plt>
    0x2d5fc3b: mov    rbx,rax
    0x2d5fc3e: lea    rdi,[rsp+0x40]
    0x2d5fc43: call   1e86270 <std::__1::function<void (GameCore::Map::Plot::Instance const*, GameCore::Map::EdgeNeighborDir)>::~function()@plt>
    0x2d5fc48: mov    rdi,rbx
    0x2d5fc4b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d5fad0);
}

// XP2 pending 0x2d5fc50
bool CommandEditRiver::CanUndo() const {
    /* XP2 assembly
    0x2d5fc50: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    xp2::unimplemented(0x2d5fc50);
}

// XP2 pending 0x2d5fc60
bool CommandEditRiver::Undo() {
    /* XP2 assembly
    0x2d5fc60: mov    rax,QWORD PTR [rdi]
    0x2d5fc63: jmp    QWORD PTR [rax+0x38]
    */
    xp2::unimplemented(0x2d5fc60);
}

// XP2 pending 0x2d62280
CommandEditRiver::~CommandEditRiver() {
    /* XP2 assembly
    0x2d62280: push   rbx
    0x2d62281: mov    rbx,rdi
    0x2d62284: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d62289: mov    rdi,rbx
    0x2d6228c: pop    rbx
    0x2d6228d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d62280);
}

// XP2 pending 0x2d622a0
unsigned int CommandEditRiver::GetType() const {
    /* XP2 assembly
    0x2d622a0: mov    eax,0x29ac508a
    0x2d622a5: ret
    */
    xp2::unimplemented(0x2d622a0);
}

} // namespace xp2::GameCore::WorldBuilder::Map
