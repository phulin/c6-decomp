#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Congress/ResolutionTarget.hpp"
#include "GameCore/GovernmentTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/StaticArray.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Congress {

class ResolutionGovernmentTarget : public GameCore::Congress::ResolutionTarget {
    GameCore::GovernmentTypes m_government;
    ::Types::StaticArray<GameCore::GovernmentTypes, 64> m_chosenTargets;
    ::Types::StaticArray<::Types::Vector<GameCore::GovernmentTypes, ::Types::LinearAlloc::Default<1, 0> >, 64> m_possibleTargets;
public:
    // XP2 declaration 0x2c5ad90
    virtual const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c5ada0
    virtual ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x2c5adf0
    virtual ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5ae40
    virtual void FindResolutionOptions();
    // XP2 declaration 0x2c5af50
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c5b010
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c615e0
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::GovernmentTypes & target);
    // XP2 declaration 0x2c61600
    virtual const ::Types::Vector<GameCore::GovernmentTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::GovernmentTypes a);
    // XP2 declaration 0x2c5b0d0
    virtual void SetFinalTarget(uint eCollectionIndex);
    // XP2 declaration 0x2c5b0e0
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c5b120
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes player, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5b1c0
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes player, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5b280
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c5b330
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> & hashes) const;
    // XP2 declaration 0x2c61610
    virtual uint GetFinalTargetIndex() const;
protected:
    // XP2 declaration 0x2c5b3a0
    virtual ::Serialization::OStream & Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5b400
    virtual ::Serialization::IStream & Read(::Serialization::IStream & loadFrom);
};

} // namespace GameCore::Congress

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c61600
inline const ::Types::Vector<GovernmentTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionGovernmentTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, GovernmentTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress
