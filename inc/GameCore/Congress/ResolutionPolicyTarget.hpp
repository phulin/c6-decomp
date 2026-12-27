#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Congress/ResolutionTarget.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PolicyTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/StaticArray.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Congress {

class ResolutionPolicyTarget : public GameCore::Congress::ResolutionTarget {
    GameCore::PolicyTypes m_policy;
    ::Types::StaticArray<GameCore::PolicyTypes, 64> m_chosenTargets;
    ::Types::StaticArray<::Types::Vector<GameCore::PolicyTypes, ::Types::LinearAlloc::Default<1, 0> >, 64> m_possibleTargets;
public:
    // XP2 declaration 0x2c5a6a0
    virtual const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c5a6b0
    virtual ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x2c5a700
    virtual ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5a750
    virtual void FindResolutionOptions();
    // XP2 declaration 0x2c5a860
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c5a920
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c615a0
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::PolicyTypes & target);
    // XP2 declaration 0x2c615c0
    virtual const ::Types::Vector<GameCore::PolicyTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::PolicyTypes a);
    // XP2 declaration 0x2c5a9e0
    virtual void SetFinalTarget(uint eCollectionIndex);
    // XP2 declaration 0x2c5a9f0
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c5aa30
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes player, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5aad0
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes player, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5ab90
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c5ac40
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> & hashes) const;
    // XP2 declaration 0x2c615d0
    virtual uint GetFinalTargetIndex() const;
protected:
    // XP2 declaration 0x2c5acb0
    virtual ::Serialization::OStream & Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5ad10
    virtual ::Serialization::IStream & Read(::Serialization::IStream & loadFrom);
};

} // namespace GameCore::Congress

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c615c0
inline const ::Types::Vector<PolicyTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionPolicyTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, PolicyTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress
