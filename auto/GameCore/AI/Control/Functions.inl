#pragma once
#include "GameCore/AI/Control/Functions.hpp"
#include "GameCore/AI/Control/Contract.inl"
#include "Serialization/OStream.hpp"
#include "Serialization/IStream.hpp"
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
