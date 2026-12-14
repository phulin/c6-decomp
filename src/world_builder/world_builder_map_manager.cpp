
#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::BaseCommand
// XP2 pending 0x2d62310
GameCore::WorldBuilder::Map::BaseCommand::~BaseCommand() {
    /* XP2 assembly
    0x2d62310: ud2
    */
    throw "TODO: reconstruct 0x2d62310";
}
// XP2 pending 0x2d5eb00
GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type eType, int iPlotIndex) {
    /* XP2 assembly
    0x2d5eb00: push   rbp
    0x2d5eb01: push   r14
    0x2d5eb03: push   rbx
    0x2d5eb04: mov    r14d,edx
    0x2d5eb07: mov    ebp,esi
    0x2d5eb09: mov    rbx,rdi
    0x2d5eb0c: call   1f2b5e0 <GameCore::WorldBuilder::Command::Instance::Instance()@plt>
    0x2d5eb11: mov    rax,QWORD PTR [rip+0xdadb60]        # 3b0c678 <vtable for GameCore::WorldBuilder::Map::BaseCommand+0x14b50>
    0x2d5eb18: add    rax,0x10
    0x2d5eb1c: mov    QWORD PTR [rbx],rax
    0x2d5eb1f: mov    DWORD PTR [rbx+0x8],ebp
    0x2d5eb22: mov    DWORD PTR [rbx+0xc],r14d
    0x2d5eb26: pop    rbx
    0x2d5eb27: pop    r14
    0x2d5eb29: pop    rbp
    0x2d5eb2a: ret
    */
    throw "TODO: reconstruct 0x2d5eb00";
}
// XP2 pending 0x2d5eb30
GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type eType, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d5eb30: push   rbp
    0x2d5eb31: push   r14
    0x2d5eb33: push   rbx
    0x2d5eb34: mov    rbx,rdx
    0x2d5eb37: mov    r14d,esi
    0x2d5eb3a: mov    rbp,rdi
    0x2d5eb3d: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d5eb42: mov    rdi,rax
    0x2d5eb45: mov    rsi,rbx
    0x2d5eb48: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x2d5eb4d: mov    rdi,rbp
    0x2d5eb50: mov    esi,r14d
    0x2d5eb53: mov    edx,eax
    0x2d5eb55: pop    rbx
    0x2d5eb56: pop    r14
    0x2d5eb58: pop    rbp
    0x2d5eb59: jmp    1e9e9d0 <GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type, int)@plt>
    */
    throw "TODO: reconstruct 0x2d5eb30";
}
// XP2 pending 0x2d5eb60
GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type eType, GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2d5eb60: push   rbp
    0x2d5eb61: push   rbx
    0x2d5eb62: push   rax
    0x2d5eb63: mov    ebp,esi
    0x2d5eb65: mov    rbx,rdi
    0x2d5eb68: test   rdx,rdx
    0x2d5eb6b: je     2d5eb79
    0x2d5eb6d: mov    rdi,rdx
    0x2d5eb70: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2d5eb75: mov    edx,eax
    0x2d5eb77: jmp    2d5eb7e
    0x2d5eb79: mov    edx,0xffffffff
    0x2d5eb7e: mov    rdi,rbx
    0x2d5eb81: mov    esi,ebp
    0x2d5eb83: add    rsp,0x8
    0x2d5eb87: pop    rbx
    0x2d5eb88: pop    rbp
    0x2d5eb89: jmp    1e9e9d0 <GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type, int)@plt>
    */
    throw "TODO: reconstruct 0x2d5eb60";
}
// XP2 pending 0x2d5eb90
GameCore::Map::Plot::Instance * GameCore::WorldBuilder::Map::BaseCommand::GetPlot() {
    /* XP2 assembly
    0x2d5eb90: push   rbx
    0x2d5eb91: mov    rbx,rdi
    0x2d5eb94: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d5eb99: mov    rcx,QWORD PTR [rax]
    0x2d5eb9c: mov    rcx,QWORD PTR [rcx+0x40]
    0x2d5eba0: mov    esi,DWORD PTR [rbx+0xc]
    0x2d5eba3: mov    rdi,rax
    0x2d5eba6: pop    rbx
    0x2d5eba7: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d5eb90";
}
// XP2 pending 0x2d5ebb0
const GameCore::Map::Plot::Instance * GameCore::WorldBuilder::Map::BaseCommand::GetPlot() const {
    /* XP2 assembly
    0x2d5ebb0: push   rbx
    0x2d5ebb1: mov    rbx,rdi
    0x2d5ebb4: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d5ebb9: mov    rcx,QWORD PTR [rax]
    0x2d5ebbc: mov    rcx,QWORD PTR [rcx+0x48]
    0x2d5ebc0: mov    esi,DWORD PTR [rbx+0xc]
    0x2d5ebc3: mov    rdi,rax
    0x2d5ebc6: pop    rbx
    0x2d5ebc7: jmp    rcx
    */
    throw "TODO: reconstruct 0x2d5ebb0";
}
// XP2 pending 0x2d5ebd0
bool GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const {
    /* XP2 assembly
    0x2d5ebd0: push   rbx
    0x2d5ebd1: mov    rbx,rdi
    0x2d5ebd4: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d5ebd9: mov    rcx,QWORD PTR [rax]
    0x2d5ebdc: mov    esi,DWORD PTR [rbx+0xc]
    0x2d5ebdf: mov    rdi,rax
    0x2d5ebe2: call   QWORD PTR [rcx+0x48]
    0x2d5ebe5: test   rax,rax
    0x2d5ebe8: setne  al
    0x2d5ebeb: pop    rbx
    0x2d5ebec: ret
    */
    throw "TODO: reconstruct 0x2d5ebd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::CommandEditCliff
// XP2 pending 0x2d622b0
GameCore::WorldBuilder::Map::CommandEditCliff::~CommandEditCliff() {
    /* XP2 assembly
    0x2d622b0: push   rbx
    0x2d622b1: mov    rbx,rdi
    0x2d622b4: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d622b9: mov    rdi,rbx
    0x2d622bc: pop    rbx
    0x2d622bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d622b0";
}
// XP2 pending 0x2d5fcf0
GameCore::WorldBuilder::Map::CommandEditCliff::CommandEditCliff(bool bAdd, GameCore::DirectionTypes eSide, GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2d5fcf0: push   rbp
    0x2d5fcf1: push   r14
    0x2d5fcf3: push   rbx
    0x2d5fcf4: mov    r14d,edx
    0x2d5fcf7: mov    ebp,esi
    0x2d5fcf9: mov    rbx,rdi
    0x2d5fcfc: mov    esi,0x6
    0x2d5fd01: mov    rdx,rcx
    0x2d5fd04: call   1e6f9c0 <GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type, GameCore::Map::Plot::Instance*)@plt>
    0x2d5fd09: mov    rax,QWORD PTR [rip+0xdbda50]        # 3b1d760 <vtable for GameCore::WorldBuilder::Map::CommandEditCliff+0x259d0>
    0x2d5fd10: add    rax,0x10
    0x2d5fd14: mov    QWORD PTR [rbx],rax
    0x2d5fd17: mov    DWORD PTR [rbx+0x10],r14d
    0x2d5fd1b: mov    BYTE PTR [rbx+0x14],bpl
    0x2d5fd1f: pop    rbx
    0x2d5fd20: pop    r14
    0x2d5fd22: pop    rbp
    0x2d5fd23: ret
    */
    throw "TODO: reconstruct 0x2d5fcf0";
}
// XP2 pending 0x2d622d0
uint GameCore::WorldBuilder::Map::CommandEditCliff::GetType() const {
    /* XP2 assembly
    0x2d622d0: mov    eax,0x389d71b2
    0x2d622d5: ret
    */
    throw "TODO: reconstruct 0x2d622d0";
}
// XP2 pending 0x2d5fd30
const char * GameCore::WorldBuilder::Map::CommandEditCliff::GetName() const {
    /* XP2 assembly
    0x2d5fd30: lea    rax,[rip+0x22a62a]        # 2f8a361 <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0xb1>
    0x2d5fd37: ret
    */
    throw "TODO: reconstruct 0x2d5fd30";
}
// XP2 pending 0x2d5fdd0
bool GameCore::WorldBuilder::Map::CommandEditCliff::CanUndo() const {
    /* XP2 assembly
    0x2d5fdd0: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    throw "TODO: reconstruct 0x2d5fdd0";
}
// XP2 pending 0x2d5fde0
bool GameCore::WorldBuilder::Map::CommandEditCliff::Undo() {
    /* XP2 assembly
    0x2d5fde0: mov    rax,QWORD PTR [rdi]
    0x2d5fde3: jmp    QWORD PTR [rax+0x38]
    */
    throw "TODO: reconstruct 0x2d5fde0";
}
// XP2 pending 0x2d5fd40
bool GameCore::WorldBuilder::Map::CommandEditCliff::CanRedo() const {
    /* XP2 assembly
    0x2d5fd40: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    throw "TODO: reconstruct 0x2d5fd40";
}
// XP2 pending 0x2d5fd50
bool GameCore::WorldBuilder::Map::CommandEditCliff::Redo() {
    /* XP2 assembly
    0x2d5fd50: push   r14
    0x2d5fd52: push   rbx
    0x2d5fd53: push   rax
    0x2d5fd54: mov    rbx,rdi
    0x2d5fd57: call   1e36a30 <GameCore::WorldBuilder::Map::BaseCommand::GetPlot()@plt>
    0x2d5fd5c: mov    r14,rax
    0x2d5fd5f: test   r14,r14
    0x2d5fd62: je     2d5fd94
    0x2d5fd64: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d5fd69: mov    rdi,rax
    0x2d5fd6c: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2d5fd71: mov    ecx,DWORD PTR [rbx+0x10]
    0x2d5fd74: cmp    ecx,0x3
    0x2d5fd77: je     2d5fd98
    0x2d5fd79: cmp    ecx,0x2
    0x2d5fd7c: je     2d5fda9
    0x2d5fd7e: cmp    ecx,0x1
    0x2d5fd81: jne    2d5fdb8
    0x2d5fd83: movzx  edx,BYTE PTR [rbx+0x14]
    0x2d5fd87: mov    rdi,rax
    0x2d5fd8a: mov    rsi,r14
    0x2d5fd8d: call   1ec8a00 <GameCore::Map::Terrain::Builder::SetWOfCliff(GameCore::Map::Plot::Instance*, bool)@plt>
    0x2d5fd92: jmp    2d5fdb8
    0x2d5fd94: xor    eax,eax
    0x2d5fd96: jmp    2d5fdbe
    0x2d5fd98: movzx  edx,BYTE PTR [rbx+0x14]
    0x2d5fd9c: mov    rdi,rax
    0x2d5fd9f: mov    rsi,r14
    0x2d5fda2: call   1e22a30 <GameCore::Map::Terrain::Builder::SetNEOfCliff(GameCore::Map::Plot::Instance*, bool)@plt>
    0x2d5fda7: jmp    2d5fdb8
    0x2d5fda9: movzx  edx,BYTE PTR [rbx+0x14]
    0x2d5fdad: mov    rdi,rax
    0x2d5fdb0: mov    rsi,r14
    0x2d5fdb3: call   1e29830 <GameCore::Map::Terrain::Builder::SetNWOfCliff(GameCore::Map::Plot::Instance*, bool)@plt>
    0x2d5fdb8: xor    BYTE PTR [rbx+0x14],0x1
    0x2d5fdbc: mov    al,0x1
    0x2d5fdbe: add    rsp,0x8
    0x2d5fdc2: pop    rbx
    0x2d5fdc3: pop    r14
    0x2d5fdc5: ret
    */
    throw "TODO: reconstruct 0x2d5fd50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::CommandEditRiver
// XP2 pending 0x2d62280
GameCore::WorldBuilder::Map::CommandEditRiver::~CommandEditRiver() {
    /* XP2 assembly
    0x2d62280: push   rbx
    0x2d62281: mov    rbx,rdi
    0x2d62284: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d62289: mov    rdi,rbx
    0x2d6228c: pop    rbx
    0x2d6228d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d62280";
}
// XP2 pending 0x2d5f480
GameCore::WorldBuilder::Map::CommandEditRiver::CommandEditRiver(bool bAdd, GameCore::DirectionTypes eSide, GameCore::Map::Plot::Instance * pkPlot) {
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
    throw "TODO: reconstruct 0x2d5f480";
}
// XP2 pending 0x2d622a0
uint GameCore::WorldBuilder::Map::CommandEditRiver::GetType() const {
    /* XP2 assembly
    0x2d622a0: mov    eax,0x29ac508a
    0x2d622a5: ret
    */
    throw "TODO: reconstruct 0x2d622a0";
}
// XP2 pending 0x2d5f4c0
const char * GameCore::WorldBuilder::Map::CommandEditRiver::GetName() const {
    /* XP2 assembly
    0x2d5f4c0: lea    rax,[rip+0x22ae8f]        # 2f8a356 <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0xa6>
    0x2d5f4c7: ret
    */
    throw "TODO: reconstruct 0x2d5f4c0";
}
// XP2 pending 0x2d5fc50
bool GameCore::WorldBuilder::Map::CommandEditRiver::CanUndo() const {
    /* XP2 assembly
    0x2d5fc50: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    throw "TODO: reconstruct 0x2d5fc50";
}
// XP2 pending 0x2d5fc60
bool GameCore::WorldBuilder::Map::CommandEditRiver::Undo() {
    /* XP2 assembly
    0x2d5fc60: mov    rax,QWORD PTR [rdi]
    0x2d5fc63: jmp    QWORD PTR [rax+0x38]
    */
    throw "TODO: reconstruct 0x2d5fc60";
}
// XP2 pending 0x2d5f4d0
bool GameCore::WorldBuilder::Map::CommandEditRiver::CanRedo() const {
    /* XP2 assembly
    0x2d5f4d0: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    throw "TODO: reconstruct 0x2d5f4d0";
}
// XP2 pending 0x2d5f4e0
bool GameCore::WorldBuilder::Map::CommandEditRiver::Redo() {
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
    throw "TODO: reconstruct 0x2d5f4e0";
}
// XP2 pending 0x2d5f7e0
GameCore::WorldBuilder::Map::CommandEditRiver::ResultCode GameCore::WorldBuilder::Map::CommandEditRiver::CanAddRiver(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eSide, GameCore::WorldBuilder::Map::EdgeIndices * paNeighboringEdges) {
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
    throw "TODO: reconstruct 0x2d5f7e0";
}
// XP2 pending 0x2d5fa90
GameCore::WorldBuilder::Map::CommandEditRiver::ResultCode GameCore::WorldBuilder::Map::CommandEditRiver::CanRemoveRiver(const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eSide) {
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
    throw "TODO: reconstruct 0x2d5fa90";
}
// XP2 pending 0x2d5fad0
GameCore::FlowDirectionTypes GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const {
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
    throw "TODO: reconstruct 0x2d5fad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::CommandSetFeature
// XP2 pending 0x2d62190
GameCore::WorldBuilder::Map::CommandSetFeature::~CommandSetFeature() {
    /* XP2 assembly
    0x2d62190: push   rbx
    0x2d62191: mov    rbx,rdi
    0x2d62194: mov    rax,QWORD PTR [rip+0xdb700d]        # 3b191a8 <vtable for GameCore::WorldBuilder::Map::CommandSetFeature+0x215d0>
    0x2d6219b: add    rax,0x10
    0x2d6219f: mov    QWORD PTR [rbx],rax
    0x2d621a2: lea    rdi,[rbx+0x38]
    0x2d621a6: call   1f093e0 <eastl::vector<GameCore::TerrainTypes, eastl::allocator>::~vector()@plt>
    0x2d621ab: lea    rdi,[rbx+0x18]
    0x2d621af: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d621b4: mov    rdi,rbx
    0x2d621b7: pop    rbx
    0x2d621b8: jmp    1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    */
    throw "TODO: reconstruct 0x2d62190";
}
// XP2 pending 0x2d621c0
GameCore::WorldBuilder::Map::CommandSetFeature::~CommandSetFeature() {
    /* XP2 assembly
    0x2d621c0: push   rbx
    0x2d621c1: mov    rbx,rdi
    0x2d621c4: call   1ea3cc0 <GameCore::WorldBuilder::Map::CommandSetFeature::~CommandSetFeature()@plt>
    0x2d621c9: mov    rdi,rbx
    0x2d621cc: pop    rbx
    0x2d621cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d621c0";
}
// XP2 pending 0x2d621e0
uint GameCore::WorldBuilder::Map::CommandSetFeature::GetType() const {
    /* XP2 assembly
    0x2d621e0: mov    eax,0xe925fc8c
    0x2d621e5: ret
    */
    throw "TODO: reconstruct 0x2d621e0";
}
// XP2 pending 0x2d5edc0
GameCore::WorldBuilder::Map::CommandSetFeature::CommandSetFeature(GameCore::FeatureTypes eFeatureType, GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2d5edc0: push   rbp
    0x2d5edc1: push   r15
    0x2d5edc3: push   r14
    0x2d5edc5: push   rbx
    0x2d5edc6: push   rax
    0x2d5edc7: mov    ebp,esi
    0x2d5edc9: mov    rbx,rdi
    0x2d5edcc: mov    esi,0x2
    0x2d5edd1: call   1e6f9c0 <GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type, GameCore::Map::Plot::Instance*)@plt>
    0x2d5edd6: mov    rax,QWORD PTR [rip+0xdba3cb]        # 3b191a8 <vtable for GameCore::WorldBuilder::Map::CommandSetFeature+0x215d0>
    0x2d5eddd: add    rax,0x10
    0x2d5ede1: mov    QWORD PTR [rbx],rax
    0x2d5ede4: mov    DWORD PTR [rbx+0x10],ebp
    0x2d5ede7: mov    DWORD PTR [rbx+0x14],0xffffffff
    0x2d5edee: lea    r14,[rbx+0x18]
    0x2d5edf2: mov    rdi,r14
    0x2d5edf5: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2d5edfa: lea    rdi,[rbx+0x38]
    0x2d5edfe: call   1f98650 <eastl::vector<GameCore::TerrainTypes, eastl::allocator>::vector()@plt>
    0x2d5ee03: mov    QWORD PTR [rbx+0x58],0xffffffffffffffff
    0x2d5ee0b: add    rsp,0x8
    0x2d5ee0f: pop    rbx
    0x2d5ee10: pop    r14
    0x2d5ee12: pop    r15
    0x2d5ee14: pop    rbp
    0x2d5ee15: ret
    0x2d5ee16: mov    r15,rax
    0x2d5ee19: mov    rdi,r14
    0x2d5ee1c: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d5ee21: jmp    2d5ee26
    0x2d5ee23: mov    r15,rax
    0x2d5ee26: mov    rdi,rbx
    0x2d5ee29: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d5ee2e: mov    rdi,r15
    0x2d5ee31: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d5edc0";
}
// XP2 pending 0x2d5ee40
GameCore::WorldBuilder::Map::CommandSetFeature::CommandSetFeature(GameCore::FeatureTypes eFeatureType, GameCore::DirectionTypes eDirection, GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2d5ee40: push   rbp
    0x2d5ee41: push   r15
    0x2d5ee43: push   r14
    0x2d5ee45: push   rbx
    0x2d5ee46: push   rax
    0x2d5ee47: mov    r14d,edx
    0x2d5ee4a: mov    ebp,esi
    0x2d5ee4c: mov    rbx,rdi
    0x2d5ee4f: mov    esi,0x2
    0x2d5ee54: mov    rdx,rcx
    0x2d5ee57: call   1e6f9c0 <GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type, GameCore::Map::Plot::Instance*)@plt>
    0x2d5ee5c: mov    rax,QWORD PTR [rip+0xdba345]        # 3b191a8 <vtable for GameCore::WorldBuilder::Map::CommandSetFeature+0x215d0>
    0x2d5ee63: add    rax,0x10
    0x2d5ee67: mov    QWORD PTR [rbx],rax
    0x2d5ee6a: mov    DWORD PTR [rbx+0x10],ebp
    0x2d5ee6d: mov    DWORD PTR [rbx+0x14],r14d
    0x2d5ee71: lea    r14,[rbx+0x18]
    0x2d5ee75: mov    rdi,r14
    0x2d5ee78: call   1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    0x2d5ee7d: lea    rdi,[rbx+0x38]
    0x2d5ee81: call   1f98650 <eastl::vector<GameCore::TerrainTypes, eastl::allocator>::vector()@plt>
    0x2d5ee86: mov    QWORD PTR [rbx+0x58],0xffffffffffffffff
    0x2d5ee8e: add    rsp,0x8
    0x2d5ee92: pop    rbx
    0x2d5ee93: pop    r14
    0x2d5ee95: pop    r15
    0x2d5ee97: pop    rbp
    0x2d5ee98: ret
    0x2d5ee99: mov    r15,rax
    0x2d5ee9c: mov    rdi,r14
    0x2d5ee9f: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2d5eea4: jmp    2d5eea9
    0x2d5eea6: mov    r15,rax
    0x2d5eea9: mov    rdi,rbx
    0x2d5eeac: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d5eeb1: mov    rdi,r15
    0x2d5eeb4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d5ee40";
}
// XP2 pending 0x2d5eec0
const char * GameCore::WorldBuilder::Map::CommandSetFeature::GetName() const {
    /* XP2 assembly
    0x2d5eec0: lea    rax,[rip+0x22b450]        # 2f8a317 <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x67>
    0x2d5eec7: ret
    */
    throw "TODO: reconstruct 0x2d5eec0";
}
// XP2 pending 0x2d5f060
bool GameCore::WorldBuilder::Map::CommandSetFeature::CanUndo() const {
    /* XP2 assembly
    0x2d5f060: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    throw "TODO: reconstruct 0x2d5f060";
}
// XP2 pending 0x2d5f070
bool GameCore::WorldBuilder::Map::CommandSetFeature::Undo() {
    /* XP2 assembly
    0x2d5f070: push   rbp
    0x2d5f071: push   r15
    0x2d5f073: push   r14
    0x2d5f075: push   r13
    0x2d5f077: push   r12
    0x2d5f079: push   rbx
    0x2d5f07a: sub    rsp,0x28
    0x2d5f07e: mov    rbx,rdi
    0x2d5f081: call   1e36a30 <GameCore::WorldBuilder::Map::BaseCommand::GetPlot()@plt>
    0x2d5f086: mov    QWORD PTR [rsp+0x18],rax
    0x2d5f08b: test   rax,rax
    0x2d5f08e: je     2d5f17d
    0x2d5f094: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d5f099: mov    r13,rax
    0x2d5f09c: mov    rdi,r13
    0x2d5f09f: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2d5f0a4: mov    QWORD PTR [rsp+0x10],rax
    0x2d5f0a9: mov    QWORD PTR [rsp+0x8],rbx
    0x2d5f0ae: cmp    DWORD PTR [rbx+0x10],0xffffffff
    0x2d5f0b2: je     2d5f14d
    0x2d5f0b8: mov    edx,0xffffffff
    0x2d5f0bd: mov    ecx,0xffffffff
    0x2d5f0c2: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d5f0c7: mov    rsi,QWORD PTR [rsp+0x18]
    0x2d5f0cc: call   1ed22c0 <GameCore::Map::Terrain::Builder::SetFeatureType(GameCore::Map::Plot::Instance*, GameCore::FeatureTypes, GameCore::DirectionTypes)@plt>
    0x2d5f0d1: mov    rax,QWORD PTR [rsp+0x8]
    0x2d5f0d6: lea    rbx,[rax+0x18]
    0x2d5f0da: mov    rdi,rbx
    0x2d5f0dd: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2d5f0e2: test   eax,eax
    0x2d5f0e4: je     2d5f14d
    0x2d5f0e6: mov    rax,QWORD PTR [rsp+0x8]
    0x2d5f0eb: lea    r12,[rax+0x38]
    0x2d5f0ef: xor    r14d,r14d
    0x2d5f0f2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d5f100: mov    rax,QWORD PTR [r13+0x0]
    0x2d5f104: mov    rbp,QWORD PTR [rax+0x40]
    0x2d5f108: mov    rdi,rbx
    0x2d5f10b: mov    esi,r14d
    0x2d5f10e: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2d5f113: mov    esi,DWORD PTR [rax]
    0x2d5f115: mov    rdi,r13
    0x2d5f118: call   rbp
    0x2d5f11a: mov    r15,rax
    0x2d5f11d: test   r15,r15
    0x2d5f120: je     2d5f13c
    0x2d5f122: mov    rdi,r12
    0x2d5f125: mov    esi,r14d
    0x2d5f128: call   1efe470 <eastl::vector<GameCore::TerrainTypes, eastl::allocator>::operator[](unsigned int)@plt>
    0x2d5f12d: mov    edx,DWORD PTR [rax]
    0x2d5f12f: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d5f134: mov    rsi,r15
    0x2d5f137: call   1e7ef10 <GameCore::Map::Terrain::Builder::SetTerrainType(GameCore::Map::Plot::Instance*, GameCore::TerrainTypes)@plt>
    0x2d5f13c: add    r14d,0x1
    0x2d5f140: mov    rdi,rbx
    0x2d5f143: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2d5f148: cmp    r14d,eax
    0x2d5f14b: jb     2d5f100
    0x2d5f14d: mov    rax,QWORD PTR [rsp+0x8]
    0x2d5f152: mov    esi,DWORD PTR [rax+0x58]
    0x2d5f155: cmp    esi,0xffffffff
    0x2d5f158: je     2d5f181
    0x2d5f15a: mov    edx,DWORD PTR [rax+0x5c]
    0x2d5f15d: lea    rdi,[rsp+0x20]
    0x2d5f162: call   1f9c9b0 <GameCore::Map::Terrain::Builder::FeatureParam::FeatureParam(GameCore::FeatureTypes, GameCore::DirectionTypes)@plt>
    0x2d5f167: mov    rdx,QWORD PTR [rsp+0x20]
    0x2d5f16c: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d5f171: mov    rsi,QWORD PTR [rsp+0x18]
    0x2d5f176: call   1e90c60 <GameCore::Map::Terrain::Builder::SetFeatureType(GameCore::Map::Plot::Instance*, GameCore::Map::Terrain::Builder::FeatureParam)@plt>
    0x2d5f17b: jmp    2d5f183
    0x2d5f17d: xor    eax,eax
    0x2d5f17f: jmp    2d5f183
    0x2d5f181: mov    al,0x1
    0x2d5f183: add    rsp,0x28
    0x2d5f187: pop    rbx
    0x2d5f188: pop    r12
    0x2d5f18a: pop    r13
    0x2d5f18c: pop    r14
    0x2d5f18e: pop    r15
    0x2d5f190: pop    rbp
    0x2d5f191: ret
    */
    throw "TODO: reconstruct 0x2d5f070";
}
// XP2 pending 0x2d5eed0
bool GameCore::WorldBuilder::Map::CommandSetFeature::CanRedo() const {
    /* XP2 assembly
    0x2d5eed0: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    throw "TODO: reconstruct 0x2d5eed0";
}
// XP2 pending 0x2d5eee0
bool GameCore::WorldBuilder::Map::CommandSetFeature::Redo() {
    /* XP2 assembly
    0x2d5eee0: push   r15
    0x2d5eee2: push   r14
    0x2d5eee4: push   r12
    0x2d5eee6: push   rbx
    0x2d5eee7: sub    rsp,0x18
    0x2d5eeeb: mov    rbx,rdi
    0x2d5eeee: call   1e36a30 <GameCore::WorldBuilder::Map::BaseCommand::GetPlot()@plt>
    0x2d5eef3: mov    r14,rax
    0x2d5eef6: test   r14,r14
    0x2d5eef9: je     2d5efba
    0x2d5eeff: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d5ef04: mov    rdi,rax
    0x2d5ef07: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2d5ef0c: mov    r15,rax
    0x2d5ef0f: lea    r12,[rbx+0x18]
    0x2d5ef13: mov    rdi,r12
    0x2d5ef16: call   1e47a60 <eastl::vector<int, eastl::allocator>::clear()@plt>
    0x2d5ef1b: mov    esi,DWORD PTR [rbx+0x10]
    0x2d5ef1e: mov    edx,DWORD PTR [rbx+0x14]
    0x2d5ef21: lea    rdi,[rsp+0x8]
    0x2d5ef26: call   1f9c9b0 <GameCore::Map::Terrain::Builder::FeatureParam::FeatureParam(GameCore::FeatureTypes, GameCore::DirectionTypes)@plt>
    0x2d5ef2b: lea    rdi,[rsp+0x6]
    0x2d5ef30: call   1e1fe80 <GameCore::Map::Terrain::Builder::FeatureCheckOptions::FeatureCheckOptions()@plt>
    0x2d5ef35: lea    rdi,[rsp+0x7]
    0x2d5ef3a: mov    esi,0x1
    0x2d5ef3f: call   1e29fa0 <GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature::operator=(bool)@plt>
    0x2d5ef44: mov    rdx,QWORD PTR [rsp+0x8]
    0x2d5ef49: movzx  ecx,WORD PTR [rsp+0x6]
    0x2d5ef4e: mov    rdi,r15
    0x2d5ef51: mov    rsi,r14
    0x2d5ef54: mov    r8,r12
    0x2d5ef57: call   1f2c500 <GameCore::Map::Terrain::Builder::GetFeaturePlacementPlotList(GameCore::Map::Plot::Instance const*, GameCore::Map::Terrain::Builder::FeatureParam, GameCore::Map::Terrain::Builder::FeatureCheckOptions, eastl::vector<int, eastl::allocator>&) const@plt>
    0x2d5ef5c: lea    rsi,[rbx+0x38]
    0x2d5ef60: mov    rdi,r12
    0x2d5ef63: call   2d5efd0 <GameCore::WorldBuilder::Map::GetTerrainTypesAtPlots(eastl::vector<int, eastl::allocator> const&, eastl::vector<GameCore::TerrainTypes, eastl::allocator>&)>
    0x2d5ef68: mov    rdi,r14
    0x2d5ef6b: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x2d5ef70: mov    DWORD PTR [rbx+0x58],eax
    0x2d5ef73: mov    rdi,r14
    0x2d5ef76: call   1e802f0 <GameCore::Map::Plot::Instance::GetFeature() const@plt>
    0x2d5ef7b: mov    QWORD PTR [rsp+0x10],rax
    0x2d5ef80: lea    rdi,[rsp+0x10]
    0x2d5ef85: call   1e4f5b0 <GameCore::Map::Feature::Instance::GetDirection() const@plt>
    0x2d5ef8a: mov    DWORD PTR [rbx+0x5c],eax
    0x2d5ef8d: cmp    DWORD PTR [rbx+0x58],0xffffffff
    0x2d5ef91: je     2d5efa8
    0x2d5ef93: mov    edx,0xffffffff
    0x2d5ef98: mov    ecx,0xffffffff
    0x2d5ef9d: mov    rdi,r15
    0x2d5efa0: mov    rsi,r14
    0x2d5efa3: call   1ed22c0 <GameCore::Map::Terrain::Builder::SetFeatureType(GameCore::Map::Plot::Instance*, GameCore::FeatureTypes, GameCore::DirectionTypes)@plt>
    0x2d5efa8: mov    rdx,QWORD PTR [rsp+0x8]
    0x2d5efad: mov    rdi,r15
    0x2d5efb0: mov    rsi,r14
    0x2d5efb3: call   1e90c60 <GameCore::Map::Terrain::Builder::SetFeatureType(GameCore::Map::Plot::Instance*, GameCore::Map::Terrain::Builder::FeatureParam)@plt>
    0x2d5efb8: jmp    2d5efbc
    0x2d5efba: xor    eax,eax
    0x2d5efbc: add    rsp,0x18
    0x2d5efc0: pop    rbx
    0x2d5efc1: pop    r12
    0x2d5efc3: pop    r14
    0x2d5efc5: pop    r15
    0x2d5efc7: ret
    */
    throw "TODO: reconstruct 0x2d5eee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::CommandSetImprovement
// XP2 pending 0x2d621f0
GameCore::WorldBuilder::Map::CommandSetImprovement::~CommandSetImprovement() {
    /* XP2 assembly
    0x2d621f0: push   rbx
    0x2d621f1: mov    rbx,rdi
    0x2d621f4: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d621f9: mov    rdi,rbx
    0x2d621fc: pop    rbx
    0x2d621fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d621f0";
}
// XP2 pending 0x2d62210
uint GameCore::WorldBuilder::Map::CommandSetImprovement::GetType() const {
    /* XP2 assembly
    0x2d62210: mov    eax,0xa4f6b604
    0x2d62215: ret
    */
    throw "TODO: reconstruct 0x2d62210";
}
// XP2 pending 0x2d5f1a0
GameCore::WorldBuilder::Map::CommandSetImprovement::CommandSetImprovement(GameCore::ImprovementTypes eImprovementType, GameCore::PlayerTypes eOwner, GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2d5f1a0: push   rbp
    0x2d5f1a1: push   r14
    0x2d5f1a3: push   rbx
    0x2d5f1a4: mov    r14d,edx
    0x2d5f1a7: mov    ebp,esi
    0x2d5f1a9: mov    rbx,rdi
    0x2d5f1ac: mov    esi,0x1
    0x2d5f1b1: mov    rdx,rcx
    0x2d5f1b4: call   1e6f9c0 <GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type, GameCore::Map::Plot::Instance*)@plt>
    0x2d5f1b9: mov    rax,QWORD PTR [rip+0xdace88]        # 3b0c048 <vtable for GameCore::WorldBuilder::Map::CommandSetImprovement+0x14418>
    0x2d5f1c0: add    rax,0x10
    0x2d5f1c4: mov    QWORD PTR [rbx],rax
    0x2d5f1c7: mov    DWORD PTR [rbx+0x10],ebp
    0x2d5f1ca: mov    DWORD PTR [rbx+0x14],r14d
    0x2d5f1ce: pop    rbx
    0x2d5f1cf: pop    r14
    0x2d5f1d1: pop    rbp
    0x2d5f1d2: ret
    */
    throw "TODO: reconstruct 0x2d5f1a0";
}
// XP2 pending 0x2d5f1e0
const char * GameCore::WorldBuilder::Map::CommandSetImprovement::GetName() const {
    /* XP2 assembly
    0x2d5f1e0: lea    rax,[rip+0x22b13f]        # 2f8a326 <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x76>
    0x2d5f1e7: ret
    */
    throw "TODO: reconstruct 0x2d5f1e0";
}
// XP2 pending 0x2d5f210
bool GameCore::WorldBuilder::Map::CommandSetImprovement::CanUndo() const {
    /* XP2 assembly
    0x2d5f210: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    throw "TODO: reconstruct 0x2d5f210";
}
// XP2 pending 0x2d5f220
bool GameCore::WorldBuilder::Map::CommandSetImprovement::Undo() {
    /* XP2 assembly
    0x2d5f220: push   rbp
    0x2d5f221: push   r15
    0x2d5f223: push   r14
    0x2d5f225: push   rbx
    0x2d5f226: push   rax
    0x2d5f227: mov    rbx,rdi
    0x2d5f22a: call   1e36a30 <GameCore::WorldBuilder::Map::BaseCommand::GetPlot()@plt>
    0x2d5f22f: mov    r14,rax
    0x2d5f232: test   r14,r14
    0x2d5f235: je     2d5f27e
    0x2d5f237: mov    rdi,r14
    0x2d5f23a: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2d5f23f: mov    r15d,eax
    0x2d5f242: mov    rdi,r14
    0x2d5f245: call   1fb9340 <GameCore::Map::Plot::Instance::GetImprovementOwner() const@plt>
    0x2d5f24a: mov    ebp,eax
    0x2d5f24c: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d5f251: mov    rdi,rax
    0x2d5f254: call   1e198b0 <GameCore::Map::Instance::GetImprovementBuilder()@plt>
    0x2d5f259: mov    edx,DWORD PTR [rbx+0x10]
    0x2d5f25c: mov    ecx,DWORD PTR [rbx+0x14]
    0x2d5f25f: mov    r8d,0xffffffff
    0x2d5f265: xor    r9d,r9d
    0x2d5f268: mov    rdi,rax
    0x2d5f26b: mov    rsi,r14
    0x2d5f26e: call   1eff830 <GameCore::Map::Improvement::Builder::SetImprovementType(GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes, GameCore::PlayerTypes, GameCore::DirectionTypes, bool)@plt>
    0x2d5f273: mov    DWORD PTR [rbx+0x10],r15d
    0x2d5f277: mov    DWORD PTR [rbx+0x14],ebp
    0x2d5f27a: mov    al,0x1
    0x2d5f27c: jmp    2d5f280
    0x2d5f27e: xor    eax,eax
    0x2d5f280: add    rsp,0x8
    0x2d5f284: pop    rbx
    0x2d5f285: pop    r14
    0x2d5f287: pop    r15
    0x2d5f289: pop    rbp
    0x2d5f28a: ret
    */
    throw "TODO: reconstruct 0x2d5f220";
}
// XP2 pending 0x2d5f1f0
bool GameCore::WorldBuilder::Map::CommandSetImprovement::CanRedo() const {
    /* XP2 assembly
    0x2d5f1f0: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    throw "TODO: reconstruct 0x2d5f1f0";
}
// XP2 pending 0x2d5f200
bool GameCore::WorldBuilder::Map::CommandSetImprovement::Redo() {
    /* XP2 assembly
    0x2d5f200: mov    rax,QWORD PTR [rdi]
    0x2d5f203: jmp    QWORD PTR [rax+0x28]
    */
    throw "TODO: reconstruct 0x2d5f200";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::CommandSetResource
// XP2 pending 0x2d62220
GameCore::WorldBuilder::Map::CommandSetResource::~CommandSetResource() {
    /* XP2 assembly
    0x2d62220: push   rbx
    0x2d62221: mov    rbx,rdi
    0x2d62224: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d62229: mov    rdi,rbx
    0x2d6222c: pop    rbx
    0x2d6222d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d62220";
}
// XP2 pending 0x2d62240
uint GameCore::WorldBuilder::Map::CommandSetResource::GetType() const {
    /* XP2 assembly
    0x2d62240: mov    eax,0x2ebae274
    0x2d62245: ret
    */
    throw "TODO: reconstruct 0x2d62240";
}
// XP2 pending 0x2d5f290
GameCore::WorldBuilder::Map::CommandSetResource::CommandSetResource(GameCore::ResourceTypes eResourceType, int iAmount, GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2d5f290: push   rbp
    0x2d5f291: push   r14
    0x2d5f293: push   rbx
    0x2d5f294: mov    r14d,edx
    0x2d5f297: mov    ebp,esi
    0x2d5f299: mov    rbx,rdi
    0x2d5f29c: mov    esi,0x3
    0x2d5f2a1: mov    rdx,rcx
    0x2d5f2a4: call   1e6f9c0 <GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type, GameCore::Map::Plot::Instance*)@plt>
    0x2d5f2a9: mov    rax,QWORD PTR [rip+0xdbce88]        # 3b1c138 <vtable for GameCore::WorldBuilder::Map::CommandSetResource+0x244b0>
    0x2d5f2b0: add    rax,0x10
    0x2d5f2b4: mov    QWORD PTR [rbx],rax
    0x2d5f2b7: mov    DWORD PTR [rbx+0x10],ebp
    0x2d5f2ba: mov    DWORD PTR [rbx+0x14],r14d
    0x2d5f2be: pop    rbx
    0x2d5f2bf: pop    r14
    0x2d5f2c1: pop    rbp
    0x2d5f2c2: ret
    */
    throw "TODO: reconstruct 0x2d5f290";
}
// XP2 pending 0x2d5f2d0
const char * GameCore::WorldBuilder::Map::CommandSetResource::GetName() const {
    /* XP2 assembly
    0x2d5f2d0: lea    rax,[rip+0x22b062]        # 2f8a339 <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x89>
    0x2d5f2d7: ret
    */
    throw "TODO: reconstruct 0x2d5f2d0";
}
// XP2 pending 0x2d5f300
bool GameCore::WorldBuilder::Map::CommandSetResource::CanUndo() const {
    /* XP2 assembly
    0x2d5f300: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    throw "TODO: reconstruct 0x2d5f300";
}
// XP2 pending 0x2d5f310
bool GameCore::WorldBuilder::Map::CommandSetResource::Undo() {
    /* XP2 assembly
    0x2d5f310: push   rbp
    0x2d5f311: push   r15
    0x2d5f313: push   r14
    0x2d5f315: push   rbx
    0x2d5f316: push   rax
    0x2d5f317: mov    r14,rdi
    0x2d5f31a: call   1e36a30 <GameCore::WorldBuilder::Map::BaseCommand::GetPlot()@plt>
    0x2d5f31f: mov    rbx,rax
    0x2d5f322: test   rbx,rbx
    0x2d5f325: je     2d5f368
    0x2d5f327: mov    rdi,rbx
    0x2d5f32a: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2d5f32f: mov    r15d,eax
    0x2d5f332: mov    rdi,rbx
    0x2d5f335: call   1fb90e0 <GameCore::Map::Plot::Instance::GetResourceCount() const@plt>
    0x2d5f33a: mov    ebp,eax
    0x2d5f33c: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d5f341: mov    rdi,rax
    0x2d5f344: call   1e90910 <GameCore::Map::Instance::GetResourceBuilder()@plt>
    0x2d5f349: mov    edx,DWORD PTR [r14+0x10]
    0x2d5f34d: mov    ecx,DWORD PTR [r14+0x14]
    0x2d5f351: mov    rdi,rax
    0x2d5f354: mov    rsi,rbx
    0x2d5f357: call   1f20a10 <GameCore::Map::Resource::Builder::SetResourceType(GameCore::Map::Plot::Instance*, GameCore::ResourceTypes, int)@plt>
    0x2d5f35c: mov    DWORD PTR [r14+0x10],r15d
    0x2d5f360: mov    DWORD PTR [r14+0x14],ebp
    0x2d5f364: mov    al,0x1
    0x2d5f366: jmp    2d5f36a
    0x2d5f368: xor    eax,eax
    0x2d5f36a: add    rsp,0x8
    0x2d5f36e: pop    rbx
    0x2d5f36f: pop    r14
    0x2d5f371: pop    r15
    0x2d5f373: pop    rbp
    0x2d5f374: ret
    */
    throw "TODO: reconstruct 0x2d5f310";
}
// XP2 pending 0x2d5f2e0
bool GameCore::WorldBuilder::Map::CommandSetResource::CanRedo() const {
    /* XP2 assembly
    0x2d5f2e0: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    throw "TODO: reconstruct 0x2d5f2e0";
}
// XP2 pending 0x2d5f2f0
bool GameCore::WorldBuilder::Map::CommandSetResource::Redo() {
    /* XP2 assembly
    0x2d5f2f0: mov    rax,QWORD PTR [rdi]
    0x2d5f2f3: jmp    QWORD PTR [rax+0x28]
    */
    throw "TODO: reconstruct 0x2d5f2f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::CommandSetRevealed
// XP2 pending 0x2d622e0
GameCore::WorldBuilder::Map::CommandSetRevealed::~CommandSetRevealed() {
    /* XP2 assembly
    0x2d622e0: push   rbx
    0x2d622e1: mov    rbx,rdi
    0x2d622e4: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d622e9: mov    rdi,rbx
    0x2d622ec: pop    rbx
    0x2d622ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d622e0";
}
// XP2 pending 0x2d5fdf0
GameCore::WorldBuilder::Map::CommandSetRevealed::CommandSetRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d5fdf0: push   rbp
    0x2d5fdf1: push   r14
    0x2d5fdf3: push   rbx
    0x2d5fdf4: mov    r14d,edx
    0x2d5fdf7: mov    ebp,esi
    0x2d5fdf9: mov    rbx,rdi
    0x2d5fdfc: mov    esi,0x7
    0x2d5fe01: mov    rdx,rcx
    0x2d5fe04: call   1f1efe0 <GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type, GameCore::PlotCoord const&)@plt>
    0x2d5fe09: mov    rax,QWORD PTR [rip+0xdb1238]        # 3b11048 <vtable for GameCore::WorldBuilder::Map::CommandSetRevealed+0x19260>
    0x2d5fe10: add    rax,0x10
    0x2d5fe14: mov    QWORD PTR [rbx],rax
    0x2d5fe17: mov    DWORD PTR [rbx+0x10],r14d
    0x2d5fe1b: mov    BYTE PTR [rbx+0x14],bpl
    0x2d5fe1f: pop    rbx
    0x2d5fe20: pop    r14
    0x2d5fe22: pop    rbp
    0x2d5fe23: ret
    */
    throw "TODO: reconstruct 0x2d5fdf0";
}
// XP2 pending 0x2d62300
uint GameCore::WorldBuilder::Map::CommandSetRevealed::GetType() const {
    /* XP2 assembly
    0x2d62300: mov    eax,0x346b06fc
    0x2d62305: ret
    */
    throw "TODO: reconstruct 0x2d62300";
}
// XP2 pending 0x2d5fe30
const char * GameCore::WorldBuilder::Map::CommandSetRevealed::GetName() const {
    /* XP2 assembly
    0x2d5fe30: lea    rax,[rip+0x22a535]        # 2f8a36c <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0xbc>
    0x2d5fe37: ret
    */
    throw "TODO: reconstruct 0x2d5fe30";
}
// XP2 pending 0x2d5fec0
bool GameCore::WorldBuilder::Map::CommandSetRevealed::CanUndo() const {
    /* XP2 assembly
    0x2d5fec0: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    throw "TODO: reconstruct 0x2d5fec0";
}
// XP2 pending 0x2d5fed0
bool GameCore::WorldBuilder::Map::CommandSetRevealed::Undo() {
    /* XP2 assembly
    0x2d5fed0: mov    rax,QWORD PTR [rdi]
    0x2d5fed3: jmp    QWORD PTR [rax+0x38]
    */
    throw "TODO: reconstruct 0x2d5fed0";
}
// XP2 pending 0x2d5fe40
bool GameCore::WorldBuilder::Map::CommandSetRevealed::CanRedo() const {
    /* XP2 assembly
    0x2d5fe40: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    throw "TODO: reconstruct 0x2d5fe40";
}
// XP2 pending 0x2d5fe50
bool GameCore::WorldBuilder::Map::CommandSetRevealed::Redo() {
    /* XP2 assembly
    0x2d5fe50: push   rbx
    0x2d5fe51: mov    rbx,rdi
    0x2d5fe54: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d5fe59: mov    rdi,rax
    0x2d5fe5c: call   1f71d70 <GameCore::Map::Instance::GetPlayerVisibility()@plt>
    0x2d5fe61: mov    esi,DWORD PTR [rbx+0x10]
    0x2d5fe64: mov    rdi,rax
    0x2d5fe67: call   1e2dad0 <GameCore::Map::Player::Visibility::Manager::EditVisibility(GameCore::PlayerTypes)@plt>
    0x2d5fe6c: mov    esi,DWORD PTR [rbx+0xc]
    0x2d5fe6f: mov    rdi,rax
    0x2d5fe72: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x2d5fe77: movzx  ecx,al
    0x2d5fe7a: movzx  eax,BYTE PTR [rbx+0x14]
    0x2d5fe7e: cmp    ecx,eax
    0x2d5fe80: jne    2d5fe86
    0x2d5fe82: xor    eax,eax
    0x2d5fe84: jmp    2d5feb5
    0x2d5fe86: xor    edx,edx
    0x2d5fe88: test   al,al
    0x2d5fe8a: setne  dl
    0x2d5fe8d: mov    esi,DWORD PTR [rbx+0xc]
    0x2d5fe90: mov    edi,DWORD PTR [rbx+0x10]
    0x2d5fe93: call   1fae510 <GameCore::Map::Player::Visibility::Builder::SetRevealed(GameCore::PlayerTypes, int, bool)@plt>
    0x2d5fe98: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d5fe9d: mov    edx,DWORD PTR [rbx+0xc]
    0x2d5fea0: mov    esi,DWORD PTR [rbx+0x10]
    0x2d5fea3: movzx  ecx,BYTE PTR [rbx+0x14]
    0x2d5fea7: mov    rdi,rax
    0x2d5feaa: call   1efdbb0 <GameCore::WorldBuilder::Manager::OnVisibilityChanged(GameCore::PlayerTypes, int, bool)@plt>
    0x2d5feaf: xor    BYTE PTR [rbx+0x14],0x1
    0x2d5feb3: mov    al,0x1
    0x2d5feb5: pop    rbx
    0x2d5feb6: ret
    */
    throw "TODO: reconstruct 0x2d5fe50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::CommandSetRoute
// XP2 pending 0x2d62250
GameCore::WorldBuilder::Map::CommandSetRoute::~CommandSetRoute() {
    /* XP2 assembly
    0x2d62250: push   rbx
    0x2d62251: mov    rbx,rdi
    0x2d62254: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d62259: mov    rdi,rbx
    0x2d6225c: pop    rbx
    0x2d6225d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d62250";
}
// XP2 pending 0x2d5f380
GameCore::WorldBuilder::Map::CommandSetRoute::CommandSetRoute(GameCore::RouteTypes eRoute, bool bPillaged, GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2d5f380: push   rbp
    0x2d5f381: push   r14
    0x2d5f383: push   rbx
    0x2d5f384: mov    r14d,edx
    0x2d5f387: mov    ebp,esi
    0x2d5f389: mov    rbx,rdi
    0x2d5f38c: mov    esi,0x4
    0x2d5f391: mov    rdx,rcx
    0x2d5f394: call   1e6f9c0 <GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type, GameCore::Map::Plot::Instance*)@plt>
    0x2d5f399: mov    rax,QWORD PTR [rip+0xda98b8]        # 3b08c58 <vtable for GameCore::WorldBuilder::Map::CommandSetRoute+0x10f78>
    0x2d5f3a0: add    rax,0x10
    0x2d5f3a4: mov    QWORD PTR [rbx],rax
    0x2d5f3a7: mov    DWORD PTR [rbx+0x10],ebp
    0x2d5f3aa: mov    BYTE PTR [rbx+0x14],r14b
    0x2d5f3ae: pop    rbx
    0x2d5f3af: pop    r14
    0x2d5f3b1: pop    rbp
    0x2d5f3b2: ret
    */
    throw "TODO: reconstruct 0x2d5f380";
}
// XP2 pending 0x2d62270
uint GameCore::WorldBuilder::Map::CommandSetRoute::GetType() const {
    /* XP2 assembly
    0x2d62270: mov    eax,0x4286aac7
    0x2d62275: ret
    */
    throw "TODO: reconstruct 0x2d62270";
}
// XP2 pending 0x2d5f3c0
const char * GameCore::WorldBuilder::Map::CommandSetRoute::GetName() const {
    /* XP2 assembly
    0x2d5f3c0: lea    rax,[rip+0x22af82]        # 2f8a349 <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x99>
    0x2d5f3c7: ret
    */
    throw "TODO: reconstruct 0x2d5f3c0";
}
// XP2 pending 0x2d5f460
bool GameCore::WorldBuilder::Map::CommandSetRoute::CanUndo() const {
    /* XP2 assembly
    0x2d5f460: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    throw "TODO: reconstruct 0x2d5f460";
}
// XP2 pending 0x2d5f470
bool GameCore::WorldBuilder::Map::CommandSetRoute::Undo() {
    /* XP2 assembly
    0x2d5f470: mov    rax,QWORD PTR [rdi]
    0x2d5f473: jmp    QWORD PTR [rax+0x38]
    */
    throw "TODO: reconstruct 0x2d5f470";
}
// XP2 pending 0x2d5f3d0
bool GameCore::WorldBuilder::Map::CommandSetRoute::CanRedo() const {
    /* XP2 assembly
    0x2d5f3d0: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    throw "TODO: reconstruct 0x2d5f3d0";
}
// XP2 pending 0x2d5f3e0
bool GameCore::WorldBuilder::Map::CommandSetRoute::Redo() {
    /* XP2 assembly
    0x2d5f3e0: push   rbp
    0x2d5f3e1: push   r15
    0x2d5f3e3: push   r14
    0x2d5f3e5: push   r12
    0x2d5f3e7: push   rbx
    0x2d5f3e8: mov    r14,rdi
    0x2d5f3eb: call   1e36a30 <GameCore::WorldBuilder::Map::BaseCommand::GetPlot()@plt>
    0x2d5f3f0: mov    rbx,rax
    0x2d5f3f3: test   rbx,rbx
    0x2d5f3f6: je     2d5f44e
    0x2d5f3f8: mov    rdi,rbx
    0x2d5f3fb: call   1fb9490 <GameCore::Map::Plot::Instance::GetRouteType() const@plt>
    0x2d5f400: mov    r12d,eax
    0x2d5f403: mov    rdi,rbx
    0x2d5f406: call   1fb88a8 <GameCore::Map::Plot::Instance::IsRoutePillaged() const@plt>
    0x2d5f40b: mov    r15d,eax
    0x2d5f40e: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d5f413: mov    rdi,rax
    0x2d5f416: call   1f48ba0 <GameCore::Map::Instance::GetRouteBuilder()@plt>
    0x2d5f41b: mov    rbp,rax
    0x2d5f41e: mov    edx,DWORD PTR [r14+0x10]
    0x2d5f422: mov    ecx,0xffffffff
    0x2d5f427: mov    rdi,rbp
    0x2d5f42a: mov    rsi,rbx
    0x2d5f42d: call   1f63620 <GameCore::Map::Route::Builder::SetRouteType(GameCore::Map::Plot::Instance*, GameCore::RouteTypes, GameCore::PlayerTypes)@plt>
    0x2d5f432: movzx  edx,BYTE PTR [r14+0x14]
    0x2d5f437: mov    rdi,rbp
    0x2d5f43a: mov    rsi,rbx
    0x2d5f43d: call   1ee9fc0 <GameCore::Map::Route::Builder::SetRoutePillaged(GameCore::Map::Plot::Instance*, bool)@plt>
    0x2d5f442: mov    DWORD PTR [r14+0x10],r12d
    0x2d5f446: mov    BYTE PTR [r14+0x14],r15b
    0x2d5f44a: mov    al,0x1
    0x2d5f44c: jmp    2d5f450
    0x2d5f44e: xor    eax,eax
    0x2d5f450: pop    rbx
    0x2d5f451: pop    r12
    0x2d5f453: pop    r14
    0x2d5f455: pop    r15
    0x2d5f457: pop    rbp
    0x2d5f458: ret
    */
    throw "TODO: reconstruct 0x2d5f3e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::CommandSetTerrain
// XP2 pending 0x2d62160
GameCore::WorldBuilder::Map::CommandSetTerrain::~CommandSetTerrain() {
    /* XP2 assembly
    0x2d62160: push   rbx
    0x2d62161: mov    rbx,rdi
    0x2d62164: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d62169: mov    rdi,rbx
    0x2d6216c: pop    rbx
    0x2d6216d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d62160";
}
// XP2 pending 0x2d62180
uint GameCore::WorldBuilder::Map::CommandSetTerrain::GetType() const {
    /* XP2 assembly
    0x2d62180: mov    eax,0x3e84da5b
    0x2d62185: ret
    */
    throw "TODO: reconstruct 0x2d62180";
}
// XP2 pending 0x2d5ebf0
GameCore::WorldBuilder::Map::CommandSetTerrain::CommandSetTerrain(GameCore::TerrainTypes eTerrainType, GameCore::ContinentTypes eContinentType, GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2d5ebf0: push   rbp
    0x2d5ebf1: push   r14
    0x2d5ebf3: push   rbx
    0x2d5ebf4: mov    r14d,edx
    0x2d5ebf7: mov    ebp,esi
    0x2d5ebf9: mov    rbx,rdi
    0x2d5ebfc: xor    esi,esi
    0x2d5ebfe: mov    rdx,rcx
    0x2d5ec01: call   1e6f9c0 <GameCore::WorldBuilder::Map::BaseCommand::BaseCommand(GameCore::WorldBuilder::Map::BaseCommand::Type, GameCore::Map::Plot::Instance*)@plt>
    0x2d5ec06: mov    rax,QWORD PTR [rip+0xdbe6fb]        # 3b1d308 <vtable for GameCore::WorldBuilder::Map::CommandSetTerrain+0x25788>
    0x2d5ec0d: add    rax,0x10
    0x2d5ec11: mov    QWORD PTR [rbx],rax
    0x2d5ec14: mov    DWORD PTR [rbx+0x10],ebp
    0x2d5ec17: mov    DWORD PTR [rbx+0x14],r14d
    0x2d5ec1b: pop    rbx
    0x2d5ec1c: pop    r14
    0x2d5ec1e: pop    rbp
    0x2d5ec1f: ret
    */
    throw "TODO: reconstruct 0x2d5ebf0";
}
// XP2 pending 0x2d5ec20
const char * GameCore::WorldBuilder::Map::CommandSetTerrain::GetName() const {
    /* XP2 assembly
    0x2d5ec20: lea    rax,[rip+0x22b6e1]        # 2f8a308 <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x58>
    0x2d5ec27: ret
    */
    throw "TODO: reconstruct 0x2d5ec20";
}
// XP2 pending 0x2d5ec50
bool GameCore::WorldBuilder::Map::CommandSetTerrain::CanUndo() const {
    /* XP2 assembly
    0x2d5ec50: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    throw "TODO: reconstruct 0x2d5ec50";
}
// XP2 pending 0x2d5ec60
bool GameCore::WorldBuilder::Map::CommandSetTerrain::Undo() {
    /* XP2 assembly
    0x2d5ec60: push   rbp
    0x2d5ec61: push   r15
    0x2d5ec63: push   r14
    0x2d5ec65: push   r12
    0x2d5ec67: push   rbx
    0x2d5ec68: sub    rsp,0x10
    0x2d5ec6c: mov    rbx,rdi
    0x2d5ec6f: call   1e36a30 <GameCore::WorldBuilder::Map::BaseCommand::GetPlot()@plt>
    0x2d5ec74: mov    rbp,rax
    0x2d5ec77: test   rbp,rbp
    0x2d5ec7a: je     2d5ece4
    0x2d5ec7c: mov    rdi,rbp
    0x2d5ec7f: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2d5ec84: mov    r14d,eax
    0x2d5ec87: mov    rdi,rbp
    0x2d5ec8a: call   1e22400 <GameCore::Map::Plot::Instance::GetContinentType() const@plt>
    0x2d5ec8f: mov    r15d,eax
    0x2d5ec92: mov    r12d,DWORD PTR [rbx+0x10]
    0x2d5ec96: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d5ec9b: mov    rdi,rax
    0x2d5ec9e: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2d5eca3: cmp    r12d,r14d
    0x2d5eca6: jne    2d5ece8
    0x2d5eca8: mov    edx,DWORD PTR [rbx+0x14]
    0x2d5ecab: mov    rdi,rax
    0x2d5ecae: mov    rsi,rbp
    0x2d5ecb1: call   1edfbe0 <GameCore::Map::Terrain::Builder::SetContinentType(GameCore::Map::Plot::Instance*, GameCore::ContinentTypes)@plt>
    0x2d5ecb6: mov    rdi,rsp
    0x2d5ecb9: mov    esi,0x13ae3a55
    0x2d5ecbe: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d5ecc3: lea    r12,[rsp+0x8]
    0x2d5ecc8: mov    rdi,r12
    0x2d5eccb: mov    rsi,rbp
    0x2d5ecce: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d5ecd3: mov    edx,DWORD PTR [rbx+0x10]
    0x2d5ecd6: mov    rdi,QWORD PTR [rsp]
    0x2d5ecda: mov    rsi,r12
    0x2d5ecdd: call   1e09b60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::PlotCoord const&, int)@plt>
    0x2d5ece2: jmp    2d5ecf9
    0x2d5ece4: xor    eax,eax
    0x2d5ece6: jmp    2d5ed13
    0x2d5ece8: mov    edx,DWORD PTR [rbx+0x10]
    0x2d5eceb: mov    ecx,DWORD PTR [rbx+0x14]
    0x2d5ecee: mov    rdi,rax
    0x2d5ecf1: mov    rsi,rbp
    0x2d5ecf4: call   1f2a730 <GameCore::Map::Terrain::Builder::SetTerrainType(GameCore::Map::Plot::Instance*, GameCore::TerrainTypes, GameCore::ContinentTypes)@plt>
    0x2d5ecf9: mov    esi,DWORD PTR [rbx+0x14]
    0x2d5ecfc: cmp    esi,r15d
    0x2d5ecff: je     2d5ed09
    0x2d5ed01: mov    edi,DWORD PTR [rbx+0xc]
    0x2d5ed04: call   1fb49c0 <GameCore::WorldBuilder::Map::Manager::OnContinentTypeEdited(int, GameCore::ContinentTypes)@plt>
    0x2d5ed09: mov    DWORD PTR [rbx+0x10],r14d
    0x2d5ed0d: mov    DWORD PTR [rbx+0x14],r15d
    0x2d5ed11: mov    al,0x1
    0x2d5ed13: add    rsp,0x10
    0x2d5ed17: pop    rbx
    0x2d5ed18: pop    r12
    0x2d5ed1a: pop    r14
    0x2d5ed1c: pop    r15
    0x2d5ed1e: pop    rbp
    0x2d5ed1f: ret
    */
    throw "TODO: reconstruct 0x2d5ec60";
}
// XP2 pending 0x2d5ec30
bool GameCore::WorldBuilder::Map::CommandSetTerrain::CanRedo() const {
    /* XP2 assembly
    0x2d5ec30: jmp    1e36df0 <GameCore::WorldBuilder::Map::BaseCommand::IsValidPlot() const@plt>
    */
    throw "TODO: reconstruct 0x2d5ec30";
}
// XP2 pending 0x2d5ec40
bool GameCore::WorldBuilder::Map::CommandSetTerrain::Redo() {
    /* XP2 assembly
    0x2d5ec40: mov    rax,QWORD PTR [rdi]
    0x2d5ec43: jmp    QWORD PTR [rax+0x28]
    */
    throw "TODO: reconstruct 0x2d5ec40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Map::Manager
// XP2 pending 0x2d5fee0
GameCore::WorldBuilder::Map::Manager::Manager() {
    /* XP2 assembly
    0x2d5fee0: push   r14
    0x2d5fee2: push   rbx
    0x2d5fee3: push   rax
    0x2d5fee4: mov    rbx,rdi
    0x2d5fee7: call   1f2d1a0 <std::MSVC2012::unordered_map<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> > >::unordered_map()@plt>
    0x2d5feec: lea    rdi,[rbx+0x48]
    0x2d5fef0: call   1ecdc30 <GameCore::WorldBuilder::ChangedObjects::ChangedObjects()@plt>
    0x2d5fef5: add    rsp,0x8
    0x2d5fef9: pop    rbx
    0x2d5fefa: pop    r14
    0x2d5fefc: ret
    0x2d5fefd: mov    r14,rax
    0x2d5ff00: mov    rdi,rbx
    0x2d5ff03: call   1e31b90 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::~_Hash()@plt>
    0x2d5ff08: mov    rdi,r14
    0x2d5ff0b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d5fee0";
}
// XP2 pending 0x2d5ff10
GameCore::WorldBuilder::Map::Manager::~Manager() {
    /* XP2 assembly
    0x2d5ff10: push   rbx
    0x2d5ff11: mov    rbx,rdi
    0x2d5ff14: lea    rdi,[rbx+0x48]
    0x2d5ff18: call   1e92200 <GameCore::WorldBuilder::ChangedObjects::~ChangedObjects()@plt>
    0x2d5ff1d: mov    rdi,rbx
    0x2d5ff20: pop    rbx
    0x2d5ff21: jmp    1e31b90 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::~_Hash()@plt>
    */
    throw "TODO: reconstruct 0x2d5ff10";
}
// XP2 pending 0x2d5ff30
void GameCore::WorldBuilder::Map::Manager::Initialize() {
    /* XP2 assembly
    0x2d5ff30: push   rbp
    0x2d5ff31: push   r14
    0x2d5ff33: push   rbx
    0x2d5ff34: mov    rbx,rdi
    0x2d5ff37: call   1f49e60 <GameCore::WorldBuilder::Map::Manager::ClearValueHandlers()@plt>
    0x2d5ff3c: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d5ff41: mov    r14d,eax
    0x2d5ff44: lea    rdx,[rip+0x22a42e]        # 2f8a379 <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0xc9>
    0x2d5ff4b: mov    edi,0x10
    0x2d5ff50: mov    ecx,0x399
    0x2d5ff55: mov    r8d,0x33
    0x2d5ff5b: xor    r9d,r9d
    0x2d5ff5e: mov    esi,r14d
    0x2d5ff61: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d5ff66: mov    rbp,rax
    0x2d5ff69: lea    rsi,[rbx+0x48]
    0x2d5ff6d: mov    rdi,rbp
    0x2d5ff70: call   1e5b020 <GameCore::WorldBuilder::Map::PlotFeatureHandler::PlotFeatureHandler(GameCore::WorldBuilder::ChangedObjects*)@plt>
    0x2d5ff75: mov    esi,0x2f95b305
    0x2d5ff7a: mov    rdi,rbx
    0x2d5ff7d: mov    rdx,rbp
    0x2d5ff80: pop    rbx
    0x2d5ff81: pop    r14
    0x2d5ff83: pop    rbp
    0x2d5ff84: jmp    1f22a90 <GameCore::WorldBuilder::Map::Manager::RegisterValueHandler(unsigned int, GameCore::WorldBuilder::ValueChangeHandler*)@plt>
    0x2d5ff89: mov    rbx,rax
    0x2d5ff8c: lea    rdx,[rip+0x22a3e6]        # 2f8a379 <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0xc9>
    0x2d5ff93: mov    ecx,0x399
    0x2d5ff98: mov    r8d,0x33
    0x2d5ff9e: xor    r9d,r9d
    0x2d5ffa1: mov    rdi,rbp
    0x2d5ffa4: mov    esi,r14d
    0x2d5ffa7: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d5ffac: mov    rdi,rbx
    0x2d5ffaf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d5ff30";
}
// XP2 pending 0x2d600a0
void GameCore::WorldBuilder::Map::Manager::Uninitialize() {
    /* XP2 assembly
    0x2d600a0: jmp    1f49e60 <GameCore::WorldBuilder::Map::Manager::ClearValueHandlers()@plt>
    */
    throw "TODO: reconstruct 0x2d600a0";
}
// XP2 pending 0x2d600b0
bool GameCore::WorldBuilder::Map::Manager::SetTerrain(GameCore::TerrainTypes eTerrainType, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d600b0: push   rbp
    0x2d600b1: push   r15
    0x2d600b3: push   r14
    0x2d600b5: push   r12
    0x2d600b7: push   rbx
    0x2d600b8: sub    rsp,0x20
    0x2d600bc: mov    r15,rdx
    0x2d600bf: mov    r14,rdi
    0x2d600c2: mov    DWORD PTR [rsp+0x14],esi
    0x2d600c6: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d600cb: mov    rcx,QWORD PTR [rax]
    0x2d600ce: mov    rdi,rax
    0x2d600d1: mov    rsi,r15
    0x2d600d4: call   QWORD PTR [rcx+0x70]
    0x2d600d7: mov    QWORD PTR [rsp+0x8],rax
    0x2d600dc: test   rax,rax
    0x2d600df: je     2d6016e
    0x2d600e5: call   1f96d00 <GameCore::Definitions::GetTerrainDefinitions()@plt>
    0x2d600ea: mov    esi,DWORD PTR [rsp+0x14]
    0x2d600ee: mov    rdi,rax
    0x2d600f1: call   1fb16d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::Find(unsigned int) const@plt>
    0x2d600f6: mov    r12,rax
    0x2d600f9: test   r12,r12
    0x2d600fc: je     2d6016e
    0x2d600fe: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d60103: call   1e22400 <GameCore::Map::Plot::Instance::GetContinentType() const@plt>
    0x2d60108: mov    ebx,eax
    0x2d6010a: mov    DWORD PTR [rsp+0x4],ebx
    0x2d6010e: mov    rdi,r12
    0x2d60111: call   1f998a0 <GameCore::Definition::Terrain::IsImpassable() const@plt>
    0x2d60116: test   al,al
    0x2d60118: jne    2d60126
    0x2d6011a: mov    rdi,r12
    0x2d6011d: call   1e31c40 <GameCore::Definition::Terrain::IsWater() const@plt>
    0x2d60122: test   al,al
    0x2d60124: je     2d60136
    0x2d60126: mov    rdi,r12
    0x2d60129: call   1f8d0e0 <GameCore::Definition::Terrain::IsMountain() const@plt>
    0x2d6012e: test   al,al
    0x2d60130: je     2d60175
    0x2d60132: mov    ebx,DWORD PTR [rsp+0x4]
    0x2d60136: cmp    ebx,0xffffffff
    0x2d60139: jne    2d6017d
    0x2d6013b: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d60140: mov    rdi,rax
    0x2d60143: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2d60148: mov    rbx,rax
    0x2d6014b: mov    rsi,QWORD PTR [rsp+0x8]
    0x2d60150: lea    rbp,[rsp+0x18]
    0x2d60155: mov    rdi,rbp
    0x2d60158: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d6015d: mov    rdi,rbx
    0x2d60160: mov    rsi,rbp
    0x2d60163: call   1f73b50 <GameCore::Map::Terrain::Builder::GetClosestContinentType(GameCore::PlotCoord) const@plt>
    0x2d60168: mov    DWORD PTR [rsp+0x4],eax
    0x2d6016c: jmp    2d6017d
    0x2d6016e: xor    eax,eax
    0x2d60170: jmp    2d6030c
    0x2d60175: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x2d6017d: mov    rdi,r12
    0x2d60180: call   1e31c40 <GameCore::Definition::Terrain::IsWater() const@plt>
    0x2d60185: cmp    DWORD PTR [rsp+0x4],0xffffffff
    0x2d6018a: jne    2d60198
    0x2d6018c: test   al,al
    0x2d6018e: jne    2d60198
    0x2d60190: mov    DWORD PTR [rsp+0x4],0x0
    0x2d60198: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d6019d: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x2d601a2: mov    ebp,eax
    0x2d601a4: mov    rdi,r12
    0x2d601a7: call   1e31c40 <GameCore::Definition::Terrain::IsWater() const@plt>
    0x2d601ac: mov    ebx,eax
    0x2d601ae: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d601b3: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2d601b8: xor    bl,0x1
    0x2d601bb: test   bpl,bpl
    0x2d601be: jne    2d60264
    0x2d601c4: cmp    eax,0xffffffff
    0x2d601c7: je     2d60264
    0x2d601cd: test   bl,bl
    0x2d601cf: jne    2d60264
    0x2d601d5: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d601da: call   1fb8de0 <GameCore::Map::Plot::Instance::IsRiver() const@plt>
    0x2d601df: test   al,al
    0x2d601e1: je     2d60275
    0x2d601e7: xor    esi,esi
    0x2d601e9: mov    ecx,0x5
    0x2d601ee: xor    r8d,r8d
    0x2d601f1: mov    rdi,r14
    0x2d601f4: mov    rdx,r15
    0x2d601f7: call   1f37fa0 <GameCore::WorldBuilder::Map::Manager::EditRiver(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d601fc: xor    esi,esi
    0x2d601fe: mov    ecx,0x4
    0x2d60203: xor    r8d,r8d
    0x2d60206: mov    rdi,r14
    0x2d60209: mov    rdx,r15
    0x2d6020c: call   1f37fa0 <GameCore::WorldBuilder::Map::Manager::EditRiver(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d60211: xor    esi,esi
    0x2d60213: mov    ecx,0x3
    0x2d60218: xor    r8d,r8d
    0x2d6021b: mov    rdi,r14
    0x2d6021e: mov    rdx,r15
    0x2d60221: call   1f37fa0 <GameCore::WorldBuilder::Map::Manager::EditRiver(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d60226: xor    esi,esi
    0x2d60228: mov    ecx,0x2
    0x2d6022d: xor    r8d,r8d
    0x2d60230: mov    rdi,r14
    0x2d60233: mov    rdx,r15
    0x2d60236: call   1f37fa0 <GameCore::WorldBuilder::Map::Manager::EditRiver(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d6023b: xor    esi,esi
    0x2d6023d: mov    ecx,0x1
    0x2d60242: xor    r8d,r8d
    0x2d60245: mov    rdi,r14
    0x2d60248: mov    rdx,r15
    0x2d6024b: call   1f37fa0 <GameCore::WorldBuilder::Map::Manager::EditRiver(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d60250: xor    esi,esi
    0x2d60252: xor    ecx,ecx
    0x2d60254: xor    r8d,r8d
    0x2d60257: mov    rdi,r14
    0x2d6025a: mov    rdx,r15
    0x2d6025d: call   1f37fa0 <GameCore::WorldBuilder::Map::Manager::EditRiver(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d60262: jmp    2d60275
    0x2d60264: cmp    eax,0xffffffff
    0x2d60267: setne  al
    0x2d6026a: and    al,bl
    0x2d6026c: and    bpl,al
    0x2d6026f: cmp    bpl,0x1
    0x2d60273: jne    2d602f0
    0x2d60275: xor    esi,esi
    0x2d60277: mov    ecx,0x5
    0x2d6027c: xor    r8d,r8d
    0x2d6027f: mov    rdi,r14
    0x2d60282: mov    rdx,r15
    0x2d60285: call   1ea4980 <GameCore::WorldBuilder::Map::Manager::EditCliff(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d6028a: xor    esi,esi
    0x2d6028c: mov    ecx,0x4
    0x2d60291: xor    r8d,r8d
    0x2d60294: mov    rdi,r14
    0x2d60297: mov    rdx,r15
    0x2d6029a: call   1ea4980 <GameCore::WorldBuilder::Map::Manager::EditCliff(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d6029f: xor    esi,esi
    0x2d602a1: mov    ecx,0x3
    0x2d602a6: xor    r8d,r8d
    0x2d602a9: mov    rdi,r14
    0x2d602ac: mov    rdx,r15
    0x2d602af: call   1ea4980 <GameCore::WorldBuilder::Map::Manager::EditCliff(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d602b4: xor    esi,esi
    0x2d602b6: mov    ecx,0x2
    0x2d602bb: xor    r8d,r8d
    0x2d602be: mov    rdi,r14
    0x2d602c1: mov    rdx,r15
    0x2d602c4: call   1ea4980 <GameCore::WorldBuilder::Map::Manager::EditCliff(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d602c9: xor    esi,esi
    0x2d602cb: mov    ecx,0x1
    0x2d602d0: xor    r8d,r8d
    0x2d602d3: mov    rdi,r14
    0x2d602d6: mov    rdx,r15
    0x2d602d9: call   1ea4980 <GameCore::WorldBuilder::Map::Manager::EditCliff(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d602de: xor    esi,esi
    0x2d602e0: xor    ecx,ecx
    0x2d602e2: xor    r8d,r8d
    0x2d602e5: mov    rdi,r14
    0x2d602e8: mov    rdx,r15
    0x2d602eb: call   1ea4980 <GameCore::WorldBuilder::Map::Manager::EditCliff(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d602f0: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d602f5: lea    rsi,[rsp+0x14]
    0x2d602fa: lea    rdx,[rsp+0x4]
    0x2d602ff: lea    rcx,[rsp+0x8]
    0x2d60304: mov    rdi,rax
    0x2d60307: call   1f37560 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetTerrain, GameCore::TerrainTypes&, GameCore::ContinentTypes&, GameCore::Map::Plot::Instance*&>(GameCore::TerrainTypes&, GameCore::ContinentTypes&, GameCore::Map::Plot::Instance*&)@plt>
    0x2d6030c: add    rsp,0x20
    0x2d60310: pop    rbx
    0x2d60311: pop    r12
    0x2d60313: pop    r14
    0x2d60315: pop    r15
    0x2d60317: pop    rbp
    0x2d60318: ret
    */
    throw "TODO: reconstruct 0x2d600b0";
}
// XP2 pending 0x2d60610
bool GameCore::WorldBuilder::Map::Manager::SetContinent(GameCore::ContinentTypes eContinentType, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d60610: push   rbp
    0x2d60611: push   rbx
    0x2d60612: sub    rsp,0x18
    0x2d60616: mov    rbx,rdx
    0x2d60619: mov    DWORD PTR [rsp+0x4],esi
    0x2d6061d: cmp    esi,0xffffffff
    0x2d60620: je     2d606ab
    0x2d60626: call   1f0ff20 <GameCore::Definitions::GetContinentDefinitions()@plt>
    0x2d6062b: mov    esi,DWORD PTR [rsp+0x4]
    0x2d6062f: mov    rdi,rax
    0x2d60632: call   1f836a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Continent>::Find(unsigned int) const@plt>
    0x2d60637: test   rax,rax
    0x2d6063a: je     2d606ab
    0x2d6063c: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d60641: mov    rcx,QWORD PTR [rax]
    0x2d60644: mov    rdi,rax
    0x2d60647: mov    rsi,rbx
    0x2d6064a: call   QWORD PTR [rcx+0x70]
    0x2d6064d: mov    rbx,rax
    0x2d60650: mov    QWORD PTR [rsp+0x8],rbx
    0x2d60655: mov    rdi,rbx
    0x2d60658: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x2d6065d: test   al,al
    0x2d6065f: je     2d60672
    0x2d60661: mov    rbx,QWORD PTR [rsp+0x8]
    0x2d60666: mov    rdi,rbx
    0x2d60669: call   1fb8870 <GameCore::Map::Plot::Instance::IsLake() const@plt>
    0x2d6066e: test   al,al
    0x2d60670: je     2d6067b
    0x2d60672: xor    ebp,ebp
    0x2d60674: test   rbx,rbx
    0x2d60677: jne    2d60693
    0x2d60679: jmp    2d606ab
    0x2d6067b: mov    rbx,QWORD PTR [rsp+0x8]
    0x2d60680: mov    rdi,rbx
    0x2d60683: call   1fb91e0 <GameCore::Map::Plot::Instance::IsNaturalWonder() const@plt>
    0x2d60688: mov    ebp,eax
    0x2d6068a: xor    bpl,0x1
    0x2d6068e: test   rbx,rbx
    0x2d60691: je     2d606ab
    0x2d60693: mov    rdi,rbx
    0x2d60696: call   1e22400 <GameCore::Map::Plot::Instance::GetContinentType() const@plt>
    0x2d6069b: cmp    eax,DWORD PTR [rsp+0x4]
    0x2d6069f: sete   al
    0x2d606a2: or     bpl,al
    0x2d606a5: cmp    bpl,0x1
    0x2d606a9: jne    2d606b4
    0x2d606ab: xor    eax,eax
    0x2d606ad: add    rsp,0x18
    0x2d606b1: pop    rbx
    0x2d606b2: pop    rbp
    0x2d606b3: ret
    0x2d606b4: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d606b9: mov    rbx,rax
    0x2d606bc: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d606c1: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x2d606c6: mov    DWORD PTR [rsp+0x14],eax
    0x2d606ca: lea    rsi,[rsp+0x14]
    0x2d606cf: lea    rdx,[rsp+0x4]
    0x2d606d4: lea    rcx,[rsp+0x8]
    0x2d606d9: mov    rdi,rbx
    0x2d606dc: call   1f5eb00 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetTerrain, GameCore::TerrainTypes, GameCore::ContinentTypes&, GameCore::Map::Plot::Instance*&>(GameCore::TerrainTypes&&, GameCore::ContinentTypes&, GameCore::Map::Plot::Instance*&)@plt>
    0x2d606e1: jmp    2d606ad
    */
    throw "TODO: reconstruct 0x2d60610";
}
// XP2 pending 0x2d606f0
bool GameCore::WorldBuilder::Map::Manager::SetFeature(GameCore::FeatureTypes eFeatureType, GameCore::DirectionTypes eFeatureDirection, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d606f0: push   rbx
    0x2d606f1: sub    rsp,0x10
    0x2d606f5: mov    rbx,rcx
    0x2d606f8: mov    DWORD PTR [rsp+0x4],esi
    0x2d606fc: mov    DWORD PTR [rsp],edx
    0x2d606ff: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d60704: mov    rcx,QWORD PTR [rax]
    0x2d60707: mov    rdi,rax
    0x2d6070a: mov    rsi,rbx
    0x2d6070d: call   QWORD PTR [rcx+0x70]
    0x2d60710: mov    QWORD PTR [rsp+0x8],rax
    0x2d60715: test   rax,rax
    0x2d60718: je     2d60736
    0x2d6071a: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6071f: lea    rsi,[rsp+0x4]
    0x2d60724: mov    rdx,rsp
    0x2d60727: lea    rcx,[rsp+0x8]
    0x2d6072c: mov    rdi,rax
    0x2d6072f: call   1f7ddf0 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetFeature, GameCore::FeatureTypes&, GameCore::DirectionTypes&, GameCore::Map::Plot::Instance*&>(GameCore::FeatureTypes&, GameCore::DirectionTypes&, GameCore::Map::Plot::Instance*&)@plt>
    0x2d60734: jmp    2d60738
    0x2d60736: xor    eax,eax
    0x2d60738: add    rsp,0x10
    0x2d6073c: pop    rbx
    0x2d6073d: ret
    */
    throw "TODO: reconstruct 0x2d606f0";
}
// XP2 pending 0x2d60830
bool GameCore::WorldBuilder::Map::Manager::SetResource(GameCore::ResourceTypes eResourceType, int iAmount, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d60830: push   rbx
    0x2d60831: sub    rsp,0x10
    0x2d60835: mov    rbx,rcx
    0x2d60838: mov    DWORD PTR [rsp+0x4],esi
    0x2d6083c: mov    DWORD PTR [rsp],edx
    0x2d6083f: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d60844: mov    rcx,QWORD PTR [rax]
    0x2d60847: mov    rdi,rax
    0x2d6084a: mov    rsi,rbx
    0x2d6084d: call   QWORD PTR [rcx+0x70]
    0x2d60850: mov    QWORD PTR [rsp+0x8],rax
    0x2d60855: test   rax,rax
    0x2d60858: je     2d60876
    0x2d6085a: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d6085f: lea    rsi,[rsp+0x4]
    0x2d60864: mov    rdx,rsp
    0x2d60867: lea    rcx,[rsp+0x8]
    0x2d6086c: mov    rdi,rax
    0x2d6086f: call   1e6c6a0 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetResource, GameCore::ResourceTypes&, int&, GameCore::Map::Plot::Instance*&>(GameCore::ResourceTypes&, int&, GameCore::Map::Plot::Instance*&)@plt>
    0x2d60874: jmp    2d60878
    0x2d60876: xor    eax,eax
    0x2d60878: add    rsp,0x10
    0x2d6087c: pop    rbx
    0x2d6087d: ret
    */
    throw "TODO: reconstruct 0x2d60830";
}
// XP2 pending 0x2d60740
bool GameCore::WorldBuilder::Map::Manager::SetImprovement(GameCore::ImprovementTypes eImprovementType, GameCore::PlayerTypes eOwner, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d60740: push   rbx
    0x2d60741: sub    rsp,0x10
    0x2d60745: mov    rbx,rcx
    0x2d60748: mov    DWORD PTR [rsp+0x4],esi
    0x2d6074c: mov    DWORD PTR [rsp],edx
    0x2d6074f: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d60754: mov    rcx,QWORD PTR [rax]
    0x2d60757: mov    rdi,rax
    0x2d6075a: mov    rsi,rbx
    0x2d6075d: call   QWORD PTR [rcx+0x70]
    0x2d60760: mov    QWORD PTR [rsp+0x8],rax
    0x2d60765: test   rax,rax
    0x2d60768: je     2d6081d
    0x2d6076e: cmp    DWORD PTR [rsp+0x4],0xffffffff
    0x2d60773: je     2d607d7
    0x2d60775: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x2d6077a: mov    esi,DWORD PTR [rsp+0x4]
    0x2d6077e: mov    rdi,rax
    0x2d60781: call   1e4a8e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::Find(unsigned int) const@plt>
    0x2d60786: mov    rbx,rax
    0x2d60789: test   rbx,rbx
    0x2d6078c: je     2d6081d
    0x2d60792: mov    rdi,rbx
    0x2d60795: call   1f11860 <GameCore::Definition::Improvement::IsBarbarianCamp() const@plt>
    0x2d6079a: test   al,al
    0x2d6079c: je     2d607cb
    0x2d6079e: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d607a3: mov    rdi,rax
    0x2d607a6: call   1f05ea0 <GameCore::Player::Manager::GetAliveBarbarianIDs() const@plt>
    0x2d607ab: mov    rbx,rax
    0x2d607ae: mov    rdi,rbx
    0x2d607b1: call   1e2e8d0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2d607b6: test   eax,eax
    0x2d607b8: je     2d6081d
    0x2d607ba: xor    esi,esi
    0x2d607bc: mov    rdi,rbx
    0x2d607bf: call   1fa5730 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::at(unsigned int) const@plt>
    0x2d607c4: mov    eax,DWORD PTR [rax]
    0x2d607c6: mov    DWORD PTR [rsp],eax
    0x2d607c9: jmp    2d607de
    0x2d607cb: mov    rdi,rbx
    0x2d607ce: call   1f55110 <GameCore::Definition::Improvement::IsGoody() const@plt>
    0x2d607d3: test   al,al
    0x2d607d5: je     2d607fa
    0x2d607d7: mov    DWORD PTR [rsp],0xffffffff
    0x2d607de: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d607e3: lea    rsi,[rsp+0x4]
    0x2d607e8: mov    rdx,rsp
    0x2d607eb: lea    rcx,[rsp+0x8]
    0x2d607f0: mov    rdi,rax
    0x2d607f3: call   1f70780 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetImprovement, GameCore::ImprovementTypes&, GameCore::PlayerTypes&, GameCore::Map::Plot::Instance*&>(GameCore::ImprovementTypes&, GameCore::PlayerTypes&, GameCore::Map::Plot::Instance*&)@plt>
    0x2d607f8: jmp    2d6081f
    0x2d607fa: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2d607ff: mov    esi,DWORD PTR [rsp]
    0x2d60802: mov    rdi,rax
    0x2d60805: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2d6080a: test   al,al
    0x2d6080c: je     2d6081d
    0x2d6080e: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d60813: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2d60818: cmp    eax,DWORD PTR [rsp]
    0x2d6081b: je     2d607de
    0x2d6081d: xor    eax,eax
    0x2d6081f: add    rsp,0x10
    0x2d60823: pop    rbx
    0x2d60824: ret
    */
    throw "TODO: reconstruct 0x2d60740";
}
// XP2 pending 0x2d60880
bool GameCore::WorldBuilder::Map::Manager::SetRoute(GameCore::RouteTypes eRouteType, bool bPillaged, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d60880: push   rbx
    0x2d60881: sub    rsp,0x10
    0x2d60885: mov    rbx,rcx
    0x2d60888: mov    DWORD PTR [rsp+0x4],esi
    0x2d6088c: cmp    esi,0xffffffff
    0x2d6088f: setne  al
    0x2d60892: and    al,dl
    0x2d60894: mov    BYTE PTR [rsp+0x3],al
    0x2d60898: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d6089d: mov    rcx,QWORD PTR [rax]
    0x2d608a0: mov    rdi,rax
    0x2d608a3: mov    rsi,rbx
    0x2d608a6: call   QWORD PTR [rcx+0x70]
    0x2d608a9: mov    QWORD PTR [rsp+0x8],rax
    0x2d608ae: test   rax,rax
    0x2d608b1: je     2d608cd
    0x2d608b3: mov    rdi,rax
    0x2d608b6: call   1fb9140 <GameCore::Map::Plot::Instance::IsImpassable() const@plt>
    0x2d608bb: test   al,al
    0x2d608bd: jne    2d608cd
    0x2d608bf: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d608c4: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x2d608c9: test   al,al
    0x2d608cb: je     2d608d5
    0x2d608cd: xor    eax,eax
    0x2d608cf: add    rsp,0x10
    0x2d608d3: pop    rbx
    0x2d608d4: ret
    0x2d608d5: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d608da: call   1fb9490 <GameCore::Map::Plot::Instance::GetRouteType() const@plt>
    0x2d608df: cmp    eax,DWORD PTR [rsp+0x4]
    0x2d608e3: jne    2d608fb
    0x2d608e5: mov    rdi,QWORD PTR [rsp+0x8]
    0x2d608ea: call   1fb88a8 <GameCore::Map::Plot::Instance::IsRoutePillaged() const@plt>
    0x2d608ef: movzx  eax,al
    0x2d608f2: movzx  ecx,BYTE PTR [rsp+0x3]
    0x2d608f7: cmp    eax,ecx
    0x2d608f9: je     2d608cd
    0x2d608fb: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d60900: lea    rsi,[rsp+0x4]
    0x2d60905: lea    rdx,[rsp+0x3]
    0x2d6090a: lea    rcx,[rsp+0x8]
    0x2d6090f: mov    rdi,rax
    0x2d60912: call   1f84010 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetRoute, GameCore::RouteTypes&, bool&, GameCore::Map::Plot::Instance*&>(GameCore::RouteTypes&, bool&, GameCore::Map::Plot::Instance*&)@plt>
    0x2d60917: jmp    2d608cf
    */
    throw "TODO: reconstruct 0x2d60880";
}
// XP2 pending 0x2d60320
GameCore::WorldBuilder::Command::IResultCode GameCore::WorldBuilder::Map::Manager::EditRiver(bool bAdd, const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eEdge, bool bForceOperation) {
    /* XP2 assembly
    0x2d60320: push   rbp
    0x2d60321: push   r15
    0x2d60323: push   r14
    0x2d60325: push   r13
    0x2d60327: push   r12
    0x2d60329: push   rbx
    0x2d6032a: sub    rsp,0x18
    0x2d6032e: mov    r14d,r8d
    0x2d60331: mov    ebp,ecx
    0x2d60333: mov    r13,rdx
    0x2d60336: mov    r15,rdi
    0x2d60339: mov    BYTE PTR [rsp+0x3],sil
    0x2d6033e: mov    DWORD PTR [rsp+0x4],ebp
    0x2d60342: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d60347: mov    rbx,rax
    0x2d6034a: lea    rdi,[rsp+0x8]
    0x2d6034f: mov    rsi,rbx
    0x2d60352: mov    rdx,r13
    0x2d60355: mov    ecx,ebp
    0x2d60357: call   1f6eb70 <GameCore::Map::IInstance::GetAdjacentPlotLocation(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2d6035c: mov    rdi,rbx
    0x2d6035f: mov    rsi,r13
    0x2d60362: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x2d60367: mov    r12d,0x2742d90b
    0x2d6036d: test   al,al
    0x2d6036f: je     2d6048a
    0x2d60375: lea    rsi,[rsp+0x8]
    0x2d6037a: mov    rdi,rbx
    0x2d6037d: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x2d60382: test   al,al
    0x2d60384: je     2d6048a
    0x2d6038a: cmp    BYTE PTR [rsp+0x3],0x0
    0x2d6038f: mov    esi,DWORD PTR [rsp+0x4]
    0x2d60393: je     2d603a1
    0x2d60395: xor    edx,edx
    0x2d60397: mov    rdi,r13
    0x2d6039a: call   1f20700 <GameCore::WorldBuilder::Map::CommandEditRiver::CanAddRiver(GameCore::PlotCoord const&, GameCore::DirectionTypes, std::__1::vector<GameCore::PlotCoord, std::__1::allocator<GameCore::PlotCoord> >*)@plt>
    0x2d6039f: jmp    2d603a9
    0x2d603a1: mov    rdi,r13
    0x2d603a4: call   1faab10 <GameCore::WorldBuilder::Map::CommandEditRiver::CanRemoveRiver(GameCore::PlotCoord const&, GameCore::DirectionTypes)@plt>
    0x2d603a9: mov    r12d,eax
    0x2d603ac: test   r12d,r12d
    0x2d603af: jne    2d6048a
    0x2d603b5: mov    rax,QWORD PTR [rbx]
    0x2d603b8: mov    rdi,rbx
    0x2d603bb: mov    rsi,r13
    0x2d603be: call   QWORD PTR [rax+0x70]
    0x2d603c1: mov    QWORD PTR [rsp+0x10],rax
    0x2d603c6: mov    ecx,DWORD PTR [rsp+0x4]
    0x2d603ca: cmp    rcx,0x5
    0x2d603ce: ja     2d60420
    0x2d603d0: lea    rdx,[rip+0x2297fd]        # 2f89bd4 <typeinfo name for GameCore::WorldBuilder::District::PillagedHandler+0xc4>
    0x2d603d7: movsxd rcx,DWORD PTR [rdx+rcx*4]
    0x2d603db: add    rcx,rdx
    0x2d603de: jmp    rcx
    0x2d603e0: movzx  esi,BYTE PTR [rsp+0x3]
    0x2d603e5: movzx  r8d,r14b
    0x2d603e9: lea    rdx,[rsp+0x8]
    0x2d603ee: mov    ecx,0x3
    0x2d603f3: jmp    2d6047f
    0x2d603f8: mov    rdi,rax
    0x2d603fb: call   1fb9158 <GameCore::Map::Plot::Instance::IsWOfRiver() const@plt>
    0x2d60400: jmp    2d60414
    0x2d60402: mov    rdi,rax
    0x2d60405: call   1fb8fa8 <GameCore::Map::Plot::Instance::IsNWOfRiver() const@plt>
    0x2d6040a: jmp    2d60414
    0x2d6040c: mov    rdi,rax
    0x2d6040f: call   1fb8e50 <GameCore::Map::Plot::Instance::IsNEOfRiver() const@plt>
    0x2d60414: movzx  eax,al
    0x2d60417: movzx  ecx,BYTE PTR [rsp+0x3]
    0x2d6041c: cmp    eax,ecx
    0x2d6041e: jne    2d6042b
    0x2d60420: mov    r12d,0x2742d90b
    0x2d60426: test   r14b,r14b
    0x2d60429: je     2d6048a
    0x2d6042b: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d60430: lea    rsi,[rsp+0x3]
    0x2d60435: lea    rdx,[rsp+0x4]
    0x2d6043a: lea    rcx,[rsp+0x10]
    0x2d6043f: mov    rdi,rax
    0x2d60442: call   1f21390 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandEditRiver, bool&, GameCore::DirectionTypes&, GameCore::Map::Plot::Instance*&>(bool&, GameCore::DirectionTypes&, GameCore::Map::Plot::Instance*&)@plt>
    0x2d60447: xor    ecx,ecx
    0x2d60449: test   al,al
    0x2d6044b: mov    r12d,0x2742d90b
    0x2d60451: cmovne r12d,ecx
    0x2d60455: jmp    2d6048a
    0x2d60457: movzx  esi,BYTE PTR [rsp+0x3]
    0x2d6045c: movzx  r8d,r14b
    0x2d60460: lea    rdx,[rsp+0x8]
    0x2d60465: mov    ecx,0x1
    0x2d6046a: jmp    2d6047f
    0x2d6046c: movzx  esi,BYTE PTR [rsp+0x3]
    0x2d60471: movzx  r8d,r14b
    0x2d60475: lea    rdx,[rsp+0x8]
    0x2d6047a: mov    ecx,0x2
    0x2d6047f: mov    rdi,r15
    0x2d60482: call   1f37fa0 <GameCore::WorldBuilder::Map::Manager::EditRiver(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d60487: mov    r12d,eax
    0x2d6048a: mov    eax,r12d
    0x2d6048d: add    rsp,0x18
    0x2d60491: pop    rbx
    0x2d60492: pop    r12
    0x2d60494: pop    r13
    0x2d60496: pop    r14
    0x2d60498: pop    r15
    0x2d6049a: pop    rbp
    0x2d6049b: ret
    */
    throw "TODO: reconstruct 0x2d60320";
}
// XP2 pending 0x2d60920
bool GameCore::WorldBuilder::Map::Manager::DoesPlotBorderRiver(const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d60920: push   rbp
    0x2d60921: push   r15
    0x2d60923: push   r14
    0x2d60925: push   r12
    0x2d60927: push   rbx
    0x2d60928: sub    rsp,0x10
    0x2d6092c: mov    r14,rsi
    0x2d6092f: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d60934: mov    r12,rax
    0x2d60937: mov    rdi,r12
    0x2d6093a: mov    rsi,r14
    0x2d6093d: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x2d60942: test   al,al
    0x2d60944: je     2d60a45
    0x2d6094a: mov    rax,QWORD PTR [r12]
    0x2d6094e: mov    rdi,r12
    0x2d60951: mov    rsi,r14
    0x2d60954: call   QWORD PTR [rax+0x70]
    0x2d60957: mov    rbp,rax
    0x2d6095a: mov    rdi,rbp
    0x2d6095d: call   1fb8e50 <GameCore::Map::Plot::Instance::IsNEOfRiver() const@plt>
    0x2d60962: mov    r15d,eax
    0x2d60965: mov    rdi,rbp
    0x2d60968: call   1fb9158 <GameCore::Map::Plot::Instance::IsWOfRiver() const@plt>
    0x2d6096d: mov    ebx,eax
    0x2d6096f: or     bl,r15b
    0x2d60972: mov    rdi,rbp
    0x2d60975: call   1fb8fa8 <GameCore::Map::Plot::Instance::IsNWOfRiver() const@plt>
    0x2d6097a: mov    ebp,eax
    0x2d6097c: or     bpl,bl
    0x2d6097f: mov    rbx,rsp
    0x2d60982: xor    ecx,ecx
    0x2d60984: mov    rdi,rbx
    0x2d60987: mov    rsi,r12
    0x2d6098a: mov    rdx,r14
    0x2d6098d: call   1f6eb70 <GameCore::Map::IInstance::GetAdjacentPlotLocation(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2d60992: mov    rdi,r12
    0x2d60995: mov    rsi,rbx
    0x2d60998: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x2d6099d: test   al,al
    0x2d6099f: je     2d609b9
    0x2d609a1: mov    rax,QWORD PTR [r12]
    0x2d609a5: mov    rsi,rsp
    0x2d609a8: mov    rdi,r12
    0x2d609ab: call   QWORD PTR [rax+0x70]
    0x2d609ae: mov    rdi,rax
    0x2d609b1: call   1fb8e50 <GameCore::Map::Plot::Instance::IsNEOfRiver() const@plt>
    0x2d609b6: or     bpl,al
    0x2d609b9: lea    rdi,[rsp+0x8]
    0x2d609be: mov    ecx,0x4
    0x2d609c3: mov    rsi,r12
    0x2d609c6: mov    rdx,r14
    0x2d609c9: call   1f6eb70 <GameCore::Map::IInstance::GetAdjacentPlotLocation(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2d609ce: mov    rax,QWORD PTR [rsp+0x8]
    0x2d609d3: mov    QWORD PTR [rsp],rax
    0x2d609d7: mov    rsi,rsp
    0x2d609da: mov    rdi,r12
    0x2d609dd: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x2d609e2: test   al,al
    0x2d609e4: je     2d609fe
    0x2d609e6: mov    rax,QWORD PTR [r12]
    0x2d609ea: mov    rsi,rsp
    0x2d609ed: mov    rdi,r12
    0x2d609f0: call   QWORD PTR [rax+0x70]
    0x2d609f3: mov    rdi,rax
    0x2d609f6: call   1fb9158 <GameCore::Map::Plot::Instance::IsWOfRiver() const@plt>
    0x2d609fb: or     bpl,al
    0x2d609fe: lea    rdi,[rsp+0x8]
    0x2d60a03: mov    ecx,0x5
    0x2d60a08: mov    rsi,r12
    0x2d60a0b: mov    rdx,r14
    0x2d60a0e: call   1f6eb70 <GameCore::Map::IInstance::GetAdjacentPlotLocation(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2d60a13: mov    rax,QWORD PTR [rsp+0x8]
    0x2d60a18: mov    QWORD PTR [rsp],rax
    0x2d60a1c: mov    rsi,rsp
    0x2d60a1f: mov    rdi,r12
    0x2d60a22: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x2d60a27: test   al,al
    0x2d60a29: je     2d60a47
    0x2d60a2b: mov    rax,QWORD PTR [r12]
    0x2d60a2f: mov    rsi,rsp
    0x2d60a32: mov    rdi,r12
    0x2d60a35: call   QWORD PTR [rax+0x70]
    0x2d60a38: mov    rdi,rax
    0x2d60a3b: call   1fb8fa8 <GameCore::Map::Plot::Instance::IsNWOfRiver() const@plt>
    0x2d60a40: or     bpl,al
    0x2d60a43: jmp    2d60a47
    0x2d60a45: xor    ebp,ebp
    0x2d60a47: mov    eax,ebp
    0x2d60a49: add    rsp,0x10
    0x2d60a4d: pop    rbx
    0x2d60a4e: pop    r12
    0x2d60a50: pop    r14
    0x2d60a52: pop    r15
    0x2d60a54: pop    rbp
    0x2d60a55: ret
    */
    throw "TODO: reconstruct 0x2d60920";
}
// XP2 pending 0x2d604a0
bool GameCore::WorldBuilder::Map::Manager::EditCliff(bool bAdd, const GameCore::PlotCoord & kLocation, GameCore::DirectionTypes eEdge, bool bForceOperation) {
    /* XP2 assembly
    0x2d604a0: push   rbp
    0x2d604a1: push   r15
    0x2d604a3: push   r14
    0x2d604a5: push   r12
    0x2d604a7: push   rbx
    0x2d604a8: sub    rsp,0x20
    0x2d604ac: mov    r14d,r8d
    0x2d604af: mov    ebp,ecx
    0x2d604b1: mov    r12,rdx
    0x2d604b4: mov    r15,rdi
    0x2d604b7: mov    BYTE PTR [rsp+0x7],sil
    0x2d604bc: mov    DWORD PTR [rsp+0x14],ebp
    0x2d604c0: call   1faa8a0 <GameCore::Map::EditInstance()@plt>
    0x2d604c5: mov    rbx,rax
    0x2d604c8: lea    rdi,[rsp+0x8]
    0x2d604cd: mov    rsi,rbx
    0x2d604d0: mov    rdx,r12
    0x2d604d3: mov    ecx,ebp
    0x2d604d5: call   1f6eb70 <GameCore::Map::IInstance::GetAdjacentPlotLocation(GameCore::PlotCoord const&, GameCore::DirectionTypes) const@plt>
    0x2d604da: mov    rdi,rbx
    0x2d604dd: mov    rsi,r12
    0x2d604e0: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x2d604e5: test   al,al
    0x2d604e7: je     2d605ac
    0x2d604ed: lea    rsi,[rsp+0x8]
    0x2d604f2: mov    rdi,rbx
    0x2d604f5: call   1e95500 <GameCore::Map::IInstance::IsPlot(GameCore::PlotCoord const&) const@plt>
    0x2d604fa: test   al,al
    0x2d604fc: je     2d605ac
    0x2d60502: cmp    BYTE PTR [rsp+0x7],0x0
    0x2d60507: je     2d6053c
    0x2d60509: mov    rax,QWORD PTR [rbx]
    0x2d6050c: mov    rdi,rbx
    0x2d6050f: mov    rsi,r12
    0x2d60512: call   QWORD PTR [rax+0x78]
    0x2d60515: mov    rdi,rax
    0x2d60518: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x2d6051d: mov    ebp,eax
    0x2d6051f: mov    rax,QWORD PTR [rbx]
    0x2d60522: lea    rsi,[rsp+0x8]
    0x2d60527: mov    rdi,rbx
    0x2d6052a: call   QWORD PTR [rax+0x78]
    0x2d6052d: mov    rdi,rax
    0x2d60530: call   1fb9660 <GameCore::Map::Plot::Instance::IsWater() const@plt>
    0x2d60535: xor    al,bpl
    0x2d60538: cmp    al,0x1
    0x2d6053a: jne    2d605ac
    0x2d6053c: mov    rax,QWORD PTR [rbx]
    0x2d6053f: mov    rdi,rbx
    0x2d60542: mov    rsi,r12
    0x2d60545: call   QWORD PTR [rax+0x70]
    0x2d60548: mov    QWORD PTR [rsp+0x18],rax
    0x2d6054d: mov    ecx,DWORD PTR [rsp+0x14]
    0x2d60551: cmp    rcx,0x5
    0x2d60555: ja     2d605a7
    0x2d60557: lea    rdx,[rip+0x22968e]        # 2f89bec <typeinfo name for GameCore::WorldBuilder::District::PillagedHandler+0xdc>
    0x2d6055e: movsxd rcx,DWORD PTR [rdx+rcx*4]
    0x2d60562: add    rcx,rdx
    0x2d60565: jmp    rcx
    0x2d60567: movzx  esi,BYTE PTR [rsp+0x7]
    0x2d6056c: movzx  r8d,r14b
    0x2d60570: lea    rdx,[rsp+0x8]
    0x2d60575: mov    ecx,0x3
    0x2d6057a: jmp    2d60601
    0x2d6057f: mov    rdi,rax
    0x2d60582: call   1fb8eb0 <GameCore::Map::Plot::Instance::IsWOfCliff() const@plt>
    0x2d60587: jmp    2d6059b
    0x2d60589: mov    rdi,rax
    0x2d6058c: call   1fb8d20 <GameCore::Map::Plot::Instance::IsNWOfCliff() const@plt>
    0x2d60591: jmp    2d6059b
    0x2d60593: mov    rdi,rax
    0x2d60596: call   1fb8d28 <GameCore::Map::Plot::Instance::IsNEOfCliff() const@plt>
    0x2d6059b: movzx  eax,al
    0x2d6059e: movzx  ecx,BYTE PTR [rsp+0x7]
    0x2d605a3: cmp    eax,ecx
    0x2d605a5: jne    2d605bb
    0x2d605a7: test   r14b,r14b
    0x2d605aa: jne    2d605bb
    0x2d605ac: xor    eax,eax
    0x2d605ae: add    rsp,0x20
    0x2d605b2: pop    rbx
    0x2d605b3: pop    r12
    0x2d605b5: pop    r14
    0x2d605b7: pop    r15
    0x2d605b9: pop    rbp
    0x2d605ba: ret
    0x2d605bb: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d605c0: lea    rsi,[rsp+0x7]
    0x2d605c5: lea    rdx,[rsp+0x14]
    0x2d605ca: lea    rcx,[rsp+0x18]
    0x2d605cf: mov    rdi,rax
    0x2d605d2: call   1f208a0 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandEditCliff, bool&, GameCore::DirectionTypes&, GameCore::Map::Plot::Instance*&>(bool&, GameCore::DirectionTypes&, GameCore::Map::Plot::Instance*&)@plt>
    0x2d605d7: jmp    2d60609
    0x2d605d9: movzx  esi,BYTE PTR [rsp+0x7]
    0x2d605de: movzx  r8d,r14b
    0x2d605e2: lea    rdx,[rsp+0x8]
    0x2d605e7: mov    ecx,0x1
    0x2d605ec: jmp    2d60601
    0x2d605ee: movzx  esi,BYTE PTR [rsp+0x7]
    0x2d605f3: movzx  r8d,r14b
    0x2d605f7: lea    rdx,[rsp+0x8]
    0x2d605fc: mov    ecx,0x2
    0x2d60601: mov    rdi,r15
    0x2d60604: call   1ea4980 <GameCore::WorldBuilder::Map::Manager::EditCliff(bool, GameCore::PlotCoord const&, GameCore::DirectionTypes, bool)@plt>
    0x2d60609: jmp    2d605ae
    */
    throw "TODO: reconstruct 0x2d604a0";
}
// XP2 pending 0x2d60a60
bool GameCore::WorldBuilder::Map::Manager::SetRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kLocation) {
    /* XP2 assembly
    0x2d60a60: push   r14
    0x2d60a62: push   rbx
    0x2d60a63: push   rax
    0x2d60a64: mov    BYTE PTR [rsp+0x3],sil
    0x2d60a69: mov    r14,rcx
    0x2d60a6c: mov    DWORD PTR [rsp+0x4],edx
    0x2d60a70: cmp    edx,0x3f
    0x2d60a73: ja     2d60ab8
    0x2d60a75: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d60a7a: mov    rdi,rax
    0x2d60a7d: call   1f4b3b0 <GameCore::Map::Instance::GetPlayerVisibility() const@plt>
    0x2d60a82: mov    esi,DWORD PTR [rsp+0x4]
    0x2d60a86: mov    rdi,rax
    0x2d60a89: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2d60a8e: mov    rbx,rax
    0x2d60a91: mov    rdi,rbx
    0x2d60a94: mov    rsi,r14
    0x2d60a97: call   1f5ed90 <GameCore::Map::Player::Visibility::Instance::GetVisibilityCount(GameCore::PlotCoord const&) const@plt>
    0x2d60a9c: test   ax,ax
    0x2d60a9f: jg     2d60ab8
    0x2d60aa1: mov    rdi,rbx
    0x2d60aa4: mov    rsi,r14
    0x2d60aa7: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x2d60aac: movzx  eax,al
    0x2d60aaf: movzx  ecx,BYTE PTR [rsp+0x3]
    0x2d60ab4: cmp    eax,ecx
    0x2d60ab6: jne    2d60ac2
    0x2d60ab8: xor    eax,eax
    0x2d60aba: add    rsp,0x8
    0x2d60abe: pop    rbx
    0x2d60abf: pop    r14
    0x2d60ac1: ret
    0x2d60ac2: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d60ac7: lea    rsi,[rsp+0x3]
    0x2d60acc: lea    rdx,[rsp+0x4]
    0x2d60ad1: mov    rdi,rax
    0x2d60ad4: mov    rcx,r14
    0x2d60ad7: call   1f5e060 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetRevealed, bool&, GameCore::PlayerTypes&, GameCore::PlotCoord const&>(bool&, GameCore::PlayerTypes&, GameCore::PlotCoord const&)@plt>
    0x2d60adc: jmp    2d60aba
    */
    throw "TODO: reconstruct 0x2d60a60";
}
// XP2 pending 0x2d60ae0
bool GameCore::WorldBuilder::Map::Manager::SetRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer, const GameCore::WorldBuilder::Map::PlotIndicies & kPlots) {
    /* XP2 assembly
    0x2d60ae0: push   rbp
    0x2d60ae1: push   r15
    0x2d60ae3: push   r14
    0x2d60ae5: push   r13
    0x2d60ae7: push   r12
    0x2d60ae9: push   rbx
    0x2d60aea: sub    rsp,0x18
    0x2d60aee: mov    BYTE PTR [rsp+0xb],sil
    0x2d60af3: mov    rbp,rcx
    0x2d60af6: mov    DWORD PTR [rsp+0xc],edx
    0x2d60afa: cmp    edx,0x3f
    0x2d60afd: ja     2d60bd3
    0x2d60b03: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d60b08: mov    rbx,rax
    0x2d60b0b: mov    rdi,rbx
    0x2d60b0e: call   1f4b3b0 <GameCore::Map::Instance::GetPlayerVisibility() const@plt>
    0x2d60b13: mov    esi,DWORD PTR [rsp+0xc]
    0x2d60b17: mov    rdi,rax
    0x2d60b1a: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2d60b1f: mov    r14,rax
    0x2d60b22: mov    r13,QWORD PTR [rbp+0x0]
    0x2d60b26: mov    r15,QWORD PTR [rbp+0x8]
    0x2d60b2a: cmp    r13,r15
    0x2d60b2d: je     2d60bd3
    0x2d60b33: xor    r12d,r12d
    0x2d60b36: cs nop WORD PTR [rax+rax*1+0x0]
    0x2d60b40: mov    ebp,DWORD PTR [r13+0x0]
    0x2d60b44: mov    rdi,rbx
    0x2d60b47: mov    esi,ebp
    0x2d60b49: call   1f65f70 <GameCore::Map::IInstance::IsPlot(unsigned int) const@plt>
    0x2d60b4e: test   al,al
    0x2d60b50: je     2d60bc0
    0x2d60b52: mov    rdi,r14
    0x2d60b55: mov    esi,ebp
    0x2d60b57: call   1ec1d60 <GameCore::Map::Player::Visibility::Instance::GetVisibilityCount(unsigned int) const@plt>
    0x2d60b5c: test   ax,ax
    0x2d60b5f: jg     2d60bc0
    0x2d60b61: mov    rdi,r14
    0x2d60b64: mov    esi,ebp
    0x2d60b66: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x2d60b6b: movzx  eax,al
    0x2d60b6e: movzx  ecx,BYTE PTR [rsp+0xb]
    0x2d60b73: cmp    eax,ecx
    0x2d60b75: je     2d60bc0
    0x2d60b77: test   r12b,0x1
    0x2d60b7b: jne    2d60b8a
    0x2d60b7d: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d60b82: mov    rdi,rax
    0x2d60b85: call   1ecf5b0 <GameCore::WorldBuilder::Command::Manager::StartBlock()@plt>
    0x2d60b8a: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d60b8f: mov    r12,rax
    0x2d60b92: lea    rax,[rsp+0x10]
    0x2d60b97: mov    rdi,rax
    0x2d60b9a: mov    rsi,rbx
    0x2d60b9d: mov    edx,ebp
    0x2d60b9f: call   1e36b60 <GameCore::Map::IInstance::GetPlotXY(int) const@plt>
    0x2d60ba4: mov    rdi,r12
    0x2d60ba7: lea    rsi,[rsp+0xb]
    0x2d60bac: lea    rdx,[rsp+0xc]
    0x2d60bb1: lea    rcx,[rsp+0x10]
    0x2d60bb6: call   1e42960 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetRevealed, bool&, GameCore::PlayerTypes&, GameCore::PlotCoord>(bool&, GameCore::PlayerTypes&, GameCore::PlotCoord&&)@plt>
    0x2d60bbb: mov    r12b,0x1
    0x2d60bbe: xchg   ax,ax
    0x2d60bc0: add    r13,0x4
    0x2d60bc4: cmp    r15,r13
    0x2d60bc7: jne    2d60b40
    0x2d60bcd: test   r12b,0x1
    0x2d60bd1: jne    2d60be4
    0x2d60bd3: xor    eax,eax
    0x2d60bd5: add    rsp,0x18
    0x2d60bd9: pop    rbx
    0x2d60bda: pop    r12
    0x2d60bdc: pop    r13
    0x2d60bde: pop    r14
    0x2d60be0: pop    r15
    0x2d60be2: pop    rbp
    0x2d60be3: ret
    0x2d60be4: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d60be9: mov    rdi,rax
    0x2d60bec: call   1f53660 <GameCore::WorldBuilder::Command::Manager::EndBlock()@plt>
    0x2d60bf1: mov    al,0x1
    0x2d60bf3: jmp    2d60bd5
    */
    throw "TODO: reconstruct 0x2d60ae0";
}
// XP2 pending 0x2d60c00
bool GameCore::WorldBuilder::Map::Manager::SetAllRevealed(bool bRevealed, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2d60c00: push   rbp
    0x2d60c01: push   r15
    0x2d60c03: push   r14
    0x2d60c05: push   r13
    0x2d60c07: push   r12
    0x2d60c09: push   rbx
    0x2d60c0a: sub    rsp,0x18
    0x2d60c0e: mov    BYTE PTR [rsp+0xb],sil
    0x2d60c13: mov    DWORD PTR [rsp+0xc],edx
    0x2d60c17: cmp    edx,0x3f
    0x2d60c1a: ja     2d60cde
    0x2d60c20: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2d60c25: mov    r14,rax
    0x2d60c28: mov    rdi,r14
    0x2d60c2b: call   1f4b3b0 <GameCore::Map::Instance::GetPlayerVisibility() const@plt>
    0x2d60c30: mov    esi,DWORD PTR [rsp+0xc]
    0x2d60c34: mov    rdi,rax
    0x2d60c37: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2d60c3c: mov    rbx,rax
    0x2d60c3f: mov    rdi,r14
    0x2d60c42: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2d60c47: mov    r15d,eax
    0x2d60c4a: xor    ebp,ebp
    0x2d60c4c: test   r15d,r15d
    0x2d60c4f: jle    2d60cf2
    0x2d60c55: lea    r12,[rsp+0x10]
    0x2d60c5a: xor    r13d,r13d
    0x2d60c5d: nop    DWORD PTR [rax]
    0x2d60c60: mov    rdi,rbx
    0x2d60c63: mov    esi,ebp
    0x2d60c65: call   1ec1d60 <GameCore::Map::Player::Visibility::Instance::GetVisibilityCount(unsigned int) const@plt>
    0x2d60c6a: test   ax,ax
    0x2d60c6d: jg     2d60cd0
    0x2d60c6f: mov    rdi,rbx
    0x2d60c72: mov    esi,ebp
    0x2d60c74: call   1f29c80 <GameCore::Map::Player::Visibility::Instance::IsRevealed(unsigned int) const@plt>
    0x2d60c79: movzx  eax,al
    0x2d60c7c: movzx  ecx,BYTE PTR [rsp+0xb]
    0x2d60c81: cmp    eax,ecx
    0x2d60c83: je     2d60cd0
    0x2d60c85: test   r13b,0x1
    0x2d60c89: jne    2d60c98
    0x2d60c8b: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d60c90: mov    rdi,rax
    0x2d60c93: call   1ecf5b0 <GameCore::WorldBuilder::Command::Manager::StartBlock()@plt>
    0x2d60c98: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d60c9d: mov    r13,rax
    0x2d60ca0: mov    rdi,r12
    0x2d60ca3: mov    rsi,r14
    0x2d60ca6: mov    edx,ebp
    0x2d60ca8: call   1e36b60 <GameCore::Map::IInstance::GetPlotXY(int) const@plt>
    0x2d60cad: mov    rdi,r13
    0x2d60cb0: lea    rsi,[rsp+0xb]
    0x2d60cb5: lea    rdx,[rsp+0xc]
    0x2d60cba: mov    rcx,r12
    0x2d60cbd: call   1e42960 <bool GameCore::WorldBuilder::Command::Manager::Do<GameCore::WorldBuilder::Map::CommandSetRevealed, bool&, GameCore::PlayerTypes&, GameCore::PlotCoord>(bool&, GameCore::PlayerTypes&, GameCore::PlotCoord&&)@plt>
    0x2d60cc2: mov    r13b,0x1
    0x2d60cc5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d60cd0: add    ebp,0x1
    0x2d60cd3: cmp    r15d,ebp
    0x2d60cd6: jne    2d60c60
    0x2d60cd8: test   r13b,0x1
    0x2d60cdc: jne    2d60ce2
    0x2d60cde: xor    ebp,ebp
    0x2d60ce0: jmp    2d60cf2
    0x2d60ce2: call   1f37590 <GameCore::WorldBuilder::Command::Manager::GetInstance()@plt>
    0x2d60ce7: mov    rdi,rax
    0x2d60cea: call   1f53660 <GameCore::WorldBuilder::Command::Manager::EndBlock()@plt>
    0x2d60cef: mov    bpl,0x1
    0x2d60cf2: mov    eax,ebp
    0x2d60cf4: add    rsp,0x18
    0x2d60cf8: pop    rbx
    0x2d60cf9: pop    r12
    0x2d60cfb: pop    r13
    0x2d60cfd: pop    r14
    0x2d60cff: pop    r15
    0x2d60d01: pop    rbp
    0x2d60d02: ret
    */
    throw "TODO: reconstruct 0x2d60c00";
}
// XP2 pending 0x2d60d20
void GameCore::WorldBuilder::Map::Manager::SetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType, const char * pszName, Data::TypedVariant && kValue) {
    /* XP2 assembly
    0x2d60d20: push   rbp
    0x2d60d21: push   r15
    0x2d60d23: push   r14
    0x2d60d25: push   r13
    0x2d60d27: push   r12
    0x2d60d29: push   rbx
    0x2d60d2a: sub    rsp,0x28
    0x2d60d2e: mov    r13,r8
    0x2d60d31: mov    rbx,rcx
    0x2d60d34: mov    r14d,edx
    0x2d60d37: mov    r15d,esi
    0x2d60d3a: mov    r12,rdi
    0x2d60d3d: mov    rbp,rsp
    0x2d60d40: mov    rdi,rbp
    0x2d60d43: call   1e3b790 <GameCore::WorldBuilder::ValueEntry::ValueEntry()@plt>
    0x2d60d48: mov    rdi,rbp
    0x2d60d4b: mov    rsi,rbx
    0x2d60d4e: call   1f5bd50 <GameCore::WorldBuilder::ValueEntry::SetName(char const*)@plt>
    0x2d60d53: mov    rdi,rsp
    0x2d60d56: mov    rsi,r13
    0x2d60d59: call   1e55a00 <GameCore::WorldBuilder::ValueEntry::SetValue(Data::TypedVariant&&)@plt>
    0x2d60d5e: mov    rcx,rsp
    0x2d60d61: mov    rdi,r12
    0x2d60d64: mov    esi,r15d
    0x2d60d67: mov    edx,r14d
    0x2d60d6a: call   1fb6480 <GameCore::WorldBuilder::Map::Manager::SetPlotValue(int, GameCore::Map::Properties::Types, GameCore::WorldBuilder::ValueEntry&&)@plt>
    0x2d60d6f: mov    rdi,rsp
    0x2d60d72: call   1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d60d77: add    rsp,0x28
    0x2d60d7b: pop    rbx
    0x2d60d7c: pop    r12
    0x2d60d7e: pop    r13
    0x2d60d80: pop    r14
    0x2d60d82: pop    r15
    0x2d60d84: pop    rbp
    0x2d60d85: ret
    0x2d60d86: mov    rbx,rax
    0x2d60d89: mov    rdi,rsp
    0x2d60d8c: call   1fb9458 <GameCore::WorldBuilder::ValueEntry::~ValueEntry()@plt>
    0x2d60d91: mov    rdi,rbx
    0x2d60d94: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d60d20";
}
// XP2 pending 0x2d60da0
void GameCore::WorldBuilder::Map::Manager::SetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType, GameCore::WorldBuilder::ValueEntry && kValue) {
    /* XP2 assembly
    0x2d60da0: push   rbp
    0x2d60da1: push   r14
    0x2d60da3: push   rbx
    0x2d60da4: sub    rsp,0x10
    0x2d60da8: mov    r14,rcx
    0x2d60dab: mov    ebp,edx
    0x2d60dad: mov    eax,esi
    0x2d60daf: mov    rbx,rdi
    0x2d60db2: lea    rdi,[rsp+0x8]
    0x2d60db7: mov    esi,0xffffffff
    0x2d60dbc: mov    ecx,0x4e
    0x2d60dc1: mov    edx,eax
    0x2d60dc3: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2d60dc8: mov    rdi,rbx
    0x2d60dcb: mov    esi,ebp
    0x2d60dcd: call   1e496b0 <GameCore::WorldBuilder::Map::Manager::FindValueHandler(unsigned int)@plt>
    0x2d60dd2: test   rax,rax
    0x2d60dd5: je     2d60dea
    0x2d60dd7: mov    rbx,QWORD PTR [rax]
    0x2d60dda: lea    rsi,[rsp+0x8]
    0x2d60ddf: mov    rdi,rax
    0x2d60de2: mov    edx,ebp
    0x2d60de4: mov    rcx,r14
    0x2d60de7: call   QWORD PTR [rbx+0x38]
    0x2d60dea: add    rsp,0x10
    0x2d60dee: pop    rbx
    0x2d60def: pop    r14
    0x2d60df1: pop    rbp
    0x2d60df2: ret
    */
    throw "TODO: reconstruct 0x2d60da0";
}
// XP2 pending 0x2d60e40
const GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::Map::Manager::GetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType) {
    /* XP2 assembly
    0x2d60e40: push   rbp
    0x2d60e41: push   r15
    0x2d60e43: push   r14
    0x2d60e45: push   rbx
    0x2d60e46: push   rax
    0x2d60e47: mov    ebp,edx
    0x2d60e49: mov    r14d,esi
    0x2d60e4c: mov    esi,ebp
    0x2d60e4e: call   1e496b0 <GameCore::WorldBuilder::Map::Manager::FindValueHandler(unsigned int)@plt>
    0x2d60e53: mov    rbx,rax
    0x2d60e56: test   rbx,rbx
    0x2d60e59: je     2d60e85
    0x2d60e5b: mov    r15,rsp
    0x2d60e5e: mov    esi,0xffffffff
    0x2d60e63: mov    ecx,0x4e
    0x2d60e68: mov    rdi,r15
    0x2d60e6b: mov    edx,r14d
    0x2d60e6e: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2d60e73: mov    rax,QWORD PTR [rbx]
    0x2d60e76: xor    ecx,ecx
    0x2d60e78: mov    rdi,rbx
    0x2d60e7b: mov    rsi,r15
    0x2d60e7e: mov    edx,ebp
    0x2d60e80: call   QWORD PTR [rax+0x40]
    0x2d60e83: jmp    2d60e8c
    0x2d60e85: lea    rax,[rip+0xea6db4]        # 3c07c40 <GameCore::WorldBuilder::Map::ms_kEmptyValueEntry>
    0x2d60e8c: add    rsp,0x8
    0x2d60e90: pop    rbx
    0x2d60e91: pop    r14
    0x2d60e93: pop    r15
    0x2d60e95: pop    rbp
    0x2d60e96: ret
    */
    throw "TODO: reconstruct 0x2d60e40";
}
// XP2 pending 0x2d60ea0
const GameCore::WorldBuilder::ValueEntry & GameCore::WorldBuilder::Map::Manager::GetPlotValue(int iPlotIndex, GameCore::Map::Properties::Types ePropertyType, const char * pszName) {
    /* XP2 assembly
    0x2d60ea0: push   rbp
    0x2d60ea1: push   r15
    0x2d60ea3: push   r14
    0x2d60ea5: push   r12
    0x2d60ea7: push   rbx
    0x2d60ea8: sub    rsp,0x10
    0x2d60eac: mov    r14,rcx
    0x2d60eaf: mov    ebp,edx
    0x2d60eb1: mov    r15d,esi
    0x2d60eb4: mov    esi,ebp
    0x2d60eb6: call   1e496b0 <GameCore::WorldBuilder::Map::Manager::FindValueHandler(unsigned int)@plt>
    0x2d60ebb: mov    rbx,rax
    0x2d60ebe: test   rbx,rbx
    0x2d60ec1: je     2d60ef0
    0x2d60ec3: lea    r12,[rsp+0x8]
    0x2d60ec8: mov    esi,0xffffffff
    0x2d60ecd: mov    ecx,0x4e
    0x2d60ed2: mov    rdi,r12
    0x2d60ed5: mov    edx,r15d
    0x2d60ed8: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2d60edd: mov    rax,QWORD PTR [rbx]
    0x2d60ee0: mov    rdi,rbx
    0x2d60ee3: mov    rsi,r12
    0x2d60ee6: mov    edx,ebp
    0x2d60ee8: mov    rcx,r14
    0x2d60eeb: call   QWORD PTR [rax+0x40]
    0x2d60eee: jmp    2d60ef7
    0x2d60ef0: lea    rax,[rip+0xea6d49]        # 3c07c40 <GameCore::WorldBuilder::Map::ms_kEmptyValueEntry>
    0x2d60ef7: add    rsp,0x10
    0x2d60efb: pop    rbx
    0x2d60efc: pop    r12
    0x2d60efe: pop    r14
    0x2d60f00: pop    r15
    0x2d60f02: pop    rbp
    0x2d60f03: ret
    */
    throw "TODO: reconstruct 0x2d60ea0";
}
// XP2 pending 0x2d60d10
GameCore::WorldBuilder::Map::Manager & GameCore::WorldBuilder::Map::Manager::GetInstance() {
    /* XP2 assembly
    0x2d60d10: push   rax
    0x2d60d11: call   1ebc1b0 <GameCore::WorldBuilder::Manager::GetInstance()@plt>
    0x2d60d16: mov    rdi,rax
    0x2d60d19: call   1f1a810 <GameCore::WorldBuilder::Manager::GetMapManager()@plt>
    0x2d60d1e: pop    rcx
    0x2d60d1f: ret
    */
    throw "TODO: reconstruct 0x2d60d10";
}
// XP2 pending 0x2d66f60
const GameCore::WorldBuilder::ChangedObjects & GameCore::WorldBuilder::Map::Manager::GetChangedObjects() const {
    /* XP2 assembly
    0x2d66f60: lea    rax,[rdi+0x48]
    0x2d66f64: ret
    */
    throw "TODO: reconstruct 0x2d66f60";
}
// XP2 pending 0x2d5ed20
void GameCore::WorldBuilder::Map::Manager::OnContinentTypeEdited(int iPlotID, GameCore::ContinentTypes eContinentType) {
    /* XP2 assembly
    0x2d5ed20: push   rbp
    0x2d5ed21: push   r14
    0x2d5ed23: push   rbx
    0x2d5ed24: sub    rsp,0x10
    0x2d5ed28: mov    r14d,esi
    0x2d5ed2b: mov    ebp,edi
    0x2d5ed2d: lea    rbx,[rsp+0x8]
    0x2d5ed32: mov    rdi,rbx
    0x2d5ed35: call   1e9b140 <GameCore::Lua::Args::Handle::Handle()@plt>
    0x2d5ed3a: mov    rdi,rbx
    0x2d5ed3d: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x2d5ed42: mov    rcx,QWORD PTR [rax]
    0x2d5ed45: mov    rdi,rax
    0x2d5ed48: mov    esi,ebp
    0x2d5ed4a: call   QWORD PTR [rcx+0x20]
    0x2d5ed4d: lea    rdi,[rsp+0x8]
    0x2d5ed52: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x2d5ed57: mov    rcx,QWORD PTR [rax]
    0x2d5ed5a: mov    rdi,rax
    0x2d5ed5d: mov    esi,r14d
    0x2d5ed60: call   QWORD PTR [rcx+0x20]
    0x2d5ed63: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x2d5ed68: mov    rbx,rax
    0x2d5ed6b: mov    rax,QWORD PTR [rbx]
    0x2d5ed6e: mov    rbp,QWORD PTR [rax+0x90]
    0x2d5ed75: lea    rdi,[rsp+0x8]
    0x2d5ed7a: call   1f3abb0 <GameCore::Lua::Args::Handle::get() const@plt>
    0x2d5ed7f: lea    rdx,[rip+0x22b643]        # 2f8a3c9 <typeinfo name for GameCore::WorldBuilder::Map::CommandEditRiver::GetFlowDirection() const::$_3+0x119>
    0x2d5ed86: mov    esi,0x2
    0x2d5ed8b: mov    rdi,rbx
    0x2d5ed8e: mov    rcx,rax
    0x2d5ed91: call   rbp
    0x2d5ed93: lea    rdi,[rsp+0x8]
    0x2d5ed98: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2d5ed9d: add    rsp,0x10
    0x2d5eda1: pop    rbx
    0x2d5eda2: pop    r14
    0x2d5eda4: pop    rbp
    0x2d5eda5: ret
    0x2d5eda6: mov    rbx,rax
    0x2d5eda9: lea    rdi,[rsp+0x8]
    0x2d5edae: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x2d5edb3: mov    rdi,rbx
    0x2d5edb6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d5ed20";
}
// XP2 pending 0x2d60e00
GameCore::WorldBuilder::Map::PlotValueHandler * GameCore::WorldBuilder::Map::Manager::FindValueHandler(uint uiType) {
    /* XP2 assembly
    0x2d60e00: push   r14
    0x2d60e02: push   rbx
    0x2d60e03: push   rax
    0x2d60e04: mov    rbx,rdi
    0x2d60e07: mov    DWORD PTR [rsp+0x4],esi
    0x2d60e0b: lea    rsi,[rsp+0x4]
    0x2d60e10: call   1fa72c0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::find(unsigned int const&)@plt>
    0x2d60e15: mov    r14,rax
    0x2d60e18: mov    rdi,rbx
    0x2d60e1b: call   1f9d8f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::end()@plt>
    0x2d60e20: cmp    r14,rax
    0x2d60e23: je     2d60e2b
    0x2d60e25: mov    rax,QWORD PTR [r14+0x18]
    0x2d60e29: jmp    2d60e2d
    0x2d60e2b: xor    eax,eax
    0x2d60e2d: add    rsp,0x8
    0x2d60e31: pop    rbx
    0x2d60e32: pop    r14
    0x2d60e34: ret
    */
    throw "TODO: reconstruct 0x2d60e00";
}
// XP2 pending 0x2d60020
void GameCore::WorldBuilder::Map::Manager::RegisterValueHandler(uint uiType, GameCore::WorldBuilder::Map::PlotValueHandler * pkHandler) {
    /* XP2 assembly
    0x2d60020: push   r15
    0x2d60022: push   r14
    0x2d60024: push   rbx
    0x2d60025: sub    rsp,0x10
    0x2d60029: mov    r14,rdx
    0x2d6002c: mov    r15,rdi
    0x2d6002f: mov    DWORD PTR [rsp+0xc],esi
    0x2d60033: lea    rsi,[rsp+0xc]
    0x2d60038: call   1fa72c0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::find(unsigned int const&)@plt>
    0x2d6003d: mov    rbx,rax
    0x2d60040: mov    rdi,r15
    0x2d60043: call   1f9d8f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::end()@plt>
    0x2d60048: cmp    rbx,rax
    0x2d6004b: je     2d60067
    0x2d6004d: mov    rdi,QWORD PTR [rbx+0x18]
    0x2d60051: test   rdi,rdi
    0x2d60054: je     2d6005c
    0x2d60056: mov    rax,QWORD PTR [rdi]
    0x2d60059: call   QWORD PTR [rax+0x28]
    0x2d6005c: test   r14,r14
    0x2d6005f: je     2d6007e
    0x2d60061: mov    QWORD PTR [rbx+0x18],r14
    0x2d60065: jmp    2d6006c
    0x2d60067: test   r14,r14
    0x2d6006a: je     2d60089
    0x2d6006c: lea    rsi,[rsp+0xc]
    0x2d60071: mov    rdi,r15
    0x2d60074: call   1f89740 <std::MSVC2012::unordered_map<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int>, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> > >::operator[](unsigned int const&)@plt>
    0x2d60079: mov    QWORD PTR [rax],r14
    0x2d6007c: jmp    2d60089
    0x2d6007e: mov    rdi,r15
    0x2d60081: mov    rsi,rbx
    0x2d60084: call   1e99130 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::erase(std::__1::__list_const_iterator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*>, void*>)@plt>
    0x2d60089: add    rsp,0x10
    0x2d6008d: pop    rbx
    0x2d6008e: pop    r14
    0x2d60090: pop    r15
    0x2d60092: ret
    */
    throw "TODO: reconstruct 0x2d60020";
}
// XP2 pending 0x2d5ffc0
void GameCore::WorldBuilder::Map::Manager::ClearValueHandlers() {
    /* XP2 assembly
    0x2d5ffc0: push   r14
    0x2d5ffc2: push   rbx
    0x2d5ffc3: push   rax
    0x2d5ffc4: mov    r14,rdi
    0x2d5ffc7: call   1f785f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::begin()@plt>
    0x2d5ffcc: mov    rbx,rax
    0x2d5ffcf: jmp    2d5ffe4
    0x2d5ffd1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d5ffe0: mov    rbx,QWORD PTR [rbx+0x8]
    0x2d5ffe4: mov    rdi,r14
    0x2d5ffe7: call   1f9d8f0 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::end()@plt>
    0x2d5ffec: cmp    rax,rbx
    0x2d5ffef: je     2d60002
    0x2d5fff1: mov    rdi,QWORD PTR [rbx+0x18]
    0x2d5fff5: test   rdi,rdi
    0x2d5fff8: je     2d5ffe0
    0x2d5fffa: mov    rax,QWORD PTR [rdi]
    0x2d5fffd: call   QWORD PTR [rax+0x28]
    0x2d60000: jmp    2d5ffe0
    0x2d60002: mov    rdi,r14
    0x2d60005: add    rsp,0x8
    0x2d60009: pop    rbx
    0x2d6000a: pop    r14
    0x2d6000c: jmp    1ed1710 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<unsigned int, GameCore::WorldBuilder::ValueChangeHandler*, std::MSVC2012::Detail::_Uhash_compare<unsigned int, std::MSVC2012::hash<unsigned int>, std::__1::equal_to<unsigned int> >, std::__1::allocator<std::__1::pair<unsigned int const, GameCore::WorldBuilder::ValueChangeHandler*> >, false> >::clear()@plt>
    */
    throw "TODO: reconstruct 0x2d5ffc0";
}
#endif // XP2 scaffold
