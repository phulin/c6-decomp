// XP2 Types::Vector
// Original specialization sites, retained for comparison with the shared template.

// Types::Vector<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement, 1u, 1u, 0u> >::erase(GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement*)
// src/c6/civics/civics.cpp
// // Linux XP2 RVA 0x2a9b3b0
// detail::Pool::iterator detail::Erase(Pool& pool, std::size_t index) {
//     if (index >= pool.size()) return pool.end();
//     return pool.erase(pool.begin() + index);
// }

// Types::Vector<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement, Types::LinearAlloc::DefaultInline<GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement, 1u, 1u, 0u> >::erase(GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement*)
// src/c6/research/research.cpp
// // Linux XP2 RVA 0x2b92830
// detail::Pool::iterator detail::Erase(Pool& pool, std::size_t index) {
//     if (index >= pool.size()) return pool.end();
//     return pool.erase(pool.begin() + index);
// }
