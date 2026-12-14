// XP2 GameCore::Utilities::WeightedVector
// Original specialization sites, retained for comparison with the shared template.

// GameCore::Utilities::WeightedVector<FixedPointT<8u>, 1>::ChooseAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/research/research_init.cpp
// // Linux XP2 RVA 0x297ad70
// Int ChooseRandomCost(std::span<const Int> costs_q8, Random& gameplay) {
//     if (costs_q8.empty()) throw std::invalid_argument("random cost pool is empty");
//     return costs_q8[gameplay.Get(static_cast<std::uint16_t>(costs_q8.size()))];
// }

// GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::ChooseByWeight(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/research/research_init.cpp
// // Linux XP2 RVA 0x297af80
// civics::CivicId ChooseCivicByWeight(std::span<const WeightedPrereq> pool, Random& gameplay) {
//     return WeightedDraw(pool, gameplay);
// }

// GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::GetTotalWeight()
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x2980620
// template std::int32_t WeightedVector<Civic, 1>::GetTotalWeight() const;

// GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::RemoveAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/civics/civics.cpp
// // Linux XP2 RVA 0x2a81180
// CivicId detail::RemoveAtRandom(Pool& pool, Random& gameplay) {
//     if (pool.empty()) throw std::invalid_argument("cannot draw from an empty pool");
//     const auto index = gameplay.Get(static_cast<std::uint16_t>(pool.size()));
//     const auto selected = pool[index];
//     Erase(pool, index);
//     return selected.id;
// }

// GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::ChooseByWeight(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x29748a0
// template Direction WeightedVector<Direction, 1>::ChooseByWeight(const Roll&, const char*) const;

// GameCore::Utilities::WeightedVector<GameCore::DirectionTypes, 1>::GetTotalWeight()
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x2976860
// template std::int32_t WeightedVector<Direction, 1>::GetTotalWeight() const;

// GameCore::Utilities::WeightedVector<GameCore::DiscussionTypes, 1>::RemoveAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x2c4fa30
// template Discussion WeightedVector<Discussion, 1>::RemoveAtRandom(const Roll&, const char*);

// GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::ChooseByWeight(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x2bea460
// template District WeightedVector<District, 1>::ChooseByWeight(const Roll&, const char*) const;

// GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::GetTotalWeight()
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x2bea640
// template std::int32_t WeightedVector<District, 1>::GetTotalWeight() const;

// GameCore::Utilities::WeightedVector<GameCore::DistrictTypes, 1>::RemoveAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x2c9a690
// template District WeightedVector<District, 1>::RemoveAtRandom(const Roll&, const char*);

// GameCore::Utilities::WeightedVector<GameCore::GreatPersonClassTypes, 1>::RemoveAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x2c97140
// template GreatPersonClass WeightedVector<GreatPersonClass, 1>::RemoveAtRandom(const Roll&, const char*);

// GameCore::Utilities::WeightedVector<GameCore::GreatPersonIndividualTypes, 10>::ChooseAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/great_people/great_people.cpp
// // Linux XP2 RVA 0x29d4220
// Int ChooseAtRandom(std::span<const Int> candidates, Random& gameplay) {
//     if (candidates.empty()) throw std::invalid_argument("empty Great Person candidate list");
//     return candidates[gameplay.Get(std::uint16_t(candidates.size()))];
// }

// GameCore::Utilities::WeightedVector<GameCore::NamedDesertTypes, 1>::ChooseAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x2df2b10
// template NamedDesert WeightedVector<NamedDesert, 1>::ChooseAtRandom(const Roll&, const char*) const;

// GameCore::Utilities::WeightedVector<GameCore::NamedLakeTypes, 1>::ChooseAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x2df2d80
// template NamedLake WeightedVector<NamedLake, 1>::ChooseAtRandom(const Roll&, const char*) const;

// GameCore::Utilities::WeightedVector<GameCore::NamedMountainTypes, 1>::ChooseAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x2df2c40
// template NamedMountain WeightedVector<NamedMountain, 1>::ChooseAtRandom(const Roll&, const char*) const;

// GameCore::Utilities::WeightedVector<GameCore::NamedOceanTypes, 1>::ChooseAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x2df2ec0
// template NamedOcean WeightedVector<NamedOcean, 1>::ChooseAtRandom(const Roll&, const char*) const;

// GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::ChooseAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/rivers.cpp
// // Linux XP2 RVA 0x2dea300
// Id choose_river_at_random(std::span<const Id> choices, Random& gameplay) {
//     return choices[gameplay.Get(std::uint16_t(choices.size()))];
// }

// GameCore::Utilities::WeightedVector<GameCore::NamedSeaTypes, 1>::ChooseAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x2df3000
// template NamedSea WeightedVector<NamedSea, 1>::ChooseAtRandom(const Roll&, const char*) const;

// GameCore::Utilities::WeightedVector<GameCore::NamedVolcanoTypes, 1>::ChooseAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x2dd96f0
// template NamedVolcano WeightedVector<NamedVolcano, 1>::ChooseAtRandom(const Roll&, const char*) const;

// GameCore::Utilities::WeightedVector<GameCore::Player::RandomPromotionSelection, 20>::RemoveAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/espionage.cpp
// // Linux XP2 RVA 0x2baac60
// RandomPromotionSelection PlayerPromotions::RemoveAtRandom(
//         std::vector<RandomPromotionSelection>& pool, Random& rng) {
//     const auto index = rng.Get(static_cast<std::uint16_t>(pool.size()));
//     const auto result = pool.at(index);
//     pool.erase(pool.begin() + index);
//     return result;
// }

// GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::StableSortItems()
// src/c6/initialization/discovery.cpp
// // Linux XP2 RVA 0x2829c60
// void StableSortItems(InciteTargets& targets) {
//     std::stable_sort(targets.begin(), targets.end(), HigherInciteWeight);
// }

// GameCore::Utilities::WeightedVector<GameCore::QuestTypes, 1>::RemoveAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/quests/quests.cpp
// // Linux XP2 RVA 0x26a8d20
// Id RemoveAtRandom(std::vector<Id>& choices, Random& gameplay) {
//     if (choices.empty()) throw std::invalid_argument("empty quest choices");
//     const auto i = gameplay.Get(static_cast<std::uint16_t>(choices.size()));
//     const auto choice = choices[i];
//     choices.erase(choices.begin() + i);
//     return choice;
// }

// GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::RemoveAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/congress/congress.cpp
// // Linux XP2 RVA 0x2c4f3e0
// Int RemoveAtRandom(std::vector<Int>& pool, Random& gameplay) {
//     const auto index = gameplay.Get(static_cast<std::uint16_t>(pool.size()));
//     const auto value = pool.at(index);
//     pool.erase(pool.begin() + index);
//     return value;
// }

// GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::ChooseByWeight(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/research/research_init.cpp
// // Linux XP2 RVA 0x2a2e740
// TechId ChooseTechByWeight(std::span<const WeightedPrereq> pool, Random& gameplay) {
//     return WeightedDraw(pool, gameplay);
// }

// GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::GetTotalWeight()
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x2a316f0
// template std::int32_t WeightedVector<Tech, 1>::GetTotalWeight() const;

// GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::RemoveAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/research/research.cpp
// // Linux XP2 RVA 0x2b8e870
// TechId detail::RemoveAtRandom(Pool& pool, Random& gameplay) {
//     if (pool.empty()) throw std::invalid_argument("cannot draw from an empty pool");
//     const auto index = gameplay.Get(static_cast<std::uint16_t>(pool.size()));
//     const auto selected = pool[index];
//     Erase(pool, index);
//     return selected.id;
// }

// GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::RemoveAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x2c987b0
// template Unit WeightedVector<Unit, 1>::RemoveAtRandom(const Roll&, const char*);

// GameCore::Utilities::WeightedVector<char const*, 1>::ChooseAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x294d280
// template const char* WeightedVector<const char*, 1>::ChooseAtRandom(const Roll&, const char*) const;

// GameCore::Utilities::WeightedVector<int, 1>::ChooseByWeight(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/turn.cpp
// // Linux XP2 RVA 0x263ce80
// Id EventChoices::ChooseByWeight(Random& gameplay) const noexcept {
//     // XP2 truncates the bound to 16 bits, then subtracts full-width weights.
//     std::uint32_t remaining = gameplay.Get(static_cast<std::uint16_t>(GetTotalWeight()));
//     Id index = 0;
//     for (const auto& item : weights) {
//         index = item.index;
//         remaining -= item.weight;
//         if (static_cast<std::int32_t>(remaining) < 0) {
//             break;
//         }
//     }
//     return index;
// }

// GameCore::Utilities::WeightedVector<int, 1>::GetTotalWeight()
// src/c6/turn.cpp
// // Linux XP2 RVA 0x263ef30
// std::int32_t EventChoices::GetTotalWeight() const noexcept {
//     std::uint32_t sum = 0;
//     for (const auto& item : weights) {
//         sum += item.weight;
//     }
//     return static_cast<std::int32_t>(sum);
// }

// GameCore::Utilities::WeightedVector<int, 1>::ChooseAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/components/archaeology.cpp
// // Linux XP2 RVA 0x264cda0
// Id ChooseAtRandom(std::span<const Id> candidates, Random& gameplay) {
//     if (candidates.empty()) throw std::invalid_argument("empty artifact candidate list");
//     return candidates[gameplay.Get(std::uint16_t(candidates.size()))];
// }

// GameCore::Utilities::WeightedVector<int, 20>::ChooseByWeight(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x2b07ad0
// template std::int32_t WeightedVector<std::int32_t, 20>::ChooseByWeight(const Roll&, const char*) const;

// GameCore::Utilities::WeightedVector<int, 20>::GetTotalWeight()
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x2b08f80
// template std::int32_t WeightedVector<std::int32_t, 20>::GetTotalWeight() const;

// GameCore::Utilities::WeightedVector<int, 30>::ChooseAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/relics/relics.cpp
// // Linux XP2 RVA 0x297aaa0
// Int ChooseAtRandom(std::span<const Int> candidates, Random& gameplay) {
//     if (candidates.empty()) throw std::invalid_argument("empty relic candidate list");
//     return candidates[gameplay.Get(static_cast<std::uint16_t>(candidates.size()))];
// }

// GameCore::Utilities::WeightedVector<int, 50>::ChooseByWeight(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/initialization/starting_grants.cpp
// // Linux XP2 RVA 0x2b55830
// Id StartingGrants::ChooseByWeight(std::span<const WeightedChoice> choices) {
//     Hash roll = game.GetRandNum(static_cast<std::uint16_t>(GetTotalWeight(choices)));
//     Id selected = 0;
//     for (const auto& item : choices) {
//         selected = item.index;
//         roll -= item.weight;
//         if (static_cast<Id>(roll) < 0) break;
//     }
//     return selected;
// }

// GameCore::Utilities::WeightedVector<int, 50>::GetTotalWeight()
// src/c6/initialization/starting_grants.cpp
// // Linux XP2 RVA 0x2b55f40
// Id StartingGrants::GetTotalWeight(std::span<const WeightedChoice> choices) {
//     Hash total = 0;
//     for (const auto& item : choices) total += item.weight;
//     return static_cast<Id>(total);
// }

// GameCore::Utilities::WeightedVector<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 1>::ChooseByWeight(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x29feea0
// template std::string WeightedVector<std::string, 1>::ChooseByWeight(const Roll&, const char*) const;

// GameCore::Utilities::WeightedVector<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, 1>::GetTotalWeight()
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x29ff330
// template std::int32_t WeightedVector<std::string, 1>::GetTotalWeight() const;

// GameCore::Utilities::WeightedVector<unsigned int, 1>::ChooseByWeight(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x29fca20
// template std::uint32_t WeightedVector<std::uint32_t, 1>::ChooseByWeight(const Roll&, const char*) const;

// GameCore::Utilities::WeightedVector<unsigned int, 1>::GetTotalWeight()
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x29feb50
// template std::int32_t WeightedVector<std::uint32_t, 1>::GetTotalWeight() const;

// GameCore::Utilities::WeightedVector<unsigned int, 25>::ChooseByWeight(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x2a024d0
// template std::uint32_t WeightedVector<std::uint32_t, 25>::ChooseByWeight(const Roll&, const char*) const;

// GameCore::Utilities::WeightedVector<unsigned int, 25>::GetTotalWeight()
// src/c6/weighted/utilities_weighted_vector.cpp
// // Linux XP2 RVA 0x2a04860
// template std::int32_t WeightedVector<std::uint32_t, 25>::GetTotalWeight() const;
