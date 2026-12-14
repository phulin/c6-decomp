#pragma once

#include "GameCore/Interfaces/script_system.hpp"
#include "GameCore/SharedParameters/shared_parameters.hpp"
#include "c6/unit_commands/unit_commands.hpp"

namespace GameCore::Unit::Commands {

class ExecuteScript : public GameCore::Unit::Commands::BaseHandler {
public:
    class ClassParameters;
    // XP2 declaration 0x2702e90
    // DWARF: static GameCore::Unit::Commands::ExecuteScript::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    static xp2::Type<"GameCore::Unit::Commands::ExecuteScript::ClassParameters"> * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d80610
    static void Register();
    // XP2 declaration 0x2d80690
    static GameCore::Unit::Commands::ExecuteScript * Create();
    explicit ExecuteScript(Lua::Host&);
    bool CanStart(const c6::unit_commands::Actor*, const Command&, bool, c6::unit_commands::Values*);
    void Start(c6::unit_commands::Actor*, const Command&);
    bool CanStart(const c6::unit_commands::Actor& actor, const Command& cmd, bool preview,
                  c6::unit_commands::Values* out) override {
        return CanStart(&actor, cmd, preview, out);
    }
    void Start(c6::unit_commands::Actor& actor, const Command& cmd) override { Start(&actor, cmd); }
    // XP2 declaration 0x2d809c0
    static bool MakeRequests(const GameCore::Player::UnitID & unitId, GameCore::Unit::Commands::Request * request);
    // XP2 declaration 0x2d80a00
    static bool MakeRequests(const GameCore::PlayerTypes playerId, GameCore::IDType unitId, GameCore::Unit::Commands::Request * request);
    std::shared_ptr<c6::unit_commands::Parameters> MakeParameters() const override;
    // XP2 declaration 0x2d80ae0
    static GameCore::UnitCommandTypes GetCommandType();
    ~ExecuteScript() override;
private:
    Lua::Host& host;
};

class ExecuteScript::ClassParameters : public c6::unit_commands::Parameters {
public:
    // XP2 declaration 0x2d806d0
    virtual bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2d80720
    virtual bool Read(Serialization::IStream & loadFrom);
    bool Read(const Lua::Parameters&);
    bool Read(const c6::unit_commands::Values&) override;
    void WritePayload(std::ostream&, const c6::unit_commands::Codec&) const override;
    void ReadPayload(std::istream&, const c6::unit_commands::Codec&) override;
    ClassParameters();
    ~ClassParameters() override;
    std::string sFunctionName;
    Lua::Parameters kParameters;
};

} // namespace GameCore::Unit::Commands
