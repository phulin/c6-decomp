#include "GameCore/City/IInitializationParameters.hpp"

#include <stdexcept>

void TestCityInitializationBase() {
    GameCore::City::IInitializationParameters params;
    if (int(params.m_eTemplate) != -1 || int(params.m_eOriginalOwner) != -1 || int(params.m_eTransferType) != -1)
        throw std::runtime_error("city initialization requires three invalid base identifiers");
}
