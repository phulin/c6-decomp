#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"

namespace GameCore::Unit::Operations::XP2 {

class Repair : public GameCore::Unit::Operations::Repair {
    using World = c6::unit_pillage::World;
    using Manager = c6::skip_turn::Manager;
    using Preview = c6::unit_pillage::Preview;

public:
    explicit Repair(World&);
    static std::unique_ptr<Repair> Create(World&);
    static bool Register(c6::unit_operations::Registry&, World&);
    static std::int32_t GetOperationType(const c6::skip_turn::Context&);
    static std::uint32_t GetOperationHash();
    bool CanStart(const Manager&, const c6::skip_turn::Operation&, std::optional<c6::PlotCoord>,
                  bool visible_only) const override;
    bool CanStart(const Manager&, std::optional<c6::PlotCoord>, bool visible_only, Preview*) const;
    ~Repair() override;
};

} // namespace GameCore::Unit::Operations::XP2
