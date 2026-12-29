#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/SDKSources/EASTL/EASTL/vector_map.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"

#include <EASTL/fixed_vector.h>
#include <EASTL/hash_map.h>
#include <EASTL/map.h>
#include <EASTL/vector.h>
#include <utility>

namespace Data { class TypedVariantMap; class VariantMap; }

// Text forms of saved values, used by desync reports.

AutoVariableString& operator<<(AutoVariableString& saveTo, const AutoVariableString& readFrom);
AutoVariableString& operator<<(AutoVariableString& saveTo, const bool& readFrom);
AutoVariableString& operator<<(AutoVariableString& saveTo, const unsigned char& readFrom);
AutoVariableString& operator<<(AutoVariableString& saveTo, const short& readFrom);
AutoVariableString& operator<<(AutoVariableString& saveTo, const int& readFrom);
AutoVariableString& operator<<(AutoVariableString& saveTo, const unsigned& readFrom);
AutoVariableString& operator<<(AutoVariableString& saveTo, const float& readFrom);
AutoVariableString& operator<<(AutoVariableString& saveTo, const Data::TypedVariantMap& readFrom);
AutoVariableString& operator<<(AutoVariableString& saveTo, const Data::VariantMap& readFrom);
AutoVariableString& operator<<(AutoVariableString& saveTo, const GameCore::PlayerTypes& readFrom);

namespace GameCore::Game::Climate {
class CarbonSequestered;
class Drought;
class OneOff;
class ResourceConsumed;
class Storm;
}
namespace GameCore::Pathfinder { class ResultNode; }

AutoVariableString& operator<<(AutoVariableString& saveTo, const GameCore::Pathfinder::ResultNode& readFrom);
AutoVariableString& operator<<(AutoVariableString& saveTo, const GameCore::ResourceTypes& readFrom);
AutoVariableString& operator<<(AutoVariableString& saveTo, const GameCore::DeforestationTypes& readFrom);
AutoVariableString& operator<<(AutoVariableString& saveTo, const GameCore::Game::Climate::ResourceConsumed& readFrom);
AutoVariableString& operator<<(AutoVariableString& saveTo, const GameCore::Game::Climate::CarbonSequestered& readFrom);
AutoVariableString& operator<<(AutoVariableString& saveTo, const GameCore::Game::Climate::Storm& readFrom);
AutoVariableString& operator<<(AutoVariableString& saveTo, const GameCore::Game::Climate::OneOff& readFrom);
AutoVariableString& operator<<(AutoVariableString& saveTo, const GameCore::Game::Climate::Drought& readFrom);

namespace AutoVariable {

// Linux XP2 RVA 0x2a0daa0
template<class Container>
AutoVariableString& toStringVec(AutoVariableString& saveTo, const Container& readFrom) {
    saveTo += "{";
    for (auto it = readFrom.begin(); it != readFrom.end(); ++it) {
        if (it != readFrom.begin()) saveTo += AutoVariableString(", ");
        saveTo += "(";
        saveTo << *it;
        saveTo += ")";
    }
    saveTo += "}";
    return saveTo;
}

// Linux XP2 RVA 0x28a24b0
template<class Container, class T>
AutoVariableString& toStringArray(AutoVariableString& saveTo, Container& readFrom) {
    saveTo += "{";
    for (const T* it = readFrom.begin(); it != readFrom.end(); ++it) {
        if (it != readFrom.begin()) saveTo += AutoVariableString(", ");
        saveTo += "(";
        saveTo << *it;
        saveTo += ")";
    }
    saveTo += "}";
    return saveTo;
}

// Linux XP2 RVA 0x2699be0
// Linux XP2 RVA 0x2ac7a60
// Linux XP2 RVA 0x2bb23c0
template<class Map>
AutoVariableString& toStringMap(AutoVariableString& saveTo, const Map& source) {
    saveTo += "{";
    typename Map::const_iterator it;
    for (it = source.begin(); it != source.end(); ++it) {
        if (it != source.begin()) saveTo += AutoVariableString(", ");
        saveTo += "(";
        saveTo << it->first;
        saveTo += " : ";
        saveTo << it->second;
        saveTo += ")";
    }
    saveTo += "}";
    return saveTo;
}

// Linux XP2 RVA 0x2a60360
template<class Pair>
AutoVariableString& toStringPair(AutoVariableString& saveTo, const Pair& source) {
    saveTo += "(";
    saveTo << source.first;
    saveTo += " : ";
    saveTo << source.second;
    saveTo += ")";
    return saveTo;
}

} // namespace AutoVariable

// Linux XP2 RVA 0x1fedcc0
template<class T, class A>
AutoVariableString& operator<<(AutoVariableString& saveTo, const Types::Vector<T, A>& readFrom) {
    return AutoVariable::toStringVec(saveTo, readFrom);
}

// Linux XP2 RVA 0x20456e0
template<class T, class A>
AutoVariableString& operator<<(AutoVariableString& saveTo, const eastl::vector<T, A>& readFrom) {
    return AutoVariable::toStringVec(saveTo, readFrom);
}

// Linux XP2 RVA 0x2a0d770
template<class T, size_t N, bool Overflow, class A>
AutoVariableString& operator<<(AutoVariableString& saveTo, const eastl::fixed_vector<T, N, Overflow, A>& readFrom) {
    return AutoVariable::toStringVec(saveTo, readFrom);
}

// Linux XP2 RVA 0x28a24a0
template<class T, size_t N>
AutoVariableString& operator<<(AutoVariableString& saveTo, const Types::StaticArray<T, N>& readFrom) {
    return AutoVariable::toStringArray<const Types::StaticArray<T, N>, T>(saveTo, readFrom);
}

// Linux XP2 RVA 0x2699bd0
template<class K, class V, class Compare, class A>
AutoVariableString& operator<<(AutoVariableString& saveTo, const eastl::map<K, V, Compare, A>& readFrom) {
    return AutoVariable::toStringMap(saveTo, readFrom);
}

// Linux XP2 RVA 0x2ac7a50
template<class K, class V, class Compare, class A>
AutoVariableString& operator<<(AutoVariableString& saveTo, const eastl::vector_map<K, V, Compare, A>& readFrom) {
    return AutoVariable::toStringMap(saveTo, readFrom);
}

// Linux XP2 RVA 0x2bb23b0
template<class K, class V, class Hash, class Equal>
AutoVariableString& operator<<(AutoVariableString& saveTo, const eastl::hash_map<K, V, Hash, Equal>& readFrom) {
    return AutoVariable::toStringMap(saveTo, readFrom);
}

// Linux XP2 RVA 0x2a60350
template<class A, class B>
AutoVariableString& operator<<(AutoVariableString& saveTo, const eastl::pair<A, B>& readFrom) {
    return AutoVariable::toStringPair(saveTo, readFrom);
}

// Linux XP2 RVA 0x2c31f00
template<class V, unsigned Pool, unsigned Tag>
AutoVariableString& operator<<(AutoVariableString& saveTo, const Types::HashTable<V, Pool, Tag>& readFrom) {
    saveTo += "{";
    const auto first = readFrom.begin();
    const auto last = readFrom.end();
    for (auto it = first; it != last; ++it) {
        if (it != first) saveTo += ", ";
        saveTo += "(";
        saveTo << it.key();
        saveTo += " : ";
        saveTo << it.value();
        saveTo += ")";
    }
    saveTo += "}";
    return saveTo;
}
