#include "xp2/GameCore/AI/PlotImprovedResourceClassRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20f1430
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotImprovedResourceClassRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20f1430: push   rbp
    0x20f1431: push   r14
    0x20f1433: push   rbx
    0x20f1434: sub    rsp,0x20
    0x20f1438: mov    rbp,rsi
    0x20f143b: xorps  xmm0,xmm0
    0x20f143e: movaps XMMWORD PTR [rsp],xmm0
    0x20f1442: mov    QWORD PTR [rsp+0x10],0x0
    0x20f144b: lea    rbx,[rip+0xd2339b]        # 2e147ed <std::__1::piecewise_construct+0x58>
    0x20f1452: mov    rdi,rbx
    0x20f1455: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20f145a: mov    r14,rsp
    0x20f145d: mov    rdi,r14
    0x20f1460: mov    rsi,rbx
    0x20f1463: mov    rdx,rax
    0x20f1466: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20f146b: mov    rdi,rbp
    0x20f146e: mov    rsi,r14
    0x20f1471: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20f1476: mov    rbx,rax
    0x20f1479: mov    rdi,rsp
    0x20f147c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f1481: mov    rdi,rbp
    0x20f1484: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20f1489: cmp    rbx,rax
    0x20f148c: je     20f14d4
    0x20f148e: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f1493: mov    ebp,eax
    0x20f1495: lea    rdx,[rip+0xd232fa]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f149c: mov    edi,0x10
    0x20f14a1: mov    ecx,0x604
    0x20f14a6: mov    r8d,0x33
    0x20f14ac: xor    r9d,r9d
    0x20f14af: mov    esi,ebp
    0x20f14b1: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f14b6: mov    r14,rax
    0x20f14b9: mov    rdi,r14
    0x20f14bc: call   1f98210 <GameCore::AI::PlotImprovedResourceClassRequirement::ResourceClassData::ResourceClassData()@plt>
    0x20f14c1: mov    rax,rbx
    0x20f14c4: add    rbx,0x28
    0x20f14c8: test   BYTE PTR [rax+0x28],0x1
    0x20f14cc: jne    20f14d9
    0x20f14ce: add    rbx,0x1
    0x20f14d2: jmp    20f14dd
    0x20f14d4: xor    r14d,r14d
    0x20f14d7: jmp    20f14ec
    0x20f14d9: mov    rbx,QWORD PTR [rbx+0x10]
    0x20f14dd: mov    rdi,r14
    0x20f14e0: add    rdi,0x8
    0x20f14e4: mov    rsi,rbx
    0x20f14e7: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x20f14ec: mov    rax,r14
    0x20f14ef: add    rsp,0x20
    0x20f14f3: pop    rbx
    0x20f14f4: pop    r14
    0x20f14f6: pop    rbp
    0x20f14f7: ret
    0x20f14f8: mov    rbx,rax
    0x20f14fb: lea    rdx,[rip+0xd23294]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f1502: mov    ecx,0x604
    0x20f1507: mov    r8d,0x33
    0x20f150d: xor    r9d,r9d
    0x20f1510: mov    rdi,r14
    0x20f1513: mov    esi,ebp
    0x20f1515: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f151a: mov    rdi,rbx
    0x20f151d: call   1f76d40 <_Unwind_Resume@plt>
    0x20f1522: mov    rbx,rax
    0x20f1525: mov    rdi,rsp
    0x20f1528: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20f152d: mov    rdi,rbx
    0x20f1530: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f1430);
}

// XP2 pending 0x20f1540
bool PlotImprovedResourceClassRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20f1540: push   rbp
    0x20f1541: push   r15
    0x20f1543: push   r14
    0x20f1545: push   rbx
    0x20f1546: push   rax
    0x20f1547: mov    r14,rdx
    0x20f154a: mov    rbx,rsi
    0x20f154d: cmp    QWORD PTR [rbx+0x88],0x0
    0x20f1555: je     20f15f3
    0x20f155b: mov    rdi,QWORD PTR [rbx+0x80]
    0x20f1562: test   rdi,rdi
    0x20f1565: je     20f15f3
    0x20f156b: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x20f1570: mov    rbp,rax
    0x20f1573: mov    rdi,QWORD PTR [rbx+0x88]
    0x20f157a: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x20f157f: mov    rdi,rbp
    0x20f1582: mov    esi,eax
    0x20f1584: call   1e0f770 <GameCore::Player::Resources::GetVisibleResource(GameCore::ResourceTypes) const@plt>
    0x20f1589: xor    ebp,ebp
    0x20f158b: test   r14,r14
    0x20f158e: je     20f15f5
    0x20f1590: cmp    eax,0xffffffff
    0x20f1593: je     20f15f5
    0x20f1595: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x20f159a: mov    r15,rax
    0x20f159d: add    r14,0x8
    0x20f15a1: mov    rbp,rsp
    0x20f15a4: mov    rdi,rbp
    0x20f15a7: mov    rsi,r14
    0x20f15aa: call   1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20f15af: mov    rdi,rbp
    0x20f15b2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x20f15b7: mov    r14,rax
    0x20f15ba: mov    rdi,QWORD PTR [rbx+0x88]
    0x20f15c1: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x20f15c6: mov    rdi,r15
    0x20f15c9: mov    esi,eax
    0x20f15cb: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x20f15d0: mov    rdi,rax
    0x20f15d3: call   1e0b9d0 <GameCore::Definition::Resource::GetResourceClassType() const@plt>
    0x20f15d8: mov    rdi,r14
    0x20f15db: mov    rsi,rax
    0x20f15de: call   1fb52f0 <strcmp@plt>
    0x20f15e3: test   eax,eax
    0x20f15e5: sete   bpl
    0x20f15e9: mov    rdi,rsp
    0x20f15ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f15f1: jmp    20f15f5
    0x20f15f3: xor    ebp,ebp
    0x20f15f5: mov    eax,ebp
    0x20f15f7: add    rsp,0x8
    0x20f15fb: pop    rbx
    0x20f15fc: pop    r14
    0x20f15fe: pop    r15
    0x20f1600: pop    rbp
    0x20f1601: ret
    0x20f1602: mov    rbx,rax
    0x20f1605: mov    rdi,rsp
    0x20f1608: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f160d: mov    rdi,rbx
    0x20f1610: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f1540);
}

// XP2 pending 0x20f1620
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> PlotImprovedResourceClassRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
    /* XP2 assembly
    0x20f1620: push   rbp
    0x20f1621: push   r14
    0x20f1623: push   rbx
    0x20f1624: mov    rbx,rsi
    0x20f1627: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20f162c: mov    r14d,eax
    0x20f162f: lea    rdx,[rip+0xd23160]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f1636: mov    edi,0x10
    0x20f163b: mov    ecx,0x619
    0x20f1640: mov    r8d,0x33
    0x20f1646: xor    r9d,r9d
    0x20f1649: mov    esi,r14d
    0x20f164c: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20f1651: mov    rbp,rax
    0x20f1654: mov    rdi,rbp
    0x20f1657: call   1f98210 <GameCore::AI::PlotImprovedResourceClassRequirement::ResourceClassData::ResourceClassData()@plt>
    0x20f165c: add    rbx,0x8
    0x20f1660: mov    rdi,rbp
    0x20f1663: add    rdi,0x8
    0x20f1667: mov    rsi,rbx
    0x20f166a: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x20f166f: mov    rax,rbp
    0x20f1672: pop    rbx
    0x20f1673: pop    r14
    0x20f1675: pop    rbp
    0x20f1676: ret
    0x20f1677: mov    rbx,rax
    0x20f167a: lea    rdx,[rip+0xd23115]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20f1681: mov    ecx,0x619
    0x20f1686: mov    r8d,0x33
    0x20f168c: xor    r9d,r9d
    0x20f168f: mov    rdi,rbp
    0x20f1692: mov    esi,r14d
    0x20f1695: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x20f169a: mov    rdi,rbx
    0x20f169d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f1620);
}

// XP2 pending 0x20f3610
PlotImprovedResourceClassRequirement::ResourceClassData::ResourceClassData() {
    /* XP2 assembly
    0x20f3610: push   r14
    0x20f3612: push   rbx
    0x20f3613: push   rax
    0x20f3614: mov    rbx,rdi
    0x20f3617: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f361c: mov    rax,QWORD PTR [rip+0x1a2c855]        # 3b1fe78 <vtable for GameCore::AI::PlotImprovedResourceClassRequirement::ResourceClassData+0x10a290>
    0x20f3623: add    rax,0x10
    0x20f3627: mov    QWORD PTR [rbx],rax
    0x20f362a: lea    rdi,[rbx+0x8]
    0x20f362e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x20f3633: add    rsp,0x8
    0x20f3637: pop    rbx
    0x20f3638: pop    r14
    0x20f363a: ret
    0x20f363b: mov    r14,rax
    0x20f363e: mov    rdi,rbx
    0x20f3641: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f3646: mov    rdi,r14
    0x20f3649: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20f3610);
}

// XP2 pending 0x20f3cc0
// XP2 pending 0x20f3cf0
PlotImprovedResourceClassRequirement::ResourceClassData::~ResourceClassData() {
    /* XP2 assembly
    0x20f3cc0: push   rbx
    0x20f3cc1: mov    rbx,rdi
    0x20f3cc4: mov    rax,QWORD PTR [rip+0x1a2c1ad]        # 3b1fe78 <vtable for GameCore::AI::PlotImprovedResourceClassRequirement::ResourceClassData+0x10a290>
    0x20f3ccb: add    rax,0x10
    0x20f3ccf: mov    QWORD PTR [rbx],rax
    0x20f3cd2: lea    rdi,[rbx+0x8]
    0x20f3cd6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x20f3cdb: mov    rdi,rbx
    0x20f3cde: pop    rbx
    0x20f3cdf: jmp    1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    */
    /* XP2 assembly
    0x20f3cf0: push   rbx
    0x20f3cf1: mov    rbx,rdi
    0x20f3cf4: call   1ecf4a0 <GameCore::AI::PlotImprovedResourceClassRequirement::ResourceClassData::~ResourceClassData()@plt>
    0x20f3cf9: mov    rdi,rbx
    0x20f3cfc: pop    rbx
    0x20f3cfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f3cc0);
}

} // namespace xp2::GameCore::AI
