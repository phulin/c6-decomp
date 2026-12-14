#pragma once

#include "AutoVariableString.hpp"
#include "FAutoVariable.hpp"

#include <cstdint>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace Serialization { class IStream; }

struct FAutoArchiveHeader {
    std::uint64_t m_id = 0;
    AutoVariableString m_typeName;
    std::uint8_t m_priority = 0;

    // Linux XP2 RVA 0x1fd0e10
    std::uint64_t GetID() const { return m_id; }

    // Linux XP2 RVA 0x1fe5c50
    void SetPriority(std::uint8_t priority) { m_priority = priority; }
};

namespace Simulation {
struct ArchiveSync;
}

// Logical archive binding. The host can track registrations without owning the
// simulation fields. Bound fields must outlive release.
struct FAutoArchive {
    struct Variable {
        std::string_view name;
        const void* value;
        bool dirty = false;
        void (*onDeltaDesync)(FAutoVariableBase*) = nullptr;
    };

    // Logical fields keep their values on the component. A desync handler
    // borrows the field and its current archive only for the call.
    struct DeltaVariable final : FAutoVariableBase {
        FAutoArchive& archive;
        Variable& field;
        DeltaVariable(FAutoArchive& archive, Variable& field) : archive(archive), field(field) {}
    };

    void NotifyDeltaDesync(std::size_t index) {
        auto& field = variables.at(index);
        if (field.onDeltaDesync) {
            DeltaVariable bound(*this, field);
            field.onDeltaDesync(&bound);
        }
    }

    void* owner;
    Simulation::ArchiveSync* sync;
    FAutoArchiveHeader header;
    bool debug_full_payload_delta_union = false;
    std::vector<Variable> variables;

    FAutoArchive(void* owner, const char* name, Simulation::ArchiveSync* sync = nullptr);
    FAutoArchive(const FAutoArchive&) = delete;
    FAutoArchive& operator=(const FAutoArchive&) = delete;
    ~FAutoArchive();
    // Linux XP2 RVA 0x1fe5c40
    FAutoArchiveHeader& getHeader() { return header; }

    // Linux XP2 RVA 0x1fe9980
    std::uint64_t GetID() const { return header.GetID(); }

    // The executable supplies load. A bound owner decodes its ordered fields
    // after the host has handled the synchronization envelope.
    void (*loadFields)(void*, Serialization::IStream&) = nullptr;
    void load(Serialization::IStream& input) {
        if (!loadFields) throw std::logic_error("archive has no field reader");
        loadFields(owner, input);
    }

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

namespace Simulation {
struct ArchiveSync {
    virtual ~ArchiveSync() = default;
    virtual void Attach(FAutoArchive&) {}
    virtual void Register(FAutoArchive&, const FAutoArchive::Variable&) {}
    virtual void SetID(FAutoArchive&) {}
    virtual void Release(FAutoArchive&, const FAutoArchive::Variable&) noexcept {}
    virtual void Detach(FAutoArchive&) noexcept {}
};
} // namespace Simulation

inline FAutoArchive::FAutoArchive(void* owner, const char* name, Simulation::ArchiveSync* sync)
    : owner(owner), sync(sync), header{0, name} {
    if (sync) sync->Attach(*this);
}

inline void FAutoArchive::Register(std::string_view key, const void* field) {
    variables.push_back({key, field});
    try {
        if (sync) sync->Register(*this, variables.back());
    } catch (...) {
        variables.pop_back();
        throw;
    }
}

template<class T, class Owner>
FAutoVariable<T, Owner>::FAutoVariable(const char* name, FAutoArchive& archive)
    : m_owner(&archive) {
    archive.Register(name, &m_value);
}

template<class T, class Owner>
FAutoVariable<T, Owner>::FAutoVariable(const char* name, FAutoArchive& archive, T initial)
    : m_owner(&archive), m_value(std::move(initial)) {
    archive.Register(name, &m_value);
}

template<class T, class Owner>
T& FAutoVariable<T, Owner>::edit() {
    if (m_owner) {
        for (auto& field : m_owner->variables)
            if (field.value == &m_value) {
                field.dirty = true;
                break;
            }
    }
    return m_value;
}

inline void FAutoArchive::SetID(std::uint64_t value) {
    header.m_id = value;
    if (sync) sync->SetID(*this);
}

inline void FAutoArchive::ReleaseLast() noexcept {
    if (sync) sync->Release(*this, variables.back());
    variables.pop_back();
}

inline FAutoArchive::~FAutoArchive() { Close(); }

inline void FAutoArchive::Close() noexcept {
    while (!variables.empty()) ReleaseLast();
    if (sync) sync->Detach(*this);
    sync = nullptr;
}
