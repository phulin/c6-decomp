#pragma once

#include "FAutoArchive.hpp"

#include <algorithm>
#include <string_view>
#include <vector>

namespace Simulation::Test {

// Observe the same addresses at registration, mutation and reverse teardown.
struct PlayerArchiveFixture : ArchiveSync {
    FAutoArchive* active = nullptr;
    std::vector<FAutoArchive::Variable> fields;
    std::vector<std::uint64_t> ids;
    std::size_t released = 0;
    std::size_t reject = SIZE_MAX;
    bool valid = true;
    bool detached = false;

    void Attach(FAutoArchive& a) override { active = &a; }
    void Register(FAutoArchive& a, const FAutoArchive::Variable& field) override {
        if (fields.size() == reject) throw std::runtime_error("registration refused");
        valid &= active == &a && a.variables.size() == fields.size() + 1 && field.value;
        for (auto& prior : fields) valid &= prior.value != field.value && prior.name != field.name;
        fields.push_back(field);
    }
    void SetID(FAutoArchive& a) override { ids.push_back(a.GetID()); }
    void Release(FAutoArchive& a, const FAutoArchive::Variable& field) noexcept override {
        if (released >= fields.size()) {
            valid = false;
            return;
        }
        const auto& expected = fields[fields.size() - 1 - released++];
        valid &= active == &a && a.variables.size() + released == fields.size() + 1 &&
                 field.name == expected.name && field.value == expected.value;
    }
    void Detach(FAutoArchive& a) noexcept override {
        valid &= active == &a && !detached && a.variables.empty() && released == fields.size();
        active = nullptr;
        detached = true;
    }
    template<class T>
    const T& value(std::string_view name) const {
        const auto it = std::ranges::find(fields, name, &FAutoArchive::Variable::name);
        if (!active || it == fields.end()) throw std::logic_error("missing archive field");
        return *static_cast<const T*>(it->value);
    }
};

} // namespace Simulation::Test
