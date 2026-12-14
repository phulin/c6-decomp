#pragma once

#include <cstdint>
#include <iosfwd>
#include <memory>

#include "GameCore/Definition/Collections.hpp"

namespace GameCore::Definition {
class Era;
class District;
class Policy;
}

namespace GameCore::Rules::Era {

namespace Shared {
struct Instance {
    Instance();
    using Eras = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Era>;
    static std::int32_t GetEraOfPrereqs(
        const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>&,
        const Eras&, std::uint32_t index);
    static std::int32_t GetEraOfPrereqs(
        const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>&,
        const Eras&, std::uint32_t index);
};
} // namespace Shared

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

[[nodiscard]] Instance* Get(const std::unique_ptr<Instance>&);

} // namespace GameCore::Rules::Era
