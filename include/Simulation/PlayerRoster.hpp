#pragma once

#include "RecycledIDContainer.hpp"
#include <iterator>
#include <memory>
#include <type_traits>

namespace Simulation {

// The simulation borrows records by full ID. Native Find instead accepts
// any generation of an occupied slot. Neither view stores a second key.
template<class T, class Manager>
class PlayerRoster {
    using List = RecycledIDContainer<T>;
    std::unique_ptr<Manager> manager = std::make_unique<Manager>();

    template<bool ReadOnly>
    class Cursor {
        using Store = std::conditional_t<ReadOnly, const List, List>;
        using Position = std::conditional_t<ReadOnly, typename List::const_iterator, typename List::iterator>;
        Store* store = nullptr;
        Position position{nullptr};
    public:
        using difference_type = std::ptrdiff_t;
        using value_type = std::pair<unsigned, std::conditional_t<ReadOnly, const T&, T&>>;
        using iterator_category = std::bidirectional_iterator_tag;
        using reference = value_type;
        struct pointer {
            reference row;
            const reference* operator->() const { return &row; }
        };

        Cursor() = default;
        Cursor(Store& list, Position it) : store(&list), position(it) {}
        bool operator==(const Cursor&) const = default;
        reference operator*() const { return {(*position).GetID(), *position}; }
        pointer operator->() const { return {**this}; }
        Cursor& operator++() { ++position; return *this; }
        Cursor& operator--() { position = store->Previous(position); return *this; }
        Cursor operator++(int) { auto old = *this; ++*this; return old; }
        Cursor operator--(int) { auto old = *this; --*this; return old; }
    };

public:
    using iterator = Cursor<false>;
    using const_iterator = Cursor<true>;

    Manager& Native() { return *manager; }
    const Manager& Native() const { return *manager; }
    List& Slots() { return Native().EditList(); }
    const List& Slots() const { return Native().GetList(); }
    unsigned size() const { return Slots().size(); }
    bool empty() const { return Slots().empty(); }
    iterator begin() { return {Slots(), Native().begin()}; }
    iterator end() { return {Slots(), Native().end()}; }
    const_iterator begin() const { return {Slots(), Native().begin()}; }
    const_iterator end() const { return {Slots(), Native().end()}; }
    const_iterator cbegin() const { return begin(); }
    const_iterator cend() const { return end(); }
    auto rbegin() { return std::make_reverse_iterator(end()); }
    auto rbegin() const { return std::make_reverse_iterator(end()); }
    auto rend() { return std::make_reverse_iterator(begin()); }
    auto rend() const { return std::make_reverse_iterator(begin()); }

    const_iterator lower_bound(unsigned id) const {
        for (auto i = List::Slot(id); i < Slots().Capacity(); ++i) {
            const auto* object = Slots().GetAtIndex(i);
            if (object && (i != List::Slot(id) || object->GetID() >= id))
                return {Slots(), Slots().Position(i)};
        }
        return end();
    }

    bool contains(unsigned id) const {
        const auto* object = Slots().GetAtIndex(List::Slot(id));
        return object && object->GetID() == id;
    }
    const_iterator find(unsigned id) const {
        return contains(id) ? const_iterator{Slots(), Slots().Position(List::Slot(id))} : end();
    }
    iterator find(unsigned id) {
        return contains(id) ? iterator{Slots(), Slots().Position(List::Slot(id))} : end();
    }
    const T& at(unsigned id) const {
        if (!contains(id)) throw std::out_of_range("unknown roster ID");
        return *Slots().GetAtIndex(List::Slot(id));
    }
    T& at(unsigned id) { return const_cast<T&>(std::as_const(*this).at(id)); }

    template<class... Args>
    std::pair<iterator, bool> try_emplace(unsigned id, Args&&... args) {
        const auto index = List::Slot(id);
        const bool fresh = !Slots().GetAtIndex(index);
        Slots().AddAt(id, std::forward<Args>(args)...);
        return {{Slots(), Slots().Position(index)}, fresh};
    }
    template<class... Args>
    auto emplace(unsigned id, Args&&... args) { return try_emplace(id, std::forward<Args>(args)...); }
    bool erase(unsigned id) { return contains(id) && Slots().Remove(id); }
    iterator erase(iterator it) {
        const auto id = it->first;
        ++it;
        Slots().Remove(id);
        return it;
    }
    void clear() { Slots().Clear(); }
};

} // namespace Simulation
