#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Congress/ResolutionTarget.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/StaticArray.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Congress {

class ResolutionDistrictTarget : public GameCore::Congress::ResolutionTarget {
    GameCore::DistrictTypes m_district;
    ::Types::StaticArray<GameCore::DistrictTypes, 64> m_chosenTargets;
    ::Types::StaticArray<::Types::Vector<GameCore::DistrictTypes, ::Types::LinearAlloc::Default<1, 0> >, 64> m_possibleTargets;
public:
    // XP2 declaration 0x2c59fb0
    virtual const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c59fc0
    virtual ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x2c5a010
    virtual ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5a060
    virtual void FindResolutionOptions();
    // XP2 declaration 0x2c5a170
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c5a230
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c61560
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::DistrictTypes & target);
    // XP2 declaration 0x2c61580
    virtual const ::Types::Vector<GameCore::DistrictTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::DistrictTypes a);
    // XP2 declaration 0x2c5a2f0
    virtual void SetFinalTarget(uint eCollectionIndex);
    // XP2 declaration 0x2c5a300
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c5a340
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes player, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5a3e0
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes player, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5a4a0
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c5a550
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> & hashes) const;
    // XP2 declaration 0x2c61590
    virtual uint GetFinalTargetIndex() const;
protected:
    // XP2 declaration 0x2c5a5c0
    virtual ::Serialization::OStream & Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5a620
    virtual ::Serialization::IStream & Read(::Serialization::IStream & loadFrom);
};

} // namespace GameCore::Congress

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c61580
inline const ::Types::Vector<DistrictTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionDistrictTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, DistrictTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress
