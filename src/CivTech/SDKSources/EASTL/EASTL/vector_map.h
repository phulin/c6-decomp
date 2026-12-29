#pragma once

#include <EASTL/algorithm.h>
#include <EASTL/functional.h>
#include <EASTL/vector.h>

// XP2 DWARF 0x046b2399 and 0x046b2fff. The four-parameter vector_map
// owns an EASTL vector and a separate comparator at offset 0x20.
namespace eastl {
namespace detail {

template<class Pair, class Compare>
struct compare_impl;

// Stream operator declarations use value_type with a forward
// declared mapped type. Deduce the key without instantiating the pair.
template<class Key, class Value, class Compare>
struct compare_impl<eastl::pair<Key, Value>, Compare> {
    using Pair = eastl::pair<Key, Value>;
    compare_impl() = default;
    explicit compare_impl(const Compare& compare) : m_cmp(compare) {}
    bool operator()(const Key& a, const Key& b) const { return m_cmp(a, b); }
    bool operator()(const Pair& a, const Pair& b) const { return m_cmp(a.first, b.first); }
    bool operator()(const Pair& a, const Key& b) const { return m_cmp(a.first, b); }
    bool operator()(const Key& a, const Pair& b) const { return m_cmp(a, b.first); }
    operator Compare() const { return m_cmp; }
    void swap(compare_impl& other) { eastl::swap(m_cmp, other.m_cmp); }

private:
    Compare m_cmp;
};

} // namespace detail

template<class K, class V, class C = eastl::less<K>, class A = eastl::allocator>
class vector_map {
    using base_type = eastl::vector<eastl::pair<K, V>, A>;
    base_type m_base;
    detail::compare_impl<eastl::pair<K, V>, C> m_cmp;

public:
    using key_type = K;
    using mapped_type = V;
    using value_type = typename base_type::value_type;
    using key_compare = C;
    using allocator_type = A;
    using size_type = typename base_type::size_type;
    using iterator = typename base_type::iterator;
    using const_iterator = typename base_type::const_iterator;
    using reverse_iterator = typename base_type::reverse_iterator;
    using const_reverse_iterator = typename base_type::const_reverse_iterator;
    static const size_type kMaxSize = size_type(-2);

    // Linux XP2 RVA 0x2717b50
    explicit vector_map(const key_compare& compare = key_compare(),
                        const allocator_type& allocator = EASTL_VECTOR_DEFAULT_ALLOCATOR)
        : m_base(allocator), m_cmp(compare) {}

    // Linux XP2 RVA 0x27191c0
    vector_map& operator=(const vector_map& other) {
        vector_map(other).swap(*this);
        return *this;
    }

    iterator begin() { return m_base.begin(); }
    iterator end() { return m_base.end(); }
    reverse_iterator rbegin() { return m_base.rbegin(); }
    reverse_iterator rend() { return m_base.rend(); }
    const_iterator begin() const { return m_base.begin(); }
    const_iterator end() const { return m_base.end(); }
    const_reverse_iterator rbegin() const { return m_base.rbegin(); }
    const_reverse_iterator rend() const { return m_base.rend(); }
    void clear() { m_base.clear(); }
    bool empty() const { return m_base.empty(); }
    size_type size() const { return m_base.size(); }
    size_type max_size() { return kMaxSize; }

    // Linux XP2 RVA 0x2717c30
    mapped_type& operator[](const key_type& key) {
        return insert(value_type(key, mapped_type())).first->second;
    }

    // Linux XP2 RVA 0x2718780
    eastl::pair<iterator, bool> insert(const value_type& value) {
        auto pos = lower_bound(value.first);
#ifdef _MSC_VER
        // VS2015 materializes the iterator and success flag together.
        return (pos == end() || m_cmp(value.first, *pos))
            ? eastl::pair<iterator, bool>(m_base.insert(pos, value), true)
            : eastl::pair<iterator, bool>(pos, false);
#else
        if (pos == end() || m_cmp(value.first, *pos))
            return eastl::make_pair(m_base.insert(pos, value), true);
        return eastl::make_pair(pos, false);
#endif
    }

    void erase(iterator pos) { m_base.erase(pos); }
    void erase(iterator first, iterator last) { m_base.erase(first, last); }
    size_type erase(const key_type& key) {
        auto pos = find(key);
        if (pos == end()) return 0;
        erase(pos);
        return 1;
    }

    void swap(vector_map& other) {
#ifdef _MSC_VER
        // The Windows vector_map tests for a self-swap before exchanging storage.
        if (&other == this) return;
#endif
        m_base.swap(other.m_base);
        m_cmp.swap(other.m_cmp);
    }
    allocator_type& get_allocator() { return m_base.get_allocator(); }
    void set_allocator(const allocator_type& allocator) { m_base.set_allocator(allocator); }
    key_compare key_comp() const { return m_cmp; }

    // Linux XP2 RVA 0x2718d40
    iterator find(const key_type& key) {
        auto pos = lower_bound(key);
        return pos != end() && m_cmp(key, *pos) ? end() : pos;
    }
    // Linux XP2 RVA 0x2718d90
    const_iterator find(const key_type& key) const {
        auto pos = lower_bound(key);
        return pos != end() && m_cmp(key, *pos) ? end() : pos;
    }
    size_type count(const key_type& key) const { return find(key) != end(); }
    iterator lower_bound(const key_type& key) {
        return eastl::lower_bound(begin(), end(), key, m_cmp);
    }
    const_iterator lower_bound(const key_type& key) const {
        return eastl::lower_bound(begin(), end(), key, m_cmp);
    }
    iterator upper_bound(const key_type& key) {
        return eastl::upper_bound(begin(), end(), key, m_cmp);
    }
    const_iterator upper_bound(const key_type& key) const {
        return eastl::upper_bound(begin(), end(), key, m_cmp);
    }
    eastl::pair<iterator, iterator> equal_range(const key_type& key) {
        return eastl::equal_range(begin(), end(), key, m_cmp);
    }
    eastl::pair<const_iterator, const_iterator> equal_range(const key_type& key) const {
        return eastl::equal_range(begin(), end(), key, m_cmp);
    }
};

} // namespace eastl
