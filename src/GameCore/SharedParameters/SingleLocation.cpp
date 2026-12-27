#include "AutoVariableString.hpp"
#include "GameCore/SharedParameters/SingleLocation.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "au/GameCore/SharedParameters/SingleLocation.cpp.h"

namespace Serialization {
OStream& operator<<(OStream& saveTo, const GameCore::PlotCoord& readFrom);
IStream& operator>>(IStream& loadFrom, GameCore::PlotCoord& writeTo);
}

namespace GameCore::SharedParameters {

static const int SingleLocation_CurrentVersion = 1;

// Linux XP2 RVA 0x2d51ce0
bool SingleLocation::Write(Serialization::OStream& saveTo) const {
    saveTo << SingleLocation_CurrentVersion;
    Serialization::operator<<(saveTo, kLocation0);
    saveTo << uiModifiers;
    return true;
}

// Linux XP2 RVA 0x2d51d20
bool SingleLocation::Read(Serialization::IStream& loadFrom) {
    int iVersion;
    loadFrom >> iVersion;
    Serialization::operator>>(loadFrom, kLocation0);
    loadFrom >> uiModifiers;
    return true;
}

// Linux XP2 RVA 0x2d51d60
bool SingleLocation::Read(const ::Data::TypedVariantMap& kParameters) {
    Read(kParameters, 0x53777b05u, 0x4a6c4a44u, &kLocation0);
    return true;
}

// Linux XP2 RVA 0x2d51d80
bool SingleLocation::Read(const ::Data::TypedVariantMap& kParameters,
                          uint uiXKey, uint uiYKey, GameCore::PlotCoord* pOut) {
    const ::Data::TypedVariant* pkX = kParameters.FindVariant(uiXKey);
    const ::Data::TypedVariant* pkY = kParameters.FindVariant(uiYKey);
    if (pkX && pkY) {
        pOut->x = pkX->GetValue().m_iValue;
        pOut->y = pkY->GetValue().m_iValue;
    } else {
        pOut->SetInvalid();
    }
    return true;
}

} // namespace GameCore::SharedParameters

namespace GameCore::SharedParameters {

// Linux XP2 RVA 0x2d51df0
AutoVariableString SingleLocation::toString() const {
    AutoVariableString result;
    result.reserve(128);
    result.sprintf("dest: %d, %d, uiModifiers: %u", kLocation0.x, kLocation0.y, uiModifiers);
    return result;
}

} // namespace GameCore::SharedParameters
