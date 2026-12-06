#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>
#include <filesystem>
#include <regex>
#include <set>
#include <sys/utsname.h>
#include <thread>
#include <sstream>
using json=nlohmann::json;
static void require(bool ok,const char* msg){if(!ok) throw std::runtime_error(msg);}
static json load(const char* path){
 std::ifstream f(path); require(bool(f),"cannot open manifest");
 std::string s; char c; while(f.get(c)){require(s.size()<65536,"manifest too large");s+=c;}
 std::vector<std::set<std::string>> keys;
 auto j=json::parse(s,[&](int depth,json::parse_event_t e,json& v){
 require(depth<16,"manifest too deep");
 if(e==json::parse_event_t::object_start) keys.emplace_back();
 if(e==json::parse_event_t::key) require(keys.back().insert(v.get<std::string>()).second,"duplicate key");
 if(e==json::parse_event_t::object_end) keys.pop_back();
 return true;});
 require(j.is_object() && j.size()==6,"invalid manifest fields");
 require(j.at("schema_version").is_number_integer() && j.at("schema_version")==1 && j.at("mode")=="read-only","unsupported manifest");
 auto t=j.at("target");
 require(t.is_object() && t.size()==3 && t.at("distribution")=="linuxmint" && t.at("version")=="22.3" && t.at("architecture")=="x86_64","unsupported target");
 require(j.at("services").is_array() && j.at("services").empty() && j.at("configuration").is_array() && j.at("configuration").empty(),"services/configuration not supported");
 auto p=j.at("packages"); require(p.is_array() && p.size()<=128,"invalid packages");
 std::set<std::string> seen;
 for(auto& x:p){require(x.is_string(),"package must be string");auto n=x.get<std::string>();require(n.size()<=128 && std::regex_match(n,std::regex("[a-z0-9][a-z0-9+.-]+")) && seen.insert(n).second,"invalid or duplicate package");}
 return j;
}
static std::string read_line(const std::filesystem::path& p){
 std::ifstream f(p);std::string s;std::getline(f,s);return s;
}
static json hardware(){
 json h={{"logical_cpus",std::thread::hardware_concurrency()},{"memory_total_kib",nullptr},{"memory_available_kib",nullptr},{"pci_devices",json::array()},{"network_interfaces",json::array()}};
 std::ifstream mem("/proc/meminfo");std::string line;
 while(std::getline(mem,line)){std::istringstream in(line);std::string key;std::uint64_t value; if(in>>key>>value){if(key=="MemTotal:")h["memory_total_kib"]=value;if(key=="MemAvailable:")h["memory_available_kib"]=value;}}
 std::error_code ec;
 for(const auto& e:std::filesystem::directory_iterator("/sys/bus/pci/devices",ec)){
 auto cls=read_line(e.path()/"class");
 if(cls.starts_with("0x03")||cls.starts_with("0x02")){
 std::error_code link_error;auto driver=std::filesystem::read_symlink(e.path()/"driver",link_error);
 h["pci_devices"].push_back({{"address",e.path().filename().string()},{"class",cls},{"vendor",read_line(e.path()/"vendor")},{"device",read_line(e.path()/"device")},{"driver",link_error?std::string{}:driver.filename().string()}});
 }}
 ec.clear();
 for(const auto& e:std::filesystem::directory_iterator("/sys/class/net",ec)){
 h["network_interfaces"].push_back({{"name",e.path().filename().string()},{"state",read_line(e.path()/"operstate")}});
 }
 h["product_name"]=read_line("/sys/class/dmi/id/product_name");
 return h;
}
static json inspect(){
 struct utsname u{};require(uname(&u)==0,"uname failed");
 std::ifstream f("/etc/os-release"); std::string line,id,version;
 while(std::getline(f,line)){auto pos=line.find('=');if(pos==std::string::npos)continue;auto k=line.substr(0,pos),v=line.substr(pos+1);if(v.size()>=2 && v.front()=='"' && v.back()=='"')v=v.substr(1,v.size()-2);if(k=="ID")id=v;if(k=="VERSION_ID")version=v;}
 return {{"distribution",id},{"version",version},{"architecture",u.machine},{"kernel",u.release},{"available_bytes",std::filesystem::space(".").available},{"hardware",hardware()}};
}
int main(int argc,char** argv){
 try{
 require(argc>=2,"usage: dioe-overlay inspect | validate|plan|preflight MANIFEST");
 std::string cmd=argv[1];
 if(cmd=="inspect" && argc==2){std::cout<<inspect().dump(2)<<'\n';return 0;}
 require(argc==3 && (cmd=="validate"||cmd=="plan"||cmd=="preflight"),"unsupported command");
 auto j=load(argv[2]);
 if(cmd=="validate"){std::cout<<"valid\n";return 0;}
 if(cmd=="preflight"){auto h=inspect();auto t=j.at("target");bool ok=h["distribution"]==t["distribution"] && h["version"]==t["version"] && h["architecture"]==t["architecture"];h["compatible"]=ok;std::cout<<h.dump(2)<<'\n';return ok?0:3;}
 json actions=json::array();for(auto& p:j["packages"])actions.push_back({{"action","install-package"},{"package",p}});
 std::cout<<json({{"mode","read-only"},{"target",j["target"]},{"actions",actions},{"requires_preflight",true}}).dump(2)<<'\n';return 0;
 }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 2;}
}
