#include "xp2/GameCore/AI/PlotEvaluation.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2128110
PlotEvaluation::PlotEvaluation() {
    /* XP2 assembly
    0x2128110: push   rbp
    0x2128111: push   r15
    0x2128113: push   r14
    0x2128115: push   r13
    0x2128117: push   r12
    0x2128119: push   rbx
    0x212811a: push   rax
    0x212811b: mov    rbx,rdi
    0x212811e: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2128123: lea    r14,[rbx+0x10]
    0x2128127: mov    rdi,r14
    0x212812a: call   1f15d20 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::IndexList()@plt>
    0x212812f: lea    r15,[rbx+0x30]
    0x2128133: mov    rdi,r15
    0x2128136: call   1f15d20 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::IndexList()@plt>
    0x212813b: lea    r12,[rbx+0x50]
    0x212813f: mov    rdi,r12
    0x2128142: call   1eed3a0 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::IndexList()@plt>
    0x2128147: lea    r13,[rbx+0x88]
    0x212814e: mov    rdi,r13
    0x2128151: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2128156: lea    rbp,[rbx+0xa0]
    0x212815d: mov    rdi,rbp
    0x2128160: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2128165: lea    rdi,[rbx+0xb8]
    0x212816c: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2128171: add    rbx,0xd0
    0x2128178: mov    rdi,rbx
    0x212817b: add    rsp,0x8
    0x212817f: pop    rbx
    0x2128180: pop    r12
    0x2128182: pop    r13
    0x2128184: pop    r14
    0x2128186: pop    r15
    0x2128188: pop    rbp
    0x2128189: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x212818e: mov    rbx,rax
    0x2128191: mov    rdi,rbp
    0x2128194: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2128199: jmp    212819e
    0x212819b: mov    rbx,rax
    0x212819e: mov    rdi,r13
    0x21281a1: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21281a6: jmp    21281ab
    0x21281a8: mov    rbx,rax
    0x21281ab: mov    rdi,r12
    0x21281ae: call   1f9de40 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::~IndexList()@plt>
    0x21281b3: jmp    21281b8
    0x21281b5: mov    rbx,rax
    0x21281b8: mov    rdi,r15
    0x21281bb: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x21281c0: jmp    21281c5
    0x21281c2: mov    rbx,rax
    0x21281c5: mov    rdi,r14
    0x21281c8: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x21281cd: mov    rdi,rbx
    0x21281d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2128110);
}

// XP2 pending 0x21282f0
PlotEvaluation::~PlotEvaluation() {
    /* XP2 assembly
    0x21282f0: push   rbx
    0x21282f1: mov    rbx,rdi
    0x21282f4: lea    rdi,[rbx+0xb8]
    0x21282fb: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2128300: lea    rdi,[rbx+0xa0]
    0x2128307: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212830c: lea    rdi,[rbx+0x88]
    0x2128313: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2128318: lea    rdi,[rbx+0x50]
    0x212831c: call   1f9de40 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::~IndexList()@plt>
    0x2128321: lea    rdi,[rbx+0x30]
    0x2128325: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x212832a: add    rbx,0x10
    0x212832e: mov    rdi,rbx
    0x2128331: pop    rbx
    0x2128332: jmp    1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    */
    xp2::unimplemented(0x21282f0);
}

// XP2 pending 0x212ca90
PlotEvaluation::PlotEvaluation(GameCore::AI::PlotEvaluation &&) {
    /* XP2 assembly
    0x212ca90: push   rbp
    0x212ca91: push   r15
    0x212ca93: push   r14
    0x212ca95: push   r13
    0x212ca97: push   r12
    0x212ca99: push   rbx
    0x212ca9a: sub    rsp,0x18
    0x212ca9e: mov    r13,rsi
    0x212caa1: mov    rbx,rdi
    0x212caa4: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x212caa9: mov    eax,DWORD PTR [r13+0x8]
    0x212caad: mov    DWORD PTR [rbx+0x8],eax
    0x212cab0: lea    rdi,[rbx+0x10]
    0x212cab4: lea    rsi,[r13+0x10]
    0x212cab8: mov    QWORD PTR [rsp+0x10],rdi
    0x212cabd: call   1e77210 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>&&)@plt>
    0x212cac2: lea    rbp,[rbx+0x30]
    0x212cac6: lea    rsi,[r13+0x30]
    0x212caca: mov    rdi,rbp
    0x212cacd: call   1e77210 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>&&)@plt>
    0x212cad2: lea    r12,[rbx+0x50]
    0x212cad6: lea    rsi,[r13+0x50]
    0x212cada: mov    rdi,r12
    0x212cadd: mov    QWORD PTR [rsp+0x8],rbp
    0x212cae2: call   1f4cf50 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>&&)@plt>
    0x212cae7: mov    rax,QWORD PTR [r13+0x80]
    0x212caee: mov    QWORD PTR [rbx+0x80],rax
    0x212caf5: movups xmm0,XMMWORD PTR [r13+0x70]
    0x212cafa: movups XMMWORD PTR [rbx+0x70],xmm0
    0x212cafe: lea    rbp,[rbx+0x88]
    0x212cb05: lea    rsi,[r13+0x88]
    0x212cb0c: mov    rdi,rbp
    0x212cb0f: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x212cb14: lea    r14,[rbx+0xa0]
    0x212cb1b: lea    rsi,[r13+0xa0]
    0x212cb22: mov    rdi,r14
    0x212cb25: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x212cb2a: lea    r15,[rbx+0xb8]
    0x212cb31: lea    rsi,[r13+0xb8]
    0x212cb38: mov    rdi,r15
    0x212cb3b: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x212cb40: add    rbx,0xd0
    0x212cb47: add    r13,0xd0
    0x212cb4e: mov    rdi,rbx
    0x212cb51: mov    rsi,r13
    0x212cb54: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x212cb59: add    rsp,0x18
    0x212cb5d: pop    rbx
    0x212cb5e: pop    r12
    0x212cb60: pop    r13
    0x212cb62: pop    r14
    0x212cb64: pop    r15
    0x212cb66: pop    rbp
    0x212cb67: ret
    0x212cb68: mov    rbx,rax
    0x212cb6b: mov    rdi,r15
    0x212cb6e: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212cb73: jmp    212cb78
    0x212cb75: mov    rbx,rax
    0x212cb78: mov    rdi,r14
    0x212cb7b: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212cb80: jmp    212cb85
    0x212cb82: mov    rbx,rax
    0x212cb85: mov    rdi,rbp
    0x212cb88: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x212cb8d: jmp    212cb92
    0x212cb8f: mov    rbx,rax
    0x212cb92: mov    rdi,r12
    0x212cb95: call   1f9de40 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::~IndexList()@plt>
    0x212cb9a: jmp    212cb9f
    0x212cb9c: mov    rbx,rax
    0x212cb9f: mov    rdi,QWORD PTR [rsp+0x8]
    0x212cba4: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x212cba9: mov    rdi,QWORD PTR [rsp+0x10]
    0x212cbae: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x212cbb3: mov    rdi,rbx
    0x212cbb6: call   1f76d40 <_Unwind_Resume@plt>
    0x212cbbb: mov    rbx,rax
    0x212cbbe: jmp    212cba9
    */
    xp2::unimplemented(0x212ca90);
}

// XP2 pending 0x2133f70
PlotEvaluation::PlotEvaluation(const GameCore::AI::PlotEvaluation &) {
    /* XP2 assembly
    0x2133f70: push   rbp
    0x2133f71: push   r15
    0x2133f73: push   r14
    0x2133f75: push   r13
    0x2133f77: push   r12
    0x2133f79: push   rbx
    0x2133f7a: sub    rsp,0x18
    0x2133f7e: mov    r13,rsi
    0x2133f81: mov    rbx,rdi
    0x2133f84: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2133f89: mov    eax,DWORD PTR [r13+0x8]
    0x2133f8d: mov    DWORD PTR [rbx+0x8],eax
    0x2133f90: lea    rdi,[rbx+0x10]
    0x2133f94: lea    rsi,[r13+0x10]
    0x2133f98: mov    QWORD PTR [rsp+0x10],rdi
    0x2133f9d: call   1ec7d30 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    0x2133fa2: lea    rbp,[rbx+0x30]
    0x2133fa6: lea    rsi,[r13+0x30]
    0x2133faa: mov    rdi,rbp
    0x2133fad: call   1ec7d30 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void> const&)@plt>
    0x2133fb2: lea    r12,[rbx+0x50]
    0x2133fb6: lea    rsi,[r13+0x50]
    0x2133fba: mov    rdi,r12
    0x2133fbd: mov    QWORD PTR [rsp+0x8],rbp
    0x2133fc2: call   1ea7830 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::IndexList(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void> const&)@plt>
    0x2133fc7: mov    rax,QWORD PTR [r13+0x80]
    0x2133fce: mov    QWORD PTR [rbx+0x80],rax
    0x2133fd5: movups xmm0,XMMWORD PTR [r13+0x70]
    0x2133fda: movups XMMWORD PTR [rbx+0x70],xmm0
    0x2133fde: lea    rbp,[rbx+0x88]
    0x2133fe5: lea    rsi,[r13+0x88]
    0x2133fec: mov    rdi,rbp
    0x2133fef: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2133ff4: lea    r14,[rbx+0xa0]
    0x2133ffb: lea    rsi,[r13+0xa0]
    0x2134002: mov    rdi,r14
    0x2134005: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x213400a: lea    r15,[rbx+0xb8]
    0x2134011: lea    rsi,[r13+0xb8]
    0x2134018: mov    rdi,r15
    0x213401b: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2134020: add    rbx,0xd0
    0x2134027: add    r13,0xd0
    0x213402e: mov    rdi,rbx
    0x2134031: mov    rsi,r13
    0x2134034: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2134039: add    rsp,0x18
    0x213403d: pop    rbx
    0x213403e: pop    r12
    0x2134040: pop    r13
    0x2134042: pop    r14
    0x2134044: pop    r15
    0x2134046: pop    rbp
    0x2134047: ret
    0x2134048: mov    rbx,rax
    0x213404b: mov    rdi,r15
    0x213404e: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2134053: jmp    2134058
    0x2134055: mov    rbx,rax
    0x2134058: mov    rdi,r14
    0x213405b: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2134060: jmp    2134065
    0x2134062: mov    rbx,rax
    0x2134065: mov    rdi,rbp
    0x2134068: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x213406d: jmp    2134072
    0x213406f: mov    rbx,rax
    0x2134072: mov    rdi,r12
    0x2134075: call   1f9de40 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::~IndexList()@plt>
    0x213407a: jmp    213407f
    0x213407c: mov    rbx,rax
    0x213407f: mov    rdi,QWORD PTR [rsp+0x8]
    0x2134084: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x2134089: mov    rdi,QWORD PTR [rsp+0x10]
    0x213408e: call   1eced80 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::~IndexList()@plt>
    0x2134093: mov    rdi,rbx
    0x2134096: call   1f76d40 <_Unwind_Resume@plt>
    0x213409b: mov    rbx,rax
    0x213409e: jmp    2134089
    */
    xp2::unimplemented(0x2133f70);
}

// XP2 pending 0x21920b0
xp2::Type<"AutoVariableString"> PlotEvaluation::toString() const {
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

// XP2 pending 0x2192370
void PlotEvaluation::Initialize() {
    /* XP2 assembly
    0x2192370: push   rbp
    0x2192371: push   r14
    0x2192373: push   rbx
    0x2192374: sub    rsp,0x10
    0x2192378: mov    rbx,rdi
    0x219237b: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2192380: mov    rdi,rax
    0x2192383: call   1f86790 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::GetCount() const@plt>
    0x2192388: mov    ebp,eax
    0x219238a: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x219238f: mov    rdi,rax
    0x2192392: call   1ea1ad0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::GetCount() const@plt>
    0x2192397: mov    r14d,eax
    0x219239a: lea    rdi,[rbx+0x88]
    0x21923a1: mov    DWORD PTR [rsp+0xc],0x0
    0x21923a9: lea    rdx,[rsp+0xc]
    0x21923ae: mov    esi,ebp
    0x21923b0: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x21923b5: lea    rdi,[rbx+0xa0]
    0x21923bc: mov    DWORD PTR [rsp+0x8],0x0
    0x21923c4: lea    rdx,[rsp+0x8]
    0x21923c9: mov    esi,ebp
    0x21923cb: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x21923d0: lea    rdi,[rbx+0xb8]
    0x21923d7: mov    DWORD PTR [rsp+0x4],0x0
    0x21923df: lea    rdx,[rsp+0x4]
    0x21923e4: mov    esi,r14d
    0x21923e7: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x21923ec: mov    rdi,rbx
    0x21923ef: call   1eed430 <GameCore::AI::PlotEvaluation::Reset()@plt>
    0x21923f4: add    rsp,0x10
    0x21923f8: pop    rbx
    0x21923f9: pop    r14
    0x21923fb: pop    rbp
    0x21923fc: ret
    */
    xp2::unimplemented(0x2192370);
}

// XP2 pending 0x2192400
void PlotEvaluation::Reset() {
    /* XP2 assembly
    0x2192400: push   r15
    0x2192402: push   r14
    0x2192404: push   rbx
    0x2192405: sub    rsp,0x10
    0x2192409: mov    rbx,rdi
    0x219240c: call   1e3dd70 <GameCore::PlotCoord::SetInvalid()@plt>
    0x2192411: mov    DWORD PTR [rbx+0x8],0xffffffff
    0x2192418: lea    rdi,[rbx+0x10]
    0x219241c: mov    DWORD PTR [rsp+0xc],0x0
    0x2192424: lea    rsi,[rsp+0xc]
    0x2192429: call   1e72790 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::Reset(int const&)@plt>
    0x219242e: lea    rdi,[rbx+0x30]
    0x2192432: mov    DWORD PTR [rsp+0x8],0x0
    0x219243a: lea    rsi,[rsp+0x8]
    0x219243f: call   1e72790 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::Reset(int const&)@plt>
    0x2192444: lea    rdi,[rbx+0x50]
    0x2192448: mov    DWORD PTR [rsp+0x4],0x0
    0x2192450: lea    rsi,[rsp+0x4]
    0x2192455: call   1efab40 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::Reset(int const&)@plt>
    0x219245a: mov    DWORD PTR [rbx+0x84],0x0
    0x2192464: lea    r15,[rbx+0x88]
    0x219246b: xorps  xmm0,xmm0
    0x219246e: movups XMMWORD PTR [rbx+0x70],xmm0
    0x2192472: mov    BYTE PTR [rbx+0x82],0x0
    0x2192479: mov    WORD PTR [rbx+0x80],0x0
    0x2192482: mov    rdi,r15
    0x2192485: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x219248a: mov    r14,rax
    0x219248d: mov    rdi,r15
    0x2192490: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2192495: sub    rax,r14
    0x2192498: test   rax,rax
    0x219249b: jle    21924aa
    0x219249d: xor    esi,esi
    0x219249f: mov    rdi,r14
    0x21924a2: mov    rdx,rax
    0x21924a5: call   1f59c70 <memset@plt>
    0x21924aa: lea    r15,[rbx+0xa0]
    0x21924b1: mov    rdi,r15
    0x21924b4: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21924b9: mov    r14,rax
    0x21924bc: mov    rdi,r15
    0x21924bf: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21924c4: sub    rax,r14
    0x21924c7: test   rax,rax
    0x21924ca: jle    21924d9
    0x21924cc: xor    esi,esi
    0x21924ce: mov    rdi,r14
    0x21924d1: mov    rdx,rax
    0x21924d4: call   1f59c70 <memset@plt>
    0x21924d9: add    rbx,0xb8
    0x21924e0: mov    rdi,rbx
    0x21924e3: call   1ee5b30 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21924e8: mov    r14,rax
    0x21924eb: mov    rdi,rbx
    0x21924ee: call   1f0e410 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21924f3: sub    rax,r14
    0x21924f6: test   rax,rax
    0x21924f9: jle    2192508
    0x21924fb: xor    esi,esi
    0x21924fd: mov    rdi,r14
    0x2192500: mov    rdx,rax
    0x2192503: call   1f59c70 <memset@plt>
    0x2192508: add    rsp,0x10
    0x219250c: pop    rbx
    0x219250d: pop    r14
    0x219250f: pop    r15
    0x2192511: ret
    */
    xp2::unimplemented(0x2192400);
}

// XP2 pending 0x2195260
GameCore::AI::PlotEvaluation & PlotEvaluation::operator=(GameCore::AI::PlotEvaluation &&) {
    /* XP2 assembly
    0x2195260: push   r14
    0x2195262: push   rbx
    0x2195263: push   rax
    0x2195264: mov    rbx,rsi
    0x2195267: mov    r14,rdi
    0x219526a: mov    rax,QWORD PTR [rbx]
    0x219526d: mov    QWORD PTR [r14],rax
    0x2195270: mov    eax,DWORD PTR [rbx+0x8]
    0x2195273: mov    DWORD PTR [r14+0x8],eax
    0x2195277: lea    rdi,[r14+0x10]
    0x219527b: lea    rsi,[rbx+0x10]
    0x219527f: call   1ee6210 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>&&)@plt>
    0x2195284: lea    rdi,[r14+0x30]
    0x2195288: lea    rsi,[rbx+0x30]
    0x219528c: call   1ee6210 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>::operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>, &GameCore::Definitions::GetYieldDefinitions, void>&&)@plt>
    0x2195291: lea    rdi,[r14+0x50]
    0x2195295: lea    rsi,[rbx+0x50]
    0x2195299: call   1e92820 <GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>::operator=(GameCore::IndexList<int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>, &GameCore::Definitions::GetTerrainDefinitions, void>&&)@plt>
    0x219529e: movups xmm0,XMMWORD PTR [rbx+0x70]
    0x21952a2: movups XMMWORD PTR [r14+0x70],xmm0
    0x21952a7: mov    rax,QWORD PTR [rbx+0x80]
    0x21952ae: mov    QWORD PTR [r14+0x80],rax
    0x21952b5: lea    rdi,[r14+0x88]
    0x21952bc: lea    rsi,[rbx+0x88]
    0x21952c3: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x21952c8: lea    rdi,[r14+0xa0]
    0x21952cf: lea    rsi,[rbx+0xa0]
    0x21952d6: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x21952db: lea    rdi,[r14+0xb8]
    0x21952e2: lea    rsi,[rbx+0xb8]
    0x21952e9: call   1e66b40 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x21952ee: lea    rdi,[r14+0xd0]
    0x21952f5: add    rbx,0xd0
    0x21952fc: mov    rsi,rbx
    0x21952ff: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2195304: mov    rax,r14
    0x2195307: add    rsp,0x8
    0x219530b: pop    rbx
    0x219530c: pop    r14
    0x219530e: ret
    */
    xp2::unimplemented(0x2195260);
}

} // namespace xp2::GameCore::AI
