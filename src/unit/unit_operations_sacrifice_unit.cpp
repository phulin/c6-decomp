
#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP3::SacrificeUnit
// XP2 pending 0x2dac380
GameCore::Unit::Operations::XP3::SacrificeUnit::~SacrificeUnit() {
    /* XP2 assembly
    0x2dac380: push   rbx
    0x2dac381: mov    rbx,rdi
    0x2dac384: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dac389: mov    rdi,rbx
    0x2dac38c: pop    rbx
    0x2dac38d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dac380";
}
// XP2 pending 0x2dab700
void GameCore::Unit::Operations::XP3::SacrificeUnit::Register() {
    /* XP2 assembly
    0x2dab700: push   r14
    0x2dab702: push   rbx
    0x2dab703: push   rax
    0x2dab704: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2dab709: mov    rbx,rax
    0x2dab70c: mov    rax,QWORD PTR [rbx]
    0x2dab70f: mov    r14,QWORD PTR [rax+0xb8]
    0x2dab716: call   1f3b9b0 <GameCore::Unit::Operations::XP3::SacrificeUnit::Create()@plt>
    0x2dab71b: mov    rdi,rbx
    0x2dab71e: mov    rsi,rax
    0x2dab721: mov    rax,r14
    0x2dab724: add    rsp,0x8
    0x2dab728: pop    rbx
    0x2dab729: pop    r14
    0x2dab72b: jmp    rax
    */
    throw "TODO: reconstruct 0x2dab700";
}
// XP2 pending 0x2dab730
GameCore::Unit::Operations::XP3::SacrificeUnit * GameCore::Unit::Operations::XP3::SacrificeUnit::Create() {
    /* XP2 assembly
    0x2dab730: push   rbx
    0x2dab731: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2dab736: lea    rdx,[rip+0x1ebf38]        # 2f97675 <typeinfo name for GameCore::Unit::Operations::RouteTo+0x25>
    0x2dab73d: mov    edi,0x10
    0x2dab742: mov    ecx,0x2b
    0x2dab747: mov    r8d,0x33
    0x2dab74d: xor    r9d,r9d
    0x2dab750: mov    esi,eax
    0x2dab752: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2dab757: mov    rbx,rax
    0x2dab75a: mov    rdi,rbx
    0x2dab75d: call   1e98f50 <GameCore::Unit::Operations::XP3::SacrificeUnit::SacrificeUnit()@plt>
    0x2dab762: mov    rax,rbx
    0x2dab765: pop    rbx
    0x2dab766: ret
    */
    throw "TODO: reconstruct 0x2dab730";
}
// XP2 pending 0x2dac1d0
GameCore::Unit::Operations::Types::TypeHash GameCore::Unit::Operations::XP3::SacrificeUnit::GetOperationHash() {
    /* XP2 assembly
    0x2dac1d0: mov    eax,0x6e290af6
    0x2dac1d5: ret
    */
    throw "TODO: reconstruct 0x2dac1d0";
}
// XP2 pending 0x2dab770
GameCore::UnitOperationTypes GameCore::Unit::Operations::XP3::SacrificeUnit::GetOperationType() {
    /* XP2 assembly
    0x2dab770: push   r14
    0x2dab772: push   rbx
    0x2dab773: push   rax
    0x2dab774: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2dab779: mov    rbx,rax
    0x2dab77c: mov    rax,QWORD PTR [rbx]
    0x2dab77f: mov    r14,QWORD PTR [rax+0xa0]
    0x2dab786: call   1f75a90 <GameCore::Unit::Operations::XP3::SacrificeUnit::GetOperationHash()@plt>
    0x2dab78b: mov    rdi,rbx
    0x2dab78e: mov    esi,eax
    0x2dab790: mov    rax,r14
    0x2dab793: add    rsp,0x8
    0x2dab797: pop    rbx
    0x2dab798: pop    r14
    0x2dab79a: jmp    rax
    */
    throw "TODO: reconstruct 0x2dab770";
}
// XP2 pending 0x2dab7a0
GameCore::Unit::Operations::XP3::SacrificeUnit::SacrificeUnit() {
    /* XP2 assembly
    0x2dab7a0: push   rbx
    0x2dab7a1: mov    rbx,rdi
    0x2dab7a4: call   1e27e20 <GameCore::Unit::Operations::BaseHandler::BaseHandler()@plt>
    0x2dab7a9: mov    rax,QWORD PTR [rip+0xd75a90]        # 3b21240 <vtable for GameCore::Unit::Operations::XP3::SacrificeUnit+0x20620>
    0x2dab7b0: add    rax,0x10
    0x2dab7b4: mov    QWORD PTR [rbx],rax
    0x2dab7b7: call   1f75a90 <GameCore::Unit::Operations::XP3::SacrificeUnit::GetOperationHash()@plt>
    0x2dab7bc: mov    DWORD PTR [rbx+0xc],eax
    0x2dab7bf: pop    rbx
    0x2dab7c0: ret
    */
    throw "TODO: reconstruct 0x2dab7a0";
}
// XP2 pending 0x2dab7d0
bool GameCore::Unit::Operations::XP3::SacrificeUnit::CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const {
    /* XP2 assembly
    0x2dab7d0: push   rbp
    0x2dab7d1: push   r15
    0x2dab7d3: push   r14
    0x2dab7d5: push   r13
    0x2dab7d7: push   r12
    0x2dab7d9: push   rbx
    0x2dab7da: sub    rsp,0x1b8
    0x2dab7e1: mov    rbp,r9
    0x2dab7e4: mov    r14d,r8d
    0x2dab7e7: mov    rbx,rdx
    0x2dab7ea: mov    r13,rsi
    0x2dab7ed: mov    r12,rdi
    0x2dab7f0: mov    rdi,r13
    0x2dab7f3: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x2dab7f8: test   al,al
    0x2dab7fa: je     2dab8b7
    0x2dab800: mov    QWORD PTR [rsp+0x38],rbp
    0x2dab805: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2dab80a: mov    r15,rax
    0x2dab80d: mov    rdi,r13
    0x2dab810: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2dab815: lea    rdi,[rsp+0x30]
    0x2dab81a: mov    rsi,rax
    0x2dab81d: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2dab822: test   r15,r15
    0x2dab825: je     2dab8b7
    0x2dab82b: lea    rdi,[rsp+0x30]
    0x2dab830: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2dab835: mov    ebp,eax
    0x2dab837: test   bpl,bpl
    0x2dab83a: je     2dab8b9
    0x2dab83c: test   r14b,r14b
    0x2dab83f: jne    2dab8b9
    0x2dab841: mov    rsi,QWORD PTR [rbx+0x8]
    0x2dab845: test   rsi,rsi
    0x2dab848: je     2dab867
    0x2dab84a: mov    rax,QWORD PTR [r12]
    0x2dab84e: mov    rdi,r12
    0x2dab851: call   QWORD PTR [rax+0x90]
    0x2dab857: lea    rsi,[rax+0xc]
    0x2dab85b: lea    rdi,[rsp+0x28]
    0x2dab860: call   1e6f6d0 <GameCore::SharedParameters::Location0::AsLocation() const@plt>
    0x2dab865: jmp    2dab871
    0x2dab867: lea    rdi,[rsp+0x28]
    0x2dab86c: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2dab871: lea    rdi,[rsp+0x28]
    0x2dab876: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x2dab87b: test   al,al
    0x2dab87d: je     2dab8cd
    0x2dab87f: lea    rsi,[rsp+0x30]
    0x2dab884: lea    rdx,[rsp+0x28]
    0x2dab889: mov    rdi,r15
    0x2dab88c: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2dab891: cmp    eax,0x1
    0x2dab894: jg     2dab8b7
    0x2dab896: lea    rbx,[rsp+0x68]
    0x2dab89b: lea    rsi,[rsp+0x28]
    0x2dab8a0: mov    rdi,rbx
    0x2dab8a3: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2dab8a8: mov    rsi,rbx
    0x2dab8ab: mov    rdx,r13
    0x2dab8ae: call   1eb3470 <GameCore::Unit::Operations::XP3::SacrificeUnit::IsValidTile(GameCore::PlotCoord, GameCore::Unit::Instance const*) const@plt>
    0x2dab8b3: mov    ebp,eax
    0x2dab8b5: jmp    2dab8b9
    0x2dab8b7: xor    ebp,ebp
    0x2dab8b9: mov    eax,ebp
    0x2dab8bb: add    rsp,0x1b8
    0x2dab8c2: pop    rbx
    0x2dab8c3: pop    r12
    0x2dab8c5: pop    r13
    0x2dab8c7: pop    r14
    0x2dab8c9: pop    r15
    0x2dab8cb: pop    rbp
    0x2dab8cc: ret
    0x2dab8cd: cmp    QWORD PTR [rsp+0x38],0x0
    0x2dab8d3: je     2dabadd
    0x2dab8d9: lea    rbx,[rsp+0xf0]
    0x2dab8e1: mov    rdi,rbx
    0x2dab8e4: call   1eb65d0 <eastl::fixed_vector<int, 7ul, true, eastl::allocator>::fixed_vector()@plt>
    0x2dab8e9: lea    rdi,[rsp+0x40]
    0x2dab8ee: lea    rsi,[rsp+0x30]
    0x2dab8f3: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2dab8f8: lea    rsi,[rsp+0x40]
    0x2dab8fd: mov    rdx,r13
    0x2dab900: call   1eb3470 <GameCore::Unit::Operations::XP3::SacrificeUnit::IsValidTile(GameCore::PlotCoord, GameCore::Unit::Instance const*) const@plt>
    0x2dab905: test   al,al
    0x2dab907: je     2dab935
    0x2dab909: mov    rdi,r13
    0x2dab90c: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2dab911: mov    rdi,rax
    0x2dab914: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2dab919: mov    DWORD PTR [rsp+0x138],eax
    0x2dab920: lea    rdi,[rsp+0xf0]
    0x2dab928: lea    rsi,[rsp+0x138]
    0x2dab930: call   1e62c40 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 7ul, 4ul, 0ul, true, eastl::allocator> >::push_back(int&&)@plt>
    0x2dab935: mov    rax,QWORD PTR [r15]
    0x2dab938: lea    rsi,[rsp+0x30]
    0x2dab93d: mov    rdi,r15
    0x2dab940: call   QWORD PTR [rax+0x78]
    0x2dab943: mov    rbp,rax
    0x2dab946: mov    QWORD PTR [rsp+0x48],r13
    0x2dab94b: mov    QWORD PTR [rsp+0x50],rbx
    0x2dab950: mov    QWORD PTR [rsp+0x58],r15
    0x2dab955: mov    QWORD PTR [rsp+0x60],r12
    0x2dab95a: movups xmm0,XMMWORD PTR [rsp+0x48]
    0x2dab95f: movups xmm1,XMMWORD PTR [rsp+0x58]
    0x2dab964: movups XMMWORD PTR [rsp+0x10],xmm1
    0x2dab969: movups XMMWORD PTR [rsp],xmm0
    0x2dab96d: lea    rdi,[rsp+0x70]
    0x2dab972: call   2dabc40 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::Unit::Operations::XP3::SacrificeUnit::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Operations::Operation const&, GameCore::Map::Plot::Instance const*, bool, Data::TypedVariantMap*) const::$_0, void>(GameCore::Unit::Operations::XP3::SacrificeUnit::CanStart(GameCore::Unit::Instance const*, GameCore::Unit::Operations::Operation const&, GameCore::Map::Plot::Instance const*, bool, Data::TypedVariantMap*) const::$_0)>
    0x2dab977: lea    rcx,[rsp+0x70]
    0x2dab97c: mov    edx,0x1
    0x2dab981: mov    rdi,r15
    0x2dab984: mov    rsi,rbp
    0x2dab987: call   1e8b0a0 <GameCore::Map::IInstance::IterateRing(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x2dab98c: lea    rdi,[rsp+0x70]
    0x2dab991: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2dab996: lea    rdi,[rsp+0xa8]
    0x2dab99e: call   1e81860 <eastl::fixed_vector<unsigned int, 7ul, true, eastl::allocator>::fixed_vector()@plt>
    0x2dab9a3: mov    r15,QWORD PTR [rsp+0x38]
    0x2dab9a8: lea    rbx,[rsp+0xf0]
    0x2dab9b0: mov    rdi,rbx
    0x2dab9b3: call   1eb8460 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 7ul, 4ul, 0ul, true, eastl::allocator> >::begin()@plt>
    0x2dab9b8: mov    rbp,rax
    0x2dab9bb: mov    rdi,rbx
    0x2dab9be: call   1eab550 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 7ul, 4ul, 0ul, true, eastl::allocator> >::end()@plt>
    0x2dab9c3: mov    rbx,rax
    0x2dab9c6: cmp    rbp,rbx
    0x2dab9c9: je     2dab9fc
    0x2dab9cb: sub    rbx,rbp
    0x2dab9ce: lea    r14,[rsp+0xa8]
    0x2dab9d6: lea    rbp,[rsp+0x138]
    0x2dab9de: xchg   ax,ax
    0x2dab9e0: mov    DWORD PTR [rsp+0x138],0x34fec04d
    0x2dab9eb: mov    rdi,r14
    0x2dab9ee: mov    rsi,rbp
    0x2dab9f1: call   1ebcef0 <eastl::vector<unsigned int, eastl::fixed_vector_allocator<4ul, 7ul, 4ul, 0ul, true, eastl::allocator> >::push_back(unsigned int&&)@plt>
    0x2dab9f6: add    rbx,0xfffffffffffffffc
    0x2dab9fa: jne    2dab9e0
    0x2dab9fc: mov    rax,QWORD PTR [r15]
    0x2dab9ff: mov    r14,QWORD PTR [rax+0xe8]
    0x2daba06: lea    rbx,[rsp+0xf0]
    0x2daba0e: mov    rdi,rbx
    0x2daba11: call   1eae620 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 7ul, 4ul, 0ul, true, eastl::allocator> >::front()@plt>
    0x2daba16: mov    rbp,rax
    0x2daba19: mov    rdi,rbx
    0x2daba1c: call   1e04410 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 7ul, 4ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2daba21: mov    esi,0x7341ab55
    0x2daba26: mov    rdi,r15
    0x2daba29: mov    rdx,rbp
    0x2daba2c: mov    ecx,eax
    0x2daba2e: call   r14
    0x2daba31: mov    rax,QWORD PTR [r15]
    0x2daba34: mov    r14,QWORD PTR [rax+0xf0]
    0x2daba3b: lea    rbx,[rsp+0xa8]
    0x2daba43: mov    rdi,rbx
    0x2daba46: call   1e7fed0 <eastl::vector<unsigned int, eastl::fixed_vector_allocator<4ul, 7ul, 4ul, 0ul, true, eastl::allocator> >::front()@plt>
    0x2daba4b: mov    rbp,rax
    0x2daba4e: mov    rdi,rbx
    0x2daba51: call   1e95140 <eastl::vector<unsigned int, eastl::fixed_vector_allocator<4ul, 7ul, 4ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2daba56: mov    esi,0x257d8b5f
    0x2daba5b: mov    rdi,r15
    0x2daba5e: mov    rdx,rbp
    0x2daba61: mov    ecx,eax
    0x2daba63: call   r14
    0x2daba66: lea    rdi,[rsp+0xa8]
    0x2daba6e: call   1e95140 <eastl::vector<unsigned int, eastl::fixed_vector_allocator<4ul, 7ul, 4ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2daba73: test   eax,eax
    0x2daba75: jne    2dabaad
    0x2daba77: lea    rsi,[rip+0x1ebc5f]        # 2f976dd <typeinfo name for GameCore::Unit::Operations::RouteTo+0x8d>
    0x2daba7e: lea    rdi,[rsp+0x138]
    0x2daba86: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2daba8b: lea    rdx,[rsp+0x138]
    0x2daba93: mov    esi,0x87150719
    0x2daba98: mov    rdi,r15
    0x2daba9b: call   1f3e910 <GameCore::Reporting::AddString(Data::TypedVariantMap&, unsigned int, Localization::String const&)@plt>
    0x2dabaa0: lea    rdi,[rsp+0x138]
    0x2dabaa8: call   1e2f960 <Localization::String::~String()@plt>
    0x2dabaad: lea    rbx,[rsp+0xf0]
    0x2dabab5: mov    rdi,rbx
    0x2dabab8: call   1e04410 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 7ul, 4ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x2dababd: test   eax,eax
    0x2dababf: setne  bpl
    0x2dabac3: lea    rdi,[rsp+0xa8]
    0x2dabacb: call   1ee6cb0 <eastl::vector<unsigned int, eastl::fixed_vector_allocator<4ul, 7ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2dabad0: mov    rdi,rbx
    0x2dabad3: call   1eb3560 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 7ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2dabad8: jmp    2dab8b9
    0x2dabadd: mov    bpl,0x1
    0x2dabae0: jmp    2dab8b9
    0x2dabae5: mov    rbx,rax
    0x2dabae8: lea    rdi,[rsp+0x138]
    0x2dabaf0: call   1e2f960 <Localization::String::~String()@plt>
    0x2dabaf5: jmp    2dabb1c
    0x2dabaf7: jmp    2dabb19
    0x2dabaf9: mov    rbx,rax
    0x2dabafc: jmp    2dabb29
    0x2dabafe: mov    rbx,rax
    0x2dabb01: lea    rdi,[rsp+0x70]
    0x2dabb06: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x2dabb0b: jmp    2dabb29
    0x2dabb0d: jmp    2dabb19
    0x2dabb0f: mov    rbx,rax
    0x2dabb12: jmp    2dabb29
    0x2dabb14: mov    rbx,rax
    0x2dabb17: jmp    2dabb29
    0x2dabb19: mov    rbx,rax
    0x2dabb1c: lea    rdi,[rsp+0xa8]
    0x2dabb24: call   1ee6cb0 <eastl::vector<unsigned int, eastl::fixed_vector_allocator<4ul, 7ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2dabb29: lea    rdi,[rsp+0xf0]
    0x2dabb31: call   1eb3560 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 7ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2dabb36: mov    rdi,rbx
    0x2dabb39: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2dab7d0";
}
// XP2 pending 0x2dabc80
void GameCore::Unit::Operations::XP3::SacrificeUnit::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData) {
    /* XP2 assembly
    0x2dabc80: push   rbp
    0x2dabc81: push   r15
    0x2dabc83: push   r14
    0x2dabc85: push   r13
    0x2dabc87: push   r12
    0x2dabc89: push   rbx
    0x2dabc8a: sub    rsp,0x38
    0x2dabc8e: mov    BYTE PTR [rcx],0x1
    0x2dabc91: mov    r12,rsi
    0x2dabc94: mov    rsi,QWORD PTR [rdx+0x8]
    0x2dabc98: test   rsi,rsi
    0x2dabc9b: je     2dabcb6
    0x2dabc9d: mov    rax,QWORD PTR [rdi]
    0x2dabca0: call   QWORD PTR [rax+0x90]
    0x2dabca6: lea    rsi,[rax+0xc]
    0x2dabcaa: lea    rdi,[rsp+0x10]
    0x2dabcaf: call   1e6f6d0 <GameCore::SharedParameters::Location0::AsLocation() const@plt>
    0x2dabcb4: jmp    2dabcc0
    0x2dabcb6: lea    rdi,[rsp+0x10]
    0x2dabcbb: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2dabcc0: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2dabcc5: mov    rbx,rax
    0x2dabcc8: mov    rdi,r12
    0x2dabccb: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2dabcd0: mov    edi,eax
    0x2dabcd2: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2dabcd7: mov    QWORD PTR [rsp+0x18],rax
    0x2dabcdc: test   rbx,rbx
    0x2dabcdf: je     2dabe7d
    0x2dabce5: call   1f96e40 <GameCore::Definitions::GetUnitOperation_XP2Definitions()@plt>
    0x2dabcea: mov    rbp,rax
    0x2dabced: call   1f75a90 <GameCore::Unit::Operations::XP3::SacrificeUnit::GetOperationHash()@plt>
    0x2dabcf2: mov    rdi,rbp
    0x2dabcf5: mov    esi,eax
    0x2dabcf7: call   1e16e40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation_XP2>::Find(unsigned int) const@plt>
    0x2dabcfc: mov    QWORD PTR [rsp+0x8],rax
    0x2dabd01: mov    rax,QWORD PTR [rbx]
    0x2dabd04: mov    rdi,rbx
    0x2dabd07: call   QWORD PTR [rax+0xc0]
    0x2dabd0d: mov    rbx,rax
    0x2dabd10: mov    rdi,r12
    0x2dabd13: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x2dabd18: lea    rsi,[rsp+0x10]
    0x2dabd1d: mov    rdi,rbx
    0x2dabd20: mov    edx,eax
    0x2dabd22: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x2dabd27: mov    rbp,rax
    0x2dabd2a: mov    rdi,rbp
    0x2dabd2d: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2dabd32: mov    rbx,rax
    0x2dabd35: mov    rdi,rbp
    0x2dabd38: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2dabd3d: mov    r13,rax
    0x2dabd40: cmp    rbx,r13
    0x2dabd43: je     2dabe7d
    0x2dabd49: nop    DWORD PTR [rax+0x0]
    0x2dabd50: mov    rdi,rbx
    0x2dabd53: call   1ee48d0 <GameCore::Unit::CManager::EditUnit(GameCore::Player::ComponentID const&)@plt>
    0x2dabd58: mov    r14,rax
    0x2dabd5b: mov    rdi,r14
    0x2dabd5e: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2dabd63: mov    r15d,eax
    0x2dabd66: mov    rdi,r12
    0x2dabd69: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2dabd6e: cmp    r15d,eax
    0x2dabd71: jne    2dabe70
    0x2dabd77: mov    esi,0x1
    0x2dabd7c: mov    rdi,r14
    0x2dabd7f: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2dabd84: test   eax,eax
    0x2dabd86: je     2dabe70
    0x2dabd8c: mov    rdi,r14
    0x2dabd8f: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x2dabd94: test   eax,eax
    0x2dabd96: jne    2dabe70
    0x2dabd9c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2dabda1: mov    rdi,rax
    0x2dabda4: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2dabda9: lea    rdi,[rax+0x1530]
    0x2dabdb0: mov    rsi,r14
    0x2dabdb3: mov    rdx,r12
    0x2dabdb6: call   1f213b0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Unit::Instance const*, GameCore::Unit::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)@plt>
    0x2dabdbb: mov    esi,0xee3a2c37
    0x2dabdc0: lea    rdi,[rsp+0x28]
    0x2dabdc5: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2dabdca: lea    rbp,[rsp+0x30]
    0x2dabdcf: mov    rdi,rbp
    0x2dabdd2: mov    rsi,r14
    0x2dabdd5: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2dabdda: mov    rdi,r14
    0x2dabddd: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2dabde2: mov    rdi,QWORD PTR [rsp+0x28]
    0x2dabde7: mov    rsi,rbp
    0x2dabdea: mov    rdx,rax
    0x2dabded: call   1f302f0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&)@plt>
    0x2dabdf2: mov    esi,0xc1300ee7
    0x2dabdf7: lea    rdi,[rsp+0x20]
    0x2dabdfc: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2dabe01: mov    rdi,rbp
    0x2dabe04: mov    rsi,r14
    0x2dabe07: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2dabe0c: mov    rdi,QWORD PTR [rsp+0x20]
    0x2dabe11: xor    edx,edx
    0x2dabe13: mov    rsi,rbp
    0x2dabe16: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2dabe1b: mov    rdi,QWORD PTR [rsp+0x18]
    0x2dabe20: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2dabe25: mov    rdi,rax
    0x2dabe28: mov    rsi,r14
    0x2dabe2b: call   1dffee0 <GameCore::Player::Units::DelayedDestroy(GameCore::Unit::Instance*)@plt>
    0x2dabe30: mov    rdi,r12
    0x2dabe33: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x2dabe38: cmp    QWORD PTR [rsp+0x8],0x0
    0x2dabe3e: je     2dabe70
    0x2dabe40: call   1e2e520 <GameCore::Game::Climate::Manager::Edit()@plt>
    0x2dabe45: mov    r14,rax
    0x2dabe48: mov    rdi,r12
    0x2dabe4b: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2dabe50: mov    ebp,eax
    0x2dabe52: mov    rdi,QWORD PTR [rsp+0x8]
    0x2dabe57: call   1e453a0 <GameCore::Definition::UnitOperation_XP2::GetCO2Production() const@plt>
    0x2dabe5c: neg    eax
    0x2dabe5e: mov    rdi,r14
    0x2dabe61: mov    esi,ebp
    0x2dabe63: mov    edx,eax
    0x2dabe65: call   1e97520 <GameCore::Game::Climate::Manager::SequesterCarbon(GameCore::PlayerTypes, int)@plt>
    0x2dabe6a: nop    WORD PTR [rax+rax*1+0x0]
    0x2dabe70: add    rbx,0x8
    0x2dabe74: cmp    r13,rbx
    0x2dabe77: jne    2dabd50
    0x2dabe7d: add    rsp,0x38
    0x2dabe81: pop    rbx
    0x2dabe82: pop    r12
    0x2dabe84: pop    r13
    0x2dabe86: pop    r14
    0x2dabe88: pop    r15
    0x2dabe8a: pop    rbp
    0x2dabe8b: ret
    */
    throw "TODO: reconstruct 0x2dabc80";
}
// XP2 pending 0x2dac010
GameCore::SharedParameters::InstanceRef GameCore::Unit::Operations::XP3::SacrificeUnit::MakeParameters() const {
    /* XP2 assembly
    0x2dac010: push   rbp
    0x2dac011: push   r14
    0x2dac013: push   rbx
    0x2dac014: mov    rbx,rdi
    0x2dac017: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2dac01c: mov    r14d,eax
    0x2dac01f: lea    rdx,[rip+0x1eb64f]        # 2f97675 <typeinfo name for GameCore::Unit::Operations::RouteTo+0x25>
    0x2dac026: mov    edi,0x18
    0x2dac02b: mov    ecx,0xe3
    0x2dac030: mov    r8d,0x33
    0x2dac036: xor    r9d,r9d
    0x2dac039: mov    esi,r14d
    0x2dac03c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2dac041: mov    rbp,rax
    0x2dac044: xorps  xmm0,xmm0
    0x2dac047: movups XMMWORD PTR [rbp+0x0],xmm0
    0x2dac04b: mov    QWORD PTR [rbp+0x10],0x0
    0x2dac053: mov    rdi,rbp
    0x2dac056: call   1f8f9e0 <GameCore::SharedParameters::SingleLocation::SingleLocation()@plt>
    0x2dac05b: xor    edx,edx
    0x2dac05d: mov    rdi,rbx
    0x2dac060: mov    rsi,rbp
    0x2dac063: call   1e7ad70 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::shared_ptr<GameCore::SharedParameters::SingleLocation>(GameCore::SharedParameters::SingleLocation*, std::__1::enable_if<is_convertible<GameCore::SharedParameters::SingleLocation*, GameCore::SharedParameters::Instance*>::value, std::__1::shared_ptr<GameCore::SharedParameters::Instance>::__nat>::type)@plt>
    0x2dac068: mov    rax,rbx
    0x2dac06b: pop    rbx
    0x2dac06c: pop    r14
    0x2dac06e: pop    rbp
    0x2dac06f: ret
    0x2dac070: mov    rbx,rax
    0x2dac073: lea    rdx,[rip+0x1eb5fb]        # 2f97675 <typeinfo name for GameCore::Unit::Operations::RouteTo+0x25>
    0x2dac07a: mov    ecx,0xe3
    0x2dac07f: mov    r8d,0x33
    0x2dac085: xor    r9d,r9d
    0x2dac088: mov    rdi,rbp
    0x2dac08b: mov    esi,r14d
    0x2dac08e: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2dac093: mov    rdi,rbx
    0x2dac096: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2dac010";
}
// XP2 pending 0x2dac3a0
GameCore::Unit::Operations::XP3::SacrificeUnit::ClassParameters * GameCore::Unit::Operations::XP3::SacrificeUnit::EditParameters(GameCore::SharedParameters::Instance * pkParameters) const {
    /* XP2 assembly
    0x2dac3a0: mov    rax,rsi
    0x2dac3a3: ret
    */
    throw "TODO: reconstruct 0x2dac3a0";
}
// XP2 pending 0x2dac3b0
const GameCore::Unit::Operations::XP3::SacrificeUnit::ClassParameters * GameCore::Unit::Operations::XP3::SacrificeUnit::GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const {
    /* XP2 assembly
    0x2dac3b0: mov    rax,rsi
    0x2dac3b3: ret
    */
    throw "TODO: reconstruct 0x2dac3b0";
}
// XP2 pending 0x2dabe90
GameCore::Unit::Operations::Request GameCore::Unit::Operations::XP3::SacrificeUnit::MakeRequest() {
    /* XP2 assembly
    0x2dabe90: push   rbx
    0x2dabe91: mov    rbx,rdi
    0x2dabe94: call   1dfe290 <GameCore::Unit::Operations::XP3::SacrificeUnit::GetOperationType()@plt>
    0x2dabe99: mov    rdi,rbx
    0x2dabe9c: mov    esi,eax
    0x2dabe9e: call   1f80d90 <GameCore::Unit::Operations::Request::Request(GameCore::UnitOperationTypes)@plt>
    0x2dabea3: mov    rax,rbx
    0x2dabea6: pop    rbx
    0x2dabea7: ret
    */
    throw "TODO: reconstruct 0x2dabe90";
}
// XP2 pending 0x2dabeb0
bool GameCore::Unit::Operations::XP3::SacrificeUnit::MakeRequest(const GameCore::Player::UnitID kWho, GameCore::Unit::Operations::Request * pkRequest) {
    /* XP2 assembly
    0x2dabeb0: push   r15
    0x2dabeb2: push   r14
    0x2dabeb4: push   rbx
    0x2dabeb5: sub    rsp,0x20
    0x2dabeb9: mov    r14,rsi
    0x2dabebc: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2dabec1: mov    rcx,QWORD PTR [rax]
    0x2dabec4: mov    esi,0x6e290af6
    0x2dabec9: mov    rdi,rax
    0x2dabecc: call   QWORD PTR [rcx+0x98]
    0x2dabed2: mov    rbx,rax
    0x2dabed5: test   rbx,rbx
    0x2dabed8: je     2dabf37
    0x2dabeda: mov    rdi,rbx
    0x2dabedd: call   1e4b880 <GameCore::Unit::Operations::BaseHandler::GetType() const@plt>
    0x2dabee2: mov    DWORD PTR [r14],eax
    0x2dabee5: mov    rax,QWORD PTR [rbx]
    0x2dabee8: mov    r15,rsp
    0x2dabeeb: mov    rdi,r15
    0x2dabeee: mov    rsi,rbx
    0x2dabef1: call   QWORD PTR [rax+0x80]
    0x2dabef7: mov    rax,QWORD PTR [rsp]
    0x2dabefb: mov    rcx,QWORD PTR [rsp+0x8]
    0x2dabf00: xorps  xmm0,xmm0
    0x2dabf03: movaps XMMWORD PTR [rsp],xmm0
    0x2dabf07: mov    rdx,QWORD PTR [r14+0x8]
    0x2dabf0b: mov    QWORD PTR [rsp+0x10],rdx
    0x2dabf10: mov    QWORD PTR [r14+0x8],rax
    0x2dabf14: mov    rax,QWORD PTR [r14+0x10]
    0x2dabf18: mov    QWORD PTR [rsp+0x18],rax
    0x2dabf1d: mov    QWORD PTR [r14+0x10],rcx
    0x2dabf21: lea    rdi,[rsp+0x10]
    0x2dabf26: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2dabf2b: mov    rdi,r15
    0x2dabf2e: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2dabf33: mov    al,0x1
    0x2dabf35: jmp    2dabf39
    0x2dabf37: xor    eax,eax
    0x2dabf39: add    rsp,0x20
    0x2dabf3d: pop    rbx
    0x2dabf3e: pop    r14
    0x2dabf40: pop    r15
    0x2dabf42: ret
    */
    throw "TODO: reconstruct 0x2dabeb0";
}
// XP2 pending 0x2dabf50
bool GameCore::Unit::Operations::XP3::SacrificeUnit::MakeRequest(const GameCore::PlotCoord & kWhere, GameCore::Unit::Operations::Request * pkRequest) {
    /* XP2 assembly
    0x2dabf50: push   r15
    0x2dabf52: push   r14
    0x2dabf54: push   r12
    0x2dabf56: push   rbx
    0x2dabf57: sub    rsp,0x28
    0x2dabf5b: mov    r15,rsi
    0x2dabf5e: mov    r14,rdi
    0x2dabf61: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2dabf66: mov    rbx,rax
    0x2dabf69: mov    rax,QWORD PTR [rbx]
    0x2dabf6c: mov    r12,QWORD PTR [rax+0x98]
    0x2dabf73: call   1f75a90 <GameCore::Unit::Operations::XP3::SacrificeUnit::GetOperationHash()@plt>
    0x2dabf78: mov    rdi,rbx
    0x2dabf7b: mov    esi,eax
    0x2dabf7d: call   r12
    0x2dabf80: mov    rbx,rax
    0x2dabf83: test   rbx,rbx
    0x2dabf86: je     2dabffe
    0x2dabf88: call   1dfe290 <GameCore::Unit::Operations::XP3::SacrificeUnit::GetOperationType()@plt>
    0x2dabf8d: mov    DWORD PTR [r15],eax
    0x2dabf90: mov    rax,QWORD PTR [rbx]
    0x2dabf93: mov    r12,rsp
    0x2dabf96: mov    rdi,r12
    0x2dabf99: mov    rsi,rbx
    0x2dabf9c: call   QWORD PTR [rax+0x80]
    0x2dabfa2: mov    rax,QWORD PTR [rsp]
    0x2dabfa6: mov    rcx,QWORD PTR [rsp+0x8]
    0x2dabfab: xorps  xmm0,xmm0
    0x2dabfae: movaps XMMWORD PTR [rsp],xmm0
    0x2dabfb2: mov    rdx,QWORD PTR [r15+0x8]
    0x2dabfb6: mov    QWORD PTR [rsp+0x18],rdx
    0x2dabfbb: mov    QWORD PTR [r15+0x8],rax
    0x2dabfbf: mov    rax,QWORD PTR [r15+0x10]
    0x2dabfc3: mov    QWORD PTR [rsp+0x20],rax
    0x2dabfc8: mov    QWORD PTR [r15+0x10],rcx
    0x2dabfcc: lea    rdi,[rsp+0x18]
    0x2dabfd1: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2dabfd6: mov    rdi,r12
    0x2dabfd9: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x2dabfde: mov    rax,QWORD PTR [rbx]
    0x2dabfe1: mov    rsi,QWORD PTR [r15+0x8]
    0x2dabfe5: mov    rdi,rbx
    0x2dabfe8: call   QWORD PTR [rax+0x88]
    0x2dabfee: lea    rdi,[rax+0xc]
    0x2dabff2: mov    rsi,r14
    0x2dabff5: call   1f5fec0 <GameCore::SharedParameters::Location0::SetAsLocation(GameCore::PlotCoord const&)@plt>
    0x2dabffa: mov    al,0x1
    0x2dabffc: jmp    2dac000
    0x2dabffe: xor    eax,eax
    0x2dac000: add    rsp,0x28
    0x2dac004: pop    rbx
    0x2dac005: pop    r12
    0x2dac007: pop    r14
    0x2dac009: pop    r15
    0x2dac00b: ret
    */
    throw "TODO: reconstruct 0x2dabf50";
}
// XP2 pending 0x2dabb40
bool GameCore::Unit::Operations::XP3::SacrificeUnit::IsValidTile(GameCore::PlotCoord kTile, const GameCore::Unit::Instance * pkUnit) const {
    /* XP2 assembly
    0x2dabb40: push   rbp
    0x2dabb41: push   r15
    0x2dabb43: push   r14
    0x2dabb45: push   r12
    0x2dabb47: push   rbx
    0x2dabb48: mov    r14,rdx
    0x2dabb4b: mov    r15,rsi
    0x2dabb4e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2dabb53: mov    rbx,rax
    0x2dabb56: call   1e983b0 <GameCore::Map::Feature::Manager::Edit()@plt>
    0x2dabb5b: mov    r12,rax
    0x2dabb5e: test   rbx,rbx
    0x2dabb61: je     2dabc27
    0x2dabb67: mov    rax,QWORD PTR [rbx]
    0x2dabb6a: mov    rdi,rbx
    0x2dabb6d: mov    rsi,r15
    0x2dabb70: call   QWORD PTR [rax+0x78]
    0x2dabb73: test   rax,rax
    0x2dabb76: je     2dabc27
    0x2dabb7c: mov    rdi,rax
    0x2dabb7f: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2dabb84: mov    rdi,r12
    0x2dabb87: mov    esi,eax
    0x2dabb89: call   1e5d890 <GameCore::Map::Feature::Manager::IsTileEruptionSusceptible(int) const@plt>
    0x2dabb8e: test   al,al
    0x2dabb90: je     2dabc27
    0x2dabb96: mov    rax,QWORD PTR [rbx]
    0x2dabb99: mov    rdi,rbx
    0x2dabb9c: call   QWORD PTR [rax+0xc0]
    0x2dabba2: mov    rbx,rax
    0x2dabba5: mov    rdi,r14
    0x2dabba8: call   1ebee30 <GameCore::Unit::IInstance::GetLocationLayer() const@plt>
    0x2dabbad: mov    rdi,rbx
    0x2dabbb0: mov    rsi,r15
    0x2dabbb3: mov    edx,eax
    0x2dabbb5: call   1e3c3f0 <GameCore::Map::UnitContainer::GetUnits(GameCore::PlotCoord const&, unsigned int) const@plt>
    0x2dabbba: mov    r15,rax
    0x2dabbbd: mov    rdi,r15
    0x2dabbc0: call   1e20be0 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::begin() const@plt>
    0x2dabbc5: mov    rbx,rax
    0x2dabbc8: mov    rdi,r15
    0x2dabbcb: call   1fa7910 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::end() const@plt>
    0x2dabbd0: mov    r15,rax
    0x2dabbd3: cmp    rbx,r15
    0x2dabbd6: je     2dabc27
    0x2dabbd8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2dabbe0: mov    rdi,rbx
    0x2dabbe3: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x2dabbe8: mov    r12,rax
    0x2dabbeb: mov    rdi,r12
    0x2dabbee: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2dabbf3: mov    ebp,eax
    0x2dabbf5: mov    rdi,r14
    0x2dabbf8: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2dabbfd: cmp    ebp,eax
    0x2dabbff: jne    2dabc1e
    0x2dabc01: mov    esi,0x1
    0x2dabc06: mov    rdi,r12
    0x2dabc09: call   1f0cb90 <GameCore::Unit::Instance::GetCombat(bool) const@plt>
    0x2dabc0e: test   eax,eax
    0x2dabc10: je     2dabc1e
    0x2dabc12: mov    rdi,r12
    0x2dabc15: call   1faa410 <GameCore::Unit::CInstance::GetFormationClass() const@plt>
    0x2dabc1a: test   eax,eax
    0x2dabc1c: je     2dabc32
    0x2dabc1e: add    rbx,0x8
    0x2dabc22: cmp    r15,rbx
    0x2dabc25: jne    2dabbe0
    0x2dabc27: xor    eax,eax
    0x2dabc29: pop    rbx
    0x2dabc2a: pop    r12
    0x2dabc2c: pop    r14
    0x2dabc2e: pop    r15
    0x2dabc30: pop    rbp
    0x2dabc31: ret
    0x2dabc32: mov    al,0x1
    0x2dabc34: jmp    2dabc29
    */
    throw "TODO: reconstruct 0x2dabb40";
}
#endif // XP2 scaffold
