#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Congress/ResolutionTarget.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/StaticArray.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Congress {

class ResolutionFeatureTarget : public GameCore::Congress::ResolutionTarget {
    GameCore::FeatureTypes m_Feature;
    ::Types::StaticArray<GameCore::FeatureTypes, 64> m_chosenTargets;
    ::Types::StaticArray<::Types::Vector<GameCore::FeatureTypes, ::Types::LinearAlloc::Default<1, 0> >, 64> m_possibleTargets;
public:
    // XP2 declaration 0x2c5e510
    virtual const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c5e520
    virtual ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x2c5e570
    virtual ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5e5c0
    virtual void FindResolutionOptions();
    // XP2 declaration 0x2c5e6d0
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c5e790
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c617e0
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::FeatureTypes & target);
    // XP2 declaration 0x2c61800
    virtual const ::Types::Vector<GameCore::FeatureTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::FeatureTypes a);
    // XP2 declaration 0x2c5e850
    virtual void SetFinalTarget(uint eCollectionIndex);
    // XP2 declaration 0x2c5e860
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c5e8a0
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes player, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5e940
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes player, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5ea00
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c5eab0
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> & hashes) const;
    // XP2 declaration 0x2c61810
    virtual uint GetFinalTargetIndex() const;
protected:
    // XP2 declaration 0x2c5eb20
    virtual ::Serialization::OStream & Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5eb80
    virtual ::Serialization::IStream & Read(::Serialization::IStream & loadFrom);
};

} // namespace GameCore::Congress

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c61800
inline const ::Types::Vector<FeatureTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionFeatureTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, FeatureTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress
