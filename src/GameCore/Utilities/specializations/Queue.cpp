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
