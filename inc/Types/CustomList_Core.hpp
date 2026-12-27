#pragma once

#include "Libraries.hpp"

namespace Types {

template<class T, class T_ALLOCATOR, class TAIL>
class CustomList_Core : public TAIL {
public:
    class const_iterator;
private:
    class base_iterator_tail;
    template<class ITERATOR_TAIL>
    class base_iterator;
public:
    class iterator;
private:
    class base_iterator_tail_const;
    using TYPE = CustomList_Core;
public:
    class const_iterator : public CustomList_Core::base_iterator<CustomList_Core::base_iterator_tail_const> {
    public:
        const_iterator();
        // XP2 declaration 0x2d57190
        const_iterator(unsigned int uiPos, const CustomList_Core::TYPE * pVec);
        ~const_iterator();
        // XP2 declaration 0x2d57210
        const T & operator*() const;
        const T * operator->() const;
    };
private:
    class base_iterator_tail {
    public:
        CustomList_Core::TYPE * m_pFastList;
        // XP2 declaration 0x2d4db10
        // XP2 declaration 0x2d56f30
        base_iterator_tail(CustomList_Core::TYPE * pFastList);
    };
    template<class ITERATOR_TAIL>
    class base_iterator : public ITERATOR_TAIL {
    protected:
        unsigned int m_uiCurrPos;
    public:
        base_iterator();
        // XP2 declaration 0x2d4daf0
        // XP2 declaration 0x2d56f10
        base_iterator(unsigned int uiPos, CustomList_Core::TYPE * pVec);
        // XP2 declaration 0x2d571a0
        base_iterator(unsigned int uiPos, const CustomList_Core::TYPE * pVec);
        // XP2 declaration 0x2d4d710
        // XP2 declaration 0x2d56bb0
        // XP2 declaration 0x2d57740
        ~base_iterator();
        const base_iterator operator++(int);
        // XP2 declaration 0x2d4d730
        // XP2 declaration 0x2d56b10
        // XP2 declaration 0x2d56bd0
        base_iterator & operator++();
        base_iterator & Inc_prefetch_next();
        const base_iterator operator--(int);
        base_iterator & operator--();
        bool operator==(const base_iterator &) const;
        // XP2 declaration 0x2d4d6e0
        // XP2 declaration 0x2d56ad0
        // XP2 declaration 0x2d56b80
        bool operator!=(const base_iterator & rhs) const;
        bool is_valid();
        // XP2 declaration 0x2d4e320
        // XP2 declaration 0x2d57730
        unsigned int get_index() const;
    };
public:
    class iterator : public CustomList_Core::base_iterator<CustomList_Core::base_iterator_tail> {
    public:
        iterator();
        // XP2 declaration 0x2d4e330
        // XP2 declaration 0x2d57750
        iterator(unsigned int uiPos, CustomList_Core::TYPE * pVec);
        ~iterator();
        // XP2 declaration 0x2d4db70
        // XP2 declaration 0x2d56f80
        T & operator*();
        T * operator->();
    };
protected:
    unsigned int m_uiSize;
    unsigned int m_uiFirst;
    unsigned int m_uiLast;
private:
    class base_iterator_tail_const {
    public:
        const CustomList_Core::TYPE * m_pFastList;
        // XP2 declaration 0x2d571c0
        base_iterator_tail_const(const CustomList_Core::TYPE * pFastList);
    };
protected:
    // XP2 declaration 0x2d4da10
    // XP2 declaration 0x2d56e30
    CustomList_Core();
    CustomList_Core(unsigned int);
    CustomList_Core(T_ALLOCATOR *);
    CustomList_Core(const CustomList_Core::TYPE &);
public:
    const CustomList_Core::TYPE & operator=(const CustomList_Core::TYPE &);
    unsigned int insert(CustomList_Core::iterator, const T &);
    void insert_existing(CustomList_Core::iterator, unsigned int);
    unsigned int push_front(const T &);
    void push_front_existing(unsigned int);
    // XP2 declaration 0x2d4de10
    // XP2 declaration 0x2d57230
    unsigned int push_back(const T & x);
    // XP2 declaration 0x2d4def0
    // XP2 declaration 0x2d57310
    void push_back_existing(unsigned int uiNewIndex);
    T & front();
    // XP2 declaration 0x2d4e290
    // XP2 declaration 0x2d576a0
    T & back();
    unsigned int front_index() const;
    unsigned int back_index() const;
    const T & front() const;
    const T & back() const;
    bool empty() const;
    unsigned int size() const;
    // XP2 declaration 0x2d4db90
    // XP2 declaration 0x2d56fa0
    void clear();
    CustomList_Core::iterator begin();
    CustomList_Core::iterator end();
    CustomList_Core::const_iterator begin() const;
    CustomList_Core::const_iterator end() const;
    CustomList_Core::const_iterator begin_const() const;
    CustomList_Core::const_iterator end_const() const;
    CustomList_Core::iterator get_iterator(unsigned int);
    CustomList_Core::const_iterator get_iterator_const(unsigned int) const;
    CustomList_Core::iterator erase(unsigned int);
    // XP2 declaration 0x2d4e2b0
    // XP2 declaration 0x2d576c0
    CustomList_Core::iterator erase(CustomList_Core::iterator it);
    CustomList_Core::iterator erase(CustomList_Core::iterator, CustomList_Core::iterator);
    void pop_front();
    void pop_back();
    bool is_element_valid(unsigned int) const;
    T & get_element(unsigned int);
    const T & get_element(unsigned int) const;
protected:
    void InsertBefore(unsigned int, unsigned int);
    // XP2 declaration 0x2d4e1c0
    // XP2 declaration 0x2d575d0
    void InsertAfter(unsigned int i, unsigned int j);
    // XP2 declaration 0x2d4dba0
    // XP2 declaration 0x2d56fb0
    void UnLink(unsigned int uiStart, unsigned int uiEnd);
};

} // namespace Types
