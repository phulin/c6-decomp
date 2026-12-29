#pragma once

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"

namespace Types {

// An unsorted map stored as pairs in a vector with N inline slots. Civ6
// 0x33b0030 passes its own address to Vector::size, so the vector is at
// offset zero. The integers after N are the allocator's pool and tag, as in
// the vector's StaticHeapAllocator<1, 0>.
template<class K, class V, unsigned N, unsigned Pool, unsigned Tag, template<int, int> class Allocator>
class ArrayMap : private Vector<pair<K, V>, LinearAlloc::DefaultInlineStatic<pair<K, V>, N, Allocator<Pool, Tag>>> {
    using Storage = Vector<pair<K, V>, LinearAlloc::DefaultInlineStatic<pair<K, V>, N, Allocator<Pool, Tag>>>;

public:
    using value_type = pair<K, V>;
    using iterator = value_type*;
    using const_iterator = const value_type*;

    iterator begin() { return Storage::begin(); }
    const_iterator begin() const { return Storage::begin(); }
    iterator end();
    const_iterator end() const { return Storage::end(); }
    unsigned size() const;
    iterator find(const K& key);
    const_iterator find(const K& key) const;
};

// Linux Civ6 VA 0x3962470
template<class K, class V, unsigned N, unsigned Pool, unsigned Tag, template<int, int> class Allocator>
typename ArrayMap<K, V, N, Pool, Tag, Allocator>::iterator ArrayMap<K, V, N, Pool, Tag, Allocator>::end() {
    return Storage::end();
}

// Linux Civ6 VA 0x33b0030
template<class K, class V, unsigned N, unsigned Pool, unsigned Tag, template<int, int> class Allocator>
unsigned ArrayMap<K, V, N, Pool, Tag, Allocator>::size() const { return Storage::size(); }

// Linux Civ6 VA 0x31ede00
template<class K, class V, unsigned N, unsigned Pool, unsigned Tag, template<int, int> class Allocator>
typename ArrayMap<K, V, N, Pool, Tag, Allocator>::iterator ArrayMap<K, V, N, Pool, Tag, Allocator>::find(const K& key) {
    const iterator last = end();
    for (iterator entry = begin(); entry != last; ++entry) {
        if (entry->first == key) return entry;
    }
    return end();
}

// Linux Civ6 VA 0x31ec760
template<class K, class V, unsigned N, unsigned Pool, unsigned Tag, template<int, int> class Allocator>
typename ArrayMap<K, V, N, Pool, Tag, Allocator>::const_iterator ArrayMap<K, V, N, Pool, Tag, Allocator>::find(const K& key) const {
    const const_iterator last = end();
    for (const_iterator entry = begin(); entry != last; ++entry) {
        if (entry->first == key) return entry;
    }
    return end();
}

} // namespace Types
