#include "GameCore/City/InitializationParameters.hpp"

#include <stdexcept>
#include <string_view>

void TestCityInitializationParameters() {
    GameCore::City::InitializationParameters saved;
    {
        GameCore::City::InitializationParameters params;
        if (int(params.m_eOriginalOwner) != -1 || params.m_bCapital || params.m_bOriginalCapital ||
            params.m_iTurnCityFounded != -1 || *params.m_szName.c_str())
            throw std::runtime_error("fresh transfer parameters");
        params.m_szName = "New Harbor";
        saved.m_szName = params.m_szName;
        params.m_szName = "Renamed";
    }
    if (std::string_view(saved.m_szName.c_str()) != "New Harbor")
        throw std::runtime_error("transfer name survives source destruction");
}
