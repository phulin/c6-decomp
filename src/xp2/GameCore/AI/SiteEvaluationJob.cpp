#include "xp2/GameCore/AI/SiteEvaluationJob.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2133c50
SiteEvaluationJob::SiteEvaluationJob(const GameCore::AI::SiteEvaluationJob &) {
    /* XP2 assembly
    0x2133c50: push   r14
    0x2133c52: push   rbx
    0x2133c53: push   rax
    0x2133c54: mov    r14,rsi
    0x2133c57: mov    rbx,rdi
    0x2133c5a: call   1ea7950 <Platform::Job::Job(Platform::Job const&)@plt>
    0x2133c5f: mov    rax,QWORD PTR [rip+0x19e0f9a]        # 3b14c00 <vtable for GameCore::AI::SiteEvaluationJob+0xf4340>
    0x2133c66: add    rax,0x10
    0x2133c6a: mov    QWORD PTR [rbx],rax
    0x2133c6d: mov    eax,DWORD PTR [r14+0x30]
    0x2133c71: mov    DWORD PTR [rbx+0x30],eax
    0x2133c74: mov    rax,QWORD PTR [r14+0x28]
    0x2133c78: mov    QWORD PTR [rbx+0x28],rax
    0x2133c7c: lea    rdi,[rbx+0x34]
    0x2133c80: lea    rsi,[r14+0x34]
    0x2133c84: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2133c89: lea    rdi,[rbx+0x40]
    0x2133c8d: lea    rsi,[r14+0x40]
    0x2133c91: call   1e68f70 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2133c96: movups xmm0,XMMWORD PTR [r14+0x58]
    0x2133c9b: movups XMMWORD PTR [rbx+0x58],xmm0
    0x2133c9f: add    rsp,0x8
    0x2133ca3: pop    rbx
    0x2133ca4: pop    r14
    0x2133ca6: ret
    0x2133ca7: mov    r14,rax
    0x2133caa: mov    rdi,rbx
    0x2133cad: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2133cb2: mov    rdi,r14
    0x2133cb5: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2133c50);
}

// XP2 pending 0x21922f0
xp2::Type<"AutoVariableString"> SiteEvaluationJob::toString() const {
    /* XP2 assembly
    0x21922f0: push   r14
    0x21922f2: push   rbx
    0x21922f3: push   rax
    0x21922f4: mov    rbx,rsi
    0x21922f7: mov    r14,rdi
    0x21922fa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x21922ff: mov    esi,0x40
    0x2192304: mov    rdi,r14
    0x2192307: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x219230c: mov    edx,DWORD PTR [rbx+0x28]
    0x219230f: mov    ecx,DWORD PTR [rbx+0x30]
    0x2192312: cmp    BYTE PTR [rbx+0x58],0x0
    0x2192316: lea    rax,[rip+0xc9d579]        # 2e2f896 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x206>
    0x219231d: lea    r8,[rip+0xc9d56e]        # 2e2f892 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x202>
    0x2192324: cmove  r8,rax
    0x2192328: mov    r9d,DWORD PTR [rbx+0x34]
    0x219232c: mov    eax,DWORD PTR [rbx+0x38]
    0x219232f: mov    DWORD PTR [rsp],eax
    0x2192332: lea    rsi,[rip+0xc9d530]        # 2e2f869 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x1d9>
    0x2192339: xor    eax,eax
    0x219233b: mov    rdi,r14
    0x219233e: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2192343: mov    rax,r14
    0x2192346: add    rsp,0x8
    0x219234a: pop    rbx
    0x219234b: pop    r14
    0x219234d: ret
    0x219234e: mov    rbx,rax
    0x2192351: mov    rdi,r14
    0x2192354: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2192359: mov    rdi,rbx
    0x219235c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21922f0);
}

// XP2 pending 0x2192860
SiteEvaluationJob::SiteEvaluationJob() {
    /* XP2 assembly
    0x2192860: push   r14
    0x2192862: push   rbx
    0x2192863: push   rax
    0x2192864: mov    rbx,rdi
    0x2192867: call   1f4b010 <Platform::Job::Job()@plt>
    0x219286c: mov    rax,QWORD PTR [rip+0x198238d]        # 3b14c00 <vtable for GameCore::AI::SiteEvaluationJob+0xf4340>
    0x2192873: add    rax,0x10
    0x2192877: mov    QWORD PTR [rbx],rax
    0x219287a: mov    eax,0xffffffff
    0x219287f: mov    QWORD PTR [rbx+0x28],rax
    0x2192883: mov    DWORD PTR [rbx+0x30],0xffffffff
    0x219288a: lea    rdi,[rbx+0x34]
    0x219288e: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2192893: lea    rdi,[rbx+0x40]
    0x2192897: call   1f73020 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x219289c: mov    BYTE PTR [rbx+0x59],0x0
    0x21928a0: mov    QWORD PTR [rbx+0x60],0x0
    0x21928a8: add    rsp,0x8
    0x21928ac: pop    rbx
    0x21928ad: pop    r14
    0x21928af: ret
    0x21928b0: mov    r14,rax
    0x21928b3: mov    rdi,rbx
    0x21928b6: call   1e147b0 <Platform::Job::~Job()@plt>
    0x21928bb: mov    rdi,r14
    0x21928be: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2192860);
}

// XP2 pending 0x21928d0
// XP2 pending 0x2192930
SiteEvaluationJob::~SiteEvaluationJob() {
    /* XP2 assembly
    0x21928d0: push   rbx
    0x21928d1: mov    rbx,rdi
    0x21928d4: mov    rax,QWORD PTR [rip+0x1982325]        # 3b14c00 <vtable for GameCore::AI::SiteEvaluationJob+0xf4340>
    0x21928db: add    rax,0x10
    0x21928df: mov    QWORD PTR [rbx],rax
    0x21928e2: call   1e8e920 <GameCore::AI::SiteEvaluationJob::Reset()@plt>
    0x21928e7: lea    rdi,[rbx+0x40]
    0x21928eb: call   1eedbf0 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21928f0: mov    rdi,rbx
    0x21928f3: pop    rbx
    0x21928f4: jmp    1e147b0 <Platform::Job::~Job()@plt>
    */
    /* XP2 assembly
    0x2192930: push   rbx
    0x2192931: mov    rbx,rdi
    0x2192934: call   1f00460 <GameCore::AI::SiteEvaluationJob::~SiteEvaluationJob()@plt>
    0x2192939: mov    rdi,rbx
    0x219293c: pop    rbx
    0x219293d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x21928d0);
}

// XP2 pending 0x2192900
void SiteEvaluationJob::Reset() {
    /* XP2 assembly
    0x2192900: push   rbx
    0x2192901: mov    rbx,rdi
    0x2192904: lea    rdi,[rbx+0x40]
    0x2192908: call   1e207e0 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x219290d: movabs rax,0xffffffff00000000
    0x2192917: mov    QWORD PTR [rbx+0x2c],rax
    0x219291b: mov    WORD PTR [rbx+0x58],0x0
    0x2192921: pop    rbx
    0x2192922: ret
    */
    xp2::unimplemented(0x2192900);
}

// XP2 pending 0x2192950
void SiteEvaluationJob::ResetTurn() {
    /* XP2 assembly
    0x2192950: mov    WORD PTR [rdi+0x58],0x0
    0x2192956: ret
    */
    xp2::unimplemented(0x2192950);
}

// XP2 pending 0x2192960
void SiteEvaluationJob::Initialize(GameCore::PlayerTypes owner, GameCore::IDType regionId) {
    /* XP2 assembly
    0x2192960: push   rbp
    0x2192961: push   r15
    0x2192963: push   r14
    0x2192965: push   r13
    0x2192967: push   r12
    0x2192969: push   rbx
    0x219296a: sub    rsp,0x18
    0x219296e: mov    ebx,edx
    0x2192970: mov    r12,rdi
    0x2192973: mov    DWORD PTR [rsp+0x8],esi
    0x2192977: mov    DWORD PTR [r12+0x28],esi
    0x219297c: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2192981: mov    rcx,QWORD PTR [rax]
    0x2192984: mov    rdi,rax
    0x2192987: call   QWORD PTR [rcx+0x110]
    0x219298d: mov    rdi,rax
    0x2192990: mov    DWORD PTR [rsp+0x4],ebx
    0x2192994: mov    esi,ebx
    0x2192996: call   1f8a410 <GameCore::Map::Region::Container::Get(int) const@plt>
    0x219299b: mov    rbx,rax
    0x219299e: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x21929a3: mov    rdi,rax
    0x21929a6: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x21929ab: mov    ebp,eax
    0x21929ad: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x21929b2: mov    rdi,rax
    0x21929b5: call   1ea1ad0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::GetCount() const@plt>
    0x21929ba: mov    r13d,eax
    0x21929bd: test   rbx,rbx
    0x21929c0: je     2192a86
    0x21929c6: mov    rdi,rbx
    0x21929c9: call   1f6a2d0 <GameCore::Map::Region::Instance::GetPlotCount() const@plt>
    0x21929ce: cmp    eax,DWORD PTR [r12+0x2c]
    0x21929d3: je     2192a86
    0x21929d9: mov    rdi,r12
    0x21929dc: call   1e8e920 <GameCore::AI::SiteEvaluationJob::Reset()@plt>
    0x21929e1: mov    rdi,rbx
    0x21929e4: call   1f6a2d0 <GameCore::Map::Region::Instance::GetPlotCount() const@plt>
    0x21929e9: mov    DWORD PTR [r12+0x2c],eax
    0x21929ee: lea    r14,[r12+0x40]
    0x21929f3: movsxd rsi,eax
    0x21929f6: mov    rdi,r14
    0x21929f9: call   1f9c5b0 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x21929fe: mov    rdi,r14
    0x2192a01: call   1e40580 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2192a06: mov    rbx,rax
    0x2192a09: mov    rdi,r14
    0x2192a0c: call   1eb0950 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2192a11: mov    r14,rax
    0x2192a14: cmp    rbx,r14
    0x2192a17: je     2192a86
    0x2192a19: sub    r14,rbx
    0x2192a1c: add    rbx,0x88
    0x2192a23: lea    r15,[rsp+0xc]
    0x2192a28: nop    DWORD PTR [rax+rax*1+0x0]
    0x2192a30: mov    DWORD PTR [rsp+0x14],0x0
    0x2192a38: mov    rdi,rbx
    0x2192a3b: mov    esi,ebp
    0x2192a3d: lea    rdx,[rsp+0x14]
    0x2192a42: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2192a47: lea    rdi,[rbx+0x18]
    0x2192a4b: mov    DWORD PTR [rsp+0x10],0x0
    0x2192a53: mov    esi,ebp
    0x2192a55: lea    rdx,[rsp+0x10]
    0x2192a5a: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2192a5f: lea    rdi,[rbx+0x30]
    0x2192a63: mov    DWORD PTR [rsp+0xc],0x0
    0x2192a6b: mov    esi,r13d
    0x2192a6e: mov    rdx,r15
    0x2192a71: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2192a76: add    rbx,0xd8
    0x2192a7d: add    r14,0xffffffffffffff28
    0x2192a84: jne    2192a30
    0x2192a86: mov    eax,DWORD PTR [rsp+0x4]
    0x2192a8a: mov    DWORD PTR [r12+0x30],eax
    0x2192a8f: mov    BYTE PTR [r12+0x58],0x0
    0x2192a95: mov    edi,DWORD PTR [rsp+0x8]
    0x2192a99: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2192a9e: mov    rdi,rax
    0x2192aa1: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x2192aa6: mov    rdi,rax
    0x2192aa9: call   1fb5380 <GameCore::AI::GrandStrategic::GetCityPlanner()@plt>
    0x2192aae: mov    QWORD PTR [r12+0x60],rax
    0x2192ab3: add    r12,0x40
    0x2192ab7: mov    rdi,r12
    0x2192aba: call   1e40580 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2192abf: mov    rbx,rax
    0x2192ac2: mov    rdi,r12
    0x2192ac5: call   1eb0950 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2192aca: mov    rbp,rax
    0x2192acd: cmp    rbx,rbp
    0x2192ad0: je     2192af4
    0x2192ad2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2192ae0: mov    rdi,rbx
    0x2192ae3: call   1eed430 <GameCore::AI::PlotEvaluation::Reset()@plt>
    0x2192ae8: add    rbx,0xd8
    0x2192aef: cmp    rbp,rbx
    0x2192af2: jne    2192ae0
    0x2192af4: add    rsp,0x18
    0x2192af8: pop    rbx
    0x2192af9: pop    r12
    0x2192afb: pop    r13
    0x2192afd: pop    r14
    0x2192aff: pop    r15
    0x2192b01: pop    rbp
    0x2192b02: ret
    */
    xp2::unimplemented(0x2192960);
}

// XP2 pending 0x2192b10
void SiteEvaluationJob::Execute(const uint32_t threadId) {
    /* XP2 assembly
    0x2192b10: push   rbp
    0x2192b11: push   r15
    0x2192b13: push   r14
    0x2192b15: push   r13
    0x2192b17: push   r12
    0x2192b19: push   rbx
    0x2192b1a: sub    rsp,0x78
    0x2192b1e: mov    r14,rdi
    0x2192b21: cmp    DWORD PTR [r14+0x30],0xffffffff
    0x2192b26: je     2192c37
    0x2192b2c: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2192b31: mov    r12,rax
    0x2192b34: mov    rdi,r12
    0x2192b37: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2192b3c: test   eax,eax
    0x2192b3e: jle    2192c37
    0x2192b44: lea    r15,[r14+0x40]
    0x2192b48: xor    r13d,r13d
    0x2192b4b: xor    ebp,ebp
    0x2192b4d: nop    DWORD PTR [rax]
    0x2192b50: mov    rax,QWORD PTR [r12]
    0x2192b54: mov    rdi,r12
    0x2192b57: mov    esi,ebp
    0x2192b59: call   QWORD PTR [rax+0x58]
    0x2192b5c: mov    rbx,rax
    0x2192b5f: test   rbx,rbx
    0x2192b62: je     2192bb0
    0x2192b64: mov    rdi,rbx
    0x2192b67: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x2192b6c: test   rax,rax
    0x2192b6f: je     2192bb0
    0x2192b71: mov    rdi,rbx
    0x2192b74: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x2192b79: mov    rdi,rax
    0x2192b7c: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x2192b81: cmp    eax,DWORD PTR [r14+0x30]
    0x2192b85: jne    2192bb0
    0x2192b87: movsxd rsi,r13d
    0x2192b8a: add    r13d,0x1
    0x2192b8e: mov    rdi,r15
    0x2192b91: call   1f527f0 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2192b96: mov    rdi,r14
    0x2192b99: mov    rsi,rbx
    0x2192b9c: mov    rdx,rax
    0x2192b9f: call   1e916e0 <GameCore::AI::SiteEvaluationJob::EvaluatePlot(GameCore::Map::Plot::Instance const*, GameCore::AI::PlotEvaluation&) const@plt>
    0x2192ba4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2192bb0: add    ebp,0x1
    0x2192bb3: mov    rdi,r12
    0x2192bb6: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2192bbb: cmp    ebp,eax
    0x2192bbd: jl     2192b50
    0x2192bbf: test   r13d,r13d
    0x2192bc2: jle    2192c37
    0x2192bc4: movsxd rax,r13d
    0x2192bc7: mov    QWORD PTR [rsp+0x8],rax
    0x2192bcc: xor    ebx,ebx
    0x2192bce: lea    r13,[rsp+0x18]
    0x2192bd3: lea    r12,[rsp+0x10]
    0x2192bd8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2192be0: mov    rbp,QWORD PTR [r14+0x60]
    0x2192be4: mov    rdi,r15
    0x2192be7: mov    rsi,rbx
    0x2192bea: call   1f527f0 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2192bef: xor    ecx,ecx
    0x2192bf1: mov    rdi,r13
    0x2192bf4: mov    rsi,rbp
    0x2192bf7: mov    rdx,rax
    0x2192bfa: call   1e6e380 <GameCore::AI::CityPlanner::ScorePlot(GameCore::AI::PlotEvaluation const&, GameCore::AI::SettleScoreInformation*) const@plt>
    0x2192bff: mov    rdi,r12
    0x2192c02: mov    rsi,r13
    0x2192c05: call   1f54110 <GameAttribute::Value() const@plt>
    0x2192c0a: mov    rdi,r15
    0x2192c0d: mov    rsi,rbx
    0x2192c10: call   1f527f0 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2192c15: lea    rdi,[rax+0xd0]
    0x2192c1c: mov    rsi,r12
    0x2192c1f: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2192c24: mov    rdi,r13
    0x2192c27: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x2192c2c: add    rbx,0x1
    0x2192c30: cmp    rbx,QWORD PTR [rsp+0x8]
    0x2192c35: jl     2192be0
    0x2192c37: lea    r15,[r14+0x40]
    0x2192c3b: mov    rdi,r15
    0x2192c3e: call   1e40580 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2192c43: mov    r12,rax
    0x2192c46: mov    rdi,r15
    0x2192c49: call   1eb0950 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2192c4e: mov    r13,rax
    0x2192c51: sub    rax,r12
    0x2192c54: mov    rcx,rax
    0x2192c57: sar    rcx,0x3
    0x2192c5b: movabs rbx,0x84bda12f684bda13
    0x2192c65: imul   rbx,rcx
    0x2192c69: test   rax,rax
    0x2192c6c: jle    2192c7e
    0x2192c6e: mov    rdi,rbx
    0x2192c71: call   1f76130 <std::__1::pair<GameCore::AI::PlotEvaluation*, long> std::__1::get_temporary_buffer<GameCore::AI::PlotEvaluation>(long)@plt>
    0x2192c76: mov    rbp,rax
    0x2192c79: mov    r9,rdx
    0x2192c7c: jmp    2192c83
    0x2192c7e: xor    ebp,ebp
    0x2192c80: xor    r9d,r9d
    0x2192c83: lea    rdx,[rsp+0x18]
    0x2192c88: mov    rdi,r12
    0x2192c8b: mov    rsi,r13
    0x2192c8e: mov    rcx,rbx
    0x2192c91: mov    r8,rbp
    0x2192c94: call   21938e0 <void std::__1::__stable_sort<GameCore::AI::SiteEvaluationJob::Execute(unsigned int)::$_0&, GameCore::AI::PlotEvaluation*>(GameCore::AI::PlotEvaluation*, GameCore::AI::PlotEvaluation*, GameCore::AI::SiteEvaluationJob::Execute(unsigned int)::$_0&, std::__1::iterator_traits<GameCore::AI::PlotEvaluation*>::difference_type, std::__1::iterator_traits<GameCore::AI::PlotEvaluation*>::value_type*, long)>
    0x2192c99: test   rbp,rbp
    0x2192c9c: je     2192ca6
    0x2192c9e: mov    rdi,rbp
    0x2192ca1: call   1e79f60 <operator delete(void*)@plt>
    0x2192ca6: xor    esi,esi
    0x2192ca8: mov    rdi,r15
    0x2192cab: call   1f527f0 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2192cb0: cmp    BYTE PTR [rax+0x82],0x0
    0x2192cb7: je     2192cfe
    0x2192cb9: xor    esi,esi
    0x2192cbb: mov    rdi,r15
    0x2192cbe: call   1f527f0 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2192cc3: lea    rbx,[rax+0xd0]
    0x2192cca: lea    rbp,[rsp+0x18]
    0x2192ccf: xor    esi,esi
    0x2192cd1: mov    rdi,rbp
    0x2192cd4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2192cd9: mov    rdi,rbx
    0x2192cdc: mov    rsi,rbp
    0x2192cdf: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x2192ce4: test   al,al
    0x2192ce6: je     2192cfe
    0x2192ce8: mov    BYTE PTR [r14+0x58],0x1
    0x2192ced: xor    esi,esi
    0x2192cef: mov    rdi,r15
    0x2192cf2: call   1f527f0 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2192cf7: mov    rax,QWORD PTR [rax]
    0x2192cfa: mov    QWORD PTR [r14+0x34],rax
    0x2192cfe: mov    BYTE PTR [r14+0x59],0x1
    0x2192d03: add    rsp,0x78
    0x2192d07: pop    rbx
    0x2192d08: pop    r12
    0x2192d0a: pop    r13
    0x2192d0c: pop    r14
    0x2192d0e: pop    r15
    0x2192d10: pop    rbp
    0x2192d11: ret
    0x2192d12: mov    rbx,rax
    0x2192d15: test   rbp,rbp
    0x2192d18: je     2192d37
    0x2192d1a: mov    rdi,rbp
    0x2192d1d: call   1e79f60 <operator delete(void*)@plt>
    0x2192d22: mov    rdi,rbx
    0x2192d25: call   1f76d40 <_Unwind_Resume@plt>
    0x2192d2a: mov    rbx,rax
    0x2192d2d: lea    rdi,[rsp+0x18]
    0x2192d32: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x2192d37: mov    rdi,rbx
    0x2192d3a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2192b10);
}

// XP2 pending 0x2192d40
bool SiteEvaluationJob::EvaluatePlot(const GameCore::Map::Plot::Instance * plot, GameCore::AI::PlotEvaluation & eval) const {
    /* XP2 assembly
    0x2192d40: push   rbp
    0x2192d41: push   r15
    0x2192d43: push   r14
    0x2192d45: push   r13
    0x2192d47: push   r12
    0x2192d49: push   rbx
    0x2192d4a: sub    rsp,0x88
    0x2192d51: mov    r12,rdx
    0x2192d54: mov    rbp,rsi
    0x2192d57: mov    rbx,rdi
    0x2192d5a: mov    rdi,r12
    0x2192d5d: call   1eed430 <GameCore::AI::PlotEvaluation::Reset()@plt>
    0x2192d62: mov    rdi,rsp
    0x2192d65: mov    rsi,rbp
    0x2192d68: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2192d6d: mov    rax,QWORD PTR [rsp]
    0x2192d71: mov    QWORD PTR [r12],rax
    0x2192d75: mov    BYTE PTR [r12+0x82],0x1
    0x2192d7e: lea    rdi,[r12+0xa0]
    0x2192d86: mov    QWORD PTR [rsp+0x38],rdi
    0x2192d8b: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2192d90: test   eax,eax
    0x2192d92: je     2193222
    0x2192d98: mov    QWORD PTR [rsp+0x10],rbx
    0x2192d9d: mov    edi,DWORD PTR [rbx+0x28]
    0x2192da0: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2192da5: mov    QWORD PTR [rsp+0x18],rax
    0x2192daa: mov    rdi,rax
    0x2192dad: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2192db2: mov    edi,eax
    0x2192db4: call   1e0fe80 <GameCore::Context::Globals::GetPlayerVisibility(GameCore::PlayerTypes)@plt>
    0x2192db9: mov    r14,rax
    0x2192dbc: test   rbp,rbp
    0x2192dbf: je     2193219
    0x2192dc5: mov    rbx,rsp
    0x2192dc8: mov    rdi,rbx
    0x2192dcb: mov    rsi,rbp
    0x2192dce: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2192dd3: mov    rdi,r14
    0x2192dd6: mov    rsi,rbx
    0x2192dd9: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x2192dde: test   al,al
    0x2192de0: je     2193219
    0x2192de6: mov    rdi,QWORD PTR [rsp+0x10]
    0x2192deb: mov    rsi,rbp
    0x2192dee: call   1ea3fd0 <GameCore::AI::SiteEvaluationJob::CanFoundCity(GameCore::Map::Plot::Instance const*) const@plt>
    0x2192df3: test   al,al
    0x2192df5: je     2193219
    0x2192dfb: mov    esi,0xffffffff
    0x2192e00: mov    rdi,rbp
    0x2192e03: call   1fb8ea8 <GameCore::Map::Plot::Instance::IsCoastalLand(int) const@plt>
    0x2192e08: test   al,al
    0x2192e0a: je     2192e15
    0x2192e0c: mov    BYTE PTR [r12+0x80],0x1
    0x2192e15: mov    rdi,rbp
    0x2192e18: call   1fb9270 <GameCore::Map::Plot::Instance::IsFreshWater() const@plt>
    0x2192e1d: test   al,al
    0x2192e1f: je     2192e2a
    0x2192e21: mov    BYTE PTR [r12+0x81],0x1
    0x2192e2a: mov    QWORD PTR [rsp+0x68],r14
    0x2192e2f: lea    rbx,[r12+0x88]
    0x2192e37: mov    rdi,rbx
    0x2192e3a: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2192e3f: mov    r14,rax
    0x2192e42: mov    QWORD PTR [rsp+0x40],rbx
    0x2192e47: mov    rdi,rbx
    0x2192e4a: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2192e4f: sub    rax,r14
    0x2192e52: test   rax,rax
    0x2192e55: jle    2192e64
    0x2192e57: xor    esi,esi
    0x2192e59: mov    rdi,r14
    0x2192e5c: mov    rdx,rax
    0x2192e5f: call   1f59c70 <memset@plt>
    0x2192e64: mov    rbx,QWORD PTR [rsp+0x38]
    0x2192e69: mov    rdi,rbx
    0x2192e6c: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2192e71: mov    r14,rax
    0x2192e74: mov    rdi,rbx
    0x2192e77: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2192e7c: sub    rax,r14
    0x2192e7f: test   rax,rax
    0x2192e82: jle    2192e91
    0x2192e84: xor    esi,esi
    0x2192e86: mov    rdi,r14
    0x2192e89: mov    rdx,rax
    0x2192e8c: call   1f59c70 <memset@plt>
    0x2192e91: mov    QWORD PTR [rsp+0x20],rbp
    0x2192e96: lea    rbp,[r12+0xb8]
    0x2192e9e: mov    rdi,rbp
    0x2192ea1: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2192ea6: mov    rbx,rax
    0x2192ea9: mov    QWORD PTR [rsp+0x48],rbp
    0x2192eae: mov    rdi,rbp
    0x2192eb1: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2192eb6: sub    rax,rbx
    0x2192eb9: test   rax,rax
    0x2192ebc: jle    2192ecb
    0x2192ebe: xor    esi,esi
    0x2192ec0: mov    rdi,rbx
    0x2192ec3: mov    rdx,rax
    0x2192ec6: call   1f59c70 <memset@plt>
    0x2192ecb: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2192ed0: mov    r13,rax
    0x2192ed3: mov    rdi,QWORD PTR [rsp+0x18]
    0x2192ed8: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2192edd: mov    rdi,rax
    0x2192ee0: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x2192ee5: mov    rbx,rax
    0x2192ee8: mov    rdi,rbx
    0x2192eeb: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x2192ef0: mov    QWORD PTR [rsp],rax
    0x2192ef4: mov    rdi,rbx
    0x2192ef7: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x2192efc: mov    QWORD PTR [rsp+0x28],rax
    0x2192f01: mov    rdi,rsp
    0x2192f04: lea    rsi,[rsp+0x28]
    0x2192f09: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2192f0e: test   al,al
    0x2192f10: mov    r14,QWORD PTR [rsp+0x20]
    0x2192f15: je     2192f7a
    0x2192f17: mov    rbx,rsp
    0x2192f1a: lea    r15,[rsp+0x80]
    0x2192f22: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2192f30: mov    rdi,rbx
    0x2192f33: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2192f38: mov    rdi,rax
    0x2192f3b: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2192f40: mov    rbp,rax
    0x2192f43: mov    rdi,r15
    0x2192f46: mov    rsi,r14
    0x2192f49: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2192f4e: mov    rdi,r13
    0x2192f51: mov    rsi,rbp
    0x2192f54: mov    rdx,r15
    0x2192f57: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x2192f5c: mov    DWORD PTR [r12+0x70],eax
    0x2192f61: mov    rdi,rbx
    0x2192f64: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2192f69: mov    rdi,rbx
    0x2192f6c: lea    rsi,[rsp+0x28]
    0x2192f71: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2192f76: test   al,al
    0x2192f78: jne    2192f30
    0x2192f7a: lea    rax,[r12+0x50]
    0x2192f7f: mov    QWORD PTR [rsp+0x58],rax
    0x2192f84: lea    rax,[r12+0x30]
    0x2192f89: mov    QWORD PTR [rsp+0x70],rax
    0x2192f8e: mov    QWORD PTR [rsp+0x30],r12
    0x2192f93: lea    rax,[r12+0x10]
    0x2192f98: mov    QWORD PTR [rsp+0x60],rax
    0x2192f9d: mov    DWORD PTR [rsp+0xc],0xfffffffb
    0x2192fa5: mov    r12,QWORD PTR [rsp+0x10]
    0x2192faa: mov    rbx,r13
    0x2192fad: nop    DWORD PTR [rax]
    0x2192fb0: mov    r14d,0xfffffffb
    0x2192fb6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2192fc0: lea    rbp,[rsp+0x78]
    0x2192fc5: mov    rdi,rbp
    0x2192fc8: mov    rsi,QWORD PTR [rsp+0x20]
    0x2192fcd: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2192fd2: mov    r8d,0x5
    0x2192fd8: mov    r13,rbx
    0x2192fdb: mov    rdi,rbx
    0x2192fde: mov    rsi,rbp
    0x2192fe1: mov    edx,DWORD PTR [rsp+0xc]
    0x2192fe5: mov    ecx,r14d
    0x2192fe8: call   1f786b0 <GameCore::Map::IInstance::GetPlotFromDeltaWithRangeCheck(GameCore::PlotCoord, int, int, int) const@plt>
    0x2192fed: mov    rbx,rax
    0x2192ff0: test   rbx,rbx
    0x2192ff3: je     21931f0
    0x2192ff9: mov    rbp,rsp
    0x2192ffc: mov    rdi,rbp
    0x2192fff: mov    rsi,rbx
    0x2193002: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2193007: mov    rdi,QWORD PTR [rsp+0x68]
    0x219300c: mov    rsi,rbp
    0x219300f: call   1ee5be0 <GameCore::Map::Player::Visibility::Instance::IsRevealed(GameCore::PlotCoord const&) const@plt>
    0x2193014: test   al,al
    0x2193016: je     21931f0
    0x219301c: mov    r15,rsp
    0x219301f: mov    rdi,r15
    0x2193022: mov    rsi,QWORD PTR [rsp+0x20]
    0x2193027: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219302c: lea    rbp,[rsp+0x28]
    0x2193031: mov    rdi,rbp
    0x2193034: mov    rsi,rbx
    0x2193037: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x219303c: mov    rdi,r13
    0x219303f: mov    rsi,r15
    0x2193042: mov    rdx,rbp
    0x2193045: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x219304a: mov    r15d,eax
    0x219304d: cmp    r15d,0x5
    0x2193051: jg     21931f0
    0x2193057: mov    rdi,rbx
    0x219305a: call   1f21ed0 <GameCore::Map::Plot::Instance::GetTerrainType() const@plt>
    0x219305f: mov    rdi,QWORD PTR [rsp+0x58]
    0x2193064: mov    esi,eax
    0x2193066: call   1ee39a0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::operator[](int)@plt>
    0x219306b: add    DWORD PTR [rax],0x1
    0x219306e: mov    rdi,rbx
    0x2193071: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2193076: cmp    eax,0xffffffff
    0x2193079: je     219308e
    0x219307b: mov    rdi,rbx
    0x219307e: call   1fb9548 <GameCore::Map::Plot::Instance::GetOwner() const@plt>
    0x2193083: cmp    eax,DWORD PTR [r12+0x28]
    0x2193088: jne    21931c3
    0x219308e: test   r15d,r15d
    0x2193091: je     21931f0
    0x2193097: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x219309c: mov    rdi,rax
    0x219309f: call   1f48be0 <GameCore::Game::GlobalParameters::CITY_MIN_RANGE() const@plt>
    0x21930a4: cmp    r15d,eax
    0x21930a7: jg     21931f0
    0x21930ad: mov    rax,QWORD PTR [rip+0x19887b4]        # 3b1b868 <GameCore::NUM_YIELD_TYPES-0xec0a0>
    0x21930b4: cmp    DWORD PTR [rax],0x0
    0x21930b7: jle    2193107
    0x21930b9: xor    ebp,ebp
    0x21930bb: nop    DWORD PTR [rax+rax*1+0x0]
    0x21930c0: mov    rdi,r12
    0x21930c3: mov    rsi,rbx
    0x21930c6: mov    edx,ebp
    0x21930c8: call   1e7f300 <GameCore::AI::SiteEvaluationJob::CalculatePotentialYield(GameCore::Map::Plot::Instance const*, GameCore::YieldTypes) const@plt>
    0x21930cd: mov    r12d,eax
    0x21930d0: mov    rdi,QWORD PTR [rsp+0x70]
    0x21930d5: mov    esi,ebp
    0x21930d7: call   1ebc510 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x21930dc: add    DWORD PTR [rax],r12d
    0x21930df: cmp    r15d,0x1
    0x21930e3: jne    21930f4
    0x21930e5: mov    rdi,QWORD PTR [rsp+0x60]
    0x21930ea: mov    esi,ebp
    0x21930ec: call   1ebc510 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int)@plt>
    0x21930f1: add    DWORD PTR [rax],r12d
    0x21930f4: add    ebp,0x1
    0x21930f7: mov    rax,QWORD PTR [rip+0x198876a]        # 3b1b868 <GameCore::NUM_YIELD_TYPES-0xec0a0>
    0x21930fe: cmp    ebp,DWORD PTR [rax]
    0x2193100: mov    r12,QWORD PTR [rsp+0x10]
    0x2193105: jl     21930c0
    0x2193107: mov    rdi,QWORD PTR [rsp+0x18]
    0x219310c: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2193111: mov    rbp,rax
    0x2193114: mov    rdi,rbx
    0x2193117: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x219311c: mov    rdi,rbp
    0x219311f: mov    esi,eax
    0x2193121: call   1e0f770 <GameCore::Player::Resources::GetVisibleResource(GameCore::ResourceTypes) const@plt>
    0x2193126: mov    ebp,eax
    0x2193128: cmp    ebp,0xffffffff
    0x219312b: je     219319e
    0x219312d: mov    rdi,rbx
    0x2193130: call   1fb90e0 <GameCore::Map::Plot::Instance::GetResourceCount() const@plt>
    0x2193135: mov    r12d,eax
    0x2193138: movsxd rsi,ebp
    0x219313b: mov    rdi,QWORD PTR [rsp+0x38]
    0x2193140: mov    QWORD PTR [rsp+0x50],rsi
    0x2193145: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x219314a: add    DWORD PTR [rax],r12d
    0x219314d: mov    r12,QWORD PTR [rsp+0x10]
    0x2193152: cmp    r15d,0x1
    0x2193156: jne    219319e
    0x2193158: mov    rdi,QWORD PTR [rsp+0x18]
    0x219315d: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x2193162: xor    edx,edx
    0x2193164: mov    ecx,0x1
    0x2193169: mov    rdi,rax
    0x219316c: mov    esi,ebp
    0x219316e: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x2193173: test   eax,eax
    0x2193175: jne    2193183
    0x2193177: mov    rax,QWORD PTR [rsp+0x30]
    0x219317c: add    DWORD PTR [rax+0x84],0x1
    0x2193183: mov    rdi,rbx
    0x2193186: call   1fb90e0 <GameCore::Map::Plot::Instance::GetResourceCount() const@plt>
    0x219318b: mov    ebp,eax
    0x219318d: mov    rdi,QWORD PTR [rsp+0x40]
    0x2193192: mov    rsi,QWORD PTR [rsp+0x50]
    0x2193197: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x219319c: add    DWORD PTR [rax],ebp
    0x219319e: mov    rdi,rbx
    0x21931a1: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x21931a6: cmp    r15d,0x2
    0x21931aa: jg     21931f0
    0x21931ac: cmp    eax,0xffffffff
    0x21931af: je     21931f0
    0x21931b1: movsxd rsi,eax
    0x21931b4: mov    rdi,QWORD PTR [rsp+0x48]
    0x21931b9: call   1e92d40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21931be: add    DWORD PTR [rax],0x1
    0x21931c1: jmp    21931f0
    0x21931c3: mov    rdi,rbx
    0x21931c6: call   1fb8a80 <GameCore::Map::Plot::Instance::IsCity() const@plt>
    0x21931cb: test   al,al
    0x21931cd: je     21931f0
    0x21931cf: mov    rcx,QWORD PTR [rsp+0x30]
    0x21931d4: mov    eax,DWORD PTR [rcx+0x74]
    0x21931d7: cmp    eax,r15d
    0x21931da: cmovle r15d,eax
    0x21931de: mov    DWORD PTR [rcx+0x74],r15d
    0x21931e2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21931f0: add    r14d,0x1
    0x21931f4: cmp    r14d,0x6
    0x21931f8: mov    rbx,r13
    0x21931fb: jne    2192fc0
    0x2193201: mov    eax,DWORD PTR [rsp+0xc]
    0x2193205: add    eax,0x1
    0x2193208: mov    DWORD PTR [rsp+0xc],eax
    0x219320c: cmp    eax,0x6
    0x219320f: jne    2192fb0
    0x2193215: mov    al,0x1
    0x2193217: jmp    2193224
    0x2193219: mov    BYTE PTR [r12+0x82],0x0
    0x2193222: xor    eax,eax
    0x2193224: add    rsp,0x88
    0x219322b: pop    rbx
    0x219322c: pop    r12
    0x219322e: pop    r13
    0x2193230: pop    r14
    0x2193232: pop    r15
    0x2193234: pop    rbp
    0x2193235: ret
    */
    xp2::unimplemented(0x2192d40);
}

// XP2 pending 0x2193240
bool SiteEvaluationJob::CanFoundCity(const GameCore::Map::Plot::Instance * plot) const {
    /* XP2 assembly
    0x2193240: push   r14
    0x2193242: push   rbx
    0x2193243: push   rax
    0x2193244: test   rsi,rsi
    0x2193247: je     2193268
    0x2193249: mov    ebx,DWORD PTR [rdi+0x28]
    0x219324c: mov    r14,rsp
    0x219324f: mov    rdi,r14
    0x2193252: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2193257: mov    edi,ebx
    0x2193259: mov    rsi,r14
    0x219325c: call   1ec0cc0 <GameCore::City::Placement::IsValidFoundLocation(GameCore::PlayerTypes, GameCore::PlotCoord const&)@plt>
    0x2193261: test   eax,eax
    0x2193263: setne  al
    0x2193266: jmp    219326a
    0x2193268: xor    eax,eax
    0x219326a: add    rsp,0x8
    0x219326e: pop    rbx
    0x219326f: pop    r14
    0x2193271: ret
    */
    xp2::unimplemented(0x2193240);
}

// XP2 pending 0x2193280
int SiteEvaluationJob::CalculatePotentialYield(const GameCore::Map::Plot::Instance * plot, GameCore::YieldTypes yield) const {
    /* XP2 assembly
    0x2193280: push   rbp
    0x2193281: push   rbx
    0x2193282: push   rax
    0x2193283: mov    ebp,edx
    0x2193285: mov    rbx,rsi
    0x2193288: mov    edi,DWORD PTR [rdi+0x28]
    0x219328b: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2193290: mov    rdi,rax
    0x2193293: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2193298: mov    ecx,0x1
    0x219329d: mov    rdi,rbx
    0x21932a0: mov    esi,ebp
    0x21932a2: mov    edx,eax
    0x21932a4: add    rsp,0x8
    0x21932a8: pop    rbx
    0x21932a9: pop    rbp
    0x21932aa: jmp    1e71110 <GameCore::Map::Plot::Instance::GetYield(GameCore::YieldTypes, GameCore::PlayerTypes, bool) const@plt>
    */
    xp2::unimplemented(0x2193280);
}

// XP2 pending 0x21932b0
int SiteEvaluationJob::GetBestImprovementFor(GameCore::YieldTypes yield, const GameCore::PlotCoord & coord, GameCore::TerrainTypes terrain, GameCore::FeatureTypes feature, GameCore::ResourceTypes resource) const {
    /* XP2 assembly
    0x21932b0: push   rbp
    0x21932b1: push   r15
    0x21932b3: push   r14
    0x21932b5: push   r13
    0x21932b7: push   r12
    0x21932b9: push   rbx
    0x21932ba: push   rax
    0x21932bb: mov    ebx,r9d
    0x21932be: mov    ebp,ecx
    0x21932c0: mov    r14,rdx
    0x21932c3: mov    r15d,esi
    0x21932c6: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x21932cb: mov    rdi,rax
    0x21932ce: call   1f401c0 <GameCore::Map::Instance::GetImprovementYields() const@plt>
    0x21932d3: mov    r12,rax
    0x21932d6: cmp    ebx,0xffffffff
    0x21932d9: je     2193350
    0x21932db: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x21932e0: mov    rdi,rax
    0x21932e3: mov    esi,ebx
    0x21932e5: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x21932ea: mov    rdi,rax
    0x21932ed: call   1e027b0 <GameCore::Definition::Resource::GetImprovementCollection() const@plt>
    0x21932f2: mov    rbp,rax
    0x21932f5: mov    rdi,rbp
    0x21932f8: call   1e4a870 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::begin() const@plt>
    0x21932fd: mov    rbx,rax
    0x2193300: mov    rdi,rbp
    0x2193303: call   1eb9610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::end() const@plt>
    0x2193308: mov    r13,rax
    0x219330b: xor    ebp,ebp
    0x219330d: cmp    rbx,r13
    0x2193310: je     21933be
    0x2193316: cs nop WORD PTR [rax+rax*1+0x0]
    0x2193320: mov    rdi,QWORD PTR [rbx]
    0x2193323: call   1f2eeb0 <GameCore::Definition::Improvement_ValidResource::GetImprovementReference() const@plt>
    0x2193328: mov    rdi,rax
    0x219332b: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x2193330: mov    rdi,r12
    0x2193333: mov    esi,eax
    0x2193335: mov    edx,r15d
    0x2193338: mov    rcx,r14
    0x219333b: call   1e8daf0 <GameCore::Map::Improvement::Yields::GetYieldFrom(GameCore::ImprovementTypes, GameCore::YieldTypes, GameCore::PlotCoord const&) const@plt>
    0x2193340: cmp    eax,ebp
    0x2193342: cmovge ebp,eax
    0x2193345: add    rbx,0x8
    0x2193349: cmp    r13,rbx
    0x219334c: jne    2193320
    0x219334e: jmp    21933be
    0x2193350: call   1f96d00 <GameCore::Definitions::GetTerrainDefinitions()@plt>
    0x2193355: mov    rdi,rax
    0x2193358: mov    esi,ebp
    0x219335a: call   1e2bcd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>::At(unsigned int) const@plt>
    0x219335f: mov    rdi,rax
    0x2193362: call   1fb6990 <GameCore::Definition::Terrain::GetImprovementCollection() const@plt>
    0x2193367: mov    rbp,rax
    0x219336a: mov    rdi,rbp
    0x219336d: call   1fb8500 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain>::begin() const@plt>
    0x2193372: mov    rbx,rax
    0x2193375: mov    rdi,rbp
    0x2193378: call   1e1ffa0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidTerrain>::end() const@plt>
    0x219337d: mov    r13,rax
    0x2193380: xor    ebp,ebp
    0x2193382: cmp    rbx,r13
    0x2193385: je     21933be
    0x2193387: nop    WORD PTR [rax+rax*1+0x0]
    0x2193390: mov    rdi,QWORD PTR [rbx]
    0x2193393: call   1e64e20 <GameCore::Definition::Improvement_ValidTerrain::GetImprovementReference() const@plt>
    0x2193398: mov    rdi,rax
    0x219339b: call   1f7faa0 <GameCore::Definition::Improvement::GetCollectionIndex() const@plt>
    0x21933a0: mov    rdi,r12
    0x21933a3: mov    esi,eax
    0x21933a5: mov    edx,r15d
    0x21933a8: mov    rcx,r14
    0x21933ab: call   1e8daf0 <GameCore::Map::Improvement::Yields::GetYieldFrom(GameCore::ImprovementTypes, GameCore::YieldTypes, GameCore::PlotCoord const&) const@plt>
    0x21933b0: cmp    eax,ebp
    0x21933b2: cmovge ebp,eax
    0x21933b5: add    rbx,0x8
    0x21933b9: cmp    r13,rbx
    0x21933bc: jne    2193390
    0x21933be: mov    eax,ebp
    0x21933c0: add    rsp,0x8
    0x21933c4: pop    rbx
    0x21933c5: pop    r12
    0x21933c7: pop    r13
    0x21933c9: pop    r14
    0x21933cb: pop    r15
    0x21933cd: pop    rbp
    0x21933ce: ret
    */
    xp2::unimplemented(0x21932b0);
}

// XP2 pending 0x21933d0
void SiteEvaluationJob::Log() const {
    /* XP2 assembly
    0x21933d0: push   rbp
    0x21933d1: push   r15
    0x21933d3: push   r14
    0x21933d5: push   r13
    0x21933d7: push   r12
    0x21933d9: push   rbx
    0x21933da: sub    rsp,0xe8
    0x21933e1: mov    rbp,rdi
    0x21933e4: lea    rdi,[rip+0xc94c1f]        # 2e2800a <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x1ca>
    0x21933eb: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21933f0: mov    ebx,eax
    0x21933f2: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21933f7: mov    rcx,QWORD PTR [rax]
    0x21933fa: mov    rdi,rax
    0x21933fd: mov    esi,ebx
    0x21933ff: call   QWORD PTR [rcx+0x38]
    0x2193402: test   eax,eax
    0x2193404: je     219384e
    0x219340a: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x219340f: mov    rcx,QWORD PTR [rax]
    0x2193412: mov    rdi,rax
    0x2193415: mov    esi,ebx
    0x2193417: call   QWORD PTR [rcx+0x48]
    0x219341a: mov    rbx,rax
    0x219341d: test   rbx,rbx
    0x2193420: je     219384e
    0x2193426: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x219342b: mov    rdi,rax
    0x219342e: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2193433: mov    DWORD PTR [rsp+0x3c],eax
    0x2193437: lea    rdi,[rsp+0xa8]
    0x219343f: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2193444: lea    rdi,[rsp+0xc8]
    0x219344c: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2193451: lea    rdi,[rsp+0x18]
    0x2193456: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x219345b: lea    rdi,[rsp+0x10]
    0x2193460: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2193465: lea    rdi,[rsp+0x8]
    0x219346a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x219346f: mov    rdi,rsp
    0x2193472: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2193477: lea    rdi,[rsp+0x18]
    0x219347c: mov    esi,0x48
    0x2193481: call   1f07db0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Reserve(unsigned long)@plt>
    0x2193486: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x219348b: mov    rdi,rax
    0x219348e: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x2193493: shl    eax,0x2
    0x2193496: lea    rdi,[rsp+0x10]
    0x219349b: mov    rsi,rax
    0x219349e: call   1f07db0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Reserve(unsigned long)@plt>
    0x21934a3: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x21934a8: mov    rdi,rax
    0x21934ab: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x21934b0: shl    eax,0x2
    0x21934b3: lea    rdi,[rsp+0x8]
    0x21934b8: mov    rsi,rax
    0x21934bb: call   1f07db0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Reserve(unsigned long)@plt>
    0x21934c0: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x21934c5: mov    rdi,rax
    0x21934c8: call   1ea1ad0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::GetCount() const@plt>
    0x21934cd: shl    eax,0x2
    0x21934d0: mov    rdi,rsp
    0x21934d3: mov    rsi,rax
    0x21934d6: call   1f07db0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Reserve(unsigned long)@plt>
    0x21934db: mov    QWORD PTR [rsp+0x40],rbx
    0x21934e0: lea    rdi,[rsp+0x28]
    0x21934e5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x21934ea: lea    rbx,[rbp+0x40]
    0x21934ee: mov    rdi,rbx
    0x21934f1: call   1e723b0 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21934f6: mov    r14,rax
    0x21934f9: mov    rdi,rbx
    0x21934fc: call   1f4ef70 <Types::Vector<GameCore::AI::PlotEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2193501: cmp    r14,rax
    0x2193504: je     2193804
    0x219350a: lea    rcx,[rsp+0xa8]
    0x2193512: lea    r13,[rsp+0x18]
    0x2193517: lea    r15,[rip+0xc9c2fa]        # 2e2f818 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x188>
    0x219351e: lea    r12,[rsp+0x28]
    0x2193523: mov    QWORD PTR [rsp+0xa0],rbp
    0x219352b: mov    QWORD PTR [rsp+0x98],rax
    0x2193533: lea    rsi,[r14+0x10]
    0x2193537: mov    rdi,rcx
    0x219353a: call   1e55d10 <AutoVariableString& operator<< <int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions>(AutoVariableString&, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    0x219353f: lea    rsi,[r14+0x30]
    0x2193543: lea    rdi,[rsp+0xc8]
    0x219354b: call   1e55d10 <AutoVariableString& operator<< <int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions>(AutoVariableString&, GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    0x2193550: mov    rdi,r13
    0x2193553: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2193558: lea    rbx,[r14+0x50]
    0x219355c: xor    ebp,ebp
    0x219355e: xchg   ax,ax
    0x2193560: mov    rdi,rbx
    0x2193563: mov    esi,ebp
    0x2193565: call   1f83190 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::operator[](int) const@plt>
    0x219356a: mov    edx,DWORD PTR [rax]
    0x219356c: xor    eax,eax
    0x219356e: mov    rdi,r12
    0x2193571: mov    rsi,r15
    0x2193574: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2193579: mov    rdi,r13
    0x219357c: mov    rsi,r12
    0x219357f: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2193584: add    ebp,0x1
    0x2193587: cmp    ebp,0x12
    0x219358a: jb     2193560
    0x219358c: lea    rdi,[rsp+0x10]
    0x2193591: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2193596: lea    rdi,[rsp+0x8]
    0x219359b: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21935a0: lea    rbp,[r14+0x88]
    0x21935a7: lea    rax,[r14+0xa0]
    0x21935ae: mov    QWORD PTR [rsp+0x20],rax
    0x21935b3: xor    ebx,ebx
    0x21935b5: jmp    21935c4
    0x21935b7: nop    WORD PTR [rax+rax*1+0x0]
    0x21935c0: add    rbx,0x1
    0x21935c4: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x21935c9: mov    rdi,rax
    0x21935cc: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x21935d1: mov    eax,eax
    0x21935d3: cmp    rbx,rax
    0x21935d6: jae    219362a
    0x21935d8: mov    rdi,rbp
    0x21935db: mov    rsi,rbx
    0x21935de: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21935e3: mov    edx,DWORD PTR [rax]
    0x21935e5: xor    eax,eax
    0x21935e7: mov    rdi,r12
    0x21935ea: mov    rsi,r15
    0x21935ed: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21935f2: lea    rdi,[rsp+0x10]
    0x21935f7: mov    rsi,r12
    0x21935fa: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21935ff: mov    rdi,QWORD PTR [rsp+0x20]
    0x2193604: mov    rsi,rbx
    0x2193607: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x219360c: mov    edx,DWORD PTR [rax]
    0x219360e: xor    eax,eax
    0x2193610: mov    rdi,r12
    0x2193613: mov    rsi,r15
    0x2193616: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x219361b: lea    rdi,[rsp+0x8]
    0x2193620: mov    rsi,r12
    0x2193623: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2193628: jmp    21935c0
    0x219362a: mov    rdi,rsp
    0x219362d: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2193632: lea    rbp,[r14+0xb8]
    0x2193639: xor    ebx,ebx
    0x219363b: jmp    2193641
    0x219363d: add    rbx,0x1
    0x2193641: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2193646: mov    rdi,rax
    0x2193649: call   1ea1ad0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::GetCount() const@plt>
    0x219364e: mov    eax,eax
    0x2193650: cmp    rbx,rax
    0x2193653: jae    219367c
    0x2193655: mov    rdi,rbp
    0x2193658: mov    rsi,rbx
    0x219365b: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2193660: mov    edx,DWORD PTR [rax]
    0x2193662: xor    eax,eax
    0x2193664: mov    rdi,r12
    0x2193667: mov    rsi,r15
    0x219366a: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x219366f: mov    rdi,rsp
    0x2193672: mov    rsi,r12
    0x2193675: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x219367a: jmp    219363d
    0x219367c: mov    rax,QWORD PTR [rsp+0x40]
    0x2193681: mov    rax,QWORD PTR [rax]
    0x2193684: mov    rax,QWORD PTR [rax+0x10]
    0x2193688: mov    QWORD PTR [rsp+0x20],rax
    0x219368d: mov    rax,QWORD PTR [rsp+0xa0]
    0x2193695: mov    ecx,DWORD PTR [rax+0x28]
    0x2193698: mov    DWORD PTR [rsp+0x38],ecx
    0x219369c: mov    eax,DWORD PTR [rax+0x30]
    0x219369f: mov    DWORD PTR [rsp+0x34],eax
    0x21936a3: mov    eax,DWORD PTR [r14]
    0x21936a6: mov    DWORD PTR [rsp+0x30],eax
    0x21936aa: mov    eax,DWORD PTR [r14+0x4]
    0x21936ae: mov    QWORD PTR [rsp+0x90],rax
    0x21936b6: lea    rdi,[rsp+0xa8]
    0x21936be: call   1f1d630 <eastl::basic_string<char, eastl::allocator>::c_str() const@plt>
    0x21936c3: mov    QWORD PTR [rsp+0x88],rax
    0x21936cb: lea    rdi,[rsp+0xc8]
    0x21936d3: call   1f1d630 <eastl::basic_string<char, eastl::allocator>::c_str() const@plt>
    0x21936d8: mov    QWORD PTR [rsp+0x80],rax
    0x21936e0: mov    rdi,r13
    0x21936e3: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x21936e8: mov    QWORD PTR [rsp+0x78],rax
    0x21936ed: mov    eax,DWORD PTR [r14+0x70]
    0x21936f1: mov    QWORD PTR [rsp+0x70],rax
    0x21936f6: cmp    BYTE PTR [r14+0x80],0x0
    0x21936fe: lea    rbp,[rip+0xc9c159]        # 2e2f85e <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x1ce>
    0x2193705: mov    rdx,rbp
    0x2193708: lea    rax,[rip+0xc9c154]        # 2e2f863 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x1d3>
    0x219370f: cmove  rdx,rax
    0x2193713: mov    QWORD PTR [rsp+0x68],rdx
    0x2193718: cmp    BYTE PTR [r14+0x81],0x0
    0x2193720: mov    rbx,rbp
    0x2193723: cmove  rbx,rax
    0x2193727: cmp    BYTE PTR [r14+0x82],0x0
    0x219372f: mov    edx,DWORD PTR [r14+0x74]
    0x2193733: mov    QWORD PTR [rsp+0x60],rdx
    0x2193738: cmove  rbp,rax
    0x219373c: mov    eax,DWORD PTR [r14+0x84]
    0x2193743: mov    QWORD PTR [rsp+0x58],rax
    0x2193748: lea    rdi,[rsp+0x10]
    0x219374d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2193752: mov    QWORD PTR [rsp+0x50],rax
    0x2193757: lea    rdi,[rsp+0x8]
    0x219375c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2193761: mov    QWORD PTR [rsp+0x48],rax
    0x2193766: mov    rdi,rsp
    0x2193769: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x219376e: mov    r10,rax
    0x2193771: sub    rsp,0x8
    0x2193775: mov    eax,0x0
    0x219377a: mov    rdi,QWORD PTR [rsp+0x48]
    0x219377f: lea    rsi,[rip+0xc9c096]        # 2e2f81c <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x18c>
    0x2193786: mov    edx,DWORD PTR [rsp+0x44]
    0x219378a: mov    ecx,DWORD PTR [rsp+0x40]
    0x219378e: mov    r8d,DWORD PTR [rsp+0x3c]
    0x2193793: mov    r9d,DWORD PTR [rsp+0x38]
    0x2193798: push   r10
    0x219379a: push   QWORD PTR [rsp+0x58]
    0x219379e: push   QWORD PTR [rsp+0x68]
    0x21937a2: push   QWORD PTR [rsp+0x78]
    0x21937a6: push   rbp
    0x21937a7: push   rbx
    0x21937a8: push   QWORD PTR [rsp+0xa0]
    0x21937af: push   QWORD PTR [rsp+0xa0]
    0x21937b6: push   QWORD PTR [rsp+0xb8]
    0x21937bd: push   QWORD PTR [rsp+0xc8]
    0x21937c4: push   QWORD PTR [rsp+0xd8]
    0x21937cb: push   QWORD PTR [rsp+0xe8]
    0x21937d2: push   QWORD PTR [rsp+0xf8]
    0x21937d9: call   QWORD PTR [rsp+0x90]
    0x21937e0: add    rsp,0x70
    0x21937e4: add    r14,0xd8
    0x21937eb: mov    rax,QWORD PTR [rsp+0x98]
    0x21937f3: cmp    r14,rax
    0x21937f6: lea    rcx,[rsp+0xa8]
    0x21937fe: jne    2193533
    0x2193804: lea    rdi,[rsp+0x28]
    0x2193809: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x219380e: mov    rdi,rsp
    0x2193811: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2193816: lea    rdi,[rsp+0x8]
    0x219381b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2193820: lea    rdi,[rsp+0x10]
    0x2193825: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x219382a: lea    rdi,[rsp+0x18]
    0x219382f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2193834: lea    rdi,[rsp+0xc8]
    0x219383c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2193841: lea    rdi,[rsp+0xa8]
    0x2193849: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x219384e: add    rsp,0xe8
    0x2193855: pop    rbx
    0x2193856: pop    r12
    0x2193858: pop    r13
    0x219385a: pop    r14
    0x219385c: pop    r15
    0x219385e: pop    rbp
    0x219385f: ret
    0x2193860: mov    rbx,rax
    0x2193863: jmp    2193896
    0x2193865: mov    rbx,rax
    0x2193868: jmp    219389e
    0x219386a: mov    rbx,rax
    0x219386d: jmp    21938a8
    0x219386f: mov    rbx,rax
    0x2193872: jmp    21938b2
    0x2193874: mov    rbx,rax
    0x2193877: jmp    21938bc
    0x2193879: mov    rbx,rax
    0x219387c: jmp    21938c9
    0x219387e: mov    rbx,rax
    0x2193881: jmp    2193896
    0x2193883: jmp    2193889
    0x2193885: jmp    2193889
    0x2193887: jmp    2193889
    0x2193889: mov    rbx,rax
    0x219388c: lea    rdi,[rsp+0x28]
    0x2193891: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2193896: mov    rdi,rsp
    0x2193899: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x219389e: lea    rdi,[rsp+0x8]
    0x21938a3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21938a8: lea    rdi,[rsp+0x10]
    0x21938ad: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21938b2: lea    rdi,[rsp+0x18]
    0x21938b7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21938bc: lea    rdi,[rsp+0xc8]
    0x21938c4: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21938c9: lea    rdi,[rsp+0xa8]
    0x21938d1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21938d6: mov    rdi,rbx
    0x21938d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21933d0);
}

} // namespace xp2::GameCore::AI
