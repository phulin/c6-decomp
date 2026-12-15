#pragma once

#include "Types/Vector.hpp"

namespace Types {

// XP2 DWARF Types_List.h, including the embedded sparse allocator used by
// both Lua state lists (0x070b7171, 0x070b8bcd, 0x0b5d4a82).
struct ListNode {
    unsigned int uiNext;
    unsigned int uiPrev : 31;
    unsigned int bValid : 1;
};

struct NullListNodePolicy {
    ListNode node;
};

template<class T>
struct ListNodePolicy : NullListNodePolicy {
    T data;
};

template<class T, class TLinearAlloc>
class SparseVector {
    template<class, unsigned, unsigned> friend class List;
    using VectorType = Vector<T, TLinearAlloc>;
    unsigned int m_uiFirstEmpty = UINT32_MAX;
    unsigned int m_uiSize = 0;
    VectorType m_vec;
};

template<class T_ALLOCATOR>
class CustomList_Tail_Member {
protected:
    T_ALLOCATOR m_kAllocator;
};

template<class T, class T_ALLOCATOR, class TAIL>
class CustomList_Core : public TAIL {
protected:
    static constexpr unsigned int invalid = 0x0fffffff;
    unsigned int m_uiSize = 0;
    unsigned int m_uiFirst = invalid;
    unsigned int m_uiLast = invalid;
};

template<class T, class T_ALLOCATOR, bool bReferenceToAlloc>
class CustomList;

template<class T, class T_ALLOCATOR>
class CustomList<T, T_ALLOCATOR, false>
    : public CustomList_Core<T, T_ALLOCATOR, CustomList_Tail_Member<T_ALLOCATOR>> {};

template<class T, unsigned int AllocPool, unsigned int SubID>
class List : protected CustomList<ListNodePolicy<T>,
    SparseVector<ListNodePolicy<T>, LinearAlloc::Default<AllocPool, SubID>>, false> {
    using Node = ListNodePolicy<T>;
    Node& at(unsigned int index) { return this->m_kAllocator.m_vec.data()[index]; }
public:
    struct iterator {
        List* owner;
        unsigned int index;
        T& operator*() const { return owner->at(index).data; }
        bool operator!=(const iterator& rhs) const { return index != rhs.index; }
        iterator& operator++() {
            index = index == List::invalid ? owner->m_uiFirst : owner->at(index).node.uiNext;
            return *this;
        }
    };

    iterator begin() { return {this, this->m_uiFirst}; }
    iterator end() { return {this, this->invalid}; }
    T& back() { return at(this->m_uiLast).data; }

    unsigned int push_back(const T& value) {
        auto& storage = this->m_kAllocator;
        unsigned int index = storage.m_uiFirstEmpty;
        Node node{{{this->invalid, this->m_uiLast, 1}}, value};
        if (index == UINT32_MAX) {
            index = storage.m_vec.size();
            if (index == this->invalid) throw std::length_error("list index overflow");
            storage.m_vec.emplace_back(std::move(node));
        } else {
            static_assert(std::is_nothrow_move_constructible_v<Node>);
            storage.m_uiFirstEmpty = at(index).node.uiNext;
            std::destroy_at(&at(index));
            std::construct_at(&at(index), std::move(node));
        }
        if (this->m_uiLast == this->invalid) this->m_uiFirst = index;
        else at(this->m_uiLast).node.uiNext = index;
        this->m_uiLast = index;
        ++storage.m_uiSize;
        ++this->m_uiSize;
        return index;
    }

    iterator erase(iterator position) {
        auto& storage = this->m_kAllocator;
        auto& entry = at(position.index);
        const unsigned int prev = entry.node.uiPrev, next = entry.node.uiNext;
        if (prev == this->invalid) this->m_uiFirst = next;
        else at(prev).node.uiNext = next;
        if (next == this->invalid) this->m_uiLast = prev;
        else at(next).node.uiPrev = prev;
        // Keep a constructed empty slot for Vector relocation.
        static_assert(std::is_nothrow_default_constructible_v<T>);
        std::destroy_at(&entry.data);
        std::construct_at(&entry.data);
        entry.node = {storage.m_uiFirstEmpty, 0, 0};
        storage.m_uiFirstEmpty = position.index;
        --storage.m_uiSize;
        --this->m_uiSize;
        return {this, next};
    }

    void clear() {
        auto& storage = this->m_kAllocator;
        storage.m_vec.clear();
        storage.m_uiFirstEmpty = UINT32_MAX;
        storage.m_uiSize = this->m_uiSize = 0;
        this->m_uiFirst = this->m_uiLast = this->invalid;
    }
};

} // namespace Types
