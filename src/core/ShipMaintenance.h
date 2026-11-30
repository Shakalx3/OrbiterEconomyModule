#ifndef OEM_CORE_SHIP_MAINTENANCE_H
#define OEM_CORE_SHIP_MAINTENANCE_H
#include "Types.h"
#include <map>
#include <string>
namespace oem {
struct ShipMaintenanceRecord {
    std::string vesselId;
    Credits acquisitionPrice;
    unsigned int conditionBasisPoints;
    unsigned long long flightSeconds;
    unsigned int flightSecondRemainder;
    ShipMaintenanceRecord();
};
class ShipMaintenanceBook {
public:
    Result ensure(const std::string& vesselId, Credits acquisitionPrice);
    Result addFlightTime(const std::string& vesselId, double seconds);
    bool find(const std::string& vesselId, ShipMaintenanceRecord& record) const;
    Result repairCost(const std::string& vesselId, unsigned int targetBasisPoints, Credits& cost) const;
    Result restore(const std::string& vesselId, unsigned int targetBasisPoints);
    bool remove(const std::string& vesselId);
    Result load(const std::string& path);
    Result save(const std::string& path) const;
private:
    std::map<std::string, ShipMaintenanceRecord> records_;
};
}
#endif
