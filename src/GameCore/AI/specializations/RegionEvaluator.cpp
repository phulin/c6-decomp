// XP2 GameCore::AI::RegionEvaluator
// Original specialization sites, retained for comparison with the shared template.

// GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>::Execute(unsigned int)
// src/c6/npc.cpp
// // Linux XP2 RVA 0x283c780
// void CampRegion::Execute(const BarbarianManager& manager) {
//     has_location = false;
//     std::ranges::fill(sites, CampSite{});
//     if (id != -1) {
//         std::size_t filled = 0;
//         Int scratch = 0;
//         for (Int i = 0; i < static_cast<Int>(manager.plots.size()); ++i) {
//             if (manager.plots[i].region != id) continue;
//             if (filled == sites.size()) break;
//             has_location |= manager.EvaluateRegionPlot(*manager.player->world.map.GetPlot(i),
//                                                        sites[filled++], scratch);
//         }
//     }
//     std::stable_sort(sites.begin(), sites.end());
//     complete = true;
// }

#include "GameCore/AI/specializations/RegionEvaluator.hpp"

namespace GameCore::AI {

// XP2 pending 0x21279e0
void RegionEvaluator<xp2::Type<"GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation">>::Reset() {
    /* XP2 assembly
    0x21279e0: mov    BYTE PTR [rdi+0x159],0x0
    0x21279e7: ret
    */
    xp2::unimplemented(0x21279e0);
}

// XP2 pending 0x2127af0
void RegionEvaluator<xp2::Type<"GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation">>::Initialize(GameCore::PlayerTypes player, GameCore::IDType region, xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::EvalFcn"> evaluator, xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::InitFcn"> initializor) {
    /* XP2 assembly
    0x2127af0: push   rbp
    0x2127af1: push   r14
    0x2127af3: push   rbx
    0x2127af4: mov    rbx,rdi
    0x2127af7: mov    DWORD PTR [rbx+0x28],esi
    0x2127afa: mov    r14,r8
    0x2127afd: mov    ebp,edx
    0x2127aff: mov    DWORD PTR [rbx+0x2c],ebp
    0x2127b02: lea    rdi,[rbx+0x50]
    0x2127b06: mov    rsi,rcx
    0x2127b09: call   1e68690 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>::operator=(std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)> const&)@plt>
    0x2127b0e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2127b13: mov    rcx,QWORD PTR [rax]
    0x2127b16: mov    rdi,rax
    0x2127b19: call   QWORD PTR [rcx+0x110]
    0x2127b1f: mov    rdi,rax
    0x2127b22: mov    esi,ebp
    0x2127b24: call   1f8a410 <GameCore::Map::Region::Container::Get(int) const@plt>
    0x2127b29: test   rax,rax
    0x2127b2c: je     2127b5f
    0x2127b2e: lea    rbp,[rbx+0x30]
    0x2127b32: mov    rdi,rax
    0x2127b35: call   1f6a2d0 <GameCore::Map::Region::Instance::GetPlotCount() const@plt>
    0x2127b3a: movsxd rsi,eax
    0x2127b3d: mov    rdi,rbp
    0x2127b40: call   1e803b0 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2127b45: cmp    QWORD PTR [r14+0x20],0x0
    0x2127b4a: je     2127b5f
    0x2127b4c: mov    rdi,rbx
    0x2127b4f: call   1efbfb0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::Scratchpad()@plt>
    0x2127b54: mov    rdi,r14
    0x2127b57: mov    rsi,rax
    0x2127b5a: call   1ef9200 <std::__1::function<void (GameCore::AI::PlotEvaluation&)>::operator()(GameCore::AI::PlotEvaluation&) const@plt>
    0x2127b5f: mov    WORD PTR [rbx+0x158],0x0
    0x2127b68: pop    rbx
    0x2127b69: pop    r14
    0x2127b6b: pop    rbp
    0x2127b6c: ret
    */
    xp2::unimplemented(0x2127af0);
}

// XP2 pending 0x2127ce0
GameCore::IDType RegionEvaluator<xp2::Type<"GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation">>::GetRegion() const {
    /* XP2 assembly
    0x2127ce0: mov    eax,DWORD PTR [rdi+0x2c]
    0x2127ce3: ret
    */
    xp2::unimplemented(0x2127ce0);
}

// XP2 pending 0x2127cf0
xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::const_iterator"> RegionEvaluator<xp2::Type<"GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation">>::begin() const {
    /* XP2 assembly
    0x2127cf0: add    rdi,0x30
    0x2127cf4: jmp    1ecb760 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    */
    xp2::unimplemented(0x2127cf0);
}

// XP2 pending 0x2127d00
xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::const_iterator"> RegionEvaluator<xp2::Type<"GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation">>::end() const {
    /* XP2 assembly
    0x2127d00: add    rdi,0x30
    0x2127d04: jmp    1e32570 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    */
    xp2::unimplemented(0x2127d00);
}

// XP2 pending 0x2127ee0
bool RegionEvaluator<xp2::Type<"GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation">>::IsReady() const {
    /* XP2 assembly
    0x2127ee0: mov    al,BYTE PTR [rdi+0x159]
    0x2127ee6: ret
    */
    xp2::unimplemented(0x2127ee0);
}

// XP2 pending 0x2127ef0
bool RegionEvaluator<xp2::Type<"GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation">>::HasLocation() const {
    /* XP2 assembly
    0x2127ef0: mov    al,BYTE PTR [rdi+0x158]
    0x2127ef6: ret
    */
    xp2::unimplemented(0x2127ef0);
}

// XP2 pending 0x2128950
void RegionEvaluator<xp2::Type<"GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation">>::InitializeFromLoad(xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::EvalFcn"> evaluator) {
    /* XP2 assembly
    0x2128950: add    rdi,0x50
    0x2128954: jmp    1e68690 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>::operator=(std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)> const&)@plt>
    */
    xp2::unimplemented(0x2128950);
}

// XP2 pending 0x212bc90
void RegionEvaluator<xp2::Type<"GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation">>::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x212bc90: push   r14
    0x212bc92: push   rbx
    0x212bc93: push   rax
    0x212bc94: mov    rbx,rsi
    0x212bc97: mov    r14,rdi
    0x212bc9a: lea    rsi,[rsp+0x4]
    0x212bc9f: mov    rdi,rbx
    0x212bca2: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x212bca7: lea    rsi,[r14+0x28]
    0x212bcab: mov    rdi,rbx
    0x212bcae: call   1faa940 <Serialization::operator>>(Serialization::IStream&, GameCore::PlayerTypes&)@plt>
    0x212bcb3: lea    rsi,[r14+0x2c]
    0x212bcb7: mov    rdi,rbx
    0x212bcba: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x212bcbf: lea    rsi,[r14+0x30]
    0x212bcc3: mov    rdi,rbx
    0x212bcc6: call   1e527b0 <Serialization::IStream& Serialization::operator>><GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >(Serialization::IStream&, Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x212bccb: mov    rsi,r14
    0x212bcce: sub    rsi,0xffffffffffffff80
    0x212bcd2: mov    rdi,rbx
    0x212bcd5: call   1fac150 <Serialization::operator>>(Serialization::IStream&, GameCore::AI::PlotEvaluation&)@plt>
    0x212bcda: lea    rsi,[r14+0x158]
    0x212bce1: mov    rdi,rbx
    0x212bce4: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x212bce9: add    rsp,0x8
    0x212bced: pop    rbx
    0x212bcee: pop    r14
    0x212bcf0: ret
    */
    xp2::unimplemented(0x212bc90);
}

// XP2 pending 0x212c1f0
void RegionEvaluator<xp2::Type<"GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation">>::Write(Serialization::OStream & stream) const {
    /* XP2 assembly
    0x212c1f0: push   r14
    0x212c1f2: push   rbx
    0x212c1f3: push   rax
    0x212c1f4: mov    rbx,rsi
    0x212c1f7: mov    r14,rdi
    0x212c1fa: mov    DWORD PTR [rsp+0x4],0x1
    0x212c202: lea    rsi,[rsp+0x4]
    0x212c207: mov    rdi,rbx
    0x212c20a: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x212c20f: lea    rsi,[r14+0x28]
    0x212c213: mov    rdi,rbx
    0x212c216: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x212c21b: lea    rsi,[r14+0x2c]
    0x212c21f: mov    rdi,rbx
    0x212c222: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x212c227: lea    rsi,[r14+0x30]
    0x212c22b: mov    rdi,rbx
    0x212c22e: call   1f83650 <Serialization::OStream& Serialization::operator<< <GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >(Serialization::OStream&, Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x212c233: mov    rsi,r14
    0x212c236: sub    rsi,0xffffffffffffff80
    0x212c23a: mov    rdi,rbx
    0x212c23d: call   1f897c0 <Serialization::operator<<(Serialization::OStream&, GameCore::AI::PlotEvaluation const&)@plt>
    0x212c242: lea    rsi,[r14+0x158]
    0x212c249: mov    rdi,rbx
    0x212c24c: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x212c251: add    rsp,0x8
    0x212c255: pop    rbx
    0x212c256: pop    r14
    0x212c258: ret
    */
    xp2::unimplemented(0x212c1f0);
}

// XP2 pending 0x212c4f0
xp2::Type<"AutoVariableString"> RegionEvaluator<xp2::Type<"GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation">>::toString() const {
    /* XP2 assembly
    0x212c4f0: push   rbp
    0x212c4f1: push   r15
    0x212c4f3: push   r14
    0x212c4f5: push   r13
    0x212c4f7: push   r12
    0x212c4f9: push   rbx
    0x212c4fa: push   rax
    0x212c4fb: mov    rbx,rsi
    0x212c4fe: mov    r14,rdi
    0x212c501: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x212c506: mov    esi,0x40
    0x212c50b: mov    rdi,r14
    0x212c50e: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x212c513: mov    r12d,DWORD PTR [rbx+0x28]
    0x212c517: mov    r13d,DWORD PTR [rbx+0x2c]
    0x212c51b: lea    r15,[rbx+0x30]
    0x212c51f: mov    rdi,r15
    0x212c522: call   1e1c720 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x212c527: mov    ebp,eax
    0x212c529: cmp    BYTE PTR [rbx+0x158],0x0
    0x212c530: lea    rax,[rip+0xe70291]        # 2f9c7c8 <typeinfo name for GameCore::Map::Feature::Volcano::StoreVolcanoData()::$_0+0x478>
    0x212c537: lea    r9,[rip+0xcfbd09]        # 2e28247 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x407>
    0x212c53e: cmove  r9,rax
    0x212c542: lea    rsi,[rip+0xcfbcc8]        # 2e28211 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x3d1>
    0x212c549: xor    eax,eax
    0x212c54b: mov    rdi,r14
    0x212c54e: mov    edx,r12d
    0x212c551: mov    ecx,r13d
    0x212c554: mov    r8d,ebp
    0x212c557: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x212c55c: mov    rdi,r14
    0x212c55f: mov    rsi,r15
    0x212c562: call   1e200c0 <AutoVariableString& operator<< <GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x212c567: lea    rsi,[rip+0xcfbcdd]        # 2e2824b <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x40b>
    0x212c56e: mov    rdi,r14
    0x212c571: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x212c576: sub    rbx,0xffffffffffffff80
    0x212c57a: mov    rdi,r14
    0x212c57d: mov    rsi,rbx
    0x212c580: call   1f94d90 <operator<<(AutoVariableString&, GameCore::AI::PlotEvaluation const&)@plt>
    0x212c585: mov    rax,r14
    0x212c588: add    rsp,0x8
    0x212c58c: pop    rbx
    0x212c58d: pop    r12
    0x212c58f: pop    r13
    0x212c591: pop    r14
    0x212c593: pop    r15
    0x212c595: pop    rbp
    0x212c596: ret
    0x212c597: mov    rbx,rax
    0x212c59a: mov    rdi,r14
    0x212c59d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x212c5a2: mov    rdi,rbx
    0x212c5a5: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x212c4f0);
}

// XP2 pending 0x212c8d0
RegionEvaluator<xp2::Type<"GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation">>::RegionEvaluator(RegionEvaluator<xp2::Type<"GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation">> &&) {
    /* XP2 assembly
    0x212c8d0: push   r15
    0x212c8d2: push   r14
    0x212c8d4: push   r12
    0x212c8d6: push   rbx
    0x212c8d7: push   rax
    0x212c8d8: mov    rbx,rsi
    0x212c8db: mov    r14,rdi
    0x212c8de: call   1ea7950 <Platform::Job::Job(Platform::Job const&)@plt>
    0x212c8e3: mov    rax,QWORD PTR [rip+0x19f3cbe]        # 3b205a8 <vtable for GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>+0x103c50>
    0x212c8ea: add    rax,0x10
    0x212c8ee: mov    QWORD PTR [r14],rax
    0x212c8f1: mov    rax,QWORD PTR [rbx+0x28]
    0x212c8f5: mov    QWORD PTR [r14+0x28],rax
    0x212c8f9: lea    r15,[r14+0x30]
    0x212c8fd: lea    rsi,[rbx+0x30]
    0x212c901: mov    rdi,r15
    0x212c904: call   1ef2e10 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x212c909: lea    r12,[r14+0x50]
    0x212c90d: lea    rsi,[rbx+0x50]
    0x212c911: mov    rdi,r12
    0x212c914: call   1f9ad80 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>::function(std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>&&)@plt>
    0x212c919: mov    rdi,r14
    0x212c91c: sub    rdi,0xffffffffffffff80
    0x212c920: mov    rsi,rbx
    0x212c923: sub    rsi,0xffffffffffffff80
    0x212c927: call   1facf30 <GameCore::AI::PlotEvaluation::PlotEvaluation(GameCore::AI::PlotEvaluation&&)@plt>
    0x212c92c: movzx  eax,WORD PTR [rbx+0x158]
    0x212c933: mov    WORD PTR [r14+0x158],ax
    0x212c93b: add    rsp,0x8
    0x212c93f: pop    rbx
    0x212c940: pop    r12
    0x212c942: pop    r14
    0x212c944: pop    r15
    0x212c946: ret
    0x212c947: mov    rbx,rax
    0x212c94a: mov    rdi,r12
    0x212c94d: call   1e75490 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>::~function()@plt>
    0x212c952: mov    rdi,r15
    0x212c955: call   1e91240 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212c95a: jmp    212c95f
    0x212c95c: mov    rbx,rax
    0x212c95f: mov    rdi,r14
    0x212c962: call   1e147b0 <Platform::Job::~Job()@plt>
    0x212c967: mov    rdi,rbx
    0x212c96a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x212c8d0);
}

// XP2 pending 0x212cbf0
// XP2 pending 0x212cc30
RegionEvaluator<xp2::Type<"GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation">>::~RegionEvaluator() {
    /* XP2 assembly
    0x212cbf0: push   rbx
    0x212cbf1: mov    rbx,rdi
    0x212cbf4: mov    rax,QWORD PTR [rip+0x19f39ad]        # 3b205a8 <vtable for GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>+0x103c50>
    0x212cbfb: add    rax,0x10
    0x212cbff: mov    QWORD PTR [rbx],rax
    0x212cc02: sub    rdi,0xffffffffffffff80
    0x212cc06: call   1ecf480 <GameCore::AI::PlotEvaluation::~PlotEvaluation()@plt>
    0x212cc0b: lea    rdi,[rbx+0x50]
    0x212cc0f: call   1e75490 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>::~function()@plt>
    0x212cc14: lea    rdi,[rbx+0x30]
    0x212cc18: call   1e91240 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212cc1d: mov    rdi,rbx
    0x212cc20: pop    rbx
    0x212cc21: jmp    1e147b0 <Platform::Job::~Job()@plt>
    */
    /* XP2 assembly
    0x212cc30: push   rbx
    0x212cc31: mov    rbx,rdi
    0x212cc34: call   1e85df0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::~RegionEvaluator()@plt>
    0x212cc39: mov    rdi,rbx
    0x212cc3c: pop    rbx
    0x212cc3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x212cbf0);
}

// XP2 pending 0x212cc50
void RegionEvaluator<xp2::Type<"GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation">>::Execute(const uint32_t nThreadID) {
    /* XP2 assembly
    0x212cc50: push   rbp
    0x212cc51: push   r15
    0x212cc53: push   r14
    0x212cc55: push   r13
    0x212cc57: push   r12
    0x212cc59: push   rbx
    0x212cc5a: sub    rsp,0x28
    0x212cc5e: mov    r15,rdi
    0x212cc61: mov    BYTE PTR [r15+0x158],0x0
    0x212cc69: lea    rbp,[r15+0x30]
    0x212cc6d: mov    rdi,rbp
    0x212cc70: call   1ecdb50 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x212cc75: mov    rbx,rax
    0x212cc78: mov    QWORD PTR [rsp+0x8],rbp
    0x212cc7d: mov    rdi,rbp
    0x212cc80: call   1e79590 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x212cc85: mov    rbp,rax
    0x212cc88: lea    rdi,[rsp+0x18]
    0x212cc8d: call   1ea48d0 <GameCore::AI::CitySettleSiteEvaluation::CitySettleSiteEvaluation()@plt>
    0x212cc92: sub    rbp,rbx
    0x212cc95: test   rbp,rbp
    0x212cc98: jle    212ccd9
    0x212cc9a: movabs rcx,0xaaaaaaaaaaaaaaab
    0x212cca4: mov    rax,rbp
    0x212cca7: mul    rcx
    0x212ccaa: mov    rbp,rdx
    0x212ccad: shr    rbp,0x3
    0x212ccb1: add    rbp,0x1
    0x212ccb5: lea    r12,[rsp+0x18]
    0x212ccba: nop    WORD PTR [rax+rax*1+0x0]
    0x212ccc0: mov    rdi,rbx
    0x212ccc3: mov    rsi,r12
    0x212ccc6: call   1e66030 <GameCore::AI::CitySettleSiteEvaluation::operator=(GameCore::AI::CitySettleSiteEvaluation const&)@plt>
    0x212cccb: add    rbx,0xc
    0x212cccf: add    rbp,0xffffffffffffffff
    0x212ccd3: cmp    rbp,0x1
    0x212ccd7: jg     212ccc0
    0x212ccd9: cmp    DWORD PTR [r15+0x2c],0xffffffff
    0x212ccde: je     212cdb3
    0x212cce4: cmp    QWORD PTR [r15+0x70],0x0
    0x212cce9: je     212cdb3
    0x212ccef: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x212ccf4: mov    r13,rax
    0x212ccf7: mov    rdi,r13
    0x212ccfa: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x212ccff: test   eax,eax
    0x212cd01: jle    212cdb3
    0x212cd07: lea    rax,[r15+0x50]
    0x212cd0b: mov    QWORD PTR [rsp+0x10],rax
    0x212cd10: xor    r14d,r14d
    0x212cd13: xor    ebp,ebp
    0x212cd15: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x212cd20: mov    rax,QWORD PTR [r13+0x0]
    0x212cd24: mov    rdi,r13
    0x212cd27: mov    esi,ebp
    0x212cd29: call   QWORD PTR [rax+0x58]
    0x212cd2c: mov    rbx,rax
    0x212cd2f: test   rbx,rbx
    0x212cd32: je     212cda0
    0x212cd34: mov    rdi,rbx
    0x212cd37: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x212cd3c: test   rax,rax
    0x212cd3f: je     212cda0
    0x212cd41: mov    rdi,rbx
    0x212cd44: call   1f20b50 <GameCore::Map::Plot::Instance::GetRegion() const@plt>
    0x212cd49: mov    rdi,rax
    0x212cd4c: call   1f82030 <GameCore::Map::Region::Instance::GetID() const@plt>
    0x212cd51: cmp    eax,DWORD PTR [r15+0x2c]
    0x212cd55: jne    212cda0
    0x212cd57: mov    rdi,QWORD PTR [rsp+0x8]
    0x212cd5c: call   1e1c720 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x212cd61: cmp    r14d,eax
    0x212cd64: jae    212cdb3
    0x212cd66: mov    esi,r14d
    0x212cd69: add    r14d,0x1
    0x212cd6d: mov    rdi,QWORD PTR [rsp+0x8]
    0x212cd72: call   1f01f80 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x212cd77: mov    r12,rax
    0x212cd7a: mov    rdi,r15
    0x212cd7d: call   1efbfb0 <GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>::Scratchpad()@plt>
    0x212cd82: mov    rdi,QWORD PTR [rsp+0x10]
    0x212cd87: mov    rsi,rbx
    0x212cd8a: mov    rdx,r12
    0x212cd8d: mov    rcx,rax
    0x212cd90: call   1f513a0 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>::operator()(GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&) const@plt>
    0x212cd95: or     BYTE PTR [r15+0x158],al
    0x212cd9c: nop    DWORD PTR [rax+0x0]
    0x212cda0: add    ebp,0x1
    0x212cda3: mov    rdi,r13
    0x212cda6: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x212cdab: cmp    ebp,eax
    0x212cdad: jl     212cd20
    0x212cdb3: mov    rbx,QWORD PTR [rsp+0x8]
    0x212cdb8: mov    rdi,rbx
    0x212cdbb: call   1ecdb50 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x212cdc0: mov    r12,rax
    0x212cdc3: mov    rdi,rbx
    0x212cdc6: call   1e79590 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x212cdcb: mov    r14,rax
    0x212cdce: sub    rax,r12
    0x212cdd1: mov    rcx,rax
    0x212cdd4: sar    rcx,0x2
    0x212cdd8: movabs rbp,0xaaaaaaaaaaaaaaab
    0x212cde2: imul   rbp,rcx
    0x212cde6: test   rax,rax
    0x212cde9: jle    212cdfb
    0x212cdeb: mov    rdi,rbp
    0x212cdee: call   1f96780 <std::__1::pair<GameCore::AI::CitySettleSiteEvaluation*, long> std::__1::get_temporary_buffer<GameCore::AI::CitySettleSiteEvaluation>(long)@plt>
    0x212cdf3: mov    rbx,rax
    0x212cdf6: mov    r9,rdx
    0x212cdf9: jmp    212ce00
    0x212cdfb: xor    ebx,ebx
    0x212cdfd: xor    r9d,r9d
    0x212ce00: mov    rdx,rsp
    0x212ce03: mov    rdi,r12
    0x212ce06: mov    rsi,r14
    0x212ce09: mov    rcx,rbp
    0x212ce0c: mov    r8,rbx
    0x212ce0f: call   1fa52a0 <void std::__1::__stable_sort<std::__1::__less<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::CitySettleSiteEvaluation>&, GameCore::AI::CitySettleSiteEvaluation*>(GameCore::AI::CitySettleSiteEvaluation*, GameCore::AI::CitySettleSiteEvaluation*, std::__1::__less<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::CitySettleSiteEvaluation>&, std::__1::iterator_traits<GameCore::AI::CitySettleSiteEvaluation*>::difference_type, std::__1::iterator_traits<GameCore::AI::CitySettleSiteEvaluation*>::value_type*, long)@plt>
    0x212ce14: test   rbx,rbx
    0x212ce17: je     212ce21
    0x212ce19: mov    rdi,rbx
    0x212ce1c: call   1e79f60 <operator delete(void*)@plt>
    0x212ce21: mov    BYTE PTR [r15+0x159],0x1
    0x212ce29: add    rsp,0x28
    0x212ce2d: pop    rbx
    0x212ce2e: pop    r12
    0x212ce30: pop    r13
    0x212ce32: pop    r14
    0x212ce34: pop    r15
    0x212ce36: pop    rbp
    0x212ce37: ret
    0x212ce38: mov    rbp,rax
    0x212ce3b: test   rbx,rbx
    0x212ce3e: je     212ce48
    0x212ce40: mov    rdi,rbx
    0x212ce43: call   1e79f60 <operator delete(void*)@plt>
    0x212ce48: mov    rdi,rbp
    0x212ce4b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x212cc50);
}

// XP2 pending 0x212d0a0
GameCore::AI::PlotEvaluation & RegionEvaluator<xp2::Type<"GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation">>::Scratchpad() {
    /* XP2 assembly
    0x212d0a0: sub    rdi,0xffffffffffffff80
    0x212d0a4: mov    rax,rdi
    0x212d0a7: ret
    */
    xp2::unimplemented(0x212d0a0);
}

// XP2 pending 0x2131b70
RegionEvaluator<xp2::Type<"GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation">>::RegionEvaluator() {
    /* XP2 assembly
    0x2131b70: push   r15
    0x2131b72: push   r14
    0x2131b74: push   rbx
    0x2131b75: mov    rbx,rdi
    0x2131b78: call   1f4b010 <Platform::Job::Job()@plt>
    0x2131b7d: mov    rax,QWORD PTR [rip+0x19eea24]        # 3b205a8 <vtable for GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>+0x103c50>
    0x2131b84: add    rax,0x10
    0x2131b88: mov    QWORD PTR [rbx],rax
    0x2131b8b: mov    QWORD PTR [rbx+0x28],0xffffffffffffffff
    0x2131b93: lea    r14,[rbx+0x30]
    0x2131b97: mov    rdi,r14
    0x2131b9a: call   1f87600 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2131b9f: mov    QWORD PTR [rbx+0x70],0x0
    0x2131ba7: mov    rdi,rbx
    0x2131baa: xorps  xmm0,xmm0
    0x2131bad: movaps XMMWORD PTR [rbx+0x140],xmm0
    0x2131bb4: movaps XMMWORD PTR [rbx+0x130],xmm0
    0x2131bbb: movaps XMMWORD PTR [rbx+0x120],xmm0
    0x2131bc2: movaps XMMWORD PTR [rbx+0x110],xmm0
    0x2131bc9: movaps XMMWORD PTR [rbx+0x100],xmm0
    0x2131bd0: movaps XMMWORD PTR [rbx+0xf0],xmm0
    0x2131bd7: movaps XMMWORD PTR [rbx+0xe0],xmm0
    0x2131bde: movaps XMMWORD PTR [rbx+0xd0],xmm0
    0x2131be5: movaps XMMWORD PTR [rbx+0xc0],xmm0
    0x2131bec: movaps XMMWORD PTR [rbx+0xb0],xmm0
    0x2131bf3: movaps XMMWORD PTR [rbx+0xa0],xmm0
    0x2131bfa: movaps XMMWORD PTR [rbx+0x90],xmm0
    0x2131c01: sub    rdi,0xffffffffffffff80
    0x2131c05: movaps XMMWORD PTR [rbx+0x80],xmm0
    0x2131c0c: mov    QWORD PTR [rbx+0x150],0x0
    0x2131c17: call   1e077f0 <GameCore::AI::PlotEvaluation::PlotEvaluation()@plt>
    0x2131c1c: mov    WORD PTR [rbx+0x158],0x0
    0x2131c25: pop    rbx
    0x2131c26: pop    r14
    0x2131c28: pop    r15
    0x2131c2a: ret
    0x2131c2b: mov    r15,rax
    0x2131c2e: lea    rdi,[rbx+0x50]
    0x2131c32: call   1e75490 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>::~function()@plt>
    0x2131c37: mov    rdi,r14
    0x2131c3a: call   1e91240 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2131c3f: jmp    2131c44
    0x2131c41: mov    r15,rax
    0x2131c44: mov    rdi,rbx
    0x2131c47: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2131c4c: mov    rdi,r15
    0x2131c4f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2131b70);
}

// XP2 pending 0x2134390
RegionEvaluator<xp2::Type<"GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation">>::RegionEvaluator(const RegionEvaluator<xp2::Type<"GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation">> &) {
    /* XP2 assembly
    0x2134390: push   r15
    0x2134392: push   r14
    0x2134394: push   r12
    0x2134396: push   rbx
    0x2134397: push   rax
    0x2134398: mov    rbx,rsi
    0x213439b: mov    r15,rdi
    0x213439e: call   1ea7950 <Platform::Job::Job(Platform::Job const&)@plt>
    0x21343a3: mov    rax,QWORD PTR [rip+0x19ec1fe]        # 3b205a8 <vtable for GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>+0x103c50>
    0x21343aa: add    rax,0x10
    0x21343ae: mov    QWORD PTR [r15],rax
    0x21343b1: mov    rax,QWORD PTR [rbx+0x28]
    0x21343b5: mov    QWORD PTR [r15+0x28],rax
    0x21343b9: lea    r14,[r15+0x30]
    0x21343bd: lea    rsi,[rbx+0x30]
    0x21343c1: mov    rdi,r14
    0x21343c4: call   1e0a760 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x21343c9: lea    r12,[r15+0x50]
    0x21343cd: lea    rsi,[rbx+0x50]
    0x21343d1: mov    rdi,r12
    0x21343d4: call   1f9bc90 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>::function(std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)> const&)@plt>
    0x21343d9: mov    rdi,r15
    0x21343dc: sub    rdi,0xffffffffffffff80
    0x21343e0: mov    rsi,rbx
    0x21343e3: sub    rsi,0xffffffffffffff80
    0x21343e7: call   1f89410 <GameCore::AI::PlotEvaluation::PlotEvaluation(GameCore::AI::PlotEvaluation const&)@plt>
    0x21343ec: movzx  eax,WORD PTR [rbx+0x158]
    0x21343f3: mov    WORD PTR [r15+0x158],ax
    0x21343fb: add    rsp,0x8
    0x21343ff: pop    rbx
    0x2134400: pop    r12
    0x2134402: pop    r14
    0x2134404: pop    r15
    0x2134406: ret
    0x2134407: mov    rbx,rax
    0x213440a: mov    rdi,r12
    0x213440d: call   1e75490 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::AI::CitySettleSiteEvaluation&, GameCore::AI::PlotEvaluation&)>::~function()@plt>
    0x2134412: jmp    2134417
    0x2134414: mov    rbx,rax
    0x2134417: mov    rdi,r14
    0x213441a: call   1e91240 <Types::Vector<GameCore::AI::CitySettleSiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x213441f: jmp    2134424
    0x2134421: mov    rbx,rax
    0x2134424: mov    rdi,r15
    0x2134427: call   1e147b0 <Platform::Job::~Job()@plt>
    0x213442c: mov    rdi,rbx
    0x213442f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2134390);
}

// XP2 pending 0x2832ad0
void RegionEvaluator<xp2::Type<"GameCore::Barbarian::CampLocationEvaluation, int">>::Initialize(GameCore::PlayerTypes player, GameCore::IDType region, xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>::EvalFcn"> evaluator, xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>::InitFcn"> initializor) {
    /* XP2 assembly
    0x2832ad0: push   rbp
    0x2832ad1: push   r14
    0x2832ad3: push   rbx
    0x2832ad4: mov    rbx,rdi
    0x2832ad7: mov    DWORD PTR [rbx+0x28],esi
    0x2832ada: mov    r14,r8
    0x2832add: mov    ebp,edx
    0x2832adf: mov    DWORD PTR [rbx+0x2c],ebp
    0x2832ae2: lea    rdi,[rbx+0x50]
    0x2832ae6: mov    rsi,rcx
    0x2832ae9: call   1efed60 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Barbarian::CampLocationEvaluation&, int&)>::operator=(std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Barbarian::CampLocationEvaluation&, int&)> const&)@plt>
    0x2832aee: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2832af3: mov    rcx,QWORD PTR [rax]
    0x2832af6: mov    rdi,rax
    0x2832af9: call   QWORD PTR [rcx+0x110]
    0x2832aff: mov    rdi,rax
    0x2832b02: mov    esi,ebp
    0x2832b04: call   1f8a410 <GameCore::Map::Region::Container::Get(int) const@plt>
    0x2832b09: test   rax,rax
    0x2832b0c: je     2832b3f
    0x2832b0e: lea    rbp,[rbx+0x30]
    0x2832b12: mov    rdi,rax
    0x2832b15: call   1f6a2d0 <GameCore::Map::Region::Instance::GetPlotCount() const@plt>
    0x2832b1a: movsxd rsi,eax
    0x2832b1d: mov    rdi,rbp
    0x2832b20: call   1e56360 <Types::Vector<GameCore::Barbarian::CampLocationEvaluation, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2832b25: cmp    QWORD PTR [r14+0x20],0x0
    0x2832b2a: je     2832b3f
    0x2832b2c: mov    rdi,rbx
    0x2832b2f: call   1eb21a0 <GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>::Scratchpad()@plt>
    0x2832b34: mov    rdi,r14
    0x2832b37: mov    rsi,rax
    0x2832b3a: call   1ec8dc0 <std::__1::function<void (int&)>::operator()(int&) const@plt>
    0x2832b3f: mov    WORD PTR [rbx+0x84],0x0
    0x2832b48: pop    rbx
    0x2832b49: pop    r14
    0x2832b4b: pop    rbp
    0x2832b4c: ret
    */
    xp2::unimplemented(0x2832ad0);
}

// XP2 pending 0x2832db0
bool RegionEvaluator<xp2::Type<"GameCore::Barbarian::CampLocationEvaluation, int">>::HasLocation() const {
    /* XP2 assembly
    0x2832db0: mov    al,BYTE PTR [rdi+0x84]
    0x2832db6: ret
    */
    xp2::unimplemented(0x2832db0);
}

// XP2 pending 0x2832dc0
const GameCore::Barbarian::CampLocationEvaluation & RegionEvaluator<xp2::Type<"GameCore::Barbarian::CampLocationEvaluation, int">>::back() const {
    /* XP2 assembly
    0x2832dc0: add    rdi,0x30
    0x2832dc4: jmp    1f41f90 <Types::Vector<GameCore::Barbarian::CampLocationEvaluation, Types::LinearAlloc::Default<1u, 0u> >::back() const@plt>
    */
    xp2::unimplemented(0x2832dc0);
}

// XP2 pending 0x2832df0
GameCore::Barbarian::CampLocationEvaluation & RegionEvaluator<xp2::Type<"GameCore::Barbarian::CampLocationEvaluation, int">>::back() {
    /* XP2 assembly
    0x2832df0: add    rdi,0x30
    0x2832df4: jmp    1f66250 <Types::Vector<GameCore::Barbarian::CampLocationEvaluation, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    */
    xp2::unimplemented(0x2832df0);
}

// XP2 pending 0x2832e00
xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>::iterator"> RegionEvaluator<xp2::Type<"GameCore::Barbarian::CampLocationEvaluation, int">>::end() {
    /* XP2 assembly
    0x2832e00: add    rdi,0x30
    0x2832e04: jmp    1ef7a90 <Types::Vector<GameCore::Barbarian::CampLocationEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    */
    xp2::unimplemented(0x2832e00);
}

// XP2 pending 0x2832e10
xp2::Type<"GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>::iterator"> RegionEvaluator<xp2::Type<"GameCore::Barbarian::CampLocationEvaluation, int">>::begin() {
    /* XP2 assembly
    0x2832e10: add    rdi,0x30
    0x2832e14: jmp    1f7fa80 <Types::Vector<GameCore::Barbarian::CampLocationEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    */
    xp2::unimplemented(0x2832e10);
}

// XP2 pending 0x283c600
RegionEvaluator<xp2::Type<"GameCore::Barbarian::CampLocationEvaluation, int">>::RegionEvaluator(RegionEvaluator<xp2::Type<"GameCore::Barbarian::CampLocationEvaluation, int">> &&) {
    /* XP2 assembly
    0x283c600: push   r14
    0x283c602: push   rbx
    0x283c603: push   rax
    0x283c604: mov    r14,rsi
    0x283c607: mov    rbx,rdi
    0x283c60a: call   1ea7950 <Platform::Job::Job(Platform::Job const&)@plt>
    0x283c60f: mov    rax,QWORD PTR [rip+0x12e375a]        # 3b1fd70 <vtable for GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>+0x64378>
    0x283c616: add    rax,0x10
    0x283c61a: mov    QWORD PTR [rbx],rax
    0x283c61d: mov    rax,QWORD PTR [r14+0x28]
    0x283c621: mov    QWORD PTR [rbx+0x28],rax
    0x283c625: lea    rdi,[rbx+0x30]
    0x283c629: lea    rsi,[r14+0x30]
    0x283c62d: call   1fabb90 <Types::Vector<GameCore::Barbarian::CampLocationEvaluation, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::Barbarian::CampLocationEvaluation, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x283c632: lea    rdi,[rbx+0x50]
    0x283c636: lea    rsi,[r14+0x50]
    0x283c63a: call   1e67260 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Barbarian::CampLocationEvaluation&, int&)>::function(std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Barbarian::CampLocationEvaluation&, int&)>&&)@plt>
    0x283c63f: movzx  eax,WORD PTR [r14+0x84]
    0x283c647: mov    WORD PTR [rbx+0x84],ax
    0x283c64e: mov    eax,DWORD PTR [r14+0x80]
    0x283c655: mov    DWORD PTR [rbx+0x80],eax
    0x283c65b: add    rsp,0x8
    0x283c65f: pop    rbx
    0x283c660: pop    r14
    0x283c662: ret
    0x283c663: mov    r14,rax
    0x283c666: mov    rdi,rbx
    0x283c669: call   1e147b0 <Platform::Job::~Job()@plt>
    0x283c66e: mov    rdi,r14
    0x283c671: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x283c600);
}

// XP2 pending 0x283c730
// XP2 pending 0x283c760
RegionEvaluator<xp2::Type<"GameCore::Barbarian::CampLocationEvaluation, int">>::~RegionEvaluator() {
    /* XP2 assembly
    0x283c730: push   rbx
    0x283c731: mov    rbx,rdi
    0x283c734: mov    rax,QWORD PTR [rip+0x12e3635]        # 3b1fd70 <vtable for GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>+0x64378>
    0x283c73b: add    rax,0x10
    0x283c73f: mov    QWORD PTR [rbx],rax
    0x283c742: lea    rdi,[rbx+0x50]
    0x283c746: call   1f5d020 <std::__1::function<bool (GameCore::Map::Plot::Instance const*, GameCore::Barbarian::CampLocationEvaluation&, int&)>::~function()@plt>
    0x283c74b: lea    rdi,[rbx+0x30]
    0x283c74f: call   1f63500 <Types::Vector<GameCore::Barbarian::CampLocationEvaluation, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x283c754: mov    rdi,rbx
    0x283c757: pop    rbx
    0x283c758: jmp    1e147b0 <Platform::Job::~Job()@plt>
    */
    /* XP2 assembly
    0x283c760: push   rbx
    0x283c761: mov    rbx,rdi
    0x283c764: call   1f19cf0 <GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>::~RegionEvaluator()@plt>
    0x283c769: mov    rdi,rbx
    0x283c76c: pop    rbx
    0x283c76d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x283c730);
}

// XP2 pending 0x283ce30
int & RegionEvaluator<xp2::Type<"GameCore::Barbarian::CampLocationEvaluation, int">>::Scratchpad() {
    /* XP2 assembly
    0x283ce30: sub    rdi,0xffffffffffffff80
    0x283ce34: mov    rax,rdi
    0x283ce37: ret
    */
    xp2::unimplemented(0x283ce30);
}

// XP2 pending 0x283dc10
RegionEvaluator<xp2::Type<"GameCore::Barbarian::CampLocationEvaluation, int">>::RegionEvaluator() {
    /* XP2 assembly
    0x283dc10: push   r14
    0x283dc12: push   rbx
    0x283dc13: push   rax
    0x283dc14: mov    rbx,rdi
    0x283dc17: call   1f4b010 <Platform::Job::Job()@plt>
    0x283dc1c: mov    rax,QWORD PTR [rip+0x12e214d]        # 3b1fd70 <vtable for GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>+0x64378>
    0x283dc23: add    rax,0x10
    0x283dc27: mov    QWORD PTR [rbx],rax
    0x283dc2a: mov    QWORD PTR [rbx+0x28],0xffffffffffffffff
    0x283dc32: lea    rdi,[rbx+0x30]
    0x283dc36: call   1f832d0 <Types::Vector<GameCore::Barbarian::CampLocationEvaluation, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x283dc3b: mov    QWORD PTR [rbx+0x70],0x0
    0x283dc43: mov    DWORD PTR [rbx+0x80],0x0
    0x283dc4d: mov    WORD PTR [rbx+0x84],0x0
    0x283dc56: add    rsp,0x8
    0x283dc5a: pop    rbx
    0x283dc5b: pop    r14
    0x283dc5d: ret
    0x283dc5e: mov    r14,rax
    0x283dc61: mov    rdi,rbx
    0x283dc64: call   1e147b0 <Platform::Job::~Job()@plt>
    0x283dc69: mov    rdi,r14
    0x283dc6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x283dc10);
}

} // namespace GameCore::AI
