// XP2 GameCore::Utilities::Queue
// Original specialization sites, retained for comparison with the shared template.

// GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::RemoveByValue(GameCore::CivicTypes const&)
// src/c6/civics/civics.cpp
// // Linux XP2 RVA 0x2a80560
// void detail::RemoveByValue(std::vector<CivicId>& queue, CivicId id) {
//     const auto found = std::ranges::find(queue, id);
//     if (found != queue.end()) queue.erase(found);
// }

// GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::Remove(GameCore::Utilities::Queue<GameCore::CivicTypes, 4> const&)
// src/c6/civics/civics.cpp
// // Linux XP2 RVA 0x2a80730
// void detail::Remove(std::vector<CivicId>& queue, std::span<const CivicId> other) {
//     for (const auto id : other) std::erase(queue, id);
// }

// GameCore::Utilities::Queue<GameCore::TechTypes, 4>::RemoveByValue(GameCore::TechTypes const&)
// src/c6/research/research.cpp
// // Linux XP2 RVA 0x2b8e360
// void detail::RemoveByValue(std::vector<TechId>& queue, TechId id) {
//     const auto found = std::ranges::find(queue, id);
//     if (found != queue.end()) queue.erase(found);
// }

// GameCore::Utilities::Queue<GameCore::TechTypes, 4>::Remove(GameCore::Utilities::Queue<GameCore::TechTypes, 4> const&)
// src/c6/research/research.cpp
// // Linux XP2 RVA 0x2b8e530
// void detail::Remove(std::vector<TechId>& queue, std::span<const TechId> other) {
//     for (const auto id : other) std::erase(queue, id);
// }

// GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::GetSize() const
// src/c6/skip_turn/skip_turn.cpp
// // Linux XP2 RVA 0x2702f00
// std::uint32_t GetSize(const std::vector<Node>& nodes) {
//     return static_cast<std::uint32_t>(nodes.size());
// }

// GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::IsEmpty() const
// src/c6/skip_turn/skip_turn.cpp
// // Linux XP2 RVA 0x2704a40
// bool IsEmpty(const std::vector<Node>& nodes) {
//     return nodes.empty();
// }

// GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Front() const
// src/c6/skip_turn/skip_turn.cpp
// // Linux XP2 RVA 0x2af4a10
// const Node* Front(const std::vector<Node>& nodes) {
//     return nodes.empty() ? nullptr : &nodes.front();
// }

// GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::PopFront()
// src/c6/spy_operations.cpp
// // Linux XP2 RVA 0x2bea220
// void PopFront(std::vector<ops::Node>& queue) {
//     if (queue.size() < 2) queue.clear();
//     else queue.erase(queue.begin());
// }

// GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::GetAt(unsigned int) const
// src/c6/unit_operations/unit_operations.cpp
// // Linux XP2 RVA 0x2da1050
// const Node* Operations::GetAt(std::uint32_t index) const {
//     return index < queue.size() ? &queue[index] : nullptr;
// }

// GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::PushBack(GameCore::Unit::Operations::Node const&)
// src/c6/skip_turn/skip_turn.cpp
// // Linux XP2 RVA 0x2da3140
// void PushBack(std::vector<Node>& nodes, const Node& node) {
//     nodes.push_back(node);
// }

// GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Front()
// src/c6/skip_turn/skip_turn.cpp
// // Linux XP2 RVA 0x2da3150
// Node* Front(std::vector<Node>& nodes) {
//     return nodes.empty() ? nullptr : &nodes.front();
// }

// GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Remove(GameCore::Unit::Operations::Node const*)
// src/c6/skip_turn/skip_turn.cpp
// // Linux XP2 RVA 0x2da3170
// void Remove(std::vector<Node>& nodes, const Node* slot) {
//     const auto found = std::find_if(nodes.begin(), nodes.end(),
//         [slot](const Node& node) { return &node == slot; });
//     if (found != nodes.end()) nodes.erase(found);
// }

// GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::PushFront(GameCore::Unit::Operations::Node const&)
// src/c6/skip_turn/skip_turn.cpp
// // Linux XP2 RVA 0x2dba400
// void PushFront(std::vector<Node>& nodes, const Node& node) {
//     nodes.insert(nodes.begin(), node);
// }

#include "GameCore/Utilities/specializations/Queue.hpp"

namespace GameCore::Utilities {

// XP2 pending 0x1fe6b90
bool Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">>::IsEmpty() const {
    /* XP2 assembly
    0x1fe6b90: push   rax
    0x1fe6b91: call   1eb2890 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::size() const@plt>
    0x1fe6b96: test   eax,eax
    0x1fe6b98: sete   al
    0x1fe6b9b: pop    rcx
    0x1fe6b9c: ret
    */
    xp2::unimplemented(0x1fe6b90);
}

// XP2 pending 0x1fe6ef0
GameCore::City::BuildQueueNode * Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">>::Front() {
    /* XP2 assembly
    0x1fe6ef0: push   rbx
    0x1fe6ef1: mov    rbx,rdi
    0x1fe6ef4: call   1eb2890 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::size() const@plt>
    0x1fe6ef9: test   eax,eax
    0x1fe6efb: je     1fe6f07
    0x1fe6efd: mov    rdi,rbx
    0x1fe6f00: call   1f65850 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::front()@plt>
    0x1fe6f05: pop    rbx
    0x1fe6f06: ret
    0x1fe6f07: xor    eax,eax
    0x1fe6f09: pop    rbx
    0x1fe6f0a: ret
    */
    xp2::unimplemented(0x1fe6ef0);
}

// XP2 pending 0x1fe71d0
const GameCore::City::BuildQueueNode * Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">>::Front() const {
    /* XP2 assembly
    0x1fe71d0: push   rbx
    0x1fe71d1: mov    rbx,rdi
    0x1fe71d4: call   1eb2890 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::size() const@plt>
    0x1fe71d9: test   eax,eax
    0x1fe71db: je     1fe71e7
    0x1fe71dd: mov    rdi,rbx
    0x1fe71e0: call   1f6b740 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::front() const@plt>
    0x1fe71e5: pop    rbx
    0x1fe71e6: ret
    0x1fe71e7: xor    eax,eax
    0x1fe71e9: pop    rbx
    0x1fe71ea: ret
    */
    xp2::unimplemented(0x1fe71d0);
}

// XP2 pending 0x270baf0
unsigned int Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">>::GetSize() const {
    /* XP2 assembly
    0x270baf0: jmp    1eb2890 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x270baf0);
}

// XP2 pending 0x270bb00
const GameCore::City::BuildQueueNode * Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">>::GetAt(unsigned int uiIndex) const {
    /* XP2 assembly
    0x270bb00: push   rbp
    0x270bb01: push   rbx
    0x270bb02: push   rax
    0x270bb03: mov    ebp,esi
    0x270bb05: mov    rbx,rdi
    0x270bb08: call   1eb2890 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::size() const@plt>
    0x270bb0d: cmp    eax,ebp
    0x270bb0f: jbe    270bb1d
    0x270bb11: mov    esi,ebp
    0x270bb13: mov    rdi,rbx
    0x270bb16: call   1f745e0 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::operator[](unsigned long) const@plt>
    0x270bb1b: jmp    270bb1f
    0x270bb1d: xor    eax,eax
    0x270bb1f: add    rsp,0x8
    0x270bb23: pop    rbx
    0x270bb24: pop    rbp
    0x270bb25: ret
    */
    xp2::unimplemented(0x270bb00);
}

// XP2 pending 0x270bbd0
Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">>::Queue() {
    /* XP2 assembly
    0x270bbd0: jmp    1f8de50 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x270bbd0);
}

// XP2 pending 0x270bcb0
Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">> & Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">>::operator=(const Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">> &) {
    /* XP2 assembly
    0x270bcb0: push   rbx
    0x270bcb1: mov    rbx,rdi
    0x270bcb4: call   1f0e210 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::operator=(Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> > const&)@plt>
    0x270bcb9: mov    rax,rbx
    0x270bcbc: pop    rbx
    0x270bcbd: ret
    */
    xp2::unimplemented(0x270bcb0);
}

// XP2 pending 0x270d590
Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">>::~Queue() {
    /* XP2 assembly
    0x270d590: jmp    1fb16f0 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x270d590);
}

// XP2 pending 0x285ed30
void Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">>::PushBack(const GameCore::City::BuildQueueNode & kNode) {
    /* XP2 assembly
    0x285ed30: jmp    1e745b0 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::push_back(GameCore::City::BuildQueueNode const&)@plt>
    */
    xp2::unimplemented(0x285ed30);
}

// XP2 pending 0x285f3d0
void Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">>::PopFront() {
    /* XP2 assembly
    0x285f3d0: push   r15
    0x285f3d2: push   r14
    0x285f3d4: push   r13
    0x285f3d6: push   r12
    0x285f3d8: push   rbx
    0x285f3d9: mov    r15,rdi
    0x285f3dc: call   1eb2890 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::size() const@plt>
    0x285f3e1: mov    r14d,eax
    0x285f3e4: cmp    r14d,0x2
    0x285f3e8: jb     285f431
    0x285f3ea: add    r14d,0xffffffff
    0x285f3ee: xor    ebx,ebx
    0x285f3f0: lea    r12,[rbx+0x1]
    0x285f3f4: mov    rdi,r15
    0x285f3f7: mov    rsi,r12
    0x285f3fa: call   1e65670 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x285f3ff: mov    r13,rax
    0x285f402: mov    rdi,r15
    0x285f405: mov    rsi,rbx
    0x285f408: call   1e65670 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x285f40d: mov    rdi,rax
    0x285f410: mov    rsi,r13
    0x285f413: call   1e16990 <GameCore::City::BuildQueueNode::operator=(GameCore::City::BuildQueueNode&&)@plt>
    0x285f418: mov    rbx,r12
    0x285f41b: cmp    r14,r12
    0x285f41e: jne    285f3f0
    0x285f420: mov    rdi,r15
    0x285f423: pop    rbx
    0x285f424: pop    r12
    0x285f426: pop    r13
    0x285f428: pop    r14
    0x285f42a: pop    r15
    0x285f42c: jmp    1e7c1f0 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::pop_back()@plt>
    0x285f431: mov    rdi,r15
    0x285f434: pop    rbx
    0x285f435: pop    r12
    0x285f437: pop    r13
    0x285f439: pop    r14
    0x285f43b: pop    r15
    0x285f43d: jmp    1f4e770 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::clear()@plt>
    */
    xp2::unimplemented(0x285f3d0);
}

// XP2 pending 0x285f460
void Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">>::PushFront(const GameCore::City::BuildQueueNode & kNode) {
    /* XP2 assembly
    0x285f460: push   r15
    0x285f462: push   r14
    0x285f464: push   r13
    0x285f466: push   r12
    0x285f468: push   rbx
    0x285f469: mov    r14,rsi
    0x285f46c: mov    r15,rdi
    0x285f46f: call   1eb2890 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::size() const@plt>
    0x285f474: mov    r12d,eax
    0x285f477: test   r12d,r12d
    0x285f47a: je     285f4de
    0x285f47c: mov    rdi,r15
    0x285f47f: call   1e89d30 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::push_back()@plt>
    0x285f484: mov    ebx,r12d
    0x285f487: add    r12d,0xffffffff
    0x285f48b: nop    DWORD PTR [rax+rax*1+0x0]
    0x285f490: mov    rdi,r15
    0x285f493: mov    rsi,r12
    0x285f496: call   1e65670 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x285f49b: mov    r13,rax
    0x285f49e: mov    rdi,r15
    0x285f4a1: mov    rsi,rbx
    0x285f4a4: call   1e65670 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x285f4a9: mov    rdi,rax
    0x285f4ac: mov    rsi,r13
    0x285f4af: call   1e16990 <GameCore::City::BuildQueueNode::operator=(GameCore::City::BuildQueueNode&&)@plt>
    0x285f4b4: add    rbx,0xffffffffffffffff
    0x285f4b8: add    r12,0xffffffffffffffff
    0x285f4bc: test   ebx,ebx
    0x285f4be: jne    285f490
    0x285f4c0: xor    esi,esi
    0x285f4c2: mov    rdi,r15
    0x285f4c5: call   1e65670 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x285f4ca: mov    rdi,rax
    0x285f4cd: mov    rsi,r14
    0x285f4d0: pop    rbx
    0x285f4d1: pop    r12
    0x285f4d3: pop    r13
    0x285f4d5: pop    r14
    0x285f4d7: pop    r15
    0x285f4d9: jmp    1e0af30 <GameCore::City::BuildQueueNode::operator=(GameCore::City::BuildQueueNode const&)@plt>
    0x285f4de: mov    rdi,r15
    0x285f4e1: mov    rsi,r14
    0x285f4e4: pop    rbx
    0x285f4e5: pop    r12
    0x285f4e7: pop    r13
    0x285f4e9: pop    r14
    0x285f4eb: pop    r15
    0x285f4ed: jmp    1e745b0 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::push_back(GameCore::City::BuildQueueNode const&)@plt>
    */
    xp2::unimplemented(0x285f460);
}

// XP2 pending 0x285f500
void Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">>::Clear() {
    /* XP2 assembly
    0x285f500: jmp    1f4e770 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::clear()@plt>
    */
    xp2::unimplemented(0x285f500);
}

// XP2 pending 0x285fea0
void Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">>::InsertAt(unsigned int uiLocation, const GameCore::City::BuildQueueNode & kNode) {
    /* XP2 assembly
    0x285fea0: push   rbp
    0x285fea1: push   r15
    0x285fea3: push   r14
    0x285fea5: push   r13
    0x285fea7: push   r12
    0x285fea9: push   rbx
    0x285feaa: push   rax
    0x285feab: mov    r14,rdx
    0x285feae: mov    r15d,esi
    0x285feb1: mov    r12,rdi
    0x285feb4: call   1eb2890 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::size() const@plt>
    0x285feb9: mov    ebp,eax
    0x285febb: test   ebp,ebp
    0x285febd: je     285ff31
    0x285febf: cmp    ebp,r15d
    0x285fec2: jbe    285ff31
    0x285fec4: mov    rdi,r12
    0x285fec7: call   1e89d30 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::push_back()@plt>
    0x285fecc: cmp    ebp,r15d
    0x285fecf: je     285ff0d
    0x285fed1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285fee0: lea    ebx,[rbp-0x1]
    0x285fee3: mov    rdi,r12
    0x285fee6: mov    rsi,rbx
    0x285fee9: call   1e65670 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x285feee: mov    r13,rax
    0x285fef1: mov    esi,ebp
    0x285fef3: mov    rdi,r12
    0x285fef6: call   1e65670 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x285fefb: mov    rdi,rax
    0x285fefe: mov    rsi,r13
    0x285ff01: call   1e16990 <GameCore::City::BuildQueueNode::operator=(GameCore::City::BuildQueueNode&&)@plt>
    0x285ff06: mov    ebp,ebx
    0x285ff08: cmp    r15d,ebx
    0x285ff0b: jne    285fee0
    0x285ff0d: mov    esi,r15d
    0x285ff10: mov    rdi,r12
    0x285ff13: call   1e65670 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x285ff18: mov    rdi,rax
    0x285ff1b: mov    rsi,r14
    0x285ff1e: add    rsp,0x8
    0x285ff22: pop    rbx
    0x285ff23: pop    r12
    0x285ff25: pop    r13
    0x285ff27: pop    r14
    0x285ff29: pop    r15
    0x285ff2b: pop    rbp
    0x285ff2c: jmp    1e0af30 <GameCore::City::BuildQueueNode::operator=(GameCore::City::BuildQueueNode const&)@plt>
    0x285ff31: mov    rdi,r12
    0x285ff34: mov    rsi,r14
    0x285ff37: add    rsp,0x8
    0x285ff3b: pop    rbx
    0x285ff3c: pop    r12
    0x285ff3e: pop    r13
    0x285ff40: pop    r14
    0x285ff42: pop    r15
    0x285ff44: pop    rbp
    0x285ff45: jmp    1e745b0 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::push_back(GameCore::City::BuildQueueNode const&)@plt>
    */
    xp2::unimplemented(0x285fea0);
}

// XP2 pending 0x285ff50
bool Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">>::Swap(unsigned int uiLocation1, unsigned int uiLocation2) {
    /* XP2 assembly
    0x285ff50: push   rbp
    0x285ff51: push   r15
    0x285ff53: push   r14
    0x285ff55: push   r12
    0x285ff57: push   rbx
    0x285ff58: sub    rsp,0x40
    0x285ff5c: mov    ebp,edx
    0x285ff5e: mov    ebx,esi
    0x285ff60: mov    r15,rdi
    0x285ff63: call   1eb2890 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::size() const@plt>
    0x285ff68: mov    ecx,eax
    0x285ff6a: xor    eax,eax
    0x285ff6c: cmp    ecx,ebp
    0x285ff6e: jbe    285ffe3
    0x285ff70: cmp    ebx,ebp
    0x285ff72: je     285ffe3
    0x285ff74: cmp    ecx,ebx
    0x285ff76: jbe    285ffe3
    0x285ff78: lea    r14,[rsp+0x8]
    0x285ff7d: mov    rdi,r14
    0x285ff80: call   1e691c0 <GameCore::City::BuildQueueNode::BuildQueueNode()@plt>
    0x285ff85: mov    ebx,ebx
    0x285ff87: mov    rdi,r15
    0x285ff8a: mov    rsi,rbx
    0x285ff8d: call   1e65670 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x285ff92: mov    rdi,r14
    0x285ff95: mov    rsi,rax
    0x285ff98: call   1e16990 <GameCore::City::BuildQueueNode::operator=(GameCore::City::BuildQueueNode&&)@plt>
    0x285ff9d: mov    ebp,ebp
    0x285ff9f: mov    rdi,r15
    0x285ffa2: mov    rsi,rbp
    0x285ffa5: call   1e65670 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x285ffaa: mov    r12,rax
    0x285ffad: mov    rdi,r15
    0x285ffb0: mov    rsi,rbx
    0x285ffb3: call   1e65670 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x285ffb8: mov    rdi,rax
    0x285ffbb: mov    rsi,r12
    0x285ffbe: call   1e16990 <GameCore::City::BuildQueueNode::operator=(GameCore::City::BuildQueueNode&&)@plt>
    0x285ffc3: mov    rdi,r15
    0x285ffc6: mov    rsi,rbp
    0x285ffc9: call   1e65670 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x285ffce: mov    rdi,rax
    0x285ffd1: mov    rsi,r14
    0x285ffd4: call   1e16990 <GameCore::City::BuildQueueNode::operator=(GameCore::City::BuildQueueNode&&)@plt>
    0x285ffd9: mov    rdi,r14
    0x285ffdc: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x285ffe1: mov    al,0x1
    0x285ffe3: add    rsp,0x40
    0x285ffe7: pop    rbx
    0x285ffe8: pop    r12
    0x285ffea: pop    r14
    0x285ffec: pop    r15
    0x285ffee: pop    rbp
    0x285ffef: ret
    */
    xp2::unimplemented(0x285ff50);
}

// XP2 pending 0x285fff0
bool Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">>::Move(unsigned int uiFromLocation, unsigned int uiToLocation) {
    /* XP2 assembly
    0x285fff0: push   rbp
    0x285fff1: push   r15
    0x285fff3: push   r14
    0x285fff5: push   r13
    0x285fff7: push   r12
    0x285fff9: push   rbx
    0x285fffa: sub    rsp,0x38
    0x285fffe: mov    r14d,edx
    0x2860001: mov    ebp,esi
    0x2860003: mov    r15,rdi
    0x2860006: call   1eb2890 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::size() const@plt>
    0x286000b: mov    ecx,eax
    0x286000d: xor    eax,eax
    0x286000f: cmp    ecx,r14d
    0x2860012: jbe    28600f3
    0x2860018: cmp    ebp,r14d
    0x286001b: je     28600f3
    0x2860021: cmp    ecx,ebp
    0x2860023: jbe    28600f3
    0x2860029: mov    r12,rsp
    0x286002c: mov    rdi,r12
    0x286002f: call   1e691c0 <GameCore::City::BuildQueueNode::BuildQueueNode()@plt>
    0x2860034: mov    ebx,ebp
    0x2860036: mov    rdi,r15
    0x2860039: mov    rsi,rbx
    0x286003c: call   1e65670 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x2860041: mov    rdi,r12
    0x2860044: mov    rsi,rax
    0x2860047: call   1e16990 <GameCore::City::BuildQueueNode::operator=(GameCore::City::BuildQueueNode&&)@plt>
    0x286004c: cmp    r14d,ebp
    0x286004f: jae    2860093
    0x2860051: add    ebp,0xffffffff
    0x2860054: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2860060: mov    rdi,r15
    0x2860063: mov    rsi,rbp
    0x2860066: call   1e65670 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x286006b: mov    r12,rax
    0x286006e: mov    rdi,r15
    0x2860071: mov    rsi,rbx
    0x2860074: call   1e65670 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x2860079: mov    rdi,rax
    0x286007c: mov    rsi,r12
    0x286007f: call   1e16990 <GameCore::City::BuildQueueNode::operator=(GameCore::City::BuildQueueNode&&)@plt>
    0x2860084: add    rbx,0xffffffffffffffff
    0x2860088: add    rbp,0xffffffffffffffff
    0x286008c: cmp    ebx,r14d
    0x286008f: ja     2860060
    0x2860091: jmp    28600d0
    0x2860093: cmp    ebp,r14d
    0x2860096: jae    28600d0
    0x2860098: mov    r13d,r14d
    0x286009b: nop    DWORD PTR [rax+rax*1+0x0]
    0x28600a0: lea    rbp,[rbx+0x1]
    0x28600a4: mov    rdi,r15
    0x28600a7: mov    rsi,rbp
    0x28600aa: call   1e65670 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x28600af: mov    r12,rax
    0x28600b2: mov    rdi,r15
    0x28600b5: mov    rsi,rbx
    0x28600b8: call   1e65670 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x28600bd: mov    rdi,rax
    0x28600c0: mov    rsi,r12
    0x28600c3: call   1e16990 <GameCore::City::BuildQueueNode::operator=(GameCore::City::BuildQueueNode&&)@plt>
    0x28600c8: mov    rbx,rbp
    0x28600cb: cmp    r13,rbp
    0x28600ce: jne    28600a0
    0x28600d0: mov    esi,r14d
    0x28600d3: mov    rdi,r15
    0x28600d6: call   1e65670 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x28600db: mov    rbx,rsp
    0x28600de: mov    rdi,rax
    0x28600e1: mov    rsi,rbx
    0x28600e4: call   1e16990 <GameCore::City::BuildQueueNode::operator=(GameCore::City::BuildQueueNode&&)@plt>
    0x28600e9: mov    rdi,rbx
    0x28600ec: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x28600f1: mov    al,0x1
    0x28600f3: add    rsp,0x38
    0x28600f7: pop    rbx
    0x28600f8: pop    r12
    0x28600fa: pop    r13
    0x28600fc: pop    r14
    0x28600fe: pop    r15
    0x2860100: pop    rbp
    0x2860101: ret
    */
    xp2::unimplemented(0x285fff0);
}

// XP2 pending 0x2860110
void Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">>::RemoveAt(unsigned int uiLocation) {
    /* XP2 assembly
    0x2860110: push   rbp
    0x2860111: push   r15
    0x2860113: push   r14
    0x2860115: push   r12
    0x2860117: push   rbx
    0x2860118: mov    ebx,esi
    0x286011a: mov    r14,rdi
    0x286011d: call   1eb2890 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::size() const@plt>
    0x2860122: mov    r15d,eax
    0x2860125: test   r15d,r15d
    0x2860128: je     286017f
    0x286012a: mov    eax,r15d
    0x286012d: sub    eax,ebx
    0x286012f: jbe    286016f
    0x2860131: cmp    r15d,0x1
    0x2860135: je     286016f
    0x2860137: cmp    eax,0x1
    0x286013a: je     286016f
    0x286013c: add    ebx,0x1
    0x286013f: nop
    0x2860140: lea    r12d,[rbx-0x1]
    0x2860144: mov    esi,ebx
    0x2860146: mov    rdi,r14
    0x2860149: call   1e65670 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x286014e: mov    rbp,rax
    0x2860151: mov    rdi,r14
    0x2860154: mov    rsi,r12
    0x2860157: call   1e65670 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x286015c: mov    rdi,rax
    0x286015f: mov    rsi,rbp
    0x2860162: call   1e16990 <GameCore::City::BuildQueueNode::operator=(GameCore::City::BuildQueueNode&&)@plt>
    0x2860167: add    ebx,0x1
    0x286016a: cmp    r15d,ebx
    0x286016d: jne    2860140
    0x286016f: mov    rdi,r14
    0x2860172: pop    rbx
    0x2860173: pop    r12
    0x2860175: pop    r14
    0x2860177: pop    r15
    0x2860179: pop    rbp
    0x286017a: jmp    1e7c1f0 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::pop_back()@plt>
    0x286017f: pop    rbx
    0x2860180: pop    r12
    0x2860182: pop    r14
    0x2860184: pop    r15
    0x2860186: pop    rbp
    0x2860187: ret
    */
    xp2::unimplemented(0x2860110);
}

// XP2 pending 0x2860190
void Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">>::PopBack() {
    /* XP2 assembly
    0x2860190: push   rbx
    0x2860191: mov    rbx,rdi
    0x2860194: call   1eb2890 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::size() const@plt>
    0x2860199: mov    rdi,rbx
    0x286019c: cmp    eax,0x2
    0x286019f: jb     28601a7
    0x28601a1: pop    rbx
    0x28601a2: jmp    1e7c1f0 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::pop_back()@plt>
    0x28601a7: pop    rbx
    0x28601a8: jmp    1f4e770 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::clear()@plt>
    */
    xp2::unimplemented(0x2860190);
}

// XP2 pending 0x28606c0
xp2::Type<"GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>::NodeArrayIterator"> Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">>::Begin() const {
    /* XP2 assembly
    0x28606c0: jmp    1e30cb0 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::begin() const@plt>
    */
    xp2::unimplemented(0x28606c0);
}

// XP2 pending 0x28606d0
xp2::Type<"GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>::NodeArrayIterator"> Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">>::End() const {
    /* XP2 assembly
    0x28606d0: jmp    1e148f0 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::end() const@plt>
    */
    xp2::unimplemented(0x28606d0);
}

// XP2 pending 0x28608c0
Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">> & Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">>::operator=(Queue<xp2::Type<"GameCore::City::BuildQueueNode, 8">> &&) {
    /* XP2 assembly
    0x28608c0: push   rbx
    0x28608c1: mov    rbx,rdi
    0x28608c4: call   1f34730 <Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >::operator=(Types::Vector<GameCore::City::BuildQueueNode, Types::LinearAlloc::DefaultInline<GameCore::City::BuildQueueNode, 8u, 51u, 0u> >&&)@plt>
    0x28608c9: mov    rax,rbx
    0x28608cc: pop    rbx
    0x28608cd: ret
    */
    xp2::unimplemented(0x28608c0);
}

// XP2 pending 0x2036540
const GameCore::CivicTypes * Queue<xp2::Type<"GameCore::CivicTypes, 4">>::Front() const {
    /* XP2 assembly
    0x2036540: push   rbx
    0x2036541: mov    rbx,rdi
    0x2036544: call   1f70700 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::size() const@plt>
    0x2036549: test   eax,eax
    0x203654b: je     2036557
    0x203654d: mov    rdi,rbx
    0x2036550: call   1f399b0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::front() const@plt>
    0x2036555: pop    rbx
    0x2036556: ret
    0x2036557: xor    eax,eax
    0x2036559: pop    rbx
    0x203655a: ret
    */
    xp2::unimplemented(0x2036540);
}

// XP2 pending 0x203b970
void Queue<xp2::Type<"GameCore::CivicTypes, 4">>::PushBack(const GameCore::CivicTypes & kNode) {
    /* XP2 assembly
    0x203b970: jmp    1fa6b60 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::push_back(GameCore::CivicTypes const&)@plt>
    */
    xp2::unimplemented(0x203b970);
}

// XP2 pending 0x21dfdf0
Queue<xp2::Type<"GameCore::CivicTypes, 4">>::Queue() {
    /* XP2 assembly
    0x21dfdf0: jmp    1f01980 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x21dfdf0);
}

// XP2 pending 0x21dfe20
bool Queue<xp2::Type<"GameCore::CivicTypes, 4">>::IsEmpty() const {
    /* XP2 assembly
    0x21dfe20: push   rax
    0x21dfe21: call   1f70700 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::size() const@plt>
    0x21dfe26: test   eax,eax
    0x21dfe28: sete   al
    0x21dfe2b: pop    rcx
    0x21dfe2c: ret
    */
    xp2::unimplemented(0x21dfe20);
}

// XP2 pending 0x21dfe30
GameCore::CivicTypes * Queue<xp2::Type<"GameCore::CivicTypes, 4">>::Front() {
    /* XP2 assembly
    0x21dfe30: push   rbx
    0x21dfe31: mov    rbx,rdi
    0x21dfe34: call   1f70700 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::size() const@plt>
    0x21dfe39: test   eax,eax
    0x21dfe3b: je     21dfe47
    0x21dfe3d: mov    rdi,rbx
    0x21dfe40: call   1e58dd0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::front()@plt>
    0x21dfe45: pop    rbx
    0x21dfe46: ret
    0x21dfe47: xor    eax,eax
    0x21dfe49: pop    rbx
    0x21dfe4a: ret
    */
    xp2::unimplemented(0x21dfe30);
}

// XP2 pending 0x21dfe90
void Queue<xp2::Type<"GameCore::CivicTypes, 4">>::PopFront() {
    /* XP2 assembly
    0x21dfe90: push   rbp
    0x21dfe91: push   r15
    0x21dfe93: push   r14
    0x21dfe95: push   r12
    0x21dfe97: push   rbx
    0x21dfe98: mov    r15,rdi
    0x21dfe9b: call   1f70700 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::size() const@plt>
    0x21dfea0: mov    r14d,eax
    0x21dfea3: cmp    r14d,0x2
    0x21dfea7: jb     21dfee6
    0x21dfea9: add    r14d,0xffffffff
    0x21dfead: xor    ebx,ebx
    0x21dfeaf: nop
    0x21dfeb0: lea    r12,[rbx+0x1]
    0x21dfeb4: mov    rdi,r15
    0x21dfeb7: mov    rsi,r12
    0x21dfeba: call   1ed0b70 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x21dfebf: mov    ebp,DWORD PTR [rax]
    0x21dfec1: mov    rdi,r15
    0x21dfec4: mov    rsi,rbx
    0x21dfec7: call   1ed0b70 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x21dfecc: mov    DWORD PTR [rax],ebp
    0x21dfece: mov    rbx,r12
    0x21dfed1: cmp    r14,r12
    0x21dfed4: jne    21dfeb0
    0x21dfed6: mov    rdi,r15
    0x21dfed9: pop    rbx
    0x21dfeda: pop    r12
    0x21dfedc: pop    r14
    0x21dfede: pop    r15
    0x21dfee0: pop    rbp
    0x21dfee1: jmp    1ece460 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::pop_back()@plt>
    0x21dfee6: mov    rdi,r15
    0x21dfee9: pop    rbx
    0x21dfeea: pop    r12
    0x21dfeec: pop    r14
    0x21dfeee: pop    r15
    0x21dfef0: pop    rbp
    0x21dfef1: jmp    1ed7a80 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::clear()@plt>
    */
    xp2::unimplemented(0x21dfe90);
}

// XP2 pending 0x21dffa0
Queue<xp2::Type<"GameCore::CivicTypes, 4">>::~Queue() {
    /* XP2 assembly
    0x21dffa0: jmp    1ee0060 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x21dffa0);
}

// XP2 pending 0x27cb440
unsigned int Queue<xp2::Type<"GameCore::CivicTypes, 4">>::GetSize() const {
    /* XP2 assembly
    0x27cb440: jmp    1f70700 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x27cb440);
}

// XP2 pending 0x2a80190
void Queue<xp2::Type<"GameCore::CivicTypes, 4">>::Clear() {
    /* XP2 assembly
    0x2a80190: jmp    1ed7a80 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::clear()@plt>
    */
    xp2::unimplemented(0x2a80190);
}

// XP2 pending 0x2a80500
const GameCore::CivicTypes * Queue<xp2::Type<"GameCore::CivicTypes, 4">>::GetAt(unsigned int uiIndex) const {
    /* XP2 assembly
    0x2a80500: push   rbp
    0x2a80501: push   rbx
    0x2a80502: push   rax
    0x2a80503: mov    ebp,esi
    0x2a80505: mov    rbx,rdi
    0x2a80508: call   1f70700 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::size() const@plt>
    0x2a8050d: cmp    eax,ebp
    0x2a8050f: jbe    2a8051d
    0x2a80511: mov    esi,ebp
    0x2a80513: mov    rdi,rbx
    0x2a80516: call   1ea7410 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::operator[](unsigned long) const@plt>
    0x2a8051b: jmp    2a8051f
    0x2a8051d: xor    eax,eax
    0x2a8051f: add    rsp,0x8
    0x2a80523: pop    rbx
    0x2a80524: pop    rbp
    0x2a80525: ret
    */
    xp2::unimplemented(0x2a80500);
}

// XP2 pending 0x2a80530
bool Queue<xp2::Type<"GameCore::CivicTypes, 4">>::Contains(const GameCore::CivicTypes & cmp) const {
    /* XP2 assembly
    0x2a80530: push   r14
    0x2a80532: push   rbx
    0x2a80533: push   rax
    0x2a80534: mov    rbx,rdi
    0x2a80537: call   1eeda20 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::Find(GameCore::CivicTypes const&) const@plt>
    0x2a8053c: mov    r14,rax
    0x2a8053f: mov    rdi,rbx
    0x2a80542: call   1f4f3f0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::end() const@plt>
    0x2a80547: cmp    r14,rax
    0x2a8054a: setne  al
    0x2a8054d: add    rsp,0x8
    0x2a80551: pop    rbx
    0x2a80552: pop    r14
    0x2a80554: ret
    */
    xp2::unimplemented(0x2a80530);
}

// XP2 pending 0x2a805b0
void Queue<xp2::Type<"GameCore::CivicTypes, 4">>::PushFront(const GameCore::CivicTypes & kNode) {
    /* XP2 assembly
    0x2a805b0: push   rbp
    0x2a805b1: push   r15
    0x2a805b3: push   r14
    0x2a805b5: push   r12
    0x2a805b7: push   rbx
    0x2a805b8: mov    r14,rsi
    0x2a805bb: mov    r15,rdi
    0x2a805be: call   1f70700 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::size() const@plt>
    0x2a805c3: mov    r12d,eax
    0x2a805c6: test   r12d,r12d
    0x2a805c9: je     2a8061e
    0x2a805cb: mov    rdi,r15
    0x2a805ce: call   1e0caf0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::push_back()@plt>
    0x2a805d3: mov    ebx,r12d
    0x2a805d6: add    r12d,0xffffffff
    0x2a805da: nop    WORD PTR [rax+rax*1+0x0]
    0x2a805e0: mov    rdi,r15
    0x2a805e3: mov    rsi,r12
    0x2a805e6: call   1ed0b70 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x2a805eb: mov    ebp,DWORD PTR [rax]
    0x2a805ed: mov    rdi,r15
    0x2a805f0: mov    rsi,rbx
    0x2a805f3: call   1ed0b70 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x2a805f8: mov    DWORD PTR [rax],ebp
    0x2a805fa: add    rbx,0xffffffffffffffff
    0x2a805fe: add    r12,0xffffffffffffffff
    0x2a80602: test   ebx,ebx
    0x2a80604: jne    2a805e0
    0x2a80606: mov    ebx,DWORD PTR [r14]
    0x2a80609: xor    esi,esi
    0x2a8060b: mov    rdi,r15
    0x2a8060e: call   1ed0b70 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x2a80613: mov    DWORD PTR [rax],ebx
    0x2a80615: pop    rbx
    0x2a80616: pop    r12
    0x2a80618: pop    r14
    0x2a8061a: pop    r15
    0x2a8061c: pop    rbp
    0x2a8061d: ret
    0x2a8061e: mov    rdi,r15
    0x2a80621: mov    rsi,r14
    0x2a80624: pop    rbx
    0x2a80625: pop    r12
    0x2a80627: pop    r14
    0x2a80629: pop    r15
    0x2a8062b: pop    rbp
    0x2a8062c: jmp    1fa6b60 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::push_back(GameCore::CivicTypes const&)@plt>
    */
    xp2::unimplemented(0x2a805b0);
}

// XP2 pending 0x2a80640
bool Queue<xp2::Type<"GameCore::CivicTypes, 4">>::operator!=(const Queue<xp2::Type<"GameCore::CivicTypes, 4">> & rhs) const {
    /* XP2 assembly
    0x2a80640: push   rbp
    0x2a80641: push   r15
    0x2a80643: push   r14
    0x2a80645: push   r12
    0x2a80647: push   rbx
    0x2a80648: mov    r15,rsi
    0x2a8064b: mov    r12,rdi
    0x2a8064e: cmp    r15,r12
    0x2a80651: je     2a806a9
    0x2a80653: mov    rdi,r12
    0x2a80656: call   1e8fb20 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::GetSize() const@plt>
    0x2a8065b: mov    ebx,eax
    0x2a8065d: mov    rdi,r15
    0x2a80660: call   1e8fb20 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::GetSize() const@plt>
    0x2a80665: mov    r14b,0x1
    0x2a80668: cmp    ebx,eax
    0x2a8066a: jne    2a806ac
    0x2a8066c: mov    rdi,r12
    0x2a8066f: call   1e8fb20 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::GetSize() const@plt>
    0x2a80674: xor    ebx,ebx
    0x2a80676: test   eax,eax
    0x2a80678: je     2a806a9
    0x2a8067a: nop    WORD PTR [rax+rax*1+0x0]
    0x2a80680: mov    rdi,r12
    0x2a80683: mov    esi,ebx
    0x2a80685: call   1e63e30 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::GetAt(unsigned int) const@plt>
    0x2a8068a: mov    ebp,DWORD PTR [rax]
    0x2a8068c: mov    rdi,r15
    0x2a8068f: mov    esi,ebx
    0x2a80691: call   1e63e30 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::GetAt(unsigned int) const@plt>
    0x2a80696: cmp    ebp,DWORD PTR [rax]
    0x2a80698: jne    2a806ac
    0x2a8069a: add    ebx,0x1
    0x2a8069d: mov    rdi,r12
    0x2a806a0: call   1e8fb20 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::GetSize() const@plt>
    0x2a806a5: cmp    ebx,eax
    0x2a806a7: jb     2a80680
    0x2a806a9: xor    r14d,r14d
    0x2a806ac: mov    eax,r14d
    0x2a806af: pop    rbx
    0x2a806b0: pop    r12
    0x2a806b2: pop    r14
    0x2a806b4: pop    r15
    0x2a806b6: pop    rbp
    0x2a806b7: ret
    */
    xp2::unimplemented(0x2a80640);
}

// XP2 pending 0x2a806c0
void Queue<xp2::Type<"GameCore::CivicTypes, 4">>::PushBack(const Queue<xp2::Type<"GameCore::CivicTypes, 4">> & kArray) {
    /* XP2 assembly
    0x2a806c0: push   rbp
    0x2a806c1: push   r15
    0x2a806c3: push   r14
    0x2a806c5: push   r12
    0x2a806c7: push   rbx
    0x2a806c8: mov    r15,rsi
    0x2a806cb: mov    r14,rdi
    0x2a806ce: mov    rdi,r15
    0x2a806d1: call   1f70700 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::size() const@plt>
    0x2a806d6: mov    ebx,eax
    0x2a806d8: test   ebx,ebx
    0x2a806da: je     2a80724
    0x2a806dc: mov    rdi,r14
    0x2a806df: call   1f70700 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::size() const@plt>
    0x2a806e4: mov    ebp,eax
    0x2a806e6: add    ebx,ebp
    0x2a806e8: mov    rdi,r14
    0x2a806eb: mov    rsi,rbx
    0x2a806ee: call   1f3aa40 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::resize(unsigned long)@plt>
    0x2a806f3: mov    rdi,r15
    0x2a806f6: call   1e6b7a0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::begin() const@plt>
    0x2a806fb: mov    rbx,rax
    0x2a806fe: jmp    2a80717
    0x2a80700: mov    r12d,DWORD PTR [rbx]
    0x2a80703: mov    esi,ebp
    0x2a80705: add    ebp,0x1
    0x2a80708: mov    rdi,r14
    0x2a8070b: call   1ed0b70 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x2a80710: mov    DWORD PTR [rax],r12d
    0x2a80713: add    rbx,0x4
    0x2a80717: mov    rdi,r15
    0x2a8071a: call   1f4f3f0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::end() const@plt>
    0x2a8071f: cmp    rbx,rax
    0x2a80722: jne    2a80700
    0x2a80724: pop    rbx
    0x2a80725: pop    r12
    0x2a80727: pop    r14
    0x2a80729: pop    r15
    0x2a8072b: pop    rbp
    0x2a8072c: ret
    */
    xp2::unimplemented(0x2a806c0);
}

// XP2 pending 0x2a807b0
void Queue<xp2::Type<"GameCore::CivicTypes, 4">>::PushFront(const Queue<xp2::Type<"GameCore::CivicTypes, 4">> & kArray) {
    /* XP2 assembly
    0x2a807b0: push   rbp
    0x2a807b1: push   r15
    0x2a807b3: push   r14
    0x2a807b5: push   r13
    0x2a807b7: push   r12
    0x2a807b9: push   rbx
    0x2a807ba: push   rax
    0x2a807bb: mov    r14,rsi
    0x2a807be: mov    r12,rdi
    0x2a807c1: mov    rdi,r14
    0x2a807c4: call   1f70700 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::size() const@plt>
    0x2a807c9: mov    r15d,eax
    0x2a807cc: test   r15d,r15d
    0x2a807cf: je     2a80874
    0x2a807d5: mov    rdi,r12
    0x2a807d8: call   1f70700 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::size() const@plt>
    0x2a807dd: mov    r13d,eax
    0x2a807e0: test   r13d,r13d
    0x2a807e3: je     2a80827
    0x2a807e5: lea    esi,[r15+r13*1]
    0x2a807e9: mov    rdi,r12
    0x2a807ec: call   1f3aa40 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::resize(unsigned long)@plt>
    0x2a807f1: add    r15d,0xffffffff
    0x2a807f5: mov    ebx,r13d
    0x2a807f8: add    ebx,0xffffffff
    0x2a807fb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2a80800: mov    rdi,r12
    0x2a80803: mov    rsi,rbx
    0x2a80806: call   1ed0b70 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x2a8080b: mov    ebp,DWORD PTR [rax]
    0x2a8080d: lea    esi,[r15+r13*1]
    0x2a80811: mov    rdi,r12
    0x2a80814: call   1ed0b70 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x2a80819: mov    DWORD PTR [rax],ebp
    0x2a8081b: add    rbx,0xffffffffffffffff
    0x2a8081f: add    r13d,0xffffffff
    0x2a80823: jne    2a80800
    0x2a80825: jmp    2a80832
    0x2a80827: mov    esi,r15d
    0x2a8082a: mov    rdi,r12
    0x2a8082d: call   1f3aa40 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::resize(unsigned long)@plt>
    0x2a80832: mov    rdi,r14
    0x2a80835: call   1e6b7a0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::begin() const@plt>
    0x2a8083a: mov    rbx,rax
    0x2a8083d: mov    rdi,r14
    0x2a80840: call   1f4f3f0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::end() const@plt>
    0x2a80845: cmp    rbx,rax
    0x2a80848: je     2a80874
    0x2a8084a: xor    ebp,ebp
    0x2a8084c: nop    DWORD PTR [rax+0x0]
    0x2a80850: mov    r15d,DWORD PTR [rbx]
    0x2a80853: mov    esi,ebp
    0x2a80855: add    ebp,0x1
    0x2a80858: mov    rdi,r12
    0x2a8085b: call   1ed0b70 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x2a80860: mov    DWORD PTR [rax],r15d
    0x2a80863: add    rbx,0x4
    0x2a80867: mov    rdi,r14
    0x2a8086a: call   1f4f3f0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::end() const@plt>
    0x2a8086f: cmp    rbx,rax
    0x2a80872: jne    2a80850
    0x2a80874: add    rsp,0x8
    0x2a80878: pop    rbx
    0x2a80879: pop    r12
    0x2a8087b: pop    r13
    0x2a8087d: pop    r14
    0x2a8087f: pop    r15
    0x2a80881: pop    rbp
    0x2a80882: ret
    */
    xp2::unimplemented(0x2a807b0);
}

// XP2 pending 0x2a8a850
xp2::Type<"GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::NodeArrayIterator"> Queue<xp2::Type<"GameCore::CivicTypes, 4">>::Begin() const {
    /* XP2 assembly
    0x2a8a850: jmp    1e6b7a0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::begin() const@plt>
    */
    xp2::unimplemented(0x2a8a850);
}

// XP2 pending 0x2a8a860
xp2::Type<"GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::NodeArrayIterator"> Queue<xp2::Type<"GameCore::CivicTypes, 4">>::End() const {
    /* XP2 assembly
    0x2a8a860: jmp    1f4f3f0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::end() const@plt>
    */
    xp2::unimplemented(0x2a8a860);
}

// XP2 pending 0x2a8a900
xp2::Type<"AutoVariableString"> Queue<xp2::Type<"GameCore::CivicTypes, 4">>::toString() const {
    /* XP2 assembly
    0x2a8a900: push   rbp
    0x2a8a901: push   r15
    0x2a8a903: push   r14
    0x2a8a905: push   r13
    0x2a8a907: push   r12
    0x2a8a909: push   rbx
    0x2a8a90a: push   rax
    0x2a8a90b: mov    r14,rsi
    0x2a8a90e: mov    r15,rdi
    0x2a8a911: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a8a916: lea    rsi,[rip+0x4e6769]        # 2f71086 <Serialization::CurrentVersion+0x116>
    0x2a8a91d: mov    rdi,r15
    0x2a8a920: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2a8a925: mov    rdi,r14
    0x2a8a928: call   1e66aa0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::Begin() const@plt>
    0x2a8a92d: mov    rbx,rax
    0x2a8a930: lea    r12,[rip+0x41a80e]        # 2ea5145 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfa15>
    0x2a8a937: lea    r13,[rip+0x3a861d]        # 2e32f5b <typeinfo name for GameCore::AI::UnitProduction+0x8db>
    0x2a8a93e: lea    rbp,[rip+0x3a1e1f]        # 2e2c764 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x304>
    0x2a8a945: jmp    2a8a954
    0x2a8a947: nop    WORD PTR [rax+rax*1+0x0]
    0x2a8a950: add    rbx,0x4
    0x2a8a954: mov    rdi,r14
    0x2a8a957: call   1f17f40 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::End() const@plt>
    0x2a8a95c: cmp    rbx,rax
    0x2a8a95f: je     2a8a99c
    0x2a8a961: mov    rdi,r14
    0x2a8a964: call   1e66aa0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::Begin() const@plt>
    0x2a8a969: cmp    rbx,rax
    0x2a8a96c: je     2a8a979
    0x2a8a96e: mov    rdi,r15
    0x2a8a971: mov    rsi,rbp
    0x2a8a974: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2a8a979: mov    rdi,r15
    0x2a8a97c: mov    rsi,r12
    0x2a8a97f: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2a8a984: mov    rdi,r15
    0x2a8a987: mov    rsi,rbx
    0x2a8a98a: call   1e72750 <operator<<(AutoVariableString&, GameCore::CivicTypes const&)@plt>
    0x2a8a98f: mov    rdi,r15
    0x2a8a992: mov    rsi,r13
    0x2a8a995: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2a8a99a: jmp    2a8a950
    0x2a8a99c: lea    rsi,[rip+0x40b417]        # 2e95dba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x68a>
    0x2a8a9a3: mov    rdi,r15
    0x2a8a9a6: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2a8a9ab: mov    rax,r15
    0x2a8a9ae: add    rsp,0x8
    0x2a8a9b2: pop    rbx
    0x2a8a9b3: pop    r12
    0x2a8a9b5: pop    r13
    0x2a8a9b7: pop    r14
    0x2a8a9b9: pop    r15
    0x2a8a9bb: pop    rbp
    0x2a8a9bc: ret
    0x2a8a9bd: jmp    2a8a9c1
    0x2a8a9bf: jmp    2a8a9c1
    0x2a8a9c1: mov    rbx,rax
    0x2a8a9c4: mov    rdi,r15
    0x2a8a9c7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a8a9cc: mov    rdi,rbx
    0x2a8a9cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2a8a900);
}

// XP2 pending 0x2a8a9e0
Queue<xp2::Type<"GameCore::CivicTypes, 4">> & Queue<xp2::Type<"GameCore::CivicTypes, 4">>::operator=(Queue<xp2::Type<"GameCore::CivicTypes, 4">> &&) {
    /* XP2 assembly
    0x2a8a9e0: push   rbx
    0x2a8a9e1: mov    rbx,rdi
    0x2a8a9e4: call   1eb8180 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::operator=(Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >&&)@plt>
    0x2a8a9e9: mov    rax,rbx
    0x2a8a9ec: pop    rbx
    0x2a8a9ed: ret
    */
    xp2::unimplemented(0x2a8a9e0);
}

// XP2 pending 0x2a98820
Queue<xp2::Type<"GameCore::CivicTypes, 4">> & Queue<xp2::Type<"GameCore::CivicTypes, 4">>::operator=(const Queue<xp2::Type<"GameCore::CivicTypes, 4">> &) {
    /* XP2 assembly
    0x2a98820: push   rbx
    0x2a98821: mov    rbx,rdi
    0x2a98824: call   1f341f0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::operator=(Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> > const&)@plt>
    0x2a98829: mov    rax,rbx
    0x2a9882c: pop    rbx
    0x2a9882d: ret
    */
    xp2::unimplemented(0x2a98820);
}

// XP2 pending 0x2a9a1e0
xp2::Type<"GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::NodeArrayIterator"> Queue<xp2::Type<"GameCore::CivicTypes, 4">>::Find(const GameCore::CivicTypes & cmp) const {
    /* XP2 assembly
    0x2a9a1e0: push   r15
    0x2a9a1e2: push   r14
    0x2a9a1e4: push   rbx
    0x2a9a1e5: mov    r14,rsi
    0x2a9a1e8: mov    r15,rdi
    0x2a9a1eb: call   1e6b7a0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::begin() const@plt>
    0x2a9a1f0: mov    rbx,rax
    0x2a9a1f3: jmp    2a9a204
    0x2a9a1f5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2a9a200: add    rbx,0x4
    0x2a9a204: mov    rdi,r15
    0x2a9a207: call   1f4f3f0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::end() const@plt>
    0x2a9a20c: cmp    rbx,rax
    0x2a9a20f: je     2a9a218
    0x2a9a211: mov    eax,DWORD PTR [rbx]
    0x2a9a213: cmp    eax,DWORD PTR [r14]
    0x2a9a216: jne    2a9a200
    0x2a9a218: mov    rax,rbx
    0x2a9a21b: pop    rbx
    0x2a9a21c: pop    r14
    0x2a9a21e: pop    r15
    0x2a9a220: ret
    */
    xp2::unimplemented(0x2a9a1e0);
}

// XP2 pending 0x2b59710
Queue<xp2::Type<"GameCore::CivicTypes, 4">>::Queue(const GameCore::CivicTypes * pkArray, unsigned int uiSize) {
    /* XP2 assembly
    0x2b59710: push   rbp
    0x2b59711: push   r14
    0x2b59713: push   rbx
    0x2b59714: mov    ebp,edx
    0x2b59716: mov    rbx,rsi
    0x2b59719: mov    r14,rdi
    0x2b5971c: call   1f01980 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::Vector()@plt>
    0x2b59721: test   rbx,rbx
    0x2b59724: je     2b59744
    0x2b59726: test   ebp,ebp
    0x2b59728: je     2b59744
    0x2b5972a: nop    WORD PTR [rax+rax*1+0x0]
    0x2b59730: mov    rdi,r14
    0x2b59733: mov    rsi,rbx
    0x2b59736: call   1fa6b60 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::push_back(GameCore::CivicTypes const&)@plt>
    0x2b5973b: add    rbx,0x4
    0x2b5973f: add    ebp,0xffffffff
    0x2b59742: jne    2b59730
    0x2b59744: pop    rbx
    0x2b59745: pop    r14
    0x2b59747: pop    rbp
    0x2b59748: ret
    0x2b59749: mov    rbx,rax
    0x2b5974c: mov    rdi,r14
    0x2b5974f: call   1ee0060 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::DefaultInline<GameCore::CivicTypes, 4u, 51u, 0u> >::~Vector()@plt>
    0x2b59754: mov    rdi,rbx
    0x2b59757: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b59710);
}

// XP2 pending 0x2189580
const GameCore::TechTypes * Queue<xp2::Type<"GameCore::TechTypes, 4">>::Front() const {
    /* XP2 assembly
    0x2189580: push   rbx
    0x2189581: mov    rbx,rdi
    0x2189584: call   1f38cc0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::size() const@plt>
    0x2189589: test   eax,eax
    0x218958b: je     2189597
    0x218958d: mov    rdi,rbx
    0x2189590: call   1e57b90 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::front() const@plt>
    0x2189595: pop    rbx
    0x2189596: ret
    0x2189597: xor    eax,eax
    0x2189599: pop    rbx
    0x218959a: ret
    */
    xp2::unimplemented(0x2189580);
}

// XP2 pending 0x21e5dc0
Queue<xp2::Type<"GameCore::TechTypes, 4">>::Queue() {
    /* XP2 assembly
    0x21e5dc0: jmp    1e4e5f0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x21e5dc0);
}

// XP2 pending 0x21e5df0
void Queue<xp2::Type<"GameCore::TechTypes, 4">>::PushBack(const GameCore::TechTypes & kNode) {
    /* XP2 assembly
    0x21e5df0: jmp    1f9b8a0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::push_back(GameCore::TechTypes const&)@plt>
    */
    xp2::unimplemented(0x21e5df0);
}

// XP2 pending 0x21e5e00
bool Queue<xp2::Type<"GameCore::TechTypes, 4">>::IsEmpty() const {
    /* XP2 assembly
    0x21e5e00: push   rax
    0x21e5e01: call   1f38cc0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::size() const@plt>
    0x21e5e06: test   eax,eax
    0x21e5e08: sete   al
    0x21e5e0b: pop    rcx
    0x21e5e0c: ret
    */
    xp2::unimplemented(0x21e5e00);
}

// XP2 pending 0x21e5e10
GameCore::TechTypes * Queue<xp2::Type<"GameCore::TechTypes, 4">>::Front() {
    /* XP2 assembly
    0x21e5e10: push   rbx
    0x21e5e11: mov    rbx,rdi
    0x21e5e14: call   1f38cc0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::size() const@plt>
    0x21e5e19: test   eax,eax
    0x21e5e1b: je     21e5e27
    0x21e5e1d: mov    rdi,rbx
    0x21e5e20: call   1e5b430 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::front()@plt>
    0x21e5e25: pop    rbx
    0x21e5e26: ret
    0x21e5e27: xor    eax,eax
    0x21e5e29: pop    rbx
    0x21e5e2a: ret
    */
    xp2::unimplemented(0x21e5e10);
}

// XP2 pending 0x21e5e70
void Queue<xp2::Type<"GameCore::TechTypes, 4">>::PopFront() {
    /* XP2 assembly
    0x21e5e70: push   rbp
    0x21e5e71: push   r15
    0x21e5e73: push   r14
    0x21e5e75: push   r12
    0x21e5e77: push   rbx
    0x21e5e78: mov    r15,rdi
    0x21e5e7b: call   1f38cc0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::size() const@plt>
    0x21e5e80: mov    r14d,eax
    0x21e5e83: cmp    r14d,0x2
    0x21e5e87: jb     21e5ec6
    0x21e5e89: add    r14d,0xffffffff
    0x21e5e8d: xor    ebx,ebx
    0x21e5e8f: nop
    0x21e5e90: lea    r12,[rbx+0x1]
    0x21e5e94: mov    rdi,r15
    0x21e5e97: mov    rsi,r12
    0x21e5e9a: call   1efb2f0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x21e5e9f: mov    ebp,DWORD PTR [rax]
    0x21e5ea1: mov    rdi,r15
    0x21e5ea4: mov    rsi,rbx
    0x21e5ea7: call   1efb2f0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x21e5eac: mov    DWORD PTR [rax],ebp
    0x21e5eae: mov    rbx,r12
    0x21e5eb1: cmp    r14,r12
    0x21e5eb4: jne    21e5e90
    0x21e5eb6: mov    rdi,r15
    0x21e5eb9: pop    rbx
    0x21e5eba: pop    r12
    0x21e5ebc: pop    r14
    0x21e5ebe: pop    r15
    0x21e5ec0: pop    rbp
    0x21e5ec1: jmp    1f7ddc0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::pop_back()@plt>
    0x21e5ec6: mov    rdi,r15
    0x21e5ec9: pop    rbx
    0x21e5eca: pop    r12
    0x21e5ecc: pop    r14
    0x21e5ece: pop    r15
    0x21e5ed0: pop    rbp
    0x21e5ed1: jmp    1fb3ad0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::clear()@plt>
    */
    xp2::unimplemented(0x21e5e70);
}

// XP2 pending 0x21e5f80
Queue<xp2::Type<"GameCore::TechTypes, 4">>::~Queue() {
    /* XP2 assembly
    0x21e5f80: jmp    1fa4b50 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x21e5f80);
}

// XP2 pending 0x27eccf0
unsigned int Queue<xp2::Type<"GameCore::TechTypes, 4">>::GetSize() const {
    /* XP2 assembly
    0x27eccf0: jmp    1f38cc0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::size() const@plt>
    */
    xp2::unimplemented(0x27eccf0);
}

// XP2 pending 0x2b596c0
Queue<xp2::Type<"GameCore::TechTypes, 4">>::Queue(const GameCore::TechTypes * pkArray, unsigned int uiSize) {
    /* XP2 assembly
    0x2b596c0: push   rbp
    0x2b596c1: push   r14
    0x2b596c3: push   rbx
    0x2b596c4: mov    ebp,edx
    0x2b596c6: mov    rbx,rsi
    0x2b596c9: mov    r14,rdi
    0x2b596cc: call   1e4e5f0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::Vector()@plt>
    0x2b596d1: test   rbx,rbx
    0x2b596d4: je     2b596f4
    0x2b596d6: test   ebp,ebp
    0x2b596d8: je     2b596f4
    0x2b596da: nop    WORD PTR [rax+rax*1+0x0]
    0x2b596e0: mov    rdi,r14
    0x2b596e3: mov    rsi,rbx
    0x2b596e6: call   1f9b8a0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::push_back(GameCore::TechTypes const&)@plt>
    0x2b596eb: add    rbx,0x4
    0x2b596ef: add    ebp,0xffffffff
    0x2b596f2: jne    2b596e0
    0x2b596f4: pop    rbx
    0x2b596f5: pop    r14
    0x2b596f7: pop    rbp
    0x2b596f8: ret
    0x2b596f9: mov    rbx,rax
    0x2b596fc: mov    rdi,r14
    0x2b596ff: call   1fa4b50 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::~Vector()@plt>
    0x2b59704: mov    rdi,rbx
    0x2b59707: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b596c0);
}

// XP2 pending 0x2b8e2d0
void Queue<xp2::Type<"GameCore::TechTypes, 4">>::Clear() {
    /* XP2 assembly
    0x2b8e2d0: jmp    1fb3ad0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::clear()@plt>
    */
    xp2::unimplemented(0x2b8e2d0);
}

// XP2 pending 0x2b8e300
const GameCore::TechTypes * Queue<xp2::Type<"GameCore::TechTypes, 4">>::GetAt(unsigned int uiIndex) const {
    /* XP2 assembly
    0x2b8e300: push   rbp
    0x2b8e301: push   rbx
    0x2b8e302: push   rax
    0x2b8e303: mov    ebp,esi
    0x2b8e305: mov    rbx,rdi
    0x2b8e308: call   1f38cc0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::size() const@plt>
    0x2b8e30d: cmp    eax,ebp
    0x2b8e30f: jbe    2b8e31d
    0x2b8e311: mov    esi,ebp
    0x2b8e313: mov    rdi,rbx
    0x2b8e316: call   1f25990 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::operator[](unsigned long) const@plt>
    0x2b8e31b: jmp    2b8e31f
    0x2b8e31d: xor    eax,eax
    0x2b8e31f: add    rsp,0x8
    0x2b8e323: pop    rbx
    0x2b8e324: pop    rbp
    0x2b8e325: ret
    */
    xp2::unimplemented(0x2b8e300);
}

// XP2 pending 0x2b8e330
bool Queue<xp2::Type<"GameCore::TechTypes, 4">>::Contains(const GameCore::TechTypes & cmp) const {
    /* XP2 assembly
    0x2b8e330: push   r14
    0x2b8e332: push   rbx
    0x2b8e333: push   rax
    0x2b8e334: mov    rbx,rdi
    0x2b8e337: call   1f6b410 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::Find(GameCore::TechTypes const&) const@plt>
    0x2b8e33c: mov    r14,rax
    0x2b8e33f: mov    rdi,rbx
    0x2b8e342: call   1f57cd0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::end() const@plt>
    0x2b8e347: cmp    r14,rax
    0x2b8e34a: setne  al
    0x2b8e34d: add    rsp,0x8
    0x2b8e351: pop    rbx
    0x2b8e352: pop    r14
    0x2b8e354: ret
    */
    xp2::unimplemented(0x2b8e330);
}

// XP2 pending 0x2b8e3b0
void Queue<xp2::Type<"GameCore::TechTypes, 4">>::PushFront(const GameCore::TechTypes & kNode) {
    /* XP2 assembly
    0x2b8e3b0: push   rbp
    0x2b8e3b1: push   r15
    0x2b8e3b3: push   r14
    0x2b8e3b5: push   r12
    0x2b8e3b7: push   rbx
    0x2b8e3b8: mov    r14,rsi
    0x2b8e3bb: mov    r15,rdi
    0x2b8e3be: call   1f38cc0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::size() const@plt>
    0x2b8e3c3: mov    r12d,eax
    0x2b8e3c6: test   r12d,r12d
    0x2b8e3c9: je     2b8e41e
    0x2b8e3cb: mov    rdi,r15
    0x2b8e3ce: call   1ebf720 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::push_back()@plt>
    0x2b8e3d3: mov    ebx,r12d
    0x2b8e3d6: add    r12d,0xffffffff
    0x2b8e3da: nop    WORD PTR [rax+rax*1+0x0]
    0x2b8e3e0: mov    rdi,r15
    0x2b8e3e3: mov    rsi,r12
    0x2b8e3e6: call   1efb2f0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x2b8e3eb: mov    ebp,DWORD PTR [rax]
    0x2b8e3ed: mov    rdi,r15
    0x2b8e3f0: mov    rsi,rbx
    0x2b8e3f3: call   1efb2f0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x2b8e3f8: mov    DWORD PTR [rax],ebp
    0x2b8e3fa: add    rbx,0xffffffffffffffff
    0x2b8e3fe: add    r12,0xffffffffffffffff
    0x2b8e402: test   ebx,ebx
    0x2b8e404: jne    2b8e3e0
    0x2b8e406: mov    ebx,DWORD PTR [r14]
    0x2b8e409: xor    esi,esi
    0x2b8e40b: mov    rdi,r15
    0x2b8e40e: call   1efb2f0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x2b8e413: mov    DWORD PTR [rax],ebx
    0x2b8e415: pop    rbx
    0x2b8e416: pop    r12
    0x2b8e418: pop    r14
    0x2b8e41a: pop    r15
    0x2b8e41c: pop    rbp
    0x2b8e41d: ret
    0x2b8e41e: mov    rdi,r15
    0x2b8e421: mov    rsi,r14
    0x2b8e424: pop    rbx
    0x2b8e425: pop    r12
    0x2b8e427: pop    r14
    0x2b8e429: pop    r15
    0x2b8e42b: pop    rbp
    0x2b8e42c: jmp    1f9b8a0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::push_back(GameCore::TechTypes const&)@plt>
    */
    xp2::unimplemented(0x2b8e3b0);
}

// XP2 pending 0x2b8e440
bool Queue<xp2::Type<"GameCore::TechTypes, 4">>::operator!=(const Queue<xp2::Type<"GameCore::TechTypes, 4">> & rhs) const {
    /* XP2 assembly
    0x2b8e440: push   rbp
    0x2b8e441: push   r15
    0x2b8e443: push   r14
    0x2b8e445: push   r12
    0x2b8e447: push   rbx
    0x2b8e448: mov    r15,rsi
    0x2b8e44b: mov    r12,rdi
    0x2b8e44e: cmp    r15,r12
    0x2b8e451: je     2b8e4a9
    0x2b8e453: mov    rdi,r12
    0x2b8e456: call   1fabec0 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::GetSize() const@plt>
    0x2b8e45b: mov    ebx,eax
    0x2b8e45d: mov    rdi,r15
    0x2b8e460: call   1fabec0 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::GetSize() const@plt>
    0x2b8e465: mov    r14b,0x1
    0x2b8e468: cmp    ebx,eax
    0x2b8e46a: jne    2b8e4ac
    0x2b8e46c: mov    rdi,r12
    0x2b8e46f: call   1fabec0 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::GetSize() const@plt>
    0x2b8e474: xor    ebx,ebx
    0x2b8e476: test   eax,eax
    0x2b8e478: je     2b8e4a9
    0x2b8e47a: nop    WORD PTR [rax+rax*1+0x0]
    0x2b8e480: mov    rdi,r12
    0x2b8e483: mov    esi,ebx
    0x2b8e485: call   1f33f50 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::GetAt(unsigned int) const@plt>
    0x2b8e48a: mov    ebp,DWORD PTR [rax]
    0x2b8e48c: mov    rdi,r15
    0x2b8e48f: mov    esi,ebx
    0x2b8e491: call   1f33f50 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::GetAt(unsigned int) const@plt>
    0x2b8e496: cmp    ebp,DWORD PTR [rax]
    0x2b8e498: jne    2b8e4ac
    0x2b8e49a: add    ebx,0x1
    0x2b8e49d: mov    rdi,r12
    0x2b8e4a0: call   1fabec0 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::GetSize() const@plt>
    0x2b8e4a5: cmp    ebx,eax
    0x2b8e4a7: jb     2b8e480
    0x2b8e4a9: xor    r14d,r14d
    0x2b8e4ac: mov    eax,r14d
    0x2b8e4af: pop    rbx
    0x2b8e4b0: pop    r12
    0x2b8e4b2: pop    r14
    0x2b8e4b4: pop    r15
    0x2b8e4b6: pop    rbp
    0x2b8e4b7: ret
    */
    xp2::unimplemented(0x2b8e440);
}

// XP2 pending 0x2b8e4c0
void Queue<xp2::Type<"GameCore::TechTypes, 4">>::PushBack(const Queue<xp2::Type<"GameCore::TechTypes, 4">> & kArray) {
    /* XP2 assembly
    0x2b8e4c0: push   rbp
    0x2b8e4c1: push   r15
    0x2b8e4c3: push   r14
    0x2b8e4c5: push   r12
    0x2b8e4c7: push   rbx
    0x2b8e4c8: mov    r15,rsi
    0x2b8e4cb: mov    r14,rdi
    0x2b8e4ce: mov    rdi,r15
    0x2b8e4d1: call   1f38cc0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::size() const@plt>
    0x2b8e4d6: mov    ebx,eax
    0x2b8e4d8: test   ebx,ebx
    0x2b8e4da: je     2b8e524
    0x2b8e4dc: mov    rdi,r14
    0x2b8e4df: call   1f38cc0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::size() const@plt>
    0x2b8e4e4: mov    ebp,eax
    0x2b8e4e6: add    ebx,ebp
    0x2b8e4e8: mov    rdi,r14
    0x2b8e4eb: mov    rsi,rbx
    0x2b8e4ee: call   1fae0b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::resize(unsigned long)@plt>
    0x2b8e4f3: mov    rdi,r15
    0x2b8e4f6: call   1fa2020 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::begin() const@plt>
    0x2b8e4fb: mov    rbx,rax
    0x2b8e4fe: jmp    2b8e517
    0x2b8e500: mov    r12d,DWORD PTR [rbx]
    0x2b8e503: mov    esi,ebp
    0x2b8e505: add    ebp,0x1
    0x2b8e508: mov    rdi,r14
    0x2b8e50b: call   1efb2f0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x2b8e510: mov    DWORD PTR [rax],r12d
    0x2b8e513: add    rbx,0x4
    0x2b8e517: mov    rdi,r15
    0x2b8e51a: call   1f57cd0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::end() const@plt>
    0x2b8e51f: cmp    rbx,rax
    0x2b8e522: jne    2b8e500
    0x2b8e524: pop    rbx
    0x2b8e525: pop    r12
    0x2b8e527: pop    r14
    0x2b8e529: pop    r15
    0x2b8e52b: pop    rbp
    0x2b8e52c: ret
    */
    xp2::unimplemented(0x2b8e4c0);
}

// XP2 pending 0x2b8e5b0
void Queue<xp2::Type<"GameCore::TechTypes, 4">>::PushFront(const Queue<xp2::Type<"GameCore::TechTypes, 4">> & kArray) {
    /* XP2 assembly
    0x2b8e5b0: push   rbp
    0x2b8e5b1: push   r15
    0x2b8e5b3: push   r14
    0x2b8e5b5: push   r13
    0x2b8e5b7: push   r12
    0x2b8e5b9: push   rbx
    0x2b8e5ba: push   rax
    0x2b8e5bb: mov    r14,rsi
    0x2b8e5be: mov    r12,rdi
    0x2b8e5c1: mov    rdi,r14
    0x2b8e5c4: call   1f38cc0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::size() const@plt>
    0x2b8e5c9: mov    r15d,eax
    0x2b8e5cc: test   r15d,r15d
    0x2b8e5cf: je     2b8e674
    0x2b8e5d5: mov    rdi,r12
    0x2b8e5d8: call   1f38cc0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::size() const@plt>
    0x2b8e5dd: mov    r13d,eax
    0x2b8e5e0: test   r13d,r13d
    0x2b8e5e3: je     2b8e627
    0x2b8e5e5: lea    esi,[r15+r13*1]
    0x2b8e5e9: mov    rdi,r12
    0x2b8e5ec: call   1fae0b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::resize(unsigned long)@plt>
    0x2b8e5f1: add    r15d,0xffffffff
    0x2b8e5f5: mov    ebx,r13d
    0x2b8e5f8: add    ebx,0xffffffff
    0x2b8e5fb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2b8e600: mov    rdi,r12
    0x2b8e603: mov    rsi,rbx
    0x2b8e606: call   1efb2f0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x2b8e60b: mov    ebp,DWORD PTR [rax]
    0x2b8e60d: lea    esi,[r15+r13*1]
    0x2b8e611: mov    rdi,r12
    0x2b8e614: call   1efb2f0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x2b8e619: mov    DWORD PTR [rax],ebp
    0x2b8e61b: add    rbx,0xffffffffffffffff
    0x2b8e61f: add    r13d,0xffffffff
    0x2b8e623: jne    2b8e600
    0x2b8e625: jmp    2b8e632
    0x2b8e627: mov    esi,r15d
    0x2b8e62a: mov    rdi,r12
    0x2b8e62d: call   1fae0b0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::resize(unsigned long)@plt>
    0x2b8e632: mov    rdi,r14
    0x2b8e635: call   1fa2020 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::begin() const@plt>
    0x2b8e63a: mov    rbx,rax
    0x2b8e63d: mov    rdi,r14
    0x2b8e640: call   1f57cd0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::end() const@plt>
    0x2b8e645: cmp    rbx,rax
    0x2b8e648: je     2b8e674
    0x2b8e64a: xor    ebp,ebp
    0x2b8e64c: nop    DWORD PTR [rax+0x0]
    0x2b8e650: mov    r15d,DWORD PTR [rbx]
    0x2b8e653: mov    esi,ebp
    0x2b8e655: add    ebp,0x1
    0x2b8e658: mov    rdi,r12
    0x2b8e65b: call   1efb2f0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::operator[](unsigned long)@plt>
    0x2b8e660: mov    DWORD PTR [rax],r15d
    0x2b8e663: add    rbx,0x4
    0x2b8e667: mov    rdi,r14
    0x2b8e66a: call   1f57cd0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::end() const@plt>
    0x2b8e66f: cmp    rbx,rax
    0x2b8e672: jne    2b8e650
    0x2b8e674: add    rsp,0x8
    0x2b8e678: pop    rbx
    0x2b8e679: pop    r12
    0x2b8e67b: pop    r13
    0x2b8e67d: pop    r14
    0x2b8e67f: pop    r15
    0x2b8e681: pop    rbp
    0x2b8e682: ret
    */
    xp2::unimplemented(0x2b8e5b0);
}

// XP2 pending 0x2b8f6f0
xp2::Type<"GameCore::Utilities::Queue<GameCore::TechTypes, 4>::NodeArrayIterator"> Queue<xp2::Type<"GameCore::TechTypes, 4">>::Begin() const {
    /* XP2 assembly
    0x2b8f6f0: jmp    1fa2020 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::begin() const@plt>
    */
    xp2::unimplemented(0x2b8f6f0);
}

// XP2 pending 0x2b8f700
xp2::Type<"GameCore::Utilities::Queue<GameCore::TechTypes, 4>::NodeArrayIterator"> Queue<xp2::Type<"GameCore::TechTypes, 4">>::End() const {
    /* XP2 assembly
    0x2b8f700: jmp    1f57cd0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::end() const@plt>
    */
    xp2::unimplemented(0x2b8f700);
}

// XP2 pending 0x2b8f7a0
xp2::Type<"AutoVariableString"> Queue<xp2::Type<"GameCore::TechTypes, 4">>::toString() const {
    /* XP2 assembly
    0x2b8f7a0: push   rbp
    0x2b8f7a1: push   r15
    0x2b8f7a3: push   r14
    0x2b8f7a5: push   r13
    0x2b8f7a7: push   r12
    0x2b8f7a9: push   rbx
    0x2b8f7aa: push   rax
    0x2b8f7ab: mov    r14,rsi
    0x2b8f7ae: mov    r15,rdi
    0x2b8f7b1: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2b8f7b6: lea    rsi,[rip+0x3e18c9]        # 2f71086 <Serialization::CurrentVersion+0x116>
    0x2b8f7bd: mov    rdi,r15
    0x2b8f7c0: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2b8f7c5: mov    rdi,r14
    0x2b8f7c8: call   1f05f70 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::Begin() const@plt>
    0x2b8f7cd: mov    rbx,rax
    0x2b8f7d0: lea    r12,[rip+0x31596e]        # 2ea5145 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfa15>
    0x2b8f7d7: lea    r13,[rip+0x2a377d]        # 2e32f5b <typeinfo name for GameCore::AI::UnitProduction+0x8db>
    0x2b8f7de: lea    rbp,[rip+0x29cf7f]        # 2e2c764 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x304>
    0x2b8f7e5: jmp    2b8f7f4
    0x2b8f7e7: nop    WORD PTR [rax+rax*1+0x0]
    0x2b8f7f0: add    rbx,0x4
    0x2b8f7f4: mov    rdi,r14
    0x2b8f7f7: call   1ec2480 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::End() const@plt>
    0x2b8f7fc: cmp    rbx,rax
    0x2b8f7ff: je     2b8f83c
    0x2b8f801: mov    rdi,r14
    0x2b8f804: call   1f05f70 <GameCore::Utilities::Queue<GameCore::TechTypes, 4>::Begin() const@plt>
    0x2b8f809: cmp    rbx,rax
    0x2b8f80c: je     2b8f819
    0x2b8f80e: mov    rdi,r15
    0x2b8f811: mov    rsi,rbp
    0x2b8f814: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2b8f819: mov    rdi,r15
    0x2b8f81c: mov    rsi,r12
    0x2b8f81f: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2b8f824: mov    rdi,r15
    0x2b8f827: mov    rsi,rbx
    0x2b8f82a: call   1f67c10 <operator<<(AutoVariableString&, GameCore::TechTypes const&)@plt>
    0x2b8f82f: mov    rdi,r15
    0x2b8f832: mov    rsi,r13
    0x2b8f835: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2b8f83a: jmp    2b8f7f0
    0x2b8f83c: lea    rsi,[rip+0x306577]        # 2e95dba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x68a>
    0x2b8f843: mov    rdi,r15
    0x2b8f846: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2b8f84b: mov    rax,r15
    0x2b8f84e: add    rsp,0x8
    0x2b8f852: pop    rbx
    0x2b8f853: pop    r12
    0x2b8f855: pop    r13
    0x2b8f857: pop    r14
    0x2b8f859: pop    r15
    0x2b8f85b: pop    rbp
    0x2b8f85c: ret
    0x2b8f85d: jmp    2b8f861
    0x2b8f85f: jmp    2b8f861
    0x2b8f861: mov    rbx,rax
    0x2b8f864: mov    rdi,r15
    0x2b8f867: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2b8f86c: mov    rdi,rbx
    0x2b8f86f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2b8f7a0);
}

// XP2 pending 0x2b8f880
Queue<xp2::Type<"GameCore::TechTypes, 4">> & Queue<xp2::Type<"GameCore::TechTypes, 4">>::operator=(Queue<xp2::Type<"GameCore::TechTypes, 4">> &&) {
    /* XP2 assembly
    0x2b8f880: push   rbx
    0x2b8f881: mov    rbx,rdi
    0x2b8f884: call   1e31770 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::operator=(Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >&&)@plt>
    0x2b8f889: mov    rax,rbx
    0x2b8f88c: pop    rbx
    0x2b8f88d: ret
    */
    xp2::unimplemented(0x2b8f880);
}

// XP2 pending 0x2b925d0
xp2::Type<"GameCore::Utilities::Queue<GameCore::TechTypes, 4>::NodeArrayIterator"> Queue<xp2::Type<"GameCore::TechTypes, 4">>::Find(const GameCore::TechTypes & cmp) const {
    /* XP2 assembly
    0x2b925d0: push   r15
    0x2b925d2: push   r14
    0x2b925d4: push   rbx
    0x2b925d5: mov    r14,rsi
    0x2b925d8: mov    r15,rdi
    0x2b925db: call   1fa2020 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::begin() const@plt>
    0x2b925e0: mov    rbx,rax
    0x2b925e3: jmp    2b925f4
    0x2b925e5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2b925f0: add    rbx,0x4
    0x2b925f4: mov    rdi,r15
    0x2b925f7: call   1f57cd0 <Types::Vector<GameCore::TechTypes, Types::LinearAlloc::DefaultInline<GameCore::TechTypes, 4u, 51u, 0u> >::end() const@plt>
    0x2b925fc: cmp    rbx,rax
    0x2b925ff: je     2b92608
    0x2b92601: mov    eax,DWORD PTR [rbx]
    0x2b92603: cmp    eax,DWORD PTR [r14]
    0x2b92606: jne    2b925f0
    0x2b92608: mov    rax,rbx
    0x2b9260b: pop    rbx
    0x2b9260c: pop    r14
    0x2b9260e: pop    r15
    0x2b92610: ret
    */
    xp2::unimplemented(0x2b925d0);
}

// XP2 pending 0x20e0720
xp2::Type<"GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::NodeArrayIterator"> Queue<xp2::Type<"GameCore::Unit::Operations::Node, 4">>::Begin() const {
    /* XP2 assembly
    0x20e0720: jmp    1e78380 <Types::Vector<GameCore::Unit::Operations::Node, Types::LinearAlloc::DefaultInline<GameCore::Unit::Operations::Node, 4u, 51u, 0u> >::begin() const@plt>
    */
    xp2::unimplemented(0x20e0720);
}

// XP2 pending 0x20e0730
xp2::Type<"GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::NodeArrayIterator"> Queue<xp2::Type<"GameCore::Unit::Operations::Node, 4">>::End() const {
    /* XP2 assembly
    0x20e0730: jmp    1f36170 <Types::Vector<GameCore::Unit::Operations::Node, Types::LinearAlloc::DefaultInline<GameCore::Unit::Operations::Node, 4u, 51u, 0u> >::end() const@plt>
    */
    xp2::unimplemented(0x20e0730);
}

// XP2 pending 0x21a3a70
void Queue<xp2::Type<"GameCore::Unit::Operations::Node, 4">>::Clear() {
    /* XP2 assembly
    0x21a3a70: jmp    1e3b210 <Types::Vector<GameCore::Unit::Operations::Node, Types::LinearAlloc::DefaultInline<GameCore::Unit::Operations::Node, 4u, 51u, 0u> >::clear()@plt>
    */
    xp2::unimplemented(0x21a3a70);
}

// XP2 pending 0x2c3eb40
Queue<xp2::Type<"GameCore::Unit::Operations::Node, 4">>::~Queue() {
    /* XP2 assembly
    0x2c3eb40: jmp    1e1a5c0 <Types::Vector<GameCore::Unit::Operations::Node, Types::LinearAlloc::DefaultInline<GameCore::Unit::Operations::Node, 4u, 51u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2c3eb40);
}

// XP2 pending 0x2c3ec10
Queue<xp2::Type<"GameCore::Unit::Operations::Node, 4">> & Queue<xp2::Type<"GameCore::Unit::Operations::Node, 4">>::operator=(Queue<xp2::Type<"GameCore::Unit::Operations::Node, 4">> &&) {
    /* XP2 assembly
    0x2c3ec10: push   rbx
    0x2c3ec11: mov    rbx,rdi
    0x2c3ec14: call   1e78f20 <Types::Vector<GameCore::Unit::Operations::Node, Types::LinearAlloc::DefaultInline<GameCore::Unit::Operations::Node, 4u, 51u, 0u> >::operator=(Types::Vector<GameCore::Unit::Operations::Node, Types::LinearAlloc::DefaultInline<GameCore::Unit::Operations::Node, 4u, 51u, 0u> >&&)@plt>
    0x2c3ec19: mov    rax,rbx
    0x2c3ec1c: pop    rbx
    0x2c3ec1d: ret
    */
    xp2::unimplemented(0x2c3ec10);
}

// XP2 pending 0x2da6a30
Queue<xp2::Type<"GameCore::Unit::Operations::Node, 4">>::Queue() {
    /* XP2 assembly
    0x2da6a30: jmp    1e86730 <Types::Vector<GameCore::Unit::Operations::Node, Types::LinearAlloc::DefaultInline<GameCore::Unit::Operations::Node, 4u, 51u, 0u> >::Vector()@plt>
    */
    xp2::unimplemented(0x2da6a30);
}

// XP2 pending 0x2da6ad0
xp2::Type<"AutoVariableString"> Queue<xp2::Type<"GameCore::Unit::Operations::Node, 4">>::toString() const {
    /* XP2 assembly
    0x2da6ad0: push   rbp
    0x2da6ad1: push   r15
    0x2da6ad3: push   r14
    0x2da6ad5: push   r13
    0x2da6ad7: push   r12
    0x2da6ad9: push   rbx
    0x2da6ada: push   rax
    0x2da6adb: mov    r14,rsi
    0x2da6ade: mov    r15,rdi
    0x2da6ae1: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2da6ae6: lea    rsi,[rip+0x1ca599]        # 2f71086 <Serialization::CurrentVersion+0x116>
    0x2da6aed: mov    rdi,r15
    0x2da6af0: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2da6af5: mov    rdi,r14
    0x2da6af8: call   1ee89d0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Begin() const@plt>
    0x2da6afd: mov    rbx,rax
    0x2da6b00: lea    r12,[rip+0xfe63e]        # 2ea5145 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfa15>
    0x2da6b07: lea    r13,[rip+0x8c44d]        # 2e32f5b <typeinfo name for GameCore::AI::UnitProduction+0x8db>
    0x2da6b0e: lea    rbp,[rip+0x85c4f]        # 2e2c764 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x304>
    0x2da6b15: jmp    2da6b24
    0x2da6b17: nop    WORD PTR [rax+rax*1+0x0]
    0x2da6b20: add    rbx,0x28
    0x2da6b24: mov    rdi,r14
    0x2da6b27: call   1f24720 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::End() const@plt>
    0x2da6b2c: cmp    rbx,rax
    0x2da6b2f: je     2da6b6c
    0x2da6b31: mov    rdi,r14
    0x2da6b34: call   1ee89d0 <GameCore::Utilities::Queue<GameCore::Unit::Operations::Node, 4>::Begin() const@plt>
    0x2da6b39: cmp    rbx,rax
    0x2da6b3c: je     2da6b49
    0x2da6b3e: mov    rdi,r15
    0x2da6b41: mov    rsi,rbp
    0x2da6b44: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2da6b49: mov    rdi,r15
    0x2da6b4c: mov    rsi,r12
    0x2da6b4f: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2da6b54: mov    rdi,r15
    0x2da6b57: mov    rsi,rbx
    0x2da6b5a: call   1efba80 <operator<<(AutoVariableString&, GameCore::Unit::Operations::Node const&)@plt>
    0x2da6b5f: mov    rdi,r15
    0x2da6b62: mov    rsi,r13
    0x2da6b65: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2da6b6a: jmp    2da6b20
    0x2da6b6c: lea    rsi,[rip+0xef247]        # 2e95dba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x68a>
    0x2da6b73: mov    rdi,r15
    0x2da6b76: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2da6b7b: mov    rax,r15
    0x2da6b7e: add    rsp,0x8
    0x2da6b82: pop    rbx
    0x2da6b83: pop    r12
    0x2da6b85: pop    r13
    0x2da6b87: pop    r14
    0x2da6b89: pop    r15
    0x2da6b8b: pop    rbp
    0x2da6b8c: ret
    0x2da6b8d: jmp    2da6b91
    0x2da6b8f: jmp    2da6b91
    0x2da6b91: mov    rbx,rax
    0x2da6b94: mov    rdi,r15
    0x2da6b97: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2da6b9c: mov    rdi,rbx
    0x2da6b9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2da6ad0);
}

} // namespace GameCore::Utilities
