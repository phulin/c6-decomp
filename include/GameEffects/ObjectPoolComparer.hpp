#pragma once

#include <tuple>

struct ObjectPoolComparer {
    // XP2 stores tuples. The simulator's pair has the same signed key at index zero.
    // Linux XP2 RVA 0x2449040
    template<class Entry>
    bool operator()(const Entry& entry, int id) const { return std::get<0>(entry) < id; }

    // Linux XP2 RVA 0x2449050
    template<class Entry>
    bool operator()(int id, const Entry& entry) const { return id < std::get<0>(entry); }
};
