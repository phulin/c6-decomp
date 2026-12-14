#pragma once

#include "c6/auto_variable_string.hpp"

#include <cstdint>
#include <string_view>
#include <vector>

namespace c6 {

struct FAutoArchiveHeader {
    std::uint64_t m_id = 0;
    AutoVariableString m_typeName;
    std::uint8_t m_priority = 0;

    // Linux XP2 RVA 0x1fd0e10
    std::uint64_t GetID() const { return m_id; }

    // Linux XP2 RVA 0x1fe5c50
    void SetPriority(std::uint8_t priority) { m_priority = priority; }
};

struct ArchiveSync;
struct AutoArchive;
using FAutoArchive = AutoArchive;

// Logical archive binding. The host can track registrations without owning the
// simulation fields. Bound fields must outlive release.
struct AutoArchive {
    struct Variable {
        std::string_view name;
        const void* value;
        bool dirty = false;
    };

    void* owner;
    ArchiveSync* sync;
    FAutoArchiveHeader header;
    bool debug_full_payload_delta_union = false;
    std::vector<Variable> variables;

    AutoArchive(void* owner, const char* name, ArchiveSync* sync = nullptr);
    AutoArchive(const AutoArchive&) = delete;
    AutoArchive& operator=(const AutoArchive&) = delete;
    ~AutoArchive();
    // Linux XP2 RVA 0x1fe5c40
    FAutoArchiveHeader& getHeader() { return header; }

    // Linux XP2 RVA 0x1fe9980
    std::uint64_t GetID() const { return header.GetID(); }

    void Close() noexcept;
    void Register(std::string_view, const void*);
    void SetID(std::uint64_t);
    void ReleaseLast() noexcept;
};

// FAutoArchiveClassContainer.h:35, 90, 131. Pending owners bind their
// instance and type name locally, without the native sync manager or
// per-class variable name table. The owner constructors remain pending.
template<class Owner>
struct FAutoArchiveClassContainerBase : FAutoArchive {
    Owner& m_classInstance;

    FAutoArchiveClassContainerBase(Owner& instance, const char* name)
        : FAutoArchive(&instance, name), m_classInstance(instance) {}
};

template<class Owner>
struct FAutoArchiveClassContainer : FAutoArchiveClassContainerBase<Owner> {
    using FAutoArchiveClassContainerBase<Owner>::FAutoArchiveClassContainerBase;
};

struct ArchiveSync {
    virtual ~ArchiveSync() = default;
    virtual void Attach(AutoArchive&) {}
    virtual void Register(AutoArchive&, const AutoArchive::Variable&) {}
    virtual void SetID(AutoArchive&) {}
    virtual void Release(AutoArchive&, const AutoArchive::Variable&) noexcept {}
    virtual void Detach(AutoArchive&) noexcept {}
};

inline AutoArchive::AutoArchive(void* owner, const char* name, ArchiveSync* sync)
    : owner(owner), sync(sync), header{0, name} {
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
    header.m_id = value;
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
