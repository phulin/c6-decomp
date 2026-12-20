#pragma once

#include "MSVC2012.hpp"

namespace std::MSVC2012 {

// XP2 0x2439500, 0x2439570. A pair of inclusive endpoints per bucket.
template<class M, class A>
unordered_map<unsigned, M, hash<unsigned>, std::equal_to<unsigned>, A>::unordered_map() {
    this->_Max_bucket_size = 1.0f;
    _Init(8);
}

template<class M, class A>
void unordered_map<unsigned, M, hash<unsigned>, std::equal_to<unsigned>, A>::_Init(size_t count) {
    this->_Vec.assign(2 * count, this->_List.end());
    this->_Mask = count - 1;
    this->_Maxidx = count;
}

// XP2 0x20ea2e0, 0x20ea2f0 and 0x2439b00.
template<class M, class A>
size_t unordered_map<unsigned, M, hash<unsigned>, std::equal_to<unsigned>, A>::_Hashval(unsigned key) const {
    unsigned value = 0x811c9dc5u;
    for (int i = 0; i < 4; ++i) {
        value = (value ^ (key & 255u)) * 0x1000193u;
        key >>= 8;
    }
    return value & this->_Mask;
}

template<class M, class A>
auto unordered_map<unsigned, M, hash<unsigned>, std::equal_to<unsigned>, A>::end() const -> const_iterator {
    return this->_List.end();
}

// XP2 0x2439a30, 0x2439a50.
template<class M, class A>
auto unordered_map<unsigned, M, hash<unsigned>, std::equal_to<unsigned>, A>::find(const unsigned& key) const -> const_iterator {
    const auto slot = 2 * _Hashval(key);
    auto it = this->_Vec[slot];
    if (it == end()) return end();
    for (;;) {
        if (it->first == key) return it;
        if (it == this->_Vec[slot + 1]) return end();
        ++it;
    }
}

// XP2 0x2440f10. Keep each bucket contiguous without copying the mapped owner.
template<class M, class A>
void unordered_map<unsigned, M, hash<unsigned>, std::equal_to<unsigned>, A>::_Insert(iterator node) {
    const auto slot = 2 * _Hashval(node->first);
    auto& first = this->_Vec[slot];
    auto& last = this->_Vec[slot + 1];
    if (first == end()) first = node;
    else this->_List.splice(std::next(last), this->_List, node);
    last = node;
}

template<class M, class A>
auto unordered_map<unsigned, M, hash<unsigned>, std::equal_to<unsigned>, A>::emplace(unsigned key, const M& value)
    -> std::pair<const_iterator, bool> {
    auto found = find(key);
    if (found != end()) return {found, false};
    auto node = this->_List.emplace(end(), key, value);
    _Insert(node);
    // XP2 0x24411d0. Growth changes the bucket mask, preserving list nodes.
    const auto count = this->_Maxidx;
    if (float(this->_List.size()) / count > this->_Max_bucket_size) {
        _Init(count < 512 ? count * 8 : count * 2);
        for (auto it = this->_List.begin(); it != end(); )
            _Insert(it++);
    }
    return {node, true};
}

} // namespace std::MSVC2012
