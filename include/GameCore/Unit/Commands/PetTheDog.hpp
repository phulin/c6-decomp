#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"

namespace GameCore::Unit::Commands {

class PetTheDog : public GameCore::Unit::Commands::BaseHandler {
public:
    // XP2 declaration 0x2d8de90
    static void Register();
    // XP2 declaration 0x2d8df10
    static GameCore::Unit::Commands::PetTheDog * Create();
    // XP2 declaration 0x2d8df50
    static void Construct();
    // XP2 declaration 0x2d8df80
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d8e190
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d8e2f0
    static GameCore::Unit::Commands::Request MakeRequest();
    // XP2 declaration 0x2d8e340
    virtual ~PetTheDog();
private:
    GameCore::UnitTypes m_eValidUnit;  // 0x10
    bool m_bCheckedForCat;  // 0x14
    bool m_bCatEnabled;  // 0x15
};

} // namespace GameCore::Unit::Commands
