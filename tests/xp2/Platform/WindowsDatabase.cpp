#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "CivTech/Libs/Database/include/DatabaseUtility_QueryCache.h"
#include "CivTech/Libs/Database/include/DatabaseUtility_XmlSerializer.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include <cassert>
#include <cstring>

namespace Database {
bool Initialize();
bool Shutdown();
IDatabaseConnection1* CreateConnection(const char*, int, IDatabaseLogger*);
}

static void LoadData(Database::IDatabaseConnection1& db) {
    Database::QueryCache cache(db);
    Database::XMLSerializer loader(db, true);
    char data[] = R"xml(<?xml version="1.0" encoding="utf-8"?>
<GameData>
    <Table name="Weather">
        <Column name="ID" type="integer" primarykey="true"/>
        <Column name="Label" type="text"/>
        <Column name="Active" type="integer"/>
    </Table>
    <Weather>
        <Row ID="1" Label="Rain &amp; snow" Active="true"/>
        <Row ID="2" Label="Sun" Active="false"/>
        <InsertOrIgnore ID="1" Label="Ignored"/>
        <Replace ID="2"><Label>Summer's day</Label></Replace>
        <Update><Set Active="true"/><Where ID="2"/></Update>
        <Row ID="3" Label="Fog" Active="false"/>
        <Delete ID="3"/>
    </Weather>
</GameData>)xml";
    assert(static_cast<int>(loader.LoadFromMemory("weather", data, static_cast<size_t>(-1), cache)) == 0);
    Database::QueryPtr result(db.Query("SELECT Label, Active FROM Weather ORDER BY ID", -1));
    assert(result && result->Step());
    assert(!std::strcmp(result->GetText(0), "Rain & snow") && result->GetInt(1) == 1);
    assert(result->Step());
    assert(!std::strcmp(result->GetText(0), "Summer's day") && result->GetInt(1) == 1);
    assert(!result->Step());
    result.reset();
    char refs[] = R"xml(<Database>
        <Table name="Forecast">
            <Column name="WeatherID" type="integer" reference="Weather.ID"/>
        </Table>
        <Index name="ByWeather" table="Forecast"><Column name="WeatherID"/></Index>
        <Forecast><Row WeatherID="1"/><Row WeatherID="3"/></Forecast>
        <DeleteMissingReferences table="Weather" column="ID"/>
    </Database>)xml";
    assert(static_cast<int>(loader.LoadFromMemory("references", refs, sizeof(refs) - 1, cache)) == 0);
    result.reset(db.Query("SELECT WeatherID FROM Forecast", -1));
    assert(result && result->Step() && result->GetInt(0) == 1 && !result->Step());
    char invalid[] = "<GameData><Weather></GameData>";
    assert(static_cast<int>(loader.LoadFromMemory("invalid", invalid, sizeof(invalid) - 1, cache)) == 3);
    char unknown[] = "<GameData><Missing><Row ID='1'/></Missing></GameData>";
    assert(static_cast<int>(loader.LoadFromMemory("missing", unknown, sizeof(unknown) - 1, cache)) == 7);
}

int main() {
    assert(Database::Initialize());
    {
        std::unique_ptr<Database::IDatabaseConnection1> connection(Database::CreateConnection(":memory:", 0x46, nullptr));
        assert(connection);
        LoadData(*connection);
    }
    assert(Database::Shutdown());
}
