#pragma once

#include "XP2/Types.hpp"
#include "String/Basic.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"

namespace Simulation::UnitCommands { inline constexpr Hash name_unit = 0xad2ecad4, name_key = 0xd98081f5; }

namespace GameCore::Unit::Commands {

class NameUnit : public GameCore::Unit::Commands::BaseHandler {
public:
    static void Register(GameCore::XP2::Unit::Commands::Manager&);
    static std::unique_ptr<NameUnit> Create();
    NameUnit();
    ~NameUnit() override;
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;

    class ClassParameters final : public Simulation::UnitCommands::Parameters {
    public:
        ClassParameters();
        ~ClassParameters() override;
        bool Write(std::ostream&) const;
        bool Read(std::istream&);
        bool Read(const ::Data::TypedVariantMap&);
        bool Read(const Simulation::UnitCommands::Values&) override;
        void WritePayload(std::ostream&, const Simulation::UnitCommands::Codec&) const override;
        void ReadPayload(std::istream&, const Simulation::UnitCommands::Codec&) override;
        String::BasicU8 sName;
    };
    std::shared_ptr<Simulation::UnitCommands::Parameters> MakeParameters() const override;

    // XP2 declaration 0x2d8cb30
    static GameCore::UnitCommandTypes GetCommandType();
    // XP2 declaration 0x2d8cd30
    static bool MakeRequests(const GameCore::Player::UnitID & unitId, GameCore::Unit::Commands::Request * request);
    // XP2 declaration 0x2d8cd70
    static bool MakeRequests(const GameCore::PlayerTypes playerId, GameCore::IDType unitId, GameCore::Unit::Commands::Request * request);

protected:
    const Simulation::UnitCommands::UnitRules* rules = nullptr;
    bool EligibleClass(const GameCore::Unit::Instance&) const;
    bool ImmediatelyName(const GameCore::Unit::Instance&) const;
    static const GameCore::Unit::Experience& ExperienceOf(const Simulation::UnitCommands::Actor&);
};

} // namespace GameCore::Unit::Commands
