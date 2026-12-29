#pragma once

#include "Reconstruction/inc/EastlVectorMap.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.parts/SparsePlotData.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.parts/Queue.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.parts/WeightedVector.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.parts/Associative.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/StaticBitField.inl"
#include <EASTL/list.h>
#include <EASTL/hash_map.h>
#include <EASTL/map.h>

#include <utility>

namespace Serialization {

// Linux XP2 RVA 0x2bb1940
// Linux XP2 RVA 0x269ab20
template<class ElementType, class Container>
void SerializeToAssociativeContainer(IStream& stream, Container& container) {
    container.clear();
    unsigned count = 0;
    stream >> count;
    for (unsigned i = 0; i < count; ++i) {
        ElementType element;
        stream >> element;
        container.insert(element);
    }
}

// Linux XP2 RVA 0x2bb1930
template<class Key, class Value>
IStream& operator>>(IStream& stream, eastl::hash_map<Key, Value>& map) {
    SerializeToAssociativeContainer<eastl::pair<Key, Value>>(stream, map);
    return stream;
}

// Linux XP2 RVA 0x269ab10
template<class Key, class Value>
IStream& operator>>(IStream& stream, eastl::map<Key, Value>& map) {
    SerializeToAssociativeContainer<eastl::pair<Key, Value>>(stream, map);
    return stream;
}

// Linux XP2 RVA 0x21abe80
template<class Key, class Value>
OStream& operator<<(OStream& stream, const eastl::map<Key, Value>& map) {
    using Writer = SerializeFromAssociativeContainer<eastl::pair<Key, Value>, const eastl::map<Key, Value>>;
    eastl::for_each(map.begin(), map.end(), Writer(stream, map));
    return stream;
}

// Linux XP2 RVA 0x2abc770
template<class Key, class Value>
IStream& operator>>(IStream& stream, eastl::vector_map<Key, Value>& map) {
    SerializeToAssociativeContainer<eastl::pair<Key, Value>>(stream, map);
    return stream;
}

// A list has no room to reserve.
// Linux XP2 RVA 0x293a020
// Linux XP2 RVA 0x293a460
template<class T, class Container>
void SerializeToSequenceContainer(IStream& stream, eastl::list<T>& container) {
    container.clear();
    unsigned count = 0;
    stream >> count;
    for (unsigned i = 0; i < count; ++i) {
        container.push_back();
        stream >> container.back();
    }
}

// Linux XP2 RVA 0x2939c20
// Linux XP2 RVA 0x293a210
template<class T>
IStream& operator>>(IStream& stream, eastl::list<T>& values) {
    SerializeToSequenceContainer<T, eastl::list<T>>(stream, values);
    return stream;
}

// Linux XP2 RVA 0x2938630
// Linux XP2 RVA 0x2938690
template<class T>
OStream& operator<<(OStream& stream, const eastl::list<T>& values) {
    using Writer = SerializeFromSequenceContainer<const T, const eastl::list<T>>;
    eastl::for_each(values.begin(), values.end(), Writer(stream, values));
    return stream;
}

// Linux XP2 RVA 0x282b5d0
template<class T, int N>
IStream& operator>>(IStream& stream, GameCore::Utilities::WeightedVector<T, N>& values) {
    values.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x28290b0
template<class T, int N>
OStream& operator<<(OStream& stream, const GameCore::Utilities::WeightedVector<T, N>& values) {
    values.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x21abf00
template<class T, T BITS>
IStream& operator>>(IStream& stream, ::Types::StaticBitField<T, BITS>& bits) {
    unsigned count;
    stream >> count;
    for (unsigned i = 0; i < count; ++i) {
        unsigned bit;
        stream >> bit;
        if (bit < static_cast<unsigned>(BITS)) bits.SetBit(bit);
    }
    return stream;
}

// Linux XP2 RVA 0x2b9fe60
template<class First, class Second>
IStream& operator>>(IStream& stream, std::pair<First, Second>& value) {
    stream >> value.first;
    stream >> value.second;
    return stream;
}

// Linux XP2 RVA 0x2b9ffd0
template<class First, class Second>
OStream& operator<<(OStream& stream, const std::pair<First, Second>& value) {
    stream << value.first;
    stream << value.second;
    return stream;
}

// Linux XP2 RVA 0x2a8a770
template<class T>
IStream& operator>>(IStream& stream, GameCore::Utilities::Queue<T, 4>& queue) {
    queue.Clear();
    unsigned count = 0;
    stream >> count;
    for (unsigned i = 0; i < count; ++i) {
        T value;
        stream >> value;
        queue.PushBack(value);
    }
    return stream;
}

// Linux XP2 RVA 0x2a8a7e0
template<class T>
OStream& operator<<(OStream& stream, const GameCore::Utilities::Queue<T, 4>& queue) {
    stream << queue.GetSize();
    for (auto item = queue.Begin(); item != queue.End(); ++item) stream << *item;
    return stream;
}

// Linux XP2 RVA 0x2988c70
template<class T>
IStream& operator>>(IStream& stream, GameCore::Game::DiplomaticRelationship<T>& value) {
    stream >> value.Value;
    stream >> value.GameTurn;
    return stream;
}

// Linux XP2 RVA 0x298beb0
template<class T>
OStream& operator<<(OStream& stream, const GameCore::Game::DiplomaticRelationship<T>& value) {
    stream << value.Value;
    stream << value.GameTurn;
    return stream;
}

// Linux XP2 RVA 0x2ddf8f0
template<class T>
IStream& operator>>(IStream& stream, GameCore::Map::SparsePlotData<T>& data) {
    GameCore::Map::SparsePlotData<T>::Deserialize(stream, data);
    return stream;
}

// Linux XP2 RVA 0x2ddfbf0
// Linux XP2 RVA 0x2ddbab0
template<class T>
OStream& operator<<(OStream& stream, const GameCore::Map::SparsePlotData<T>& data) {
    GameCore::Map::SparsePlotData<T>::Serialize(stream, data);
    return stream;
}

// Linux XP2 RVA 0x212bc70
template<class Site, class Plot>
IStream& operator>>(IStream& stream, GameCore::AI::RegionEvaluator<Site, Plot>& evaluator) {
    evaluator.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x212c1d0
template<class Site, class Plot>
OStream& operator<<(OStream& stream, const GameCore::AI::RegionEvaluator<Site, Plot>& evaluator) {
    evaluator.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x2c2aa80
template<class T>
IStream& operator>>(IStream& stream, ::Types::HashTable<T, 1, 0>& table) {
    table.Clear();
    unsigned count = 0;
    stream >> count;
    table.Reserve(count);
    for (unsigned i = 0; i < count; ++i) {
        unsigned key = 0;
        T value;
        stream >> key;
        stream >> value;
        table.Set(key, value);
    }
    return stream;
}

// Linux XP2 RVA 0x2c2a190
template<class T>
OStream& operator<<(OStream& stream, const ::Types::HashTable<T, 1, 0>& table) {
    stream << static_cast<unsigned>(table.size());
    for (auto item = table.begin(); item != table.end(); ++item) {
        stream << static_cast<unsigned>(item.key());
        stream << item.value();
    }
    return stream;
}

} // namespace Serialization
