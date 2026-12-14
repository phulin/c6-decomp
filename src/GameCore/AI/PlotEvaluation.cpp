#include "GameCore/AI/PlotEvaluation.hpp"
#include "GameCore/Definition/Collections.hpp"
#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x2128110
PlotEvaluation::PlotEvaluation() : Location(PlotCoord::Default()) {}

// Linux XP2 RVA 0x21282f0
PlotEvaluation::~PlotEvaluation() = default;

// Linux XP2 RVA 0x212ca90
PlotEvaluation::PlotEvaluation(GameCore::AI::PlotEvaluation &&) = default;

// Linux XP2 RVA 0x2133f70
PlotEvaluation::PlotEvaluation(const GameCore::AI::PlotEvaluation &) = default;

// XP2 pending 0x21920b0
AutoVariableString PlotEvaluation::toString() const {
    /* XP2 assembly
    0x21920b0: push   rbp
    0x21920b1: push   r15
    0x21920b3: push   r14
    0x21920b5: push   r13
    0x21920b7: push   r12
    0x21920b9: push   rbx
    0x21920ba: sub    rsp,0x28
    0x21920be: mov    r14,rsi
    0x21920c1: mov    r13,rdi
    0x21920c4: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x21920c9: mov    esi,0x40
    0x21920ce: mov    rdi,r13
    0x21920d1: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x21920d6: mov    eax,DWORD PTR [r14]
    0x21920d9: mov    DWORD PTR [rsp+0xc],eax
    0x21920dd: mov    eax,DWORD PTR [r14+0x4]
    0x21920e1: mov    DWORD PTR [rsp+0x8],eax
    0x21920e5: mov    eax,DWORD PTR [r14+0x8]
    0x21920e9: mov    DWORD PTR [rsp+0x4],eax
    0x21920ed: mov    eax,DWORD PTR [r14+0x70]
    0x21920f1: mov    DWORD PTR [rsp],eax
    0x21920f4: mov    eax,DWORD PTR [r14+0x74]
    0x21920f8: mov    QWORD PTR [rsp+0x20],rax
    0x21920fd: mov    eax,DWORD PTR [r14+0x78]
    0x2192101: mov    QWORD PTR [rsp+0x18],rax
    0x2192106: cmp    BYTE PTR [r14+0x80],0x0
    0x219210e: lea    rax,[rip+0xc6bba3]        # 2dfdcb8 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x188>
    0x2192115: lea    r12,[rip+0xc6bac4]        # 2dfdbe0 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb0>
    0x219211c: mov    rbp,r12
    0x219211f: cmove  rbp,rax
    0x2192123: cmp    BYTE PTR [r14+0x81],0x0
    0x219212b: mov    r15,r12
    0x219212e: cmove  r15,rax
    0x2192132: cmp    BYTE PTR [r14+0x82],0x0
    0x219213a: mov    ecx,DWORD PTR [r14+0x7c]
    0x219213e: mov    QWORD PTR [rsp+0x10],rcx
    0x2192143: cmove  r12,rax
    0x2192147: lea    rdi,[r14+0xd0]
    0x219214e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2192153: mov    r10d,eax
    0x2192156: mov    ebx,DWORD PTR [r14+0x84]
    0x219215d: lea    rsi,[rip+0xc9d5b9]        # 2e2f71d <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x8d>
    0x2192164: mov    eax,0x0
    0x2192169: mov    rdi,r13
    0x219216c: mov    edx,DWORD PTR [rsp+0xc]
    0x2192170: mov    ecx,DWORD PTR [rsp+0x8]
    0x2192174: mov    r8d,DWORD PTR [rsp+0x4]
    0x2192179: mov    r9d,DWORD PTR [rsp]
    0x219217d: push   rbx
    0x219217e: push   r10
    0x2192180: push   r12
    0x2192182: push   r15
    0x2192184: push   rbp
    0x2192185: push   QWORD PTR [rsp+0x38]
    0x2192189: push   QWORD PTR [rsp+0x48]
    0x219218d: push   QWORD PTR [rsp+0x58]
    0x2192191: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2192196: add    rsp,0x40
    0x219219a: mov    rbp,QWORD PTR [rip+0x19896c7]        # 3b1b868 <GameCore::NUM_YIELD_TYPES-0xec0a0>
    0x21921a1: cmp    DWORD PTR [rbp+0x0],0x0
    0x21921a5: jle    21921f2
    0x21921a7: lea    r15,[r14+0x10]
    0x21921ab: lea    r12,[r14+0x30]
    0x21921af: xor    ebx,ebx
    0x21921b1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21921c0: mov    rdi,r15
    0x21921c3: mov    esi,ebx
    0x21921c5: call   1f28f30 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int) const@plt>
    0x21921ca: mov    rdi,r13
    0x21921cd: mov    rsi,rax
    0x21921d0: call   1ef3e00 <operator<<(AutoVariableString&, int const&)@plt>
    0x21921d5: mov    rdi,r12
    0x21921d8: mov    esi,ebx
    0x21921da: call   1f28f30 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator[](int) const@plt>
    0x21921df: mov    rdi,r13
    0x21921e2: mov    rsi,rax
    0x21921e5: call   1ef3e00 <operator<<(AutoVariableString&, int const&)@plt>
    0x21921ea: add    ebx,0x1
    0x21921ed: cmp    ebx,DWORD PTR [rbp+0x0]
    0x21921f0: jl     21921c0
    0x21921f2: lea    rbx,[r14+0x50]
    0x21921f6: mov    rdi,rbx
    0x21921f9: call   1eaf140 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::get() const@plt>
    0x21921fe: mov    rdi,rax
    0x2192201: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2192206: test   eax,eax
    0x2192208: je     219223c
    0x219220a: xor    ebp,ebp
    0x219220c: nop    DWORD PTR [rax+0x0]
    0x2192210: mov    rdi,rbx
    0x2192213: mov    esi,ebp
    0x2192215: call   1f83190 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::operator[](int) const@plt>
    0x219221a: mov    rdi,r13
    0x219221d: mov    rsi,rax
    0x2192220: call   1ef3e00 <operator<<(AutoVariableString&, int const&)@plt>
    0x2192225: add    ebp,0x1
    0x2192228: mov    rdi,rbx
    0x219222b: call   1eaf140 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::get() const@plt>
    0x2192230: mov    rdi,rax
    0x2192233: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2192238: cmp    ebp,eax
    0x219223a: jb     2192210
    0x219223c: lea    rsi,[r14+0x88]
    0x2192243: mov    rdi,r13
    0x2192246: call   1e26ee0 <AutoVariableString& operator<< <int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x219224b: lea    rsi,[r14+0xa0]
    0x2192252: mov    rdi,r13
    0x2192255: call   1e26ee0 <AutoVariableString& operator<< <int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x219225a: add    r14,0xb8
    0x2192261: mov    rdi,r13
    0x2192264: mov    rsi,r14
    0x2192267: call   1e26ee0 <AutoVariableString& operator<< <int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x219226c: mov    rax,r13
    0x219226f: add    rsp,0x28
    0x2192273: pop    rbx
    0x2192274: pop    r12
    0x2192276: pop    r13
    0x2192278: pop    r14
    0x219227a: pop    r15
    0x219227c: pop    rbp
    0x219227d: ret
    0x219227e: jmp    2192282
    0x2192280: jmp    2192282
    0x2192282: mov    rbx,rax
    0x2192285: mov    rdi,r13
    0x2192288: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x219228d: mov    rdi,rbx
    0x2192290: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21920b0);
}

// Linux XP2 RVA 0x2192370
void PlotEvaluation::Initialize() {
    const auto resources = Definitions::GetResourceDefinitions().GetCount();
    const auto features = Definitions::GetFeatureDefinitions().GetCount();
    NumResourcesInnerRing.assign(resources, 0);
    NumResources.assign(resources, 0);
    NumFeatures.assign(features, 0);
    Reset();
}

// Linux XP2 RVA 0x2192400
void PlotEvaluation::Reset() {
    Location.SetInvalid();
    Continent = ContinentTypes{-1};
    InnerRingYield.Reset(0);
    FullCityYield.Reset(0);
    NumTerrains.Reset(0);
    NewResourcesInInnerRing = 0;
    MyNearestCity = NearestEnemyCity = Danger = CulturalPressure = 0;
    IsCoastal = HasFreshWater = IsValid = false;
    std::ranges::fill(NumResourcesInnerRing, 0);
    std::ranges::fill(NumResources, 0);
    std::ranges::fill(NumFeatures, 0);
}

// Linux XP2 RVA 0x2195260
GameCore::AI::PlotEvaluation & PlotEvaluation::operator=(GameCore::AI::PlotEvaluation &&) = default;

} // namespace GameCore::AI
