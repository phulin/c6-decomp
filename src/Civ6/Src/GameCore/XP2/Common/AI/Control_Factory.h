#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI::Control {

enum class ContractType : int { CreateUnit = 0, ResearchTech = 1, ResearchCivic = 2, PurchasePlot = 3, DiplomaticAction = 4, };

} // namespace GameCore::AI::Control

class AutoVariableString;
class FAutoArchive;
class FAutoArchiveHeader;
namespace GameCore::AI::Control { class Contract; }
namespace GameCore::AI::Control { class Handle; }
namespace GameCore::AI::Control { class Manager; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI::Control { class Factory; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Control::Factory &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Control::Factory &);
}

namespace GameCore::AI::Control {

class Factory {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Control::Factory &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Control::Factory &);
    friend class Manager;
    GameCore::IDType m_currentContractId;
public:
    // XP2 declaration 0x201c9a0
    Factory();
    // XP2 declaration 0x201c9b0
    void Initialize();
    // XP2 declaration 0x201c9c0
    GameCore::AI::Control::Handle CreateContract(GameCore::AI::Control::ContractType contractType);
    // XP2 declaration 0x201cc00
    static FAutoArchive * CreateContract(FAutoArchiveHeader & archiveHeader, ::Serialization::IStream & archiveData);
    // XP2 declaration 0x201ccb0
    static bool DestroyContract(FAutoArchiveHeader & destroyArchive);
    // XP2 declaration 0x201c950
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x201ca10
    GameCore::AI::Control::Contract * CreateRawContract(GameCore::AI::Control::ContractType contractType);
};

} // namespace GameCore::AI::Control
