#pragma once

#include "MSVC2012.hpp"

#include "Types/BitwiseHash.inl"

#include <stdexcept>
#include <string>
#include <tuple>
#include <type_traits>

namespace std::MSVC2012 {

template<>
struct hash<unsigned> : Detail::_Bitwise_hash<unsigned> {};

template<>
struct hash<unsigned long> : Detail::_Bitwise_hash<unsigned long> {};

template<class T>
struct hash<T*> : Detail::_Bitwise_hash<T*> {};

template<>
struct hash<std::string> {
    // Linux XP2 RVA 0x20ead40
    size_t operator()(const std::string& key) const noexcept {
        return Detail::_Hash_seq(reinterpret_cast<const unsigned char*>(key.data()), key.size());
    }
};

// Linux XP2 RVA 0x241cd80
// Linux XP2 RVA 0x241cdb0
template<class Key, class Mapped, class H, class Eq, class Alloc>
unordered_map<Key, Mapped, H, Eq, Alloc>::unordered_map()
    : _Mybase(Detail::_Uhash_compare<Key, H, Eq>(H(), Eq()), Alloc()) {}

// XP2 0x29fc860, 0x29fc890. Multiple leaders can share an alias.
template<class Key, class Mapped, class H, class Eq, class Alloc>
unordered_multimap<Key, Mapped, H, Eq, Alloc>::unordered_multimap()
    : _Mybase(Detail::_Uhash_compare<Key, H, Eq>(H(), Eq()), Alloc()) {}

template<class Key, class Mapped, class H, class Eq, class Alloc>
template<class... Args>
auto unordered_multimap<Key, Mapped, H, Eq, Alloc>::emplace(Args&&... args)
    -> typename _Mybase::iterator {
    return _Mybase::emplace(std::forward<Args>(args)...).first;
}

// XP2 0x20e8930, 0x20e8960, 0x20e8990 and 0x20e89c0.
template<class M, class A>
unordered_map<unsigned, M, hash<unsigned>, std::equal_to<unsigned>, A>::unordered_map()
    : _Mybase(Detail::_Uhash_compare<unsigned, hash<unsigned>, std::equal_to<unsigned>>(
          hash<unsigned>(), std::equal_to<unsigned>()), A()) {}

// Linux XP2 RVA 0x20e89f0
// Linux XP2 RVA 0x20e8a50
// Linux XP2 RVA 0x20e8ab0
template<class M, class A>
M& unordered_map<unsigned, M, hash<unsigned>, std::equal_to<unsigned>, A>::operator[](unsigned&& key) {
    auto it = this->lower_bound(key);
    if (it == _Mybase::end())
        it = _Mybase::emplace(std::piecewise_construct, std::forward_as_tuple(std::move(key)),
                              std::tuple<>()).first;
    return it->second;
}

// Linux XP2 RVA 0x2d5a720
template<class M, class A>
M& unordered_map<unsigned, M, hash<unsigned>, std::equal_to<unsigned>, A>::operator[](const unsigned& key) {
    auto it = this->lower_bound(key);
    if (it == _Mybase::end())
        it = _Mybase::emplace(std::piecewise_construct, std::forward_as_tuple(key),
                              std::tuple<>()).first;
    return it->second;
}

// XP2 0x2439500, 0x2439570. A pair of inclusive endpoints per bucket.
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

template<class Traits>
auto _Hash<Traits>::_Key(const typename Traits::value_type& entry) -> const key_type& {
    if constexpr (std::is_same<typename Traits::value_type, key_type>::value) return entry;
    else return entry.first;
}

// XP2 requirement map 0x241e000
template<class Traits>
void _Hash<Traits>::clear() noexcept {
    _List.clear();
    _Init(8);
}

// XP2 0x244e4e0, 0x244e4f0
template<class Traits>
float _Hash<Traits>::max_load_factor() const { return _Max_bucket_size; }

template<class Traits>
auto _Hash<Traits>::size() const -> size_type { return _List.size(); }

// XP2 0x241ddc0
template<class Traits>
void _Hash<Traits>::reserve(size_type count) {
    rehash(static_cast<size_type>(static_cast<float>(count) / max_load_factor() + 0.5f));
}

// XP2 0x244e390
template<class Traits>
void _Hash<Traits>::rehash(size_type count) {
    const auto limit = _Vec.max_size() / 4;
    size_type buckets = 8;
    while (buckets < count && buckets < limit) buckets *= 2;
    if (buckets < count) throw std::length_error("invalid hash bucket count");
    const float elements = static_cast<float>(size());
    while (buckets < limit && elements / buckets > max_load_factor()) buckets *= 2;
    _Init(buckets);
    _Reinsert();
}

// XP2 0x2d5a780
template<class Traits>
auto _Hash<Traits>::begin() -> iterator { return _List.begin(); }

// Linux XP2 RVA 0x241bb10
template<class Traits>
auto _Hash<Traits>::begin() const -> const_iterator { return _List.begin(); }

// XP2 0x241e030, 0x244f580, 0x244f590
template<class Traits>
auto _Hash<Traits>::end() const -> const_iterator { return _List.end(); }

template<class Traits>
auto _Hash<Traits>::_Begin(size_type bucket) const -> const_iterator {
    return _Vec[2 * bucket];
}

template<class Traits>
auto _Hash<Traits>::_End(size_type bucket) const -> const_iterator {
    const_iterator last = _Vec[2 * bucket + 1];
    return last == end() ? last : std::next(last);
}

// XP2 0x241e020, 0x244f4d0
template<class Traits>
auto _Hash<Traits>::find(const key_type& key) const -> const_iterator { return lower_bound(key); }

template<class Traits>
auto _Hash<Traits>::lower_bound(const key_type& key) const -> const_iterator {
    const auto bucket = _Hashval(key);
    for (auto it = _Begin(bucket); it != _End(bucket); ++it) {
        if (!Traits::operator()(_Key(*it), key)) {
            if (!Traits::operator()(key, _Key(*it))) return it;
            break;
        }
    }
    return end();
}

// XP2 0x29fd0d0. Equal entries are adjacent within their bucket.
template<class Traits>
auto _Hash<Traits>::equal_range(const key_type& key) const
    -> std::pair<const_iterator, const_iterator> {
    const auto bucket = _Hashval(key);
    for (auto first = _Begin(bucket); first != _End(bucket); ++first) {
        if (Traits::operator()(_Key(*first), key)) continue;
        auto last = first;
        while (last != _End(bucket) && !Traits::operator()(key, _Key(*last))) ++last;
        if (first != last) return {first, last};
        break;
    }
    return {end(), end()};
}

template<class Traits> constexpr bool is_multimap = false;
template<class K, class V, class C, class A>
constexpr bool is_multimap<_Umap_traits<K, V, C, A, true>> = true;

// XP2 0x241dfc0 and 0x244e560 construct before checking for duplicates.
template<class Traits>
template<class... Args>
auto _Hash<Traits>::emplace(Args&&... args) -> std::pair<iterator, bool> {
    _List.emplace_front(std::forward<Args>(args)...);
    auto node = _List.begin();
    const auto& key = _Key(*node);
    size_type bucket;
    try {
        bucket = _Hashval(key);
        if constexpr (is_multimap<Traits>) {
            _Insert_bucket(node, bucket);
        } else {
            auto it = _Vec[2 * bucket];
            if (it != end()) {
                auto current = _Vec[2 * bucket + 1];
                for (;;) {
                    if (!Traits::operator()(key, _Key(*current)) && !Traits::operator()(_Key(*current), key)) {
                        _List.pop_front();
                        return {current, false};
                    }
                    if (current == it) break;
                    --current;
                }
            }
        }
    } catch (...) {
        _List.pop_front();
        throw;
    }
    if constexpr (!is_multimap<Traits>) _Insert_bucket(node, bucket);
    _Check_size();
    return {node, true};
}

// Linux XP2 RVA 0x2520910
template<class Traits>
auto _Hash<Traits>::lower_bound(const key_type& key) -> iterator {
    const size_type slot = 2 * _Hashval(key);
    auto it = _Vec[slot];
    if (it == end()) return end();
    for (;;) {
        if (!Traits::operator()(_Key(*it), key)) return it;
        if (it == _Vec[slot + 1]) return end();
        ++it;
    }
}

// Bucket endpoints are inclusive. Splicing keeps iterators into the list valid.
template<class Traits>
void _Hash<Traits>::_Insert_bucket(iterator node, size_type bucket) {
    auto& first = _Vec[2 * bucket];
    auto& last = _Vec[2 * bucket + 1];
    if constexpr (is_multimap<Traits>) {
        // XP2 0x29fcc80 searches backwards and appends to an equal range.
        auto pos = first;
        if (first != end()) {
            pos = std::next(last);
            while (pos != first && Traits::operator()(_Key(*node), _Key(*std::prev(pos))))
                --pos;
        }
        const bool append = first == end() || pos == std::next(last);
        _List.splice(pos, _List, node);
        if (append) last = node;
        if (pos == first) first = node;
        return;
    }
    if constexpr (!std::is_same<typename Traits::value_type, key_type>::value) {
        // XP2 0x244e810 inserts at the low end of an existing map bucket.
        _List.splice(first, _List, node);
        if (first == end()) last = node;
        first = node;
        return;
    }
    if (first == end()) first = node;
    else _List.splice(std::next(last), _List, node);
    last = node;
}

// Linux XP2 RVA 0x25206e0
template<class Traits>
void _Hash<Traits>::_Reinsert() {
    if constexpr (!std::is_same<typename Traits::value_type, key_type>::value) {
        // XP2 0x244e500 moves each original node out of the unindexed prefix.
        for (auto remaining = _List.size(); remaining; --remaining) {
            auto node = _List.begin();
            _Insert_bucket(node, _Hashval(_Key(*node)));
        }
        return;
    }
    for (auto it = _List.begin(); it != _List.end();) {
        const auto node = it++;
        _Insert_bucket(node, _Hashval(_Key(*node)));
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
