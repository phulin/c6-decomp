#pragma once

#include "xp2/types.hpp"
#include "c6/unit_operations/unit_operations.hpp"

namespace c6::world { struct PossibleEvent; }

namespace GameCore::Unit::Operations::XP3 {

class CauseDisaster : public c6::unit_operations::PreviewHandler {
    using Rules = c6::disaster_damage::Operations;
    Rules& rules;
    explicit CauseDisaster(Rules&);
public:
    static bool Register(c6::unit_operations::Registry&, Rules&);
    static std::unique_ptr<CauseDisaster> Create(Rules&);
    // XP2 declaration 0x2d99470
    static GameCore::UnitOperationTypes GetOperationType();
    using PreviewHandler::CanStart;
    bool CanStart(const c6::skip_turn::Manager&, const c6::skip_turn::Operation&,
                  std::optional<c6::PlotCoord>, bool, c6::unit_operations::Results*) const override;
    void Start(c6::skip_turn::Manager&, const c6::skip_turn::Node&,
               c6::skip_turn::StartData&) const override;
protected:
    c6::world::PossibleEvent& ChooseEvent(std::vector<c6::world::PossibleEvent>&) const;
public:
    // XP2 declaration 0x2d99910
    static bool MakeRequest(const GameCore::Player::UnitID kWho, GameCore::Unit::Operations::Request * pkRequest);
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    ~CauseDisaster() override;
};

} // namespace GameCore::Unit::Operations::XP3
