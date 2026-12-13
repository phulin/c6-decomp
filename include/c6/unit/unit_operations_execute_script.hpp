#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::ExecuteScript
namespace GameCore::Unit::Operations {
class ExecuteScript : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2d9d740
    virtual ~ExecuteScript();  // virtual slot 0
    // XP2 declaration 0x2d9d0c0
    static void Register();
    // XP2 declaration 0x2d9d0f0
    static GameCore::Unit::Operations::ExecuteScript * Create();
    // XP2 declaration 0x2d9d630
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2d9d130
    static GameCore::UnitOperationTypes GetOperationType();
private:
    struct ClassParameters;
public:
    // XP2 declaration 0x2d9d210
    ExecuteScript();
    // XP2 declaration 0x2d9d240
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;  // virtual slot 3
    // XP2 declaration 0x2d9d280
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);  // virtual slot 9
    // XP2 declaration 0x2d9d4f0
    virtual bool Update(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);  // virtual slot 5
    // XP2 declaration 0x2d9d530
    virtual bool CheckComplete(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);  // virtual slot 6
    // XP2 declaration 0x2d9d580
    virtual bool TurnStartCheck(GameCore::Unit::Instance * pkUnit);  // virtual slot 7
    // XP2 declaration 0x2d9d590
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;  // virtual slot 16
    // XP2 declaration 0x2d9d760
    virtual GameCore::Unit::Operations::ExecuteScript::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 17
    // XP2 declaration 0x2d9d770
    virtual const GameCore::Unit::Operations::ExecuteScript::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 18
protected:
    // XP2 declaration 0x2d9d360
    bool TryScriptCallback(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, const char * sCallbackFunctionName);
    int m_iTurnDuration;  // offset 0x10
    int m_iTurnsActive;  // offset 0x14
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::ExecuteScript::ClassParameters
namespace GameCore::Unit::Operations {
struct ExecuteScript::ClassParameters : public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x2d9d640
    ClassParameters();
    // XP2 declaration 0x2d9d6f0
    // XP2 declaration 0x2d9d720
    virtual ~ClassParameters();  // virtual slot 0
    Data::TypedVariantMap kParameters;  // offset 0x10
    // XP2 declaration 0x2d9d1b0
    virtual bool Read(Serialization::IStream & loadFrom);  // virtual slot 2
    // XP2 declaration 0x2d9d160
    virtual bool Write(Serialization::OStream & saveTo) const;  // virtual slot 3
    // XP2 declaration 0x2d9d1f0
    virtual bool Read(const Data::TypedVariantMap & kInParameters);  // virtual slot 4
};
}
#endif // XP2 scaffold
