#pragma once

#include "Libraries.hpp"

class AutoVariableString;
class FAutoArchive;
class FAutoArchiveHeader;
namespace GameCore::AI::Control { class Contract; }
namespace GameCore::AI::Control { class Handle; }
namespace GameCore::AI::Control { class Manager; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/AI/Control/ContractType.hpp"
#include "GameCore/IDType.hpp"
#include "uint.hpp"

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
