#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::WMDStrike
namespace GameCore::Unit::Operations {
class WMDStrike : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2db9f70
    virtual ~WMDStrike();  // virtual slot 0
    // XP2 declaration 0x2db93b0
    static void Register();
    // XP2 declaration 0x2db93e0
    static GameCore::Unit::Operations::WMDStrike * Create();
    // XP2 declaration 0x2db9e00
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2db9420
    static GameCore::UnitOperationTypes GetOperationType();
private:
    struct ClassParameters;
public:
    // XP2 declaration 0x2db95c0
    WMDStrike();
    // XP2 declaration 0x2db95f0
    virtual bool Update(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::ProcessingData & kCallerData);  // virtual slot 5
    // XP2 declaration 0x2db96a0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;  // virtual slot 3
    // XP2 declaration 0x2db9bc0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;  // virtual slot 16
    // XP2 declaration 0x2db9f90
    virtual GameCore::Unit::Operations::WMDStrike::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 17
    // XP2 declaration 0x2db9fa0
    virtual const GameCore::Unit::Operations::WMDStrike::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 18
    // XP2 declaration 0x2db9ad0
    static bool MakeRequest(GameCore::WMDTypes eWMD, const GameCore::PlotCoord & kTargetLocation, GameCore::Unit::Operations::Request * pkRequest);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::WMDStrike::ClassParameters
namespace GameCore::Unit::Operations {
struct WMDStrike::ClassParameters : public GameCore::SharedParameters::Location0, public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x2db9eb0
    ClassParameters();
    // XP2 declaration 0x2db9f50
    virtual ~ClassParameters();  // virtual slot 0
    GameCore::WMDTypes eWMDType;  // offset 0x14
    // XP2 declaration 0x2db94a0
    virtual bool Read(Serialization::IStream & loadFrom);  // virtual slot 2
    // XP2 declaration 0x2db9450
    virtual bool Write(Serialization::OStream & saveTo) const;  // virtual slot 3
    // XP2 declaration 0x2db94f0
    virtual bool Read(const Data::TypedVariantMap & kParameters);  // virtual slot 4
    // XP2 declaration 0x2db9550
    virtual AutoVariableString toString() const;  // virtual slot 6
};
}
#endif // XP2 scaffold
