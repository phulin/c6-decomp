#pragma once

#ifdef C6_STD_HASH
#include <functional>
#include <memory>
namespace std { namespace MSVC2012 { namespace Detail {
template<class Key> using _Bitwise_hash = std::_Bitwise_hash<Key>;
} } }
#else

#include <cstddef>
#include <cstdint>
#include <memory>

namespace std::MSVC2012::Detail {

// Linux XP2 RVA 0x20ea2f0
inline size_t _Hash_seq(const unsigned char* bytes, size_t count) {
    uint32_t value = 0x811c9dc5u;
    for (unsigned i = 0; i < count; ++i)
        value = (value ^ bytes[i]) * 0x1000193u;
    return value;
}

template<class Key>
struct _Bitwise_hash {
    // Linux XP2 RVA 0x2bfcd30
    size_t operator()(const Key& key) const {
        return _Hash_seq(reinterpret_cast<const unsigned char*>(std::addressof(key)), sizeof(key));
    }
};

} // namespace std::MSVC2012::Detail
#endif

#ifdef C6_STD_HASH
namespace std { namespace MSVC2012 { using std::hash; } }
#else
#include <initializer_list>
#include <functional>
#include <list>
#include <memory>
#include <utility>
#include <vector>

// XP2's ASL.MSVCXhash2012.h uses libc++ list nodes and a separate bucket
// index. Keep the namespace explicit alongside libc++'s own hash tables.
namespace std::MSVC2012 {

namespace Detail {

// All observed policies, including LookupKeyHasher, use both false
// specializations (XP2 DIEs 0x6d48a and 0x6d4e7 for unsigned int).
template<bool, class H> class _Hash_oper1;
template<class H> class _Hash_oper1<false, H> {};

template<bool, class H, class Eq> class _Hash_oper2;
template<class H, class Eq>
class _Hash_oper2<false, H, Eq> : public _Hash_oper1<false, H> {};

template<class Key, class H, class Eq>
class _Uhash_compare : public _Hash_oper2<false, H, Eq> {
public:
    _Uhash_compare() = default;
    _Uhash_compare(H, Eq);
    size_t operator()(const Key& key) const;
    bool operator()(const Key& lhs, const Key& rhs) const;
};

template<class Key, class Mapped, class Compare, class Alloc, bool Multi>
class _Umap_traits;

// XP2 DIEs 0x6c9fe (map) and 0x6e3bfd4 (set), lines 1970-1974.
template<class Traits>
class _Hash : public Traits {
    using _Mylist = std::list<typename Traits::value_type, typename Traits::allocator_type>;
    using _Myvec = std::vector<typename Traits::iterator>;

public:
    using size_type = typename _Mylist::size_type;
    using iterator = typename Traits::iterator;
    using const_iterator = typename _Mylist::const_iterator;
    using key_type = typename Traits::key_type;
    _Hash() = default;
    _Hash(const typename Traits::key_compare& compare, const typename Traits::allocator_type& alloc);
    iterator find(const key_type& key);
    const_iterator find(const key_type& key) const;
    std::pair<const_iterator, const_iterator> equal_range(const key_type& key) const;
    iterator begin();
    const_iterator begin() const;
    const_iterator end() const;
    void clear() noexcept;
    size_type size() const;
    float max_load_factor() const;
    void rehash(size_type count);
    void reserve(size_type count);
    template<class... Args>
    std::pair<iterator, bool> emplace(Args&&... args);
    iterator lower_bound(const key_type& key);
    const_iterator lower_bound(const key_type& key) const;
    std::pair<iterator, bool> insert(const key_type& key);
    std::pair<iterator, bool> insert(typename Traits::value_type&& value);
    template<class Iterator>
    void insert(Iterator first, Iterator last);
    iterator end();
    iterator erase(const_iterator node);

protected:
    void _Init(size_type count);
    size_type _Hashval(const key_type& key) const;
    const_iterator _Begin(size_type bucket) const;
    const_iterator _End(size_type bucket) const;
    static const key_type& _Key(const typename Traits::value_type& entry);
    iterator _Unchecked_end();
    iterator _Make_iter(const_iterator node) const;
    void _Reinsert();
    void _Check_size();
    void _Insert_bucket(iterator node, size_type bucket);
    void _Erase_bucket(iterator node, size_type bucket);
    _Mylist _List;
    _Myvec _Vec;
    size_type _Mask;
    size_type _Maxidx;
    float _Max_bucket_size;
};

} // namespace Detail

template<class Key> struct hash;

} // namespace std::MSVC2012

#include <stdexcept>
#include <string>
#include <tuple>
#include <type_traits>

namespace std::MSVC2012 {

template<>
struct hash<int> : Detail::_Bitwise_hash<int> {};

template<>
struct hash<unsigned> : Detail::_Bitwise_hash<unsigned> {};

template<>
struct hash<std::uint64_t> : Detail::_Bitwise_hash<std::uint64_t> {};

template<class T>
struct hash<T*> : Detail::_Bitwise_hash<T*> {};

template<>
struct hash<std::string> {
    // Linux XP2 RVA 0x20ead40
    size_t operator()(const std::string& key) const noexcept {
        return Detail::_Hash_seq(reinterpret_cast<const unsigned char*>(key.data()), key.size());
    }
};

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

// Linux XP2 RVA 0x290ac40
template<class Traits>
template<class Iterator>
void _Hash<Traits>::insert(Iterator first, Iterator last) {
    for (; first != last; ++first) emplace(*first);
}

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
    if (_Maxidx <= slot) slot -= (_Mask >> 1) + 1;
    return slot;
}

template<class Traits>
auto _Hash<Traits>::_Key(const typename Traits::value_type& entry) -> const key_type& {
    return C6If(std::is_same<typename Traits::value_type, key_type>(),
        [&](auto id) -> const key_type& { return id(entry); },
        [&](auto id) -> const key_type& { return id(entry).first; });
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

// Linux XP2 RVA 0x20f3e80
template<class Traits>
auto _Hash<Traits>::lower_bound(const key_type& key) const -> const_iterator {
    const auto bucket = _Hashval(key);
    for (auto it = _Begin(bucket); it != _End(bucket); ++it) {
        if (!Traits::operator()(_Key(*it), key))
            return Traits::operator()(key, _Key(*it)) ? end() : it;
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
        if (is_multimap<Traits>) {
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
    if (!is_multimap<Traits>) _Insert_bucket(node, bucket);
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
    if (is_multimap<Traits>) {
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
    // XP2 0x2520140 (set) and 0x244e560 (map) insert at the low end of an
    // existing bucket. The first entry of a bucket goes to the end of the list.
    _List.splice(first, _List, node);
    if (first == end()) last = node;
    first = node;
}

// Linux XP2 RVA 0x25206e0
template<class Traits>
void _Hash<Traits>::_Reinsert() {
    // Each original node moves out of the unindexed prefix.
    for (auto remaining = _List.size(); remaining; --remaining) {
        auto node = _List.begin();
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
    _List.push_front(key);
    it = _List.begin();
    _Insert_bucket(it, bucket);
    _Check_size();
    return {it, true};
}

// XP2 0x2d75720 adds a moved entry.
template<class Traits>
auto _Hash<Traits>::insert(typename Traits::value_type&& value) -> std::pair<iterator, bool> {
    return emplace(std::move(value));
}

// XP2 0x2d5b560. Erasing an empty range drops the const without changing the list.
template<class Traits>
auto _Hash<Traits>::_Make_iter(const_iterator node) const -> iterator {
    return const_cast<_Mylist&>(_List).erase(node, node);
}

// XP2 0x2d5b5f0
template<class Traits>
void _Hash<Traits>::_Erase_bucket(iterator node, size_type bucket) {
    auto& first = _Vec[2 * bucket];
    auto& last = _Vec[2 * bucket + 1];
    if (first == node) {
        if (last == node) {
            first = _Unchecked_end();
            last = _Unchecked_end();
        } else {
            ++first;
        }
    } else if (last == node) {
        --last;
    }
}

// XP2 0x2d5a6d0
template<class Traits>
auto _Hash<Traits>::erase(const_iterator node) -> iterator {
    const auto bucket = _Hashval(_Key(*node));
    _Erase_bucket(_Make_iter(node), bucket);
    return _List.erase(node);
}

} // namespace Detail

} // namespace std::MSVC2012
#endif
