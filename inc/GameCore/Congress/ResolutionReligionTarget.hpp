#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Congress/ResolutionTarget.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/StaticArray.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Congress {

class ResolutionReligionTarget : public GameCore::Congress::ResolutionTarget {
    GameCore::ReligionTypes m_religion;
    ::Types::StaticArray<GameCore::ReligionTypes, 64> m_chosenTargets;
    ::Types::StaticArray<::Types::Vector<GameCore::ReligionTypes, ::Types::LinearAlloc::Default<1, 0> >, 64> m_possibleTargets;
public:
    // XP2 declaration 0x2c58b20
    virtual const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c58b30
    virtual ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x2c58b80
    virtual ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c58bc0
    virtual void FindResolutionOptions();
    // XP2 declaration 0x2c58ca0
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c58d60
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c61490
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::ReligionTypes & target);
    // XP2 declaration 0x2c614c0
    virtual const ::Types::Vector<GameCore::ReligionTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::ReligionTypes a);
    // XP2 declaration 0x2c58e20
    virtual void SetFinalTarget(uint eCollectionIndex);
    // XP2 declaration 0x2c58e30
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c58e70
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes player, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c58f10
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes player, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c58fd0
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c590c0
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> & hashes) const;
    // XP2 declaration 0x2c614d0
    virtual uint GetFinalTargetIndex() const;
protected:
    // XP2 declaration 0x2c59130
    virtual ::Serialization::OStream & Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c59190
    virtual ::Serialization::IStream & Read(::Serialization::IStream & loadFrom);
};

} // namespace GameCore::Congress

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c614c0
inline const ::Types::Vector<ReligionTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionReligionTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, ReligionTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress
