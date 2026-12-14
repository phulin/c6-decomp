#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Unit/Espionage.hpp"

namespace GameCore::Unit::Operations {

class SpyZombify : public GameCore::Unit::Operations::SpyBaseHandler {
    using World = c6::spy_operations::World;
    using Registry = c6::unit_operations::Registry;
public:
    explicit SpyZombify(World&);
    static bool Register(Registry&, World&);
    static std::unique_ptr<SpyZombify> Create(World&);
    static int GetOperationType(const Registry&);
    using SpyBaseHandler::CanStart;
    bool CanStart(const c6::skip_turn::Manager&, const c6::skip_turn::Operation&,
                  std::optional<c6::PlotCoord>, bool) const override;
    void Start(c6::skip_turn::Manager&, const c6::skip_turn::Node&, c6::skip_turn::StartData&) const override;
    bool Update(c6::skip_turn::Manager&, const c6::skip_turn::Node&, c6::skip_turn::ProcessingData&) const override;
    bool CheckComplete(c6::skip_turn::Manager&, const c6::skip_turn::Node&, c6::skip_turn::ProcessingData&) const override;
    bool TurnStartCheck(c6::skip_turn::Manager*) const override;
    int GetTimeToComplete(const c6::skip_turn::Manager&) const override;
    // XP2 declaration 0x2db6940
    // DWARF: virtual Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    Localization::String GetOperationConfirmationText(GameCore::Unit::Instance * pkUnit) const;
    // XP2 declaration 0x2db6a00
    // DWARF: virtual Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
    Localization::String GetOperationDetailText(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkPlot) const;
protected:
    virtual void ResolveOperation(c6::skip_turn::Manager&) const;
    virtual void SpawnSomeZombies(c6::skip_turn::Manager*) const;
public:
    bool Deactivate(c6::skip_turn::Manager&, const c6::skip_turn::Node&) const override;
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    ~SpyZombify() override;
};

} // namespace GameCore::Unit::Operations
