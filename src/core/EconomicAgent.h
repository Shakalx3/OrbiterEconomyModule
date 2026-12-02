#ifndef OEM_CORE_ECONOMIC_AGENT_H
#define OEM_CORE_ECONOMIC_AGENT_H
#include "Market.h"
#include <map>
#include <set>
#include <string>
#include <vector>
namespace oem {
enum EconomicAgentRole { AGENT_SUPPLIER=1, AGENT_CUSTOMER=2, AGENT_CARRIER=3, AGENT_COMPETITOR=4 };
struct AgentCargoPolicy {
    std::string cargoId;
    long long targetQuantity;
    Credits maximumBuyPrice;
    Credits minimumSellPrice;
    AgentCargoPolicy();
};
struct EconomicAgent {
    std::string agentId;
    std::string displayName;
    EconomicAgentRole role;
    std::string homeLocationId;
    std::vector<std::string> operatingLocationIds;
    std::vector<AgentCargoPolicy> cargoPolicies;
    std::map<std::string,long long> inventory;
    std::map<std::string,std::string> cargoOriginLocation;
    std::map<std::string,Credits> cargoUnitCost;
    Credits balance;
    bool unlimitedFunds;
    SimulationSeconds activityInterval;
    SimulationSeconds lastActivityTime;
    bool enabled;
    EconomicAgent();
};
enum AgentTradeSide { AGENT_BUYS_FROM_LOCATION=1, AGENT_SELLS_TO_LOCATION=2 };
struct AgentTradeIntent {
    std::string operationId;
    std::string agentId;
    std::string locationId;
    std::string cargoId;
    AgentTradeSide side;
    long long quantity;
    Credits unitPrice;
    Credits totalPrice;
    SimulationSeconds simulationTime;
    AgentTradeIntent();
};
class EconomicAgentBook {
public:
    void setLocationCommodityRoles(const std::map<std::string,std::set<std::string> >& producers,
        const std::map<std::string,std::set<std::string> >& consumers);
    Result add(const EconomicAgent& agent);
    const std::vector<EconomicAgent>& agents() const;
    Result planDueTrades(SimulationSeconds now, const CargoCatalog& catalog,
        const std::map<std::string,CargoServiceInventory>& locations,
        std::vector<AgentTradeIntent>& intents) const;
    Result planDueTrades(SimulationSeconds now, const CargoCatalog& catalog,
        const std::map<std::string,CargoServiceInventory>& locations,
        const std::map<std::string,std::map<std::string,SimulationSeconds> >& routeTravelTimes,
        std::vector<AgentTradeIntent>& intents, bool requireRouteTravelTime) const;
    Result applyTrade(const AgentTradeIntent& intent, const CargoCatalog& catalog,
        std::map<std::string,CargoServiceInventory>& locations, bool verifyCurrentMarketQuote = true);
private:
    std::map<std::string,std::size_t> indexes_;
    std::vector<EconomicAgent> agents_;
    std::map<std::string,std::string> appliedOperations_;
    std::map<std::string,std::set<std::string> > producerCommodities_;
    std::map<std::string,std::set<std::string> > consumerCommodities_;
};
}
#endif
