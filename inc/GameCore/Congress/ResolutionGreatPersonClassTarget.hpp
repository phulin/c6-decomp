#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Congress/ResolutionTarget.hpp"
#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/StaticArray.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Congress {

class ResolutionGreatPersonClassTarget : public GameCore::Congress::ResolutionTarget {
    GameCore::GreatPersonClassTypes m_greatPersonClass;
    ::Types::StaticArray<GameCore::GreatPersonClassTypes, 64> m_chosenTargets;
    ::Types::StaticArray<::Types::Vector<GameCore::GreatPersonClassTypes, ::Types::LinearAlloc::Default<1, 0> >, 64> m_possibleTargets;
public:
    // XP2 declaration 0x2c5c260
    virtual const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c5c270
    virtual ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x2c5c2c0
    virtual ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5c310
    virtual void FindResolutionOptions();
    // XP2 declaration 0x2c5c420
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c5c4e0
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c616a0
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::GreatPersonClassTypes & target);
    // XP2 declaration 0x2c616c0
    virtual const ::Types::Vector<GameCore::GreatPersonClassTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::GreatPersonClassTypes a);
    // XP2 declaration 0x2c5c5a0
    virtual void SetFinalTarget(uint eCollectionIndex);
    // XP2 declaration 0x2c5c5b0
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c5c5f0
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes player, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5c690
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes player, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5c750
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c5c800
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> & hashes) const;
    // XP2 declaration 0x2c616d0
    virtual uint GetFinalTargetIndex() const;
protected:
    // XP2 declaration 0x2c5c870
    virtual ::Serialization::OStream & Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5c8d0
    virtual ::Serialization::IStream & Read(::Serialization::IStream & loadFrom);
};

} // namespace GameCore::Congress

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c616c0
inline const ::Types::Vector<GreatPersonClassTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionGreatPersonClassTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GreatPersonClassTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress
