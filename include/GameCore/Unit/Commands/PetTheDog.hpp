#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"

namespace Simulation::UnitCommands { inline constexpr Hash pet_the_dog = 0xba044881; }

namespace GameCore::Unit::Commands {

class PetTheDog : public GameCore::Unit::Commands::BaseHandler {
public:
    static void Register(GameCore::XP2::Unit::Commands::Manager&);
    static std::unique_ptr<PetTheDog> Create();
    PetTheDog();
    ~PetTheDog() override;
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;
    using BaseHandler::MakeRequest;
    // XP2 declaration 0x2d8e2f0
    static GameCore::Unit::Commands::Request MakeRequest();
private:
    const Simulation::UnitCommands::UnitRules* rules = nullptr;
    GameCore::UnitTypes m_eValidUnit;  // 0x10
    bool m_bCheckedForCat;  // 0x14
    bool m_bCatEnabled;  // 0x15
};

} // namespace GameCore::Unit::Commands
