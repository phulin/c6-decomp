# XP2 eastl::move_impl

Original specialization sites, retained for comparison with the shared template.

## `GameCore::Map::Terrain::CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)::BestPlotEntry* eastl::move_impl<false, std::__1::random_access_iterator_tag>::do_move<GameCore::Map::Terrain::CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)::BestPlotEntry*, GameCore::Map::Terrain::CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)::BestPlotEntry*>(GameCore::Map::Terrain::CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)::BestPlotEntry*, GameCore::Map::Terrain::CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)::BestPlotEntry*, GameCore::Map::Terrain::CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)::BestPlotEntry*)`

`src/GameCore/Game/Climate/Manager.cpp`

~~~cpp
// Linux XP2 RVA 0x2df1bb0
BestPlotEntry* BestPlotEntry::MoveImpl(
    BestPlotEntry* first, BestPlotEntry* last, BestPlotEntry* out) {
    return std::move(first, last, out);
}
~~~
