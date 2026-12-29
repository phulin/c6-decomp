#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace Data { class TypedVariantMap; }
namespace GameCore::City { class Instance; }
namespace GameCore::City::Operations { struct Operation; }
namespace GameCore::City::Operations { struct Request; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::City::Operations {

class Build : public GameCore::City::Operations::BaseHandler {
public:
    struct ClassParameters;
    struct ClassParameters : public GameCore::SharedParameters::Instance {
        GameCore::UnitTypes eUnitType;
        GameCore::BuildingTypes eBuildingType;
        GameCore::DistrictTypes eDistrictType;
        GameCore::ProjectTypes eProjectType;
        GameCore::MilitaryFormationTypes eMilitaryFormationType;
        uint uiModifiers;
        GameCore::PlotCoord kLocation;
        // XP2 declaration 0x28229b0
        ClassParameters();
        // XP2 declaration 0x1fe4b50
        GameCore::UnitTypes GetUnitType() const;
        // XP2 declaration 0x2822970
        void SetUnitType(GameCore::UnitTypes eType);
        // XP2 declaration 0x270bb70
        GameCore::BuildingTypes GetBuildingType() const;
        // XP2 declaration 0x2822960
        void SetBuildingType(GameCore::BuildingTypes eType);
        // XP2 declaration 0x270bb80
        GameCore::DistrictTypes GetDistrictType() const;
        // XP2 declaration 0x2822990
        void SetDistrictType(GameCore::DistrictTypes eType);
        // XP2 declaration 0x2424f00
        GameCore::ProjectTypes GetProjectType() const;
        // XP2 declaration 0x28229a0
        void SetProjectType(GameCore::ProjectTypes eType);
        uint GetModifiers() const;
        // XP2 declaration 0x2822950
        void SetModifiers(uint uiTheModifiers);
        // XP2 declaration 0x2775520
        const GameCore::PlotCoord & GetLocation() const;
        // XP2 declaration 0x1fe57c0
        void SetLocation(const GameCore::PlotCoord & kTheLocation);
        // XP2 declaration 0x2775510
        GameCore::MilitaryFormationTypes GetMilitaryFormationType() const;
        // XP2 declaration 0x2822980
        void SetMilitaryFormationType(GameCore::MilitaryFormationTypes eMilitaryFormation);
        // XP2 declaration 0x28216f0
        virtual bool Read(::Serialization::IStream & loadFrom);
        // XP2 declaration 0x2821770
        virtual bool Write(::Serialization::OStream & saveTo) const;
        // XP2 declaration 0x28217f0
        virtual bool Read(const ::Data::TypedVariantMap & kParameters);
        // XP2 declaration 0x28218c0
        virtual bool Write(::Data::TypedVariantMap & kParameters) const;
        // XP2 declaration 0x28218d0
        virtual AutoVariableString toString() const;
    };
    // XP2 declaration 0x28219a0
    static void Register();
    // XP2 declaration 0x28219d0
    static GameCore::City::Operations::Build * Create();
    // XP2 declaration 0x2821a10
    Build();
    // XP2 declaration 0x2821b60
    virtual bool CanStart(const GameCore::City::Instance * pkCity, const GameCore::City::Operations::Operation & kRequest, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2821a30
    virtual void Start(GameCore::City::Instance * pkCity, const GameCore::City::Operations::Request & kOperation);
    // XP2 declaration 0x2822620
    virtual bool Write(::Serialization::OStream & saveTo, const GameCore::City::Operations::Operation & kOperation) const;
    // XP2 declaration 0x2822740
    virtual bool Read(::Serialization::IStream & loadFrom, GameCore::City::Operations::Operation & kOperation);
    // XP2 declaration 0x2821cb0
    virtual bool MakeRequest(const ::Data::TypedVariantMap & kParameters, GameCore::City::Operations::Request * pkRequest) const;
    // XP2 declaration 0x2822ab0
    virtual GameCore::City::Operations::Build::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x2822ac0
    virtual const GameCore::City::Operations::Build::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    // XP2 declaration 0x28228c0
    virtual GameCore::SharedParameters::InstanceRef MakeParameters() const;
    // XP2 declaration 0x2821c80
    static GameCore::CityOperationTypes GetOperationType();
    // XP2 declaration 0x2822180
    static bool MakeRequest(GameCore::BuildingTypes eBuildingType, GameCore::City::Operations::Request * pkRequest);
    // XP2 declaration 0x2822230
    static bool MakeRequest(GameCore::BuildingTypes eBuildingType, const GameCore::PlotCoord & kLocation, GameCore::City::Operations::Request * pkRequest);
    // XP2 declaration 0x2822300
    static bool MakeRequest(GameCore::UnitTypes eUnitType, GameCore::City::Operations::Request * pkRequest);
    // XP2 declaration 0x28223d0
    static bool MakeRequest(GameCore::UnitTypes eUnitType, GameCore::MilitaryFormationTypes eFormation, GameCore::City::Operations::Request * pkRequest);
    // XP2 declaration 0x28224a0
    static bool MakeRequest(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord & kLocation, GameCore::City::Operations::Request * pkRequest);
    // XP2 declaration 0x2822570
    static bool MakeRequest(GameCore::ProjectTypes eProjectType, GameCore::City::Operations::Request * pkRequest);
    // XP2 declaration 0x1fe57b0
    static GameCore::City::Operations::Build::ClassParameters * EditParameters(GameCore::City::Operations::Operation & kOperation);
    // XP2 declaration 0x1fe4b40
    static const GameCore::City::Operations::Build::ClassParameters * GetParameters(const GameCore::City::Operations::Operation & kOperation);
};

// Linux XP2 RVA 0x28229b0
inline Build::ClassParameters::ClassParameters()
    : eUnitType(static_cast<GameCore::UnitTypes>(-1)),
      eBuildingType(static_cast<GameCore::BuildingTypes>(-1)),
      eDistrictType(static_cast<GameCore::DistrictTypes>(-1)),
      eProjectType(static_cast<GameCore::ProjectTypes>(-1)),
      eMilitaryFormationType(static_cast<GameCore::MilitaryFormationTypes>(-1)),
      uiModifiers(0) {}

// Linux XP2 RVA 0x2822960
inline void Build::ClassParameters::SetBuildingType(GameCore::BuildingTypes value) { eBuildingType = value; }

// Linux XP2 RVA 0x2822990
inline void Build::ClassParameters::SetDistrictType(GameCore::DistrictTypes value) { eDistrictType = value; }

// Linux XP2 RVA 0x1fe57c0
inline void Build::ClassParameters::SetLocation(const GameCore::PlotCoord & kTheLocation) {
    kLocation = kTheLocation;
}

// Linux XP2 RVA 0x2822980
inline void Build::ClassParameters::SetMilitaryFormationType(GameCore::MilitaryFormationTypes value) {
    eMilitaryFormationType = value;
}

// Linux XP2 RVA 0x28229a0
inline void Build::ClassParameters::SetProjectType(GameCore::ProjectTypes value) { eProjectType = value; }

// Linux XP2 RVA 0x2822970
inline void Build::ClassParameters::SetUnitType(GameCore::UnitTypes value) { eUnitType = value; }

} // namespace GameCore::City::Operations

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

namespace GameCore::City::Operations {

// Linux XP2 RVA 0x1fe4b40
inline const GameCore::City::Operations::Build::ClassParameters * Build::GetParameters(
    const GameCore::City::Operations::Operation & kOperation) {
    return static_cast<const ClassParameters *>(kOperation.pkParameters.get());
}

inline GameCore::City::Operations::Build::ClassParameters * Build::EditParameters(
    GameCore::City::Operations::Operation & kOperation) {
    return static_cast<ClassParameters *>(kOperation.pkParameters.get());
}

// Linux XP2 RVA 0x1fe4b50
inline GameCore::UnitTypes Build::ClassParameters::GetUnitType() const { return eUnitType; }

// Linux XP2 RVA 0x270bb70
inline GameCore::BuildingTypes Build::ClassParameters::GetBuildingType() const { return eBuildingType; }

// Linux XP2 RVA 0x270bb80
inline GameCore::DistrictTypes Build::ClassParameters::GetDistrictType() const { return eDistrictType; }

// Linux XP2 RVA 0x2424f00
inline GameCore::ProjectTypes Build::ClassParameters::GetProjectType() const { return eProjectType; }

// Linux XP2 RVA 0x2775520
inline const GameCore::PlotCoord & Build::ClassParameters::GetLocation() const { return kLocation; }

// Linux XP2 RVA 0x2775510
inline GameCore::MilitaryFormationTypes Build::ClassParameters::GetMilitaryFormationType() const {
    return eMilitaryFormationType;
}

inline Build::ClassParameters * Build::EditParameters(GameCore::SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

inline const Build::ClassParameters * Build::GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::City::Operations

namespace GameCore::City::Operations {

// Linux XP2 RVA 0x2822950
inline void Build::ClassParameters::SetModifiers(uint value) { uiModifiers = value; }

} // namespace GameCore::City::Operations
