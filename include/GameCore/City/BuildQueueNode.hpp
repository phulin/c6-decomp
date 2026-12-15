#pragma once

#include "GameCore/City/ProductionItem.hpp"
#include "GameCore/PlotCoord.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <iosfwd>
#include <optional>
#include <string>

namespace Data { class TypedVariantMap; }

namespace Simulation {
using GameCore::PlotCoord;
struct ProductionStream;

}

namespace GameCore::City {

struct BuildQueueNode {
    using TypeName = std::function<std::string(Simulation::ProductionKind, std::int32_t)>;
    [[nodiscard]] std::string toString(const TypeName&) const;

    Simulation::ProductionItem item{static_cast<Simulation::ProductionKind>(-1), -1};
    std::int32_t formation = -1;
    std::int32_t plot = -1; // Resolved order location, separate from the zoning plot.
    std::uint32_t modifiers = 0;
    // The native subtype selects one slot. Operation copies retain all four.
    std::array<std::int32_t, 4> other_types{{-1, -1, -1, -1}};
    std::optional<Simulation::PlotCoord> raw_location{};
    std::int32_t flags = 0; // Queue flags are separate from operation flags and build modifiers.
    [[nodiscard]] std::int32_t Type(Simulation::ProductionKind kind) const;

    // Linux XP2 RVA 0x285ed00
    BuildQueueNode() = default;
    // Linux XP2 RVA 0x270bf00
    BuildQueueNode(const BuildQueueNode&) = default;
    // Linux XP2 RVA 0x270bfe0
    BuildQueueNode(BuildQueueNode&&) noexcept = default;
    // Linux XP2 RVA 0x2861a10
    BuildQueueNode& operator=(BuildQueueNode&&) noexcept = default;
    // Linux XP2 RVA 0x2861b20
    BuildQueueNode& operator=(const BuildQueueNode&) = default;
    BuildQueueNode(Simulation::ProductionItem target, std::int32_t formation = 0, std::int32_t location = -1);
    bool Read(std::istream&);
    bool Write(std::ostream&) const;
    bool ReadParameters(const Data::TypedVariantMap&, const Simulation::ProductionStream&);
    bool Read(const Data::TypedVariantMap&, const Simulation::ProductionStream&);
    bool Write(Data::TypedVariantMap&) const;
    [[nodiscard]] Simulation::ProductionKind GetOrderType() const noexcept;
    [[nodiscard]] std::int32_t GetUnitType() const noexcept;
    [[nodiscard]] std::int32_t GetMilitaryFormationType() const noexcept;
    [[nodiscard]] std::int32_t GetLocation() const noexcept;
    bool operator==(const BuildQueueNode&) const = default;
    [[nodiscard]] std::int32_t GetDistrictType() const noexcept;
    [[nodiscard]] std::int32_t GetProjectType() const noexcept;
    [[nodiscard]] std::int32_t GetBuildingType() const noexcept;

public:
    // XP2 declaration 0x28608a0
    void Destruct();
};

} // namespace GameCore::City
