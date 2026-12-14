# XP2 eastl::move_generic_iterator

Original specialization sites, retained for comparison with the shared template.

## `GameCore::Map::Terrain::CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)::BestPlotEntry* eastl::move_generic_iterator<false, false>::do_move<GameCore::Map::Terrain::CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)::BestPlotEntry*, GameCore::Map::Terrain::CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)::BestPlotEntry*>(GameCore::Map::Terrain::CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)::BestPlotEntry*, GameCore::Map::Terrain::CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)::BestPlotEntry*, GameCore::Map::Terrain::CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes, GameCore::RandomEventTypes)::BestPlotEntry*)`

`src/GameCore/Game/Climate/Manager.cpp`

~~~cpp
// Linux XP2 RVA 0x2df1b90
BestPlotEntry* BestPlotEntry::MoveGeneric(
    BestPlotEntry* first, BestPlotEntry* last, BestPlotEntry* out) {
    return MoveChooser(first, last, out);
}
~~~
