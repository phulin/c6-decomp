#pragma once
#include "Reconstruction/inc/GameCore/AI/Control/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
namespace GameCore::AI::Control {
inline Serialization::OStream& operator<<(Serialization::OStream& out, const Contract::ContractProgress& status) {
    out << static_cast<int>(status);
    return out;
}
}
namespace GameCore::AI::Control {
inline Serialization::IStream& operator>>(Serialization::IStream& in, Contract::ContractProgress& status) {
    int value;
    in >> value;
    status = static_cast<Contract::ContractProgress>(value);
    return in;
}
}
