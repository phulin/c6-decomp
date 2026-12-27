#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Congress/ResolutionTarget.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/UnitOperationTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/StaticArray.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Congress {

class ResolutionUnitOperationTarget : public GameCore::Congress::ResolutionTarget {
    GameCore::UnitOperationTypes m_Operation;
    ::Types::StaticArray<GameCore::UnitOperationTypes, 64> m_chosenTargets;
    ::Types::StaticArray<::Types::Vector<GameCore::UnitOperationTypes, ::Types::LinearAlloc::Default<1, 0> >, 64> m_possibleTargets;
public:
    // XP2 declaration 0x2c5ec00
    virtual const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c5ec10
    virtual ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x2c5ec60
    virtual ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5ecb0
    virtual void FindResolutionOptions();
    // XP2 declaration 0x2c5edc0
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c5ee80
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c61820
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::UnitOperationTypes & target);
    // XP2 declaration 0x2c61840
    virtual const ::Types::Vector<GameCore::UnitOperationTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::UnitOperationTypes a);
    // XP2 declaration 0x2c5ef40
    virtual void SetFinalTarget(uint eCollectionIndex);
    // XP2 declaration 0x2c5ef50
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c5ef90
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes player, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5f030
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes player, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5f0f0
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c5f1a0
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> & hashes) const;
    // XP2 declaration 0x2c61850
    virtual uint GetFinalTargetIndex() const;
protected:
    // XP2 declaration 0x2c5f210
    virtual ::Serialization::OStream & Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5f270
    virtual ::Serialization::IStream & Read(::Serialization::IStream & loadFrom);
};

} // namespace GameCore::Congress

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c61840
inline const ::Types::Vector<UnitOperationTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionUnitOperationTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, UnitOperationTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress
