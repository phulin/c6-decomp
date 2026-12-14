#pragma once

#include "xp2/types.hpp"
#include "GameCore/SharedParameters/shared_parameters.hpp"
#include "c6/unit_commands/unit_commands.hpp"

namespace GameCore::Unit::Commands {

class NameUnit : public GameCore::Unit::Commands::BaseHandler {
public:
    class ClassParameters;
    // XP2 declaration 0x2d8c9b0
    static void Register();
    // XP2 declaration 0x2d8ca30
    static GameCore::Unit::Commands::NameUnit * Create();
    // XP2 declaration 0x2d8cb30
    static GameCore::UnitCommandTypes GetCommandType();
    // XP2 declaration 0x2d8cb50
    static void Construct();
    // XP2 declaration 0x2d8cb70
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);
    // XP2 declaration 0x2d8cc60
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);
    // XP2 declaration 0x2d8cd30
    static bool MakeRequests(const GameCore::Player::UnitID & unitId, GameCore::Unit::Commands::Request * request);
    // XP2 declaration 0x2d8cd70
    static bool MakeRequests(const GameCore::PlayerTypes playerId, GameCore::IDType unitId, GameCore::Unit::Commands::Request * request);
    // XP2 declaration 0x2d8cdb0
    virtual std::shared_ptr<c6::unit_commands::Parameters> MakeParameters() const;
    // XP2 declaration 0x2d8cf70
    virtual ~NameUnit();
};

class NameUnit::ClassParameters : public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x2d8ca70
    virtual bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2d8cab0
    virtual bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x2d8caf0
    // DWARF: virtual bool Read(const Data::TypedVariantMap & kParameters);
    virtual bool Read(const xp2::Type<"Data::TypedVariantMap"> & kParameters);
    // XP2 declaration 0x2d8ce70
    ClassParameters();
    // XP2 declaration 0x2d8cf20
    // XP2 declaration 0x2d8cf50
    virtual ~ClassParameters();
private:
    String::BasicU8 sName;  // 0x10
};

} // namespace GameCore::Unit::Commands
