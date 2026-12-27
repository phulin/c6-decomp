#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/Congress/ResolutionTarget.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/StaticArray.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Congress {

class ResolutionBuildingTarget : public GameCore::Congress::ResolutionTarget {
    GameCore::BuildingTypes m_building;
    ::Types::StaticArray<GameCore::BuildingTypes, 64> m_chosenTargets;
    ::Types::StaticArray<::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::Default<1, 0> >, 64> m_possibleTargets;
public:
    // XP2 declaration 0x2c5de20
    virtual const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c5de30
    virtual ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x2c5de80
    virtual ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c5ded0
    virtual void FindResolutionOptions();
    // XP2 declaration 0x2c5dfe0
    virtual void GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c5e0a0
    virtual void GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c617a0
    virtual void SubmitTarget(GameCore::PlayerTypes player, const GameCore::BuildingTypes & target);
    // XP2 declaration 0x2c617c0
    virtual const ::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::Default<1, 0> > & GetPossibleResolutionTargetsFor(GameCore::PlayerTypes player, GameCore::BuildingTypes a);
    // XP2 declaration 0x2c5e160
    virtual void SetFinalTarget(uint eCollectionIndex);
    // XP2 declaration 0x2c5e170
    virtual void SetPlayerChoiceToDefault(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c5e1b0
    virtual void GetPossibleResolutionTargetHashesFor(GameCore::PlayerTypes player, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5e250
    virtual void SetPossibleResolutionTargetsByHashFor(GameCore::PlayerTypes player, const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & hashes);
    // XP2 declaration 0x2c5e310
    virtual void GetChosenTargetNames(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c5e3c0
    virtual int GetChosenTargetIndices(::Types::StaticArray<unsigned int, 64> & hashes) const;
    // XP2 declaration 0x2c617d0
    virtual uint GetFinalTargetIndex() const;
protected:
    // XP2 declaration 0x2c5e430
    virtual ::Serialization::OStream & Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2c5e490
    virtual ::Serialization::IStream & Read(::Serialization::IStream & loadFrom);
};

} // namespace GameCore::Congress

namespace GameCore::Congress {

// Linux XP2 RVA 0x2c617c0
inline const ::Types::Vector<BuildingTypes, ::Types::LinearAlloc::Default<1, 0>>& ResolutionBuildingTarget::GetPossibleResolutionTargetsFor(PlayerTypes player, BuildingTypes) {
    return m_possibleTargets[static_cast<size_t>(player)];
}

} // namespace GameCore::Congress
