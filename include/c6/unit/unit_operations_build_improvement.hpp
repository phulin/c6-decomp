#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::BuildImprovement
namespace GameCore::Unit::Operations {
class BuildImprovement : public GameCore::Unit::Operations::BaseHandler {
public:
    // XP2 declaration 0x2d98920
    virtual ~BuildImprovement();  // virtual slot 0
    // XP2 declaration 0x2d970e0
    static void Register();
    // XP2 declaration 0x2d97110
    static GameCore::Unit::Operations::BuildImprovement * Create();
    // XP2 declaration 0x2d98720
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2d97150
    static GameCore::UnitOperationTypes GetOperationType();
private:
    struct ClassParameters;
public:
    // XP2 declaration 0x2d972c0
    BuildImprovement();
    // XP2 declaration 0x2d972f0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;  // virtual slot 3
    // XP2 declaration 0x2d980d0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);  // virtual slot 9
    // XP2 declaration 0x2d98690
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;  // virtual slot 16
    // XP2 declaration 0x2d98940
    virtual GameCore::Unit::Operations::BuildImprovement::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 17
    // XP2 declaration 0x2d98950
    virtual const GameCore::Unit::Operations::BuildImprovement::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 18
    // XP2 declaration 0x2d985d0
    static bool MakeRequest(GameCore::ImprovementTypes improvement, GameCore::Unit::Operations::Request * pkRequest);
    // XP2 declaration 0x2d98520
    static GameCore::ImprovementTypes GetRequestImprovementType(const GameCore::Unit::Operations::Request & kOperationRequest);
    // XP2 declaration 0x2d97f80
    static GameCore::ImprovementTypes GetBestValidImprovement(const GameCore::Map::Plot::Instance * pkPlot, const GameCore::Unit::Instance * pkUnit, GameCore::PlayerTypes ePlayer);
protected:
    // XP2 declaration 0x2d98540
    virtual void SetAsRequestImprovementType(GameCore::Unit::Operations::Request * pkOperationRequest, GameCore::ImprovementTypes improvement) const;  // virtual slot 25
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::BuildImprovement::ClassParameters
namespace GameCore::Unit::Operations {
struct BuildImprovement::ClassParameters : public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x2d98870
    ClassParameters();
    // XP2 declaration 0x2d98900
    virtual ~ClassParameters();  // virtual slot 0
    GameCore::ImprovementTypes eImprovementType;  // offset 0xc
    // XP2 declaration 0x2d971c0
    virtual bool Read(Serialization::IStream & loadFrom);  // virtual slot 2
    // XP2 declaration 0x2d97180
    virtual bool Write(Serialization::OStream & saveTo) const;  // virtual slot 3
    // XP2 declaration 0x2d97200
    virtual bool Read(const Data::TypedVariantMap & kParameters);  // virtual slot 4
    // XP2 declaration 0x2d97240
    virtual bool Write(Data::TypedVariantMap & kParameters) const;  // virtual slot 5
    // XP2 declaration 0x2d97260
    virtual AutoVariableString toString() const;  // virtual slot 6
};
}
#endif // XP2 scaffold
