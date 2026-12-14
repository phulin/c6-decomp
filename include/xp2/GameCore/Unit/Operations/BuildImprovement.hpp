#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/SharedParameters/Instance.hpp"
#include "xp2/GameCore/Unit/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Unit::Operations {

class BuildImprovement : public GameCore::Unit::Operations::BaseHandler {
public:
    class ClassParameters;
    // XP2 declaration 0x2d970e0
    static void Register();
    // XP2 declaration 0x2d97110
    static GameCore::Unit::Operations::BuildImprovement * Create();
    // XP2 declaration 0x2d97150
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d972c0
    BuildImprovement();
    // XP2 declaration 0x2d972f0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2d97f80
    static GameCore::ImprovementTypes GetBestValidImprovement(const GameCore::Map::Plot::Instance * pkPlot, const GameCore::Unit::Instance * pkUnit, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d980d0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);
    // XP2 declaration 0x2d98520
    static GameCore::ImprovementTypes GetRequestImprovementType(const GameCore::Unit::Operations::Request & kOperationRequest);
protected:
    // XP2 declaration 0x2d98540
    virtual void SetAsRequestImprovementType(GameCore::Unit::Operations::Request * pkOperationRequest, GameCore::ImprovementTypes improvement) const;
public:
    // XP2 declaration 0x2d985d0
    static bool MakeRequest(GameCore::ImprovementTypes improvement, GameCore::Unit::Operations::Request * pkRequest);
    // XP2 declaration 0x2d98690
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2d98720
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2d98920
    virtual ~BuildImprovement();
    // XP2 declaration 0x2d98940
    // DWARF: virtual GameCore::Unit::Operations::BuildImprovement::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    virtual xp2::Type<"GameCore::Unit::Operations::BuildImprovement::ClassParameters"> * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2d98950
    // DWARF: virtual const GameCore::Unit::Operations::BuildImprovement::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    virtual const xp2::Type<"GameCore::Unit::Operations::BuildImprovement::ClassParameters"> * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
};

class BuildImprovement::ClassParameters : public GameCore::SharedParameters::Instance {
public:
    // XP2 declaration 0x2d97180
    virtual bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2d971c0
    virtual bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x2d97200
    // DWARF: virtual bool Read(const Data::TypedVariantMap & kParameters);
    virtual bool Read(const xp2::Type<"Data::TypedVariantMap"> & kParameters);
    // XP2 declaration 0x2d97240
    // DWARF: virtual bool Write(Data::TypedVariantMap & kParameters) const;
    virtual bool Write(xp2::Type<"Data::TypedVariantMap"> & kParameters) const;
    // XP2 declaration 0x2d97260
    // DWARF: virtual AutoVariableString toString() const;
    virtual xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2d98870
    ClassParameters();
    // XP2 declaration 0x2d98900
    virtual ~ClassParameters();
private:
    GameCore::ImprovementTypes eImprovementType;  // 0xc
};

} // namespace xp2::GameCore::Unit::Operations
