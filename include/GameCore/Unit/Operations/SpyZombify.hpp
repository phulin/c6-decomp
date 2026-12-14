#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Unit/Espionage.hpp"

namespace GameCore::Unit::Operations {

class SpyZombify : public GameCore::Unit::Operations::SpyBaseHandler {
    using World = GameCore::Rules::Espionage::Shared::Instance;
    using Registry = Simulation::UnitOperations::Registry;
public:
    explicit SpyZombify(World&);
    static bool Register(Registry&, World&);
    static std::unique_ptr<SpyZombify> Create(World&);
    static int GetOperationType(const Registry&);
    using GameCore::Unit::Operations::SpyBaseHandler::CanStart;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&,
                  std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::StartData&) const override;
    bool Update(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CheckComplete(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool TurnStartCheck(GameCore::Unit::Operations::Manager*) const override;
    int GetTimeToComplete(const GameCore::Unit::Operations::Manager&) const override;
    // XP2 declaration 0x2db6940
    // DWARF: virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2db6a00
    // DWARF: virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
protected:
    virtual void ResolveOperation(GameCore::Unit::Operations::Manager&) const;
    virtual void SpawnSomeZombies(GameCore::Unit::Operations::Manager*) const;
public:
    bool Deactivate(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&) const override;
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    ~SpyZombify() override;
};

} // namespace GameCore::Unit::Operations
