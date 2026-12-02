#include "EconomicLocationProfile.h"
#include <cstdio>
#include <fstream>
#include <sstream>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

namespace oem {
namespace {
std::string encodeHex(const std::string& value) {
    static const char digits[] = "0123456789ABCDEF";
    std::string result;
    for (std::size_t i = 0; i < value.size(); ++i) {
        const unsigned char c = (unsigned char)value[i];
        result.push_back(digits[c >> 4]);
        result.push_back(digits[c & 15]);
    }
    return result;
}
bool decodeHex(const std::string& value, std::string& result) {
    if (value.empty() || value.size() % 2 != 0) return false;
    result.clear();
    for (std::size_t i = 0; i < value.size(); i += 2) {
        const char a = value[i], b = value[i + 1];
        const int hi = a >= '0' && a <= '9' ? a - '0' :
            (a >= 'A' && a <= 'F' ? a - 'A' + 10 : -1);
        const int lo = b >= '0' && b <= '9' ? b - '0' :
            (b >= 'A' && b <= 'F' ? b - 'A' + 10 : -1);
        if (hi < 0 || lo < 0) return false;
        result.push_back((char)((hi << 4) | lo));
    }
    return !result.empty();
}
std::vector<std::string> split(const std::string& line) {
    std::vector<std::string> fields;
    std::istringstream input(line);
    std::string field;
    while (std::getline(input, field, '|')) fields.push_back(field);
    return fields;
}
bool replaceFile(const std::string& from, const std::string& to) {
#ifdef _WIN32
    return MoveFileExA(from.c_str(), to.c_str(),
        MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
#else
    return std::rename(from.c_str(), to.c_str()) == 0;
#endif
}
}

EconomicLocationProfile::EconomicLocationProfile()
    : canonicalLocationId(), profileId() {}

EconomicResourceRule::EconomicResourceRule()
    : cargoId(), unitsPerCycle(0), maximumStock(0), openingStock(0) {}

namespace {
std::string normalizedBodyName(const std::string& value) {
    std::string result(value);
    for (std::size_t i = 0; i < result.size(); ++i)
        if (result[i] >= 'A' && result[i] <= 'Z')
            result[i] = (char)(result[i] - 'A' + 'a');
    return result;
}
void addResourceRule(std::vector<EconomicResourceRule>& rules,
        const char* cargo, long long rate, long long cap, long long opening) {
    EconomicResourceRule rule;
    rule.cargoId = cargo;
    rule.unitsPerCycle = rate;
    rule.maximumStock = cap;
    rule.openingStock = opening;
    rules.push_back(rule);
}
}

std::vector<EconomicResourceRule> defaultEconomicResourceRules(
        const std::string& profileId, const std::string& celestialBody) {
    std::vector<EconomicResourceRule> rules;
    if (profileId == "earth_biosphere") {
        if (normalizedBodyName(celestialBody) == "earth")
            addResourceRule(rules, "WATER", 20, 600, 120);
        return rules;
    }
    if (profileId != "offworld_extraction") return rules;

    const std::string body = normalizedBodyName(celestialBody);
    if (body == "moon") {
        addResourceRule(rules, "ICE", 12, 360, 72);
        addResourceRule(rules, "ORE", 5, 300, 60);
        addResourceRule(rules, "MINERALS", 3, 240, 36);
    } else if (body == "mars") {
        addResourceRule(rules, "ICE", 8, 240, 48);
        addResourceRule(rules, "ORE", 7, 420, 84);
        addResourceRule(rules, "MINERALS", 8, 480, 96);
    } else if (body == "mercury") {
        addResourceRule(rules, "ORE", 12, 720, 120);
        addResourceRule(rules, "MINERALS", 8, 480, 80);
    } else if (body == "venus") {
        addResourceRule(rules, "ORE", 4, 240, 40);
        addResourceRule(rules, "MINERALS", 12, 720, 120);
    } else if (body == "phobos" || body == "deimos") {
        addResourceRule(rules, "ORE", 8, 480, 80);
        addResourceRule(rules, "MINERALS", 10, 600, 100);
    } else if (body == "io") {
        addResourceRule(rules, "ORE", 10, 600, 100);
        addResourceRule(rules, "MINERALS", 10, 600, 100);
    } else if (body == "europa") {
        addResourceRule(rules, "ICE", 16, 960, 160);
        addResourceRule(rules, "MINERALS", 4, 240, 40);
    } else if (body == "ganymede" || body == "callisto") {
        addResourceRule(rules, "ICE", 14, 840, 140);
        addResourceRule(rules, "MINERALS", 6, 360, 60);
    } else if (body == "titan") {
        addResourceRule(rules, "ICE", 12, 720, 120);
        addResourceRule(rules, "MINERALS", 8, 480, 80);
    } else if (body == "enceladus") {
        addResourceRule(rules, "ICE", 18, 1080, 180);
        addResourceRule(rules, "MINERALS", 3, 180, 30);
    } else if (body == "triton") {
        addResourceRule(rules, "ICE", 14, 840, 140);
        addResourceRule(rules, "MINERALS", 5, 300, 50);
    } else if (body == "ceres") {
        addResourceRule(rules, "ICE", 8, 480, 80);
        addResourceRule(rules, "ORE", 8, 480, 80);
        addResourceRule(rules, "MINERALS", 8, 480, 80);
    } else if (body == "mimas" || body == "rhea" || body == "dione" ||
               body == "iapetus" || body == "oberon" || body == "titania" ||
               body == "ariel" || body == "umbriel" || body == "miranda" ||
               body == "charon") {
        addResourceRule(rules, "ICE", 8, 480, 80);
        addResourceRule(rules, "MINERALS", 5, 300, 50);
    }
    return rules;
}

std::string defaultEconomicLocationProfileId(const EconomicLocation& location) {
    if (location.kind == ECONOMIC_LOCATION_STATION) return "orbital_research";
    if (location.kind != ECONOMIC_LOCATION_SPACEPORT) return "surface_general";
    if (normalizedBodyName(location.celestialBody) == "earth")
        return "earth_biosphere";
    // Every non-Earth surface location is an extraction profile. Actual
    // deposits remain body-specific and unknown bodies receive no invented
    // resources until an explicit geological rule is defined.
    return "offworld_extraction";
}

bool isSupportedEconomicLocationProfileId(const std::string& id) {
    return id == "earth_biosphere" || id == "offworld_extraction" ||
        id == "orbital_research" || id == "surface_general" ||
        id == "shipyard" || id == "heavy_factory" ||
        id == "research_lab" || id == "refinery" ||
        id == "specialist_outpost";
}

Result EconomicLocationProfileBook::add(const EconomicLocationProfile& profile) {
    if (profile.canonicalLocationId.empty() ||
        !isSupportedEconomicLocationProfileId(profile.profileId))
        return Result::failure("LOCATION_PROFILE_INVALID",
            "A location profile requires a canonical location ID and a supported profile ID.");
    if (indexes_.find(profile.canonicalLocationId) != indexes_.end())
        return Result::failure("LOCATION_PROFILE_DUPLICATE",
            "The canonical location already has an economic profile.");
    profiles_.push_back(profile);
    indexes_[profile.canonicalLocationId] = profiles_.size() - 1;
    return Result::success();
}

const EconomicLocationProfile* EconomicLocationProfileBook::find(
        const std::string& canonicalLocationId) const {
    std::map<std::string, std::size_t>::const_iterator found =
        indexes_.find(canonicalLocationId);
    return found == indexes_.end() ? 0 : &profiles_[found->second];
}

const std::vector<EconomicLocationProfile>&
EconomicLocationProfileBook::profiles() const { return profiles_; }

Result EconomicLocationProfileBook::ensureDefaults(
        const std::vector<EconomicLocation>& locations, bool& changed) {
    changed = false;
    for (std::size_t i = 0; i < locations.size(); ++i) {
        const EconomicLocation& location = locations[i];
        if (location.canonicalId.empty()) continue;
        if (find(location.canonicalId)) continue;
        EconomicLocationProfile profile;
        profile.canonicalLocationId = location.canonicalId;
        profile.profileId = defaultEconomicLocationProfileId(location);
        Result added = add(profile);
        if (!added.ok) return added;
        changed = true;
    }
    return Result::success();
}

Result EconomicLocationProfileConfigStore::load(
        const std::string& path, EconomicLocationProfileBook& book) const {
    std::ifstream input(path.c_str(), std::ios::binary);
    if (!input) return Result::failure("LOCATION_PROFILE_CONFIG_MISSING",
        "Economic location profile configuration is missing.");
    std::string line;
    if (!std::getline(input, line))
        return Result::failure("LOCATION_PROFILE_CONFIG_HEADER",
            "Economic location profile configuration is empty.");
    if (!line.empty() && line[line.size() - 1] == '\r') line.erase(line.size() - 1);
    if (line != "OEM_LOCATION_PROFILES|1")
        return Result::failure("LOCATION_PROFILE_CONFIG_HEADER",
            "Economic location profile configuration version is invalid.");
    EconomicLocationProfileBook candidate;
    while (std::getline(input, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r') line.erase(line.size() - 1);
        if (line.empty() || line[0] == '#') continue;
        const std::vector<std::string> fields = split(line);
        EconomicLocationProfile profile;
        if (fields.size() != 3 || fields[0] != "P" ||
            !decodeHex(fields[1], profile.canonicalLocationId) ||
            !decodeHex(fields[2], profile.profileId))
            return Result::failure("LOCATION_PROFILE_CONFIG_RECORD",
                "Economic location profile configuration contains a malformed record.");
        Result added = candidate.add(profile);
        if (!added.ok) return added;
    }
    if (!input.eof()) return Result::failure("LOCATION_PROFILE_CONFIG_READ",
        "Could not read economic location profile configuration.");
    book = candidate;
    return Result::success();
}

Result EconomicLocationProfileConfigStore::save(
        const std::string& path, const EconomicLocationProfileBook& book) const {
    if (path.empty()) return Result::failure("LOCATION_PROFILE_CONFIG_PATH",
        "Economic location profile configuration path is empty.");
    const std::string temporary = path + ".tmp";
    {
        std::ofstream output(temporary.c_str(), std::ios::binary | std::ios::trunc);
        if (!output) return Result::failure("LOCATION_PROFILE_CONFIG_OPEN",
            "Could not create temporary economic location profile configuration.");
        output << "OEM_LOCATION_PROFILES|1\n";
        const std::vector<EconomicLocationProfile>& profiles = book.profiles();
        for (std::size_t i = 0; i < profiles.size(); ++i)
            output << "P|" << encodeHex(profiles[i].canonicalLocationId) << '|'
                   << encodeHex(profiles[i].profileId) << "\n";
        output.flush();
        if (!output) return Result::failure("LOCATION_PROFILE_CONFIG_WRITE",
            "Could not write economic location profile configuration.");
    }
    if (!replaceFile(temporary, path))
        return Result::failure("LOCATION_PROFILE_CONFIG_REPLACE",
            "Could not atomically replace economic location profile configuration.");
    return Result::success();
}
} // namespace oem
