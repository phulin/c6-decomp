#include "GameCore/AI/PlotAdjacentToDistrictRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Simulation/PlotRequirements.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20ed790
GameRequirementAnalysis::DataPtr PlotAdjacentToDistrictRequirement::InitializeData(const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    /* XP2 assembly
    0x20ed790: push   rbp
    0x20ed791: push   r15
    0x20ed793: push   r14
    0x20ed795: push   r13
    0x20ed797: push   r12
    0x20ed799: push   rbx
    0x20ed79a: sub    rsp,0x38
    0x20ed79e: mov    rbx,rsi
    0x20ed7a1: xorps  xmm0,xmm0
    0x20ed7a4: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x20ed7a9: mov    QWORD PTR [rsp+0x20],0x0
    0x20ed7b2: lea    rbp,[rip+0xe433cf]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x20ed7b9: mov    rdi,rbp
    0x20ed7bc: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x20ed7c1: lea    r14,[rsp+0x10]
    0x20ed7c6: mov    rdi,r14
    0x20ed7c9: mov    rsi,rbp
    0x20ed7cc: mov    rdx,rax
    0x20ed7cf: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x20ed7d4: mov    rdi,rbx
    0x20ed7d7: mov    rsi,r14
    0x20ed7da: call   1e46080 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::find(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x20ed7df: mov    QWORD PTR [rsp+0x8],rax
    0x20ed7e4: lea    rdi,[rsp+0x10]
    0x20ed7e9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ed7ee: mov    rdi,rbx
    0x20ed7f1: call   1f8c740 <std::MSVC2012::Detail::_Hash<std::MSVC2012::Detail::_Umap_traits<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::Detail::_Uhash_compare<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >, false> >::end() const@plt>
    0x20ed7f6: cmp    QWORD PTR [rsp+0x8],rax
    0x20ed7fb: je     20ed8ab
    0x20ed801: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x20ed806: lea    rdx,[rip+0xd26f89]        # 2e14796 <std::__1::piecewise_construct+0x1>
    0x20ed80d: mov    edi,0x10
    0x20ed812: mov    ecx,0x82
    0x20ed817: mov    r8d,0x33
    0x20ed81d: xor    r9d,r9d
    0x20ed820: mov    esi,eax
    0x20ed822: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x20ed827: mov    r14,rax
    0x20ed82a: mov    rdi,r14
    0x20ed82d: call   1ec9e80 <GameCore::AI::PlotAdjacentToDistrictRequirement::AdjacentDistrictData::AdjacentDistrictData()@plt>
    0x20ed832: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x20ed837: mov    r15,rax
    0x20ed83a: mov    rdi,r15
    0x20ed83d: call   1f93850 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::begin() const@plt>
    0x20ed842: mov    rbx,rax
    0x20ed845: mov    rdi,r15
    0x20ed848: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x20ed84d: mov    r12,rax
    0x20ed850: lea    rax,[rsp+0x8]
    0x20ed855: mov    QWORD PTR [rsp+0x10],rax
    0x20ed85a: cmp    rbx,r12
    0x20ed85d: je     20ed890
    0x20ed85f: lea    r13,[rsp+0x10]
    0x20ed864: lea    rbp,[rsp+0x30]
    0x20ed869: nop    DWORD PTR [rax+0x0]
    0x20ed870: mov    rax,QWORD PTR [rbx]
    0x20ed873: mov    QWORD PTR [rsp+0x30],rax
    0x20ed878: mov    rdi,r13
    0x20ed87b: mov    rsi,rbp
    0x20ed87e: call   20f2470 <GameCore::AI::PlotAdjacentToDistrictRequirement::InitializeData(std::MSVC2012::unordered_map<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::MSVC2012::hash<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::equal_to<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::allocator<std::__1::pair<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > > const&, std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&) const::$_0::operator()(GameCore::Definition::District const* const&) const>
    0x20ed883: test   al,al
    0x20ed885: jne    20ed890
    0x20ed887: add    rbx,0x8
    0x20ed88b: cmp    r12,rbx
    0x20ed88e: jne    20ed870
    0x20ed890: mov    rdi,r15
    0x20ed893: call   1ea9e00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::end() const@plt>
    0x20ed898: cmp    rbx,rax
    0x20ed89b: je     20ed8ae
    0x20ed89d: mov    rdi,QWORD PTR [rbx]
    0x20ed8a0: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x20ed8a5: mov    DWORD PTR [r14+0x8],eax
    0x20ed8a9: jmp    20ed8ae
    0x20ed8ab: xor    r14d,r14d
    0x20ed8ae: mov    rax,r14
    0x20ed8b1: add    rsp,0x38
    0x20ed8b5: pop    rbx
    0x20ed8b6: pop    r12
    0x20ed8b8: pop    r13
    0x20ed8ba: pop    r14
    0x20ed8bc: pop    r15
    0x20ed8be: pop    rbp
    0x20ed8bf: ret
    0x20ed8c0: mov    rbx,rax
    0x20ed8c3: lea    rdi,[rsp+0x10]
    0x20ed8c8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x20ed8cd: mov    rdi,rbx
    0x20ed8d0: call   1f76d40 <_Unwind_Resume@plt>
    */
    const auto found = arguments.find("DistrictType");
    if (found == arguments.end()) return nullptr;
    auto data = std::make_unique<AdjacentDistrictData>();
    // Linux XP2 RVA 0x20f2470
    const auto matches = [&found](const Definition::District* const& row) {
        return found->second == row->GetDistrictType();
    };
    for (const auto& row : Definitions::GetDistrictDefinitions()) {
        if (!matches(row.get())) continue;
        data->m_district = DistrictTypes(row->GetCollectionIndex());
        return data.release();
    }
    // XP2 leaves the field unwritten on an unknown type. Fail closed.
    data->m_district = DistrictTypes{-1};
    return data.release();
}

// Linux XP2 RVA 0x20ed8e0
bool PlotAdjacentToDistrictRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges& changes) const {
    const auto* data = static_cast<const AdjacentDistrictData*>(baseData);
    if (!data || data->m_district == DistrictTypes{-1}) return false;
    bool matched = false;
    Simulation::PlotRequirements::VisitAdjacent(analysis.Plot,
        // Linux XP2 RVA 0x20f25b0
        [&matched, &changes, data](const Map::Plot::Instance* plot) {
            const auto proposal = std::find_if(changes.begin(), changes.end(),
                // Linux XP2 RVA 0x20f2650
                [plot](const AiMapChange& change) { return change.PlotIndex == plot->plot.index; });
            matched |= proposal != changes.end() && proposal->AddedDistrict == data->m_district;
            matched |= plot->GetDistrictType() == int(data->m_district);
        });
    return matched;
}

// Linux XP2 RVA 0x20ed9d0
GameRequirementAnalysis::DataPtr PlotAdjacentToDistrictRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<AdjacentDistrictData>();
    copy->m_district = static_cast<const AdjacentDistrictData*>(data)->m_district;
    return copy.release();
}

// Linux XP2 RVA 0x20f3170
PlotAdjacentToDistrictRequirement::AdjacentDistrictData::AdjacentDistrictData() = default;

// Linux XP2 RVA 0x20f38c0
PlotAdjacentToDistrictRequirement::AdjacentDistrictData::~AdjacentDistrictData() = default;

} // namespace GameCore::AI
