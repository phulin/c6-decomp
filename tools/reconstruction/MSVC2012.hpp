#pragma once

#include <functional>
#include <list>
#include <memory>
#include <utility>
#include <vector>

// XP2's ASL.MSVCXhash2012.h uses libc++ list nodes and a separate bucket
// index. Keep the namespace explicit alongside libc++'s own hash tables.
// Unsigned map operations used by FactoryRepository live in MSVC2012.inl.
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
class _Uhash_compare : public _Hash_oper2<false, H, Eq> {};

template<class Key, class Mapped, class Compare, class Alloc, bool Multi>
class _Umap_traits : public Compare {
public:
    using value_type = std::pair<const Key, Mapped>;
    using allocator_type = Alloc;
    using iterator = typename std::list<value_type, Alloc>::iterator;
};

template<class Key, class Compare, class Alloc, bool Multi>
class _Uset_traits : public Compare {
public:
    using value_type = Key;
    using allocator_type = Alloc;
    using iterator = typename std::list<value_type, Alloc>::const_iterator;
};

// XP2 DIEs 0x6c9fe (map) and 0x6e3bfd4 (set), lines 1970-1974.
template<class Traits>
class _Hash : public Traits {
    using _Mylist = std::list<typename Traits::value_type, typename Traits::allocator_type>;
    using _Myvec = std::vector<typename Traits::iterator>;

public:
    using size_type = typename _Mylist::size_type;

protected:
    _Mylist _List;
    _Myvec _Vec;
    size_type _Mask;
    size_type _Maxidx;
    float _Max_bucket_size;
};

} // namespace Detail

template<class Key> struct hash;

template<class Key, class Mapped, class H, class Eq, class Alloc>
class unordered_map : public Detail::_Hash<Detail::_Umap_traits<
    Key, Mapped, Detail::_Uhash_compare<Key, H, Eq>, Alloc, false>> {};

template<class M, class A>
class unordered_map<unsigned, M, hash<unsigned>, std::equal_to<unsigned>, A>
    : public Detail::_Hash<Detail::_Umap_traits<unsigned, M,
        Detail::_Uhash_compare<unsigned, hash<unsigned>, std::equal_to<unsigned>>, A, false>> {
    using List = std::list<std::pair<const unsigned, M>, A>;
    using iterator = typename List::iterator;
    void _Init(size_t count);
    size_t _Hashval(unsigned key) const;
    void _Insert(iterator node);
public:
    using const_iterator = typename List::const_iterator;
    unordered_map();
    const_iterator find(const unsigned& key) const;
    const_iterator end() const;
    std::pair<const_iterator, bool> emplace(unsigned key, const M& value);
};

template<class Key, class H, class Eq, class Alloc>
class unordered_set : public Detail::_Hash<Detail::_Uset_traits<
    Key, Detail::_Uhash_compare<Key, H, Eq>, Alloc, false>> {};

// Override/unordered_map and Override/unordered_set, DIEs 0x6f434 and 0x6e3bc93.
static_assert(sizeof(unordered_map<unsigned, void*, hash<unsigned>, std::equal_to<unsigned>,
                                   std::allocator<std::pair<const unsigned, void*>>>) == 72);
static_assert(sizeof(unordered_set<int, hash<int>, std::equal_to<int>, std::allocator<int>>) == 72);

} // namespace std::MSVC2012
