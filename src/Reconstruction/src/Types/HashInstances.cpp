#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashMap.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/VertexToIndex.inl"
#include "au/Types/HashInstances.cpp.h"

// Trade routes keep their graph in these tables.
template struct Types::HashMap<GameCore::Trade::Vertex, GameCore::Trade::Edge*, VertexToIndex, 51, 0>;
template struct Types::HashTable_Base<Types::_HashMapValueType<GameCore::Trade::Vertex, GameCore::Trade::Edge*>>;
template struct Types::HashTableView<Types::_HashMapValueType<GameCore::Trade::Vertex, GameCore::Trade::Edge*>>;
template class Types::ConstHashTableForwardIterator<Types::_HashMapValueType<GameCore::Trade::Vertex, GameCore::Trade::Edge*>>;

template struct Types::HashTable<GameCore::Trade::Edge*, 51, 0>;
template struct Types::HashTable_Base<GameCore::Trade::Edge*>;
template struct Types::HashTableView<GameCore::Trade::Edge*>;
template class Types::HashTableForwardIterator<GameCore::Trade::Edge*>;
template class Types::ConstHashTableForwardIterator<GameCore::Trade::Edge*>;

template struct Types::HashTable<unsigned char, 1, 0>;
template struct Types::HashTable_Base<unsigned char>;

// Script names are looked up in this table.
template class Types::ConstHashTableForwardIterator<unsigned char>;
