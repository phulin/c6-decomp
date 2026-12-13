#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::ExecuteScript
namespace GameCore::Unit::Commands {
class ExecuteScript : public GameCore::Unit::Commands::BaseHandler {
public:
    // XP2 declaration 0x2d80c20
    virtual ~ExecuteScript();  // virtual slot 0
    // XP2 declaration 0x2d80610
    static void Register();
    // XP2 declaration 0x2d80690
    static GameCore::Unit::Commands::ExecuteScript * Create();
private:
    struct ClassParameters;
public:
    // XP2 declaration 0x2d80810
    ExecuteScript();
    // XP2 declaration 0x2d80830
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults);  // virtual slot 3
    // XP2 declaration 0x2d80850
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kCommand);  // virtual slot 5
    // XP2 declaration 0x2d80a40
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;  // virtual slot 7
    // XP2 declaration 0x2d80ae0
    static GameCore::UnitCommandTypes GetCommandType();
    // XP2 declaration 0x2d809c0
    static bool MakeRequests(const GameCore::Player::UnitID & unitId, GameCore::Unit::Commands::Request * request);
    // XP2 declaration 0x2d80a00
    static bool MakeRequests(const GameCore::PlayerTypes playerId, GameCore::IDType unitId, GameCore::Unit::Commands::Request * request);
    // XP2 declaration 0x2702e90
    static GameCore::Unit::Commands::ExecuteScript::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    // No separate body
    static const GameCore::Unit::Commands::ExecuteScript::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::ExecuteScript::ClassParameters
namespace GameCore::Unit::Commands {
struct ExecuteScript::ClassParameters : public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x2d80b00
    ClassParameters();
    // XP2 declaration 0x2d80bd0
    // XP2 declaration 0x2d80c00
    virtual ~ClassParameters();  // virtual slot 0
    String::BasicU8 sFunctionName;  // offset 0x10
    Data::TypedVariantMap kParameters;  // offset 0x18
    // XP2 declaration 0x2d80720
    virtual bool Read(Serialization::IStream & loadFrom);  // virtual slot 2
    // XP2 declaration 0x2d806d0
    virtual bool Write(Serialization::OStream & saveTo) const;  // virtual slot 3
    // XP2 declaration 0x2d80780
    virtual bool Read(const Data::TypedVariantMap & kInParameters);  // virtual slot 4
};
}
#endif // XP2 scaffold
