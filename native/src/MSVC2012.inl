#pragma once

#include "MSVC2012.hpp"

#include "Types/BitwiseHash.inl"

#include <string>

namespace std::MSVC2012 {

template<>
struct hash<unsigned long> : Detail::_Bitwise_hash<unsigned long> {};

template<>
struct hash<std::string> {
    // Linux XP2 RVA 0x20ead40
    size_t operator()(const std::string& key) const {
        return Detail::_Hash_seq(reinterpret_cast<const unsigned char*>(key.data()), key.size());
    }
};

// Linux XP2 RVA 0x241cd80
// Linux XP2 RVA 0x241cdb0
template<class Key, class Mapped, class H, class Eq, class Alloc>
unordered_map<Key, Mapped, H, Eq, Alloc>::unordered_map()
    : _Mybase(Detail::_Uhash_compare<Key, H, Eq>(H(), Eq()), Alloc()) {}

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


// Set operations used by the civic and technology prerequisite walks.
namespace Detail {

// Linux XP2 RVA 0x251fdd0
template<class Key, class H, class Eq>
_Uhash_compare<Key, H, Eq>::_Uhash_compare(H, Eq) {}

// Linux XP2 RVA 0x2520520
template<class Key, class H, class Eq>
size_t _Uhash_compare<Key, H, Eq>::operator()(const Key& key) const {
    return H{}(key);
}

template<class Key, class H, class Eq>
bool _Uhash_compare<Key, H, Eq>::operator()(const Key& lhs, const Key& rhs) const {
    return !Eq{}(lhs, rhs);
}

// Linux XP2 RVA 0x2449a70
// Linux XP2 RVA 0x2449d30
template<class Key, class Mapped, class Compare, class Alloc, bool Multi>
_Umap_traits<Key, Mapped, Compare, Alloc, Multi>::_Umap_traits(const Compare& compare)
    : Compare(compare) {}

// Linux XP2 RVA 0x251fe60
template<class Key, class Compare, class Alloc, bool Multi>
_Uset_traits<Key, Compare, Alloc, Multi>::_Uset_traits(const Compare& compare)
    : Compare(compare) {}

// Linux XP2 RVA 0x251fde0
template<class Traits>
_Hash<Traits>::_Hash(const typename Traits::key_compare& compare,
                    const typename Traits::allocator_type& alloc)
    : Traits(compare), _List(alloc), _Max_bucket_size(1.0f) {
    _Init(8);
}

// Linux XP2 RVA 0x251fe70
template<class Traits>
void _Hash<Traits>::_Init(size_type count) {
    _Vec.assign(2 * count, _Unchecked_end());
    _Mask = count - 1;
    _Maxidx = count;
}

// Linux XP2 RVA 0x251ffd0
template<class Traits>
auto _Hash<Traits>::_Unchecked_end() -> iterator { return _List.end(); }

// Linux XP2 RVA 0x2520120
template<class Traits>
auto _Hash<Traits>::end() -> iterator { return _List.end(); }

// Linux XP2 RVA 0x2520110
template<class Traits>
auto _Hash<Traits>::find(const key_type& key) -> iterator { return lower_bound(key); }

// Linux XP2 RVA 0x2520290
template<class Traits>
auto _Hash<Traits>::_Hashval(const key_type& key) const -> size_type {
    size_type slot = Traits::operator()(key) & _Mask;
    if (slot >= _Maxidx) slot -= (_Mask >> 1) + 1;
    return slot;
}

// Linux XP2 RVA 0x2520910
template<class Traits>
auto _Hash<Traits>::lower_bound(const key_type& key) -> iterator {
    const size_type slot = 2 * _Hashval(key);
    auto it = _Vec[slot];
    if (it == end()) return end();
    for (;;) {
        if (!Traits::operator()(*it, key)) return it;
        if (it == _Vec[slot + 1]) return end();
        ++it;
    }
}

// Bucket endpoints are inclusive. Splicing keeps iterators into the list valid.
template<class Traits>
void _Hash<Traits>::_Insert_bucket(iterator node, size_type bucket) {
    auto& first = _Vec[2 * bucket];
    auto& last = _Vec[2 * bucket + 1];
    if (first == end()) first = node;
    else _List.splice(std::next(last), _List, node);
    last = node;
}

// Linux XP2 RVA 0x25206e0
template<class Traits>
void _Hash<Traits>::_Reinsert() {
    for (auto it = _List.begin(); it != _List.end();) {
        const auto node = it++;
        _Insert_bucket(node, _Hashval(*node));
    }
}

// Linux XP2 RVA 0x25204a0
template<class Traits>
void _Hash<Traits>::_Check_size() {
    if (float(_List.size()) / _Maxidx <= _Max_bucket_size) return;
    auto count = _Maxidx;
    if (count < 512) count *= 8;
    else if (count < _Vec.max_size() / 2) count *= 2;
    _Init(count);
    _Reinsert();
}

// Linux XP2 RVA 0x2520130
template<class Traits>
auto _Hash<Traits>::insert(const key_type& key) -> std::pair<iterator, bool> {
    auto it = find(key);
    if (it != end()) return {it, false};
    const auto bucket = _Hashval(key);
    it = _List.emplace(end(), key);
    _Insert_bucket(it, bucket);
    _Check_size();
    return {it, true};
}

} // namespace Detail

// Linux XP2 RVA 0x2425860
template<class Key, class H, class Eq, class Alloc>
unordered_set<Key, H, Eq, Alloc>::unordered_set()
    : _Mybase(Detail::_Uhash_compare<Key, H, Eq>(H(), Eq()), Alloc()) {}

// Linux XP2 RVA 0x25200c0
template<class Key, class H, class Eq, class Alloc>
auto unordered_set<Key, H, Eq, Alloc>::insert(const Key& key) -> std::pair<iterator, bool> {
    return _Mybase::insert(key);
}

} // namespace std::MSVC2012
