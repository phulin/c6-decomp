
#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Rivers::RiverExitEntry
// XP2 pending 0x2d72480
GameCore::WorldBuilder::Rivers::RiverExitEntry::RiverExitEntry(int theRiverID, GameCore::WorldBuilder::Rivers::RiverLocation theLocation) {
    /* XP2 assembly
    0x2d72480: mov    DWORD PTR [rdi],esi
    0x2d72482: mov    QWORD PTR [rdi+0x4],rdx
    0x2d72486: ret
    */
    throw "TODO: reconstruct 0x2d72480";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Rivers::RiverID
// XP2 pending 0x2d723a0
GameCore::WorldBuilder::Rivers::RiverID::RiverID() {
    /* XP2 assembly
    0x2d723a0: mov    esi,0xffffffff
    0x2d723a5: jmp    1e9cc10 <GameCore::WorldBuilder::Rivers::RiverID::RiverID(int)@plt>
    */
    throw "TODO: reconstruct 0x2d723a0";
}
// XP2 pending 0x2d72540
GameCore::WorldBuilder::Rivers::RiverID::RiverID(int iPlotID, GameCore::DirectionTypes eEdge) {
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
    throw "TODO: reconstruct 0x2d72540";
}
// XP2 pending 0x2d72310
GameCore::WorldBuilder::Rivers::RiverID::RiverID(const GameCore::WorldBuilder::Rivers::RiverLocation & rLocation) {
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
    throw "TODO: reconstruct 0x2d72310";
}
// XP2 pending 0x2d723b0
bool GameCore::WorldBuilder::Rivers::RiverID::Valid() const {
    /* XP2 assembly
    0x2d723b0: cmp    DWORD PTR [rdi],0xffffffff
    0x2d723b3: setne  al
    0x2d723b6: ret
    */
    throw "TODO: reconstruct 0x2d723b0";
}
// XP2 pending 0x2d725c0
int GameCore::WorldBuilder::Rivers::RiverID::GetIndex() const {
    /* XP2 assembly
    0x2d725c0: mov    eax,DWORD PTR [rdi]
    0x2d725c2: ret
    */
    throw "TODO: reconstruct 0x2d725c0";
}
// XP2 pending 0x2d725d0
int GameCore::WorldBuilder::Rivers::RiverID::GetPlotID() const {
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
    throw "TODO: reconstruct 0x2d725d0";
}
// XP2 pending 0x2d72600
GameCore::DirectionTypes GameCore::WorldBuilder::Rivers::RiverID::GetEdge() const {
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
    throw "TODO: reconstruct 0x2d72600";
}
// XP2 pending 0x2d72580
int GameCore::WorldBuilder::Rivers::RiverID::GetIndex(int iPlotID, GameCore::DirectionTypes eEdge) {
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
    throw "TODO: reconstruct 0x2d72580";
}
// XP2 pending 0x2d725b0
GameCore::WorldBuilder::Rivers::RiverID::RiverID(int iIndex) {
    /* XP2 assembly
    0x2d725b0: mov    DWORD PTR [rdi],esi
    0x2d725b2: ret
    */
    throw "TODO: reconstruct 0x2d725b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Rivers::RiverLocation
// XP2 pending 0x2d723c0
GameCore::WorldBuilder::Rivers::RiverLocation::RiverLocation(GameCore::WorldBuilder::Rivers::RiverID riverID) {
    /* XP2 assembly
    0x2d723c0: push   rbp
    0x2d723c1: push   r14
    0x2d723c3: push   rbx
    0x2d723c4: sub    rsp,0x10
    0x2d723c8: mov    rbx,rdi
    0x2d723cb: mov    DWORD PTR [rsp+0x8],esi
    0x2d723cf: lea    r14,[rsp+0x8]
    0x2d723d4: mov    rdi,r14
    0x2d723d7: call   1ee8e40 <GameCore::WorldBuilder::Rivers::RiverID::GetPlotID() const@plt>
    0x2d723dc: mov    ebp,eax
    0x2d723de: mov    rdi,r14
    0x2d723e1: call   1e7c8c0 <GameCore::WorldBuilder::Rivers::RiverID::GetEdge() const@plt>
    0x2d723e6: mov    rdi,rbx
    0x2d723e9: mov    esi,ebp
    0x2d723eb: mov    edx,eax
    0x2d723ed: call   1f095a0 <GameCore::WorldBuilder::Rivers::RiverLocation::RiverLocation(int, GameCore::DirectionTypes)@plt>
    0x2d723f2: add    rsp,0x10
    0x2d723f6: pop    rbx
    0x2d723f7: pop    r14
    0x2d723f9: pop    rbp
    0x2d723fa: ret
    */
    throw "TODO: reconstruct 0x2d723c0";
}
// XP2 pending 0x2d72440
GameCore::WorldBuilder::Rivers::RiverLocation::RiverLocation(int iPlot, GameCore::DirectionTypes eEdge) {
    /* XP2 assembly
    0x2d72440: mov    DWORD PTR [rdi],esi
    0x2d72442: mov    DWORD PTR [rdi+0x4],edx
    0x2d72445: ret
    */
    throw "TODO: reconstruct 0x2d72440";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Rivers::RiverVisitedFlags
// XP2 pending 0x2d72400
GameCore::WorldBuilder::Rivers::RiverVisitedFlags::RiverVisitedFlags() {
    /* XP2 assembly
    0x2d72400: xorps  xmm0,xmm0
    0x2d72403: movups XMMWORD PTR [rdi],xmm0
    0x2d72406: mov    QWORD PTR [rdi+0x10],0x0
    0x2d7240e: ret
    */
    throw "TODO: reconstruct 0x2d72400";
}
// XP2 pending 0x2d72450
GameCore::WorldBuilder::Rivers::RiverVisitedFlags::~RiverVisitedFlags() {
    /* XP2 assembly
    0x2d72450: jmp    1e8ed20 <std::__1::__vector_base<unsigned char, std::__1::allocator<unsigned char> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2d72450";
}
// XP2 pending 0x2d72410
void GameCore::WorldBuilder::Rivers::RiverVisitedFlags::SetSize(uint uiPlotCount) {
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
    throw "TODO: reconstruct 0x2d72410";
}
// XP2 pending 0x2d72560
void GameCore::WorldBuilder::Rivers::RiverVisitedFlags::ClearAllFlags() {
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
    throw "TODO: reconstruct 0x2d72560";
}
// XP2 pending 0x2d72370
void GameCore::WorldBuilder::Rivers::RiverVisitedFlags::SetVisited(GameCore::WorldBuilder::Rivers::RiverID riverID) {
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
    throw "TODO: reconstruct 0x2d72370";
}
// XP2 pending 0x2d72330
bool GameCore::WorldBuilder::Rivers::RiverVisitedFlags::GetVisited(GameCore::WorldBuilder::Rivers::RiverID riverID) const {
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
    throw "TODO: reconstruct 0x2d72330";
}
#endif // XP2 scaffold
