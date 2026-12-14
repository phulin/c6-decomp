#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/SharedParameters/Instance.hpp"
#include "xp2/GameCore/Unit/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Operations {

class ExecuteScript : public GameCore::Unit::Operations::BaseHandler {
public:
    class ClassParameters;
    // XP2 declaration 0x2d9d0c0
    static void Register();
    // XP2 declaration 0x2d9d0f0
    static GameCore::Unit::Operations::ExecuteScript * Create();
    // XP2 declaration 0x2d9d130
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d9d210
    ExecuteScript();
    // XP2 declaration 0x2d9d240
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2d9d280
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
protected:
    // XP2 declaration 0x2d9d360
    bool TryScriptCallback(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, const char * sCallbackFunctionName);
public:
    // XP2 declaration 0x2d9d4f0
    virtual bool Update(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2d9d530
    virtual bool CheckComplete(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);
    // XP2 declaration 0x2d9d580
    virtual bool TurnStartCheck(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2d9d590
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d9d630
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2d9d740
    virtual ~ExecuteScript();
    // XP2 declaration 0x2d9d760
    // DWARF: virtual GameCore::Unit::Operations::ExecuteScript::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    virtual xp2::Type<"GameCore::Unit::Operations::ExecuteScript::ClassParameters"> * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2d9d770
    // DWARF: virtual const GameCore::Unit::Operations::ExecuteScript::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    virtual const xp2::Type<"GameCore::Unit::Operations::ExecuteScript::ClassParameters"> * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
private:
    int m_iTurnDuration;  // 0x10
    int m_iTurnsActive;  // 0x14
};

class ExecuteScript::ClassParameters : public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x2d9d160
    virtual bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2d9d1b0
    virtual bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x2d9d1f0
    // DWARF: virtual bool Read(const Data::TypedVariantMap & kInParameters);
    virtual bool Read(const xp2::Type<"Data::TypedVariantMap"> & kInParameters);
    // XP2 declaration 0x2d9d640
    ClassParameters();
    // XP2 declaration 0x2d9d6f0
    // XP2 declaration 0x2d9d720
    virtual ~ClassParameters();
private:
    xp2::Type<"Data::TypedVariantMap"> kParameters;  // 0x10
};

} // namespace xp2::GameCore::Unit::Operations
