#pragma once

#include "GameCore/City/BuildQueueNode.hpp"

#include <cstdint>
#include <memory>
#include <string>

class AutoVariableString;
namespace GameCore::Map { struct IInstance; }

namespace Simulation {

struct BuildParameters : GameCore::City::BuildQueueNode {
    [[nodiscard]] std::string toString(const TypeName&) const;
    void SetType(ProductionKind kind, std::int32_t id);
    void SetBuildingType(std::int32_t id);
    void SetUnitType(std::int32_t id);
    void SetDistrictType(std::int32_t id);
    void SetProjectType(std::int32_t id);
    void SetMilitaryFormationType(std::int32_t id);
    void SetModifiers(std::uint32_t value);
    void SetLocation(PlotCoord location, const GameCore::Map::IInstance& map);
    // Linux XP2 RVA 0x28229b0
    BuildParameters() = default;

    // Linux XP2 RVA 0x270c060
    BuildParameters(BuildParameters&&) noexcept = default;
    // Linux XP2 RVA 0x270c0e0
    BuildParameters(const BuildParameters&) = default;
    // Linux XP2 RVA 0x2861a80
    BuildParameters& operator=(BuildParameters&&) noexcept = default;
    // Linux XP2 RVA 0x2861b50
    BuildParameters& operator=(const BuildParameters&) = default;
    // Linux XP2 RVA 0x2822a70
    ~BuildParameters() = default;
    bool Write(::Data::TypedVariantMap&) const;
};

}

namespace GameCore::City::Operations {

struct Operation {
    std::int32_t operation = -1;
    std::shared_ptr<Simulation::BuildParameters> parameters{};
    std::uint32_t flags = 0;
    // Linux XP2 RVA 0x1fe6f30
    Operation() = default;
    Operation(const Operation&) = default;
    Operation(Operation&&) noexcept = default;
    // Linux XP2 RVA 0x2d21920
    Operation& operator=(const Operation&) = default;
    Operation& operator=(Operation&&) noexcept = default;

public:
    // Linux XP2 RVA 0x1fe4b60
    ~Operation() = default;
    // XP2 declaration 0x2824260
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::City::Operations

namespace Simulation {

struct BuildRequest : GameCore::City::Operations::Operation {
    BuildInsertMode mode = BuildInsertMode::back;
    std::int32_t index = -1, source = -1;
    bool from_user = false;
    // Linux XP2 RVA 0x1fe4a50
    BuildRequest() = default;
    BuildRequest(const BuildRequest&) = default;
    BuildRequest(BuildRequest&&) noexcept = default;
    // Linux XP2 RVA 0x2d21850
    BuildRequest& operator=(const BuildRequest&) = default;
    BuildRequest& operator=(BuildRequest&&) noexcept = default;

};

}
