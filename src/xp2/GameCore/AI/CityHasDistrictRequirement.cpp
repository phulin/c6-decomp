#include "xp2/GameCore/AI/CityHasDistrictRequirement.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20ee820
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> CityHasDistrictRequirement::InitializeData(const GameEffects::Arguments & arguments, const GameEffects::ArgumentList & newArguments) const {
    /* XP2 assembly
    0x20ee820: push   rbx
    0x20ee821: sub    rsp,0x40
    0x20ee825: xorps  xmm0,xmm0
    0x20ee828: movaps XMMWORD PTR [rsp],xmm0
    0x20ee82c: lea    rdi,[rsp+0x20]
    0x20ee831: mov    rax,rsp
    0x20ee834: mov    rsi,rdx
    0x20ee837: mov    rdx,rax
    0x20ee83a: call   1f46870 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x20ee83f: mov    rdi,rsp
    0x20ee842: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20ee847: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ee84c: lea    rdx,[rip+0xd25f43]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ee853: mov    edi,0x10
    0x20ee858: mov    ecx,0x1fa
    0x20ee85d: mov    r8d,0x33
    0x20ee863: xor    r9d,r9d
    0x20ee866: mov    esi,eax
    0x20ee868: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ee86d: mov    rbx,rax
    0x20ee870: mov    rdi,rbx
    0x20ee873: call   1ee9760 <GameCore::AI::CityHasDistrictRequirement::DistrictTypeData::DistrictTypeData()@plt>
    0x20ee878: lea    rsi,[rip+0xe42309]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x20ee87f: lea    rdi,[rsp+0x10]
    0x20ee884: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x20ee889: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20ee88e: mov    rsi,QWORD PTR [rsp+0x10]
    0x20ee893: mov    rdx,QWORD PTR [rsp+0x18]
    0x20ee898: lea    rdi,[rsp+0x20]
    0x20ee89d: mov    r8d,0xffffffff
    0x20ee8a3: mov    rcx,rax
    0x20ee8a6: call   1f470e0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&, unsigned int) const@plt>
    0x20ee8ab: mov    DWORD PTR [rbx+0x8],eax
    0x20ee8ae: lea    rdi,[rsp+0x20]
    0x20ee8b3: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20ee8b8: mov    rax,rbx
    0x20ee8bb: add    rsp,0x40
    0x20ee8bf: pop    rbx
    0x20ee8c0: ret
    0x20ee8c1: mov    rbx,rax
    0x20ee8c4: mov    rdi,rsp
    0x20ee8c7: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x20ee8cc: mov    rdi,rbx
    0x20ee8cf: call   1f76d40 <_Unwind_Resume@plt>
    0x20ee8d4: mov    rbx,rax
    0x20ee8d7: lea    rdi,[rsp+0x20]
    0x20ee8dc: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x20ee8e1: mov    rdi,rbx
    0x20ee8e4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20ee820);
}

// XP2 pending 0x20ee8f0
bool CityHasDistrictRequirement::MeetsRequirement(GameCore::AI::GameModifierAnalysis & analysis, xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data, GameCore::AI::AiMapChanges & changes) const {
    /* XP2 assembly
    0x20ee8f0: push   rbp
    0x20ee8f1: push   r15
    0x20ee8f3: push   r14
    0x20ee8f5: push   rbx
    0x20ee8f6: push   rax
    0x20ee8f7: mov    rbx,rdx
    0x20ee8fa: mov    r14,rsi
    0x20ee8fd: xor    eax,eax
    0x20ee8ff: test   rbx,rbx
    0x20ee902: je     20ee9ab
    0x20ee908: mov    rdi,QWORD PTR [r14+0x70]
    0x20ee90c: test   rdi,rdi
    0x20ee90f: je     20ee9ab
    0x20ee915: mov    eax,DWORD PTR [rbx+0x8]
    0x20ee918: cmp    eax,0xffffffff
    0x20ee91b: je     20ee9a9
    0x20ee921: cmp    DWORD PTR [r14+0x1c],eax
    0x20ee925: je     20ee9a5
    0x20ee927: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x20ee92c: mov    esi,DWORD PTR [rbx+0x8]
    0x20ee92f: mov    edx,0x1
    0x20ee934: mov    ecx,0x1
    0x20ee939: mov    rdi,rax
    0x20ee93c: call   1fb9640 <GameCore::City::Districts::HasDistrict(GameCore::DistrictTypes, bool, bool) const@plt>
    0x20ee941: test   al,al
    0x20ee943: jne    20ee9a5
    0x20ee945: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20ee94a: mov    esi,DWORD PTR [rbx+0x8]
    0x20ee94d: mov    rdi,rax
    0x20ee950: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x20ee955: mov    rdi,rax
    0x20ee958: call   1f1cd30 <GameCore::Definition::District::GetReplacedByCollection() const@plt>
    0x20ee95d: mov    r15,rax
    0x20ee960: mov    rdi,r15
    0x20ee963: call   1f15e70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::begin() const@plt>
    0x20ee968: mov    rbx,rax
    0x20ee96b: mov    rdi,r15
    0x20ee96e: call   1fa0ca0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::end() const@plt>
    0x20ee973: mov    r15,rax
    0x20ee976: cmp    rbx,r15
    0x20ee979: je     20ee9a9
    0x20ee97b: nop    DWORD PTR [rax+rax*1+0x0]
    0x20ee980: mov    ebp,DWORD PTR [r14+0x1c]
    0x20ee984: mov    rdi,QWORD PTR [rbx]
    0x20ee987: call   1f0e730 <GameCore::Definition::DistrictReplace::GetReplacementDistrictReference() const@plt>
    0x20ee98c: mov    rdi,rax
    0x20ee98f: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20ee994: cmp    ebp,eax
    0x20ee996: je     20ee9a5
    0x20ee998: add    rbx,0x8
    0x20ee99c: xor    eax,eax
    0x20ee99e: cmp    r15,rbx
    0x20ee9a1: jne    20ee980
    0x20ee9a3: jmp    20ee9ab
    0x20ee9a5: mov    al,0x1
    0x20ee9a7: jmp    20ee9ab
    0x20ee9a9: xor    eax,eax
    0x20ee9ab: add    rsp,0x8
    0x20ee9af: pop    rbx
    0x20ee9b0: pop    r14
    0x20ee9b2: pop    r15
    0x20ee9b4: pop    rbp
    0x20ee9b5: ret
    */
    xp2::unimplemented(0x20ee8f0);
}

// XP2 pending 0x20ee9c0
xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> CityHasDistrictRequirement::clone(xp2::Type<"GameCore::AI::GameRequirementAnalysis::DataPtr"> data) const {
    /* XP2 assembly
    0x20ee9c0: push   r14
    0x20ee9c2: push   rbx
    0x20ee9c3: push   rax
    0x20ee9c4: mov    r14,rsi
    0x20ee9c7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ee9cc: lea    rdx,[rip+0xd25dc3]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ee9d3: mov    edi,0x10
    0x20ee9d8: mov    ecx,0x21b
    0x20ee9dd: mov    r8d,0x33
    0x20ee9e3: xor    r9d,r9d
    0x20ee9e6: mov    esi,eax
    0x20ee9e8: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ee9ed: mov    rbx,rax
    0x20ee9f0: mov    rdi,rbx
    0x20ee9f3: call   1ee9760 <GameCore::AI::CityHasDistrictRequirement::DistrictTypeData::DistrictTypeData()@plt>
    0x20ee9f8: mov    eax,DWORD PTR [r14+0x8]
    0x20ee9fc: mov    DWORD PTR [rbx+0x8],eax
    0x20ee9ff: mov    rax,rbx
    0x20eea02: add    rsp,0x8
    0x20eea06: pop    rbx
    0x20eea07: pop    r14
    0x20eea09: ret
    */
    xp2::unimplemented(0x20ee9c0);
}

// XP2 pending 0x20f3260
CityHasDistrictRequirement::DistrictTypeData::DistrictTypeData() {
    /* XP2 assembly
    0x20f3260: push   rbx
    0x20f3261: mov    rbx,rdi
    0x20f3264: call   1e48480 <GameCore::AI::GameRequirementAnalysis::AnalysisData::AnalysisData()@plt>
    0x20f3269: mov    rax,QWORD PTR [rip+0x1a25178]        # 3b183e8 <vtable for GameCore::AI::CityHasDistrictRequirement::DistrictTypeData+0x102c80>
    0x20f3270: add    rax,0x10
    0x20f3274: mov    QWORD PTR [rbx],rax
    0x20f3277: pop    rbx
    0x20f3278: ret
    */
    xp2::unimplemented(0x20f3260);
}

// XP2 pending 0x20f39c0
CityHasDistrictRequirement::DistrictTypeData::~DistrictTypeData() {
    /* XP2 assembly
    0x20f39c0: push   rbx
    0x20f39c1: mov    rbx,rdi
    0x20f39c4: call   1e244e0 <GameCore::AI::GameRequirementAnalysis::AnalysisData::~AnalysisData()@plt>
    0x20f39c9: mov    rdi,rbx
    0x20f39cc: pop    rbx
    0x20f39cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x20f39c0);
}

} // namespace xp2::GameCore::AI
