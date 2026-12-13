#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::NameUnit
namespace GameCore::Unit::Commands {
class NameUnit : public GameCore::Unit::Commands::BaseHandler {
public:
    // XP2 declaration 0x2d8cf70
    virtual ~NameUnit();  // virtual slot 0
    // XP2 declaration 0x2d8c9b0
    static void Register();
    // XP2 declaration 0x2d8ca30
    static GameCore::Unit::Commands::NameUnit * Create();
private:
    struct ClassParameters;
public:
    // XP2 declaration 0x2d8cb50
    NameUnit();
    // XP2 declaration 0x2d8cb70
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);  // virtual slot 3
    // XP2 declaration 0x2d8cc60
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);  // virtual slot 5
    // XP2 declaration 0x2d8cdb0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;  // virtual slot 7
    // XP2 declaration 0x2d8cb30
    static GameCore::UnitCommandTypes GetCommandType();
    // XP2 declaration 0x2d8cd30
    static bool MakeRequests(const GameCore::Player::UnitID & unitId, GameCore::Unit::Commands::Request * request);
    // XP2 declaration 0x2d8cd70
    static bool MakeRequests(const GameCore::PlayerTypes playerId, GameCore::IDType unitId, GameCore::Unit::Commands::Request * request);
    // No separate body
    static GameCore::Unit::Commands::NameUnit::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef);
    // No separate body
    static const GameCore::Unit::Commands::NameUnit::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::NameUnit::ClassParameters
namespace GameCore::Unit::Commands {
struct NameUnit::ClassParameters : public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x2d8ce70
    ClassParameters();
    // XP2 declaration 0x2d8cf20
    // XP2 declaration 0x2d8cf50
    virtual ~ClassParameters();  // virtual slot 0
    String::BasicU8 sName;  // offset 0x10
    // XP2 declaration 0x2d8cab0
    virtual bool Read(Serialization::IStream & loadFrom);  // virtual slot 2
    // XP2 declaration 0x2d8ca70
    virtual bool Write(Serialization::OStream & saveTo) const;  // virtual slot 3
    // XP2 declaration 0x2d8caf0
    virtual bool Read(const Data::TypedVariantMap & kParameters);  // virtual slot 4
};
}
#endif // XP2 scaffold
