#include "GameCore/Analysis/Technology.hpp"

#include "GameCore/Player/Techs.hpp"
#include "BuildGraph.hpp"

#include <climits>
#include <stdexcept>

namespace GameCore::Analysis {

const Technology::TechGraph& Technology::Graph() const { return m_vTechGraph; }

// Linux XP2 RVA 0x21e39c0
Technology::~Technology() = default;

// Linux XP2 RVA 0x21e5240
Technology::Technology() = default;

// Linux XP2 RVA 0x21e5250
void Technology::Initialize() { BuildTechGraph(); }

// Linux XP2 RVA 0x21e5260
void Technology::BuildTechGraph() {
    if (!source) throw std::logic_error("analysis needs game Techs");
    BuildGraph(m_vTechGraph, *source, &Game::Techs::GetTechPrerequisites, &Game::Techs::GetTechCost);
}

// XP2 pending 0x21e5520
void Technology::FindFullResearchPath(GameCore::TechTypes target, TechPath & techPath) const {
    /* XP2 assembly
    0x21e5520: push   rbp
    0x21e5521: push   r15
    0x21e5523: push   r14
    0x21e5525: push   r13
    0x21e5527: push   r12
    0x21e5529: push   rbx
    0x21e552a: sub    rsp,0x48
    0x21e552e: mov    rbx,rdx
    0x21e5531: mov    r14,rdi
    0x21e5534: mov    DWORD PTR [rsp+0x8],esi
    0x21e5538: lea    rdi,[rsp+0x10]
    0x21e553d: call   1ec9360 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::Queue()@plt>
    0x21e5542: mov    edi,DWORD PTR [rsp+0x8]
    0x21e5546: call   1f8f060 <GameCore::Types::GetIndex(GameCore::TechTypes)@plt>
    0x21e554b: mov    DWORD PTR [rsp+0x8],eax
    0x21e554f: mov    rdi,rbx
    0x21e5552: call   1eeedd0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::clear()@plt>
    0x21e5557: lea    rdi,[rsp+0x10]
    0x21e555c: lea    rsi,[rsp+0x8]
    0x21e5561: call   1f74020 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::PushBack(GameCore::TechTypes const&)@plt>
    0x21e5566: lea    r15,[rsp+0x10]
    0x21e556b: lea    r13,[rsp+0xc]
    0x21e5570: mov    rdi,r15
    0x21e5573: call   1faac50 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::IsEmpty() const@plt>
    0x21e5578: test   al,al
    0x21e557a: jne    21e5658
    0x21e5580: mov    rdi,r15
    0x21e5583: call   1ee6c40 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::Front()@plt>
    0x21e5588: mov    ebp,DWORD PTR [rax]
    0x21e558a: mov    DWORD PTR [rsp+0x4],ebp
    0x21e558e: mov    rdi,r14
    0x21e5591: call   1e498a0 <eastl::vector<GameCore::Analysis::Technology::GraphSearchNode, eastl::allocator>::size() const@plt>
    0x21e5596: cmp    ebp,eax
    0x21e5598: jae    21e5658
    0x21e559e: mov    esi,DWORD PTR [rsp+0x4]
    0x21e55a2: mov    rdi,r14
    0x21e55a5: call   1e59d80 <eastl::vector<GameCore::Analysis::Technology::GraphSearchNode, eastl::allocator>::operator[](unsigned int) const@plt>
    0x21e55aa: mov    rbp,rax
    0x21e55ad: add    rbp,0x10
    0x21e55b1: mov    rdi,rbp
    0x21e55b4: call   1e9c8b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::size() const@plt>
    0x21e55b9: test   eax,eax
    0x21e55bb: je     21e55f2
    0x21e55bd: xor    r12d,r12d
    0x21e55c0: mov    rdi,rbp
    0x21e55c3: mov    esi,r12d
    0x21e55c6: call   1e86fb0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::operator[](unsigned int) const@plt>
    0x21e55cb: mov    eax,DWORD PTR [rax]
    0x21e55cd: mov    DWORD PTR [rsp+0xc],eax
    0x21e55d1: cmp    eax,0xffffffff
    0x21e55d4: je     21e55e1
    0x21e55d6: mov    rdi,r15
    0x21e55d9: mov    rsi,r13
    0x21e55dc: call   1f74020 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::PushBack(GameCore::TechTypes const&)@plt>
    0x21e55e1: add    r12d,0x1
    0x21e55e5: mov    rdi,rbp
    0x21e55e8: call   1e9c8b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::size() const@plt>
    0x21e55ed: cmp    r12d,eax
    0x21e55f0: jb     21e55c0
    0x21e55f2: mov    rdi,r15
    0x21e55f5: call   1f02430 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::PopFront()@plt>
    0x21e55fa: mov    rdi,rbx
    0x21e55fd: call   1e9c8b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::size() const@plt>
    0x21e5602: test   eax,eax
    0x21e5604: je     21e5646
    0x21e5606: xor    ebp,ebp
    0x21e5608: nop    DWORD PTR [rax+rax*1+0x0]
    0x21e5610: mov    rdi,rbx
    0x21e5613: mov    esi,ebp
    0x21e5615: call   1e3e000 <eastl::vector<GameCore::TechTypes, eastl::allocator>::operator[](unsigned int)@plt>
    0x21e561a: mov    eax,DWORD PTR [rax]
    0x21e561c: cmp    eax,DWORD PTR [rsp+0x4]
    0x21e5620: jne    21e5637
    0x21e5622: mov    rdi,rbx
    0x21e5625: mov    esi,ebp
    0x21e5627: call   1e3e000 <eastl::vector<GameCore::TechTypes, eastl::allocator>::operator[](unsigned int)@plt>
    0x21e562c: mov    rdi,rbx
    0x21e562f: mov    rsi,rax
    0x21e5632: call   1e621d0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::erase(GameCore::TechTypes*)@plt>
    0x21e5637: add    ebp,0x1
    0x21e563a: mov    rdi,rbx
    0x21e563d: call   1e9c8b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::size() const@plt>
    0x21e5642: cmp    ebp,eax
    0x21e5644: jb     21e5610
    0x21e5646: mov    rdi,rbx
    0x21e5649: lea    rsi,[rsp+0x4]
    0x21e564e: call   1f12240 <eastl::vector<GameCore::TechTypes, eastl::allocator>::push_back(GameCore::TechTypes const&)@plt>
    0x21e5653: jmp    21e5570
    0x21e5658: mov    rdi,rbx
    0x21e565b: call   1ecb150 <eastl::vector<GameCore::TechTypes, eastl::allocator>::begin()@plt>
    0x21e5660: mov    rbp,rax
    0x21e5663: mov    rdi,rbx
    0x21e5666: call   1e659a0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::end()@plt>
    0x21e566b: mov    rdi,rbp
    0x21e566e: mov    rsi,rax
    0x21e5671: call   1f3a560 <void eastl::reverse<GameCore::TechTypes*>(GameCore::TechTypes*, GameCore::TechTypes*)@plt>
    0x21e5676: lea    rdi,[rsp+0x10]
    0x21e567b: call   1f187e0 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::~Queue()@plt>
    0x21e5680: add    rsp,0x48
    0x21e5684: pop    rbx
    0x21e5685: pop    r12
    0x21e5687: pop    r13
    0x21e5689: pop    r14
    0x21e568b: pop    r15
    0x21e568d: pop    rbp
    0x21e568e: ret
    0x21e568f: jmp    21e5699
    0x21e5691: jmp    21e5699
    0x21e5693: jmp    21e5699
    0x21e5695: jmp    21e5699
    0x21e5697: jmp    21e5699
    0x21e5699: mov    rbx,rax
    0x21e569c: lea    rdi,[rsp+0x10]
    0x21e56a1: call   1f187e0 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::~Queue()@plt>
    0x21e56a6: mov    rdi,rbx
    0x21e56a9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e5520);
}

// XP2 pending 0x21e56b0
int Technology::ComputeScienceCost(const TechPath & techPath) const {
    /* XP2 assembly
    0x21e56b0: push   rbp
    0x21e56b1: push   r15
    0x21e56b3: push   r14
    0x21e56b5: push   rbx
    0x21e56b6: push   rax
    0x21e56b7: mov    rbp,rsi
    0x21e56ba: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x21e56bf: mov    r14,rax
    0x21e56c2: mov    rdi,rbp
    0x21e56c5: call   1e0ed30 <eastl::vector<GameCore::TechTypes, eastl::allocator>::begin() const@plt>
    0x21e56ca: mov    rbx,rax
    0x21e56cd: mov    rdi,rbp
    0x21e56d0: call   1f7d9b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::end() const@plt>
    0x21e56d5: mov    r15,rax
    0x21e56d8: xor    ebp,ebp
    0x21e56da: cmp    rbx,r15
    0x21e56dd: je     21e56fa
    0x21e56df: nop
    0x21e56e0: mov    esi,DWORD PTR [rbx]
    0x21e56e2: mov    edx,0x1
    0x21e56e7: mov    rdi,r14
    0x21e56ea: call   1f4cff0 <GameCore::Game::Techs::GetTechCost(GameCore::TechTypes, bool) const@plt>
    0x21e56ef: add    ebp,eax
    0x21e56f1: add    rbx,0x4
    0x21e56f5: cmp    r15,rbx
    0x21e56f8: jne    21e56e0
    0x21e56fa: mov    eax,ebp
    0x21e56fc: add    rsp,0x8
    0x21e5700: pop    rbx
    0x21e5701: pop    r14
    0x21e5703: pop    r15
    0x21e5705: pop    rbp
    0x21e5706: ret
    */
    xp2::unimplemented(0x21e56b0);
}

// Linux XP2 RVA 0x21e4060
Technology::GraphSearchNode::~GraphSearchNode() = default;

// Linux XP2 RVA 0x21e5710
Technology::GraphSearchNode::GraphSearchNode()
    : nodeID{-1}, previousNodeID{-1}, distanceCost(INT_MAX) {}

// Linux XP2 RVA 0x21e5730
Technology::GraphSearchNode::GraphSearchNode(GameCore::TechTypes id)
    : nodeID{id}, previousNodeID{-1}, distanceCost(INT_MAX) {}

// Linux XP2 RVA 0x21e6870
Technology::GraphSearchNode::GraphSearchNode(const Technology::GraphSearchNode &) = default;

// Linux XP2 RVA 0x21e6b80
Technology::GraphSearchNode::GraphSearchNode(Technology::GraphSearchNode &&) = default;

// Linux XP2 RVA 0x21e6bb0
Technology::GraphSearchNode & Technology::GraphSearchNode::operator=(const Technology::GraphSearchNode &) = default;

// Linux XP2 RVA 0x21e6f10
Technology::GraphSearchNode & Technology::GraphSearchNode::operator=(Technology::GraphSearchNode &&) = default;

} // namespace GameCore::Analysis
