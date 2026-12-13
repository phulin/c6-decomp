#pragma once

#include <cstdint>
#include <iosfwd>
#include <memory>

namespace c6::rules::buildings {

namespace shared {
struct Instance {
    Instance();
};
} // namespace shared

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

[[nodiscard]] Instance* Get(const std::unique_ptr<Instance>&);

} // namespace c6::rules::buildings
