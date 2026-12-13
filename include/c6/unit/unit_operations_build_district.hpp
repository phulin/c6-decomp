#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::BuildDistrict
namespace GameCore::Unit::Operations {
class BuildDistrict : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2d97040
    virtual ~BuildDistrict();  // virtual slot 0
    // XP2 declaration 0x2d968a0
    static void Register();
    // XP2 declaration 0x2d968d0
    static GameCore::Unit::Operations::BuildDistrict * Create();
    // XP2 declaration 0x2d96f80
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2d96910
    static GameCore::UnitOperationTypes GetOperationType();
private:
    struct ClassParameters;
public:
    // XP2 declaration 0x2d96a50
    BuildDistrict();
    // XP2 declaration 0x2d96a70
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;  // virtual slot 3
    // XP2 declaration 0x2d96bd0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);  // virtual slot 9
    // XP2 declaration 0x2d97060
    virtual GameCore::Unit::Operations::BuildDistrict::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 17
    // XP2 declaration 0x2d97070
    virtual const GameCore::Unit::Operations::BuildDistrict::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 18
    // XP2 declaration 0x2d96ef0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;  // virtual slot 16
    // XP2 declaration 0x2d96ed0
    static GameCore::DistrictTypes GetRequestDistrictType(const GameCore::SharedParameters::InstanceRef pkOperationRequest);
    // XP2 declaration 0x2d96ee0
    static void SetAsRequestDistrictType(GameCore::SharedParameters::InstanceRef pkOperationRequest, GameCore::DistrictTypes eDistrictType);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::BuildDistrict::ClassParameters
namespace GameCore::Unit::Operations {
struct BuildDistrict::ClassParameters : public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x2d96f90
    ClassParameters();
    // XP2 declaration 0x2d97020
    virtual ~ClassParameters();  // virtual slot 0
    GameCore::DistrictTypes eDistrictType;  // offset 0xc
    // XP2 declaration 0x2d96980
    virtual bool Read(Serialization::IStream & loadFrom);  // virtual slot 2
    // XP2 declaration 0x2d96940
    virtual bool Write(Serialization::OStream & saveTo) const;  // virtual slot 3
    // XP2 declaration 0x2d969c0
    virtual bool Read(const Data::TypedVariantMap & kParameters);  // virtual slot 4
    // XP2 declaration 0x2d969f0
    virtual AutoVariableString toString() const;  // virtual slot 6
};
}
#endif // XP2 scaffold
