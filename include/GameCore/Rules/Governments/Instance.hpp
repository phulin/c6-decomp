#pragma once

#include <cstdint>
#include <iosfwd>
#include <memory>

#include "GameCore/Rules/Governments/Shared/Instance.hpp"

namespace c6::rules::governments {

struct Instance final : shared::Instance {
    Instance();
    ~Instance();
    std::uint32_t last_read_version;
    [[nodiscard]] bool IsKindOf(std::uint32_t) const;
    [[nodiscard]] bool IsFinalKindOf(std::uint32_t) const;
    [[nodiscard]] std::uint32_t GetID() const;
    void Initialize();
    void InitializePostLoad();
    void Uninitialize(std::unique_ptr<Instance>&);
    void Read(std::istream&);
    void Write(std::ostream&);
};

} // namespace c6::rules::governments
