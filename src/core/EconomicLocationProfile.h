#ifndef OEM_CORE_ECONOMIC_LOCATION_PROFILE_H
#define OEM_CORE_ECONOMIC_LOCATION_PROFILE_H

#include "EconomicLocationRegistry.h"
#include <map>
#include <string>
#include <vector>

namespace oem {

struct EconomicLocationProfile {
    std::string canonicalLocationId;
    std::string profileId;
    EconomicLocationProfile();
};

struct EconomicResourceRule {
    std::string cargoId;
    long long unitsPerCycle;
    long long maximumStock;
    long long openingStock;
    EconomicResourceRule();
};

// Returns only resources supported by an explicit body geology rule. Unknown
// bodies intentionally return an empty list rather than inheriting generic ores.
std::vector<EconomicResourceRule> defaultEconomicResourceRules(
    const std::string& profileId, const std::string& celestialBody);

std::string defaultEconomicLocationProfileId(const EconomicLocation& location);
bool isSupportedEconomicLocationProfileId(const std::string& profileId);

class EconomicLocationProfileBook {
public:
    Result add(const EconomicLocationProfile& profile);
    const EconomicLocationProfile* find(const std::string& canonicalLocationId) const;
    const std::vector<EconomicLocationProfile>& profiles() const;
    Result ensureDefaults(const std::vector<EconomicLocation>& locations, bool& changed);
private:
    std::map<std::string, std::size_t> indexes_;
    std::vector<EconomicLocationProfile> profiles_;
};

class EconomicLocationProfileConfigStore {
public:
    Result load(const std::string& path, EconomicLocationProfileBook& book) const;
    Result save(const std::string& path, const EconomicLocationProfileBook& book) const;
};

} // namespace oem
#endif
