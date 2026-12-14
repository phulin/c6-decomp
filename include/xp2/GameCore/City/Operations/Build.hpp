#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/City/Operations/BaseHandler.hpp"
#include "xp2/GameCore/SharedParameters/Instance.hpp"

namespace xp2::GameCore::City::Operations {

class Build : public GameCore::City::Operations::BaseHandler {
public:
    class ClassParameters;
    // XP2 declaration 0x28219d0
    static GameCore::City::Operations::Build * Create();
    // XP2 declaration 0x2821a10
    Build();
    // XP2 declaration 0x2822a90
    virtual ~Build();
};

class Build::ClassParameters : public GameCore::SharedParameters::Instance {
protected:
    ClassParameters() = default;
public:
    // XP2 declaration 0x270c060
    ClassParameters(Build::ClassParameters &&);
    // XP2 declaration 0x270c0e0
    ClassParameters(const Build::ClassParameters &);
    // XP2 declaration 0x28218c0
    // DWARF: virtual bool Write(Data::TypedVariantMap & kParameters) const;
    virtual bool Write(xp2::Type<"Data::TypedVariantMap"> & kParameters) const;
    // XP2 declaration 0x2822a70
    virtual ~ClassParameters();
    // XP2 declaration 0x2861a80
    Build::ClassParameters & operator=(Build::ClassParameters &&);
    // XP2 declaration 0x2861b50
    Build::ClassParameters & operator=(const Build::ClassParameters &);
private:
    GameCore::UnitTypes eUnitType;  // 0xc
    GameCore::BuildingTypes eBuildingType;  // 0x10
    GameCore::DistrictTypes eDistrictType;  // 0x14
    GameCore::ProjectTypes eProjectType;  // 0x18
    GameCore::MilitaryFormationTypes eMilitaryFormationType;  // 0x1c
    unsigned int uiModifiers;  // 0x20
    GameCore::PlotCoord kLocation;  // 0x24
};

} // namespace xp2::GameCore::City::Operations
