#include "GameCore/Analysis/Civic.hpp"

#include "GameCore/Player/Culture.hpp"
#include "BuildGraph.hpp"

#include <climits>
#include <stdexcept>

namespace GameCore::Analysis {

const Civic::CivicGraph& Civic::Graph() const { return m_vCivicGraph; }

// Linux XP2 RVA 0x21df270
Civic::Civic() = default;

// Linux XP2 RVA 0x21df280
void Civic::Initialize() { BuildCivicGraph(); }

// Linux XP2 RVA 0x21df290
void Civic::BuildCivicGraph() {
    if (!source) throw std::logic_error("analysis needs game Culture");
    BuildGraph(m_vCivicGraph, *source, &Game::Culture::GetCivicPrerequisites, &Game::Culture::GetCivicCost);
}

// XP2 pending 0x21df550
void Civic::FindFullCulturePath(GameCore::CivicTypes target, CivicPath & civicPath) const {
    /* XP2 assembly
    0x21df550: push   rbp
    0x21df551: push   r15
    0x21df553: push   r14
    0x21df555: push   r13
    0x21df557: push   r12
    0x21df559: push   rbx
    0x21df55a: sub    rsp,0x48
    0x21df55e: mov    rbx,rdx
    0x21df561: mov    r14,rdi
    0x21df564: mov    DWORD PTR [rsp+0x8],esi
    0x21df568: lea    rdi,[rsp+0x10]
    0x21df56d: call   1fa07f0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::Queue()@plt>
    0x21df572: mov    edi,DWORD PTR [rsp+0x8]
    0x21df576: call   1ee13e0 <GameCore::Types::GetIndex(GameCore::CivicTypes)@plt>
    0x21df57b: mov    DWORD PTR [rsp+0x8],eax
    0x21df57f: mov    rdi,rbx
    0x21df582: call   1fb6d90 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::clear()@plt>
    0x21df587: lea    rdi,[rsp+0x10]
    0x21df58c: lea    rsi,[rsp+0x8]
    0x21df591: call   1e734d0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::PushBack(GameCore::CivicTypes const&)@plt>
    0x21df596: lea    r15,[rsp+0x10]
    0x21df59b: lea    r13,[rsp+0xc]
    0x21df5a0: mov    rdi,r15
    0x21df5a3: call   1e238b0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::IsEmpty() const@plt>
    0x21df5a8: test   al,al
    0x21df5aa: jne    21df688
    0x21df5b0: mov    rdi,r15
    0x21df5b3: call   1ed9b80 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::Front()@plt>
    0x21df5b8: mov    ebp,DWORD PTR [rax]
    0x21df5ba: mov    DWORD PTR [rsp+0x4],ebp
    0x21df5be: mov    rdi,r14
    0x21df5c1: call   1e4c350 <eastl::vector<GameCore::Analysis::Civic::GraphSearchNode, eastl::allocator>::size() const@plt>
    0x21df5c6: cmp    ebp,eax
    0x21df5c8: jae    21df688
    0x21df5ce: mov    esi,DWORD PTR [rsp+0x4]
    0x21df5d2: mov    rdi,r14
    0x21df5d5: call   1eae4c0 <eastl::vector<GameCore::Analysis::Civic::GraphSearchNode, eastl::allocator>::operator[](unsigned int) const@plt>
    0x21df5da: mov    rbp,rax
    0x21df5dd: add    rbp,0x10
    0x21df5e1: mov    rdi,rbp
    0x21df5e4: call   1ed7cd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::size() const@plt>
    0x21df5e9: test   eax,eax
    0x21df5eb: je     21df622
    0x21df5ed: xor    r12d,r12d
    0x21df5f0: mov    rdi,rbp
    0x21df5f3: mov    esi,r12d
    0x21df5f6: call   1f00850 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::operator[](unsigned int) const@plt>
    0x21df5fb: mov    eax,DWORD PTR [rax]
    0x21df5fd: mov    DWORD PTR [rsp+0xc],eax
    0x21df601: cmp    eax,0xffffffff
    0x21df604: je     21df611
    0x21df606: mov    rdi,r15
    0x21df609: mov    rsi,r13
    0x21df60c: call   1e734d0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::PushBack(GameCore::CivicTypes const&)@plt>
    0x21df611: add    r12d,0x1
    0x21df615: mov    rdi,rbp
    0x21df618: call   1ed7cd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::size() const@plt>
    0x21df61d: cmp    r12d,eax
    0x21df620: jb     21df5f0
    0x21df622: mov    rdi,r15
    0x21df625: call   1e48760 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::PopFront()@plt>
    0x21df62a: mov    rdi,rbx
    0x21df62d: call   1ed7cd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::size() const@plt>
    0x21df632: test   eax,eax
    0x21df634: je     21df676
    0x21df636: xor    ebp,ebp
    0x21df638: nop    DWORD PTR [rax+rax*1+0x0]
    0x21df640: mov    rdi,rbx
    0x21df643: mov    esi,ebp
    0x21df645: call   1fb1b50 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::operator[](unsigned int)@plt>
    0x21df64a: mov    eax,DWORD PTR [rax]
    0x21df64c: cmp    eax,DWORD PTR [rsp+0x4]
    0x21df650: jne    21df667
    0x21df652: mov    rdi,rbx
    0x21df655: mov    esi,ebp
    0x21df657: call   1fb1b50 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::operator[](unsigned int)@plt>
    0x21df65c: mov    rdi,rbx
    0x21df65f: mov    rsi,rax
    0x21df662: call   1ef8870 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::erase(GameCore::CivicTypes*)@plt>
    0x21df667: add    ebp,0x1
    0x21df66a: mov    rdi,rbx
    0x21df66d: call   1ed7cd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::size() const@plt>
    0x21df672: cmp    ebp,eax
    0x21df674: jb     21df640
    0x21df676: mov    rdi,rbx
    0x21df679: lea    rsi,[rsp+0x4]
    0x21df67e: call   1fad650 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::push_back(GameCore::CivicTypes const&)@plt>
    0x21df683: jmp    21df5a0
    0x21df688: mov    rdi,rbx
    0x21df68b: call   1f56650 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::begin()@plt>
    0x21df690: mov    rbp,rax
    0x21df693: mov    rdi,rbx
    0x21df696: call   1e31c60 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::end()@plt>
    0x21df69b: mov    rdi,rbp
    0x21df69e: mov    rsi,rax
    0x21df6a1: call   1ed8120 <void eastl::reverse<GameCore::CivicTypes*>(GameCore::CivicTypes*, GameCore::CivicTypes*)@plt>
    0x21df6a6: lea    rdi,[rsp+0x10]
    0x21df6ab: call   1f5c3e0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::~Queue()@plt>
    0x21df6b0: add    rsp,0x48
    0x21df6b4: pop    rbx
    0x21df6b5: pop    r12
    0x21df6b7: pop    r13
    0x21df6b9: pop    r14
    0x21df6bb: pop    r15
    0x21df6bd: pop    rbp
    0x21df6be: ret
    0x21df6bf: jmp    21df6c9
    0x21df6c1: jmp    21df6c9
    0x21df6c3: jmp    21df6c9
    0x21df6c5: jmp    21df6c9
    0x21df6c7: jmp    21df6c9
    0x21df6c9: mov    rbx,rax
    0x21df6cc: lea    rdi,[rsp+0x10]
    0x21df6d1: call   1f5c3e0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::~Queue()@plt>
    0x21df6d6: mov    rdi,rbx
    0x21df6d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21df550);
}

// XP2 pending 0x21df6e0
int Civic::ComputeCultureCost(const CivicPath & civicPath) const {
    /* XP2 assembly
    0x21df6e0: push   rbp
    0x21df6e1: push   r15
    0x21df6e3: push   r14
    0x21df6e5: push   rbx
    0x21df6e6: push   rax
    0x21df6e7: mov    rbp,rsi
    0x21df6ea: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x21df6ef: mov    r14,rax
    0x21df6f2: mov    rdi,rbp
    0x21df6f5: call   1e6c440 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::begin() const@plt>
    0x21df6fa: mov    rbx,rax
    0x21df6fd: mov    rdi,rbp
    0x21df700: call   1f493c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::end() const@plt>
    0x21df705: mov    r15,rax
    0x21df708: xor    ebp,ebp
    0x21df70a: cmp    rbx,r15
    0x21df70d: je     21df72a
    0x21df70f: nop
    0x21df710: mov    esi,DWORD PTR [rbx]
    0x21df712: mov    edx,0x1
    0x21df717: mov    rdi,r14
    0x21df71a: call   1ed4bd0 <GameCore::Game::Culture::GetCivicCost(GameCore::CivicTypes, bool) const@plt>
    0x21df71f: add    ebp,eax
    0x21df721: add    rbx,0x4
    0x21df725: cmp    r15,rbx
    0x21df728: jne    21df710
    0x21df72a: mov    eax,ebp
    0x21df72c: add    rsp,0x8
    0x21df730: pop    rbx
    0x21df731: pop    r14
    0x21df733: pop    r15
    0x21df735: pop    rbp
    0x21df736: ret
    */
    xp2::unimplemented(0x21df6e0);
}

// Linux XP2 RVA 0x21e39b0
Civic::~Civic() = default;

// Linux XP2 RVA 0x21df740
Civic::GraphSearchNode::GraphSearchNode()
    : nodeID{-1}, previousNodeID{-1}, distanceCost(INT_MAX) {}

// Linux XP2 RVA 0x21df760
Civic::GraphSearchNode::GraphSearchNode(GameCore::CivicTypes id)
    : nodeID{id}, previousNodeID{-1}, distanceCost(INT_MAX) {}

// Linux XP2 RVA 0x21e0040
Civic::GraphSearchNode::~GraphSearchNode() = default;

// Linux XP2 RVA 0x21e0720
Civic::GraphSearchNode::GraphSearchNode(const Civic::GraphSearchNode &) = default;

// Linux XP2 RVA 0x21e0a30
Civic::GraphSearchNode::GraphSearchNode(Civic::GraphSearchNode &&) = default;

// Linux XP2 RVA 0x21e0a60
Civic::GraphSearchNode & Civic::GraphSearchNode::operator=(const Civic::GraphSearchNode &) = default;

// Linux XP2 RVA 0x21e0dc0
Civic::GraphSearchNode & Civic::GraphSearchNode::operator=(Civic::GraphSearchNode &&) = default;

} // namespace GameCore::Analysis
