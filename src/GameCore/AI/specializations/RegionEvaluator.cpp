// XP2 GameCore::AI::RegionEvaluator
// Original specialization sites, retained for comparison with the shared template.

// GameCore::AI::RegionEvaluator<GameCore::Barbarian::CampLocationEvaluation, int>::Execute(unsigned int)
// src/c6/npc.cpp
// // Linux XP2 RVA 0x283c780
// void CampRegion::Execute(const BarbarianManager& manager) {
//     has_location = false;
//     std::ranges::fill(sites, CampSite{});
//     if (id != -1) {
//         std::size_t filled = 0;
//         Int scratch = 0;
//         for (Int i = 0; i < static_cast<Int>(manager.plots.size()); ++i) {
//             if (manager.plots[i].region != id) continue;
//             if (filled == sites.size()) break;
//             has_location |= manager.EvaluateRegionPlot(*manager.player->world.map.GetPlot(i),
//                                                        sites[filled++], scratch);
//         }
//     }
//     std::stable_sort(sites.begin(), sites.end());
//     complete = true;
// }
