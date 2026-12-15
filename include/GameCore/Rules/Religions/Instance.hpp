#pragma once

#include "GameCore/Rules/IInstance.hpp"

#include <cstdint>
#include <iosfwd>
#include <memory>

#include "GameCore/Rules/Religions/Shared/Instance.hpp"

namespace GameCore::Rules::Religions {

struct Instance final : Shared::Instance, IInstance {
    Instance();
    ~Instance() override;
    std::uint32_t last_read_version;
    [[nodiscard]] bool IsKindOf(std::uint32_t) const;
    [[nodiscard]] bool IsFinalKindOf(std::uint32_t) const;
    [[nodiscard]] std::uint32_t GetID() const override;
    void Initialize() override;
    void InitializePostLoad() override;
    void Uninitialize() override;
    void Read(std::istream&);
    void Write(std::ostream&);
};

} // namespace GameCore::Rules::Religions
