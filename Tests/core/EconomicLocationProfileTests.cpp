#include "../../src/core/EconomicLocationProfile.h"
#include <cassert>
#include <cstdio>
#include <fstream>

int main() {
    oem::EconomicLocation earth;
    earth.canonicalId = "surface:Earth/Cape Canaveral";
    earth.storageId = "Cape Canaveral";
    earth.kind = oem::ECONOMIC_LOCATION_SPACEPORT;
    earth.celestialBody = "Earth";
    oem::EconomicLocation moon = earth;
    moon.canonicalId = "surface:Moon/Tranquility";
    moon.storageId = "Tranquility";
    moon.celestialBody = "Moon";
    oem::EconomicLocation mars = moon;
    mars.canonicalId = "surface:Mars/Olympus";
    mars.storageId = "Olympus";
    mars.celestialBody = "Mars";
    oem::EconomicLocation unknown = moon;
    unknown.canonicalId = "surface:Venus/Alpha";
    unknown.storageId = "Alpha";
    unknown.celestialBody = "Venus";
    oem::EconomicLocation station;
    station.canonicalId = "station:ISS";
    station.storageId = "ISS";
    station.kind = oem::ECONOMIC_LOCATION_STATION;
    station.celestialBody = "Earth";

    assert(oem::defaultEconomicLocationProfileId(earth) == "earth_biosphere");
    assert(oem::defaultEconomicLocationProfileId(moon) == "offworld_extraction");
    assert(oem::defaultEconomicLocationProfileId(mars) == "offworld_extraction");
    assert(oem::defaultEconomicLocationProfileId(unknown) == "offworld_extraction");
    assert(oem::defaultEconomicLocationProfileId(station) == "orbital_research");

    oem::EconomicLocationProfileBook book;
    std::vector<oem::EconomicLocation> locations;
    locations.push_back(earth); locations.push_back(moon);
    locations.push_back(mars); locations.push_back(unknown);
    locations.push_back(station);
    bool changed = false;
    assert(book.ensureDefaults(locations, changed).ok && changed);
    assert(book.profiles().size() == 5);
    assert(book.find(earth.canonicalId)->profileId == "earth_biosphere");
    assert(book.find(moon.canonicalId)->profileId == "offworld_extraction");
    assert(book.find(unknown.canonicalId)->profileId == "offworld_extraction");
    assert(book.find(station.canonicalId)->profileId == "orbital_research");
    assert(book.ensureDefaults(locations, changed).ok && !changed);

    const std::string path = "OEMEconomicLocationProfilesTests.cfg";
    std::remove(path.c_str());
    oem::EconomicLocationProfileConfigStore store;
    assert(store.save(path, book).ok);
    oem::EconomicLocationProfileBook loaded;
    assert(store.load(path, loaded).ok);
    assert(loaded.profiles().size() == 5);
    assert(loaded.find(mars.canonicalId)->profileId == "offworld_extraction");

    // Profile overrides are explicit and survive reload; adding a new location
    // must not silently overwrite an existing assignment.
    std::ofstream overrideFile(path.c_str(), std::ios::binary | std::ios::app);
    overrideFile << "P|73746174696F6E3A495353|7368697079617264\n";
    overrideFile.close();
    oem::EconomicLocationProfileBook overridden;
    assert(store.load(path, overridden).ok == false); // duplicate IDs are rejected

    std::remove(path.c_str());
    return 0;
}
