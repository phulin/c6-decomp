#pragma once

#include "GameCore/Unit/Operations/SkipTurn.hpp"

namespace c6::harvest { struct World; }

namespace GameCore::Unit::Operations {

class RemoveFeature : public BaseHandler {
protected:
    using World = c6::harvest::World;
    using StartingUnit = c6::initialization::StartingUnit;
    World& world;
    std::int32_t ClearAndAward(c6::skip_turn::Manager&, StartingUnit&, std::int32_t feature) const;

public:
    explicit RemoveFeature(World&);
    ~RemoveFeature() override;
    static bool Register(c6::unit_operations::Registry&, World&);
    static std::unique_ptr<RemoveFeature> Create(World&);
    static std::uint32_t GetOperationHash();
    static std::int32_t GetOperationType(const c6::skip_turn::Context&);
    static c6::skip_turn::Request MakeRequest(const c6::skip_turn::Context&);
    bool CanStart(const c6::skip_turn::Manager&, const c6::skip_turn::Operation&,
                  std::optional<c6::PlotCoord>, bool visible_only) const override;
    virtual std::int32_t ObtainYield(std::int32_t player, std::int32_t feature, const StartingUnit&) const;
    void Start(c6::skip_turn::Manager&, const Node&, c6::skip_turn::StartData&) const override;
};

} // namespace GameCore::Unit::Operations
