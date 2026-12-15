#include "GameCore/AI/DistrictMatchesRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef380
GameRequirementAnalysis::DataPtr DistrictMatchesRequirement::InitializeData(const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    /* XP2 assembly
    0x20ef380: push   rbp
    0x20ef381: push   r15
    0x20ef383: push   r14
    0x20ef385: push   r13
    0x20ef387: push   r12
    0x20ef389: push   rbx
    0x20ef38a: sub    rsp,0x38
    0x20ef38e: mov    rbx,rsi
    0x20ef391: xorps  xmm0,xmm0
    0x20ef394: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20ef399: mov    QWORD PTR [rsp+0x20],0x0
    0x20ef3a2: lea    rbp,[rip+0xe417df]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x20ef3a9: mov    rdi,rbp
    0x20ef3ac: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20ef3b1: lea    r14,[rsp+0x10]
    0x20ef3b6: mov    rdi,r14
    0x20ef3b9: mov    rsi,rbp
    0x20ef3bc: mov    rdx,rax
    0x20ef3bf: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20ef3c4: mov    rdi,rbx
    0x20ef3c7: mov    rsi,r14
    0x20ef3ca: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20ef3cf: mov    QWORD PTR [rsp+0x8],rax
    0x20ef3d4: lea    rdi,[rsp+0x10]
    0x20ef3d9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ef3de: mov    rdi,rbx
    0x20ef3e1: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20ef3e6: cmp    QWORD PTR [rsp+0x8],rax
    0x20ef3eb: je     20ef49b
    0x20ef3f1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ef3f6: lea    rdx,[rip+0xd25399]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ef3fd: mov    edi,0x10
    0x20ef402: mov    ecx,0x34b
    0x20ef407: mov    r8d,0x33
    0x20ef40d: xor    r9d,r9d
    0x20ef410: mov    esi,eax
    0x20ef412: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ef417: mov    r14,rax
    0x20ef41a: mov    rdi,r14
    0x20ef41d: call   1e62f50 <GameCore::AI::DistrictMatchesRequirement::DistrictTypeData::DistrictTypeData()@plt>
    0x20ef422: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20ef427: mov    r15,rax
    0x20ef42a: mov    rdi,r15
    0x20ef42d: call   1f93850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin() const@plt>
    0x20ef432: mov    rbx,rax
    0x20ef435: mov    rdi,r15
    0x20ef438: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x20ef43d: mov    r12,rax
    0x20ef440: lea    rax,[rsp+0x8]
    0x20ef445: mov    QWORD PTR [rsp+0x10],rax
    0x20ef44a: cmp    rbx,r12
    0x20ef44d: je     20ef480
    0x20ef44f: lea    r13,[rsp+0x10]
    0x20ef454: lea    rbp,[rsp+0x30]
    0x20ef459: nop    DWORD PTR [rax+0x0]
    0x20ef460: mov    rax,QWORD PTR [rbx]
    0x20ef463: mov    QWORD PTR [rsp+0x30],rax
    0x20ef468: mov    rdi,r13
    0x20ef46b: mov    rsi,rbp
    0x20ef46e: call   20f2dc0 <GameCore::AI::DistrictMatchesRequirement::InitializeData(std::MSVC2012::unordered_map<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > > const&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&) const::$_10::operator()(GameCore::Definition::District const* const&) const>
    0x20ef473: test   al,al
    0x20ef475: jne    20ef480
    0x20ef477: add    rbx,0x8
    0x20ef47b: cmp    r12,rbx
    0x20ef47e: jne    20ef460
    0x20ef480: mov    rdi,r15
    0x20ef483: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x20ef488: cmp    rbx,rax
    0x20ef48b: je     20ef49e
    0x20ef48d: mov    rdi,QWORD PTR [rbx]
    0x20ef490: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20ef495: mov    DWORD PTR [r14+0x8],eax
    0x20ef499: jmp    20ef49e
    0x20ef49b: xor    r14d,r14d
    0x20ef49e: mov    rax,r14
    0x20ef4a1: add    rsp,0x38
    0x20ef4a5: pop    rbx
    0x20ef4a6: pop    r12
    0x20ef4a8: pop    r13
    0x20ef4aa: pop    r14
    0x20ef4ac: pop    r15
    0x20ef4ae: pop    rbp
    0x20ef4af: ret
    0x20ef4b0: mov    rbx,rax
    0x20ef4b3: lea    rdi,[rsp+0x10]
    0x20ef4b8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ef4bd: mov    rdi,rbx
    0x20ef4c0: call   1f76d40 <_Unwind_Resume@plt>
    */
    const auto found = arguments.find("DistrictType");
    if (found == arguments.end()) return nullptr;
    auto data = std::make_unique<DistrictTypeData>();
    data->m_district = DistrictTypes{-1};
    for (const auto& row : Definitions::GetDistrictDefinitions()) {
        if (found->second != row->GetDistrictType()) continue;
        data->m_district = DistrictTypes(row->GetCollectionIndex());
        break;
    }
    return data.release();
}

// Linux XP2 RVA 0x20ef4d0
bool DistrictMatchesRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (!data) return false;
    const auto district = analysis.DistrictInstance
        ? DistrictTypes(analysis.DistrictInstance->work.GetType()) : analysis.District;
    return district != DistrictTypes{-1} && district == static_cast<const DistrictTypeData*>(data)->m_district;
}

// Linux XP2 RVA 0x20ef500
GameRequirementAnalysis::DataPtr DistrictMatchesRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<DistrictTypeData>();
    copy->m_district = static_cast<const DistrictTypeData*>(data)->m_district;
    return copy.release();
}

// Linux XP2 RVA 0x20f3350
DistrictMatchesRequirement::DistrictTypeData::DistrictTypeData() = default;

// Linux XP2 RVA 0x20f3a60
DistrictMatchesRequirement::DistrictTypeData::~DistrictTypeData() = default;

} // namespace GameCore::AI
