#pragma once

#include "xp2/types.hpp"
#include "c6/unit_operations/unit_operations.hpp"

namespace GameCore::Unit::Operations::XP3 {

class SacrificeUnit : public c6::unit_operations::PreviewHandler {
    using Rules = c6::disaster_damage::Operations;
    Rules& rules;
    explicit SacrificeUnit(Rules&);
public:
    static bool Register(c6::unit_operations::Registry&, Rules&);
    static std::unique_ptr<SacrificeUnit> Create(Rules&);
    // XP2 declaration 0x2dab770
    static GameCore::UnitOperationTypes GetOperationType();
    using PreviewHandler::CanStart;
    bool CanStart(const c6::skip_turn::Manager&, const c6::skip_turn::Operation&,
                  std::optional<c6::PlotCoord>, bool, c6::unit_operations::Results*) const override;
protected:
    bool IsValidTile(c6::PlotCoord, const c6::initialization::StartingUnit&) const;
public:
    void Start(c6::skip_turn::Manager&, const c6::skip_turn::Node&,
               c6::skip_turn::StartData&) const override;
    // XP2 declaration 0x2dabe90
    static GameCore::Unit::Operations::Request MakeRequest();
    // XP2 declaration 0x2dabeb0
    static bool MakeRequest(const GameCore::Player::UnitID kWho, GameCore::Unit::Operations::Request * pkRequest);
    // XP2 declaration 0x2dabf50
    static bool MakeRequest(const GameCore::PlotCoord & kWhere, GameCore::Unit::Operations::Request * pkRequest);
    std::shared_ptr<c6::skip_turn::Parameters> MakeParameters() const override;
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    ~SacrificeUnit() override;
    virtual c6::unit_operations::SingleLocation* EditParameters(c6::skip_turn::Parameters*) const;
    virtual const c6::unit_operations::SingleLocation* GetParameters(const c6::skip_turn::Parameters*) const;
};

} // namespace GameCore::Unit::Operations::XP3
