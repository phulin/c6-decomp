#pragma once
#include "c6defs.hpp"
#include "GameCore/AI/Control/Contract.hpp"
namespace GameCore::AI::Control { Serialization::OStream& operator<<(Serialization::OStream&, const Contract::ContractProgress&); Serialization::IStream& operator>>(Serialization::IStream&, Contract::ContractProgress&); }
#include "GameCore/Definition/PseudoYield.hpp"
namespace Data { Serialization::IStream& operator>>(Serialization::IStream&, VariantMap&); Serialization::OStream& operator<<(Serialization::OStream&, const VariantMap&); }
