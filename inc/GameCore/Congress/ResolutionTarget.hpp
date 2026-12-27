#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameCore/GovernmentTypes.hpp"
#include "GameCore/GovernorTypes.hpp"
#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameCore/GreatWorkObjectTypes.hpp"
#include "GameCore/MinorCivBonusTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PolicyTypes.hpp"
#include "GameCore/ProjectTypes.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/UnitOperationTypes.hpp"
#include "GameCore/UnitPromotionClassTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/StaticArray.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Congress { class ResolutionTarget; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Congress::ResolutionTarget &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Congress::ResolutionTarget &);
}

namespace GameCore::Congress {

class ResolutionTarget {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Congress::ResolutionTarget &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Congress::ResolutionTarget &);
public:
    virtual const char * GetResolutionTypeString() const = 0;
    virtual ::String::Basic GetTargetTypeString() const = 0;
    virtual ::String::Basic GetTargetStringForUI() const = 0;
    virtual void FindResolutionOptions() = 0;
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > &) const = 0;
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > &) const = 0;
    // XP2 declaration 0x2c61480
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::PlayerTypes & target);
    // XP2 declaration 0x2c610a0
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::ReligionTypes & target);
    // XP2 declaration 0x2c610d0
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::ResourceTypes & target);
    // XP2 declaration 0x2c61100
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::UnitPromotionClassTypes & target);
    // XP2 declaration 0x2c61130
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::DistrictTypes & target);
    // XP2 declaration 0x2c61160
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::PolicyTypes & target);
    // XP2 declaration 0x2c61190
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::GovernmentTypes & target);
    // XP2 declaration 0x2c611c0
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::ProjectTypes & target);
    // XP2 declaration 0x2c611f0
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::GreatWorkObjectTypes & target);
    // XP2 declaration 0x2c61220
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::GreatPersonClassTypes & target);
    // XP2 declaration 0x2c61250
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::MinorCivBonusTypes & target);
    // XP2 declaration 0x2c61280
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::GovernorTypes & target);
    // XP2 declaration 0x2c612b0
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::YieldTypes & target);
    // XP2 declaration 0x2c612e0
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::BuildingTypes & target);
    // XP2 declaration 0x2c61310
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::FeatureTypes & target);
    // XP2 declaration 0x2c61340
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::UnitOperationTypes & target);
    virtual void SetFinalTarget(uint) = 0;
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes) = 0;
    // XP2 declaration 0x2c614b0
    virtual const ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::PlayerTypes a);
    // XP2 declaration 0x2c61380
    virtual const ::Types::Vector<GameCore::ReligionTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::ReligionTypes a);
    // XP2 declaration 0x2c61390
    virtual const ::Types::Vector<GameCore::ResourceTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::ResourceTypes a);
    // XP2 declaration 0x2c613a0
    virtual const ::Types::Vector<GameCore::UnitPromotionClassTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::UnitPromotionClassTypes a);
    // XP2 declaration 0x2c613b0
    virtual const ::Types::Vector<GameCore::DistrictTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::DistrictTypes a);
    // XP2 declaration 0x2c613c0
    virtual const ::Types::Vector<GameCore::PolicyTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::PolicyTypes a);
    // XP2 declaration 0x2c613d0
    virtual const ::Types::Vector<GameCore::GovernmentTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::GovernmentTypes a);
    // XP2 declaration 0x2c613e0
    virtual const ::Types::Vector<GameCore::ProjectTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::ProjectTypes a);
    // XP2 declaration 0x2c613f0
    virtual const ::Types::Vector<GameCore::GreatWorkObjectTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::GreatWorkObjectTypes a);
    // XP2 declaration 0x2c61400
    virtual const ::Types::Vector<GameCore::GreatPersonClassTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::GreatPersonClassTypes a);
    // XP2 declaration 0x2c61410
    virtual const ::Types::Vector<GameCore::MinorCivBonusTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::MinorCivBonusTypes a);
    // XP2 declaration 0x2c61420
    virtual const ::Types::Vector<GameCore::GovernorTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::GovernorTypes a);
    // XP2 declaration 0x2c61430
    virtual const ::Types::Vector<GameCore::YieldTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::YieldTypes a);
    // XP2 declaration 0x2c61440
    virtual const ::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::BuildingTypes a);
    // XP2 declaration 0x2c61450
    virtual const ::Types::Vector<GameCore::FeatureTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::FeatureTypes a);
    // XP2 declaration 0x2c61460
    virtual const ::Types::Vector<GameCore::UnitOperationTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::UnitOperationTypes a);
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > &) = 0;
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > &) = 0;
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> &) const = 0;
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> &) const = 0;
    virtual uint GetFinalTargetIndex() const = 0;
protected:
    virtual ::Serialization::OStream & Write(::Serialization::OStream &) const = 0;
    virtual ::Serialization::IStream & Read(::Serialization::IStream &) = 0;
public:
    // XP2 declaration 0x2c61e70
    // XP2 declaration 0x2c61e80
    // XP2 declaration 0x2c61e90
    // XP2 declaration 0x2c61ea0
    // XP2 declaration 0x2c61eb0
    // XP2 declaration 0x2c61ec0
    // XP2 declaration 0x2c61ed0
    // XP2 declaration 0x2c61ee0
    // XP2 declaration 0x2c61ef0
    // XP2 declaration 0x2c61f00
    // XP2 declaration 0x2c61f10
    // XP2 declaration 0x2c61f20
    // XP2 declaration 0x2c61f30
    // XP2 declaration 0x2c61f40
    // XP2 declaration 0x2c61f50
    // XP2 declaration 0x2c626e0
    template<class MethodT0>
    void SubmitTarget(GameCore::PlayerTypes player, const MethodT0 & target);
    // XP2 declaration 0x2c61f60
    // XP2 declaration 0x2c61fe0
    // XP2 declaration 0x2c62060
    // XP2 declaration 0x2c620e0
    // XP2 declaration 0x2c62160
    // XP2 declaration 0x2c621e0
    // XP2 declaration 0x2c62260
    // XP2 declaration 0x2c622e0
    // XP2 declaration 0x2c62360
    // XP2 declaration 0x2c623e0
    // XP2 declaration 0x2c62460
    // XP2 declaration 0x2c624e0
    // XP2 declaration 0x2c62560
    // XP2 declaration 0x2c625e0
    // XP2 declaration 0x2c62660
    // XP2 declaration 0x2c626f0
    template<class MethodT0>
    const ::Types::Vector<MethodT0, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, MethodT0 unused);
};

} // namespace GameCore::Congress
