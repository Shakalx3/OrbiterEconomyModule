#include "ShipMaintenance.h"
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <vector>
#include <climits>
#ifdef _WIN32
#include <windows.h>
#endif
namespace oem { namespace {
std::string hexEncode(const std::string& s){static const char d[]="0123456789ABCDEF";std::string o;for(std::size_t i=0;i<s.size();++i){unsigned char c=(unsigned char)s[i];o.push_back(d[c>>4]);o.push_back(d[c&15]);}return o;}
bool hexDecode(const std::string&s,std::string&o){if(s.empty()||s.size()%2)return false;o.clear();for(std::size_t i=0;i<s.size();i+=2){char a=s[i],b=s[i+1];int h=a>='0'&&a<='9'?a-'0':a>='A'&&a<='F'?a-'A'+10:-1;int l=b>='0'&&b<='9'?b-'0':b>='A'&&b<='F'?b-'A'+10:-1;if(h<0||l<0)return false;o.push_back((char)((h<<4)|l));}return !o.empty();}
bool number(const std::string&s,unsigned long long&v){if(s.empty())return false;char*e=0;unsigned long long n=_strtoui64(s.c_str(),&e,10);if(!e||*e)return false;v=n;return true;}
bool replaceFile(const std::string&a,const std::string&b){
#ifdef _WIN32
return MoveFileExA(a.c_str(),b.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=0;
#else
return std::rename(a.c_str(),b.c_str())==0;
#endif
}
}
ShipMaintenanceRecord::ShipMaintenanceRecord():acquisitionPrice(0),conditionBasisPoints(10000),flightSeconds(0),flightSecondRemainder(0){}
Result ShipMaintenanceBook::ensure(const std::string&id,Credits price){if(id.empty()||price<=0)return Result::failure("MAINTENANCE_INPUT","Vessel and positive acquisition price are required.");std::map<std::string,ShipMaintenanceRecord>::iterator i=records_.find(id);if(i!=records_.end()){if(i->second.acquisitionPrice!=price)return Result::failure("MAINTENANCE_PRICE_CONFLICT","Stored acquisition price differs from fleet registry.");return Result::success();}ShipMaintenanceRecord r;r.vesselId=id;r.acquisitionPrice=price;records_[id]=r;return Result::success();}
Result ShipMaintenanceBook::addFlightTime(const std::string&id,double seconds){if(id.empty()||!(seconds>=0.0)||seconds>1.0e9)return Result::failure("MAINTENANCE_TIME","Invalid flight-time increment.");std::map<std::string,ShipMaintenanceRecord>::iterator i=records_.find(id);if(i==records_.end())return Result::failure("MAINTENANCE_UNKNOWN_VESSEL","Vessel has no maintenance record.");const unsigned long long whole=(unsigned long long)seconds;if(whole>ULLONG_MAX-i->second.flightSeconds)return Result::failure("MAINTENANCE_TIME_OVERFLOW","Flight-time counter overflow.");i->second.flightSeconds+=whole;const unsigned int add=(unsigned int)((seconds-whole)*1000.0+0.5);i->second.flightSecondRemainder+=add/1000;i->second.flightSeconds+=i->second.flightSecondRemainder;i->second.flightSecondRemainder%=1000;
 // 0.1% per 10 flight hours = 10 basis points per 36000 seconds.
 const unsigned long long wear=i->second.flightSeconds/3600;const unsigned int earned=(unsigned int)(wear>10000?10000:wear);
 // flightSeconds stores cumulative seconds; condition is derived from total lifetime hours.
 const unsigned int totalWear=(unsigned int)((i->second.flightSeconds/3600)>10000?10000:(i->second.flightSeconds/3600));
 i->second.conditionBasisPoints=totalWear>=10000?0:(10000-totalWear);
 (void)earned;return Result::success();}
bool ShipMaintenanceBook::find(const std::string&id,ShipMaintenanceRecord&r)const{std::map<std::string,ShipMaintenanceRecord>::const_iterator i=records_.find(id);if(i==records_.end())return false;r=i->second;return true;}
Result ShipMaintenanceBook::repairCost(const std::string&id,unsigned int target,Credits&cost)const{cost=0;ShipMaintenanceRecord r;if(!find(id,r))return Result::failure("MAINTENANCE_UNKNOWN_VESSEL","Vessel has no maintenance record.");if(target>10000)return Result::failure("MAINTENANCE_TARGET","Repair target must be between 0 and 100 percent.");if(target<=r.conditionBasisPoints)return Result::success();const unsigned int restored=target-r.conditionBasisPoints;
 // Full restoration from 0% costs 20% of acquisition price.
 const long double value=(long double)r.acquisitionPrice*(long double)restored*0.20L/10000.0L;if(value>(long double)LLONG_MAX)return Result::failure("MAINTENANCE_COST","Repair cost exceeds supported credits.");cost=(Credits)(value+0.5L);if(cost<1)cost=1;return Result::success();}
Result ShipMaintenanceBook::restore(const std::string&id,unsigned int target){std::map<std::string,ShipMaintenanceRecord>::iterator i=records_.find(id);if(i==records_.end())return Result::failure("MAINTENANCE_UNKNOWN_VESSEL","Vessel has no maintenance record.");if(target>10000||target<i->second.conditionBasisPoints)return Result::failure("MAINTENANCE_TARGET","Repair target must be between current condition and 100 percent.");i->second.conditionBasisPoints=target;return Result::success();}
bool ShipMaintenanceBook::remove(const std::string&id){return records_.erase(id)!=0;}
Result ShipMaintenanceBook::load(const std::string&p){std::ifstream in(p.c_str(),std::ios::binary);if(!in.is_open()){records_.clear();return Result::success();}std::string line;if(!std::getline(in,line)||line!="OEM_SHIP_MAINTENANCE|1")return Result::failure("MAINTENANCE_HEADER","Unsupported maintenance data header.");std::map<std::string,ShipMaintenanceRecord> next;while(std::getline(in,line)){if(!line.empty()&&line[line.size()-1]=='\r')line.erase(line.size()-1);if(line.empty())continue;std::istringstream row(line);std::string tag,id,price,condition,flight,extra;if(!std::getline(row,tag,'|')||!std::getline(row,id,'|')||!std::getline(row,price,'|')||!std::getline(row,condition,'|')||!std::getline(row,flight,'|')||std::getline(row,extra,'|'))return Result::failure("MAINTENANCE_RECORD","Malformed maintenance record.");ShipMaintenanceRecord r;unsigned long long a=0,b=0,c=0;if(tag!="V"||!hexDecode(id,r.vesselId)||!number(price,a)||!number(condition,b)||!number(flight,c)||a==0||b>10000)return Result::failure("MAINTENANCE_RECORD","Invalid maintenance values.");r.acquisitionPrice=(Credits)a;r.conditionBasisPoints=(unsigned int)b;r.flightSeconds=c;if(!next.insert(std::make_pair(r.vesselId,r)).second)return Result::failure("MAINTENANCE_DUPLICATE","Duplicate vessel maintenance record.");}records_.swap(next);return Result::success();}
Result ShipMaintenanceBook::save(const std::string&p)const{const std::string tmp=p+".tmp";{std::ofstream out(tmp.c_str(),std::ios::binary|std::ios::trunc);if(!out)return Result::failure("MAINTENANCE_OPEN","Could not create maintenance data.");out<<"OEM_SHIP_MAINTENANCE|1\n";for(std::map<std::string,ShipMaintenanceRecord>::const_iterator i=records_.begin();i!=records_.end();++i)out<<"V|"<<hexEncode(i->first)<<"|"<<i->second.acquisitionPrice<<"|"<<i->second.conditionBasisPoints<<"|"<<i->second.flightSeconds<<"\n";out.flush();if(!out.good())return Result::failure("MAINTENANCE_WRITE","Could not write maintenance data.");}if(!replaceFile(tmp,p)){std::remove(tmp.c_str());return Result::failure("MAINTENANCE_REPLACE","Could not replace maintenance data.");}return Result::success();}
}
