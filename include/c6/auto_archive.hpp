#pragma once

#include <cstdint>
#include <string_view>
#include <vector>

namespace c6 {

struct ArchiveSync;
struct AutoArchive;
using FAutoArchive = AutoArchive;

// Logical archive binding. The host can track registrations without owning the
// simulation fields. Names are literals and the bound fields must outlive release.
struct AutoArchive {
    struct Variable {
        std::string_view name;
        const void* value;
        bool dirty = false;
    };

    void* owner;
    std::string_view name;
    ArchiveSync* sync;
    std::uint64_t id = 0;
    std::uint8_t priority = 0;
    bool debug_full_payload_delta_union = false;
    std::vector<Variable> variables;

    AutoArchive(void* owner, std::string_view name, ArchiveSync* sync = nullptr);
    AutoArchive(const AutoArchive&) = delete;
    AutoArchive& operator=(const AutoArchive&) = delete;
    ~AutoArchive();
    void Close() noexcept;
    void Register(std::string_view, const void*);
    void SetID(std::uint64_t);
    void ReleaseLast() noexcept;
};

struct ArchiveSync {
    virtual ~ArchiveSync() = default;
    virtual void Attach(AutoArchive&) {}
    virtual void Register(AutoArchive&, const AutoArchive::Variable&) {}
    virtual void SetID(AutoArchive&) {}
    virtual void Release(AutoArchive&, const AutoArchive::Variable&) noexcept {}
    virtual void Detach(AutoArchive&) noexcept {}
};

inline AutoArchive::AutoArchive(void* owner, std::string_view name, ArchiveSync* sync)
    : owner(owner), name(name), sync(sync) {
    if (sync) sync->Attach(*this);
}

inline void AutoArchive::Register(std::string_view key, const void* field) {
    variables.push_back({key, field});
    try {
        if (sync) sync->Register(*this, variables.back());
    } catch (...) {
        variables.pop_back();
        throw;
    }
}

inline void AutoArchive::SetID(std::uint64_t value) {
    id = value;
    if (sync) sync->SetID(*this);
}

inline void AutoArchive::ReleaseLast() noexcept {
    if (sync) sync->Release(*this, variables.back());
    variables.pop_back();
}

inline AutoArchive::~AutoArchive() { Close(); }

inline void AutoArchive::Close() noexcept {
    while (!variables.empty()) ReleaseLast();
    if (sync) sync->Detach(*this);
    sync = nullptr;
}

} // namespace c6
