#pragma once

#include <cstdint>
#include <iosfwd>
#include <memory>

#include "GameCore/Rules/Civilizations/Shared/Instance.hpp"

namespace GameCore::Rules::Civilizations {

struct Instance final : Shared::Instance {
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

} // namespace GameCore::Rules::Civilizations
