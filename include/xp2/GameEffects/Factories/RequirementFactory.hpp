#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IRequirementFactory.hpp"

namespace xp2::GameEffects::Factories {

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::AllianceAtWarWithCombatTarget">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25a4140
    RequirementFactory();
    // XP2 declaration 0x25a4230
    virtual ~RequirementFactory();
    // XP2 declaration 0x25a4250
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25a4260
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25a4270
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25a4320
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25a4490
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::AllianceCityHasRouteBetweenAllies">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25a4920
    RequirementFactory();
    // XP2 declaration 0x25a4a10
    virtual ~RequirementFactory();
    // XP2 declaration 0x25a4a30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25a4a40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25a4a50
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25a4b00
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25a4c70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::AllianceNotCombatTargetReligion">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25b06e0
    RequirementFactory();
    // XP2 declaration 0x25b07d0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25b07f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25b0800
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25b0810
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25b08c0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25b0a30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::AllianceSharesSecretSociety">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25a5150
    RequirementFactory();
    // XP2 declaration 0x25a5240
    virtual ~RequirementFactory();
    // XP2 declaration 0x25a5260
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25a5270
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25a5280
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25a5330
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25a54a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::Ally">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x24fc0a0
    RequirementFactory();
    // XP2 declaration 0x24fc190
    virtual ~RequirementFactory();
    // XP2 declaration 0x24fc1b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24fc1c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24fc1d0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x24fc280
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x24fc3f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::AlwaysMet">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x244ffc0
    RequirementFactory();
    // XP2 declaration 0x2450250
    virtual ~RequirementFactory();
    // XP2 declaration 0x2450270
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2450280
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2450290
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2450340
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x24504c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::AttackerPlotImprovementDefenseStrength">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x24fc8b0
    RequirementFactory();
    // XP2 declaration 0x24fc9a0
    virtual ~RequirementFactory();
    // XP2 declaration 0x24fc9c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24fc9d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24fc9e0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x24fca90
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x24fcc00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::AttackerPlotImprovementTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x24fd180
    RequirementFactory();
    // XP2 declaration 0x24fd270
    virtual ~RequirementFactory();
    // XP2 declaration 0x24fd290
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24fd2a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24fd2b0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x24fd360
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x24fd4d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityConverted">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25a5b90
    RequirementFactory();
    // XP2 declaration 0x25a5c80
    virtual ~RequirementFactory();
    // XP2 declaration 0x25a5ca0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25a5cb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25a5cc0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25a5d70
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25a5ee0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityFollowsPantheon">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x24fdc60
    RequirementFactory();
    // XP2 declaration 0x24fdd50
    virtual ~RequirementFactory();
    // XP2 declaration 0x24fdd70
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24fdd80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24fdd90
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x24fde40
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x24fdfb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityFollowsReligion">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x24fe670
    RequirementFactory();
    // XP2 declaration 0x24fe760
    virtual ~RequirementFactory();
    // XP2 declaration 0x24fe780
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24fe790
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24fe7a0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x24fe850
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x24fe9c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityHasAnyWonder">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x24feea0
    RequirementFactory();
    // XP2 declaration 0x24fef90
    virtual ~RequirementFactory();
    // XP2 declaration 0x24fefb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24fefc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24fefd0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x24ff080
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x24ff1f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityHasBuilding">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x24ff8d0
    RequirementFactory();
    // XP2 declaration 0x24ff9c0
    virtual ~RequirementFactory();
    // XP2 declaration 0x24ff9e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x24ff9f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x24ffa00
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x24ffab0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x24ffc20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityHasBuildingTier">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x262bbe0
    RequirementFactory();
    // XP2 declaration 0x262bcd0
    virtual ~RequirementFactory();
    // XP2 declaration 0x262bcf0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x262bd00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x262bd10
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x262bdc0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x262bf30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityHasCounterspy">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2500130
    RequirementFactory();
    // XP2 declaration 0x2500220
    virtual ~RequirementFactory();
    // XP2 declaration 0x2500240
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2500250
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2500260
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2500310
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2500480
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityHasDistrict">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25a65b0
    RequirementFactory();
    // XP2 declaration 0x25a66a0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25a66c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25a66d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25a66e0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25a6790
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25a6910
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityHasFeature">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2500960
    RequirementFactory();
    // XP2 declaration 0x2500a50
    virtual ~RequirementFactory();
    // XP2 declaration 0x2500a70
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2500a80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2500a90
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2500b40
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2500cb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityHasFullLoyalty">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25a6e30
    RequirementFactory();
    // XP2 declaration 0x25a6f20
    virtual ~RequirementFactory();
    // XP2 declaration 0x25a6f40
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25a6f50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25a6f60
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25a7010
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25a7180
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityHasGarrisonUnit">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25a7650
    RequirementFactory();
    // XP2 declaration 0x25a7740
    virtual ~RequirementFactory();
    // XP2 declaration 0x25a7760
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25a7770
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25a7780
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25a7830
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25a79a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityHasGovernor">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25a7e70
    RequirementFactory();
    // XP2 declaration 0x25a7f60
    virtual ~RequirementFactory();
    // XP2 declaration 0x25a7f80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25a7f90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25a7fa0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25a8050
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25a81c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityHasGovernorWithXTitles">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25a88e0
    RequirementFactory();
    // XP2 declaration 0x25a89d0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25a89f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25a8a00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25a8a10
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25a8ac0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25a8c30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityHasHighAdjacencyDistrict">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25a9340
    RequirementFactory();
    // XP2 declaration 0x25a9430
    virtual ~RequirementFactory();
    // XP2 declaration 0x25a9450
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25a9460
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25a9470
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25a9520
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25a9690
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityHasNationalPark">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2501600
    RequirementFactory();
    // XP2 declaration 0x25016f0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2501710
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2501720
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2501730
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25017e0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2501950
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityHasResourceTypeImproved">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2502010
    RequirementFactory();
    // XP2 declaration 0x2502100
    virtual ~RequirementFactory();
    // XP2 declaration 0x2502120
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2502130
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2502140
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25021f0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2502360
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityHasSpecificGovernorPromotion">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25a9b70
    RequirementFactory();
    // XP2 declaration 0x25a9c60
    virtual ~RequirementFactory();
    // XP2 declaration 0x25a9c80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25a9c90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25a9ca0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25a9d50
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25a9ec0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityHasXFeatureType">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25aa390
    RequirementFactory();
    // XP2 declaration 0x25aa480
    virtual ~RequirementFactory();
    // XP2 declaration 0x25aa4a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25aa4b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25aa4c0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25aa570
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25aa6e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityHasXPopulation">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25aabb0
    RequirementFactory();
    // XP2 declaration 0x25aaca0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25aacc0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25aacd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25aace0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25aad90
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25aaf00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityHasXSpecialtyDistricts">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25ab3c0
    RequirementFactory();
    // XP2 declaration 0x25ab4b0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25ab4d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ab4e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ab4f0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25ab5a0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25ab720
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityHasXTerrainType">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25abc40
    RequirementFactory();
    // XP2 declaration 0x25abd30
    virtual ~RequirementFactory();
    // XP2 declaration 0x25abd50
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25abd60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25abd70
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25abe20
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25abf90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityIsOriginalCapital">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2502ae0
    RequirementFactory();
    // XP2 declaration 0x2502bd0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2502bf0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2502c00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2502c10
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2502cc0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2502e30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityIsOwnerCapitalContinent">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25032c0
    RequirementFactory();
    // XP2 declaration 0x25033b0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25033d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25033e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25033f0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25034a0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2503610
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityIsPowered">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x262c400
    RequirementFactory();
    // XP2 declaration 0x262c4f0
    virtual ~RequirementFactory();
    // XP2 declaration 0x262c510
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x262c520
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x262c530
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x262c5e0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x262c750
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityIsProducingProject">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2503ad0
    RequirementFactory();
    // XP2 declaration 0x2503bc0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2503be0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2503bf0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2503c00
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2503cb0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2503e20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityLiberated">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25ac470
    RequirementFactory();
    // XP2 declaration 0x25ac560
    virtual ~RequirementFactory();
    // XP2 declaration 0x25ac580
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ac590
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ac5a0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25ac650
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25ac7c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityLocationMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25042e0
    RequirementFactory();
    // XP2 declaration 0x25043d0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25043f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2504400
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2504410
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25044c0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2504640
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityOccupied">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25acc80
    RequirementFactory();
    // XP2 declaration 0x25acd70
    virtual ~RequirementFactory();
    // XP2 declaration 0x25acd90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25acda0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25acdb0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25ace60
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25acfd0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityOriginalOwner">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2504ad0
    RequirementFactory();
    // XP2 declaration 0x2504bc0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2504be0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2504bf0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2504c00
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2504cb0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2504e20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityOwnerAllyIsAtWar">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25ad520
    RequirementFactory();
    // XP2 declaration 0x25ad610
    virtual ~RequirementFactory();
    // XP2 declaration 0x25ad630
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ad640
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ad650
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25ad700
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25ad870
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityRazed">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25add40
    RequirementFactory();
    // XP2 declaration 0x25ade30
    virtual ~RequirementFactory();
    // XP2 declaration 0x25ade50
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ade60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ade70
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25adf20
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25ae090
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CityTransferTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25052b0
    RequirementFactory();
    // XP2 declaration 0x25053a0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25053c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25053d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25053e0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2505490
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2505610
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CivilizationLevel">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2505aa0
    RequirementFactory();
    // XP2 declaration 0x2505b90
    virtual ~RequirementFactory();
    // XP2 declaration 0x2505bb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2505bc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2505bd0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2505c80
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2505df0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CollectionAllMet">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2450960
    RequirementFactory();
    // XP2 declaration 0x2450a50
    virtual ~RequirementFactory();
    // XP2 declaration 0x2450a70
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2450a80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2450a90
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2450b40
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2450cb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CollectionAnyMet">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x24511f0
    RequirementFactory();
    // XP2 declaration 0x24512e0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2451300
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2451310
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2451320
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x24513d0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2451540
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CollectionCountAtLeast">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2451a00
    RequirementFactory();
    // XP2 declaration 0x2451af0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2451b10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2451b20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2451b30
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2451be0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2451d50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CollectionCountEquals">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2452200
    RequirementFactory();
    // XP2 declaration 0x24522f0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2452310
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2452320
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2452330
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x24523e0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2452550
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CollectionCountGreaterThan">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2452a00
    RequirementFactory();
    // XP2 declaration 0x2452af0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2452b10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2452b20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2452b30
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2452be0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2452d50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CombatAttackerIsEmergencyMember">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25ae760
    RequirementFactory();
    // XP2 declaration 0x25ae850
    virtual ~RequirementFactory();
    // XP2 declaration 0x25ae870
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ae880
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ae890
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25ae940
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25aeab0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CombatAttackerIsEmergencyMemberWithScore">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x262ce20
    RequirementFactory();
    // XP2 declaration 0x262cf10
    virtual ~RequirementFactory();
    // XP2 declaration 0x262cf30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x262cf40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x262cf50
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x262d000
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x262d170
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CombatAttackerIsPlayer">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25aef40
    RequirementFactory();
    // XP2 declaration 0x25af030
    virtual ~RequirementFactory();
    // XP2 declaration 0x25af050
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25af060
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25af070
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25af120
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25af290
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CombatDefenderIsEmergencyMember">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25af720
    RequirementFactory();
    // XP2 declaration 0x25af810
    virtual ~RequirementFactory();
    // XP2 declaration 0x25af830
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25af840
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25af850
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25af900
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25afa70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CombatDefenderIsEmergencyMemberWithScore">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x262d600
    RequirementFactory();
    // XP2 declaration 0x262d6f0
    virtual ~RequirementFactory();
    // XP2 declaration 0x262d710
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x262d720
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x262d730
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x262d7e0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x262d950
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CombatDefenderIsPlayer">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25aff00
    RequirementFactory();
    // XP2 declaration 0x25afff0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25b0010
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25b0020
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25b0030
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25b00e0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25b0250
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CombatOtherPlayerIsHuman">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2506270
    RequirementFactory();
    // XP2 declaration 0x2506360
    virtual ~RequirementFactory();
    // XP2 declaration 0x2506380
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2506390
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25063a0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2506450
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25065c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CombatResultsAttackingUnitHasTag">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2506a50
    RequirementFactory();
    // XP2 declaration 0x2506b40
    virtual ~RequirementFactory();
    // XP2 declaration 0x2506b60
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2506b70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2506b80
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2506c30
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2506da0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CombatResultsDefenderIsDistrict">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2507230
    RequirementFactory();
    // XP2 declaration 0x2507320
    virtual ~RequirementFactory();
    // XP2 declaration 0x2507340
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2507350
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2507360
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2507410
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2507580
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CombatResultsUnitDied">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25b0ec0
    RequirementFactory();
    // XP2 declaration 0x25b0fb0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25b0fd0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25b0fe0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25b0ff0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25b10a0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25b1210
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CombatTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2507a10
    RequirementFactory();
    // XP2 declaration 0x2507b00
    virtual ~RequirementFactory();
    // XP2 declaration 0x2507b20
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2507b30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2507b40
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2507bf0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2507d60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CombatVersusTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25b16a0
    RequirementFactory();
    // XP2 declaration 0x25b1790
    virtual ~RequirementFactory();
    // XP2 declaration 0x25b17b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25b17c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25b17d0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25b1880
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25b19f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::CultureBombed">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25081f0
    RequirementFactory();
    // XP2 declaration 0x25082e0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2508300
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2508310
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2508320
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25083d0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2508540
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::DeclaredFriend">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2508c10
    RequirementFactory();
    // XP2 declaration 0x2508d00
    virtual ~RequirementFactory();
    // XP2 declaration 0x2508d20
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2508d30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2508d40
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2508df0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2508f60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::DefensivePact">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2509440
    RequirementFactory();
    // XP2 declaration 0x2509530
    virtual ~RequirementFactory();
    // XP2 declaration 0x2509550
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2509560
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2509570
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2509620
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2509790
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::Delegation">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2509c70
    RequirementFactory();
    // XP2 declaration 0x2509d60
    virtual ~RequirementFactory();
    // XP2 declaration 0x2509d80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2509d90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2509da0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2509e50
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2509fc0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::DemandReceived">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x250a4a0
    RequirementFactory();
    // XP2 declaration 0x250a590
    virtual ~RequirementFactory();
    // XP2 declaration 0x250a5b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x250a5c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x250a5d0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x250a680
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x250a7f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::Denounced">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x250acb0
    RequirementFactory();
    // XP2 declaration 0x250ada0
    virtual ~RequirementFactory();
    // XP2 declaration 0x250adc0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x250add0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x250ade0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x250ae90
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x250b000
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::DenouncedFriend">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x250b4e0
    RequirementFactory();
    // XP2 declaration 0x250b5d0
    virtual ~RequirementFactory();
    // XP2 declaration 0x250b5f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x250b600
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x250b610
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x250b6c0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x250b830
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::DistrictTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x250bcf0
    RequirementFactory();
    // XP2 declaration 0x250bde0
    virtual ~RequirementFactory();
    // XP2 declaration 0x250be00
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x250be10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x250be20
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x250bed0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x250c040
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::EraIs">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x250c4d0
    RequirementFactory();
    // XP2 declaration 0x250c5c0
    virtual ~RequirementFactory();
    // XP2 declaration 0x250c5e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x250c5f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x250c600
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x250c6b0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x250c820
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::EspionageIntrusionDetected">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x250ccf0
    RequirementFactory();
    // XP2 declaration 0x250cde0
    virtual ~RequirementFactory();
    // XP2 declaration 0x250ce00
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x250ce10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x250ce20
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x250ced0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x250d040
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::FoundedNoReligion">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x250d500
    RequirementFactory();
    // XP2 declaration 0x250d5f0
    virtual ~RequirementFactory();
    // XP2 declaration 0x250d610
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x250d620
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x250d630
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x250d6e0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x250d850
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::FriendlyCityOccupied">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x250dd10
    RequirementFactory();
    // XP2 declaration 0x250de00
    virtual ~RequirementFactory();
    // XP2 declaration 0x250de20
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x250de30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x250de40
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x250def0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x250e060
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::GameClimateLevelAtLeast">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x262dde0
    RequirementFactory();
    // XP2 declaration 0x262ded0
    virtual ~RequirementFactory();
    // XP2 declaration 0x262def0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x262df00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x262df10
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x262dfc0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x262e130
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::GameEraAtLeast">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x250e520
    RequirementFactory();
    // XP2 declaration 0x250e610
    virtual ~RequirementFactory();
    // XP2 declaration 0x250e630
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x250e640
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x250e650
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x250e700
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x250e870
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::GameEraAtLeastExpansion">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25b1e80
    RequirementFactory();
    // XP2 declaration 0x25b1f70
    virtual ~RequirementFactory();
    // XP2 declaration 0x25b1f90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25b1fa0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25b1fb0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25b2060
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25b21d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::GameEraAtMostExpansion">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25b2690
    RequirementFactory();
    // XP2 declaration 0x25b2780
    virtual ~RequirementFactory();
    // XP2 declaration 0x25b27a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25b27b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25b27c0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25b2870
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25b29e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::GameEraIs">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25b2ea0
    RequirementFactory();
    // XP2 declaration 0x25b2f90
    virtual ~RequirementFactory();
    // XP2 declaration 0x25b2fb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25b2fc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25b2fd0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25b3080
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25b31f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::GameHasCivilizationOrLeaderTrait">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25b36b0
    RequirementFactory();
    // XP2 declaration 0x25b37a0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25b37c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25b37d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25b37e0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25b3890
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25b3a00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::GameIsMultiplayer">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x250ef40
    RequirementFactory();
    // XP2 declaration 0x250f030
    virtual ~RequirementFactory();
    // XP2 declaration 0x250f050
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x250f060
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x250f070
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x250f120
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x250f290
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::GameTurnAtLeast">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x250f720
    RequirementFactory();
    // XP2 declaration 0x250f810
    virtual ~RequirementFactory();
    // XP2 declaration 0x250f830
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x250f840
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x250f850
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x250f900
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x250fa70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::GameTurnMaxReached">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x250ff30
    RequirementFactory();
    // XP2 declaration 0x2510020
    virtual ~RequirementFactory();
    // XP2 declaration 0x2510040
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2510050
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2510060
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2510110
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2510280
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::GameVictoryEnabled">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2510740
    RequirementFactory();
    // XP2 declaration 0x2510830
    virtual ~RequirementFactory();
    // XP2 declaration 0x2510850
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2510860
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2510870
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2510920
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2510a90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::GreatPersonTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25b3e80
    RequirementFactory();
    // XP2 declaration 0x25b3f70
    virtual ~RequirementFactory();
    // XP2 declaration 0x25b3f90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25b3fa0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25b3fb0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25b4060
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25b41d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::HadFriendlyMeeting">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2510f20
    RequirementFactory();
    // XP2 declaration 0x2511010
    virtual ~RequirementFactory();
    // XP2 declaration 0x2511030
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2511040
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2511050
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2511100
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2511270
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::MapHasFeature">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2511730
    RequirementFactory();
    // XP2 declaration 0x2511820
    virtual ~RequirementFactory();
    // XP2 declaration 0x2511840
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2511850
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2511860
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2511910
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2511a80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::Met">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2453e00
    RequirementFactory();
    // XP2 declaration 0x2453ef0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2453f10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2453f20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2453f30
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2453fe0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2454160
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::NearCultureBorder">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25b4890
    RequirementFactory();
    // XP2 declaration 0x25b4980
    virtual ~RequirementFactory();
    // XP2 declaration 0x25b49a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25b49b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25b49c0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25b4a70
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25b4be0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::NeverMet">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x24545f0
    RequirementFactory();
    // XP2 declaration 0x24546e0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2454700
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2454710
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2454720
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x24547d0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2454950
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::NotMet">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2454de0
    RequirementFactory();
    // XP2 declaration 0x2454ed0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2454ef0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2454f00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2454f10
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2454fc0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2455140
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::OpenBorders">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2511f10
    RequirementFactory();
    // XP2 declaration 0x2512000
    virtual ~RequirementFactory();
    // XP2 declaration 0x2512020
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2512030
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2512040
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25120f0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2512260
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::OpponentEraAgeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25b50b0
    RequirementFactory();
    // XP2 declaration 0x25b51a0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25b51c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25b51d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25b51e0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25b5290
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25b5410
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::OpponentEraAtLeast">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25b5890
    RequirementFactory();
    // XP2 declaration 0x25b5980
    virtual ~RequirementFactory();
    // XP2 declaration 0x25b59a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25b59b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25b59c0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25b5a70
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25b5bf0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::OpponentIsBarbarian">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25b6070
    RequirementFactory();
    // XP2 declaration 0x25b6160
    virtual ~RequirementFactory();
    // XP2 declaration 0x25b6180
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25b6190
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25b61a0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25b6250
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25b63c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::OpponentIsDistrict">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2512770
    RequirementFactory();
    // XP2 declaration 0x2512860
    virtual ~RequirementFactory();
    // XP2 declaration 0x2512880
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2512890
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25128a0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2512950
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2512ac0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::OpponentIsFortified">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2512f50
    RequirementFactory();
    // XP2 declaration 0x2513040
    virtual ~RequirementFactory();
    // XP2 declaration 0x2513060
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2513070
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2513080
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2513130
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25132a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::OpponentIsFreeCity">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25b6850
    RequirementFactory();
    // XP2 declaration 0x25b6940
    virtual ~RequirementFactory();
    // XP2 declaration 0x25b6960
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25b6970
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25b6980
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25b6a30
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25b6ba0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::OpponentIsMinorCiv">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25b7030
    RequirementFactory();
    // XP2 declaration 0x25b7120
    virtual ~RequirementFactory();
    // XP2 declaration 0x25b7140
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25b7150
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25b7160
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25b7210
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25b7380
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::OpponentIsOtherReligion">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2513730
    RequirementFactory();
    // XP2 declaration 0x2513820
    virtual ~RequirementFactory();
    // XP2 declaration 0x2513840
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2513850
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2513860
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2513910
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2513a80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::OpponentIsStronger">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2513f10
    RequirementFactory();
    // XP2 declaration 0x2514000
    virtual ~RequirementFactory();
    // XP2 declaration 0x2514020
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2514030
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2514040
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25140f0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2514260
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::OpponentIsWounded">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25146f0
    RequirementFactory();
    // XP2 declaration 0x25147e0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2514800
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2514810
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2514820
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25148d0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2514a40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::OpponentUnitDomainMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2514ed0
    RequirementFactory();
    // XP2 declaration 0x2514fc0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2514fe0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2514ff0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2515000
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25150b0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2515220
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::OpponentUnitPromotionClassMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25156b0
    RequirementFactory();
    // XP2 declaration 0x25157a0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25157c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25157d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25157e0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2515890
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2515a00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::OpponentUnitTagMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2515e90
    RequirementFactory();
    // XP2 declaration 0x2515f80
    virtual ~RequirementFactory();
    // XP2 declaration 0x2515fa0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2515fb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2515fc0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2516070
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25161e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::OpponentUnitTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2516670
    RequirementFactory();
    // XP2 declaration 0x2516760
    virtual ~RequirementFactory();
    // XP2 declaration 0x2516780
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2516790
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25167a0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2516850
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25169c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::OpponentWasKilled">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25b7810
    RequirementFactory();
    // XP2 declaration 0x25b7900
    virtual ~RequirementFactory();
    // XP2 declaration 0x25b7920
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25b7930
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25b7940
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25b79f0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25b7b70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerAllianceLevelWithPlayer">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25b8000
    RequirementFactory();
    // XP2 declaration 0x25b80f0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25b8110
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25b8120
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25b8130
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25b81e0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25b8350
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25b8a20
    RequirementFactory();
    // XP2 declaration 0x25b8b10
    virtual ~RequirementFactory();
    // XP2 declaration 0x25b8b30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25b8b40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25b8b50
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25b8c00
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25b8d70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerAtWarAndHaveMet">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25b9440
    RequirementFactory();
    // XP2 declaration 0x25b9530
    virtual ~RequirementFactory();
    // XP2 declaration 0x25b9550
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25b9560
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25b9570
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25b9620
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25b9790
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25b9ca0
    RequirementFactory();
    // XP2 declaration 0x25b9d90
    virtual ~RequirementFactory();
    // XP2 declaration 0x25b9db0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25b9dc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25b9dd0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25b9e80
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25b9ff0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerAtWarWithNeighbor">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25ba4b0
    RequirementFactory();
    // XP2 declaration 0x25ba5a0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25ba5c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ba5d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ba5e0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25ba690
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25ba800
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerAttackedContinent">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25bace0
    RequirementFactory();
    // XP2 declaration 0x25badd0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25badf0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25bae00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25bae10
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25baec0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25bb030
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerBuiltWonder">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2516e50
    RequirementFactory();
    // XP2 declaration 0x2516f40
    virtual ~RequirementFactory();
    // XP2 declaration 0x2516f60
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2516f70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2516f80
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2517030
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25171a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25bb4f0
    RequirementFactory();
    // XP2 declaration 0x25bb5e0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25bb600
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25bb610
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25bb620
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25bb6d0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25bb840
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerCityStateProtector">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2517660
    RequirementFactory();
    // XP2 declaration 0x2517750
    virtual ~RequirementFactory();
    // XP2 declaration 0x2517770
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2517780
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2517790
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2517840
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25179b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerCivilized">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2517e80
    RequirementFactory();
    // XP2 declaration 0x2517f70
    virtual ~RequirementFactory();
    // XP2 declaration 0x2517f90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2517fa0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2517fb0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2518060
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25181d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerCoastalCities">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25bbd10
    RequirementFactory();
    // XP2 declaration 0x25bbe00
    virtual ~RequirementFactory();
    // XP2 declaration 0x25bbe20
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25bbe30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25bbe40
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25bbef0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25bc060
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerCompetingMinors">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25bc590
    RequirementFactory();
    // XP2 declaration 0x25bc680
    virtual ~RequirementFactory();
    // XP2 declaration 0x25bc6a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25bc6b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25bc6c0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25bc770
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25bc8e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerConqueredXCityStates">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2518690
    RequirementFactory();
    // XP2 declaration 0x2518780
    virtual ~RequirementFactory();
    // XP2 declaration 0x25187a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25187b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25187c0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2518870
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25189e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerConqueringAllyingMinors">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25bcda0
    RequirementFactory();
    // XP2 declaration 0x25bce90
    virtual ~RequirementFactory();
    // XP2 declaration 0x25bceb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25bcec0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25bced0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25bcf80
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25bd0f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerDealEnacted">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2518ec0
    RequirementFactory();
    // XP2 declaration 0x2518fb0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2518fd0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2518fe0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2518ff0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25190a0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2519210
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerDeclaredWar">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25bd600
    RequirementFactory();
    // XP2 declaration 0x25bd6f0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25bd710
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25bd720
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25bd730
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25bd7e0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25bd950
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerDefaultDefeat">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25196d0
    RequirementFactory();
    // XP2 declaration 0x25197c0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25197e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25197f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2519800
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25198b0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2519a30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerDiploVPLead">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x262e5f0
    RequirementFactory();
    // XP2 declaration 0x262e6e0
    virtual ~RequirementFactory();
    // XP2 declaration 0x262e700
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x262e710
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x262e720
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x262e7d0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x262e940
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerDistrictThreshold">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25bde30
    RequirementFactory();
    // XP2 declaration 0x25bdf20
    virtual ~RequirementFactory();
    // XP2 declaration 0x25bdf40
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25bdf50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25bdf60
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25be010
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25be180
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerDominationVictory">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25be6c0
    RequirementFactory();
    // XP2 declaration 0x25be7b0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25be7d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25be7e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25be7f0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25be8a0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25bea10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerEnvironment">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2519f10
    RequirementFactory();
    // XP2 declaration 0x251a000
    virtual ~RequirementFactory();
    // XP2 declaration 0x251a020
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x251a030
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x251a040
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x251a0f0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x251a260
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerEraAtLeast">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x251a720
    RequirementFactory();
    // XP2 declaration 0x251a810
    virtual ~RequirementFactory();
    // XP2 declaration 0x251a830
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x251a840
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x251a850
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x251a900
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x251aa70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerExploitation">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x251af30
    RequirementFactory();
    // XP2 declaration 0x251b020
    virtual ~RequirementFactory();
    // XP2 declaration 0x251b040
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x251b050
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x251b060
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x251b110
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x251b280
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerExplorationLead">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x251b750
    RequirementFactory();
    // XP2 declaration 0x251b840
    virtual ~RequirementFactory();
    // XP2 declaration 0x251b860
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x251b870
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x251b880
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x251b930
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x251baa0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerFavorLead">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x262ee00
    RequirementFactory();
    // XP2 declaration 0x262eef0
    virtual ~RequirementFactory();
    // XP2 declaration 0x262ef10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x262ef20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x262ef30
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x262efe0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x262f150
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerFinishedResearch">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x251bf60
    RequirementFactory();
    // XP2 declaration 0x251c050
    virtual ~RequirementFactory();
    // XP2 declaration 0x251c070
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x251c080
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x251c090
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x251c140
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x251c2b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerFoundedNoReligion">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25bef40
    RequirementFactory();
    // XP2 declaration 0x25bf030
    virtual ~RequirementFactory();
    // XP2 declaration 0x25bf050
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25bf060
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25bf070
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25bf120
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25bf290
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerFoundedOurReligion">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x251cb90
    RequirementFactory();
    // XP2 declaration 0x251cc80
    virtual ~RequirementFactory();
    // XP2 declaration 0x251cca0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x251ccb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x251ccc0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x251cd70
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x251cee0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerFoundedReligionWithBelief">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x251d3a0
    RequirementFactory();
    // XP2 declaration 0x251d490
    virtual ~RequirementFactory();
    // XP2 declaration 0x251d4b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x251d4c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x251d4d0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x251d580
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x251d6f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerGotFirstPlaceInEmergency">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x262f610
    RequirementFactory();
    // XP2 declaration 0x262f700
    virtual ~RequirementFactory();
    // XP2 declaration 0x262f720
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x262f730
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x262f740
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x262f7f0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x262f960
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerGotGreatPerson">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25bf750
    RequirementFactory();
    // XP2 declaration 0x25bf840
    virtual ~RequirementFactory();
    // XP2 declaration 0x25bf860
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25bf870
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25bf880
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25bf930
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25bfaa0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerGotHighTierScoreInEmergency">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x262fdf0
    RequirementFactory();
    // XP2 declaration 0x262fee0
    virtual ~RequirementFactory();
    // XP2 declaration 0x262ff00
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x262ff10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x262ff20
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x262ffd0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2630140
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerGotLowTierScoreInEmergency">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x26305d0
    RequirementFactory();
    // XP2 declaration 0x26306c0
    virtual ~RequirementFactory();
    // XP2 declaration 0x26306e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x26306f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2630700
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x26307b0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2630920
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHandicapAtOrAbove">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x251ddb0
    RequirementFactory();
    // XP2 declaration 0x251dea0
    virtual ~RequirementFactory();
    // XP2 declaration 0x251dec0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x251ded0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x251dee0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x251df90
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x251e100
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHappinessLead">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25bff60
    RequirementFactory();
    // XP2 declaration 0x25c0050
    virtual ~RequirementFactory();
    // XP2 declaration 0x25c0070
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25c0080
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25c0090
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25c0140
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25c02b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasActiveAllianceOfAtLeastLevel">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25c0800
    RequirementFactory();
    // XP2 declaration 0x25c08f0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25c0910
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25c0920
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25c0930
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25c09e0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25c0b50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasAtLeastNumBuildings">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x251e5a0
    RequirementFactory();
    // XP2 declaration 0x251e690
    virtual ~RequirementFactory();
    // XP2 declaration 0x251e6b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x251e6c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x251e6d0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x251e780
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x251e8f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasAtLeastNumCities">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25c1070
    RequirementFactory();
    // XP2 declaration 0x25c1160
    virtual ~RequirementFactory();
    // XP2 declaration 0x25c1180
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25c1190
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25c11a0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25c1250
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25c13c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasAtLeastNumMilitaryUnits">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x251ee00
    RequirementFactory();
    // XP2 declaration 0x251eef0
    virtual ~RequirementFactory();
    // XP2 declaration 0x251ef10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x251ef20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x251ef30
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x251efe0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x251f150
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasBuilding">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25c18e0
    RequirementFactory();
    // XP2 declaration 0x25c19d0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25c19f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25c1a00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25c1a10
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25c1ac0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25c1c30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasCityOnEmergencyPlotContinent">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25c20f0
    RequirementFactory();
    // XP2 declaration 0x25c21e0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25c2200
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25c2210
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25c2220
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25c22d0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25c2440
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasCivic">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x251f620
    RequirementFactory();
    // XP2 declaration 0x251f710
    virtual ~RequirementFactory();
    // XP2 declaration 0x251f730
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x251f740
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x251f750
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x251f800
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x251f970
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasCivilizationOrLeaderTrait">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2520a30
    RequirementFactory();
    // XP2 declaration 0x2520b20
    virtual ~RequirementFactory();
    // XP2 declaration 0x2520b40
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2520b50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2520b60
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2520c10
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2520d80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasCompStompVictory">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25214c0
    RequirementFactory();
    // XP2 declaration 0x25215b0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25215d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25215e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25215f0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25216a0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2521810
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasCompletedProject">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2522690
    RequirementFactory();
    // XP2 declaration 0x2522780
    virtual ~RequirementFactory();
    // XP2 declaration 0x25227a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25227b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25227c0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2522870
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25229e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasDarkAge">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25c2900
    RequirementFactory();
    // XP2 declaration 0x25c29f0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25c2a10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25c2a20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25c2a30
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25c2ae0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25c2c50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasDesiredLuxury">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25230c0
    RequirementFactory();
    // XP2 declaration 0x25231b0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25231d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25231e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25231f0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25232a0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2523410
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasDistrict">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25c3310
    RequirementFactory();
    // XP2 declaration 0x25c3400
    virtual ~RequirementFactory();
    // XP2 declaration 0x25c3420
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25c3430
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25c3440
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25c34f0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25c3660
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25c3b20
    RequirementFactory();
    // XP2 declaration 0x25c3c10
    virtual ~RequirementFactory();
    // XP2 declaration 0x25c3c30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25c3c40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25c3c50
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25c3d00
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25c3e70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasFeature">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2523990
    RequirementFactory();
    // XP2 declaration 0x2523a80
    virtual ~RequirementFactory();
    // XP2 declaration 0x2523aa0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2523ab0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2523ac0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2523b70
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2523ce0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasGivenInfluenceTokens">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25c4330
    RequirementFactory();
    // XP2 declaration 0x25c4420
    virtual ~RequirementFactory();
    // XP2 declaration 0x25c4440
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25c4450
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25c4460
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25c4510
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25c4680
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasGoldenAge">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25c4b40
    RequirementFactory();
    // XP2 declaration 0x25c4c30
    virtual ~RequirementFactory();
    // XP2 declaration 0x25c4c50
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25c4c60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25c4c70
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25c4d20
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25c4e90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasGoldenHordeVictory">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2524200
    RequirementFactory();
    // XP2 declaration 0x25242f0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2524310
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2524320
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2524330
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25243e0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2524550
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasGreatPerson">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25c5360
    RequirementFactory();
    // XP2 declaration 0x25c5450
    virtual ~RequirementFactory();
    // XP2 declaration 0x25c5470
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25c5480
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25c5490
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25c5540
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25c56b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasHighestRankInAnyVictory">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25c5e00
    RequirementFactory();
    // XP2 declaration 0x25c5ef0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25c5f10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25c5f20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25c5f30
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25c5fe0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25c6150
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasHighestScore">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2524a10
    RequirementFactory();
    // XP2 declaration 0x2524b00
    virtual ~RequirementFactory();
    // XP2 declaration 0x2524b20
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2524b30
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2524b40
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2524bf0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2524d60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasImprovement">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2525660
    RequirementFactory();
    // XP2 declaration 0x2525750
    virtual ~RequirementFactory();
    // XP2 declaration 0x2525770
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2525780
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2525790
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2525840
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25259b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasManyAlliances">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25c6610
    RequirementFactory();
    // XP2 declaration 0x25c6700
    virtual ~RequirementFactory();
    // XP2 declaration 0x25c6720
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25c6730
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25c6740
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25c67f0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25c6960
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasMet">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2525ef0
    RequirementFactory();
    // XP2 declaration 0x2525fe0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2526000
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2526010
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2526020
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25260d0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2526240
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasMostPromotionClass">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2526700
    RequirementFactory();
    // XP2 declaration 0x25267f0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2526810
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2526820
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2526830
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25268e0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2526a50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasMostReligionFollowers">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2527380
    RequirementFactory();
    // XP2 declaration 0x2527470
    virtual ~RequirementFactory();
    // XP2 declaration 0x2527490
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25274a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25274b0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2527560
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25276d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasMostWMDCityHits">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2527bb0
    RequirementFactory();
    // XP2 declaration 0x2527ca0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2527cc0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2527cd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2527ce0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2527d90
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2527f00
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasPantheon">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25285f0
    RequirementFactory();
    // XP2 declaration 0x25286e0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2528700
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2528710
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2528720
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25287d0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2528950
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasResourceImproved">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2630db0
    RequirementFactory();
    // XP2 declaration 0x2630ea0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2630ec0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2630ed0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2630ee0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2630f90
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2631100
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasResourceOwned">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25c6e20
    RequirementFactory();
    // XP2 declaration 0x25c6f10
    virtual ~RequirementFactory();
    // XP2 declaration 0x25c6f30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25c6f40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25c6f50
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25c7000
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25c7170
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasResourceVisibility">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2528e20
    RequirementFactory();
    // XP2 declaration 0x2528f10
    virtual ~RequirementFactory();
    // XP2 declaration 0x2528f30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2528f40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2528f50
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2529000
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2529170
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasSameGovernment">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2529840
    RequirementFactory();
    // XP2 declaration 0x2529930
    virtual ~RequirementFactory();
    // XP2 declaration 0x2529950
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2529960
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2529970
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2529a20
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2529b90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasScienceVP">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x26315d0
    RequirementFactory();
    // XP2 declaration 0x26316c0
    virtual ~RequirementFactory();
    // XP2 declaration 0x26316e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x26316f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2631700
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x26317b0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2631920
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerHasTechnology">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x252a260
    RequirementFactory();
    // XP2 declaration 0x252a350
    virtual ~RequirementFactory();
    // XP2 declaration 0x252a370
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x252a380
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x252a390
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x252a440
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x252a5b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerInJointEmergency">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2631de0
    RequirementFactory();
    // XP2 declaration 0x2631ed0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2631ef0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2631f00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2631f10
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2631fc0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2632130
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIncomeLead">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x252b680
    RequirementFactory();
    // XP2 declaration 0x252b770
    virtual ~RequirementFactory();
    // XP2 declaration 0x252b790
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x252b7a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x252b7b0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x252b860
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x252b9d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIsAtPeace">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25c7630
    RequirementFactory();
    // XP2 declaration 0x25c7720
    virtual ~RequirementFactory();
    // XP2 declaration 0x25c7740
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25c7750
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25c7760
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25c7810
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25c7980
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIsAtPeaceWithAllMajors">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25c7ea0
    RequirementFactory();
    // XP2 declaration 0x25c7f90
    virtual ~RequirementFactory();
    // XP2 declaration 0x25c7fb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25c7fc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25c7fd0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25c8080
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25c81f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIsAtWar">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25c8700
    RequirementFactory();
    // XP2 declaration 0x25c87f0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25c8810
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25c8820
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25c8830
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25c88e0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25c8a50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIsAttacking">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x252be90
    RequirementFactory();
    // XP2 declaration 0x252bf80
    virtual ~RequirementFactory();
    // XP2 declaration 0x252bfa0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x252bfb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x252bfc0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x252c070
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x252c1e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIsBarbarian">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x252c670
    RequirementFactory();
    // XP2 declaration 0x252c760
    virtual ~RequirementFactory();
    // XP2 declaration 0x252c780
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x252c790
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x252c7a0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x252c850
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x252c9c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIsCloseToVictory">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x252ce50
    RequirementFactory();
    // XP2 declaration 0x252cf40
    virtual ~RequirementFactory();
    // XP2 declaration 0x252cf60
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x252cf70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x252cf80
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x252d030
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x252d1a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIsDifferentSecretSociety">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25c8f20
    RequirementFactory();
    // XP2 declaration 0x25c9010
    virtual ~RequirementFactory();
    // XP2 declaration 0x25c9030
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25c9040
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25c9050
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25c9100
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25c9270
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIsEmergencyMemberWithScore">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2632610
    RequirementFactory();
    // XP2 declaration 0x2632700
    virtual ~RequirementFactory();
    // XP2 declaration 0x2632720
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2632730
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2632740
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x26327f0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2632960
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIsEmergencyTarget">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25c9780
    RequirementFactory();
    // XP2 declaration 0x25c9870
    virtual ~RequirementFactory();
    // XP2 declaration 0x25c9890
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25c98a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25c98b0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25c9960
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25c9ad0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIsHuman">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x252d660
    RequirementFactory();
    // XP2 declaration 0x252d750
    virtual ~RequirementFactory();
    // XP2 declaration 0x252d770
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x252d780
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x252d790
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x252d840
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x252d9b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIsMajor">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x252de90
    RequirementFactory();
    // XP2 declaration 0x252df80
    virtual ~RequirementFactory();
    // XP2 declaration 0x252dfa0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x252dfb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x252dfc0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x252e070
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x252e1e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIsMinor">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x252e670
    RequirementFactory();
    // XP2 declaration 0x252e760
    virtual ~RequirementFactory();
    // XP2 declaration 0x252e780
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x252e790
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x252e7a0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x252e850
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x252e9c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIsNeighbor">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x252ee50
    RequirementFactory();
    // XP2 declaration 0x252ef40
    virtual ~RequirementFactory();
    // XP2 declaration 0x252ef60
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x252ef70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x252ef80
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x252f030
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x252f1a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIsNotWarmonger">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x252f680
    RequirementFactory();
    // XP2 declaration 0x252f770
    virtual ~RequirementFactory();
    // XP2 declaration 0x252f790
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x252f7a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x252f7b0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x252f860
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x252f9d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIsReligionFounder">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x252fea0
    RequirementFactory();
    // XP2 declaration 0x252ff90
    virtual ~RequirementFactory();
    // XP2 declaration 0x252ffb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x252ffc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x252ffd0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2530080
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25301f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIsSameReligion">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25c9f60
    RequirementFactory();
    // XP2 declaration 0x25ca050
    virtual ~RequirementFactory();
    // XP2 declaration 0x25ca070
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ca080
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ca090
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25ca140
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25ca2b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIsSameSecretSociety">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25ca770
    RequirementFactory();
    // XP2 declaration 0x25ca860
    virtual ~RequirementFactory();
    // XP2 declaration 0x25ca880
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ca890
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ca8a0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25ca950
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25caac0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIsSameSex">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25cafa0
    RequirementFactory();
    // XP2 declaration 0x25cb090
    virtual ~RequirementFactory();
    // XP2 declaration 0x25cb0b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25cb0c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25cb0d0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25cb180
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25cb2f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIsSharingInfo">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25cb780
    RequirementFactory();
    // XP2 declaration 0x25cb870
    virtual ~RequirementFactory();
    // XP2 declaration 0x25cb890
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25cb8a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25cb8b0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25cb960
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25cbad0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIsSuzerain">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25cc050
    RequirementFactory();
    // XP2 declaration 0x25cc140
    virtual ~RequirementFactory();
    // XP2 declaration 0x25cc160
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25cc170
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25cc180
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25cc230
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25cc3a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIsSuzerainBonusEnabled">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2632df0
    RequirementFactory();
    // XP2 declaration 0x2632ee0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2632f00
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2632f10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2632f20
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2632fd0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2633140
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIsSuzerainOfX">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2530680
    RequirementFactory();
    // XP2 declaration 0x2530770
    virtual ~RequirementFactory();
    // XP2 declaration 0x2530790
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25307a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25307b0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2530860
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25309d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIsSuzerainXType">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25cc8c0
    RequirementFactory();
    // XP2 declaration 0x25cc9b0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25cc9d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25cc9e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25cc9f0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25ccaa0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25ccc10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerIsTeamMember">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25310a0
    RequirementFactory();
    // XP2 declaration 0x2531190
    virtual ~RequirementFactory();
    // XP2 declaration 0x25311b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25311c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25311d0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2531280
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25313f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerLeaderTagMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2531880
    RequirementFactory();
    // XP2 declaration 0x2531970
    virtual ~RequirementFactory();
    // XP2 declaration 0x2531990
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25319a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25319b0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2531a60
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2531be0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerLeaderTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2532070
    RequirementFactory();
    // XP2 declaration 0x2532160
    virtual ~RequirementFactory();
    // XP2 declaration 0x2532180
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2532190
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25321a0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2532250
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25323d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerMajorityReligionIsOwner">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2532860
    RequirementFactory();
    // XP2 declaration 0x2532950
    virtual ~RequirementFactory();
    // XP2 declaration 0x2532970
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2532980
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2532990
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2532a40
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2532bb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerMeetsScoreThreshold">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2533070
    RequirementFactory();
    // XP2 declaration 0x2533160
    virtual ~RequirementFactory();
    // XP2 declaration 0x2533180
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2533190
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25331a0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2533250
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25333c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerMetXTurnsAgo">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2533890
    RequirementFactory();
    // XP2 declaration 0x2533980
    virtual ~RequirementFactory();
    // XP2 declaration 0x25339a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25339b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25339c0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2533a70
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2533be0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerMilitaryStrengthLead">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25340b0
    RequirementFactory();
    // XP2 declaration 0x25341a0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25341c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25341d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25341e0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2534290
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2534400
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerMountainCities">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25cd0e0
    RequirementFactory();
    // XP2 declaration 0x25cd1d0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25cd1f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25cd200
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25cd210
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25cd2c0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25cd430
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerNotCompetingMinors">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25cd960
    RequirementFactory();
    // XP2 declaration 0x25cda50
    virtual ~RequirementFactory();
    // XP2 declaration 0x25cda70
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25cda80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25cda90
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25cdb40
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25cdcb0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerNotInvolvedMinors">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25ce180
    RequirementFactory();
    // XP2 declaration 0x25ce270
    virtual ~RequirementFactory();
    // XP2 declaration 0x25ce290
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ce2a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ce2b0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25ce360
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25ce4d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerNukeLover">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25348d0
    RequirementFactory();
    // XP2 declaration 0x25349c0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25349e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25349f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2534a00
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2534ab0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2534c20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerOnNonHomeContinent">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25ce9e0
    RequirementFactory();
    // XP2 declaration 0x25ceae0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25ceb00
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ceb10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ceb20
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25cebd0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25ced40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerOwnsObject">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25350f0
    RequirementFactory();
    // XP2 declaration 0x25351e0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2535200
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2535210
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2535220
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25352d0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2535440
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerPeacefulOnContinent">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25cf260
    RequirementFactory();
    // XP2 declaration 0x25cf350
    virtual ~RequirementFactory();
    // XP2 declaration 0x25cf370
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25cf380
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25cf390
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25cf440
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25cf5b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerPillageLead">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25cfa70
    RequirementFactory();
    // XP2 declaration 0x25cfb60
    virtual ~RequirementFactory();
    // XP2 declaration 0x25cfb80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25cfb90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25cfba0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25cfc50
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25cfdc0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerPopulationLead">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25d0280
    RequirementFactory();
    // XP2 declaration 0x25d0370
    virtual ~RequirementFactory();
    // XP2 declaration 0x25d0390
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25d03a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25d03b0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25d0460
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25d05d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerReligionNotReceived">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25358d0
    RequirementFactory();
    // XP2 declaration 0x25359c0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25359e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25359f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2535a00
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2535ab0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2535c20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerReligionReceived">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25360e0
    RequirementFactory();
    // XP2 declaration 0x25361d0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25361f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2536200
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2536210
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25362c0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2536430
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerSharesHomeContinent">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25d0aa0
    RequirementFactory();
    // XP2 declaration 0x25d0b90
    virtual ~RequirementFactory();
    // XP2 declaration 0x25d0bb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25d0bc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25d0bd0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25d0c80
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25d0df0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerStandingArmyLead">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25368f0
    RequirementFactory();
    // XP2 declaration 0x25369e0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2536a00
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2536a10
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2536a20
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2536ad0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2536c40
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerTourismLead">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25d1310
    RequirementFactory();
    // XP2 declaration 0x25d1400
    virtual ~RequirementFactory();
    // XP2 declaration 0x25d1420
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25d1430
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25d1440
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25d14f0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25d1660
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerTurnStarted">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2537360
    RequirementFactory();
    // XP2 declaration 0x2537450
    virtual ~RequirementFactory();
    // XP2 declaration 0x2537470
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2537480
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2537490
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2537540
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25376b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2537b70
    RequirementFactory();
    // XP2 declaration 0x2537c60
    virtual ~RequirementFactory();
    // XP2 declaration 0x2537c80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2537c90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2537ca0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2537d50
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2537ec0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerWallThreshold">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25d1b20
    RequirementFactory();
    // XP2 declaration 0x25d1c10
    virtual ~RequirementFactory();
    // XP2 declaration 0x25d1c30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25d1c40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25d1c50
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25d1d00
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25d1e70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerWithShieldOrOnIt">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2538370
    RequirementFactory();
    // XP2 declaration 0x2538460
    virtual ~RequirementFactory();
    // XP2 declaration 0x2538480
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2538490
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25384a0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2538550
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25386c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlayerYieldLead">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2538b90
    RequirementFactory();
    // XP2 declaration 0x2538c80
    virtual ~RequirementFactory();
    // XP2 declaration 0x2538ca0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2538cb0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2538cc0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2538d70
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2538ee0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotAdjacentBuildingTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25393b0
    RequirementFactory();
    // XP2 declaration 0x25394a0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25394c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25394d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25394e0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2539590
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2539710
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotAdjacentDistrictTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25d23d0
    RequirementFactory();
    // XP2 declaration 0x25d24c0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25d24e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25d24f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25d2500
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25d25b0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25d2720
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotAdjacentFeatureTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2539ca0
    RequirementFactory();
    // XP2 declaration 0x2539d90
    virtual ~RequirementFactory();
    // XP2 declaration 0x2539db0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2539dc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2539dd0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2539e80
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2539ff0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotAdjacentFriendlyTerritory">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25d2c00
    RequirementFactory();
    // XP2 declaration 0x25d2cf0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25d2d10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25d2d20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25d2d30
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25d2de0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25d2f50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x253a4d0
    RequirementFactory();
    // XP2 declaration 0x253a5c0
    virtual ~RequirementFactory();
    // XP2 declaration 0x253a5e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x253a5f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x253a600
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x253a6b0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x253a830
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x253b330
    RequirementFactory();
    // XP2 declaration 0x253b420
    virtual ~RequirementFactory();
    // XP2 declaration 0x253b440
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x253b450
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x253b460
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x253b510
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x253b690
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotAdjacentImprovementTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x253bb50
    RequirementFactory();
    // XP2 declaration 0x253bc40
    virtual ~RequirementFactory();
    // XP2 declaration 0x253bc60
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x253bc70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x253bc80
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x253bd30
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x253bea0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x253c3e0
    RequirementFactory();
    // XP2 declaration 0x253c4d0
    virtual ~RequirementFactory();
    // XP2 declaration 0x253c4f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x253c500
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x253c510
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x253c5c0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x253c730
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotAdjacentTerrainTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25d3420
    RequirementFactory();
    // XP2 declaration 0x25d3510
    virtual ~RequirementFactory();
    // XP2 declaration 0x25d3530
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25d3540
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25d3550
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25d3600
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25d3770
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotAdjacentToCoast">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x253ce20
    RequirementFactory();
    // XP2 declaration 0x253cf10
    virtual ~RequirementFactory();
    // XP2 declaration 0x253cf30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x253cf40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x253cf50
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x253d000
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x253d170
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotAdjacentToLake">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x253d610
    RequirementFactory();
    // XP2 declaration 0x253d700
    virtual ~RequirementFactory();
    // XP2 declaration 0x253d720
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x253d730
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x253d740
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x253d7f0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x253d960
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotAdjacentToMountain">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x253de00
    RequirementFactory();
    // XP2 declaration 0x253def0
    virtual ~RequirementFactory();
    // XP2 declaration 0x253df10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x253df20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x253df30
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x253dfe0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x253e150
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotAdjacentToNaturalWonder">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x253e5f0
    RequirementFactory();
    // XP2 declaration 0x253e6e0
    virtual ~RequirementFactory();
    // XP2 declaration 0x253e700
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x253e710
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x253e720
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x253e7d0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x253e940
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotAdjacentToOwner">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x253ede0
    RequirementFactory();
    // XP2 declaration 0x253eed0
    virtual ~RequirementFactory();
    // XP2 declaration 0x253eef0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x253ef00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x253ef10
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x253efc0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x253f130
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotAdjacentToOwnerAtWar">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25d3c50
    RequirementFactory();
    // XP2 declaration 0x25d3d40
    virtual ~RequirementFactory();
    // XP2 declaration 0x25d3d60
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25d3d70
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25d3d80
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25d3e30
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25d3fa0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotAdjacentToRiver">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x253f600
    RequirementFactory();
    // XP2 declaration 0x253f6f0
    virtual ~RequirementFactory();
    // XP2 declaration 0x253f710
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x253f720
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x253f730
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x253f7e0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x253f950
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotAdjacentToWonder">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x253fde0
    RequirementFactory();
    // XP2 declaration 0x253fed0
    virtual ~RequirementFactory();
    // XP2 declaration 0x253fef0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x253ff00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x253ff10
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x253ffc0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2540130
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotAdjacentUnitTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2540650
    RequirementFactory();
    // XP2 declaration 0x2540740
    virtual ~RequirementFactory();
    // XP2 declaration 0x2540760
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2540770
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2540780
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2540830
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25409a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotAnyAdjacentResource">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25d44b0
    RequirementFactory();
    // XP2 declaration 0x25d45a0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25d45c0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25d45d0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25d45e0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25d4690
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25d4800
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotDistrictIsDefended">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2540e60
    RequirementFactory();
    // XP2 declaration 0x2540f50
    virtual ~RequirementFactory();
    // XP2 declaration 0x2540f70
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2540f80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2540f90
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2541040
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25411b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotDistrictIsFunctioning">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25d4f30
    RequirementFactory();
    // XP2 declaration 0x25d5020
    virtual ~RequirementFactory();
    // XP2 declaration 0x25d5040
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25d5050
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25d5060
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25d5110
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25d5290
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotDistrictTagMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25d57c0
    RequirementFactory();
    // XP2 declaration 0x25d58b0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25d58d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25d58e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25d58f0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25d59a0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25d5b20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotDistrictTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25d6070
    RequirementFactory();
    // XP2 declaration 0x25d6160
    virtual ~RequirementFactory();
    // XP2 declaration 0x25d6180
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25d6190
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25d61a0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25d6250
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25d63d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotFeatureTagMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2541640
    RequirementFactory();
    // XP2 declaration 0x2541730
    virtual ~RequirementFactory();
    // XP2 declaration 0x2541750
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2541760
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2541770
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2541820
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2541990
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotFeatureTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2541ea0
    RequirementFactory();
    // XP2 declaration 0x2541f90
    virtual ~RequirementFactory();
    // XP2 declaration 0x2541fb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2541fc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2541fd0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2542080
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2542200
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotHasAnyDistrict">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25d6900
    RequirementFactory();
    // XP2 declaration 0x25d69f0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25d6a10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25d6a20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25d6a30
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25d6ae0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25d6c60
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotHasAnyFeature">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25d7190
    RequirementFactory();
    // XP2 declaration 0x25d7280
    virtual ~RequirementFactory();
    // XP2 declaration 0x25d72a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25d72b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25d72c0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25d7370
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25d74e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotHasAnyImprovement">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25426e0
    RequirementFactory();
    // XP2 declaration 0x25427d0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25427f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2542800
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2542810
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25428c0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2542a30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotHasAnyResource">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25d79d0
    RequirementFactory();
    // XP2 declaration 0x25d7ac0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25d7ae0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25d7af0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25d7b00
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25d7bb0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25d7d20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotHasFallout">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2542f60
    RequirementFactory();
    // XP2 declaration 0x2543050
    virtual ~RequirementFactory();
    // XP2 declaration 0x2543070
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2543080
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2543090
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2543140
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25432b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotImprovedResourceClassTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2642420
    RequirementFactory();
    // XP2 declaration 0x2642510
    virtual ~RequirementFactory();
    // XP2 declaration 0x2642530
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2642540
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2642550
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2642600
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2642770
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotImprovementTagMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25439a0
    RequirementFactory();
    // XP2 declaration 0x2543a90
    virtual ~RequirementFactory();
    // XP2 declaration 0x2543ab0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2543ac0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2543ad0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2543b80
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2543cf0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotImprovementTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2544200
    RequirementFactory();
    // XP2 declaration 0x25442f0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2544310
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2544320
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2544330
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25443e0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2544550
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotIsAppealBetween">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2544aa0
    RequirementFactory();
    // XP2 declaration 0x2544b90
    virtual ~RequirementFactory();
    // XP2 declaration 0x2544bb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2544bc0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2544bd0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2544c80
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2544df0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotIsCoast">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25454d0
    RequirementFactory();
    // XP2 declaration 0x25455c0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25455e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25455f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2545600
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25456b0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2545820
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotIsCoastalLand">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2545cb0
    RequirementFactory();
    // XP2 declaration 0x2545da0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2545dc0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2545dd0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2545de0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2545e90
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2546000
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotIsFreshWater">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2546490
    RequirementFactory();
    // XP2 declaration 0x2546580
    virtual ~RequirementFactory();
    // XP2 declaration 0x25465a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25465b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25465c0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2546670
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25467e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotIsHills">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2546c70
    RequirementFactory();
    // XP2 declaration 0x2546d60
    virtual ~RequirementFactory();
    // XP2 declaration 0x2546d80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2546d90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2546da0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2546e50
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2546fc0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotIsImpassable">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25d8240
    RequirementFactory();
    // XP2 declaration 0x25d8330
    virtual ~RequirementFactory();
    // XP2 declaration 0x25d8350
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25d8360
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25d8370
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25d8420
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25d8590
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotIsLake">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2547450
    RequirementFactory();
    // XP2 declaration 0x2547540
    virtual ~RequirementFactory();
    // XP2 declaration 0x2547560
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2547570
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2547580
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2547630
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25477a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotIsMountain">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25d8a20
    RequirementFactory();
    // XP2 declaration 0x25d8b10
    virtual ~RequirementFactory();
    // XP2 declaration 0x25d8b30
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25d8b40
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25d8b50
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25d8c00
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25d8d70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotIsOwnerCapitalContinent">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2547c30
    RequirementFactory();
    // XP2 declaration 0x2547d20
    virtual ~RequirementFactory();
    // XP2 declaration 0x2547d40
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2547d50
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2547d60
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2547e10
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2547f80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotNearCapital">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2548410
    RequirementFactory();
    // XP2 declaration 0x2548500
    virtual ~RequirementFactory();
    // XP2 declaration 0x2548520
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2548530
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2548540
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25485f0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2548770
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotNearbyFriendlyUnitTagMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25d9200
    RequirementFactory();
    // XP2 declaration 0x25d92f0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25d9310
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25d9320
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25d9330
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25d93e0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25d9550
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotPropertyMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2548c40
    RequirementFactory();
    // XP2 declaration 0x2548d30
    virtual ~RequirementFactory();
    // XP2 declaration 0x2548d50
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2548d60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2548d70
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2548e20
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2548f90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotResourceClassTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2549680
    RequirementFactory();
    // XP2 declaration 0x2549770
    virtual ~RequirementFactory();
    // XP2 declaration 0x2549790
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25497a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25497b0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2549860
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25499d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotResourceTagMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2549ed0
    RequirementFactory();
    // XP2 declaration 0x2549fc0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2549fe0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2549ff0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x254a000
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x254a0b0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x254a220
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotResourceTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x254a6d0
    RequirementFactory();
    // XP2 declaration 0x254a7c0
    virtual ~RequirementFactory();
    // XP2 declaration 0x254a7e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x254a7f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x254a800
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x254a8b0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x254aa20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotResourceVisible">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x254af10
    RequirementFactory();
    // XP2 declaration 0x254b000
    virtual ~RequirementFactory();
    // XP2 declaration 0x254b020
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x254b030
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x254b040
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x254b0f0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x254b260
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotTerrainClassMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x254b720
    RequirementFactory();
    // XP2 declaration 0x254b810
    virtual ~RequirementFactory();
    // XP2 declaration 0x254b830
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x254b840
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x254b850
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x254b900
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x254ba80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotTerrainTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x254bf40
    RequirementFactory();
    // XP2 declaration 0x254c030
    virtual ~RequirementFactory();
    // XP2 declaration 0x254c050
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x254c060
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x254c070
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x254c120
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x254c290
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotUnitCityHasAnyDistrict">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25d9a40
    RequirementFactory();
    // XP2 declaration 0x25d9b30
    virtual ~RequirementFactory();
    // XP2 declaration 0x25d9b50
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25d9b60
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25d9b70
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25d9c20
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25d9da0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotUnitCityHasDistrictSameOwner">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25da2f0
    RequirementFactory();
    // XP2 declaration 0x25da3e0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25da400
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25da410
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25da420
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25da4d0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25da650
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotUnitEmbarked">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25dab80
    RequirementFactory();
    // XP2 declaration 0x25dac70
    virtual ~RequirementFactory();
    // XP2 declaration 0x25dac90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25daca0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25dacb0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25dad60
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25daed0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotUnitFlanked">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x254c730
    RequirementFactory();
    // XP2 declaration 0x254c820
    virtual ~RequirementFactory();
    // XP2 declaration 0x254c840
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x254c850
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x254c860
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x254c910
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x254ca80
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotUnitTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x254cf40
    RequirementFactory();
    // XP2 declaration 0x254d030
    virtual ~RequirementFactory();
    // XP2 declaration 0x254d050
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x254d060
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x254d070
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x254d120
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x254d290
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::PlotWonderEra">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x254d760
    RequirementFactory();
    // XP2 declaration 0x254d850
    virtual ~RequirementFactory();
    // XP2 declaration 0x254d870
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x254d880
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x254d890
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x254d940
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x254dab0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::RandomValueLessThan">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x254dfe0
    RequirementFactory();
    // XP2 declaration 0x254e0d0
    virtual ~RequirementFactory();
    // XP2 declaration 0x254e0f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x254e100
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x254e110
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x254e1c0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x254e330
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::RequirementSetIsMet">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x254e7e0
    RequirementFactory();
    // XP2 declaration 0x254e8d0
    virtual ~RequirementFactory();
    // XP2 declaration 0x254e8f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x254e900
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x254e910
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x254e9c0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x254eb30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::ResidentEmbassy">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x254f010
    RequirementFactory();
    // XP2 declaration 0x254f100
    virtual ~RequirementFactory();
    // XP2 declaration 0x254f120
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x254f130
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x254f140
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x254f1f0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x254f360
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::SpecificLeaderEliminated">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x254f840
    RequirementFactory();
    // XP2 declaration 0x254f930
    virtual ~RequirementFactory();
    // XP2 declaration 0x254f950
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x254f960
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x254f970
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x254fa20
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x254fb90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::TeamConqueredXCityStates">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2550050
    RequirementFactory();
    // XP2 declaration 0x2550140
    virtual ~RequirementFactory();
    // XP2 declaration 0x2550160
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2550170
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2550180
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2550230
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25503a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::TeamDiplomaticVictory">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2633810
    RequirementFactory();
    // XP2 declaration 0x2633900
    virtual ~RequirementFactory();
    // XP2 declaration 0x2633920
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2633930
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2633940
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x26339f0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2633b70
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::TeamDominationVictory">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25db390
    RequirementFactory();
    // XP2 declaration 0x25db480
    virtual ~RequirementFactory();
    // XP2 declaration 0x25db4a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25db4b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25db4c0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25db570
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25db6e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::TeamHasAncientRivalsVictory">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25508d0
    RequirementFactory();
    // XP2 declaration 0x25509c0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25509e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25509f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2550a00
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2550ab0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2550c20
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::TeamHasHighestScore">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2551290
    RequirementFactory();
    // XP2 declaration 0x2551380
    virtual ~RequirementFactory();
    // XP2 declaration 0x25513a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25513b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25513c0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2551470
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25515e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::TeamHasMostPromotionClass">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2552040
    RequirementFactory();
    // XP2 declaration 0x2552130
    virtual ~RequirementFactory();
    // XP2 declaration 0x2552150
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2552160
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2552170
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2552220
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2552390
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::TeamHasMostReligionFollowers">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2552d60
    RequirementFactory();
    // XP2 declaration 0x2552e50
    virtual ~RequirementFactory();
    // XP2 declaration 0x2552e70
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2552e80
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2552e90
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2552f40
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25530b0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::TeamHasMostTerritory">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2553590
    RequirementFactory();
    // XP2 declaration 0x2553680
    virtual ~RequirementFactory();
    // XP2 declaration 0x25536a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25536b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25536c0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2553770
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25538e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::TeamHasMostWMDCityHits">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2553da0
    RequirementFactory();
    // XP2 declaration 0x2553e90
    virtual ~RequirementFactory();
    // XP2 declaration 0x2553eb0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2553ec0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2553ed0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2553f80
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25540f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::TouristsExceedStaycationers">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25545d0
    RequirementFactory();
    // XP2 declaration 0x25546c0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25546e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25546f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2554700
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25547b0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2554920
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::TradeRouteBetweenAllianceMembers">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25dbc00
    RequirementFactory();
    // XP2 declaration 0x25dbcf0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25dbd10
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25dbd20
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25dbd30
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25dbde0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25dbf50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25dc3e0
    RequirementFactory();
    // XP2 declaration 0x25dc4d0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25dc4f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25dc500
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25dc510
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25dc5c0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25dc730
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::TradeRouteBetweenEmergencyMembers">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25dcbc0
    RequirementFactory();
    // XP2 declaration 0x25dccb0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25dccd0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25dcce0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25dccf0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25dcda0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25dcf10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::TradeRouteDestinationIsCityState">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25dd3a0
    RequirementFactory();
    // XP2 declaration 0x25dd490
    virtual ~RequirementFactory();
    // XP2 declaration 0x25dd4b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25dd4c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25dd4d0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25dd580
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25dd6f0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitAdjacentToOwnerTerritory">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2554de0
    RequirementFactory();
    // XP2 declaration 0x2554ed0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2554ef0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2554f00
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2554f10
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2554fc0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2555130
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitDamageMinimum">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25555f0
    RequirementFactory();
    // XP2 declaration 0x25556e0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2555700
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2555710
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2555720
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25557d0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2555940
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitDeathKilledBySpecificUnitType">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2555dd0
    RequirementFactory();
    // XP2 declaration 0x2555ec0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2555ee0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2555ef0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2555f00
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2555fb0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2556120
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitDeathKilledByUnit">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25565d0
    RequirementFactory();
    // XP2 declaration 0x25566c0
    virtual ~RequirementFactory();
    // XP2 declaration 0x25566e0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25566f0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2556700
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25567b0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2556920
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitDeathSpecificUnitType">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2556db0
    RequirementFactory();
    // XP2 declaration 0x2556ea0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2556ec0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2556ed0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2556ee0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2556f90
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2557100
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitDeathXTurnsAgo">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2557590
    RequirementFactory();
    // XP2 declaration 0x2557680
    virtual ~RequirementFactory();
    // XP2 declaration 0x25576a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25576b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25576c0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2557770
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25578e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitDomainMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2557db0
    RequirementFactory();
    // XP2 declaration 0x2557ea0
    virtual ~RequirementFactory();
    // XP2 declaration 0x2557ec0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2557ed0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2557ee0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2557f90
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2558100
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitEmbarked">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25ddb80
    RequirementFactory();
    // XP2 declaration 0x25ddc70
    virtual ~RequirementFactory();
    // XP2 declaration 0x25ddc90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25ddca0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25ddcb0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25ddd60
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25dded0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitEraTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2558590
    RequirementFactory();
    // XP2 declaration 0x2558680
    virtual ~RequirementFactory();
    // XP2 declaration 0x25586a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25586b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25586c0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2558770
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25588e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitFormationClassMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2558d70
    RequirementFactory();
    // XP2 declaration 0x2558e60
    virtual ~RequirementFactory();
    // XP2 declaration 0x2558e80
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2558e90
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2558ea0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2558f50
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25590c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitHasAbility">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2559550
    RequirementFactory();
    // XP2 declaration 0x2559640
    virtual ~RequirementFactory();
    // XP2 declaration 0x2559660
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2559670
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2559680
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2559730
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25598a0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitHasPromotion">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2559f80
    RequirementFactory();
    // XP2 declaration 0x255a070
    virtual ~RequirementFactory();
    // XP2 declaration 0x255a090
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x255a0a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x255a0b0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x255a160
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x255a2d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitInEmergencyTargetTerritory">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x25de390
    RequirementFactory();
    // XP2 declaration 0x25de480
    virtual ~RequirementFactory();
    // XP2 declaration 0x25de4a0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x25de4b0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x25de4c0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x25de570
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x25de6e0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitInEnemyTerritory">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x255a760
    RequirementFactory();
    // XP2 declaration 0x255a850
    virtual ~RequirementFactory();
    // XP2 declaration 0x255a870
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x255a880
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x255a890
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x255a940
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x255aab0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitInFormation">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x255af70
    RequirementFactory();
    // XP2 declaration 0x255b060
    virtual ~RequirementFactory();
    // XP2 declaration 0x255b080
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x255b090
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x255b0a0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x255b150
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x255b2c0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitInOwnerTerritory">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x255b780
    RequirementFactory();
    // XP2 declaration 0x255b870
    virtual ~RequirementFactory();
    // XP2 declaration 0x255b890
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x255b8a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x255b8b0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x255b960
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x255bad0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitIsBarbarian">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x255bfc0
    RequirementFactory();
    // XP2 declaration 0x255c0b0
    virtual ~RequirementFactory();
    // XP2 declaration 0x255c0d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x255c0e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x255c0f0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x255c1a0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x255c310
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitIsCombat">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x255c7a0
    RequirementFactory();
    // XP2 declaration 0x255c890
    virtual ~RequirementFactory();
    // XP2 declaration 0x255c8b0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x255c8c0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x255c8d0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x255c980
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x255caf0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitIsLevied">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2634030
    RequirementFactory();
    // XP2 declaration 0x2634120
    virtual ~RequirementFactory();
    // XP2 declaration 0x2634140
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2634150
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2634160
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2634210
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2634380
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitNearReligiousCity">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x255cf80
    RequirementFactory();
    // XP2 declaration 0x255d070
    virtual ~RequirementFactory();
    // XP2 declaration 0x255d090
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x255d0a0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x255d0b0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x255d160
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x255d2d0
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitOnCoast">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x255d7e0
    RequirementFactory();
    // XP2 declaration 0x255d8d0
    virtual ~RequirementFactory();
    // XP2 declaration 0x255d8f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x255d900
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x255d910
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x255d9c0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x255db30
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitOnHomeContinent">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x255dff0
    RequirementFactory();
    // XP2 declaration 0x255e0e0
    virtual ~RequirementFactory();
    // XP2 declaration 0x255e100
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x255e110
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x255e120
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x255e1d0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x255e340
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitPlotHasNationalPark">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x2634840
    RequirementFactory();
    // XP2 declaration 0x2634930
    virtual ~RequirementFactory();
    // XP2 declaration 0x2634950
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2634960
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x2634970
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2634a20
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x2634b90
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitPromotionClassMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x255e800
    RequirementFactory();
    // XP2 declaration 0x255e8f0
    virtual ~RequirementFactory();
    // XP2 declaration 0x255e910
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x255e920
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x255e930
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x255e9e0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x255eb50
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitTagMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x255efe0
    RequirementFactory();
    // XP2 declaration 0x255f0d0
    virtual ~RequirementFactory();
    // XP2 declaration 0x255f0f0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x255f100
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x255f110
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x255f1c0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x255f330
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

template<> class RequirementFactory<xp2::Type<"GameEffects::Requirements::UnitTypeMatches">> : public GameEffects::IRequirementFactory {
public:
    // XP2 declaration 0x255f7c0
    RequirementFactory();
    // XP2 declaration 0x255f8b0
    virtual ~RequirementFactory();
    // XP2 declaration 0x255f8d0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x255f8e0
    virtual void GetTypeInfo(GameEffects::TypeInfo & info) const;
    // XP2 declaration 0x255f8f0
    virtual GameEffects::RequirementReference Create(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x255f9a0
    virtual bool ExtendArguments(GameEffects::RequirementDefinitionReference & definition) const;
    // XP2 declaration 0x255fb10
    virtual GameEffects::ValidateDefinitionResult ValidateDefinition(const GameEffects::RequirementDefinitionReference & definition) const;
};

} // namespace xp2::GameEffects::Factories
